# saga

<!-- progress -->
<img src="docs/badges/fuzzy.svg" alt="fuzzy match: 88.720%" width="194" height="28"> <img src="docs/badges/exact.svg" alt="exact match: 41.372%" width="194" height="28"><!-- /progress -->
[![build](https://img.shields.io/github/actions/workflow/status/opensagadev/saga/build-bazel.yaml?branch=main&style=for-the-badge&label=build)](https://github.com/opensagadev/saga/actions/workflows/build-bazel.yaml)

<!-- progress-details -->
<details>
<summary>What the numbers mean, and more detail</summary>

**The badges**

- *Fuzzy match*: the share of all code, by size, that lines up with the original. A function that differs counts for the part that matches.
- *Exact match*: the share of all code, by size, in functions without any difference. One differing instruction makes a whole function not exact, and so does the right instruction with the wrong variable, string or call. Where the linker put the function or its data does not count.

**Functions**

- **10,583 of 13,043** functions match exactly (81.13%)
- Two names for the same function count once
- The linked libraries Ogg Vorbis and Squish are included

The score of every function: [opensaga.dev/progress](https://opensaga.dev/progress/).

</details>
<!-- /progress-details -->

**saga** is a matching decompilation of the Android x86 release of
*LEGO Star Wars: The Complete Saga*.

The goal of this project is to recreate readable source code that compiles into
the exact same machine code as the original game. This allows us to guarantee
that we have identical behavior to the original.

Once complete, this decompilation is planned to serve as the foundation for
[saga64](https://github.com/opensagadev/saga64), a more modern, portable version of the game.

Visit [opensaga.dev](https://opensaga.dev/) to learn more about the project,
[follow its progress](https://opensaga.dev/progress/), or
[try the experimental web build](https://opensaga.dev/play/) with your own game files.

See [CONTRIBUTING.md](CONTRIBUTING.md) for setup instructions and development workflows.

## Legal

saga is an independent educational and preservation project. Copyrighted game
assets are not distributed. The original game remains the property of its owners.
