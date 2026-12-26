#!/usr/bin/env python3
"""The source tools shared with other games (scripts/decomp-tools, a submodule) for this repository.

    python3 scripts/decomp.py duplicates                  # types defined more than once
    python3 scripts/decomp.py hints                       # branch hints and optimization attributes
    python3 scripts/decomp.py oddscan [--list --class NAME]   # an inventory of odd source forms
    python3 scripts/decomp.py rename LIST.csv             # rename identifiers across the tree

The tools that need libclang arguments (castscan, declscan, layoutcheck, magicnames, sizeofnames, standalone) are not
set up here.
"""
from pathlib import Path
import sys

HERE = Path(__file__).absolute().parent
if not (HERE / "decomp-tools/source").is_dir():
    raise SystemExit("scripts/decomp-tools is empty or old; run: git submodule update --init")
sys.path[:0] = [str(HERE.parent), str(HERE / "decomp-tools")]
import source  # noqa: E402
from source import project  # noqa: E402

from scripts.lib.ndk_tools import find_ndk_tool  # noqa: E402


class Saga(project.Project):
    root = HERE.parent
    build = root / ".cache/decomp-tools"
    run = "python3 scripts/decomp.py"
    type_annotations = ("SAGA_HOST_PACKED_ALIGN4",)

    def nm(self):
        return find_ndk_tool("nm")


if __name__ == "__main__":
    sys.exit(source.run(Saga()))
