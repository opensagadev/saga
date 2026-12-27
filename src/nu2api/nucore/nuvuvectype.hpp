#pragma once

#include "decomp.h"
#include "nu2api/numath/nuvec.h"

struct _vuv_s {
    union {
        struct {
            f32 x;
            f32 y;
            f32 z;
            f32 w;
        };
        NUVEC xyz;
    };

    _vuv_s() {
    }
};

// Retail emits a local copy of this helper in every unit that includes this header.
extern "C" {
    static void VuVecSet(_vuv_s *out, f32 x, f32 y, f32 z, f32 w) {
        out->x = x;
        out->y = y;
        out->z = z;
        out->w = w;
    }
}

class VuVec : public _vuv_s {
  public:
    VuVec() {
    }

    VuVec(f32 x, f32 y, f32 z, f32 w) {
        VuVecSet(this, x, y, z, w);
    }
};
DECOMP_ASSERT(sizeof(_vuv_s) == 0x10, "_vuv_s size");
DECOMP_ASSERT(sizeof(VuVec) == 0x10, "VuVec size");
DECOMP_ASSERT(offsetof(VuVec, xyz) == 0, "VuVec three-dimensional view offset");
DECOMP_ASSERT(offsetof(VuVec, w) == 0xc, "VuVec fourth component offset");
