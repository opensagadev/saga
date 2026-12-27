#include "decomp.h"
#include "nu2api/nucore/nuvuvec.hpp"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nu3d/android/nutex_android.h"
#include "nu2api/nu3d/ShaderManagerOpenGL.h"
#include "gamelib/util/CRC16.h"
#include "gamelib/util/gamelib_util_types.h"
#include <new>
/*
 * Shader manager.
 *
 * Faithful, readable reimplementation of the original iOS shader manager.
 * The original built shader keys from a 104-byte material block hashed with
 * a CRC-16 pair, remapped them through redirect tables and cached compiled
 * GL programs in a fixed-size slot array.
 *
 * This file keeps the same hashing, remapping and caching behaviour but
 * presents it as ordinary C++: named constants, typed storage helpers and
 * linear control flow instead of goto/union tricks and hex-offset comments.
 */

#include "nushader_plain.h"
#include "nu2api/nu3d/nu2api_nu3d_types.h"
#include "nushader.h"
#include "nushader_internal.h"
#include "nu2api/nu3d/nutex.h"
#include "nu2api/nu3d/android/nurndr_android.h"
#include "nu2api/nu3d/android/nutex_android.h"
#include "nu2api/nu3d/android/nutex_ios_ex.h"

using nu2api::HashRedirect;
using nu2api::LoadedUniqueShaderRecord;

void *g_shaderManager = nullptr;
char g_shaderSaveFolder[256] = "shaders";

#include <GLES2/gl2.h>
#include <cstdio>
#include <cstring>

#include "nu2api/nufile/nufile.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nuandroid/ios_graphics.h"

extern i32 file_criticalsection;
extern i32 RemoveNormalMaps;
extern i32 RemoveDirectionalMaps;
#include "nu2api/nucore/nuthread.h"


namespace nu2api {

    // ---------------------------------------------------------------------------
    // Manager storage. Host builds use the typed native layout so pointers and
    // object strides follow the host ABI.
    static constexpr u32 kSlotCount = 0x190;
    typedef ShaderManagerOpenGL ShaderManagerStorage;

    inline ShaderManagerStorage *Manager() {
        return static_cast<ShaderManagerStorage *>(g_shaderManager);
    }
    inline i32 &SlotRefCount(NUSHADEROBJECT *slot) {
        return slot->glsl.base.field1;
    }
    inline i32 &SlotProgramKey(NUSHADEROBJECT *slot) {
        return slot->glsl.base.key;
    }
    inline GLuint &SlotGlProgram(NUSHADEROBJECT *slot) {
        return slot->glsl.program;
    }
    inline NUSHADEROBJECT *&ManagerBoundSlot() {
        return Manager()->bound_slot;
    }

} // namespace nu2api

// ---------------------------------------------------------------------------
// Wrappers used by the engine
// ---------------------------------------------------------------------------

extern "C" void NuShaderManagerInit(VARIPTR *arena, VARIPTR arena_end) {
    VirtualStackAllocator allocator;
    allocator.setExternalMemoryPool(arena->void_ptr, static_cast<u32>(arena_end.addr - arena->addr));
    void *memory = allocator.cursor;
    allocator.cursor += sizeof(ShaderManagerOpenGL);
    g_shaderManager = new (memory) ShaderManagerOpenGL(allocator);
    arena->addr += allocator.cursor - allocator.base;
}

extern "C" void NuShaderManagerDestroy(void) {
    ShaderManagerOpenGL *manager = static_cast<ShaderManagerOpenGL *>(g_shaderManager);
    for (i32 i = 0; i < nu2api::kSlotCount; ++i) {
        NUSHADEROBJECT *slot = &manager->slots[i];
        if (slot->glsl.base.field0 >= 0) {
            NuShaderObjectUnInit(slot);
        }
    }
    g_shaderManager = nullptr;
}

extern "C" void NuShaderManagerLoadCompiledShaders(void) {
    STUBBED();
}

extern "C" void NuShaderManagerForceShader(void) {
    STUBBED();
}

extern "C" void NuShaderManagerReleaseShader(NUSHADEROBJECT *slot) {
    slot->glsl.base.field1--;
}

extern "C" void NuShaderManagerDestroyShaders(void) {
    ShaderManagerOpenGL *manager = static_cast<ShaderManagerOpenGL *>(g_shaderManager);
    for (i32 i = 0; i < nu2api::kSlotCount; ++i) {
        NUSHADEROBJECT *slot = &manager->slots[i];
        if (slot->glsl.base.field0 >= 0) {
            NuShaderObjectUnInit(slot);
        }
    }
}

extern "C" void NuShaderManagerSetCurrentShader(NUSHADEROBJECT *slot) {
    static_cast<ShaderManagerOpenGL *>(g_shaderManager)->bound_slot = slot;
}

// original 0x318d10 — the manager stores the address of the bound object,
// rather than its numeric shader id.
extern "C" NUSHADEROBJECT *NuShaderManagerGetCurrentShader(void) {
    return static_cast<ShaderManagerOpenGL *>(g_shaderManager)->bound_slot;
}

