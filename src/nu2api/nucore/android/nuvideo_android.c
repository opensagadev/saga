#include "decomp.h"
#include "nu2api/nucore/nuvideo.h"

// The original unit constructs its six homogeneous vectors.
#include "nu2api/nucore/nuvuvec.hpp"

volatile i32 nuvideo_global_vbcnt = 0;

void NuVideoSetBrightnessPS() {
}

void NuVideoSetSwapModePS(NUVIDEO_SWAPMODE video_swap_mode) {
}

i32 NuVideoGetAspectPS(void) {
    return 3;
}
