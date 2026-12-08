#include "decomp.h"
#include "nu2api/nucore/common.h"

// The original unit constructs its six homogeneous vectors.
#include "nu2api/nucore/nuvuvec.hpp"

i32 PS2_ZMIN = 0x7fffff;
i32 PS2_REZ_W = 1280;
i32 PS2_REZ_H = 720;
i32 PS2_VCNTR_X = 640;
i32 PS2_VCNTR_Y = 360;
i32 PS2_VREZ_W = 640;
i32 PS2_VREZ_H = 224;
i32 PS2_SREZ_W = 4096;
i32 PS2_SREZ_H = 4096;
volatile i32 nuvideo_global_vbcnt = 0;

i32 ScreenDumpAviBegin(i32, char *, i32, i32, i32, i32, f32, f32, i32) {
    STUBBED();
    return 0;
}

void ScreenDumpAviEnd() {
    STUBBED();
}

i32 ScreenDumpAviFrame() {
    STUBBED();
    return 0;
}
