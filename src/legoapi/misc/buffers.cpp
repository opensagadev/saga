#include "nu2api/nucore/common.h"
#include "nu2api/nucore/nugcutscene.h"
#include "nu2api/nucore/nuvuvec.hpp"
#include "globals.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/world/area.h"
#include "legoapi/world/world_shared.h"
#include "legogame/startup.h"

#include <string.h>

VARIPTR original_permbuffer_base;
VARIPTR permbuffer_base;
VARIPTR permbuffer_ptr;
VARIPTR permbuffer_end;
i32 permbuffer_size;
NUGSCN *things_scene;
void *things_scene_terrain;
NUGSCN *saveicon_scene;
NUGSCN *button_scene;
VARIPTR characterbuffer_base;
VARIPTR characterbuffer_ptr;
VARIPTR characterbuffer_end;
NUGSCN *vehicle_scene;
NUGSCN *area_scene;
NUGSCN *big_icon_scene;
VARIPTR superbuffer_base;
VARIPTR superbuffer_ptr;
VARIPTR superbuffer_end;
VARIPTR editbuffer_end;
i32 EDITBUFFERENDSIZE;

void StartPerm(void) {
    permbuffer_ptr.addr = permbuffer_base.addr;
    permbuffer_end.addr = superbuffer_end.addr;
}

// libTTapp.so 0x470de0: close the permbuffer, carve out the character
// buffer, and split the remaining superbuffer in half between the two world
// bump buffers. This is what gives each WORLDINFO its buffer_start /
// giz_buffer / buffer_end cursors that WorldInfo_Reset restores.
void EndPerm(void) {
    usize aligned = ALIGN(permbuffer_ptr.addr, 4);
    permbuffer_end.addr = aligned;
    permbuffer_size = (i32)(aligned - permbuffer_base.addr);

    characterbuffer_ptr.addr = aligned;
    characterbuffer_base.addr = aligned;
    usize world_start = aligned + static_cast<usize>(CHARACTERBUFFERSIZE);
    characterbuffer_end.addr = world_start;
    superbuffer_ptr.addr = world_start;
    superbuffer_base.addr = world_start;

    usize half = (superbuffer_end.addr - world_start) >> 1;
    WorldInfo[0].giz_buffer.addr = world_start;
    WorldInfo[0].buffer_start = reinterpret_cast<void *>(world_start);
    WorldInfo[0].unknown_0108.addr = world_start + half;
    WorldInfo[1].giz_buffer.addr = world_start + half;
    WorldInfo[1].buffer_start = reinterpret_cast<void *>(world_start + half);
    WorldInfo[1].unknown_0108.addr = superbuffer_end.addr;
    editbuffer_end.addr = superbuffer_end.addr - static_cast<usize>(EDITBUFFERENDSIZE);
}

void ResetCharacterBuffer(i32 force_reset) {
    if (force_reset == 0 && Area != -1 && Area == last_area) {
        return;
    }

    characterbuffer_ptr = characterbuffer_base;
    memset(characterbuffer_base.void_ptr, 0, CHARACTERBUFFERSIZE);
    apicharsys->loaded_model_count = apicharsys->permanent_model_count;
    apicharsys->animation_load_attempts = apicharsys->area_animation_count;
    apicharsys->loaded_animation_count = apicharsys->area_animation_count;
}
