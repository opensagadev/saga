#include "legoapi/world/world_shared.h"
#include "decomp.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/render/core/terrain_internal.h"
#include "legoapi/render/fx/game_deb.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nurndr.h"

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stddef.h>

i32 TERRAINMASK_NONWEAPON = 0x20;
i32 TERRAINMASK_NONDROID;
