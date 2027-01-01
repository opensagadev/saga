# Repository scripts

> Agent/reference document. Human commands and workflows are in
> [`doc/development.md`](../doc/development.md).

Use Bazel labels for Python tools whenever one is available. Those labels run
with the Python 3.12.12 toolchain pinned in `MODULE.bazel`; direct `python3`
commands use the host interpreter instead.

## Automated path

The configured Git hook has one short call chain:

```text
git commit
  -> .githooks/pre-commit
  -> bazel run //scripts:pre_commit
  -> Bazel-provided clang-format -i (staged C/C++ files under src/)
  -> git diff --cached --check
  -> bazel test //scripts/checks:checks
  -> bazel run --config=native //scripts/checks:check_forward_declarations
  -> bazel build --config=<mode> //src:clang_tidy_<mode>
  -> bazel build --config=target //src:saga_target
  -> bazel run //scripts/checks:check_symbols
  -> bazel run //scripts:generate_bazel_objdiff_report
```

Formatter changes to staged files are staged automatically. A staged source
with additional unstaged edits stops the hook before formatting; unrelated
unstaged and untracked files are untouched. The binary-dependent
steps are skipped when the locally supplied `res/libTTapp.so` is absent. The
hook writes and automatically stages `matching.json`, `docs/badges/` and the
marked part of `README.md`. Unsupported clang-tidy modes are omitted: macOS has no
native mode, and Apple Silicon has no direct target mode.
The standalone website and Pages deployment live in
[opensaga.dev](https://github.com/opensagadev/opensaga.dev). That repository
consumes the committed report and builds the WASM target through a pinned
Saga submodule. Templates, styling, and browser applications are owned there.

## Current tools

| Tool | Invocation | Purpose and dependencies |
|---|---|---|
| `generate_bazel_objdiff_report.py` | `bazel run //scripts:generate_bazel_objdiff_report` | Generates the matching data and the README's three numbers: fuzzy, exact and whole exe. Scores come from external `objdiff-cli`, exact functions and variables from `decomp-tools/compare/elf.py`, the numbers from `compare/share.py` and `compare/layout.py` there, sources and link inputs from Bazel; writes `matching.json`, `docs/badges/` and the marked part of `README.md`. |
| `generate_objdiff_gui_config.py` | `bazel run //scripts:generate_objdiff_gui_config` | Generates the ignored root `objdiff.json` for the completely optional visual objdiff GUI, with one source/object unit per Bazel compile action. Builds the target and configures GUI rebuilds through Bazel; it is not part of reports, hooks, or CI. |
| `objdiff-cli.py` | `bazel run //scripts:objdiff_cli -- SYMBOL` | Primary compact diff for one symbol. Calls external `objdiff-cli` and resolves the target-config library through Bazel. |
| `decomp-tools/` | see its README | Git submodule with the tools shared by several decompilations. saga uses `report/matching_diff.py` (`bazel run //scripts:matching_diff -- OLD.json NEW.json`), the pull request report of changed function scores, `compare/elf.py`, which finds the exact functions and variables and says what the others get wrong, `compare/share.py` and `compare/layout.py`, which count, and `report/`, which writes `matching.json` and the README's numbers. `decomp.py` runs its source tools, and `//scripts/checks:checks` uses two of them. Fetch it with `git submodule update --init`; no build needs it. |
| `tu_layout.py` | `bazel run //scripts:tu_layout [-- --unit src/PATH.cpp]` | Compares current source ownership in the committed `matching.json` with the original's contiguous per-translation-unit `.text` layout and lists fragmented units and stray functions. Standard library only; needs neither a build nor the original binary. |
| `wasm_server.py` | `bazel run --config=wasm //scripts:wasm_server` | Serves the minimal Bazel WASM host shell and optional local OBB with isolation headers. Standard library only. |

## Checks and launchers

- `scripts/checks/` contains source-only Bazel tests, the post-build
  symbol check, and their support data. See
  [`checks/README.md`](checks/README.md).
- `scripts/lib/` contains import-only Python libraries. Its modules are
  `py_library` dependencies and have no `bazel run` target. The matching report
  and GUI config generator share their Bazel source/object query here.
- `.githooks/pre-commit` only locates the workspace and enters Bazel;
  the cross-platform `pre_commit.py` Bazel target owns the actual hook sequence.
- `src/host/harness/run_native.sh` backs `//src:run_native`, restores the
  directory where `bazel run` was invoked, and then executes `saga_native`.
- `src/host/harness/programs/make_capture_montage.sh` is a standalone diagnostic helper
  that calls ImageMagick `montage` and writes a capture contact sheet.

## Provenance of the current layout

The report generator, Bazel pre-commit runner and native run wrapper are new in the current
Bazel/report work. The checks themselves are existing tools moved under
`scripts/checks/`; their logic is retained, with Bazel-run path handling added
where needed. `objdiff-cli.py` and `wasm_server.py` are existing tools extended
for the new Bazel workflow. The remaining tools are older, manual utilities
retained for their narrower use cases.
