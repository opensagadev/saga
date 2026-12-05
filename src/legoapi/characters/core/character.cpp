#include "decomp.h"
#include "globals.h"
#include "legoapi/characters/core/character.h"

#include "legoapi/characters/core/CharacterObjectInterface.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/core/config/cheat.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/numusic/sfx.h"

#include <string.h>

// Original 0x120-byte data record @0x00666960. FixUpCharacters copies this
// canonical prefix into every character before character-specific overrides.
// These values cover the fully typed common movement and perception fields.
GAMECHARACTERDATA GCDATA_DEFAULT = {
    MakeLayerList_Index,
    0,
    0,
    0.1f,
    0.0f,
    1.0f,
    2.0f,
    3.0f,
    0.75f,
    -5.0f,
    0.0f,
    2.0f,
    1.0f,
    1.0f,
    2.0f,
    1.0f,
    1.0f,
    5.0f,
    0.0f,
    0.3375000059604645f,
    1.0471975803375244f,
    0.3490658700466156f,
    10.0f,
    -1.8325958251953125f,
    0.0f,
    6.0f,
    3.0f,
    0.5f,
    -0.5f,
    1.0f,
    1.0f,
    1.0f,
    1.0f,
    1.0f,
    0.0f,
    99.0f,
    0,
    0,
    0x80,
    1,
    1,
    1,
    1,
    1,
    0,
    2.75f,
    5.5f,
    10.0f,
    5.0f,
    0,
    0,
    0x204,
    0xffffffffu,
    0xffffffffu,
    0xffffffffu,
    0xffffffffu,
    0xffffffffu,
    0xffffffffu,
    0xffffffffu,
    -1,    // weapon_model
    0x456, // coin_value
    0,
    1,
    0,
    0xff,
    0,
    0xffffffffu,
    0xffffffffu,
    0xffffffffu,
    0xffffffffu,
    0xffffffffu,
    0xffffffffu,
    0xffffffffu,
    0xffff,
    0xff,
    0xff,
    0xffffffffu,
    0xffff,
    0,
};