extern "C" NUSHADEROBJECT *NuShaderManagerGetShaderById(i32 id) {
    ShaderManagerOpenGL *manager = static_cast<ShaderManagerOpenGL *>(g_shaderManager);
    if (static_cast<u32>(id) > nu2api::kSlotCount) {
        return NULL;
    }
    return &manager->slots[id];
}

extern "C" void NuShaderManagerBindShader(NUSHADEROBJECT *slot) {
    (void)g_shaderManager;
    nu2api::ManagerBoundSlot() = slot;
    if (slot == NULL) {
        return;
    }
    const GLuint program = nu2api::SlotGlProgram(slot);
    if (program != g_boundShader) {
        glUseProgram(program);
        g_boundShader = program;
    }
}

extern "C" void NuShaderManagerSetfv(i32 semantic, const f32 *values) {
    static_cast<ShaderManagerOpenGL *>(g_shaderManager)->setfv(static_cast<SHADERSEMANTIC_enum>(semantic), values);
}

extern "C" void NuShaderManagerSetElementfv(i32 semantic, i32 element, const f32 *values) {
    static_cast<ShaderManagerOpenGL *>(g_shaderManager)
        ->setElementfv(static_cast<SHADERSEMANTIC_enum>(semantic), element, values);
}

extern "C" void NuShaderManagerSetElementsfv(i32 semantic, i32 first_element, i32 count, const f32 *values) {
    static_cast<ShaderManagerOpenGL *>(g_shaderManager)
        ->setElementsfv(static_cast<SHADERSEMANTIC_enum>(semantic), first_element, count, values);
}

extern "C" void NuShaderManagerSetElementsfv_transpose(i32 semantic, i32 first_element, i32 count, const f32 *values) {
    static_cast<ShaderManagerOpenGL *>(g_shaderManager)
        ->setElementsfv_transpose(static_cast<SHADERSEMANTIC_enum>(semantic), first_element, count, values);
}

extern "C" void NuShaderManagerSetShininessFactor(f32 shininess) {
    ShaderManagerTemplate<NuShaderObject>::shininessFactor = shininess;
}

extern "C" f32 NuShaderManagerGetShininessFactor(void) {
    return ShaderManagerTemplate<NuShaderObject>::shininessFactor;
}

extern "C" void *NuShaderManagerGetInstance(void) {
    return g_shaderManager;
}

extern "C" void NuShaderManagerSetShaderSaveFolder(const char *folder) {
    std::strcpy(g_shaderSaveFolder, folder);
}

// ShaderManagerTemplate<NuShaderObject>::retrieveShader.  Android uses shader
// version 5, whose adaptShaderMaterialForShaderVersion override discards
// material features unsupported by the mobile uber-shader before the key is built.
::ShaderObjectKey NuIOS_GetShaderProgramKey(::ShaderObjectKey const &key);

template <typename T>
void *ShaderManagerTemplate<T>::retrieveShader(nushadermtldesc_s *desc, numtl_s *mtl, i32 variant, i32 flags_in,
                                               bool pixel_stage) {
    using namespace nu2api;
    ::ShaderObjectKey key;
    ::ShaderMtlDescFilter filter;
    adaptShaderMaterialForShaderVersion(desc);
    filter.internalInit(desc, mtl, variant, flags_in);
    filter.variant = 0;
    filter.field_0x10 = 0;
    filter.field_0x14 = 0;
    filter.layer_count = 1;

    key.key = 0;
    NuShaderObjectKeyGenerate3(&key.key, &filter, pixel_stage);
    const ::ShaderObjectKey program_key = NuIOS_GetShaderProgramKey(key);

    // Cache hit: bump refcount and return existing slot.
    for (i32 id = 0; id < 0x190; ++id) {
        T *slot = &slots[id];
        if (SlotProgramKey(slot) == program_key.key) {
            SlotRefCount(slot)++;
            return slot;
        }
    }

    // Cache miss: search for a free slot after the last allocation, then wrap.
    const i32 last = last_allocated;
    i32 id;
    T *slot;
    for (id = last + 1; id < 0x190; ++id) {
        slot = &slots[id];
        if (SlotRefCount(slot) <= 0)
            goto found;
    }
    for (id = 0; id < last; ++id) {
        slot = &slots[id];
        if (SlotRefCount(slot) <= 0)
            goto found;
    }
    return nullptr;

found:
    last_allocated = id;
    NuShaderObjectUnInit(slot);
    if (!createShader(program_key, slot, id))
        return nullptr;
    SlotRefCount(slot)++;
    return slot;
}

extern "C" void *NuShaderManagerRetrieveShaderVariant(NUSHADERMTLDESC *desc, void *mtl, i32 variant) {
    return static_cast<ShaderManagerOpenGL *>(g_shaderManager)
        ->retrieveShader(desc, static_cast<numtl_s *>(mtl), variant, 0, false);
}

extern "C" void *NuShaderManagerRetrieveShader(NUSHADERMTLDESC *desc, void *mtl) {
    return static_cast<ShaderManagerOpenGL *>(g_shaderManager)
        ->retrieveShader(desc, static_cast<numtl_s *>(mtl), 0, 0, false);
}
