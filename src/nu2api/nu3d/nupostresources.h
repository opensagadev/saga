#pragma once

#include "nu2api/nucore/common.h"
#include "decomp.h"

struct nueffecttex_s {
    i16 unknown_00;
    i16 width, height;
    u8 unknown_06[14];
};
DECOMP_ASSERT(sizeof(nueffecttex_s) == 20, "nueffecttex_s size");
struct nuframebuffer_s;

struct NuProxyAttachment {
    nueffecttex_s *texture;
    i32 kind;
    bool enabled, resolved;
    u8 padding[2];

    NuProxyAttachment() : texture(NULL), kind(0), enabled(true), resolved(true) {
    }
};
using NuProxyBuffer = NuProxyAttachment;
DECOMP_ASSERT(sizeof(NuProxyBuffer) == 12, "NuProxyBuffer size");

extern "C" {
    void NuFramebufferInitEx(u32 flags, u32 format, VARIPTR *buffer, VARIPTR buffer_end);
    nuframebuffer_s *NuFramebufferCreate(void);
    void NuFramebufferDestroy(nuframebuffer_s *);
    void NuFramebufferAttachTex2D(nuframebuffer_s *, i32, nueffecttex_s *, i32);
    void NuFramebufferBind(nuframebuffer_s *);
    nuframebuffer_s *NuFramebufferGetBound(void);
    nuframebuffer_s *NuFramebufferGetDefault(void);
    nuframebuffer_s *NuFramebufferGetFrontBuffer(void);
    void *NuFramebufferGetBackBuffer(void);
    nuframebuffer_s *NuFramebufferGetObject(i32);
    nueffecttex_s *NuFramebufferGetAttachedTex(nuframebuffer_s *, i32, i32 *, i32 *);
    i32 NuFramebufferGetWidth(nuframebuffer_s *);
    i32 NuFramebufferGetHeight(nuframebuffer_s *);
    i32 NuFramebufferGetSamples(nuframebuffer_s *);
    void NuFramebufferDrawBuffers(void);
    void NuFramebufferResolve(i32, bool);
    void NuFramebufferResolveAll(bool);
    void NuFramebufferResolveMultisample(i32);
    void NuFramebufferEnableGuards(nuframebuffer_s *, bool);
    void NuFramebufferCopyTex2D(i32, nueffecttex_s *, i32, i32, i32, i32, i32);
    void NuFramebufferSwapBuffers(void);
    void NuFramebufferClear(u32 clear_flags, u32 colour);
    void NuFramebufferSetClearColor(void);
    nueffecttex_s *NuEffectTexCreate2D(i32, i32, i32, i32, i32);
    void NuEffectTexGetDimension(nueffecttex_s *, i32, i32 *, i32 *);
    nueffecttex_s *NuEffectTexGetEffectFromNative(i32 tex_id);
    void NuEffectTexLockVP(void *, void *);
    void NuEffectTexUnlockVP(void);
    void NuEffectTexMapNative(nueffecttex_s *texture);
    void NuRenderContextSetViewport(i32, i32, i32, i32);
}

void NuFramebuffer360BeginZPass(i32);
void NuFramebuffer360EndZPass(void);
bool NuFramebuffer360HasZPass(void);
i32 NuFramebuffer360GetTileCount(nuframebuffer_s *);

// A macro rather than an inline function: the original filters inline the
// resolve at each call site, where the guarded call is predicted cold.
#define NU_POST_RESOLVE(proxy)                                     \
    do {                                                           \
        if (!(proxy)->resolved) {                                  \
            NuFramebufferResolve((proxy)->kind, (proxy)->enabled); \
            (proxy)->resolved = true;                              \
        }                                                          \
    } while (0)
