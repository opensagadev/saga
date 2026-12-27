#!/usr/bin/env python3
"""Generate the GitHub Pages matching data from the two complete binaries.

objdiff scores every function with one comparison of the two libraries. Whether
a function is exact comes from its object file instead: with the original's
addresses filled in, every byte has to be the same. Bazel's action graph
provides the source-to-object mapping, and each produced object file's symbol
table provides translation-unit ownership. The original ELF supplies stable
addresses and sizes for the address map.
"""

from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import json
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from scripts.lib.bazel_actions import bazel_link_inputs, bazel_units

SHARED = Path(__file__).resolve().parent / "decomp-tools"
if not (SHARED / "compare/elf.py").is_file():
    raise SystemExit("scripts/decomp-tools is empty or old; run: git submodule update --init")
sys.path.append(str(SHARED))

from compare import elf  # noqa: E402
from report import badges  # noqa: E402

SHF_ALLOC = 0x2
SHF_EXECINSTR = 0x4
SHF_WRITE = 0x1
SHT_NOBITS = 8
SHT_SYMTAB = 2
STT_FUNC = 2

# The highest score of a function that is not exact. objdiff can call one 100%
# when it only uses the wrong variable or string.
NEARLY_EXACT = 99.99


def workspace_root() -> Path:
    """Return the source workspace both under `bazel run` and direct Python."""
    bazel_workspace = os.environ.get("BUILD_WORKSPACE_DIRECTORY")
    if bazel_workspace:
        return Path(bazel_workspace).resolve()
    return Path(__file__).resolve().parents[1]


def _cstring(data: bytes, offset: int) -> str:
    end = data.find(b"\0", offset)
    if end == -1:
        end = len(data)
    return data[offset:end].decode("utf-8", errors="replace")


def read_elf32(path: Path) -> tuple[list[dict], list[dict]]:
    """Read sections and defined symbols from a 32-bit ELF file."""
    data = path.read_bytes()
    if data[:4] != b"\x7fELF" or data[4] != 1:
        raise ValueError(f"{path}: expected a 32-bit ELF file")
    byte_order = {1: "<", 2: ">"}.get(data[5])
    if byte_order is None:
        raise ValueError(f"{path}: unsupported ELF byte order")

    header = struct.unpack_from(byte_order + "HHIIIIIHHHHHH", data, 16)
    section_offset = header[5]
    section_entry_size = header[10]
    section_count = header[11]
    section_names_index = header[12]
    section_struct = struct.Struct(byte_order + "IIIIIIIIII")
    if section_entry_size < section_struct.size:
        raise ValueError(f"{path}: invalid ELF section-header size")

    sections = []
    for index in range(section_count):
        offset = section_offset + index * section_entry_size
        fields = section_struct.unpack_from(data, offset)
        sections.append(
            {
                "index": index,
                "name_offset": fields[0],
                "type": fields[1],
                "flags": fields[2],
                "address": fields[3],
                "offset": fields[4],
                "size": fields[5],
                "link": fields[6],
                "info": fields[7],
                "alignment": fields[8],
                "entry_size": fields[9],
            }
        )

    names_section = sections[section_names_index]
    names = data[
        names_section["offset"] : names_section["offset"] + names_section["size"]
    ]
    for section in sections:
        section["name"] = _cstring(names, section["name_offset"])

    symbols = []
    symbol_struct = struct.Struct(byte_order + "IIIBBH")
    for symbol_table in (
        section for section in sections if section["type"] == SHT_SYMTAB
    ):
        strings_section = sections[symbol_table["link"]]
        strings = data[
            strings_section["offset"] : strings_section["offset"]
            + strings_section["size"]
        ]
        entry_size = symbol_table["entry_size"] or symbol_struct.size
        for offset in range(
            symbol_table["offset"],
            symbol_table["offset"] + symbol_table["size"],
            entry_size,
        ):
            fields = symbol_struct.unpack_from(data, offset)
            section_index = fields[5]
            if not fields[0] or section_index >= len(sections):
                continue
            symbols.append(
                {
                    "name": _cstring(strings, fields[0]),
                    "address": fields[1],
                    "size": fields[2],
                    "type": fields[3] & 0x0F,
                    "binding": fields[3] >> 4,
                    "section_index": section_index,
                }
            )
    return sections, symbols


