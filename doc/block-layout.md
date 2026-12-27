# Diagnosing block layout with GCC's own dumps

Large `-O2`/`-O3` functions can sit at a very low match percentage even when
their logic is already correct. objdiff aligns instructions by opcode and
charges 100 per inserted or deleted instruction, so if GCC lays out the basic
blocks in a different order the score collapses, sometimes to 0%. Register
differences cost only 5 each.

Block order comes from GCC 4.7's static branch prediction (`predict.c`) and
the block-reordering pass (`bb-reorder.c`). Both can print exactly why they
decided what they did, so there is no need to guess.

## 1. Spot a layout problem

Compare the order of calls in the original and current functions. Calls are a
cheap fingerprint of block order:

```sh
for so in res/libTTapp.so bazel-bin/src/libTTapp.so; do
  objdump -d --no-show-raw-insn -M intel --disassemble=MANGLED_SYMBOL "$so" |
    grep -o 'call.*<[^>+]*' | sed 's/.*<//' | c++filt > "/tmp/$(basename "$(dirname "$so")").calls"
done
diff /tmp/res.calls /tmp/src.calls
```

A block that is inline (fall-through) in one binary and moved to the cold tail
of the function in the other is a branch-probability difference.

## 2. Ask GCC why

Rebuild only the file you are working on, with extra dump flags:

```sh
mkdir -p /tmp/gcc-dumps
bazel build --config=target //src:saga_target --spawn_strategy=local \
  '--per_file_copt=^src/PATH/TO/file\.cpp$@-fdump-tree-profile_estimate-details,-fdump-rtl-bbro-details,-dumpdir,/tmp/gcc-dumps/'
```

The dump flags do not change code generation. Rebuild without them afterwards
to restore the normal action cache.

- `*.profile_estimate` lists, for every conditional block, the predictors that
  fired (`call heuristics`, `opcode values positive`, `loop iterations`, ...),
  their combined probability, and every block's frequency (`# BLOCK n freq:`).
- `*.bbro` shows how traces were built: `Possible start of next round: N
  (key: -freq)` means block N was below this round's threshold and was pushed
  towards the cold tail.

The thresholds are a fraction of the entry block's frequency. In GCC 4.7 the
exec thresholds are 50%, 20% and 5% for rounds 1 to 3. A block inline in retail
but cold in our build therefore had a higher frequency in the original.

## 3. Confirm with a probe

Wrap the suspected condition in `__builtin_expect(cond, 1)` (or `0`)
**temporarily** and rebuild. If the score jumps, that branch is the one that
differs. Never commit the probe: `check_compiler_hints` rejects it and the
layout must come from source structure.

## 4. Find the legal source form

Look for an equivalent way of writing the condition that GCC predicts the same
way the probe forced. Examples verified in `UpdatePushBlocks` on `main` (`d451096`)
(`src/legoapi/actions/movement/pushblocks.cpp`):

| Retail layout | Cause in the dump | Source change |
|---|---|---|
| `sfx` block inline after a bit test | `call heuristics: 29%` on `if (flags & 1)` guarding a call | `if (p->pushed > 0)`: the opcode-positive predictor favours the call (+2.4%) |
| Body of an 8-comparison `a && b && ... \|\| ...` inline | each comparison ~50%, body ~1/16 | `bool resettle = ...; if (resettle)` gives the body 50% (+0.6%) |
| Sign-bit test sent cold | `(i8)x < 0` is a comparison with zero, predicted false | test the bitfield (`p->knocked`) instead |
| `if/else` with even odds laid out the other way round | tie broken by source order | swap the branches (`if (!a && !b) {else-part} else {then-part}`) |

Other observations from the same function: `continue` placement had no
effect, and storing chained assignments (`a = b = 0`) in the `saga-pc` order
matters because GCC stores the right-most target first.

## Watch the size of the function

Measure the whole report, not only the function you changed. Unresolved
`GOTOFF` displacements (string literals, constants; see #125) are distances
from the GOT to `.rodata`, so they shift when the total `.text` size changes
by an amount that is not absorbed by section alignment. On the tree of #158,
whose layout lines up with retail, porting the 60.58% `UpdatePushBlocks` (174
bytes larger than the 58.80% version) moved `.text` by 0xc0, shifted those
displacements by 0x40 and cost 697 exactly matched functions. A gain in one
function that changes its size can be a net loss until the function reaches
its retail size.

## Limits

This method fixes block order. Remaining differences in register choice and
stack slots come from IRA (`-fdump-rtl-ira`) and are much harder to steer by
hand.
