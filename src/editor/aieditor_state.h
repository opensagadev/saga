#pragma once

#include "decomp.h"
#include "editor/antinode_editor_private.h"
#include "editor/edpath_types.h"
#include "legoapi/ai/core/aisysall_types.h"
#include "nu2api/nucore/nulist.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nu3d/nuhspecial.h"

struct EDAIPATH_s;
struct EDAIPATHNODE_s;
struct EDAIPATHWALL_s;
struct eduimenu_s;
struct AISYS_s;
struct AIPATH_s;
struct AIPATHSYS_s;
struct EDLOCATOR_s;
struct EDLOCATORSET_s;

struct EditorNamedEntry {
    NULISTLNK link;
    char name[0x10];
};

struct EDLOCATOR_s {
    NULISTLNK link;
    char name[0x10];
    NUVEC position;
    i32 direction;
    EDAIPATHCHECK_s path_check;
    u16 runtime_index;
    u8 drawn;
    u8 unknown_47;
};

struct EDLOCATORSET_s {
    NULISTLNK link;
    char name[0x10];
    EDLOCATOR_s *locators[64];
};

struct EDCREATURE_s {
    NULISTLNK link;
    char name[0x10];
    char script_name[0x10];
    NUVEC position;
    i32 angle;
    EDAIPATHCHECK_s path_check;
    u32 valid_positions;
    i16 character_type;
    u8 set;
    u8 group_count;
    u8 across_count;
    u8 padding_5d[3];
    f32 x_spacing;
    f32 z_spacing;
    i32 flags;
    EDAIAREA_s *activation_area;
    f32 script_params[4];
    EDAIAREA_s *trigger_area;
    EDLOCATOR_s *locator;
    EDLOCATOR_s *respawn_locator;
    u8 difficulty;
    i8 min_respawns;
    i8 max_respawns;
    u8 activation;
    f32 min_respawn_time;
    f32 max_respawn_time;
    f32 stagger_start;
    f32 view_distance;
    f32 hear_distance;
    f32 max_view_height;
    f32 negative_min_view_height;
};

DECOMP_ASSERT(sizeof(EDLOCATOR_s) == 0x48, "editor locator stride");
DECOMP_ASSERT(offsetof(EDLOCATOR_s, path_check) == 0x28, "editor locator path check offset");
DECOMP_ASSERT(offsetof(EDLOCATOR_s, runtime_index) == 0x44, "editor locator runtime index offset");
DECOMP_ASSERT(sizeof(EDLOCATORSET_s) == 0x118, "editor locator set stride");
DECOMP_ASSERT(offsetof(EDCREATURE_s, path_check) == 0x38, "editor creature path check offset");
DECOMP_ASSERT(offsetof(EDCREATURE_s, valid_positions) == 0x54, "editor creature valid position mask offset");
DECOMP_ASSERT(offsetof(EDCREATURE_s, flags) == 0x68, "editor creature flags offset");
DECOMP_ASSERT(offsetof(EDCREATURE_s, activation_area) == 0x6c, "editor creature activation area offset");
DECOMP_ASSERT(offsetof(EDCREATURE_s, script_params) == 0x70, "editor creature script params offset");
DECOMP_ASSERT(offsetof(EDCREATURE_s, locator) == 0x84, "editor creature locator offset");
DECOMP_ASSERT(offsetof(EDCREATURE_s, activation) == 0x8f, "editor creature activation offset");
DECOMP_ASSERT(offsetof(EDCREATURE_s, view_distance) == 0x9c, "editor creature view distance offset");
DECOMP_ASSERT(sizeof(EDCREATURE_s) == 0xac, "editor creature stride");

