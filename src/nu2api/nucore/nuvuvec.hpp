#pragma once

#include "nu2api/nucore/nuvuvectype.hpp"
#include "nu2api/numath/numtx.h"

// The original static initializers set the homogeneous component to one.
static const VuVec VuVec_X{1, 0, 0, 1};
static const VuVec VuVec_Y{0, 1, 0, 1};
static const VuVec VuVec_Z{0, 0, 1, 1};

static const VuVec VuVec_Up{0, 1, 0, 1};
static const VuVec VuVec_Down{0, -1, 0, 1};

static const VuVec VuVec_Zero{0, 0, 0, 1};

extern "C" {
    // Matrix helpers: an -O0 unit gets a local copy only when it calls them
    // (VuVecMtxMul in nucamera.c and rtl.c, VuMtxTranspose in nudlist_android.c).
    static inline void VuVecMtxMul(NUVEC *out, NUVEC *v, NUMTX *m) {
        NuVecMtxTransform(out, v, m);
    }

    static inline void VuMtxTranspose(f32 dst[4][4], f32 src[4][4]) {
        NuMtxTranspose(reinterpret_cast<NUMTX *>(&dst[0][0]), reinterpret_cast<NUMTX *>(&src[0][0]));
    }
}
