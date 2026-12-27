"""Read source-to-object mappings and link inputs from Bazel's C++ actions."""

from pathlib import Path
import shlex
import subprocess
import sys


def _argument_after(arguments: list[str], option: str) -> str | None:
    try:
        return arguments[arguments.index(option) + 1]
    except (ValueError, IndexError):
        return None


def _action_commands(root: Path, bazel: str, query: str) -> list[list[str]]:
    """Return the command line of every action that ``query`` finds."""
    result = subprocess.run(
        [
            bazel,
            "aquery",
            "--config=target",
            query,
            "--output=commands",
            "--noshow_progress",
        ],
        cwd=root,
        text=True,
        capture_output=True,
        check=False,
    )
    if result.returncode:
        sys.stderr.write(result.stderr)
        raise RuntimeError("bazel aquery failed")
    try:
        return [shlex.split(line) for line in result.stdout.splitlines()]
    except ValueError as error:
        raise RuntimeError(f"could not parse Bazel action: {error}") from error


def bazel_link_inputs(root: Path, bazel: str, library: str) -> list[Path]:
    """Return the object files and static libraries linked into ``library``, in link order."""
    commands = _action_commands(root, bazel, f'mnemonic("CppLink", {library})')
    if len(commands) != 1:
        raise RuntimeError(f"expected one link action for {library}, got {len(commands)}")
    arguments = commands[0]
    output_base = Path(
        subprocess.run(
            [bazel, "info", "output_base", "--noshow_progress"],
            cwd=root,
            text=True,
            capture_output=True,
            check=True,
        ).stdout.strip()
    )

    def locate(name: str) -> Path:
        # Bazel links external/ into its execution root only while an action needs it.
        return (output_base if name.startswith("external/") else root) / name

    # The compiler adds these two itself, so they are not on the command line.
    compiler = locate(arguments[0])
    sysroot = next(
        option.removeprefix("--sysroot=")
        for option in arguments
        if option.startswith("--sysroot=")
    )
    implicit = [
        subprocess.run(
            [compiler, f"--sysroot={locate(sysroot)}", f"-print-file-name={name}"],
            text=True,
            capture_output=True,
            check=True,
        ).stdout.strip()
        for name in ("crtbegin_so.o", "libgcc.a")
    ]
    given = [name for name in arguments[1:] if name.endswith((".o", ".lo", ".a"))]
    inputs = [Path(implicit[0]), *map(locate, given), Path(implicit[1])]
    for path in inputs:
        if not path.is_file():
            raise RuntimeError(f"missing link input {path}; build {library} first")
    return inputs


def bazel_units(root: Path, bazel: str, target: str) -> list[dict]:
    """Return built source/object pairs for ``target`` C++ compile actions."""
    query = f'mnemonic("CppCompile", deps({target}))'

    source_root = (root / "src").resolve()
    units = []
    seen_sources = set()
    for arguments in _action_commands(root, bazel, query):
        source_arg = _argument_after(arguments, "-c")
        object_arg = _argument_after(arguments, "-o")
        if source_arg is None or object_arg is None:
            continue
        source = Path(source_arg)
        source_abs = source.resolve() if source.is_absolute() else (root / source).resolve()
        try:
            relative_source = source_abs.relative_to(source_root)
        except ValueError:
            continue
        if relative_source in seen_sources:
            raise RuntimeError(f"multiple Bazel compile actions for src/{relative_source}")
        seen_sources.add(relative_source)

        object_path = Path(object_arg)
        object_abs = object_path if object_path.is_absolute() else root / object_path
        if not object_abs.is_file():
            raise RuntimeError(
                f"missing Bazel object for src/{relative_source}: {object_arg}; "
                "build //src:saga_target first"
            )
        units.append(
            {
                "name": f"{relative_source.as_posix()}.o",
                "source": f"src/{relative_source.as_posix()}",
                "object": object_path.as_posix(),
                "object_path": object_abs,
            }
        )
    if not units:
        raise RuntimeError("Bazel query returned no src/ compile actions")
    return sorted(units, key=lambda unit: unit["name"])
