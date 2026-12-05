#include <stddef.h>

#include "globals.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/items/collect/spacelevel.h"
#include "legoapi/world/area.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nucore/nugcutscene.h"
#include "nu2api/nucore/common.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nusound/nusound.h"
#include "gamelib/util/gamelib_util_types.h"

struct CUSTOMISER;
struct GIZAIMESSAGESYS_s;


// ------------------------------------------------------------------------
// Bonus / arcade / challenge mode
// ------------------------------------------------------------------------

// ------------------------------------------------------------------------
// Player & character objects
// ------------------------------------------------------------------------
extern GameObject_s *CutDeadVehiclePlayer;
i32 ternum = -1;
i32 layertype = -1;

// ------------------------------------------------------------------------
// Loading screen (LoadPerm) globals
// ------------------------------------------------------------------------
// Original .data @0x622ef0: PermDataLoaded starts at 1.

// --- LoadPermData working set ---
// Original bss objects carved out of the startup TU; sizes from nm -S.

// ------------------------------------------------------------------------
// Cutscene & system misc
// ------------------------------------------------------------------------
extern i32 from_save_and_exit;

// ------------------------------------------------------------------------
// Main game loop state (shared via batman.h; read/written by NuMain).
// Sizes/types match the original binary's .data/.bss layout.
// ------------------------------------------------------------------------

u64 _0xffffffffffffffff = ~static_cast<u64>(0);
