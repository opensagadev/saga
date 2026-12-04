#pragma once

// VU0 operand types.
//
// The PS2 VU0 routines (NuMtxMulVU0, NuVec4MtxTransformVU0, ...) work on
// quadwords, so their local operands must be 16-byte aligned. The x86 port
// keeps that requirement for its SSE implementation: each local operand starts
// with an empty array of __m128 quadwords, which only supplies the alignment.
// Only locals use these types: NUMTX, NUVEC and NUVEC4 stay 4-byte aligned
// inside structures.

#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numath/nuvec4.h"

#if defined(__SSE__)
#include <xmmintrin.h>
typedef __m128 NUQWORD;
#else
// Builds without SSE only need the storage, not the alignment.
typedef struct nuqword_s {
    f32 lane[4];
} NUQWORD;
#endif

typedef struct nuvu0mtx_s {
    NUQWORD rows[0];
    NUMTX mtx;
} NUMTXVU0;

typedef struct nuvu0vec_s {
    NUQWORD qword[0];
    NUVEC vec;
} NUVECVU0;

typedef struct nuvu0vec4_s {
    NUQWORD qword[0];
    NUVEC4 vec;
} NUVEC4VU0;
