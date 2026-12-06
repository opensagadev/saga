// Original translation unit reconstructed from the reference address map.
// Functions are defined in original address order.

#include "legoapi/core/input/timer.h"

#include "globals.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nu3d/android/nutimebar_plain.h"
#include "nu2api/numath/nuvec.h"
#include "legoapi/core/config/cheat.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <limits.h>
#include "decomp.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuthread.h"
#include "nu2api/nucore/bgproc.h"
#include "gameapi/ai/aisys/aisys.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/world/mission.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/world/level.h"
#include "nu2api/nu3d/nudlist.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/numtl.h"
#include "nu2api/nu3d/nupostparams.h"
#include "nu2api/nu3d/nurndrstat.h"
#include "nu2api/nu3d/nutex.h"
#include "nu2api/nufile/nufile.h"
#include "legoapi/world/world.h"
#include "legoapi/misc/supportall_types.h"
#include "legoapi/items/collect/torpedo.h"
#include "gameapi/edtools/edui.h"
#include "gamelib/util/gamelib_util_types.h"
#include "legoapi/render/fx/spline_position.h"
#include "legoapi/characters/core/CharacterObjectInterface.h"
#include "legoapi/menus/screens/store.h"
#include "MechInputTouch/MechInputTouch_types.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nucore/numemory.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/nucore/nuhgobj.h"
#include "legoapi/misc/androidbatman.h"

i32 hub_from_superstory = -1;
i32 hub_from_mission = -1;
i32 hub_goto_clipsmenu_episode = -1;
i32 hub_startoutsidebonusdoor_area = -1;
i32 hub_from_arcade = -1;

i32 hub_from_cutsceneplayer = 0;
i32 (*Hub_PanelBusyFn)();