struct AIEDITOR_RENDER_STATE {
    u8 unknown_00[0x04];
    eduimenu_s *main_menu;
    void *enter_context;
    void *enter_owner;
    union {
        NUVEC selection_position;
        NUVEC cursor_position;
    };
    NUVEC cursor_movement;
    NUVEC camera_position;
    union {
        u8 unknown_34[0x64 - 0x34];
        struct {
            i32 camera_pitch;
            i32 camera_yaw;
            nuhspecial_s cursor_platform;
            u8 unknown_48_to_64[0x64 - 0x48];
        };
    };
    AISYS_s *ai_system;
    EDAIPATH_s path_storage[32];
    EDAIPATH_s *current_path;
    union {
        NULISTHDR free_paths;
        u8 unknown_3fec[8];
    };
    NULISTHDR paths;
    union {
        u8 unknown_3ffc[0x31304 - 0x3ffc];
        struct {
            EDAIPATHNODE_s node_storage[1024];
            NULISTHDR free_path_nodes;
            EDAISHAREDPATHNODE_s shared_node_storage[64];
        };
    };
    union {
        NULISTHDR free_shared_nodes;
        NULISTHDR free_shared_path_nodes;
    };
    union {
        NULISTHDR path_walls;
        NULISTHDR shared_path_nodes;
    };
    union {
        u8 unknown_31314[0x36924 - 0x31314];
        struct {
            AIPATHSYS_s *cached_path_system;
            AIPATH_s *runtime_path;
            EDCREATURE_s creature_pool[128];
            NULISTHDR free_creatures;
        };
    };
    NULISTHDR creatures;
    u8 unknown_3692c[4];
    EditorNamedEntry *mode_selection_36930;
    u8 unknown_36934[4];
    EDAIAREA_s area_pool[64];
    NULISTHDR area_free_list;
    NULISTHDR area_list;
    void *mode_selection_37a48;
    u8 unknown_37a4c[4];
    EDLOCATOR_s locator_pool[256];
    NULISTHDR free_locators;
    NULISTHDR locators;
    union {
        void *mode_selection_3c260;
        EDLOCATOR_s *current_locator;
    };
    union {
        u8 unknown_3c264[4];
        EDLOCATOR_s *nearest_locator;
    };
    EDLOCATORSET_s locator_set_pool[64];
    char pending_locator_name[0x10];
    NULISTHDR free_locator_sets;
    NULISTHDR locator_sets;
    union {
        EditorNamedEntry *current_route;
        EDLOCATORSET_s *current_locator_set;
    };
    EDANTINODE_s antinode_pool[128];
    NULISTHDR antinode_free_list;
    NULISTHDR antinode_list;
    void *mode_selection_42e9c;
    u8 unknown_42ea0[0x42ea8 - 0x42ea0];
    u8 current_node_is_nearest : 1;
    u8 active : 1;
    u8 adjusting_selection : 1;
    u8 : 5;
    u8 unknown_42ea9[3];
    void *enter_extra_1;
    void *enter_extra_2;
    void *enter_extra_3;
    u8 save_scratch[0x80000];
    char warning[0x100];
    u32 pad_buttons;
    u32 pad_pressed;
};

DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, current_path) == 0x3fe8, "editor current path offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, selection_position) == 0x10, "editor selection position offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, free_paths) == 0x3fec, "editor free path list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, main_menu) == 0x04, "editor main menu offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, ai_system) == 0x64, "editor AI system offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, enter_context) == 0x08, "editor enter context offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, enter_owner) == 0x0c, "editor enter owner offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, paths) == 0x3ff4, "editor path list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, path_storage) == 0x68, "editor path storage offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, node_storage) == 0x3ffc, "editor path node storage offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, shared_node_storage) == 0x31004,
              "editor shared path node storage offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, free_shared_nodes) == 0x31304, "editor free shared node list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, path_walls) == 0x3130c, "editor path wall list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, mode_selection_36930) == 0x36930, "editor mode selection offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, free_creatures) == 0x3691c, "editor free creature list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, creatures) == 0x36924, "editor creature list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, area_pool) == 0x36938, "editor area pool offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, area_list) == 0x37a40, "editor area list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, mode_selection_37a48) == 0x37a48, "editor mode selection offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, mode_selection_3c260) == 0x3c260, "editor mode selection offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, locator_pool) == 0x37a50, "editor locator pool offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, free_locators) == 0x3c250, "editor free locator list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, locators) == 0x3c258, "editor locator list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, locator_set_pool) == 0x3c268, "editor locator set pool offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, free_locator_sets) == 0x40878, "editor free locator set list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, locator_sets) == 0x40880, "editor locator set list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, current_route) == 0x40888, "editor current route offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, antinode_pool) == 0x4088c, "editor antinode pool offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, antinode_free_list) == 0x42e8c, "editor antinode free list offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, mode_selection_42e9c) == 0x42e9c, "editor mode selection offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, unknown_42ea9) == 0x42ea9, "editor flags offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, enter_extra_1) == 0x42eac, "editor enter extra offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, enter_extra_2) == 0x42eb0, "editor enter extra offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, enter_extra_3) == 0x42eb4, "editor enter extra offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, cursor_movement) == 0x1c, "editor cursor movement offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, camera_pitch) == 0x34, "editor camera pitch offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, cursor_platform) == 0x3c, "editor cursor platform offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, save_scratch) == 0x42eb8, "editor save scratch offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, warning) == 0xc2eb8, "editor warning offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, pad_buttons) == 0xc2fb8, "editor pad buttons offset");
DECOMP_ASSERT(offsetof(AIEDITOR_RENDER_STATE, pad_pressed) == 0xc2fbc, "editor pad pressed offset");

extern "C" AIEDITOR_RENDER_STATE *aieditor;
