// Original translation unit reconstructed from the reference address map.
// The reference links this small unit first, ahead of ios_device: its only
// function, NuIOS_ShouldUseMSAA, is the first function in .text and its only
// variable, g_renderCallbackStartCount, is alone at the start of .bss, with
// ios_device's 32-byte aligned .bss following at +0x20. Both symbols sit
// together in the reference symbol table, ahead of ios_device's. It has no
// constructor, so the file name is not recorded.

#include "nu2api/nuandroid/ios_graphics.h"

i32 g_renderCallbackStartCount;

i32 NuIOS_ShouldUseMSAA(void) {
    return 0;
}
