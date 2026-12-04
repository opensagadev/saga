#include "nu2api/nucore/hashedkey.hpp"

// The original emits Set as a vague-linkage out-of-line copy (0x446b20, 94
// bytes, in the MechInputTouchContextTasks unit). An inline in-class
// definition gets inlined into every key constructor by GCC 4.7's early
// inliner (estimated growth 10 <= early-inlining-insns), unlike retail's 19
// calls, so it stays an ordinary out-of-line definition here.
void HashedKey::Set(const char *name) {
    if (name == NULL) {
        value = 0;
        return;
    }
    u32 hash = 0x811c9dc5;
    for (; *name != '\0'; ++name) {
        u32 character = static_cast<i8>(*name);
        const u32 multiplied_hash = hash * 0x1000193;
        hash = (character - 'a' < 26 ? character - ('a' - 'A') : character) ^ multiplied_hash;
    }
    value = hash;
}
