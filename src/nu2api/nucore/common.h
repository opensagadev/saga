#pragma once

#include <stddef.h>
#include <stdint.h>
#ifdef HOST_BUILD
#include <sys/types.h>
#ifdef _WIN32
// POSIX libc entry points supplied by the Windows platform layer.
#ifdef __cplusplus
extern "C" {
#endif
    long lrand48(void);
    void srand48(long seed);
#ifdef __cplusplus
}
#endif
#endif
#endif

// Fixed-width types for convenience.
#include "nu2api/nucore/fixed_width.h"

#ifdef __ANDROID__
// The original engine's common header pulled in the socket headers on Android;
// <netinet/in.h> defines static in6addr_any/in6addr_loopback constants that
// every unoptimised unit emits.
#include <netinet/in.h>
#endif

#include "nu2api/nucore/nuclz.h"

// This is a bit of a hack. It allows us to represent parameters representing
// sizes in a way that's a bit more future-proof while retaining compatibility
// with mangled symbol names, signedness, and width in the NDK-based build. Why
// not just use `size_t` and `ssize_t`? Because `ssize_t` is `long` and so
// mangled symbol names come out wrong.
typedef size_t usize;
#ifdef HOST_BUILD
#include <stdlib.h>
typedef ssize_t isize;
#else
typedef int32_t isize;
#endif

// Ensure that floating-point types are of the expected width.
typedef float f32;
typedef double f64 SAGA_I386_ALIGN;
#ifdef __cplusplus
static_assert(sizeof(f32) == 4, "f32 is not 4 bytes");
static_assert(sizeof(f64) == 8, "f64 is not 8 bytes");
#endif

#define MAX(a, b) (a) > (b) ? (a) : (b)
#define MIN(a, b) (a) < (b) ? (a) : (b)
#define CLAMP(value, min, max) MIN(MAX((value), (min)), (max))

#define ALIGN(value, alignment) (((value) + alignment - 1) & -alignment)

// Buffers that the original engine aligned to a 128-byte cache line (the
// console DMA granularity). Only the few buffers that are 128-byte aligned in
// the original binary use it.
#define CACHELINE_ALIGNED __attribute__((aligned(128)))

// Matrices that the original engine aligned to a 16-byte quadword (the VU0
// register width). Only the few declarations that are 16-byte aligned in the
// original binary use it.
#define QUADWORD_ALIGNED __attribute__((aligned(16)))

// Matrix buffers that the original engine aligned to a 32-byte octaword (two
// VU0 quadwords). Only the few stack locals that are 32-byte aligned in the
// original binary use it.
#define OCTAWORD_ALIGNED __attribute__((aligned(32)))

#define SIZEOF_BITS(type) ((i32)(sizeof(type) * 8))

// In the original engine, `variptr_u` is a union of a wide variety of pointer
// types from various parts of the engine. This allows for convenient casting of
// buffer memory to the desired resulting allocated type, but we choose to omit
// it, as it is cumbersome and matching results can be achieved without the full
// union.
typedef union variptr_u {
    void *void_ptr;
    char *char_ptr;
    i16 *i16_ptr;
    u8 *u8_ptr;
    u32 *u32_ptr;
    f32 *f32_ptr;
    struct numtx_s *mtx_ptr;
    usize addr;
} VARIPTR;

#ifndef HOST_BUILD
#define thread_local __thread // NOLINT
#endif

#ifndef __cplusplus
#define alignof _Alignof // NOLINT
#endif

#define BUFFER_ALLOC(buffer_ptr, size, align)                                                                          \
    ({                                                                                                                 \
        void *ptr = (void *)ALIGN((usize)(*(void **)buffer_ptr), (align));                                             \
        *(void **)(buffer_ptr) = (void *)((usize)ptr + (size));                                                        \
        ptr;                                                                                                           \
    })
#define BUFFER_ALLOC_T(buffer_ptr, T) (T *)BUFFER_ALLOC((void **)(buffer_ptr), sizeof(T), alignof(T))
#define BUFFER_ALLOC_ARRAY(buffer_ptr, count, T)                                                                       \
    (T *)BUFFER_ALLOC((void **)(buffer_ptr), sizeof(T) * (count), alignof(T))
