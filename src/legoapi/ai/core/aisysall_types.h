#pragma once

#include "decomp.h"

// Types shared by legoapi/ai/core/aisysall.cpp and legoapi/ai/core/gameai.cpp.

enum { EQ = 0, LT = 1, GT = 2, LT_EQ = 3, GT_EQ = 4, NEQ = 5 };
// The editor keeps 64 editable area records ahead of its two lists.
struct EDAIAREA_s {
    NULISTLNK link;
    char name[16];
    NUVEC position;
    NUVEC size;
    i16 rotation;
    u8 unknown_32;
    u8 flags;
    u8 unknown_34[16];
};
struct AIPATHCNXTYPE_s {
    u32 connection_flag;
    void *context;
    char name[0x40];
    u32 flags;
};
struct EdUiNameInputItem : eduiitem_s {
    u32 unknown_48;
    char name[0x40];
    u8 unknown_08c[0x15a - 0x8c];
    i16 max_name_length;
};
struct EditorItemColours {
    u32 normal;
    u32 selected;
    u32 disabled;
    u32 background;
};

DECOMP_ASSERT(offsetof(AIPATHCNXTYPE_s, flags) == 0x48, "editor path connection options offset");
DECOMP_ASSERT(offsetof(EdUiNameInputItem, max_name_length) == 0x15a, "editor name input limit offset");
DECOMP_ASSERT(offsetof(EdUiNameInputItem, name) == 0x4c, "editor name input offset");
DECOMP_ASSERT(sizeof(AIPATHCNXTYPE_s) == 0x4c, "editor path connection type size");
DECOMP_ASSERT(sizeof(EDAIAREA_s) == 0x44, "area editor record size");
