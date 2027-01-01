# saga

<!-- progress -->
<img src="docs/badges/fuzzy.svg" alt="fuzzy match: 89.405%" width="194" height="28"> <img src="docs/badges/exact.svg" alt="exact match: 46.857%" width="194" height="28"> <img src="docs/badges/executable.svg" alt="whole exe match: 11.706%" width="226" height="28"> <img src="docs/badges/functions.svg" alt="functions matched: 10,583 / 13,043" width="294" height="28"> [![build](https://img.shields.io/github/actions/workflow/status/opensagadev/saga/build-bazel.yaml?branch=main&style=for-the-badge&label=build)](https://github.com/opensagadev/saga/actions/workflows/build-bazel.yaml)

<details>
<summary>What the numbers mean</summary>

- **Fuzzy match**: the share of the original's code and data, by size, that lines up with ours. A function or variable that differs counts for the part that is the same, one that is not written for nothing.
- **Exact match**: 2,440,083 of 5,207,533 bytes of code and data are in functions and variables that are the original's byte for byte, addresses included. One differing byte and the whole function or variable does not count. Code alone: 41.30%, data alone: 95.58%.
- **Whole exe match**: 922,813 of 7,883,289 bytes of the linked program are the same as the original's at the same place in the file. It stays low until the end: what is missing or has another size moves everything behind it to another place.
- **Functions**: 10,583 of 13,043 are exact, 2,455 are written but not exact, 5 are not written. 317 of them are from the libraries that the original is linked with, such as the C runtime; 296 of those are exact.
- Not counted are the bytes that only align the next function or variable, and the tables that the linker makes.

</details>
<!-- /progress -->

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

## Contributing

Read the [development guide](doc/development.md) for setup, building and the matching workflow before your
first change. What holds in every opensaga repo is in the organization's
[CONTRIBUTING.md](https://github.com/opensagadev/.github/blob/main/CONTRIBUTING.md).

## Legal

saga is an independent educational and preservation project. Copyrighted game
assets are not distributed. The original game remains the property of its owners.