def bazel_target_output(root: Path, bazel: str, target: str) -> Path:
    """Resolve a target-config output without depending on the bazel-bin link."""
    result = subprocess.run(
        [
            bazel,
            "cquery",
            "--config=target",
            target,
            "--output=files",
            "--noshow_progress",
        ],
        cwd=root,
        text=True,
        capture_output=True,
        check=False,
    )
    if result.returncode:
        sys.stderr.write(result.stderr)
        raise RuntimeError(f"bazel cquery failed for {target}")
    outputs = [root / line for line in result.stdout.splitlines() if line.strip()]
    files = [output for output in outputs if output.is_file()]
    if len(files) != 1:
        raise RuntimeError(
            f"expected one built output for {target}, got {len(files)}; "
            "build //src:saga_target with --config=target first"
        )
    return files[0].resolve()


def whole_binary_report(
    root: Path, objdiff: str, original: Path, current: Path
) -> dict:
    """Run objdiff once against the two complete shared libraries."""
    with tempfile.TemporaryDirectory(prefix="saga-objdiff-") as temporary_dir:
        report_path = Path(temporary_dir) / "report.json"
        command = [
            objdiff,
            "report",
            "generate",
            "-1",
            str(original),
            "-2",
            str(current),
            "-o",
            str(report_path),
            "-f",
            "json",
        ]
        result = subprocess.run(command, cwd=root, check=False)
        if result.returncode:
            raise RuntimeError("objdiff-cli report generation failed")
        with report_path.open(encoding="utf-8") as report_file:
            return json.load(report_file)


def function_differences(original: Path, inputs: list[Path]) -> dict:
    """What differs in every original function, None when it is exact."""
    objects = [item for path in inputs for item in elf.objects(path)]
    return {
        (symbol.value, symbol.name): difference
        for symbol, difference in elf.compare(elf.Elf(original), objects)
    }


def code_measures(measures: dict, functions: list[dict]) -> dict:
    """Replace objdiff's code totals by those of ``functions``, once per address."""
    best: dict[int, dict] = {}
    for function in functions:
        other = best.setdefault(function["address"], function)
        if (function["match_percent"] or 0) > (other["match_percent"] or 0):
            best[function["address"]] = function
    exact = [function for function in best.values() if function["match_percent"] == 100]
    total = sum(function["size"] for function in best.values())
    matched = sum(function["size"] for function in exact)
    similar = sum(
        function["size"] * (function["match_percent"] or 0) for function in best.values()
    )
    return measures | {
        "fuzzy_match_percent": round(similar / total, 6),
        "total_code": str(total),
        "matched_code": str(matched),
        "matched_code_percent": round(100 * matched / total, 6),
        "total_functions": len(best),
        "matched_functions": len(exact),
        "matched_functions_percent": round(100 * len(exact) / len(best), 6),
    }


def _number(value: object) -> int:
    if isinstance(value, int):
        return value
    return int(str(value), 0)


def _section_kind(section: dict) -> str:
    if section["flags"] & SHF_EXECINSTR:
        return "exec"
    if section["type"] == SHT_NOBITS:
        return "nobits"
    if section["flags"] & SHF_WRITE:
        return "write"
    return "read"


