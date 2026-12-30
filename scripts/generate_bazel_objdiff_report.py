#!/usr/bin/env python3
"""Generate matching.json and the README's numbers from the two complete binaries.

matching.json has the format and the three numbers that all games of
decomp-tools share: fuzzy, exact and whole exe (its README says what they count).
objdiff scores every function with one comparison of the two libraries. Whether
a function or variable is exact comes from its object file instead: with the
original's addresses filled in, every byte has to be the same. Bazel's action graph
provides the source-to-object mapping, and each produced object file's symbol
table provides translation-unit ownership. The original ELF supplies stable
addresses and sizes for the address map.
"""

from __future__ import annotations

import argparse
from collections import defaultdict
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

from compare import elf, layout, share  # noqa: E402
from report import badges, matching, readme  # noqa: E402

SHF_ALLOC = 0x2
SHF_EXECINSTR = 0x4
SHF_WRITE = 0x1
SHT_NOBITS = 8
SHT_SYMTAB = 2

# The highest score of a function that is not exact. objdiff can call one 100%
# when it only uses the wrong variable or string.
NEARLY_EXACT = 99.99

BUILD_BADGE = (
    "[![build](https://img.shields.io/github/actions/workflow/status/opensagadev/saga/"
    "build-bazel.yaml?branch=main&style=for-the-badge&label=build)]"
    "(https://github.com/opensagadev/saga/actions/workflows/build-bazel.yaml)"
)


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


def library_name(path: Path) -> str | None:
    """``libvorbis.a:mdct.o`` for an object of a linked library, None for one of src/."""
    archive = path.parent.name
    if not archive.endswith((".a", ".lo")):
        return f"NDK:{path.name}"
    name = archive.rpartition(".")[0].removeprefix("libsaga_target_").removeprefix("lib")
    ours = archive.startswith("libsaga_target_") and name != "squish"
    return None if ours else f"lib{name}.a:{path.name}"


def symbol_owners(objects: list, units: list[dict]) -> dict:
    """``{(type, name): {source or library object}}`` of what the linked objects define."""
    owners: dict[tuple[int, str], set[str]] = defaultdict(set)
    linked = [(library_name(item.path), item) for item in objects]
    own = [(unit["source"], elf.Elf(unit["object_path"])) for unit in units]
    for owner, item in [*own, *((name, item) for name, item in linked if name)]:
        for symbol in item.symbols:
            if symbol.type in (elf.FUNC, elf.OBJECT) and symbol.section:
                owners[symbol.type, symbol.name].add(owner)
    return owners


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


def update_readme(path: Path, report: dict) -> None:
    """Write the badges and what they mean, as every game of decomp-tools has them."""
    text = path.read_text(encoding="utf-8")
    badges.write(path.parent, readme.files(text, report["progress"], BUILD_BADGE, stamped=False))


def merge_aliases(rows: list[dict]) -> list[dict]:
    """One row per address. GCC gives some functions two names; the better row stays."""
    best: dict[str, dict] = {}
    for row in rows:
        other = best.setdefault(row["address"], row)
        if other is row:
            continue
        kept, dropped = (row, other) if row["objdiff_percent"] > other["objdiff_percent"] else (other, row)
        kept["aliases"] = sorted({*kept.get("aliases", ()), *dropped.pop("aliases", ()), dropped["symbol"]})
        best[row["address"]] = kept
    return [best[address] for address in sorted(best)]


def build_custom_report(
    original: Path, current: Path, report: dict, units: list[dict], objects: list
) -> dict:
    """Combine scores, original addresses, and Bazel ownership into matching.json."""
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
    details = {}
    for function in report_units[0].get("functions", []):
        details.setdefault((_number(function.get("address", 0)), function["name"]), function)

    executable_symbols = [
        symbol
        for symbol in original_symbols
        if sections[symbol["section_index"]]["flags"] & SHF_EXECINSTR
    ]
    original_text_symbols = {
        kind: sorted(
            {symbol["name"] for symbol in executable_symbols if symbol["binding"] == binding}
        )
        for binding, kind in enumerate(("local", "global", "weak"))
    }

    owners = symbol_owners(objects, units)
    linked = elf.Elf(original)
    places: dict[tuple[int, str], set[int]] = defaultdict(set)
    for symbol in linked.symbols:
        if symbol.size:
            places[symbol.type, symbol.name].add(symbol.value)

    def row(symbol, difference, score: float, name: str) -> dict:
        found = sorted(owners.get((symbol.type, symbol.name), ()))
        certain = len(found) == 1 and len(places[symbol.type, symbol.name]) == 1
        status = (
            "exact" if difference is None
            else "unwritten" if difference.kind == "missing"
            else "different"
        )
        result = {
            "name": name,
            "symbol": symbol.name,
            "address": f"{symbol.value:#010x}",
            "units": found if certain else [],
            "target_size": symbol.size,
            "exact_match": status == "exact",
            "status": status,
            "objdiff_percent": {"exact": 100.0, "unwritten": 0.0}.get(status, round(score, 6)),
        }
        if status == "different":
            result["difference"] = str(difference)
        if found and not certain:
            result["candidate_units"] = found
        return result

    functions = []
    for symbol, difference in elf.compare(linked, objects):
        detail = details.get((symbol.value - text_section["address"], symbol.name), {})
        # Protobuf JSON omits scalar fields whose value is zero.
        score = min(float(detail.get("fuzzy_match_percent", 0.0)), NEARLY_EXACT)
        name = detail.get("metadata", {}).get("demangled_name", symbol.name)
        functions.append(row(symbol, difference, score, name))
    functions = merge_aliases(functions)

    variables, literals = elf.compare_data(linked, objects)
    data = [
        row(symbol, difference, score, symbol.name)
        for symbol, difference, score in variables
    ] + [
        {
            "name": "literal",
            "symbol": "",
            "address": f"{address:#010x}",
            "units": [],
            "target_size": size,
            "exact_match": True,
            "status": "exact",
            "objdiff_percent": 100.0,
        }
        for address, size in literals
    ]
    data = merge_aliases(data)

    program = elf.program(linked)
    libraries = {
        int(function["address"], 0)
        for function in functions
        if (names := function["units"] or function.get("candidate_units"))
        and not any(name.startswith("src/") for name in names)
    }
    whole = layout.executable(original.read_bytes(), current.read_bytes())
    return {
        "format_version": 4,
        "program": program,
        "functions": functions,
        "data": data,
        "progress": share.progress(program, functions, data, (), libraries, whole),
        "sections": [
            {
                "name": section["name"],
                "address": section["address"],
                "size": section["size"],
                "kind": _section_kind(section),
            }
            for section in sections
            if section["flags"] & SHF_ALLOC and section["size"]
        ],
        "original_text_symbols": original_text_symbols,
        "units": [
            {key: unit[key] for key in ("name", "source", "object")} for unit in units
        ],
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
        objects = [item for path in inputs for item in elf.objects(path)]
        custom_report = build_custom_report(original, current, report, units, objects)
        output.parent.mkdir(parents=True, exist_ok=True)
        matching.write_committed(output, custom_report)
        if not args.no_readme:
            update_readme(readme, custom_report)
    except (OSError, ValueError, RuntimeError, json.JSONDecodeError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1

    done = custom_report["progress"]
    print(
        f"{done['exact_functions']} of {done['functions']} functions exact; "
        f"fuzzy {done['fuzzy_coverage_percent']:.3f}%, exact {done['exact_match_percent']:.3f}% "
        f"of code and data, whole exe {done['executable_match_percent']:.3f}%"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
