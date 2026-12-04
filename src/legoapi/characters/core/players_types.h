#pragma once

#include "decomp.h"

// Types shared by legoapi/characters/core/players.cpp and legoapi/ai/game/creature.cpp.

struct SPECIAL_LAYER_s {
    i16 *character_id;
    char *name;
    u32 mask;
};

DECOMP_ASSERT(sizeof(SPECIAL_LAYER_s) == 0xc, "SPECIAL_LAYER_s size");