def progress_details(measures: dict) -> str:
    """The folded README section that says what the badges count."""
    matched = int(measures.get("matched_functions", 0))
    total = int(measures.get("total_functions", 0))
    # Cut off, not rounded: 100% only when nothing is missing.
    share = f"{10000 * matched // total / 100:.2f}%" if total else "0%"
    return f"""<details>
<summary>What the numbers mean, and more detail</summary>

**The badges**

- *Fuzzy match*: the share of all code, by size, that lines up with the original. A function that differs counts for the part that matches.
- *Exact match*: the share of all code, by size, in functions without any difference. One differing instruction makes a whole function not exact, and so does the right instruction with the wrong variable, string or call. Where the linker put the function or its data does not count.

**Functions**

- **{matched:,} of {total:,}** functions match exactly ({share})
- Two names for the same function count once
- The linked libraries Ogg Vorbis and Squish are included

The score of every function: [opensaga.dev/progress](https://opensaga.dev/progress/).

</details>
"""


def update_readme(path: Path, report: dict) -> None:
    """Draw the progress badges beside the README and write their part of it."""
    measures = report.get("measures", {})
    shown = [
        badges.percent("fuzzy", "fuzzy match", measures.get("fuzzy_match_percent", 0.0)),
        badges.percent("exact", "exact match", measures.get("matched_code_percent", 0.0)),
    ]
    content = badges.replace(
        path.read_text(encoding="utf-8"), "progress", badges.images(shown)
    )
    content = badges.replace(content, "progress-details", progress_details(measures))
    badges.write(path.parent, {path.name: content, **badges.files(shown)})


