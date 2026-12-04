#pragma once

// VU0 operand types.
//
// The PS2 VU0 routines (NuMtxMulVU0, NuVec4MtxTransformVU0, ...) work on
// quadwords, so their local operands must be 16-byte aligned. The x86 port
// keeps that requirement for its SSE implementation by overlaying each local
// operand with __m128 quadwords. Only locals use these types: NUMTX, NUVEC
// and NUVEC4 stay 4-byte aligned inside structures.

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

typedef union nuvu0mtx_u {
    NUMTX mtx;
    NUQWORD rows[4];
} NUMTXVU0;

typedef union nuvu0vec_u {
    NUVEC vec;
    NUQWORD qword;
} NUVECVU0;

typedef union nuvu0vec4_u {
    NUVEC4 vec;
    NUQWORD qword;
} NUVEC4VU0;