def build_custom_report(
    original: Path, report: dict, units: list[dict], differences: dict
) -> dict:
    """Combine whole-binary scores, original addresses, and Bazel ownership."""
    sections, original_symbols = read_elf32(original)
    text_section = next(
        (section for section in sections if section["name"] == ".text"), None
    )
    if text_section is None:
        raise ValueError(f"{original}: no .text section")

    report_units = report.get("units", [])
    if len(report_units) != 1:
        raise ValueError(
            f"expected one whole-binary objdiff unit, got {len(report_units)}"
        )
    report_functions = report_units[0].get("functions", [])
    details_by_key: dict[tuple[int, str], list[dict]] = defaultdict(list)
    for function in report_functions:
        key = (_number(function.get("address", 0)), function["name"])
        details_by_key[key].append(function)

    symbol_units: dict[str, set[str]] = defaultdict(set)
    public_units = []
    for unit in units:
        _object_sections, object_symbols = read_elf32(unit["object_path"])
        for symbol in object_symbols:
            if symbol["type"] == STT_FUNC:
                symbol_units[symbol["name"]].add(unit["name"])
        public_units.append(
            {
                "name": unit["name"],
                "source": unit["source"],
                "object": unit["object"],
                "functions": [],
            }
        )
    units_by_name = {unit["name"]: unit for unit in public_units}

    original_functions = [
        symbol
        for symbol in original_symbols
        if symbol["type"] == STT_FUNC
        and symbol["section_index"] == text_section["index"]
        and symbol["size"]
    ]
    executable_symbols = [
        symbol
        for symbol in original_symbols
        if sections[symbol["section_index"]]["flags"] & SHF_EXECINSTR
    ]
    original_text_symbols = {
        "local": sorted(
            {symbol["name"] for symbol in executable_symbols if symbol["binding"] == 0}
        ),
        "global": sorted(
            {symbol["name"] for symbol in executable_symbols if symbol["binding"] == 1}
        ),
        "weak": sorted(
            {symbol["name"] for symbol in executable_symbols if symbol["binding"] == 2}
        ),
    }
    original_name_counts = Counter(function["name"] for function in original_functions)
    ambiguous_functions = []
    unassigned_functions = []
    records = []

    for symbol in sorted(
        original_functions, key=lambda item: (item["address"], item["name"])
    ):
        offset = symbol["address"] - text_section["address"]
        candidates = details_by_key.get((offset, symbol["name"]), [])
        detail = candidates[0] if candidates else None
        metadata = detail.get("metadata", {}) if detail else {}
        # Protobuf JSON omits scalar fields whose value is zero.
        score = detail.get("fuzzy_match_percent", 0.0) if detail is not None else None
        difference = differences[symbol["address"], symbol["name"]]
        if difference is None:
            score = 100.0
        elif score is not None:
            score = min(score, NEARLY_EXACT)
        candidate_units = sorted(symbol_units.get(symbol["name"], set()))
        record = {
            "name": symbol["name"],
            "demangled_name": metadata.get("demangled_name", symbol["name"]),
            "address": symbol["address"],
            "offset": offset,
            "size": symbol["size"],
            "match_percent": None if score is None else round(float(score), 6),
        }
        if difference is not None:
            record["difference"] = str(difference)
        records.append(record)
        ambiguous = original_name_counts[symbol["name"]] > 1 or len(candidate_units) > 1
        if ambiguous:
            record["candidate_units"] = candidate_units
            ambiguous_functions.append(record)
        elif len(candidate_units) == 1:
            units_by_name[candidate_units[0]]["functions"].append(record)
        else:
            unassigned_functions.append(record)

    for unit in public_units:
        unit["functions"].sort(
            key=lambda function: (function["address"], function["name"])
        )

    allocated_sections = [
        {
            "name": section["name"],
            "address": section["address"],
            "size": section["size"],
            "kind": _section_kind(section),
        }
        for section in sections
        if section["flags"] & SHF_ALLOC and section["size"]
    ]
    assigned_count = sum(len(unit["functions"]) for unit in public_units)
    return {
        "schema_version": 1,
        "measures": code_measures(report.get("measures", {}), records),
        "text": {
            "address": text_section["address"],
            "size": text_section["size"],
        },
        "sections": allocated_sections,
        "original_text_symbols": original_text_symbols,
        "units": public_units,
        "ambiguous_functions": ambiguous_functions,
        "unassigned_functions": unassigned_functions,
        "summary": {
            "bazel_units": len(public_units),
            "functions": len(original_functions),
            "assigned_functions": assigned_count,
            "ambiguous_functions": len(ambiguous_functions),
            "unassigned_functions": len(unassigned_functions),
        },
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--original", default="res/libTTapp.so")
    parser.add_argument(
        "--current",
        help="current binary (default: target-config output of //src:libTTapp.so)",
    )
    parser.add_argument("--output", default="matching.json")
    parser.add_argument("--readme", default="README.md")
    parser.add_argument(
        "--no-readme",
        action="store_true",
        help="do not update the progress badges and README.md",
    )
    parser.add_argument("--target", default="//src:saga_target")
    parser.add_argument("--bazel", default="bazel")
    parser.add_argument("--objdiff", default="objdiff-cli")
    args = parser.parse_args()

    root = workspace_root()
    original = (root / args.original).resolve()
    output = (root / args.output).resolve()
    readme = (root / args.readme).resolve()

    try:
        current = (
            (root / args.current).resolve()
            if args.current
            else bazel_target_output(root, args.bazel, "//src:libTTapp.so")
        )
        for binary in (original, current):
            if not binary.is_file():
                raise ValueError(f"missing binary {binary}")
        report = whole_binary_report(root, args.objdiff, original, current)
        units = bazel_units(root, args.bazel, args.target)
        inputs = bazel_link_inputs(root, args.bazel, "//src:libTTapp.so")
        differences = function_differences(original, inputs)
        custom_report = build_custom_report(original, report, units, differences)
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_text(json.dumps(custom_report, indent=2) + "\n", encoding="utf-8")
        if not args.no_readme:
            update_readme(readme, custom_report)
    except (OSError, ValueError, RuntimeError, json.JSONDecodeError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1

    summary = custom_report["summary"]
    try:
        output_display = output.relative_to(root)
    except ValueError:
        output_display = output
    readme_message = ""
    if not args.no_readme:
        try:
            readme_display = readme.relative_to(root)
        except ValueError:
            readme_display = readme
        readme_message = f" and updated {readme_display}"
    print(
        f"Wrote {summary['functions']} functions in {summary['bazel_units']} "
        f"Bazel units to {output_display}{readme_message} "
        f"({summary['ambiguous_functions']} ambiguous, "
        f"{summary['unassigned_functions']} unassigned)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
