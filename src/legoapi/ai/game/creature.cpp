// Original translation unit reconstructed from the reference address map.
// Functions are defined in original address order.

#include "decomp.h"
#include "legoapi/ai/game/creature.h"
#include "gameapi/ai/aisys/aisys.h"
#include "globals.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/gizmos/transport/gizportal.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nu3d/nutex.h"
#include "nu2api/numath/numtx_inline.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/nu3d/nuspecial.h"
#include "legoapi/render/fx.h"
#include "legoapi/audio/sfx.h"
#include "legoapi/ai/game/creature_types.h"
#include "legoapi/render/core/render.h"
#include "legoapi/actions/character/transform.h"
#include "legoapi/actions/movement/carrying.h"
#include "legoapi/actions/character/snake.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/core/gamehint.h"
#include "MechInputTouch/MechInputTouch_types.h"
#include "gamelib/util/gamelib_util_types.h"
#include "legoapi/render/fx/edsplines.h"
#include "nu2api/nu3d/nurndrstat.h"
#include "nu2api/nucore/nuvuvec.hpp"
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/numath/nutrig.h"
#include "gameapi/gui/apimenu.h"
#include "gameframework/saveload.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/characters/motion/animlist.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/world/area.h"
#include "legoapi/world/world_shared.h"
#include "legoapi/render/core/SwipeDecalRenderer.h"
#include "nu2api/nu3d/nudlist.h"
#include "nu2api/nu3d/android/nugscn_android.h"
#include "nu2api/nucore/bgproc.h"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nugcutscene.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/nucore/nuthread.h"
#include "nu2api/nufile/nufile.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nu3d/nuprim.h"
#include "nu2api/nu3d/nupostparams.h"
#include "nu2api/nu3d/nuportal.h"
#include "legoapi/actions/character/suit.h"
#include "legoapi/characters/core/charconfig.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/menus/screens/store.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/gizmos/transport/grapples.h"
#include "legoapi/gizmos/trigger/ai.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/objects/techno.h"
#include "legoapi/actions/character/specialmoves.h"
#include "legoapi/audio/audio.h"
#include "legoapi/characters/core/customiser.h"
#include "legoapi/characters/core/characters_types.h"
#include "legoapi/actions/combat/hits.h"
#include "legoapi/render/core/terrain_internal.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/ai/core/legoai.h"
#include "legoapi/render/core/gameliball.h"
#include <new>
#include "legoapi/gizmo/object/gizmopickup.h"
#include "nu2api/nucore/numemory.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/nuvec4.h"
#include <limits.h>
#include "legoapi/gizmo/base/gizactions.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nufile/nufpar.h"
#include <stdlib.h>
#include "legoapi/core/net/netplay.h"
#include "nu2api/nusound/nusound.h"
#include "legoapi/props/system/socksys.h"
#include "nu2api/nucore/nutime.h"
#include "legoapi/characters/core/players_types.h"
#include "gameapi/edtools/edui.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/render/fx/spline_position.h"
#include "nu2api/nucore/nupad.h"
#include "legoapi/characters/core/CharacterObjectInterface.h"
#include "legoapi/gizmos/traps/gizforce.h"
#include "legoapi/actions/movement/jumping.h"
#include "legoapi/characters/motion/action_info.h"
#include "legoapi/gizmos/door/securitydoors.h"
#include <float.h>
#include "legoapi/gizmo/base/GizObstacleObjectInterface.h"
#include "legoapi/gizmo/base/GizForceObjectInterface.h"
#include "legoapi/gizmo/base/GizBlowupObjectInterface.h"
#include <stdarg.h>
#include "legoapi/render/fx/game_deb.h"
#include "legoapi/actions/character/legoapi_tag.h"
#include "legoapi/actions/combat/shovesys.h"
#include "legoapi/actions/movement/climbing.h"
#include "legoapi/actions/movement/dropinout.h"
#include "legoapi/ai/core/aisysall.h"
#include "legoapi/ai/game/starwars_gameai.h"
#include "legoapi/characters/core/characters.h"
#include "legoapi/characters/motion/charplatforms.h"
#include "legoapi/characters/motion/charshadows.h"
#include "legoapi/characters/motion/move.h"
#include "legoapi/items/collect/batarang.h"
#include "legoapi/items/collect/minikits.h"
#include "legoapi/items/collect/shard.h"
#include "legoapi/items/objects/game_obj.h"
#include "legoapi/lib/camera.h"
#include "legoapi/misc/utilities.h"

extern i32 draw_para;

// These rotations are also used by the shop translation unit. Keep them local
// so the compiler can inline the matrix arithmetic at each call site.
static inline void ShopRotateX(NUMTX *m, NUANG a) {
    f32 cosx = NU_COS_LUT(a);
    f32 sinx = NU_SIN_LUT(a);
    f32 m01 = m->m01;
    f32 m11 = m->m11;
    f32 m21 = m->m21;
    f32 m31 = m->m31;

    m->m01 = m01 * cosx - m->m02 * sinx;
    m->m02 = m01 * sinx + m->m02 * cosx;
    m->m11 = m11 * cosx - m->m12 * sinx;
    m->m12 = m11 * sinx + m->m12 * cosx;
    m->m21 = m21 * cosx - m->m22 * sinx;
    m->m22 = m21 * sinx + m->m22 * cosx;
    m->m31 = m31 * cosx - m->m32 * sinx;
    m->m32 = m31 * sinx + m->m32 * cosx;
}

static inline void ShopRotateY(NUMTX *m, NUANG a) {
    f32 cosx = NU_COS_LUT(a);
    f32 sinx = NU_SIN_LUT(a);
    f32 m00 = m->m00;
    f32 m10 = m->m10;
    f32 m20 = m->m20;
    f32 m30 = m->m30;

    m->m00 = m00 * cosx + m->m02 * sinx;
    m->m02 = m->m02 * cosx - m00 * sinx;
    m->m10 = m10 * cosx + m->m12 * sinx;
    m->m12 = m->m12 * cosx - m10 * sinx;
    m->m20 = m20 * cosx + m->m22 * sinx;
    m->m22 = m->m22 * cosx - m20 * sinx;
    m->m30 = m30 * cosx + m->m32 * sinx;
    m->m32 = m->m32 * cosx - m30 * sinx;
}

static inline void ShopRotateZ(NUMTX *m, NUANG a) {
    f32 cosx = NU_COS_LUT(a);
    f32 sinx = NU_SIN_LUT(a);
    f32 m00 = m->m00;
    f32 m10 = m->m10;
    f32 m20 = m->m20;
    f32 m30 = m->m30;

    m->m00 = m00 * cosx - m->m01 * sinx;
    m->m01 = m00 * sinx + m->m01 * cosx;
    m->m10 = m10 * cosx - m->m11 * sinx;
    m->m11 = m10 * sinx + m->m11 * cosx;
    m->m20 = m20 * cosx - m->m21 * sinx;
    m->m21 = m20 * sinx + m->m21 * cosx;
    m->m30 = m30 * cosx - m->m31 * sinx;
    m->m31 = m30 * sinx + m->m31 * cosx;
}

extern i16 tPOWERBRICK, tLOCKED, tGOLDBRICK;
extern void (*DisguiseAdjustFn)(i32, i32, NUVEC *, NUVEC *);

numtl_s *ShadowMat = NULL;
COLLECTION_s MasterCollection = {};
COLLECTION_s CharacterCollection = {};
COLLECTION_s VehicleCollection = {};
COLLECTION_s MiniKitCollection = {};
COLLECTION_s ShopCollection = {};
COLLECTION_s JediCollection = {};
COLLECTION_s BlasterCollection = {};
COLLECTION_s BountyHunterCollection = {};
EXTRAMODEL ExtraModelList[1] = {{0}};
ANIMREDIRECT AnimRedirectList_Batman[1];
f32 DEFAULT_MOVE_RANGE = 0.0f;
i32 DEFAULT_MOVE_RANGE_TYPE;
void *PlayerSuit[8];
i32 makeplayerlist_freeplay = 0;
COINPACKET CoinPacket[2];
i32 cc;
i32 addcreature_override_id_check;
i32 rotorder;
i32 game_keepmergeaction = 0;

u8 CharClipToBlobShadows;

extern "C" i16 id_ANAKINJEDISCARRED, id_WOOKIEE, id_TWOFACE;

struct AISYS_s;

extern "C" VARIPTR characterbuffer_ptr;
extern "C" VARIPTR characterbuffer_end;
extern "C" i32 waiting_for_character;


static u32 LayerBit(const u8 *layer) {
    return 1u << *layer;
}

i32 g_loadingCharacterInHub;
f32 WaitingForCharacterTime = 0;
u8 hub_custodians_finished_loading = 0;

extern i32 NOTERRAINSTOP;
extern "C" i16 id_SNAKE;

extern i32 testshadowfix;

namespace {
#include "legoapi/render/core/terrain_types.h"
#include "nu2api/numath/nuvu0.h"

} // namespace

// Original 0x378fb0: the optimized rotating scan shares the terrain engine state.

struct PLAYERPACKET_s;

extern i32 complexsockposition_forcesock;
extern i32 movegamecamera_forcesock;
extern i32 LevFlag[4];
extern PLAYERSTARTENTRY PlayerStart[8];

// ---- Misc player/gameobject helpers relocated from doorstubs.cpp ----

namespace {

    constexpr f32 kInvalidSurfaceHeight = 2000000.0f;
} // namespace

// Character id slots, resolved by name through CharFixUp when the character
// table loads.
i32 PLAYERHITPOINTS_2HEARTSIN1 = 1;
i16 id_DEFAULTCHARACTER[2] = {-1, -1};

extern "C" {
    i16 id_BATMAN = -1;
    i16 id_ROBIN = -1;
    i16 id_HENCHMAN = -1;
    i16 id_BUGGY = -1;
    i16 id_GLIDEPACK = -1;
    i16 id_RADIOCAR = -1;
    i16 id_POLICECAR = -1;
    i16 id_TWOFACE = -1;
    i16 id_HARLEYQUINN = -1;
    i16 id_CATWOMAN = -1;
    i16 id_WHIP = -1;
    i16 id_PENGUIN_BOMB = -1;
    i16 id_PENGUIN_GOON = -1;
    i16 id_PENGUIN_GOON_GUN = -1;
    i16 id_JOKER_GOON = -1;
    i16 id_JOKER_GOON_GUN = -1;
    i16 id_RIDDLER_GOON = -1;
    i16 id_RIDDLER_GOON_GUN = -1;
    i16 id_JACKINABOX = -1;
    i16 id_MOWER = -1;
    i16 id_DODGEM = -1;
    i16 id_GYROCOPTER = -1;
    i16 id_CLAYFACE = -1;
    i16 id_PENGUIN = -1;
    i16 id_UMBRELLA = -1;
    i16 id_POISONIVY = -1;
    i16 id_QUIGONJINN = -1;
    i16 id_MACEWINDU = -1;
    i16 id_OBIWANKENOBI = -1;
    i16 id_PRINCESSLEIA = -1;
    i16 id_PRINCESSLEIASLAVE = -1;
    i16 id_PRINCESSLEIABOUSHH = -1;
    i16 id_CAPTAINANTILLES = -1;
    i16 id_CAPTAINTARPALS = -1;
    i16 id_IMPERIALGUARD = -1;
    i16 id_BODYGUARD = -1;
    i16 id_DARTHMAUL = -1;
    i16 id_GAMORREANGUARD = -1;
    i16 id_BATTLEDROID = -1;
    i16 id_BATTLEDROIDCOMMANDER = -1;
    i16 id_BATTLEDROIDGEONOSIAN = -1;
    i16 id_BATTLEDROIDSECURITY = -1;
    i16 id_CLONEEP3 = -1;
    i16 id_CLONEEP3SAND = -1;
    i16 id_NAFFDROID1 = -1;
    i16 id_NAFFDROID2 = -1;
    i16 id_NAFFDROID3 = -1;
    i16 id_NAFFDROID4 = -1;
    i16 id_MOUSEDROID = -1;
    i16 id_PROBEDROID = -1;
    i16 id_PKDROID = -1;
    i16 id_SNAKE = -1;
    i16 id_BAT = -1;
    i16 id_WOMPRAT = -1;
    i16 id_WAMPA = -1;
    i16 id_HANINCARBONITE = -1;
    i16 id_YODA = -1;
    i16 id_YODAGHOST = -1;
    i16 id_MOSEISLEYCITIZEN = -1;
    i16 id_CANTINAALIEN = -1;
    i16 id_CLOUDCITYCITIZEN = -1;
    i16 id_GEONOSIAN = -1;
    i16 id_WATTO = -1;
    i16 id_WEIRDO1 = -1;
    i16 id_WEIRDO2 = -1;
    i16 id_CHEWBACCA = -1;
    i16 id_WOOKIEE = -1;
    i16 id_ATST = -1;
    i16 id_ATST_LOWRES = -1;
    i16 id_BARMAN = -1;
    i16 id_DROIDEKA = -1;
    i16 id_SUPERBATTLEDROID = -1;
    i16 id_BOBAFETT = -1;
    i16 id_4LOM = -1;
    i16 id_TRAININGREMOTE = -1;
    i16 id_ATAT = -1;
    i16 id_SERVICECAR = -1;
    i16 id_DRAGBOMB = -1;
    i16 id_CLONEWALKER = -1;
    i16 id_EWOK = -1;
    i16 id_WICKET = -1;
    i16 id_CATAPULT = -1;
    i16 id_BASKETCANNON = -1;
    i16 id_BANTHA = -1;
    i16 id_BOMARRMONK = -1;
    i16 id_DEWBACK = -1;
    i16 id_LANDSPEEDER = -1;
    i16 id_TAUNTAUN = -1;
    i16 id_SPEEDERBIKE = -1;
    i16 id_HEAVYREPEATINGCANNON = -1;
    i16 id_BIGGUN = -1;
    i16 id_TROOPERCANNON = -1;
    i16 id_CANNON = -1;
    i16 id_MOSCANNON = -1;
    i16 id_JABBA = -1;
    i16 id_BOSSNASS = -1;
    i16 id_SLAVE1 = -1;
    i16 id_YWING = -1;
    i16 id_TIEBOMBER = -1;
    i16 id_GRIEVOUS = -1;
    i16 id_TIEFIGHTERDARTH = -1;
    i16 id_TIEFIGHTER = -1;
    i16 id_GRABCONTROL = -1;
    i16 id_GRABR2CONTROL = -1;
    i16 id_JAWA = -1;
    i16 id_GRABMACHINE = -1;
    i16 id_GRABMAGNET = -1;
    i16 id_ROBOTBASE = -1;
    i16 id_LUKESKYWALKERDAGOBAH = -1;
    i16 id_SNOWMOB = -1;
    i16 id_SNOWTROOPER = -1;
    i16 id_DEATHSTARTROOPER = -1;
    i16 id_DARTHVADER = -1;
    i16 id_THEEMPEROR = -1;
    i16 id_MILLENNIUMFALCON = -1;
    i16 id_SPEEDERBIKESNOW = -1;
    i16 id_KAADU = -1;
    i16 id_GUNGAN = -1;
    i16 id_FALUMPASET = -1;
    i16 id_STAP = -1;
    i16 id_STAP2 = -1;
    i16 id_JUMBOHOMINGDROID = -1;
    i16 id_JARJAR = -1;
    i16 id_PADMECLAWED = -1;
    i16 id_ANAKINPADAWAN = -1;
    i16 id_OBIWANKENOBIJEDIMASTER = -1;
    i16 id_SHAAKTI = -1;
    i16 id_LUMINARA = -1;
    i16 id_BOB = -1;
    i16 id_JANGOFETT = -1;
    i16 id_JEDISTARFIGHTERYELLOWEP3 = -1;
    i16 id_JEDISTARFIGHTERREDEP3 = -1;
    i16 id_RANCOR = -1;
    i16 id_OBIWANKENOBIEP3 = -1;
    i16 id_ANAKINJEDI = -1;
    i16 id_ANAKINJEDISCARRED = -1;
    i16 id_REPUBLICGUNSHIP = -1;
    i16 id_REPUBLICGUNSHIP_GREEN = -1;
    i16 id_NEW_REPUBLIC_GUNSHIP = -1;
    i16 id_NEW_REPUBLIC_GUNSHIP_GREEN = -1;
    i16 id_COUNTDOOKU = -1;
    i16 id_PALPATINE = -1;
    i16 id_KITFISTO = -1;
    i16 id_R2D2 = -1;
    i16 id_R2Q5 = -1;
    i16 id_XWING = -1;
    i16 id_ROYALGUARD = -1;
    i16 id_SNOWSPEEDER = -1;
    i16 id_TIEINTERCEPTOR = -1;
    i16 id_IMPERIALSHUTTLE = -1;
    i16 id_UGNAUGHT = -1;
    i16 id_SENTRYDROID = -1;
    i16 id_KAMINOANDROID = -1;
    i16 id_STORMTROOPER = -1;
    i16 id_BEACHTROOPER = -1;
    i16 id_IMPERIALSHUTTLEPILOT = -1;
    i16 id_IMPERIALOFFICER = -1;
    i16 id_GRANDMOFFTARKIN = -1;
    i16 id_GONKDROID = -1;
    i16 id_C3PO = -1;
    i16 id_TC14 = -1;
    i16 id_MOONCAR = -1;
    i16 id_MAPCAR = -1;
    i16 id_WOOKIEFLYER = -1;
    i16 id_IMPERIALSPY = -1;
    i16 id_GREEDO = -1;
    i16 id_BOSSK = -1;
    i16 id_CANTINABAND = -1;
    i16 id_PITDROID = -1;
    i16 id_TOWNCAR = -1;
    i16 id_TRACTOR = -1;
    i16 id_FIRETRUCK = -1;
    i16 id_LIFEBOAT = -1;
    i16 id_LAMASU = -1;
    i16 id_TAUNWE = -1;
    i16 id_DEXTER = -1;
    i16 id_BIBFORTUNA = -1;
    i16 id_ADMIRALACKBAR = -1;
    i16 id_LOBOT = -1;
    i16 id_BESPINGUARD = -1;
    i16 id_TUSKENRAIDER = -1;
    i16 id_BUZZDROID = -1;
    i16 id_CLONEARC = -1;
    i16 id_NABOOSTARFIGHTER = -1;
    i16 id_NABOOSTARFIGHTERLIME = -1;
    i16 id_FLASHSPEEDER = -1;
    i16 id_SKELETON = -1;
    i16 id_MINIDROIDEKA = -1;
    i16 id_MINIXWING = -1;
    i16 id_MINIYWING = -1;
    i16 id_MINITIEINTERCEPTOR = -1;
    i16 id_MINITIEBOMBER = -1;
    i16 id_MINISTARDESTROYER = -1;
    i16 id_MINIATAT = -1;
    i16 id_MINIROYALSTARSHIP = -1;
    i16 id_MINIIMPERIALSHUTTLE = -1;
    i16 id_MINIMILLENNIUMFALCON = -1;
    i16 id_MINIATST = -1;
    i16 id_MINIATTE = -1;
    i16 id_MINISLAVE1 = -1;
    i16 id_MINITIEFIGHTER = -1;
    i16 id_MINITIEADVANCED = -1;
    i16 id_MINISITHINFILTRATOR = -1;
    i16 id_MINISOLARSAILOR = -1;
    i16 id_MINISANDCRAWLER = -1;
    i16 id_ANAKINSPOD = -1;
    i16 id_ANAKINSPODGREEN = -1;
    i16 id_SEBULBASPOD = -1;
    i16 id_GASGANOSPOD = -1;
    i16 id_ANOTHERMISCPOD = -1;
    i16 id_ANOTHERMISCPOD2 = -1;
    i16 id_ANAKINSNEWPOD = -1;
    i16 id_ANAKINSNEWPODGREEN = -1;
    i16 id_ANAKINSSPEEDER = -1;
    i16 id_ANAKINSSPEEDER_GREEN = -1;
    i16 id_ZAMSSPEEDER = -1;
    i16 id_VULTUREDROID = -1;
    i16 id_DROIDTRIFIGHTER = -1;
    i16 id_DROIDSTARFIGHTER = -1;

    CHARFIXUP CharFixUp[222] = {
        {"weirdo1", &id_WEIRDO1},
        {"weirdo2", &id_WEIRDO2},
        {"batman", &id_BATMAN},
        {"robin", &id_ROBIN},
        {"henchman", &id_HENCHMAN},
        {"buggy", &id_BUGGY},
        {"glide_pack", &id_GLIDEPACK},
        {"radiocar", &id_RADIOCAR},
        {"policecar", &id_POLICECAR},
        {"twoface", &id_TWOFACE},
        {"harlequinn", &id_HARLEYQUINN},
        {"catwoman", &id_CATWOMAN},
        {"whip", &id_WHIP},
        {"PenguinBomb", &id_PENGUIN_BOMB},
        {"p_goon", &id_PENGUIN_GOON},
        {"p_goon_gun", &id_PENGUIN_GOON_GUN},
        {"j_goon", &id_JOKER_GOON},
        {"j_goon_gun", &id_JOKER_GOON_GUN},
        {"r_goon", &id_RIDDLER_GOON},
        {"r_goon_gun", &id_RIDDLER_GOON_GUN},
        {"jackinabox", &id_JACKINABOX},
        {"mower", &id_MOWER},
        {"dodgem", &id_DODGEM},
        {"gyrocopter", &id_GYROCOPTER},
        {"clayface", &id_CLAYFACE},
        {"penguin", &id_PENGUIN},
        {"umbrella", &id_UMBRELLA},
        {"poisonivy", &id_POISONIVY},
        {"quigonjinn", &id_QUIGONJINN},
        {"macewindu", &id_MACEWINDU},
        {"obiwankenobi", &id_OBIWANKENOBI},
        {"princessleia", &id_PRINCESSLEIA},
        {"princessleia_slave", &id_PRINCESSLEIASLAVE},
        {"princessleia_Boushh", &id_PRINCESSLEIABOUSHH},
        {"captainantilles", &id_CAPTAINANTILLES},
        {"captaintarpals", &id_CAPTAINTARPALS},
        {"imperialguard", &id_IMPERIALGUARD},
        {"bodyguard", &id_BODYGUARD},
        {"darthmaul", &id_DARTHMAUL},
        {"gamorreanguard", &id_GAMORREANGUARD},
        {"battledroid", &id_BATTLEDROID},
        {"battledroid_commander", &id_BATTLEDROIDCOMMANDER},
        {"battledroid_geonosian", &id_BATTLEDROIDGEONOSIAN},
        {"battledroid_security", &id_BATTLEDROIDSECURITY},
        {"Clone_Ep3", &id_CLONEEP3},
        {"Clone_Ep3_Sand", &id_CLONEEP3SAND},
        {"naffdroid1", &id_NAFFDROID1},
        {"naffdroid2", &id_NAFFDROID2},
        {"naffdroid3", &id_NAFFDROID3},
        {"naffdroid4", &id_NAFFDROID4},
        {"mousedroid", &id_MOUSEDROID},
        {"probedroid", &id_PROBEDROID},
        {"pkdroid", &id_PKDROID},
        {"snake", &id_SNAKE},
        {"bat", &id_BAT},
        {"womprat", &id_WOMPRAT},
        {"wampa", &id_WAMPA},
        {"hanincarbonite", &id_HANINCARBONITE},
        {"yoda", &id_YODA},
        {"yoda_ghost", &id_YODAGHOST},
        {"moseisleycitizen", &id_MOSEISLEYCITIZEN},
        {"cantinaaliens", &id_CANTINAALIEN},
        {"cloudcitycitizen", &id_CLOUDCITYCITIZEN},
        {"geonosian", &id_GEONOSIAN},
        {"watto", &id_WATTO},
        {"weirdo1", &id_WEIRDO1},
        {"weirdo2", &id_WEIRDO2},
        {"chewbacca", &id_CHEWBACCA},
        {"wookie", &id_WOOKIEE},
        {"atst", &id_ATST},
        {"atst_lowres", &id_ATST_LOWRES},
        {"barman", &id_BARMAN},
        {"destroyer", &id_DROIDEKA},
        {"superbattledroid", &id_SUPERBATTLEDROID},
        {"bobafett", &id_BOBAFETT},
        {"4lom", &id_4LOM},
        {"trainingremote", &id_TRAININGREMOTE},
        {"atat", &id_ATAT},
        {"service_car", &id_SERVICECAR},
        {"dragbomb", &id_DRAGBOMB},
        {"clonewalker", &id_CLONEWALKER},
        {"ewok", &id_EWOK},
        {"wicket", &id_WICKET},
        {"catapult", &id_CATAPULT},
        {"basketcannon", &id_BASKETCANNON},
        {"bantha", &id_BANTHA},
        {"bomarrmonk", &id_BOMARRMONK},
        {"dewback", &id_DEWBACK},
        {"speeder_land", &id_LANDSPEEDER},
        {"tauntaun", &id_TAUNTAUN},
        {"speederbike", &id_SPEEDERBIKE},
        {"heavyrepeatingcannon", &id_HEAVYREPEATINGCANNON},
        {"biggun", &id_BIGGUN},
        {"troopercannon", &id_TROOPERCANNON},
        {"moscannon", &id_MOSCANNON},
        {"cannon", &id_CANNON},
        {"jabba", &id_JABBA},
        {"bossnass", &id_BOSSNASS},
        {"slave1", &id_SLAVE1},
        {"ywing", &id_YWING},
        {"tiebomber", &id_TIEBOMBER},
        {"grievous", &id_GRIEVOUS},
        {"tiefighterdarth", &id_TIEFIGHTERDARTH},
        {"tiefighter", &id_TIEFIGHTER},
        {"grabberControl", &id_GRABCONTROL},
        {"grabberr2control", &id_GRABR2CONTROL},
        {"grabber", &id_GRABMACHINE},
        {"magnet", &id_GRABMAGNET},
        {"robot_base", &id_ROBOTBASE},
        {"jawa", &id_JAWA},
        {"lukeskywalker_dagobah", &id_LUKESKYWALKERDAGOBAH},
        {"SnowMob", &id_SNOWMOB},
        {"snowtrooper", &id_SNOWTROOPER},
        {"deathstartrooper", &id_DEATHSTARTROOPER},
        {"darthvader", &id_DARTHVADER},
        {"theemperor", &id_THEEMPEROR},
        {"millenniumfalcon", &id_MILLENNIUMFALCON},
        {"speederbikesnow", &id_SPEEDERBIKESNOW},
        {"Kaadu", &id_KAADU},
        {"Gungan", &id_GUNGAN},
        {"Falumpaset", &id_FALUMPASET},
        {"Stap", &id_STAP},
        {"Stap2", &id_STAP2},
        {"jumbohomingdroid", &id_JUMBOHOMINGDROID},
        {"JarJarBinks", &id_JARJAR},
        {"PadmeClawed", &id_PADMECLAWED},
        {"Anakin_padawan", &id_ANAKINPADAWAN},
        {"ObiWanKenobi_JediMaster", &id_OBIWANKENOBIJEDIMASTER},
        {"shaakti", &id_SHAAKTI},
        {"luminara", &id_LUMINARA},
        {"bob", &id_BOB},
        {"JangoFett", &id_JANGOFETT},
        {"JediStarfighter_Yellow_Ep3", &id_JEDISTARFIGHTERYELLOWEP3},
        {"JediStarfighter_Red_Ep3", &id_JEDISTARFIGHTERREDEP3},
        {"Rancor", &id_RANCOR},
        {"obiwankenobi_ep3", &id_OBIWANKENOBIEP3},
        {"anakin_jedi", &id_ANAKINJEDI},
        {"anakin_jedi_scarred", &id_ANAKINJEDISCARRED},
        {"republicgunship", &id_REPUBLICGUNSHIP},
        {"republicgunship_green", &id_REPUBLICGUNSHIP_GREEN},
        {"newrepublicgunship", &id_NEW_REPUBLIC_GUNSHIP},
        {"newrepublicgunship_green", &id_NEW_REPUBLIC_GUNSHIP_GREEN},
        {"countdooku", &id_COUNTDOOKU},
        {"palpatine", &id_PALPATINE},
        {"kitfisto", &id_KITFISTO},
        {"r2d2", &id_R2D2},
        {"r2q5", &id_R2Q5},
        {"xwing", &id_XWING},
        {"royalguard", &id_ROYALGUARD},
        {"snowspeeder", &id_SNOWSPEEDER},
        {"tieinterceptor", &id_TIEINTERCEPTOR},
        {"imperialshuttle", &id_IMPERIALSHUTTLE},
        {"ugnaught", &id_UGNAUGHT},
        {"sentrydroid", &id_SENTRYDROID},
        {"kaminoandroid", &id_KAMINOANDROID},
        {"stormtrooper", &id_STORMTROOPER},
        {"beachtrooper", &id_BEACHTROOPER},
        {"ImperialShuttlePilot", &id_IMPERIALSHUTTLEPILOT},
        {"imperialofficer", &id_IMPERIALOFFICER},
        {"grandmofftarkin", &id_GRANDMOFFTARKIN},
        {"gonkdroid", &id_GONKDROID},
        {"c3po", &id_C3PO},
        {"tc14", &id_TC14},
        {"mooncar", &id_MOONCAR},
        {"mapcar", &id_MAPCAR},
        {"wookieflyer", &id_WOOKIEFLYER},
        {"imperialspy", &id_IMPERIALSPY},
        {"greedo", &id_GREEDO},
        {"bossk", &id_BOSSK},
        {"cantinaband", &id_CANTINABAND},
        {"pitdroid", &id_PITDROID},
        {"TownCar", &id_TOWNCAR},
        {"Tractor", &id_TRACTOR},
        {"fireTruck", &id_FIRETRUCK},
        {"lifeBoat", &id_LIFEBOAT},
        {"lamasu", &id_LAMASU},
        {"taunwe", &id_TAUNWE},
        {"dexter", &id_DEXTER},
        {"bibfortuna", &id_BIBFORTUNA},
        {"admiralackbar", &id_ADMIRALACKBAR},
        {"lobot", &id_LOBOT},
        {"bespinguard", &id_BESPINGUARD},
        {"tuskenraider", &id_TUSKENRAIDER},
        {"buzzdroid", &id_BUZZDROID},
        {"clonearc", &id_CLONEARC},
        {"naboostarfighter", &id_NABOOSTARFIGHTER},
        {"naboostarfighter_lime", &id_NABOOSTARFIGHTERLIME},
        {"flashspeeder", &id_FLASHSPEEDER},
        {"skeleton", &id_SKELETON},
        {"mini_x_wing", &id_MINIXWING},
        {"mini_y_wing", &id_MINIYWING},
        {"mini_tie_interceptor", &id_MINITIEINTERCEPTOR},
        {"mini_tie_bomber", &id_MINITIEBOMBER},
        {"mini_atat", &id_MINIATAT},
        {"mini_star_destroyer", &id_MINISTARDESTROYER},
        {"mini_royal_starship", &id_MINIROYALSTARSHIP},
        {"mini_imperial_shuttle", &id_MINIIMPERIALSHUTTLE},
        {"Mini_Millennium_Falcon", &id_MINIMILLENNIUMFALCON},
        {"mini_atst", &id_MINIATST},
        {"mini_atte", &id_MINIATTE},
        {"mini_slave1", &id_MINISLAVE1},
        {"mini_droideka", &id_MINIDROIDEKA},
        {"mini_tie_fighter", &id_MINITIEFIGHTER},
        {"mini_tie_advanced", &id_MINITIEADVANCED},
        {"mini_sith_infiltrator", &id_MINISITHINFILTRATOR},
        {"mini_solar_sailor", &id_MINISOLARSAILOR},
        {"mini_sand_crawler", &id_MINISANDCRAWLER},
        {"anakinspod", &id_ANAKINSPOD},
        {"anakinspod_green", &id_ANAKINSPODGREEN},
        {"sebulbaspod", &id_SEBULBASPOD},
        {"gasganospod", &id_GASGANOSPOD},
        {"anothermiscpod", &id_ANOTHERMISCPOD},
        {"anothermiscpod2", &id_ANOTHERMISCPOD2},
        {"newanakinspod", &id_ANAKINSNEWPOD},
        {"newanakinspod_green", &id_ANAKINSNEWPODGREEN},
        {"anakinsspeeder", &id_ANAKINSSPEEDER},
        {"anakinsspeeder_green", &id_ANAKINSSPEEDER_GREEN},
        {"ZamsSpeeder", &id_ZAMSSPEEDER},
        {"vulturedroid", &id_VULTUREDROID},
        {"droidtrifighter", &id_DROIDTRIFIGHTER},
        {"droidstarfighter", &id_DROIDSTARFIGHTER},
        {NULL, NULL},
    };
}

// Retail data @0x617200: common animations shared by the old and new characters.
ANIMREDIRECT AnimRedirectList_LSW[] = {
    {const_cast<char *>("ride_bantha_new_blasterchar"), 112, {0, 0}},
    {const_cast<char *>("ride_bantha_new_jedichar"), 112, {0, 0}},
    {const_cast<char *>("ride_bantha_old_blasterchar"), 112, {0, 0}},
    {const_cast<char *>("ride_bantha_old_jedichar"), 112, {0, 0}},
    {const_cast<char *>("ride_dewback_new_blasterchar"), 131, {0, 0}},
    {const_cast<char *>("ride_dewback_new_jedichar"), 131, {0, 0}},
    {const_cast<char *>("ride_dewback_old_blasterchar"), 131, {0, 0}},
    {const_cast<char *>("ride_dewback_old_jedichar"), 131, {0, 0}},
    {const_cast<char *>("ride_landspeeder_new_blasterchar"), 132, {0, 0}},
    {const_cast<char *>("ride_landspeeder_new_jedichar"), 132, {0, 0}},
    {const_cast<char *>("ride_landspeeder_old_blasterchar"), 132, {0, 0}},
    {const_cast<char *>("ride_landspeeder_old_jedichar"), 132, {0, 0}},
    {const_cast<char *>("ride_tauntaun_new_blasterchar"), 134, {0, 0}},
    {const_cast<char *>("ride_tauntaun_new_jedichar"), 134, {0, 0}},
    {const_cast<char *>("ride_tauntaun_old_blasterchar"), 134, {0, 0}},
    {const_cast<char *>("ride_tauntaun_old_jedichar"), 134, {0, 0}},
    {const_cast<char *>("ride_speederbike_new_blasterchar"), 192, {0, 0}},
    {const_cast<char *>("ride_speederbike_new_jedichar"), 192, {0, 0}},
    {const_cast<char *>("ride_speederbike_old_blasterchar"), 192, {0, 0}},
    {const_cast<char *>("ride_speederbike_old_jedichar"), 192, {0, 0}},
    {const_cast<char *>("ride_hrc_new_blasterchar"), 193, {0, 0}},
    {const_cast<char *>("ride_hrc_new_jedichar"), 193, {0, 0}},
    {const_cast<char *>("ride_hrc_old_blasterchar"), 193, {0, 0}},
    {const_cast<char *>("ride_hrc_old_jedichar"), 193, {0, 0}},
    {const_cast<char *>("throw_new_blasterchar"), 101, {0, 0}},
    {const_cast<char *>("throw_new_jedichar"), 101, {0, 0}},
    {const_cast<char *>("throw_old_blasterchar"), 101, {0, 0}},
    {const_cast<char *>("throw_old_jedichar"), 101, {0, 0}},
    {const_cast<char *>("ride_generic_new_blasterchar"), 108, {0, 0}},
    {const_cast<char *>("ride_generic_new_jedichar"), 108, {0, 0}},
    {const_cast<char *>("ride_generic_old_blasterchar"), 108, {0, 0}},
    {const_cast<char *>("ride_generic_old_jedichar"), 108, {0, 0}},
    {const_cast<char *>("splat_new_blasterchar"), 133, {0, 0}},
    {const_cast<char *>("splat_new_jedichar"), 133, {0, 0}},
    {const_cast<char *>("splat_old_blasterchar"), 133, {0, 0}},
    {const_cast<char *>("splat_old_jedichar"), 133, {0, 0}},
    {const_cast<char *>("ride_tcannon_new_blasterchar"), 194, {0, 0}},
    {const_cast<char *>("ride_tcannon_new_jedichar"), 194, {0, 0}},
    {const_cast<char *>("ride_tcannon_old_blasterchar"), 194, {0, 0}},
    {const_cast<char *>("ride_tcannon_old_jedichar"), 194, {0, 0}},
    {NULL, 0, {0, 0}},
};

CHARCATEGORY LSW_CharCategory[10] = {
    {{"Jedi"}, 0x8, 0},
    {{"JediBaddie"}, 0xc, 0},
    {{"BountyHunter"}, 0x1100080, 0},
    {{"Teleport"}, 0x40000, 0},
    {{"HighJump"}, 0, 0x400000},
    {{"Astromech"}, 0x40, 0},
    {{"Protocol"}, 0x20, 0},
    {{"ZipUp"}, 0x100080, 0},
    {{"Blaster"}, 0x80, 0},
    {{NULL}, 0, 0},
};

static SPECIAL_LAYER_s SpecialLayer[] = {
    {&id_BATMAN, "bombbackpack", 0},       {&id_BATMAN, "sonargun", 0},          {&id_BATMAN, "infrared_goggles", 0},
    {&id_BATMAN, "mask_black", 0},         {&id_BATMAN, "mask_blue", 0},         {&id_BATMAN, "mask_red", 0},
    {&id_BATMAN, "cape_black", 0},         {&id_BATMAN, "cape_blue", 0},         {&id_BATMAN, "body_grey_nextgen", 0},
    {&id_BATMAN, "body_grey_high", 0},     {&id_BATMAN, "body_grey_low", 0},     {&id_BATMAN, "body_black_nextgen", 0},
    {&id_BATMAN, "body_black_high", 0},    {&id_BATMAN, "body_black_low", 0},    {&id_BATMAN, "body_blue_nextgen", 0},
    {&id_BATMAN, "body_blue_high", 0},     {&id_BATMAN, "body_blue_low", 0},     {&id_BATMAN, "face_hands_black", 0},
    {&id_BATMAN, "face_hands_blue", 0},    {&id_BATMAN, "face_hands_red", 0},    {&id_BATMAN, "hips_black_nextgen", 0},
    {&id_BATMAN, "hips_black_high", 0},    {&id_BATMAN, "hips_blue_nextgen", 0}, {&id_BATMAN, "hips_blue_high", 0},
    {&id_BATMAN, "hips_red_nextgen", 0},   {&id_BATMAN, "hips_red_high", 0},     {&id_ROBIN, "magnetic_boots", 0},
    {&id_ROBIN, "scuba_gear", 0},          {&id_ROBIN, "hack_pack", 0},          {&id_ROBIN, "vacuum_gun", 0},
    {&id_ROBIN, "nextgen_limbs_green", 0}, {&id_ROBIN, "hires_limbs_green", 0},  {&id_ROBIN, "lowres_limbs_green", 0},
    {&id_ROBIN, "nextgen_limbs_white", 0}, {&id_ROBIN, "hires_limbs_white", 0},  {&id_ROBIN, "lowres_limbs_white", 0},
    {&id_ROBIN, "nextgen_limbs_grey", 0},  {&id_ROBIN, "hires_limbs_grey", 0},   {&id_ROBIN, "lowres_limbs_grey", 0},
    {&id_ROBIN, "nextgen_limbs_blue", 0},  {&id_ROBIN, "hires_limbs_blue", 0},   {&id_ROBIN, "lowres_limbs_blue", 0},
};

extern i16 id_GAMORREANGUARD;
extern i16 id_MOUSEDROID;

extern "C" {
    extern i16 id_SNAKE;
    extern i16 id_LANDSPEEDER;
}

extern "C" {
extern AICONDITIONDEF lego_aiconditiondefs[178];

    static_assert(sizeof(lego_aiconditiondefs) / sizeof(lego_aiconditiondefs[0]) == 178,
                  "complete game AI condition registry");

}

extern i16 id_BUGGY, id_RADIOCAR, id_POLICECAR, id_MOWER;
extern i16 id_ANAKINJEDISCARRED;

// ThingManager objects return to the theMemoryManager pool (D0 @0x425a50).
inline void ThingManager::operator delete(void *thing, usize size) {
    theMemoryManager.FreePool(thing, size);
}

extern f32 Hub_PadSpeed[2];

extern "C" i16 id_LANDSPEEDER;
extern i32 CUTCAMONLY, GUNSHIPAHACK, netcamera, complexsockposition_forcesock, movegamecamera_forcesock;

extern MechWeakPtr<MechObjectInterface, 4> nextShootTarget;
extern MechWeakPtr<MechObjectInterface, 4> forceNextAttackOpponent;
extern MechWeakPtr<MechObjectInterface, 4> lungeTarget;

extern EXTRAACTIONDATA_s ExtraActionData[33];

APICHARACTERMODELLIST_s PermModelList[] = {{-1, 0}};
i32 VehicleBonusPlayerList = -1;
f32 default_mover_extra = 0.05f;
i32 anakin_rotx = 0x666;
i32 anakin_roty = 0x666;
float spline_seek_pos = 10.0f;
float spline_seek_ang = 10.0f;
float spline_xoffset_speed_seek = 4.0f;
float spline_xoffset_speed_roll = 16384.0f;
i32 testshadowfix = 1;
i32 draw_para = 1;

i32 waiting_for_character = -1;
i32 hub_character_ready = -1;

extern i16 id_BUZZDROID;
extern i16 id_NAFFDROID1, id_NAFFDROID2, id_NAFFDROID4, id_MOUSEDROID;
extern i16 id_SNAKE;
extern "C" i16 id_MINIATST, id_MINIATTE;
extern i16 id_PKDROID, id_PITDROID;

static void ShiftPadDirectionHistory(GameObject_s *object, GAMEPAD_s *pad) {
    i32 player_index = -1;
    if (Player[0] == object) {
        player_index = 0;
    } else if (Player[1] == object) {
        player_index = 1;
    }
    if (player_index == -1) {
        return;
    }

    PadOldSpeed2[player_index] = PadOldSpeed[player_index];
    PadOldAngle2[player_index] = PadOldAngle[player_index];
    PadOldSpeed[player_index] = pad->input_magnitude;
    PadOldAngle[player_index] = pad->input_angle;
}

extern "C" i16 id_LANDSPEEDER;

extern "C" {
    extern i16 id_MINIATST, id_MINIATTE;
}

extern i16 id_MINIATST, id_MINIATTE;

extern i16 id_PENGUIN, id_UMBRELLA, id_GLIDEPACK;

extern i16 id_WOOKIEE;

extern speedup_s DogFightSpeedList[9];

extern "C" {
    extern "C++" FadeSystem FadeSys;
}


extern "C" {
    extern i16 id_SNAKE;
    extern i16 id_LANDSPEEDER;
}

extern "C" {
extern AICONDITIONDEF lego_aiconditiondefs[178];

}

static void DrawWeapon_SetSabreObjects(GameObject_s *object, i32 red, i32 green, i32 blue, i32 purple, i32 *models,
                                       i32 *hilt) {
    if (red || green || blue || purple) {
        if (object->id == id_DARTHMAUL) {
            models[0] = *hilt = 0x12;
        } else if (object->id == id_COUNTDOOKU && WORLD->lev_objs[0x13].active) {
            models[0] = *hilt = 0x13;
        } else {
            models[0] = *hilt = 0x11;
        }
    }
    if (red) {
        if (object->id == id_DARTHMAUL) {
            if (object->apiobj.field_0x287 != 0)
                return;
            models[1] = 0x6d;
            models[2] = 0x6e;
            if (object->field_0xe22 & 8)
                models[3] = 0x6e;
        } else {
            if (object->apiobj.field_0x287 != 0)
                return;
            models[1] = 0x65;
            models[2] = 0x66;
            if (object->field_0xe22 & 8)
                models[3] = 0x66;
        }
        return;
    }

    if (green) {
        if (object->apiobj.field_0x287 != 0)
            return;
        models[1] = 0x67;
        models[2] = 0x68;
        if (object->field_0xe22 & 8)
            models[3] = 0x68;
        return;
    }

    if (blue) {
        if (object->apiobj.field_0x287 == 0) {
            models[1] = 0x69;
            models[2] = 0x6a;
            if (object->field_0xe22 & 8) {
                models[3] = 0x6a;
            }
        }
    } else if (purple && object->apiobj.field_0x287 == 0) {
        models[1] = 0x6b;
        models[2] = 0x6c;
        if (object->field_0xe22 & 8) {
            models[3] = 0x6c;
        }
    }
}

static void SetLayers_BOB(GameObject_s *object) {
    i32 head_layer[6] = {1, 2, 3, 21, 22, 23};
    i32 body_layer[8] = {5, 6, 7, 8, 9, 10, 16, 17};
    i32 legs_layer[3] = {11, 12, 15};
    i32 arms_layer[2] = {13, 14};
    i32 hands_layer[2] = {19, 20};
    object->random_layer_variant = qrand() <= 0x7fff;
    qrand();
    object->field_0x1054 = 1;
    object->field_0x1054 |= 1u << head_layer[qrand() / 0x2aab];
    object->field_0x1054 |= 1u << body_layer[qrand() / 0x2000];
    object->field_0x1054 |= 1u << legs_layer[qrand() / 0x5556];
    object->field_0x1054 |= 1u << arms_layer[qrand() / 0x8000];
    object->field_0x1054 |= 1u << hands_layer[qrand() / 0x8000];
}

void LoadSingleCharacter(bgprocinfo_s *) {
    APICHARACTERMODELLIST_s list[2] = {
        {static_cast<i16>(waiting_for_character), 1},
        {-1, 0},
    };

    apiloadcharactermodels_append = 1;
    apiloadcharactermodels_nopakfile = CHARPAK == 0;
    APILoadCharacterModels(list, 0, &characterbuffer_ptr, characterbuffer_end, 1);
    IconScenes_Load(list, 0, &characterbuffer_ptr, &characterbuffer_end);

    NUGSCN *icon_scene = IconScene_FindById(list[0].model_id);
    if (icon_scene != NULL && LEVELOBJECTCOUNT > 0) {
        for (i32 i = 0; i < LEVELOBJECTCOUNT; ++i) {
            if (ObjTab[i].kind != 3) {
                continue;
            }

            if (WORLD->lev_objs[i].active != 0) {
                continue;
            }

            if (NuSpecialFind(icon_scene, &WORLD->lev_objs[i].special, ObjTab[i].name, 1) != 0) {
                WORLD->lev_objs[i].active = 1;
            }
        }
    }

    Customiser_SaveModelTextureIDs(CharacterCustomiser, APICharacterLoaded(list[0].model_id));
    hub_character_ready = waiting_for_character;
    waiting_for_character = -1;
    g_loadingCharacterInHub = 0;
}

static void SetLayers_MOSEISLEYCITIZEN(GameObject_s *object) {
    static const u8 hat_layer[5] = {0, 0, 0, 7, 14};
    static const u8 head_layer[5] = {20, 20, 8, 8, 4};
    static const u8 body_layer[3] = {3, 9, 19};
    static const u8 arms_layer[3] = {1, 12, 15};
    static const u8 hands_layer[3] = {2, 13, 16};
    static const u8 waist_layer[3] = {6, 10, 17};
    static const u8 legs_layer[3] = {5, 11, 18};

    object->field_0x1054 = 0;
    object->field_0x1054 |= LayerBit(&hat_layer[qrand() / 0x3334]);
    object->field_0x1054 |= LayerBit(&head_layer[qrand() / 0x3334]);
    object->field_0x1054 |= LayerBit(&body_layer[qrand() / 0x5556]);
    object->field_0x1054 |= LayerBit(&arms_layer[qrand() / 0x5556]);
    object->field_0x1054 |= LayerBit(&hands_layer[qrand() / 0x5556]);
    object->field_0x1054 |= LayerBit(&waist_layer[qrand() / 0x5556]);
    object->field_0x1054 |= LayerBit(&legs_layer[qrand() / 0x5556]);
}

static void SetLayers_CANTINAALIEN(GameObject_s *object) {
    static const u8 head_layer[3] = {0, 3, 6};
    static const u8 body_layer[3] = {1, 4, 7};
    static const u8 legs_layer[3] = {2, 5, 8};
    object->field_0x1054 = 0;
    object->field_0x1054 |= LayerBit(&head_layer[qrand() / 0x5556]);
    object->field_0x1054 |= LayerBit(&body_layer[qrand() / 0x5556]);
    object->field_0x1054 |= LayerBit(&legs_layer[qrand() / 0x5556]);
}

static void SetLayers_CLOUDCITYCITIZEN(GameObject_s *object) {
    static const u8 head_layer[3] = {1, 5, 7};
    static const u8 body_layer[3] = {2, 3, 6};
    static const u8 legs_layer[3] = {0, 4, 8};
    object->field_0x1054 = 0;
    object->field_0x1054 |= LayerBit(&head_layer[qrand() / 0x5556]);
    object->field_0x1054 |= LayerBit(&body_layer[qrand() / 0x5556]);
    object->field_0x1054 |= LayerBit(&legs_layer[qrand() / 0x5556]);
    object->is_female = (object->field_0x1054 >> 7) & 1;
}

static i32 TerrainKillPlayer(GameObject_s *object, i32 surface, NUVEC *normal) {
    const u32 flags = TerSurface[surface].flags;
    if ((flags & 1) != 0 ||
        ((flags & 0x4000) != 0 && (object->apiobj.character_data->model_flags & 0x10) == 0 &&
         (object->apiobj.character_data->game_character->flags_090 & 0x8000) == 0) ||
        ((flags & 0x8000) != 0 && (object->apiobj.field_0x27c == -1 || normal->y > 0.0f))) {
        InstantKillParts(object, 1, 0.0f);
        if (object->apiobj.player_controlled && BonusWinner == -1) {
            const i32 coins = LoseCoins(object, 1);
            AddPickups(coins, 0, 0, 0, &object->apiobj.collision_position, NULL, 2.0f, -1, 1.0f, 2000000.0f, object, 1,
                       0, false);
        }
        KillPlayer(object, 2, 1, NULL);
        return 1;
    }
    return 0;
}

void FixUpCharacters(CHARFIXUP *fixup) {
    for (i32 i = 0; i < CHARCOUNT; ++i) {
        GCDataList[i] = GCDATA_DEFAULT;

        CHARACTERDATA &character = CDataList[i];
        if (character.name_id == -1) {
            character.name_id = tUNKNOWN;
        }
        if (character.move_fn == NULL) {
            character.move_fn = Move_CHARACTER;
        }
        if (character.animate_fn == NULL) {
            character.animate_fn = Animate_CHARACTER;
        }
    }

    if (fixup != NULL) {
        while (fixup->name != NULL) {
            if (fixup->id != NULL) {
                *fixup->id = (i16)CharIDFromName(fixup->name);
            }
            ++fixup;
        }
    }
}

void ExtraCharacterFixUpAfterConfig() {
    SetMoveAndAnimateFunctions(8, 8, 0, 0, -1, reinterpret_cast<void *>(Move_JEDI),
                               reinterpret_cast<void *>(Animate_JEDI), NULL);
    SetMoveAndAnimateFunctions(0x1000010, 0x10, 0, 0, -1, reinterpret_cast<void *>(Move_DROIDGENERIC), NULL, NULL);
    SetMoveAndAnimateFunctions(0x30, 0x30, 0, 0, -1, reinterpret_cast<void *>(Move_DROIDGENERIC),
                               reinterpret_cast<void *>(Animate_PROTOCOL), NULL);
    SetMoveAndAnimateFunctions(0x50, 0x50, 0, 0, -1, reinterpret_cast<void *>(Move_DROIDGENERIC),
                               reinterpret_cast<void *>(Animate_ASTROMECH),
                               reinterpret_cast<void *>(PostAnimate_ASTROMECH));
    SetMoveAndAnimateFunctions(0, 0, 0x800, 0x800, -1, reinterpret_cast<void *>(Move_CANNON),
                               reinterpret_cast<void *>(Animate_CANNON), NULL);
    SetMoveAndAnimateFunctions(0x2000, 0x2000, 0, 0, -1, reinterpret_cast<void *>(Move_VEHICLE),
                               reinterpret_cast<void *>(Animate_VEHICLE), NULL);
    SetMoveAndAnimateFunctions(0x40000000, 0x40000000, 0, 0, -1, reinterpret_cast<void *>(Move_BEAST),
                               reinterpret_cast<void *>(Animate_BEAST), NULL);
    SetMoveAndAnimateFunctions(0, 0, 0, 0, 4, reinterpret_cast<void *>(Move_DROIDGENERIC),
                               reinterpret_cast<void *>(Animate_BATTLEDROID), NULL);
    SetMoveAndAnimateFunctions(0, 0, 0, 0, 17, reinterpret_cast<void *>(Move_HOVERDROID),
                               reinterpret_cast<void *>(Animate_HOVERDROID), NULL);
    SetMoveAndAnimateFunctions(0, 0, 0, 0, 15, reinterpret_cast<void *>(Move_WALKER),
                               reinterpret_cast<void *>(Animate_WALKER), NULL);
    SetMoveAndAnimateFunctions(0, 0, 0, 0, 16, reinterpret_cast<void *>(Move_ATAT),
                               reinterpret_cast<void *>(Animate_ATAT), NULL);
    SetMoveAndAnimateFunctions(0, 0, 0, 0, 18, reinterpret_cast<void *>(Move_CRITTER),
                               reinterpret_cast<void *>(Animate_CRITTER), NULL);
    SetMoveAndAnimateFunctions(0, 0, 0, 0, 18, reinterpret_cast<void *>(Move_CRITTER),
                               reinterpret_cast<void *>(Animate_CRITTER), NULL);
    SetMoveAndAnimateFunctions(0, 0, 0, 0, 20, reinterpret_cast<void *>(Move_POD),
                               reinterpret_cast<void *>(Animate_POD), NULL);
    SetMoveAndAnimateFunctions(0, 0, 0, 0, 2, NULL, NULL, reinterpret_cast<void *>(PostAnimate_FETT));
    SetMoveAndAnimateFunctions(0, 0, 0, 0, 0, reinterpret_cast<void *>(Move_WEIRDO),
                               reinterpret_cast<void *>(Animate_WEIRDO), NULL);
    for (i32 i = 0; i < CHARCOUNT; ++i) {
        if ((GCDataList[i].flags_094[3] & 0x10) != 0) {
            CDataList[i].move_fn = Move_GEONOSIAN;
            CDataList[i].animate_fn = Animate_GEONOSIAN;
        }
    }
    if (id_DROIDEKA != -1) {
        CDataList[id_DROIDEKA].move_fn = Move_DROIDEKA;
        CDataList[id_DROIDEKA].animate_fn = Animate_DROIDEKA;
    }
    if (id_MINIDROIDEKA != -1) {
        CDataList[id_MINIDROIDEKA].move_fn = Move_DROIDEKA;
        CDataList[id_MINIDROIDEKA].animate_fn = Animate_DROIDEKA;
    }
    if (id_SUPERBATTLEDROID != -1) {
        CDataList[id_SUPERBATTLEDROID].move_fn = Move_SUPERBATTLEDROID;
        CDataList[id_SUPERBATTLEDROID].animate_fn = Animate_SUPERBATTLEDROID;
    }
    if (id_BARMAN != -1) {
        CDataList[id_BARMAN].move_fn = Move_BARMAN;
        CDataList[id_BARMAN].animate_fn = Animate_BARMAN;
    }
    if (id_JAWA != -1) {
        CDataList[id_JAWA].move_fn = Move_JAWA;
    }
    if (id_UGNAUGHT != -1) {
        CDataList[id_UGNAUGHT].move_fn = Move_JAWA;
    }
    if (id_DRAGBOMB != -1) {
        CDataList[id_DRAGBOMB].move_fn = Move_DRAGBOMB;
    }
    if (id_REPUBLICGUNSHIP != -1) {
        CDataList[id_REPUBLICGUNSHIP].move_fn = Move_REPUBLICGUNSHIP;
        CDataList[id_REPUBLICGUNSHIP].animate_fn = Animate_REPUBLICGUNSHIP;
    }
    if (id_REPUBLICGUNSHIP_GREEN != -1) {
        CDataList[id_REPUBLICGUNSHIP_GREEN].move_fn = Move_REPUBLICGUNSHIP;
        CDataList[id_REPUBLICGUNSHIP_GREEN].animate_fn = Animate_REPUBLICGUNSHIP;
    }
    if (id_SPEEDERBIKE != -1) {
        CDataList[id_SPEEDERBIKE].move_fn = Move_SPEEDERBIKE;
        CDataList[id_SPEEDERBIKE].animate_fn = Animate_SPEEDERBIKE;
    }
    if (id_PROBEDROID != -1) {
        CDataList[id_PROBEDROID].animate_fn = Animate_DEFAULT;
    }
    if (id_BODYGUARD != -1) {
        CDataList[id_BODYGUARD].move_fn = Move_JEDI;
        CDataList[id_BODYGUARD].animate_fn = Animate_JEDI;
    }
    if (id_IMPERIALGUARD != -1) {
        CDataList[id_IMPERIALGUARD].move_fn = Move_JEDI;
        CDataList[id_IMPERIALGUARD].animate_fn = Animate_JEDI;
    }
}

void ResetPlayerPacket(PLAYERPACKET_s *packet, CHARACTERDATA_s *) {
    packet->field_0x664 = 0.0f;
    packet->delayed_turn_timer = 0.0f;
    packet->context_state_flags &= static_cast<u8>(~0x01);
    packet->movement_lean_angle = 0;
    packet->secondary_lean_angle = 0;
    packet->tertiary_lean_angle = 0;

    Player_ResetContexts(packet);

    GAMEPAD_s *gamepad = packet->gamepad;
    gamepad->rumble_packet.amount = 0.0f;
    gamepad->allocated_5a &= static_cast<u8>(~GAMEPAD_RUNTIME_SUPPRESS_MOVEMENT);
    gamepad->buttons_held = 0;
    gamepad->buttons_pressed = 0;
    gamepad->buttons_released = 0;
    gamepad->left_directions = 0;
    gamepad->previous_left_directions = 0;
    gamepad->right_directions = 0;
    gamepad->previous_right_directions = 0;
    gamepad->unknown_20 = 0;
    gamepad->rumble_packet.time = 0.0f;
    gamepad->rumble_packet.duration = 0.0f;
    gamepad->rumble_packet.buzz_time = 0.0f;
    packet->gamepad->allocated_5a &= static_cast<u8>(~0x04);
    packet->gamepad->allocated_5a &= static_cast<u8>(~0x10);
    packet->secondary_flags &= static_cast<u8>(~0x04);
    packet->input_state = 0;
    packet->gamepad->operator_data = NULL;

    CharShadows_Reset(packet);
    packet->field_0x6c8 = 0;
    packet->field_0x6e8 = 0;
    packet->field_0x614 = 0;
    packet->field_0x618 = 0;
    packet->field_0x61c = 0;
    packet->field_0x620 = 0;
    packet->field_0x624 = 0;
    packet->field_0x628 = 0;
    packet->field_0x62c = 0;
    packet->field_0x630 = 0;

    ResetForceGlow(packet);
    packet->ground_height = 2000000.0f;
    packet->field_0x73c = 0.0f;
    packet->field_0x6fc = 0;
    packet->movement_flags &= static_cast<u8>(~0x01);
    packet->force_glow_index = -1;
    packet->movement_angle_0 = -1;
    packet->movement_angle_1 = qrand() <= 0x7fff ? 0x26 : 0x4f;
    packet->field_0x718 = 0.0f;
    packet->random_state[0] = static_cast<u8>(qrand() >> 8);
    packet->random_state[1] = static_cast<u8>(qrand() >> 8);
    packet->random_state[2] = static_cast<u8>(qrand() >> 8);
    packet->random_state[3] = static_cast<u8>(qrand() >> 8);
    packet->render_flags &= static_cast<u8>(~0x01);
    packet->field_0x71c = 0;
    packet->field_0x720 = 0;
    packet->field_0x728 = 0;
    packet->field_0x69c = 0;
    packet->field_0x690 = 0;
    packet->field_0x694 = 0;
    packet->field_0x688 = 0;
    packet->field_0x794 = 0;
    packet->field_0x771 &= static_cast<u8>(~0x0c);
    packet->field_0x604 = NULL;
    packet->surface_type = -1;
    packet->reset_up_direction = v010;
}

void SetFlicker(GameObject_s *object, float duration) {
    object->field_0x1024 = duration;
    object->flicker_kind = 0;
}

void ResetPlayerAI(GameObject_s *object) {
    object->ai.diversion_right = 0;
    object->ai.diversion_left = 0;
    object->field_0xefe_bit5 = 0;
    object->ai.circle_clockwise = 0;
    object->ai.intersection_connection = NULL;
    object->ai.intersection_target_connection = NULL;
    object->ai.animation_override_from = -1;
    object->ai.animation_override_to = -1;
    object->ai.special_move_node = NULL;
    object->field_0x1092 = 0;
    object->field_0x1093 = 0;
    object->field_0x1098 = 0;
    object->field_0x1094 = 0;
    object->field_0xf08 = 0;
    object->field_0xf0c = 0;
    object->field_0xf10 = 0;
    object->ai.frame_state = 0;
    object->field_0xf14 = 0;
    object->special_move_timer = 0.0f;
    memset(&object->ai.path_info, 0, sizeof(object->ai.path_info));
    object->ai.current_route = 0xff;
    object->ai.next_route = 0;
    object->ai.inside_path_node = -1;
    AISysGetCharacterPathPos(WORLD->ai_sys, &object->apiobj, &object->ai, 0xff, 1);
}

void InitPlayerAI(GameObject_s *object) {
    StarWars_AutoSetAICapabilities(object);
    u8 *b = reinterpret_cast<u8 *>(object);
    i32 can_pull_levers = CanPullLevers(object->id);
    object->can_pull_levers = can_pull_levers;
    b[0x4a6] &= 0xfe;
    object->ai.character_type_mask_low = 0;
    object->ai.character_type_mask_high = 0;
    if (FreePlay && !(object->apiobj.field_0x1f4 & 0x400)) {
        object->ai.character_type_mask = _0xffffffffffffffff;
    } else if (SpecialRouteCharacterTypeIDFn) {
        u8 *row = *reinterpret_cast<u8 **>(b + 0xcac);
        char *name = row ? *reinterpret_cast<char **>(row + 4) : object->apiobj.character_data->file;
        u8 type = SpecialRouteCharacterTypeIDFn(name);
        if (type != 0xff) {
            u64 mask = type <= 63 ? u64(1) << type : _0xffffffffffffffff;
            object->ai.character_type_mask_high = static_cast<u32>(mask >> 32);
            object->ai.character_type_mask_low = static_cast<u32>(mask);
        }
    }
    b[0x370] = 0;
    object->can_defend = 1;
    object->doomed_escape_locator = NULL;
    object->has_gun = (object->apiobj.character_data->model_flags >> 7) & 1;
    object->can_use_weapon = 1;
    object->keep_weapon_out = 0;
    object->can_hit_force_objects = 0;
    object->shoot_opponents = 0;
    object->ignore_players = 0;
    object->cannot_be_forced_back = 0;
    object->can_turn = 0;
    object->ignore_shove_system = 0;
    object->cannot_be_seen = 0;
    object->field_0xefc_bit2 = 0;
    object->bolts_dont_get_deflected_back = 0;
    object->dont_move = 0;
    object->dont_set_stopped_flag = 0;
    object->deflect_players = 0;
    object->doomed_escape_take_damage = 0;
    object->still_take_hit = 0;
    object->always_back_flip = 0;
    object->can_attack = 0;
    object->being_towed = 0;
    object->ignore_slide_terrain = 0;
    object->spline_follow_terrain = 0;
    object->catch_up_forbidden = 0;
    object->is_boss = 0;
    object->can_shoot_obstructions = 0;
    object->prefers_players = 0;
    object->no_gravity = 0;
    object->dont_aim_at = 0;
    object->can_be_carried = 0;
    object->time_based_update_disabled = 0;
    object->awkward_shape_override = 0;
    object->no_idle_speed = 0;
    object->pod_racer = 0;
    object->is_pod = 0;
    object->use_big_jump = 0;
    object->ignore_turn_around_spline = 0;
    object->run_speed_override = 1000000000.0f;
    object->walk_speed_override = 1000000000.0f;
    // The original scale-override sentinel; zero would hide the character.
    object->hover_height_override = 1000000000.0f;
    object->field_0x1038 = 1000000000.0f;
    object->can_move_when_deactivated = 0;
    object->dont_attack = 0;
    object->can_help_with_triggers = ((object->apiobj.field_0x1f4 >> 10) & 1) == 0;
    object->can_collide_with_objects = 0;
    *reinterpret_cast<u32 *>(b + 0x1058) = 0;
    *reinterpret_cast<f32 *>(b + 0x4ac) = DEFAULT_MOVE_RANGE;
    object->ai.movement_range_mode = !(DEFAULT_MOVE_RANGE <= 0.0f);
    object->ai.source_active = 0;
    object->sock_speed_override = 0;
    object->cable_released = 0;
    object->been_hit = 0;
    object->ignore_last_safe_path_pos = 0;
    object->immune_to_kill_terrain = 0;
    object->immune_to_bolts = 0;
    object->respawnable = (object->apiobj.character_data->model_flags >> 27) & 1;
    object->respawn_at_origin = 0;
    object->tag_disabled = 0;
    *reinterpret_cast<u32 *>(b + 0xecc) = 0;
    *reinterpret_cast<u32 *>(b + 0x394) = 0;
    *reinterpret_cast<u32 *>(b + 0x39c) = 0;
    object->only_attack_players = 0;
    object->cannot_drop_in = 0;
    object->not_with_party = 0;
    *reinterpret_cast<f32 *>(b + 0xed4) = 1.0f;
    *reinterpret_cast<f32 *>(b + 0xed0) = 0.0f;
    *reinterpret_cast<f32 *>(b + 0x3a0) = 1000000000.0f;
    object->ai.alerted = 0;
    object->ai.field_0x1e5_bit6 = 0;
    *reinterpret_cast<u32 *>(b + 0x3a4) = 0;
    *reinterpret_cast<u32 *>(b + 0x3ac) = 0;
    *reinterpret_cast<u32 *>(b + 0x2a0) = 0;
    *reinterpret_cast<u32 *>(b + 0x2a4) = 0;
    object->made_noise = 0;
    *reinterpret_cast<u32 *>(b + 0xebc) = 0;
    *reinterpret_cast<f32 *>(b + 0x3b0) = 1000000000.0f;
    *reinterpret_cast<u32 *>(b + 0xec0) = 0;
    *reinterpret_cast<u32 *>(b + 0x10b0) = 0;
    *reinterpret_cast<u32 *>(b + 0x10b4) = 0;
    *reinterpret_cast<u32 *>(b + 0xec4) = 0;
    *reinterpret_cast<f32 *>(b + 0x448) = 0.0f;
    *reinterpret_cast<u32 *>(b + 0xec8) = 0;
    *reinterpret_cast<f32 *>(b + 0xed8) = 0.0f;
    memset(b + 0xf48, 0, 0x68);
    b[0x1089] = 0;
    *reinterpret_cast<u32 *>(b + 0xfe4) = 0;
    *reinterpret_cast<u32 *>(b + 0x3b4) = 0;
    *reinterpret_cast<u32 *>(b + 0x294) = 0;
    *reinterpret_cast<u32 *>(b + 0x298) = 0;
    *reinterpret_cast<u32 *>(b + 0x29c) = 0;
    bool special = (object->apiobj.character_data->model_flags & 0x4000) &&
                   (b[0x27c] == 0xff || *reinterpret_cast<void **>(b + 0xcc0));
    object->apiobj.flags_low_bit1 = special;
    GAMECHARACTERDATA *config = object->apiobj.character_data->game_character;
    object->high_collision_priority = (config->flags_090 >> 13) & 1;
    b[0x1f9] &= 0xf7;
    b[0x1fa] &= 0xe7;
    object->skip_safe_position = 0;
    object->invulnerable = 0;
    object->hide_shadow = 0;
    b[0x108f] = 0;
    *reinterpret_cast<u32 *>(b + 0x10c0) = 0;
    *reinterpret_cast<u32 *>(b + 0x10d8) = 0;
    *reinterpret_cast<f32 *>(b + 0x1040) = 1.0f;
    *reinterpret_cast<u32 *>(b + 0x1044) = 0;
    object->no_tractor_beam = 0;
    object->speeder_hack = 0;
    object->field_0xf04_bit7 =
        object->apiobj.character_data->game_character->flag098_0_7;
    ResetPlayerAI(object);
}

void DeactivateGameObject(GameObject_s *object) {
    if (object == NULL) {
        return;
    }

    if (object->field_0xcc0 != NULL) {
        if ((object->apiobj.field_0x1f4 & 0x4000) != 0) {
            ReleaseTakeOver(object, 1);
        } else {
            KillGameObject(object->field_0xcc0, 4, 0);
            object->apiobj.character = 0;
        }
    }
    object->apiobj.character = 0;

    if (object->ai.field_0x134 != 0xff &&
        AIScriptSetBaseScriptStateByName(reinterpret_cast<AISCRIPTPROCESS *>(&object->ai),
                                         const_cast<char *>("InActive")) != 0) {
        object->ai.reset_mode = 0;
        WORLD->ai_sys->creatures[object->ai.field_0x134].activate_type = 2;
    } else {
        object->ai.reset_mode = 4;
    }
}

void DeactivateCharacter(char *name) {
    if (Mission_Active(NULL) != NULL || name == NULL)
        return;
    GameObject_s *object = GetNamedGameObject(WORLD->ai_sys, name);
    if (object != NULL && (FreePlay == 0 || (object->apiobj.field_0x1f4 & 0x400) != 0)) {
        DeactivateGameObject(object);
    }
}

void SetGameObjectCharacterData(GameObject_s *obj) {
    CHARACTERDATA *data = obj->apiobj.character_data;
    obj->apiobj.field_0xa8 = data->model_scale;
    obj->field_0x1008 = data->collision_radius;
    obj->character_bottom = data->bounds_min_y;
    obj->character_top = data->bounds_max_y;
    ScaleGameObject(obj);
}

void SetHitPoints(GameObject_s *obj, i32 hp) {
    obj->current_hp = (u8)hp;
    if ((i8)hp > (i32)(u32)obj->hitpoints) {
        obj->current_hp = obj->hitpoints;
    }
}

i32 MakePlayerList(i32 count) {
    u32 player_count = 0;

    for (i32 i = 0; i < count; i++) {
        GameObject_s *player = Player[i];
        if (player != NULL) {
            if (makeplayerlist_freeplay == 1) {
                PlayerList[player_count] = FreePlayModelList[i].model_id;
            } else if (makeplayerlist_freeplay != 2) {
                PlayerList[player_count] = player->id;
            }

            PlayerProgress[player_count].active = player->apiobj.player_controlled;

            bool unavailable = false;
            if (player->field_0x7a5 != 6 && player->weapon_scale_state != WEAPON_SCALE_RETRACTING) {
                unavailable = true;
                if ((player->field_0xe22 & 1) == 0) {
                    unavailable = player->weapon_scale_state != WEAPON_SCALE_IDLE;
                }
            }
            PlayerProgress[player_count].field_0x7 = unavailable;
            u32 coins = player->coinpacket != NULL ? player->coinpacket->coins : 0;
            PLAYERPROGRESS *p = &PlayerProgress[player_count];
            p->coins = coins;
            p->field_0xb = player->field_0xe31 == 1;

            if (player->apiobj.field_0x287 != 0) {
                p->hitpoints = player->hitpoints;
                p->field_0x9 = 4;
            } else {
                p->hitpoints = player->current_hp;
                p->field_0x9 = player->field_0xe38;
            }
            PlayerProgress[player_count].field_0xa = player->field_0x108e;
            PlayerProgress[player_count].field_0x4 = player->field_0x106e;
            PlayerProgress[player_count].field_0xc = player->field_0xdec;

            PlayerSuit[player_count] = player->suit;
            PlayerTorpedoCount[player_count] = player->torpedo != NULL ? player->torpedo->count : 0;
            player_count++;
        } else if (makeplayerlist_freeplay == 1 && player_count == 1 && WORLD != NULL &&
                   WORLD->current_level == HUB_LDATA && HUB_LDATA != NewLData) {
            PlayerList[1] = FreePlayModelList[i].model_id;
            PlayerProgress[1].active = 0;
            player_count = 2;
        }
    }

    for (i32 i = player_count; i < 8; i++) {
        PlayerList[i] = -1;
    }
    makeplayerlist_freeplay = 0;
    return player_count;
}

void Player_CopyEssentials(GameObject_s *source, GameObject_s *destination) {
    destination->pad_gamepad = source->pad_gamepad;
    destination->coinpacket = source->coinpacket;
    destination->gizforce_los_info = source->gizforce_los_info;
    destination->batarang = source->batarang;
    destination->torpedo = source->torpedo;
    destination->oldpos = source->oldpos;
    destination->hitpoints = source->hitpoints;
    destination->field_0xeb4 = source->field_0xeb4;
    destination->apiobj.field_0x1f4 = source->apiobj.field_0x1f4;
}

void ClearAICreatures() {
    GameObject_s *object = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->apiobj.flags_low & 1) != 0 && (object->apiobj.field_0x1f4 & 0x400) != 0) {
            FreeTorpedoPacket(&object->torpedo);
            RemoveGameObject(object, 1);
        }
    }
}

void StoreProgressAICharacter(LEVEL_PROGRESS_s *progress) {
    if (progress == NULL)
        return;
    progress->disabled_ai_object_mask[0] = 0;
    progress->disabled_ai_object_mask[1] = 0;
    GameObject_s *object = Obj;
    i32 count = HIGHGAMEOBJECT;
    for (i32 i = 0; i < count; ++i, ++object) {
        if ((object->apiobj.flags_low & 1) != 0 && (object->apiobj.field_0x1f4 & 0x400) != 0 &&
            object->ai.reset_mode == 4) {
            u64 bit = (u64)1 << i;
            progress->disabled_ai_object_mask[0] |= (u32)bit;
            progress->disabled_ai_object_mask[1] |= (u32)(bit >> 32);
        }
    }
}

void AICreatureResumeScript(GameObject_s *object) {
    AISCRIPT *script = object->ai.script_process.base_script;
    if (script != NULL) {
        AIScriptProcessorInit(WORLD->ai_sys, &object->ai, &object->ai.script_process, NULL, NULL, NULL, 0, script,
                              script->base_state);
        object->ai.script_process.active_ref_count = 0;
    }
}

i32 GetDefaultIdle(GameObject_s *obj) {
    CHARACTERDATA *character = obj->apiobj.character_data;
    GAMECHARACTERDATA *game_character = character->game_character;

    i32 animation;
    if (game_character->uses_weapon_action != 0) {
        animation = 25;
    } else {
        animation = (character->model_flags & 0x80) != 0 ? 118 : 25;
    }
    if (obj->batarang != NULL && *(reinterpret_cast<u8 *>(obj->batarang) + 0x7d) != 0) {
        return 151;
    }

    void **animations = obj->apiobj.character_model->model_data_b;
    void *idle = animations[animation];
    if (animations[1] == NULL && idle != NULL) {
        return animation;
    }
    if (((obj->field_0xe22 & 1) != 0 || obj->weapon_scale_state == WEAPON_SCALE_EXTENDING) && idle != NULL) {
        return animation;
    }
    return 1;
}

void ResetCharacterIdle(GameObject_s *object, i32 mode, i32 animation) {
    // Animation 151 belongs to the held-batarang override and deliberately
    // leaves the ordinary idle scheduler untouched.
    if (animation == 151) {
        return;
    }

    object->idle_animation = static_cast<i16>(animation);
    object->idle_animation_time = 0.0f;

    CHARACTERMODEL_s *model = object->apiobj.character_model;
    ANIMLIST_s *animation_info;
    i32 repetitions;
    // The signed > 0 test (rather than != 0) keeps the retail branch layout.
    if (model->model_data_b[object->idle_animation] != NULL &&
        (animation_info = static_cast<ANIMLIST_s *>(model->model_data_a[object->idle_animation]),
         repetitions = static_cast<u8>(animation_info->minimum_repetitions)) > 0) {
        const i32 maximum = static_cast<u8>(animation_info->maximum_repetitions);
        if (repetitions < maximum) {
            repetitions += qrand() / (0xffff / (maximum - repetitions) + 1);
        }
        object->idle_animation_limit =
            AnimDuration(object->id, object->idle_animation, 0.0f, 0.0f, 0) * repetitions - animduration_blendouttime;
    } else {
        object->idle_animation_limit = static_cast<f32>(qrand()) * (1.0f / 65535.0f) * 7.0f + 8.0f;
    }

    if (mode > 0) {
        object->idle_total_time = 0.0f;
        if (mode != 1) {
            object->previous_idle_animation = -1;
        }
    }
}

static void NewCharacterIdle(GameObject_s *object, i32 default_idle) {
    CHARACTERDATA *character = object->apiobj.character_data;
    GAMECHARACTERDATA *game_character = character->game_character;
    const i32 alternate_idle = game_character->uses_weapon_action == 0 && (character->model_flags & 0x80) != 0 ? 118 : 25;

    i32 candidates[233];
    i32 candidate_count = 0;
    CHARACTERMODEL_s *model = object->apiobj.character_model;
    for (i32 animation = 0; animation < 233; ++animation) {
        if (model->model_data_b[animation] == NULL) {
            continue;
        }
        ANIMLIST_s *info = static_cast<ANIMLIST_s *>(model->model_data_a[animation]);
        if ((info->flags & 0x10) == 0) {
            continue;
        }
        if (alternate_idle == default_idle) {
            if ((info->flags & 0x800) != 0) {
                candidates[candidate_count++] = animation;
            }
        } else if ((info->flags & 0x800) == 0) {
            candidates[candidate_count++] = animation;
        }
    }

    if (candidate_count == 0) {
        ResetCharacterIdle(object, 0, default_idle);
        return;
    }

    if (candidate_count != 1) {
        do {
            object->idle_animation = static_cast<i16>(candidates[qrand() / (0xffff / candidate_count + 1)]);
        } while (object->idle_animation == object->previous_idle_animation);
    } else {
        object->idle_animation = static_cast<i16>(candidates[0]);
    }

    ANIMLIST_s *info =
        static_cast<ANIMLIST_s *>(object->apiobj.character_model->model_data_a[object->idle_animation]);
    i32 repetitions = static_cast<u8>(info->minimum_repetitions);
    if (repetitions == 0) {
        repetitions = 1;
    } else {
        const i32 maximum = static_cast<u8>(info->maximum_repetitions);
        if (maximum != 0 && maximum > repetitions) {
            repetitions += qrand() / (0xffff / (maximum - repetitions) + 1);
        }
    }
    object->previous_idle_animation = object->idle_animation;
    if (repetitions > 1 &&
        (static_cast<ANIMLIST_s *>(object->apiobj.character_model->model_data_a[object->idle_animation])->flags &
         2) == 0) {
        repetitions = 1;
    }

    object->idle_animation_time = 0.0f;
    const f32 duration = AnimDuration(object->id, object->idle_animation, 0.0f, 0.0f, 0);
    object->idle_animation_limit = duration * repetitions - animduration_blendouttime;
}

i32 InitCreature(GameObject_s *obj, i32 id, i32 param) {
    addcreature_override_id_check = 0;
    if (id < 0) {
        return 0;
    }
    if (id > 0x153 || apicharsys->playermodelids[id] == -1) {
        return 0;
    }

    CHARACTERDATA *character_data = &apicharsys->char_data[id];
    obj->apiobj.character_data = character_data;
    GAMECHARACTERDATA *game_character_data = character_data->game_character;
    obj->field_0x1054 = game_character_data->layer_mask;
    obj->apiobj.field_0x1f4 = 0;
    obj->field_0x107c = -1;
    memset(obj->player_packet, 0, 0x798);
    obj->apiobj.field_0x27c = -1;

    const NUVEC start_position = *Player_StartPos(obj);
    if (param != 0) {
        obj->apiobj.field_0x1f4 |= 0x4002;
    } else {
        obj->apiobj.field_0x1f4 |= 2;
    }
    if ((WORLD->current_level->flags & 0x40000) == 0) {
        obj->apiobj.shadow_enabled = 1;
    }

    obj->pad_gamepad = GamePad_Allocate();
    obj->pad_gamepad->input_mode = 1;
    const u8 hitpoints = obj->apiobj.character_data->game_character->hitpoints;
    obj->hitpoints = hitpoints;
    obj->current_hp = hitpoints;
    ResetPlayerPacket(reinterpret_cast<PLAYERPACKET_s *>(obj->player_packet),
                      obj->apiobj.character_data);

    obj->apiobj.movement_direction = v000;
    const u8 field_0xf5 = obj->apiobj.character_data->game_character->field_0xf5;
    obj->field_0xe38 = 4;
    obj->field_0xe37 = field_0xf5;
    obj->id = static_cast<i16>(id);
    obj->apiobj.character_model = &apicharsys->models[apicharsys->playermodelids[id]];
    obj->suit = Suit_GetDefault(id);
    obj->ai.field_0x134 = 0xff;
    SetGameObjectCharacterData(obj);

    obj->apiobj.start_position = start_position;
    obj->apiobj.position = obj->apiobj.start_position;
    obj->field_0x1018 = 0.5f;
    obj->apiobj.initial_position = start_position;
    obj->apiobj.collision_position = obj->apiobj.initial_position;

    GetTopBot(obj);
    GameObjectDimensions(obj);
    obj->apiobj.anim_packet.animation_index = 1;

    i32 reset_animation = 1;
    if (obj->apiobj.character_model != NULL) {
        void **animation_table = obj->apiobj.character_model->model_data_b;
        if (animation_table[1] == NULL) {
            for (i32 i = 0; i < 0xe9; i++) {
                if (animation_table[i] != NULL) {
                    obj->apiobj.anim_packet.animation_index = static_cast<u16>(i);
                    reset_animation = i;
                    break;
                }
            }
        }
    }
    ResetAnimPacket(&obj->apiobj.anim_packet, reset_animation);
    ResetCharacterIdle(obj, 2, GetDefaultIdle(obj));
    ResetLights(&obj->apiobj.position, &obj->light_data, WORLD->rtl_set);

    obj->ai.mover_height = obj->apiobj.field_0x1dc + default_mover_extra;
    GameObjectOrigin(obj);
    obj->apiobj.last_safe_position = obj->apiobj.position;
    obj->saved_position = obj->apiobj.position;

    game_character_data = obj->apiobj.character_data->game_character;
    obj->is_female = (game_character_data->flags_090 >> 17) & 1;
    if (obj->id == id_MOSEISLEYCITIZEN) {
        SetLayers_MOSEISLEYCITIZEN(obj);
    } else if (obj->id == id_CANTINAALIEN) {
        SetLayers_CANTINAALIEN(obj);
    } else if (obj->id == id_CLOUDCITYCITIZEN) {
        SetLayers_CLOUDCITYCITIZEN(obj);
    } else if (obj->id == id_BOB) {
        SetLayers_BOB(obj);
    } else if (obj->id == id_GEONOSIAN) {
        obj->random_layer_variant = qrand() <= 0x7fff;
    }

    if ((obj->apiobj.character_data->game_character->flags_090 & 0x8000) != 0) {
        obj->apiobj.field_0x1f4 |= 0x20000;
    } else {
        obj->apiobj.field_0x1f4 &= ~0x20000;
    }
    return 1;
}

GameObject_s *AddCreature(i32 id, i32 param) {
    if ((u32)id >= 0x154) {
        return NULL;
    }
    if (apicharsys->playermodelids[id] == -1) {
        return NULL;
    }
    GameObject_s *g = AddGameObject(id);
    if (g == NULL) {
        return NULL;
    }
    InitCreature(g, id, param);
    return g;
}

void InitAICreatures(AISYS_s *system) {
    if (Mission_Active(NULL) != NULL) {
        return;
    }
    if (netclient != 0) {
        return;
    }
    if (system == NULL) {
        return;
    }

    for (i32 creature_index = 0; creature_index < system->creature_count; ++creature_index) {
        i32 member;
        AICREATURE &creature = system->creatures[creature_index];
        if ((creature.flags & AI_CREATURE_FLAG_SKIP_LOW_END) != 0 && g_lowEndLevelBehaviour != 0) {
            continue;
        }

        u8 count = creature.count;
        if (count == 0) {
            continue;
        }

        AIGROUP *group = NULL;
        for (member = 0; member < count; ++member) {
            if (NOAICREATURES != 0 && (GCDataList[creature.type].flags_090 & 0x40) == 0) {
                continue;
            }
            if (((static_cast<u64>(creature.active_mask) >> member) & 1) == 0) {
                continue;
            }

            GameObject_s *object = AddCreature(creature.type, 1);
            if (object == NULL) {
                count = creature.count;
                continue;
            }

            object->apiobj.flags_high &= static_cast<u8>(~APIOBJECT_HIGH_FLAG_CHARACTER);
            object->apiobj.field_0x1f4 |= APIOBJECT_MOTION_FLAG_AI_CONTROLLED;

            const u32 model_flags = apicharsys->char_data[creature.type].model_flags;
            if ((model_flags & 0x200) != 0) {
                object->apiobj.field_0x1f4 |= 0x404;
            } else if ((model_flags & 0x4) != 0) {
                object->apiobj.field_0x1f4 |= 0x401;
            }
            if ((model_flags & 0x1000) == 0) {
                object->field_0x1050 |= 1;
            } else {
                object->field_0x1050 |= 5;
            }
            object->ai.field_0x134 = static_cast<u8>(creature_index);

            if (member == 0 && creature.count > 1 && creature.start_stagger == 0.0f) {
                GAMECHARACTERDATA *character =
                    object->apiobj.character_data->game_character;
                group = CreateAIGroup(system, creature.count_across, creature.x_spacing, creature.z_spacing,
                                      character->run_speed);
            }
            if (group != NULL) {
                AddToAIGroup(group, &object->apiobj);
            }

            object->ai.area = creature.area;
            object->ai.locator = creature.locator;
            object->ai.respawn_locator = creature.respawn_locator;
            object->ai.creature_set = creature.set;
            count = creature.count;
        }
    }

    system->has_done_reset = 0;
}

void Players_Init(void) {
    memset(Player, 0, 8 * sizeof(Player[0]));

    if (netclient != 0) {
        return;
    }

    PLAYERCOUNT = 0;

    if ((WORLD->current_level->flags & 2) != 0) {
        i16 *list;
        i16 list0;

        if (FreePlay == 0 &&
                                 (Hub_UsePlayerList == 0 || HUB_ADATA == NULL || HUB_ADATA != WORLD->area) &&
                                 (UsePlayerList != 1 ||
                                  (PlayerList[0] != -1 &&
                                   (apicharsys->playermodelids[PlayerList[0]] == -1 ||
                                    (PlayerList[1] != -1 && apicharsys->playermodelids[PlayerList[1]] == -1))))) {
            list = Area_PlayerIDList;
            list0 = Area_PlayerIDList[0];
        } else {
            list = PlayerList;
            list0 = PlayerList[0];
        }

        if (LevelChangesInArea == 0 && UsePlayerList != 0 && PlayerProgress[0].active == 0 &&
            PlayerProgress[1].active != 0 && FreePlay == 0 && (WORLD->area->flags & 5) == 1 && list0 != -1 &&
            (list0 == Area_StoryModelList[0].model_id) && list[1] != -1 && list[1] == Area_StoryModelList[2].model_id &&
            list0 != list[1]) {
            list[0] = list[1];
            list[1] = list0;
        }

        i32 idx = 0;
        while (list[idx] != -1 && idx != 8) {
            GameObject_s *g = AddCreature(list[idx], 1);
            if (g != NULL) {
                i32 pi;
                u8 slot;
                GAMECHARACTERDATA *cd;

                PreResetCode(g);
                PostResetCode(g);

                pi = PLAYERCOUNT;
                g->oldpos = &OldPlrSPos[PLAYERCOUNT];
                Player[PLAYERCOUNT] = g;
                Player[pi]->batarang = &Batarang[pi];
                g->apiobj.field_0x27c = (char)pi;
                Player[pi]->torpedo = GetTorpedoPacket();

                g->field_0x1050 |= 1;
                g->field_0x108e = 0;
                PLAYERCOUNT = PLAYERCOUNT + 1;
                g->hitpoints = DEFAULT_PLAYERHITPOINTS;

                if (UsePlayerList != 0) {
                    char c = g->apiobj.field_0x27c;
                    *(u8 *)&g->apiobj.field_0x1f8 =
                        (u8)((*(u8 *)&g->apiobj.field_0x1f8 & 0x7f) | (PlayerProgress[c].active << 7));

                    if (Area == last_area) {
                        if (UsePlayerList == 1) {
                            g->field_0xe22 = (u8)((g->field_0xe22 & 0xfe) | (PlayerProgress[c].field_0x7 & 1));
                            SetHitPoints(g, PlayerProgress[c].hitpoints);
                            c = g->apiobj.field_0x27c;
                            g->field_0x108e = PlayerProgress[c].field_0xa;
                            g->field_0x106e = PlayerProgress[c].field_0x4;
                            g->field_0xdec = PlayerProgress[c].field_0xc;
                            g->suit = PlayerSuit[c];
                            if (g->torpedo != NULL) {
                                g->torpedo->count = PlayerTorpedoCount[c];
                            }
                        }
                    } else {
                        g->field_0xe22 &= 0xfe;
                        g->field_0x106e = 0;
                    }
                } else {
                    slot = g->apiobj.field_0x289;
                    g->apiobj.is_player = slot == 0;
                    PlayerProgress[slot].hitpoints = g->current_hp;
                    g->field_0x106e = 0;
                }

                cd = apicharsys->char_data[g->id].game_character;
                g->apiobj.viewdistance = cd->viewdistance;
                g->apiobj.heardistance = cd->heardistance;
                g->apiobj.maxviewheight = cd->maxviewheight;
                g->apiobj.minviewheight = cd->minviewheight;

                {
                    g->ai.nearest_opponent = NULL;
                    g->ai.pending_nearest_opponent = 0;
                    g->ai.opponent = NULL;
                    g->ai.pending_opponent = 0;
                    g->ai.field_0xe0 = 0x4e6e6b28;
                    g->ai.field_0xf0 = 0x4e6e6b28;
                    g->apiobj.field387_0x2a0 = 0;
                    g->apiobj.field388_0x2a4 = 0;
                    g->field_0xebc = 0;
                    g->field_0xec0 = 0;
                    g->opponent = NULL;
                    g->last_attacker = NULL;
                    g->alert_target = 0;
                    g->alert_target_timer = 0;
                    g->ai.antinode_timer = 0.0f;
                    g->field_0xec4 = 0;
                    g->timer_ed8 = 0;
                    g->field_0xec8 = 0;
                    g->ai.alerted = 0;
                    g->ai.field_0x1e5_bit6 = 0;
                    g->made_noise = 0;
                    g->reset_grounding = 1;
                    g->been_hit = 0;
                }
            }
            idx++;
            if (bonusmodearcade != 0 || (HUB_ADATA != NULL && HUB_ADATA == WORLD->area) || (VehicleArea != 0))
                break;
        }
    }

    UsePlayerList = 0;

    if (Player[0] != NULL) {
        Player[0]->coinpacket = CoinPacket;
        Player[0]->coinpacket->lastcoin = LEGOOBJ_DEFAULTLASTCOIN;
        if (Area == last_area) {
            Player[0]->coinpacket->coins = PlayerProgress[0].coins;
        } else {
            Player[0]->coinpacket->coins = 0;
        }
        Player[0]->gizforce_los_info = GizForceLOSInfo;
        memcpy(BackUpPlayers, Player[0], 0x439 * 4);
    }

    if (Player[1] != NULL) {
        Player[1]->coinpacket = CoinPacket + 1;
        Player[1]->coinpacket->lastcoin = LEGOOBJ_DEFAULTLASTCOIN;
        if (Area == last_area) {
            Player[1]->coinpacket->coins = PlayerProgress[1].coins;
        } else {
            Player[1]->coinpacket->coins = 0;
        }
        Player[1]->gizforce_los_info = &GizForceLOSInfo[1];
        memcpy(BackUpPlayers + 0x439, Player[1], 0x439 * 4);
    }

    i32 id0 = (Player[0] != NULL) ? Player[0]->id : -1;
    i32 id1 = (Player[1] != NULL) ? Player[1]->id : -1;
    RememberPlayerIDs(0, id0, id1);
}

void ResetPlayerMoves(GameObject_s *object) {
    ResetPlayerPacket(reinterpret_cast<PLAYERPACKET_s *>(object->player_packet),
                      object->apiobj.character_data);
    object->fall_acceleration_timer = 0.0f;
    object->hud_icon_timer = 0.0f;
    object->apiobj.movement_direction = v000;
    object->input_toggle_hold_time = TOGGLEHOLDTIME;
    object->reset_lighting = 1;
    ResetCharacterIdle(object, 2, GetDefaultIdle(object));
    if (object->apiobj.character_model->model_data_b[1] != NULL) {
        ResetAnimPacket(&object->apiobj.anim_packet, 1);
        SetAnimTimeRandom(object->apiobj.character_model, &object->apiobj.anim_packet);
    } else {
        ResetAnimPacket(&object->apiobj.anim_packet, -1);
    }
    object->apiobj.field_0x27e = 0;
    object->apiobj.field_0x27d = 0;
    SetGameObjectCharacterData(object);
    object->spawn_protection_timer = 0.0f;
    SetFlicker(object, 0.0f);
    ResetCoinPacket(object->coinpacket);
    object->apiobj.respawn_timer = 0.0f;
    object->apiobj.flags_high &= 0xdf;
    DrawOffsetCode(object, 1);
}

void ResetAICreature(GameObject_s *object, AISYS_s *system) {
    if (object == NULL) {
        return;
    }

    PreResetCode(object);
    PostResetCode(object);
    if (system == NULL) {
        return;
    }

    InitPlayerAI(object);
    ResetPlayerMoves(object);
    Player_ClearContext(object, 1);
    Player_ResetContexts(reinterpret_cast<PLAYERPACKET_s *>(object->player_packet));

    auto *character_data = object->apiobj.character_data;
    object->hitpoints = character_data->game_character->hitpoints;
    object->current_hp = object->hitpoints;
    object->field_0xe37 = character_data->game_character->field_0xf5;
    object->field_0xe38 = 4;

    AICREATURE &creature = system->creatures[object->ai.field_0x134];
    object->ai.creature_set = creature.set;
    object->ai.zero_acceleration = 0;
    object->ai.wall_spline_mode = (creature.flags & AI_CREATURE_FLAG_FORMATION_REVERSED) != 0;
    object->apiobj.heardistance = creature.hear_distance;
    object->apiobj.maxviewheight = creature.max_view_height;
    object->apiobj.minviewheight = creature.min_view_height;
    object->apiobj.viewdistance = creature.view_distance;

    NUVEC offset;
    offset.x = static_cast<f32>((object->ai.group_column + 1) / 2) * creature.x_spacing;
    if ((object->ai.group_column & 1) != 0) {
        offset.x = -offset.x;
    }
    offset.y = 0.0f;
    offset.z = -creature.z_spacing * static_cast<f32>(object->ai.group_row);

    i32 angle;
    AIPATHINFO *path_info;
    if (object->ai.respawn_count != 0 && object->ai.respawn_locator != NULL) {
        angle = object->ai.respawn_locator->flags;
        NuVecRotateY(&offset, &offset, angle);
        NuVecAdd(&object->apiobj.position, &offset, &object->ai.respawn_locator->position);
        AILOCATOR *locator = object->ai.respawn_locator;
        object->ai.respawn_locator = NULL;
        path_info = &locator->path_info;
    } else {
        angle = creature.y_rot;
        NuVecRotateY(&offset, &offset, angle);
        NuVecAdd(&object->apiobj.position, &offset, &creature.pos);
        path_info = &creature.path_info;
    }

    object->apiobj.collision_position = object->apiobj.position;
    object->apiobj.start_position = object->apiobj.position;
    object->apiobj.initial_position = object->apiobj.position;
    plr_lastpos = object->apiobj.position;
    object->apiobj.velocity = v000;
    object->reset_velocity = v000;

    InitSurfaceInfo(object);
    SetObjOnSurface(object, 0);
    object->apiobj.field_0x276 = static_cast<u16>(angle);
    object->apiobj.facing_angle = static_cast<u16>(angle);
    object->apiobj.movement_facing_angle = static_cast<u16>(angle);
    NuVecRotateYValZ(&object->facing_direction, 1.0f, angle & 0xffff);

    AIPACKET *packet = reinterpret_cast<AIPACKET *>(&object->ai);
    AISysCharacterSetPath(packet, path_info->path);
    AISysCharacterSetPathCnx(packet, &object->apiobj.position, path_info->connection, path_info->direction);
    object->apiobj.field_0x287 = 0;

    AISCRIPTPROCESS *processor = &object->ai.script_process;
    AIScriptProcessorInit(WORLD->ai_sys, packet, processor, &creature, creature.script_name, NULL, 1, NULL, NULL);
    object->ai.current_route = 0xff;
    object->ai.inside_path_node = -1;
    object->ai.next_route = 0;
    AISysGetCharacterPathPos(WORLD->ai_sys, &object->apiobj, packet, 0xff, static_cast<i8>(object->apiobj.field_0x27d));

    ResetAnimPacket(&object->apiobj.anim_packet, 1);
    SetAnimTimeRandom(object->apiobj.character_model, &object->apiobj.anim_packet);
    object->ai.formation_commander = 0;
    object->field_0x1092 = 0;
    object->field_0x1093 = 0;
    object->ai.movement_stopping_distance = 0;
    object->special_move_timer = 0.0f;
    object->ai.movement_destination = object->apiobj.position;
    object->ai.movement_target = NULL;
    PortalGameObject(object, 1, 1, -1, WORLD->current_gscn);

    object->apiobj.flags_high |= APIOBJECT_HIGH_FLAG_CHARACTER;
    ++object->ai.respawn_count;
    object->ai.reset_mode = AI_CREATURE_RESET_ACTIVE;

    if (object->ai.group != NULL) {
        object->ai.group->member_is_alive |= static_cast<u32>(object->ai.group_member_index < 32)
                                             << object->ai.group_member_index;

        AIROW &group_row = object->ai.group->rows[object->ai.group_row];
        const u8 member_column = object->ai.group_member_index - creature.count_across * object->ai.group_row;
        group_row.is_alive |= static_cast<u8>(static_cast<u32>(member_column < 8) << member_column);
        if (object->ai.group_column == 0) {
            group_row.pos = object->apiobj.position;
            group_row.path_info = object->ai.path_info;
            group_row.y_rot = object->apiobj.field_0x276;
            group_row.is_turning = 0;
            group_row.next_connection = NULL;
        }
    }

    object->apiobj.last_safe_position = object->apiobj.position;
    object->saved_position = object->apiobj.position;
    if ((object->apiobj.character_data->model_flags & 0x20000000) != 0 &&
        object->apiobj.character_model->model_data_b[0x41] != NULL) {
        object->context_animation_timer = 1000000000.0f;
        object->field_0x7a5 = 0x17;
        object->context_animation = 0x41;
        ResetAnimPacket(&object->apiobj.anim_packet, 0x41);
    }
}

void ResetAICreatures(AISYS_s *system) {
    if (system == NULL || system->has_done_reset != 0) {
        return;
    }
    system->has_done_reset = 1;

    GameObject_s *objects = Obj;
    for (i32 object_index = 0; object_index < HIGHGAMEOBJECT; ++object_index, ++objects) {
        GameObject_s &object = *objects;
        if ((object.apiobj.field_0x1f8 & APIOBJECT_FLAG_IN_USE) == 0) {
            continue;
        }
        if ((object.apiobj.field_0x1f4 & APIOBJECT_MOTION_FLAG_AI_CONTROLLED) == 0) {
            continue;
        }

        object.apiobj.flags_high &= static_cast<u8>(~APIOBJECT_HIGH_FLAG_CHARACTER);
        LEVEL_PROGRESS_s *progress = WORLD->level_progress;
        if (progress != NULL && ((((static_cast<u64>(progress->disabled_ai_object_mask[1]) << 32) |
                                    progress->disabled_ai_object_mask[0]) >>
                                   object_index) &
                                  1) != 0) {
            object.ai.reset_mode = AI_CREATURE_RESET_DISABLED;
            object.apiobj.field_0x287 = 1;
            continue;
        }

        AICREATURE &creature = system->creatures[object.ai.field_0x134];
        object.ai.respawn_count = 0;
        object.ai.reset_mode = AI_CREATURE_RESET_READY;

        AIPACKET *packet = reinterpret_cast<AIPACKET *>(&object.ai);
        AISCRIPTPROCESS *processor = &object.ai.script_process;
        AIScriptProcessorInit(WORLD->ai_sys, packet, processor, &creature, creature.script_name, "InActive", 1, NULL,
                              NULL);
        if (processor->state != NULL && processor->state->name != NULL) {
            if (NuStrICmp(processor->state->name, "InActive") == 0) {
                creature.activate_type = 2;
            }
        }

        if (creature.activate_type != 0) {
            continue;
        }
        if (Game.save_version < creature.activation_difficulty) {
            object.ai.reset_mode = AI_CREATURE_RESET_DISABLED;
            continue;
        }
        if (creature.count > 1) {
            const f32 start_stagger = creature.start_stagger;
            if (start_stagger > 0.0f && object.ai.group_member_index != 0) {
                object.ai.reset_mode = AI_CREATURE_RESET_STAGGERED;
                object.ai.spawn_delay =
                    static_cast<f32>(static_cast<u32>(object.ai.group_member_index)) * start_stagger;
                continue;
            }
        }

        ResetAICreature(&object, system);
    }
}

GameObject_s *ActivateCharacter(char *name, nuvec_s *position, i32 angle) {
    if (Mission_Active(NULL) != NULL)
        return NULL;
    if (name == NULL)
        return NULL;
    GameObject_s *object = GetNamedGameObject(WORLD->ai_sys, name);
    if (object == NULL || (object->apiobj.flags_high & 0x10) != 0)
        return NULL;
    if (FreePlay != 0 && (object->apiobj.field_0x1f4 & 0x400) == 0)
        return NULL;
    if (object->ai.field_0x134 != 0xff) {
        ResetAICreature(object, WORLD->ai_sys);
    } else {
        object->apiobj.flags_high |= 0x10;
        AIScriptSetBaseScriptStateByName(reinterpret_cast<AISCRIPTPROCESS *>(&object->ai), const_cast<char *>("Base"));
        if (position != NULL) {
            object->apiobj.position = *position;
            object->apiobj.field_0x276 = angle;
            object->apiobj.facing_angle = angle;
            object->apiobj.movement_facing_angle = angle;
            AISysGetCharacterPathPos(WORLD->ai_sys, &object->apiobj, &object->ai, 0xff, 1);
            object->apiobj.initial_position = object->apiobj.position;
            object->apiobj.collision_position = object->apiobj.position;
            plr_lastpos = object->apiobj.position;
            object->apiobj.start_position = object->apiobj.position;
            object->apiobj.respawn_position = object->apiobj.position;
            object->apiobj.last_safe_position = object->apiobj.position;
            object->saved_position = object->apiobj.position;
            object->reset_velocity = v000;
            object->apiobj.velocity = v000;
            InitSurfaceInfo(object);
            SetObjOnSurface(object, 0);
        }
    }
    LightGameObject(object, WORLD->rtl_set);
    return object;
}

i32 NewPlayerCharacter(GameObject_s *object, i32 id, i32 old_id, i32) {
    if (id == old_id)
        return 0;
    if (id < 0 || id >= CHARCOUNT || apicharsys->playermodelids[id] == -1)
        return 0;
    Shards_HandleLostObj(WORLD, object);
    if (VehicleArea == 0)
        AddGameDebris(WORLD->debris_sys, 0x5c, &object->apiobj.collision_position);
    i8 context = object->character_context;
    i16 lean = object->movement_lean_angle;
    u32 lean_enabled = object->apiobj.character_data->model_flags & 0x2000;
    LoseHelmet(object, 0, 1);
    DestroySnakeBody(object);
    object->id = id;
    u8 saved_flags = object->apiobj.respawn_enabled;
    u8 health = object->current_hp;
    NUVEC velocity = object->apiobj.velocity;
    u8 hitpoints = object->hitpoints;
    object->apiobj.character_model = &apicharsys->models[apicharsys->playermodelids[id]];
    object->apiobj.character_data = &apicharsys->char_data[id];
    object->takeover_source = NULL;
    object->suit = Suit_GetDefault(id);
    u32 frame_state = object->ai.frame_state;
    u32 saved_f14 = object->field_0xf14;
    AILOCATOR_s *saved_escape_locator = object->doomed_escape_locator;
    u8 saved_efe = object->field_0xefe_bit5;
    u8 route = object->ai.current_route;
    u8 next_route = object->ai.next_route;
    AIPATHINFO path = object->ai.path_info;
    InitPlayerAI(object);
    object->field_0xefe_bit5 = saved_efe;
    object->doomed_escape_locator = saved_escape_locator;
    object->ai.next_route = next_route;
    object->field_0xf14 = saved_f14;
    object->field_0x1004 = 1.0f;
    object->ai.current_route = route;
    object->ai.frame_state = frame_state;
    object->ai.path_info = path;
    GAMECHARACTERDATA *data = object->apiobj.character_data->game_character;
    object->field_0x1054 = data->layer_mask;
    object->field_0xe37 = data->field_0xf5;
    object->field_0xe38 = 4;
    Player_ClearContext(object, 1);
    ResetPlayerMoves(object);
    SetGameObjectCharacterData(object);
    ResetAnimPacket(&object->apiobj.anim_packet, -1);
    Player_ResetContexts(reinterpret_cast<PLAYERPACKET_s *>(object->player_packet));
    GetTopBot(object);
    GameObjectDimensions(object);
    object->hud_icon_timer = 2.0f;
    object->input_toggle_hold_time = TOGGLEHOLDTIME;
    object->reset_lighting = 1;
    InitSurfaceInfo(object);
    i32 on_surface = SetObjOnSurface(object, 1);
    GizForce_ResetLOS(object);
    object->camera_ray_blocked = 0;
    object->current_hp = health;
    object->hitpoints = hitpoints;
    object->field_0xef0 = 0;
    object->pause_context_state = 0;
    object->apiobj.respawn_enabled = saved_flags;
    ResetMiniAnimPacket(&object->mini_animation, -1);
    object->weapon_scale = (object->field_0xe22 & 1) != 0 ? 1.0f : 0.0f;
    object->weapon_scale_state = WEAPON_SCALE_IDLE;
    if (!(on_surface))
        object->apiobj.velocity.y = velocity.y;
    else
        object->ground_contact_grace_timer = 0.2f;
    if (context == 0x33 && StartSlide(object, 0)) {
        object->apiobj.velocity.x = velocity.x;
        object->apiobj.velocity.z = velocity.z;
    }
    if (object->apiobj.velocity.y == 0.0f)
        object->apiobj.velocity.y = -0.1f;
    if (lean_enabled && (object->apiobj.character_data->model_flags & 0x2000) != 0)
        object->movement_lean_angle = lean;
    data = apicharsys->char_data[object->id].game_character;
    f32 viewdistance = data->viewdistance;
    f32 heardistance = data->heardistance;
    f32 maxviewheight = data->maxviewheight;
    f32 minviewheight = data->minviewheight;
    u32 flags = object->apiobj.character_data->game_character->flags_090;
    object->apiobj.viewdistance = viewdistance;
    object->apiobj.heardistance = heardistance;
    object->apiobj.maxviewheight = maxviewheight;
    object->apiobj.minviewheight = minviewheight;
    object->is_female = (flags >> 17) & 1;
    if (object->id == id_MOSEISLEYCITIZEN) {
        SetLayers_MOSEISLEYCITIZEN(object);
    } else if (object->id == id_CANTINAALIEN) {
        SetLayers_CANTINAALIEN(object);
    } else if (object->id == id_CLOUDCITYCITIZEN) {
        SetLayers_CLOUDCITYCITIZEN(object);
    } else if (object->id == id_BOB) {
        SetLayers_BOB(object);
    } else if (object->id == id_GEONOSIAN) {
        object->random_layer_variant = qrand() <= 0x7fff;
    }
    if ((object->apiobj.character_data->game_character->flags_090 & 0x8000) != 0)
        object->apiobj.field_0x1f4 |= 0x20000;
    else
        object->apiobj.field_0x1f4 &= ~0x20000;
    return 1;
}

void ResetPlayer(GameObject_s *obj, i32 reset_moves, nuvec_s *position, i32 snap_to_surface) {
    if (obj == NULL) {
        return;
    }

    i32 restore_hitpoints = 0;
    if (obj->apiobj.field_0x27c != -1)
        restore_hitpoints = obj->field_0x7a5 == 0x2b;

    if (reset_moves != 0) {
        if (position != NULL) {
            obj->apiobj.position = *position;
        } else {
            const NUVEC *start_position = Player_StartPos(obj);
            if (start_position != NULL) {
                obj->apiobj.position = *start_position;
            }
        }

        if (obj->apiobj.field_0x27c != -1) {
            obj->reset_grounding = 1;
        }

        ResetPlayerMoves(obj);
        obj->apiobj.initial_position = obj->apiobj.position;
        obj->apiobj.collision_position = obj->apiobj.position;
        plr_lastpos = obj->apiobj.position;
        obj->apiobj.start_position = obj->apiobj.position;

        obj->reset_velocity = v000;
        obj->apiobj.velocity = v000;

        GetTopBot(obj);
        GameObjectDimensions(obj);
        obj->drawn_last_frame = 0;
        obj->use_model_origin = 0;
        obj->apiobj.field_0x288 = 0;
        GameObjectOrigin(obj);

        ResetRumble(&obj->pad_gamepad->rumble_packet);
        ResetLights(&obj->apiobj.position, &obj->light_data, WORLD->rtl_set);
        ResetMiniAnimPacket(&obj->mini_animation, -1);

        obj->sock_position.location.sock = -1;
        obj->sock_position.location.segment = -1;
        f32 surface_y = kInvalidSurfaceHeight;
        if (WORLD->sock_sys != NULL) {
            if (Door_NextSock != -1 && WORLD->sock_sys->sock[Door_NextSock].valid != 0) {
                complexsockposition_forcesock = Door_NextSock;
                movegamecamera_forcesock = Door_NextSock;
            }
            ComplexSockPosition(WORLD->sock_sys, &obj->apiobj.position, -1, -1, &obj->sock_position);
            ComplexSockAngles(&obj->sock_angles);
            const i8 sock_index = obj->sock_position.location.sock;
            if (obj->apiobj.field_0x27c < 2 && sock_index != -1) {
                if (!(BONUS_GUNSHIP_ADATA != NULL && BONUS_GUNSHIP_ADATA == WORLD->area)) {
                    if (BATTLEOVERCORUSCANT_ADATA != NULL && BATTLEOVERCORUSCANT_ADATA == WORLD->area) {
                        SOCK *sock = &WORLD->sock_sys->sock[sock_index];
                        if ((sock->flags & SOCK_FLAG_MISSING_C_OR_D) == 0) {
                            obj->apiobj.position = obj->sock_position.midpoint;
                            if (Player[0] != NULL && Player[0]->apiobj.player_controlled && Player[1] != NULL &&
                                Player[1]->apiobj.player_controlled) {
                                NUVEC offset;
                                f32 side = obj == Player[0] ? 1.0f : -1.0f;
                                NuVecNorm(&offset, &sock->segments[obj->sock_position.location.segment].planes[4]);
                                NuVecScale(&offset, &offset, side);
                                NuVecAdd(&obj->apiobj.position, &obj->apiobj.position, &offset);
                            }
                            obj->apiobj.initial_position = obj->apiobj.position;
                            obj->apiobj.collision_position = obj->apiobj.position;
                            plr_lastpos = obj->apiobj.position;
                            obj->apiobj.start_position = obj->apiobj.position;
                        }
                        snap_to_surface = 0;
                    }
                } else {
                    obj->apiobj.position = obj->sock_position.midpoint;
                    surface_y = FindGunshipHoverHeight(obj);
                    if (WORLD->current_level == BONUS_GUNSHIPA_LDATA && reinterpret_cast<u8 *>(LevFlag)[0] != 0) {
                        obj->apiobj.position.x = 12.0f + obj->apiobj.position.x;
                    }
                    snap_to_surface = 0;
                }
            }
        }

        i32 player_index = obj->apiobj.field_0x27c;
        if (static_cast<u8>(player_index) > 7) {
            player_index = obj->apiobj.field_0x289;
        }

        const u16 facing = static_cast<u16>(PlayerStart[player_index].angle);
        obj->apiobj.pitch_angle = 0;
        obj->apiobj.roll_angle = 0;
        obj->apiobj.movement_facing_angle = facing;
        obj->apiobj.facing_angle = facing;
        obj->apiobj.field_0x276 = facing;
        NuVecRotateYValZ(&obj->facing_direction, 1.0f, facing);

        obj->current_speed_mul = 1.0f;
        obj->field_0xc38 = 0.0f;
        CurrentStart(obj, 0, 1);
        obj->drawn_last_frame = 0;
        obj->has_been_drawn = 0;
        obj->touched_ground = 0;
        obj->apiobj.model_draw_result = 1;
        obj->use_model_origin = 0;
        obj->apiobj.field_0x288 = 0;
        obj->field_0x1084 = 0;

        InitSurfaceInfo(obj);
        if (surface_y == kInvalidSurfaceHeight) {
            surface_y = GetHoverPosY(obj);
        }
        if (snap_to_surface == 0 || (obj->apiobj.character_data->model_flags & 0x2000) != 0) {
            if (surface_y != kInvalidSurfaceHeight) {
                obj->apiobj.position.y = surface_y;
                obj->apiobj.initial_position = obj->apiobj.position;
                obj->apiobj.collision_position = obj->apiobj.position;
                plr_lastpos = obj->apiobj.position;
                obj->apiobj.start_position = obj->apiobj.position;
            }
        } else {
            SetObjOnSurface(obj, 0);
        }

        GizForce_ResetLOS(obj);
        PortalGameObject(obj, 1, 1, -1, WORLD->current_gscn);

        if ((ResetBits & 2) != 0 || obj->apiobj.field_0x287 != 0 || restore_hitpoints) {
            SetHitPoints(obj, DEFAULT_PLAYERHITPOINTS);
            obj->field_0xe38 = 4;
        }
        if ((ResetBits & 8) != 0) {
            const i32 progress_index = obj->apiobj.field_0x27c;
            if (PlayerProgress[progress_index].field_0xb != 0) {
                obj->field_0xe31 = 1;
            }
            obj->field_0xe38 = PlayerProgress[progress_index].field_0x9;
        }

        ResetPlayerAI(obj);
        obj->apiobj.last_safe_position = obj->apiobj.position;
        obj->saved_position = obj->apiobj.position;
        if ((obj->apiobj.character_data->model_flags & 0x2000) != 0) {
            obj->in_narrow_socket = ObjInNarrowSock(obj, WORLD->sock_sys, WORLD->level_idx);
            f32 speed = GetVehicleSpeedMul(obj, 0.0f);
            obj->field_0xdc8 = speed;
            if (speed > 0.0f) {
                obj->apiobj.velocity.x = NU_SIN_LUT(obj->apiobj.facing_angle) * speed;
                obj->apiobj.velocity.z = speed * NU_COS_LUT(obj->apiobj.facing_angle);
            }
        } else {
            obj->field_0xdc8 = 0.0f;
        }
    } else {
        obj->field_0xdc8 = 0.0f;
    }

    obj->field_0x1004 = 1.0f;
    obj->field_0x101c = 0.0f;
    obj->field_0xda8 = 0.0f;
    obj->field_0xd78 = 1.0f;
    obj->apiobj.field_0x214 = kInvalidSurfaceHeight;
    obj->field_0xdbc = 0.0f;
    obj->field_0xf1c = 0.0f;
    obj->field_0xc54 = -1.0f;
    obj->field_0xde0 = 0.0f;
    obj->apiobj.field_0x287 = 0;
    obj->field_0xe36 = 0;
    obj->apiobj.field_0x285 = 0;
    obj->apiobj.flags_low &= 0x83;
    obj->apiobj.flags_high &= 0xfa;
    obj->apiobj.ignore_antinodes = 0;
    obj->apiobj.field_0x1f4 |= 0x100u;
    obj->apiobj.field_0x1f4 ^= 0x100u;
    obj->reset_lighting = 1;
    obj->field_0xe21_bit7 = 1;
}

void SetPlayerGroupPosition(f32 x, f32 y, f32 z) {
    NUVEC offset = {0.0f, 0.0f, 0.2f};
    for (i32 i = 0; i < PLAYERCOUNT; i++) {
        NUVEC position = {x, y, z};
        NuVecAdd(&position, &position, &offset);
        ResetPlayer(Player[i], 1, &position, 1);
        NuVecRotateY(&offset, &offset, 0x2000);
    }
}

void UpdateCharacterIdle(GameObject_s *object) {
    if (object->apiobj.character_model == NULL) {
        return;
    }

    CHARACTERDATA *character = object->apiobj.character_data;
    GAMECHARACTERDATA *game_character = character->game_character;
    const i32 alternate_idle = game_character->uses_weapon_action == 0 && (character->model_flags & 0x80) != 0 ? 118 : 25;
    ANIMPACKET_s &packet = object->apiobj.anim_packet;
    const i16 requested = packet.requested_animation;

    i32 idle;
    if (requested == 1 && packet.previous_animation == alternate_idle) {
        idle = 1;
    } else if (requested == alternate_idle && packet.previous_animation == 1) {
        idle = alternate_idle;
    } else if (requested != 1 && requested != alternate_idle) {
        idle = GetDefaultIdle(object);
    } else {
        idle = -1;
    }
    if (idle != -1) {
        ResetCharacterIdle(object, 1, idle);
        return;
    }

    if (packet.requested_animation == 1) {
        object->idle_total_time += FRAMETIME;
        object->idle_animation_time += FRAMETIME;
        if (object->idle_animation_time >= object->idle_animation_limit) {
            if (object->idle_animation == 1) {
                NewCharacterIdle(object, 1);
            } else {
                ResetCharacterIdle(object, 1, 1);
            }
        }
    } else if (packet.requested_animation == alternate_idle) {
        object->idle_total_time += FRAMETIME;
        object->idle_animation_time += FRAMETIME;
        if (!(object->idle_animation_time < object->idle_animation_limit)) {
            if (object->idle_animation == alternate_idle) {
                NewCharacterIdle(object, alternate_idle);
            } else {
                ResetCharacterIdle(object, 1, alternate_idle);
            }
        }
    } else {
        ResetCharacterIdle(object, 1, GetDefaultIdle(object));
        return;
    }
    packet.requested_animation = object->idle_animation;
}

void KeepOnScreen(GameObject_s *object) {
    const f32 previous_keep_time = object->field_0xda8;
    object->field_0xda8 = 0.0f;

    if (newgamecam != 0 || object->kept_on_screen)
        return;
    i32 controlled = 0;
    for (i32 index = 0; index < 8; ++index) {
        GameObject_s *player = Player[index];
        if (player != NULL && player->character_context == 0x51 && player->field_0x788 != NULL &&
            static_cast<TECHNO *>(player->field_0x788)->controlled_object == object)
            controlled = 1;
    }
    if (!object->apiobj.is_player && controlled == 0)
        return;
    if (object->apiobj.field_0x287 != 0) {
        return;
    }
    if (object->character_context == 0x2b || !object->has_been_drawn || object->character_context == 0x47) {
        return;
    }
    if (object->character_context == 0x0f || object->character_context == 0x1f || object->character_context == 0x46 ||
        object->character_context == 0x51 || MiniCutCam != 0 || GetMenuID() != -1) {
        return;
    }

    if (WORLD->current_level == BONUS_GUNSHIPA_LDATA && GameCam->mode == 0x0b) {
        const f32 push_speed = object->apiobj.character_data->game_character->run_speed * 5.0f;
        f32 count = 0.0f;
        NUVEC response;
        NUVEC normal;
        static const i32 planes[4] = {3, 2, 1, 4};
        static const NUANG rotations[4] = {0x6000, 0xa000, 0x2000, 0xe000};
        for (i32 i = 0; i < 4; ++i) {
            PLAYPLANE_s &plane = PlayPlane[planes[i]];
            if (OnOrInsidePlane(&object->apiobj.collision_position, &plane.point, &plane.normal, NULL, 0.0f, NULL) ==
                0)
                continue;
            NuVecRotateY(&normal, &GunshipANorm, rotations[i]);
            Surface_Deflect(&normal, &object->apiobj.velocity, &response, 0);
            response.x += normal.x * push_speed;
            response.z += normal.z * push_speed;
            count += 1.0f;
        }
        if (count > 0.0f) {
            const f32 inverse_count = 1.0f / count;
            // The original retains the last response, then divides by the
            // number of intersected planes; it does not accumulate responses.
            object->apiobj.movement_direction.x = response.x * inverse_count;
            object->apiobj.movement_direction.z = response.z * inverse_count;
        }
        return;
    }

    if (VehicleArea == 0) {
        GameObject_s *other_player = object == Player[0] ? Player[1] : object == Player[1] ? Player[0] : NULL;
        if (other_player != NULL &&
            (static_cast<i8>(other_player->apiobj.flags_low) >= 0 || other_player->character_context == 0x2b))
            return;
    }
    const i32 two_players = Player[0] != NULL && Player[0]->apiobj.is_player &&
                            Player[1] != NULL && Player[1]->apiobj.is_player;
    GAMECHARACTERDATA *character = object->apiobj.character_data->game_character;
    const f32 push_distance = VehicleArea != 0 ? character->walk_speed : character->run_speed;
    NUVEC constrained_movement = object->apiobj.velocity;
    i32 constrained = 0;

    // Near plane has no object-size inset in the original.
    if (OnOrInsidePlane(&object->apiobj.collision_position, &PlayPlane[0].point, &PlayPlane[0].normal, NULL, 0.0f,
                        NULL) != 0) {
        Surface_Deflect(&PlayPlane[0].normal, &constrained_movement, &constrained_movement, 0);
        constrained_movement.x += PlayPlane[0].normal.x * push_distance;
        constrained_movement.z += PlayPlane[0].normal.z * push_distance;
        constrained = 1;
    }

    // Test the right plane first, then the left plane.  Each response is
    // calculated from the unmodified velocity, exactly as in the target.
    if (OnOrInsidePlane(&object->apiobj.collision_position, &PlayPlane[2].point, &PlayPlane[2].normal, NULL,
                        -object->apiobj.field_0x1dc, NULL) != 0) {
        Surface_Deflect(&PlayPlane[2].normal, &object->apiobj.velocity, &constrained_movement, 0);
        constrained_movement.x += PlayPlane[2].normal.x * push_distance;
        constrained_movement.z += PlayPlane[2].normal.z * push_distance;
        constrained = 1;
    } else if (OnOrInsidePlane(&object->apiobj.collision_position, &PlayPlane[1].point, &PlayPlane[1].normal, NULL,
                               -object->apiobj.field_0x1dc, NULL) != 0) {
        Surface_Deflect(&PlayPlane[1].normal, &object->apiobj.velocity, &constrained_movement, 0);
        constrained_movement.x += PlayPlane[1].normal.x * push_distance;
        constrained_movement.z += PlayPlane[1].normal.z * push_distance;
        constrained = 1;
    }

    if ((VehicleArea != 0 && (WORLD->area == NULL || WORLD->area != PODSPRINT_ADATA)) || KEEPONSCREEN_SIDESONLY == 0 ||
        (two_players && abs(RotDiff(0, GameCam->pitch)) > 0x2000)) {
        i32 depth_index = -1;
        if (OnOrInsidePlane(&object->apiobj.collision_position, &PlayPlane[4].point, &PlayPlane[4].normal, NULL,
                            -object->apiobj.field_0x1e0, NULL) != 0) {
            // Crossing the lower screen plane pushes toward the depth plane
            // selected by the camera pitch.
            depth_index = GameCam->dir.y <= 0.0f ? 0 : 5;
        } else if (OnOrInsidePlane(&object->apiobj.collision_position, &PlayPlane[3].point, &PlayPlane[3].normal, NULL,
                                   -object->apiobj.field_0x1e0, NULL) != 0) {
            // The upper screen plane uses the opposite depth response.
            depth_index = GameCam->dir.y > 0.0f ? 0 : 5;
        }

        if (depth_index >= 0) {
            Surface_Deflect(&PlayPlane[depth_index].normal, &object->apiobj.velocity, &constrained_movement, 0);
            constrained_movement.x += PlayPlane[depth_index].normal.x * push_distance;
            constrained_movement.z += PlayPlane[depth_index].normal.z * push_distance;
            constrained = 1;
        }
    }

    if (constrained) {
        object->apiobj.movement_direction.x = constrained_movement.x;
        object->apiobj.movement_direction.z = constrained_movement.z;
        object->field_0xda8 = previous_keep_time + FRAMETIME;
        SpecialMove_Cancel(object);
    } else {
        object->field_0xda8 = 0.0f;
    }
}

void MovePlayerSpline(GameObject_s *object) {
    APIOBJECT_s &api = object->apiobj;
    api.field_0x214 = api.field_0x218;
    GAMEPAD_s *pad = object->pad_gamepad;
    api.start_position = api.position;
    api.initial_position = api.collision_position;
    api.field_0x27e = api.field_0x27d;
    pad->previous_input_angle = pad->input_angle;
    pad->previous_input_magnitude = pad->input_magnitude;
    object->previous_movement_angle = api.field_0x276;
    object->moving_backwards = 0;

    if (api.model_draw_result == 0)
        object->field_0xf1c += FRAMETIME;
    else
        object->field_0xf1c = 0.0f;
    if (object->character_context == 0x2b)
        object->turn_braking += FRAMETIME;

    f32 speed = object->run_speed_override == 1000000000.0f ? api.character_data->game_character->run_speed
                                                            : object->run_speed_override;
    const f32 distance = speed * FRAMETIME;
    MoveSplinePosition(&object->movement_spline_position, distance);

    NUVEC position;
    u16 angle;
    u16 pitch;
    PointAlongSpline(object->movement_spline, object->movement_spline_position.normalized_position, &position, &angle,
                     &pitch, object->movement_spline_position.looping);
    if (distance < 0.0f) {
        angle += 0x8000;
        pitch = -pitch;
    }
    api.movement_facing_angle = angle;
    api.facing_angle = SeekRot(api.facing_angle, angle, spline_seek_ang);
    api.field_0x276 = api.facing_angle;
    api.pitch_angle = SeekRot(api.pitch_angle, -pitch, spline_seek_ang);

    if (WORLD->current_level != PODSPRINTA_LDATA || distance > 0.0f) {
        object->movement_spline_lateral_speed = SeekValF(object->movement_spline_lateral_speed,
                                                         -object->movement_spline_offset.x, spline_xoffset_speed_seek);
    }
    object->movement_spline_offset.x += object->movement_spline_lateral_speed * FRAMETIME;
    if (object->movement_spline_offset.x != 0.0f || object->movement_spline_offset.y != 0.0f ||
        object->movement_spline_offset.z != 0.0f) {
        NUVEC offset;
        NuVecRotateX(&offset, &object->movement_spline_offset, api.pitch_angle);
        NuVecRotateY(&offset, &offset, api.field_0x276);
        NuVecAdd(&position, &position, &offset);
    }

    if (object->spline_follow_terrain != 0) {
        const f32 hover_height = GetVehicleHoverHeight(object, NULL);
        f32 target_y = api.collision_position.y - api.lower_position.y + hover_height;
        if (WORLD->current_level == PODSPRINTA_LDATA)
            NewTerrPlatformsOff();
        api.field_0x218 = GameShadow(object, &position, 5.0f, 0x1f);
        if (api.field_0x218 == 2000000.0f) {
            position.y = SeekValF(api.position.y, target_y, 5.0f);
        } else {
            position.y = SeekValF(api.position.y, target_y + api.field_0x218, 5.0f);
            if (position.y < api.field_0x218)
                position.y = api.field_0x218;
        }
        if (WORLD->current_level == PODSPRINTA_LDATA)
            position.y += object->movement_spline_offset.y;
    }

    if (object->delayed_turn_timer > 0.0f && object->character_context != 0x2a && object->character_context != 0x36 &&
        object->character_context != 0x3a) {
        object->delayed_turn_timer -= FRAMETIME;
    }
    if (WORLD->current_level == SPEEDERCHASEA_LDATA)
        position.y += VehicleTurnOrLoopOffset(object);

    SeekVec(&api.position, &api.position, &position, spline_seek_pos);
    NuVecSub(&api.velocity, &api.position, &api.start_position);
    NuVecScale(&api.velocity, &api.velocity, 1.0f / FRAMETIME);
    object->field_0x1086 = 0;

    if ((api.character_data->game_character->flags_090 & 1) != 0) {
        i32 roll = 0;
        if (object->character_context != 0x36 && object->character_context != 0x2a &&
            object->character_context != 0x3a) {
            roll = static_cast<i32>(static_cast<f32>(RotDiff(object->previous_movement_angle, api.field_0x276)) /
                                    FRAMETIME);
            roll += static_cast<i32>(object->movement_spline_lateral_speed * spline_xoffset_speed_roll);
        }
        if (roll < -0x10000)
            roll = -0x10000;
        else if (roll > 0x10000)
            roll = 0x10000;
        i32 target_roll = roll / 4;
        if (target_roll < -0x2000)
            target_roll = -0x2000;
        else if (target_roll > 0x2000)
            target_roll = 0x2000;
        object->movement_lean_angle = SeekRot(object->movement_lean_angle, target_roll, 8.0f);
    }
    APIObjectVelocities(object);
    GameObjectOrigin(object);
}

// Original: 3,219 bytes.
void MovePlayer(GameObject_s *object) {
    GAMEPAD_s *pad = object->pad_gamepad;
    APIOBJECT &api = object->apiobj;
    object->field_0xe22 &= ~GAMEOBJECT_E22_FLAG_INPUT_ANGLE_VALID;
    const i32 analog_x = pad->pad != NULL ? pad->pad->analog_left_x : 0;
    const i32 analog_y = pad->pad != NULL ? pad->pad->analog_left_y : 0;
    if (pad->input_magnitude != pad->previous_input_magnitude)
        pad->allocated_5a |= GAMEPAD_RUNTIME_MAGNITUDE_CHANGED;
    api.field_0x214 = api.field_0x218;
    api.start_position = api.position;
    api.initial_position = api.collision_position;
    api.field_0x27e = api.field_0x27d;
    pad->previous_input_angle = pad->input_angle;
    pad->previous_input_magnitude = pad->input_magnitude;
    object->moving_backwards = 0;
    object->previous_movement_angle = api.field_0x276;
    object->field_0xf1c = api.model_draw_result == 0 ? object->field_0xf1c + FRAMETIME : 0.0f;
    if (object->character_context == 0x2b)
        object->turn_braking += FRAMETIME;
    if (object->pod_racer) {
        APIObjectVelocities(object);
        GameObjectOrigin(object);
        return;
    }
    if (api.field_0x287 != 0)
        return;
    pad->allocated_5a &= ~GAMEPAD_RUNTIME_WAGGLED;
    pad->waggle_magnitude = 0.0f;
    object->field_0x107a = -1;
    object->snap_facing = 0;
    const i32 menu_id = GetMenuID();
    if ((api.field_0x1f8 & APIOBJECT_FLAG_AI_PLAYER_MASK) != APIOBJECT_FLAG_PLAYER_ACTIVE) {
        if (object->dont_move) {
            pad->input_magnitude = 0.0f;
            object->pad_gamepad->buttons_held = 0;
            object->pad_gamepad->buttons_pressed = 0;
        } else if (object->ai.movement_stopped == 1) {
            pad->input_magnitude = 0.0f;
            pad->input_mode = 1;
            pad->input_direction_z = 0.0f;
            pad->input_direction_x = 0.0f;
        } else if (object->character_context == 0x17 && !object->can_move_when_deactivated) {
            pad->input_magnitude = 0.0f;
        } else {
            f32 x = object->ai.movement_position.x - api.position.x;
            f32 z = object->ai.movement_position.z - api.position.z;
            if (x == 0.0f && z == 0.0f) {
                pad->input_magnitude = 0.0f;
                pad->input_angle = 0;
                pad->input_direction_z = 0.0f;
                pad->input_direction_x = 0.0f;
            } else {
                f32 distance = NuFsqrt(x * x + z * z);
                f32 inverse = 1.0f / distance;
                pad->input_magnitude = distance / ai_moveradius;
                pad->input_direction_z = z * inverse;
                pad->input_direction_x = x * inverse;
                if (pad->input_magnitude > 1.0f)
                    pad->input_magnitude = 1.0f;
                pad->input_angle = NuAtan2D(pad->input_direction_x, pad->input_direction_z);
                pad->input_angle = NuAngSub(pad->input_angle, GameCam->input_yaw);
            }
            pad->input_mode = 1;
        }
        if (object->context_target_position != NULL) {
            pad->input_magnitude = 0.0f;
        } else {
            GAMECHARACTERDATA *data = api.character_data->game_character;
            f32 run_speed = object->run_speed_override == 1000000000.0f ? data->run_speed : object->run_speed_override;
            f32 walk_speed =
                object->walk_speed_override == 1000000000.0f ? data->walk_speed : object->walk_speed_override;
            pad->input_magnitude = object->ai.zero_acceleration ? 0.0f : pad->input_magnitude * run_speed;
            if (!object->ai.special_move && pad->input_magnitude < data->tiptoe_speed * 0.5f)
                pad->input_magnitude = 0.0f;
            if (!object->ai.movement_transient) {
                if (object->ai.goal_speed_mode == 1 && !(pad->input_magnitude <= walk_speed))
                    pad->input_magnitude = walk_speed;
                else if (object->ai.goal_speed_mode == 2 && !(pad->input_magnitude <= data->tiptoe_speed))
                    pad->input_magnitude = data->tiptoe_speed;
            }
            if ((api.field_0x1f4 & 0x400) == 0 && !object->catch_up_forbidden &&
                (object->field_0xf1c >= OFFSCREEN_CATCHUP_TIME ||
                 (api.model_draw_result == 0 && (object->tag_flags & 2) == 0 && !(drop_back_in_timer <= 0.0f))) &&
                (pad->input_magnitude + 0.001f >= walk_speed || object->id == id_SPEEDERBIKE)) {
                object->snap_facing = 1;
            }
        }
        object->pad_gamepad->operator_data = object->ai.movement_look_target;
    } else {
        if (FadeSys.fade <= 0.0f && newgamecam == 0 &&
            !(api.player_controlled && (MiniCutCam == 2 || (menu_id != 0x0e && menu_id != -1)))) {
            if (object->pad_gamepad == ViewCamGetGamePad()) {
                pad->input_magnitude = 0.0f;
            } else {
                f32 x, z;
                u32 buttons = pad->buttons_held;
                if (buttons & (GAMEPAD_DLEFT | GAMEPAD_DRIGHT | GAMEPAD_DUP | GAMEPAD_DDOWN)) {
                    x = buttons & GAMEPAD_DLEFT ? -127.5f : buttons & GAMEPAD_DRIGHT ? 127.5f : 0.0f;
                    z = buttons & GAMEPAD_DDOWN ? -127.5f : buttons & GAMEPAD_DUP ? 127.5f : 0.0f;
                    if (x != 0.0f || z != 0.0f)
                        pad->input_mode = 1;
                } else {
                    x = static_cast<f32>(analog_x) - 127.5f;
                    z = static_cast<f32>(analog_y) - 127.5f;
                    if (WORLD->current_level != DOGFIGHTA_LDATA)
                        z = -z;
                    if (x * x + z * z < 1806.25f) {
                        x = z = 0.0f;
                    } else if (x != 0.0f || z != 0.0f) {
                        pad->input_mode = 2;
                    }
                }
                NUVEC input;
                input.x = x * 0.007843137718737125f;
                input.z = z * 0.007843137718737125f;
                NUANG angle = NuAtan2D(input.x, input.z);
                NUVEC axis = {0.0f, 0.0f,
                              fabsf(input.x) > fabsf(input.z) ? fabsf(input.x) : fabsf(input.z)};
                NuVecRotateY(&input, &axis, angle);
                f32 magnitude = NuFsqrt(input.x * input.x + input.z * input.z);
                ShiftPadDirectionHistory(object, pad);
                if (0.2f > magnitude) {
                    pad->input_magnitude = 0.0f;
                } else {
                    if ((api.character_data->model_flags & 0x20) != 0 &&
                        (api.field_0x27c == -1 ? object->current_hp <= 2 : object->field_0xe38 <= 2)) {
                        pad->input_magnitude = api.character_data->game_character->walk_speed;
                    } else if (magnitude < 0.5f && (api.character_data->game_character->flags_090 & 8) == 0) {
                        pad->input_magnitude = api.character_data->game_character->tiptoe_speed;
                    } else if (magnitude < 0.8f) {
                        pad->input_magnitude = api.character_data->game_character->walk_speed;
                    } else {
                        pad->input_magnitude = api.character_data->game_character->run_speed;
                    }
                }
                // The original player path writes X to +0x2c and Z to +0x30;
                // the AI path below uses the opposite component convention.
                pad->input_direction_z = input.x;
                pad->input_direction_x = input.z;
                if (pad->input_magnitude > 0.0f)
                    pad->input_angle = NuAtan2D(input.x, input.z);
                i32 waggle = GamePad_Waggle(object->pad_gamepad);
                pad->waggled = waggle;
                if ((Player[0] == object || Player[1] == object)) {
                    pad->waggle_magnitude = GamePad_Rotate(object);
                } else {
                    pad->waggle_magnitude = 0.0f;
                }
            }
        } else {
            pad->input_magnitude = 0.0f;
            pad->input_direction_z = 0.0f;
            pad->input_direction_x = 0.0f;
            pad->input_mode = 1;
        }
    }
    if (api.is_player && menu_id == 0x0e && (object == Player[0] || object == Player[1])) {
        i32 index = object != Player[0] ? 1 : 0;
        Hub_PadSpeed[index] = pad->input_magnitude;
        Hub_PadAngle[index] = pad->input_angle;
        pad->input_mode = 1;
        pad->input_magnitude = 0.0f;
        pad->input_direction_z = 0.0f;
        pad->input_direction_x = 0.0f;
    } else if (pad->input_magnitude > 0.0f) {
        pad->animation_input_magnitude = pad->input_magnitude;
    }
    if (object->character_context == 0x3b)
        return;
    if (object->character_context == 0x39)
        return;
    object->field_0x1086 = 2;
    ShoveSystemCheckGameObject(object);
    i32 moved = 0;
    if (object->id == id_DRAGBOMB) {
        MovePlayer_ROLLING(object);
        moved = 1;
    }
    if (!moved)
        moved = MovePlayer_TWIST(object);
    if (!moved)
        moved = MovePlayer_CIRCLE(object);
    if (!moved)
        moved = MovePlayer_GUNSHIPIN(object);
    if (!moved)
        moved = MovePlayer_POD(object);
    if (!moved) {
        if ((api.character_data->model_flags & 0x2000) != 0)
            MovePlayer_VEHICLEDIRECTIONAL(object);
        else
            MovePlayer_DIRECTIONAL(object);
    }
    if (LIFTPLAYER != 0 && (menu_id == -1) && api.field_0x287 == 0 && object->character_context != 0x2b &&
        (api.character_data->game_character->flags_090 & 0x80) == 0) {
        if (api.player_controlled && (pad->buttons_held & GAMEPAD_LIFT) != 0 && pad != ViewCamGetGamePad()) {
            GameObject_s *lift = object;
            if (object->character_context == 0x51) {
                TECHNO *techno = static_cast<TECHNO *>(object->field_0x788);
                if (techno != NULL && techno->target_mode == 1 && techno->controlled_object != NULL)
                    lift = static_cast<GameObject_s *>(techno->controlled_object);
            }
            lift->apiobj.position.y += 1.5f * FRAMETIME;
            lift->apiobj.velocity.y = 0.0f;
            lift->apiobj.field_0x27d = 0;
            lift->field_0x105c = 0;
            if (lift->character_context == 0x33)
                lift->character_context = -1;
        }
    }
    api.field_0x1fa |= 1;
    api.previous_velocity.x = api.velocity.x;
    api.previous_velocity.y = api.velocity.y;
    api.previous_velocity.z = api.velocity.z;
    APIObjectVelocities(object);
    GameObjectOrigin(object);
}

// Turns the object's headings by the rotation its supporting platform made since the previous frame.
static void TerrainRotateWithPlatform(APIOBJECT &api, NUMTX *previous, NUMTX *current) {
    NUVEC forward = {0.0f, 0.0f, 1.0f};
    NUVEC previous_forward, current_forward;
    NuVecMtxRotate(&previous_forward, &forward, previous);
    const NUANG previous_heading = NuAtan2D(previous_forward.x, previous_forward.z);
    NuVecMtxRotate(&current_forward, &forward, current);
    const NUANG current_heading = NuAtan2D(current_forward.x, current_forward.z);
    const NUANG rotation = NuAngSub(current_heading, previous_heading);
    if (rotation != 0) {
        api.field_0x276 = NuAngAdd(rotation, api.field_0x276);
        api.facing_angle = NuAngAdd(rotation, api.facing_angle);
        api.movement_facing_angle = NuAngAdd(rotation, api.movement_facing_angle);
    }
}

void TerrainPlayer(GameObject_s *object) {
    NUVEC position;
    GAMEPAD_s *const entry_pad = object->pad_gamepad;
    const u8 entry_is_underwater = object->apiobj.is_underwater;
    const u8 entry_intersects_water = object->apiobj.intersects_water;
    const i32 entry_menu_id = GetMenuID();
    const i16 entry_platform = object->apiobj.supporting_platform_id;

    i32 impact_count = -1;
    // Original 0x102720 skips integration and callbacks for inactive objects.
    if (object->apiobj.field_0x287 == 0 && object->field_0xcc0 != NULL && object->character_context == 0x3b) {
        TakeOverCode(object, object->pad_gamepad->buttons_pressed & GAMEPAD_TAG);
    } else if (object->apiobj.field_0x287 == 0) {
        TERRAIN_IMPACT_RECORD impact_records[8];

        APIOBJECT &api = object->apiobj;
        i32 terrain_mask = TERRAINMASK_NONWEAPON;
        if ((api.character_data->model_flags & 0x10) == 0 &&
            (api.character_data->game_character->flags_090 & 0x8000) == 0) {
            terrain_mask |= TERRAINMASK_NONDROID;
        }
        if ((api.field_0x1f4 & APIOBJECT_MOTION_FLAG_AI_CONTROLLED) != 0 && object->id != id_DRAGBOMB &&
            (WORLD->area != HOTHBATTLE_ADATA || api.character_data->game_character->field_0x28 != 0.0f)) {
            terrain_mask |= 0x40;
        }
        object->field_0xe20 &= static_cast<u8>(~8u);
        const f32 entry_vertical_velocity = api.velocity.y;
        const AIPATHINFO &path_info = object->ai.path_info;
        i32 special_path_endpoints = false;
        if (path_info.path != NULL && (path_info.connection != NULL)) {
            const AIPATHCNX *path_connection = path_info.connection;
            const AIPATHNODE *nodes = path_info.path->nodes;
            special_path_endpoints = ((nodes[path_connection->node_indices[path_info.direction]].runtime_flags |
                                       nodes[path_connection->node_indices[path_info.direction == 0]].runtime_flags) &
                                      0x82) != 0;
        }
        i32 shadow_grounding = false;
        i32 retain_floor = false;
        if (object == CarWashHack) {
            shadow_grounding = true;
        } else if ((api.character_data->game_character->flags_090 & 0x80) != 0) {
            api.velocity.z = 0.0f;
            api.velocity.x = 0.0f;
            shadow_grounding = true;
        } else if ((api.field_0x1f8 & 0x40) == 0 && (CInfo[object->character_context].flags & 0x8000) == 0) {
            const bool ai_controlled = (api.field_0x1f4 & APIOBJECT_MOTION_FLAG_AI_CONTROLLED) != 0;
            const bool ordinary_ai_path =
                ai_controlled && object->movement_spline == NULL && object->character_context != 0x1c &&
                object->context_target_position == NULL && !special_path_endpoints &&
                (path_info.flags & (AIPATHINFO_FLAG_ON_PATH | AIPATHINFO_FLAG_NARROW_PATH)) ==
                    AIPATHINFO_FLAG_ON_PATH &&
                Technos_FindControllingTechno(object) == NULL && (api.field_0x1fa & 4) == 0 &&
                (path_info.connection == NULL ||
                 ((path_info.connection->original_traversal_flags[0] & static_cast<u32>(LEGO_AIPATHCNX_BLOCKAGE)) ==
                      0 &&
                  (path_info.connection->traversal_flags[0] & static_cast<u32>(LEGO_AIPATHCNX_WALLSHUFFLE)) == 0 &&
                  (path_info.connection->traversal_flags[0] & static_cast<u32>(LEGO_AIPATHCNX_FULLTERRAIN)) == 0)) &&
                (object->character_context != 0x5a || object->field_0x7a3 != 0);
            if (ordinary_ai_path) {
                shadow_grounding = true;
                retain_floor = (api.field_0x1f8 & 0x10) != 0;
            } else {
                retain_floor = !ai_controlled && (api.field_0x1f8 & 0x10) != 0;
                if (object->reset_grounding) {
                    object->reset_grounding = 0;
                    shadow_grounding = true;
                } else {
                    shadow_grounding = (api.field_0x1f8 & 8) != 0;
                }
            }
        }

        // TerrainPlayer selects either the inexpensive shadow-grounding path used
        // by ordinary AI or the swept capsule resolver required by players and
        // special traversal connections, then refreshes floor/contact state before
        // dispatching the character movement callback.
        const f32 lower_bound = object->character_bottom * api.field_0xa8;
        // Original 0x102856..0x10316f consumes the previous edge-stop request
        // and probes the next horizontal position before integrating movement.
        const bool player_edge_probe = static_cast<i8>(api.flags_low) < 0 && object->spawn_protection_timer > 1.25f;
        const bool requested_edge_stop = static_cast<i8>(object->edge_stop_requests) > 0;
        object->stopped_at_edge = 0;
        object->edge_stop_requests = 0;
        if (VehicleArea == 0 && api.field_0x287 == 0 &&
            (api.field_0x27d != 0 || requested_edge_stop ||
             (player_edge_probe && object->character_context == -1 && object->field_0xe31 != 1))) {
            const bool walkable_floor = api.field_0x218 != 2000000.0f && object->surface_normal.y > NuTrigTable[0x238e];
            const bool probe_edge = walkable_floor ? (player_edge_probe || requested_edge_stop ||
                                                      (CInfo[object->character_context].flags & (1ull << 32)) != 0)
                                                   : requested_edge_stop;
            if (probe_edge && api.movement_direction.x == 0.0f && api.movement_direction.z == 0.0f &&
                (api.velocity.x != 0.0f || api.velocity.z != 0.0f)) {

                position.x = api.position.x + api.velocity.x * FRAMETIME;
                position.z = api.position.z + api.velocity.z * FRAMETIME;
                position.y = api.position.y;
                const f32 next_floor = GameShadow(object, &position, 5.0f, terrain_mask | 0x1f);
                if (next_floor != 2000000.0f && ShadNorm.y > NuTrigTable[0x238e] &&
                    (player_edge_probe ? api.collision_min.y : api.field_0x218) - next_floor > 0.2f) {
                    object->stopped_at_edge = 1;
                    api.velocity.x = 0.0f;
                    api.velocity.z = 0.0f;
                }
            }
        }
        f32 movement_threshold = 0.0f;
        if (!(object->pad_gamepad->input_magnitude > 0.0f) && object->character_context != 0x33) {
            const i32 surface = static_cast<i8>(api.field_0x281);
            const bool slippery =
                api.field_0x27d != 0 && surface >= 0 && surface <= 31 && 1.0f > TerSurface[surface].movement_scale;
            if (!slippery && AnimSpeed(api.character_model, CurrentAnim(&api.anim_packet)) == 0.0f &&
                (api.character_data->model_flags & 0x800) == 0) {
                movement_threshold = api.character_data->game_character->field_0x0c * api.field_0xa8;
            }
        }

        const f32 speed_squared =
            (api.velocity.x * api.velocity.x + api.velocity.y * api.velocity.y) + api.velocity.z * api.velocity.z;
        const bool perform_motion =
            !(!object->dont_set_stopped_flag && object->on_safe_position && !special_path_endpoints &&
              object->ai.special_move_node == NULL && static_cast<i8>(api.flags_low) >= 0 &&
              !object->has_movement_input && object->field_0xe31 == 0 && object->character_context != 0 &&
              object->character_context != 0x1c && api.field_0x281 != 8 &&
              (static_cast<u32>(GameTimer.update_count) > 1 || (api.field_0x1f4 & 5) != 0) &&
              (api.field_0x27d & 3) != 0 && api.supporting_platform_id == -1 &&
              movement_threshold * movement_threshold >= speed_squared && object->character_context != 0x0f &&
              object->character_context != 0x0b && object->character_context != 0x1e);
        api.field_0x1f8 = (api.field_0x1f8 & ~4u) | (perform_motion ? 0u : 4u);
        object->field_0x1084 = 0;
        const u8 integration_flags = object->field_0xe20;
        // Original 0x102952/0x102bfb carries this byte through the call-free
        // integration selection before setting its terrain-update bit.
        const i32 previous_platform = entry_platform;
        const bool direct_integration = (api.flags_low & 0x20) != 0 || (integration_flags & 0x20) != 0 ||
                                        object->movement_spline != NULL || object->move_override != NULL ||
                                        (object->character_context == 0x0f && object->field_0x7a3 <= 1) ||
                                        (object->character_context == 0x2c && object->field_0x7a3 == 0) ||
                                        (object->character_context == 0x47 && object->action_movement_state == 1);
        if (direct_integration) {
            // Original 0x102940/0x102bf8 selects integration without a terrain
            // query for these motion owners and action states.
            api.respawn_timer = 0.0f;
            object->field_0xe20 = integration_flags | 2;
            if (TimingBarSet == 2)
                TBOPENFN("Ter", 2);
            api.field_0x27d = 0;
            api.supporting_platform_id = -1;
            object->field_0x6b0 = 0;
            api.position.x += api.velocity.x * FRAMETIME;
            api.position.y += api.velocity.y * FRAMETIME;
            api.position.z += api.velocity.z * FRAMETIME;
            if (TimingBarSet == 2)
                TBCLOSEFN("Ter", 2);
        } else if (!(shadow_grounding || retain_floor || (WORLD->current_level->flags & 0x10) != 0)) {
            if (!perform_motion) {
                api.velocity.x = 0.0f;
                api.velocity.y = 0.0f;
                api.velocity.z = 0.0f;
            } else {
                // UpdateGameObjects supplies objects from the initialized Obj
                // array. Original 0x104830 computes its unsigned index before
                // invoking any full-collision callbacks.
                const i32 object_index =
                    static_cast<u32>(reinterpret_cast<uintptr_t>(object) - reinterpret_cast<uintptr_t>(Obj)) /
                    sizeof(GameObject_s);
                NUVEC incoming_velocity = api.velocity;
                position = api.position;
                position.y += lower_bound;

                NUVEC movement;
                NuVecScale(&movement, &api.velocity, FRAMETIME);

                // Original 0x1048e9 clears the complete contact metadata word.
                object->field_0x6b0 = 0;
                memset(object->pad_6b1, 0, sizeof(object->pad_6b1));
                if (TimingBarSet == 2)
                    TBOPENFN("Ter", 2);
                // Original 0x1048fc..0x10497c and 0x10545f..0x105544.
                if (object->use_model_origin != 0 && api.field_0x27d != 0 &&
                    (movement.x != 0.0f || movement.z != 0.0f) &&
                    !(WORLD->current_level == ENDORBATTLEC_LDATA && object->id == id_ATST)) {
                    i32 deflection_mode = 0;
                    if (VehicleArea != 0 && (api.character_data->model_flags & 0x2000) != 0 &&
                        (api.character_data->game_character->field_0x28 != 0.0f)) {
                        deflection_mode = 2;
                    } else if (object->character_context == -1 && object->pad_gamepad->input_magnitude > 0.0f) {
                        deflection_mode = 1;
                    }
                    if (deflection_mode != 0) {
                        NUVEC deflected;
                        Surface_Deflect(&object->surface_normal, &movement, &deflected, deflection_mode);
                        if (deflected.y > movement.y) {
                            movement = deflected;
                            if (deflection_mode == 1) {
                                object->field_0xe20 |= 8;
                            }
                        }
                    }
                }
                TerrainSetPlatConnectTol((api.character_data->model_flags & 0x800) != 0 ? 0.0f : 0.01f);
                if (object->ai.wall_spline_mode) {
                    IgnoreWallSplines = 1;
                }
                TerrainSetImpactData(impact_records, &impact_count, 8);
                f32 movement_scale = 1.0f;
                if (object->snap_facing) {
                    GAMECHARACTERDATA *character = api.character_data->game_character;
                    if (object->id == id_SPEEDERBIKE) {
                        if (object->ai.goal_speed_mode == 1) {
                            movement_scale = 15.0f / character->walk_speed;
                        } else if (object->ai.goal_speed_mode == 2) {
                            movement_scale = 15.0f / character->tiptoe_speed;
                        } else {
                            movement_scale = 15.0f / character->run_speed;
                        }
                    } else {
                        movement_scale = 2.5f / character->run_speed;
                    }
                    movement.x *= movement_scale;
                    movement.z *= movement_scale;
                }

                // Original 0x104a8f..0x104bdb excludes owned and selected character
                // platforms for this query, then re-enables the same list.
                i32 excluded_platforms[32];
                i32 excluded_count = 0;
                if (object->field_0x107a != -1) {
                    excluded_platforms[excluded_count++] = object->field_0x107a;
                }
                if (object->field_0x107c != -1) {
                    excluded_platforms[excluded_count++] = object->field_0x107c;
                }
                if (object->character_context == 0) {
                    GameObject_s *target = object->airborne_collision_target;
                    if (target != NULL && (target->field_0x107c != -1)) {
                        excluded_platforms[excluded_count++] = target->field_0x107c;
                    }
                } else {
                    if (object->character_context == 0x58 && object->field_0x7a3 == 1) {
                        GIZMOBLOWUP_s *blowup = static_cast<GIZMOBLOWUP_s *>(object->field_0x788);
                        if (blowup->platform_id != -1) {
                            excluded_platforms[excluded_count++] = blowup->platform_id;
                        }
                    }
                }
                CHARPLATFORMSYS_s *platforms = WORLD->char_platform_sys;
                if (platforms != NULL && VehicleArea == 0) {
                    const bool player = static_cast<i8>(api.flags_low) < 0;
                    if (!player || object->character_context == 0x3d || object->field_0xcc0 != NULL ||
                        object->character_context == 0x3b ||
                        (api.character_data->game_character->flags_090 & 0x8040) != 0) {
                        for (i32 i = 0; i < platforms->platform_count; ++i) {
                            GameObject_s *platform_object = platforms->platforms[i].object;
                            if (platform_object != NULL && ((!object->can_collide_with_objects || player) != 0)) {
                                excluded_platforms[excluded_count++] = platform_object->field_0x107c;
                            }
                        }
                    }
                }
                for (i32 i = 0; i < excluded_count; ++i) {
                    PlatOnOff(excluded_platforms[i], 0);
                }

                NewTerrainScaleYMask(&position, &movement, reinterpret_cast<u8 *>(&object->field_0x105c),
                                     object_index,
                                     entry_pad->input_magnitude > 0.0f ? 0.0f : movement_threshold * FRAMETIME,
                                     api.collision_radius, object->collision_y_scale, 0, 0, terrain_mask);
                IgnoreWallSplines = 0;
                for (i32 i = 0; i < excluded_count; ++i) {
                    PlatOnOff(excluded_platforms[i], 1);
                }
                if (object->snap_facing) {
                    movement.x /= movement_scale;
                    movement.z /= movement_scale;
                }
                extern i32 TERRAINCALLS;
                ++TERRAINCALLS;
                if (TimingBarSet == 2)
                    TBCLOSEFN("Ter", 2);
                api.supporting_platform_id = static_cast<i16>(NewShadowOnPlatform());

                object->field_0x1084 = static_cast<u8>(TerrImpact);
                if (object->field_0x1084 != 0 && impact_count > 0) {
                    // Original copies the last complete 0x1c-byte impact record,
                    // including material and flags, before deriving impact speed.
                    memcpy(&object->contact_position, &impact_records[impact_count - 1], sizeof(TERRAIN_IMPACT_RECORD));
                    object->terrain_impact_speed = -NuVecDot(&object->contact_normal, &incoming_velocity);
                } else {
                    object->field_0x1084 = 0;
                }
                NuVecScale(&api.velocity, &movement, 1.0f / FRAMETIME);
                api.position.x = position.x;
                const f32 updated_y = position.y - object->character_bottom * api.field_0xa8;
                api.position.z = position.z;
                api.position.y = updated_y;
                // Original 0x104eb0..0x10501a carries all three headings with the
                // rotation of the supporting platform.
                if (api.field_0x287 == 0 && api.supporting_platform_id != -1) {
                    NUMTX *current = NULL;
                    NUMTX *previous = NULL;
                    TerrainPlatGetMtx(api.supporting_platform_id, &previous, &current);
                    if (previous != NULL && current != NULL) {
                        TerrainRotateWithPlatform(api, previous, current);
                    }
                }
                if (api.field_0x287 == 0) {
                    bool wall_impact = false;
                    if (object->field_0x1084 != 0 && (api.flags_low & 0x84) == 0 && object->character_context != 0 &&
                        object->character_context != 0x43 && object->character_context != 0x45 &&
                        !object->wall_shuffling) {
                        for (i32 i = 0; i < impact_count; ++i) {
                            if (impact_records[i].normal.y < 0.707f) {
                                wall_impact = true;
                                break;
                            }
                        }
                    }
                    if (wall_impact) {
                        api.respawn_timer += FRAMETIME;
                    } else {
                        api.respawn_timer -= FRAMETIME;
                        if (api.respawn_timer < 0.0f) {
                            api.respawn_timer = 0.0f;
                        }
                    }
                }
            }
            const f32 floor_height = (api.flags_low & 4) != 0
                                         ? api.field_0x218
                                         : GameShadow(object, &api.position, 5.0f, terrain_mask | 0x1f);
            bool stopped_without_terrain = false;
            if (floor_height != 2000000.0f) {
                object->field_0xe20 |= 2;
                if (perform_motion) {
                    const f32 bottom_offset = api.field_0xa8 * object->character_bottom;
                    const f32 top = object->character_top * api.field_0xa8 + api.position.y;
                    const f32 bottom = api.position.y + bottom_offset;
                    const f32 height = top - bottom;
                    if (floor_height > 0.1f * height + bottom && height + 0.01f >= (floor_height + height) - top) {
                        api.position.y = floor_height - bottom_offset;
                    }
                }
            } else {
                object->field_0xe20 &= static_cast<u8>(~2u);
                if (NOTERRAINSTOP != 0) {
                    api.velocity.z = 0.0f;
                    api.velocity.x = 0.0f;
                    api.position.x = api.start_position.x;
                    api.position.z = api.start_position.z;
                    stopped_without_terrain = true;
                }
            }
            if (!stopped_without_terrain && ((api.flags_low & 4) == 0)) {
                api.field_0x218 = floor_height;
                GetSurfaceInfo(object, floor_height != 2000000.0f ? 1 : 0, floor_height);
                if (api.supporting_platform_id == -1 && api.field_0x27d != 0 && object->field_0x1078 != -1) {
                    api.supporting_platform_id = object->field_0x1078;
                }
                if ((api.character_data->game_character->flags_090 & 0x8000) == 0 &&
                    object->field_0x1020 == 2000000.0f && object->field_0x1078 != -1) {
                    const f32 reflection_height = FindReflectionNoPlatforms(&api.position);
                    if (reflection_height != 2000000.0f) {
                        object->field_0x1020 = reflection_height;
                        object->field_0x1087 = 2;
                    }
                }
            }
            // Contact reconstruction joins the near-floor test at 0x102d26.
            api.field_0x27d = object->field_0x105c != 0 ? APIOBJECT_TERRAIN_CONTACT_FLOOR : 0;
            if (GameObjectNearFloor(object, 1.0f, NULL) != 0) {
                api.field_0x27d |= APIOBJECT_TERRAIN_CONTACT_NEAR_FLOOR;
            }
            if (api.field_0x27d != 0) {
                object->touched_ground = 1;
            }
        } else {
            // Ordinary path-following AI uses the target's inexpensive shadow
            // grounding path.  Full swept collision is reserved for path
            // connections whose traversal flags require special collision.
            api.respawn_timer = 0.0f;
            if ((api.flags_low & 4) == 0) {
                if (TimingBarSet == 2)
                    TBOPENFN("Ter", 2);
                object->field_0xe20 |= 2;
                api.supporting_platform_id = -1;
                api.position.x += api.velocity.x * FRAMETIME;
                api.position.y += api.velocity.y * FRAMETIME;
                api.position.z += api.velocity.z * FRAMETIME;

                if (shadow_grounding) {
                    if (object == CarWashHack) {
                        NewTerrPlatformsOff();
                    }
                    if (testshadowfix == 0) {
                        api.field_0x218 = GameShadow(object, &api.collision_position, 5.0f, terrain_mask | 0x1f);
                    } else {
                        position = api.collision_position;
                        if (api.initial_position.y > api.collision_position.y) {
                            position.y = api.initial_position.y;
                        } else {
                            position.y = api.collision_position.y;
                        }
                        api.field_0x218 = GameShadow(object, &position, 5.0f, terrain_mask | 0x1f);
                    }
                    api.supporting_platform_id = static_cast<i16>(NewShadowOnPlatform());
                    GetSurfaceInfo(object, api.field_0x218 != 2000000.0f ? 1 : 0, api.field_0x218);
                    if (api.field_0x218 == 2000000.0f) {
                        api.field_0x281 = 0;
                        object->field_0xe41 = 0;
                        object->surface_normal = NUVEC{0.0f, 1.0f, 0.0f};
                        api.water_height = 2000000.0f;
                        api.field_0x220 = 2000000.0f;
                        api.field_0x27f = -1;
                        api.field_0x280 = static_cast<u8>(-1);
                        object->field_0x1078 = -1;
                    }
                    api.is_underwater = static_cast<u8>(UnderWater(object));
                    api.intersects_water = static_cast<u8>(IntersectWater(object));
                    if (api.supporting_platform_id == -1 && api.field_0x27d != 0 && object->field_0x1078 != -1) {
                        api.supporting_platform_id = object->field_0x1078;
                    }
                }
                const f32 grounded_lower_bound = object->character_bottom * api.field_0xa8;
                if (api.field_0x218 != 2000000.0f && api.position.y + grounded_lower_bound < api.field_0x218) {
                    api.velocity.y = 0.0f;
                    api.position.y = api.field_0x218 - grounded_lower_bound;
                }

                api.field_0x27d = 0;
                if (GameObjectNearFloor(object, 1.0f, NULL) != 0) {
                    api.field_0x27d |= APIOBJECT_TERRAIN_CONTACT_NEAR_FLOOR;
                }
                if (api.collision_min.y <= api.field_0x218) {
                    api.field_0x27d |= APIOBJECT_TERRAIN_CONTACT_FLOOR;
                }
                if ((api.field_0x27d & APIOBJECT_TERRAIN_CONTACT_FLOOR) != 0) {
                    object->field_0x1084 = 1;
                    object->contact_position.x = api.position.x;
                    object->contact_position.y = api.field_0x218;
                    object->contact_position.z = api.position.z;
                    object->contact_normal = shadow_grounding ? object->surface_normal : NUVEC{0.0f, 1.0f, 0.0f};
                    object->field_0x6b0 = api.field_0x281;
                    object->terrain_impact_speed = -api.velocity.y;
                } else {
                    object->field_0x6b0 = 0;
                }
                if (TimingBarSet == 2)
                    TBCLOSEFN("Ter", 2);
            }
        }

        // Original 0x1029e6/0x103cb4 transfers vertical momentum only when
        // leaving or landing on the object's recorded character platform.
        if (api.field_0x27d == 0) {
            if (previous_platform != -1 && api.supporting_platform_id == -1 &&
                object->field_0x1078 == previous_platform) {
                const i32 platform_id = previous_platform;
                GRABBER_s *grabber = WORLD->grabber;
                if (grabber != NULL && grabber->platform_id == platform_id) {
                    if (grabber->platform_contact_timer <= 0.0f) {
                        grabber->platform_contact_timer = 0.25f;
                    }
                } else {
                    GameObject_s *platform_owner =
                        CharPlatform_FindObjFromPlatID(WORLD->char_platform_sys, platform_id);
                    if (platform_owner != NULL &&
                        platform_owner->apiobj.character_data->game_character->field_0x28 > 0.0f) {
                        platform_owner->apiobj.velocity.y -= entry_vertical_velocity * 0.5f;
                    }
                }
            }
        } else {
            if (previous_platform == -1 && api.supporting_platform_id != -1 &&
                api.supporting_platform_id == object->field_0x1078 && entry_vertical_velocity < 0.0f) {
                const i32 platform_id = api.supporting_platform_id;
                GRABBER_s *grabber = WORLD->grabber;
                if (grabber != NULL && grabber->platform_id == platform_id) {
                    if (grabber->platform_contact_timer <= 0.0f) {
                        grabber->platform_contact_timer = 0.25f;
                    }
                } else {
                    GameObject_s *platform_owner =
                        CharPlatform_FindObjFromPlatID(WORLD->char_platform_sys, platform_id);
                    if (platform_owner != NULL &&
                        platform_owner->apiobj.character_data->game_character->field_0x28 > 0.0f) {
                        platform_owner->apiobj.velocity.y =
                            entry_vertical_velocity * 0.5f + platform_owner->apiobj.velocity.y;
                    }
                }
            }
        }

        // Original 0x102a01..0x102a9a handles a moving character platform
        // above the player before dispatching the normal movement callback.
        if (VehicleArea == 0 && api.is_player && api.supporting_platform_id != -1) {
            GameObject_s *platform_owner =
                CharPlatform_FindObjFromPlatID(WORLD->char_platform_sys, api.supporting_platform_id);
            if (platform_owner != NULL) {
                const GAMECHARACTERDATA *data = platform_owner->apiobj.character_data->game_character;
                if ((data->flags_090 & 0x1000) != 0 && platform_owner->apiobj.position.y > api.position.y &&
                    platform_owner->apiobj.horizontal_velocity_magnitude > 0.5f * data->run_speed) {
                    StartFlatten(platform_owner, object);
                }
            }
        }

        if (api.field_0x287 != 0) {
            if (api.field_0x27d != 0) {
                api.velocity.y = 0.0f;
                api.flags_low |= 4;
            }
            if ((api.object_flags & 4) == 0) {
                ApplyGravity(object, NULL, 0.0f, 0.0f, NULL);
            }
        } else {
            // Original 0x1032a0 checks swept contacts or the standing surface.
            const i32 check_terrain_hazards =
                object->character_context != 0x2b && (api.flags_low & 4) == 0 && gone_through_door_to_new_level == 0;
            // Original 0x1038b0 completes the doomed state on contact, timeout,
            // or a collision during the falling variant.
            if (object->character_context == 0x2b &&
                (api.field_0x27d != 0 || api.model_draw_result == 0 || object->turn_braking >= 5.0f ||
                 (object->field_0xe36 == 3 && object->field_0x1084 != 0))) {
                if (api.model_draw_result != 0) {
                    InstantKillParts(object, 0, 0.0f);
                }
                KillPlayer(object, 3, 1, NULL);
                if (WORLD->current_level == CRUISERD_LDATA && object->field_0xe36 == 3) {
                    MiscTime = 0.1f;
                }
            }
            if (check_terrain_hazards && CannotKill(object) == 0 && (api.field_0x287 == 0) &&
                (VehicleArea == 0 || static_cast<i8>(api.flags_low) < 0) && object->has_been_drawn &&
                !object->immune_to_kill_terrain && object->character_context != 0x5d) {
                if (object->field_0x1084 != 0) {
                    const i32 count = impact_count == -1 ? 1 : impact_count;
                    for (i32 i = 0; i < count; ++i) {
                        const i32 surface =
                            static_cast<i8>(impact_count == -1 ? object->field_0x6b0 : impact_records[i].material[0]);
                        NUVEC *normal = impact_count == -1 ? &object->contact_normal : &impact_records[i].normal;
                        if (static_cast<u32>(surface) > 31) {
                            continue;
                        }
                        if (WORLD->current_level == BONUS_GUNSHIPA_LDATA ||
                            (PODRACE_ADATA != NULL && WORLD->area == PODRACE_ADATA && GameTimer.time_elapsed >= 1.0f)) {
                            NewRumble(object->pad_gamepad->pad, (static_cast<f32>(qrand()) * (1.0f / 65535.0f)) * 0.5f,
                                      0);
                            if (api.model_draw_result == 0 && object->character_context != 0x23) {
                                if (static_cast<i8>(api.flags_low) < 0) {
                                    LoseCoins(object, 2);
                                }
                                KillPlayer(object, 2, 1, NULL);
                                break;
                            }
                        } else if (((api.character_data->model_flags & 0x2000) != 0 ||
                                    (api.character_data->game_character->flags_090 & 0x04000000) != 0) &&
                                   api.field_0x27f == 6) {
                            break;
                        }
                        if ((WORLD->area == NULL || WORLD->area != PODSPRINT_ADATA) &&
                            TerrainKillPlayer(object, surface, normal) != 0) {
                            if (WORLD->current_level == ASTEROIDCHASEC_LDATA) {
                                GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
                            }
                            break;
                        }
                        if ((TerSurface[surface].flags & 0x80) != 0 && WORLD->current_level != BONUS_GUNSHIPA_LDATA) {
                            NewRumble(object->pad_gamepad->pad, 0.6f, 0);
                            NewBuzz(object->pad_gamepad->pad, 0.1f, 0);
                            if (object->field_0xd24 != 1.0f && CannotKill(object) == 0) {
                                ObjHitObj(NULL, object, 1, 0, 0, 1);
                            }
                            break;
                        }
                    }
                } else if (api.field_0x27d != 0 && (WORLD->area == NULL || WORLD->area != PODSPRINT_ADATA)) {
                    const i32 surface = static_cast<i8>(api.field_0x281);
                    if (static_cast<u32>(surface) <= 31) {
                        TerrainKillPlayer(object, surface, &object->surface_normal);
                    }
                }
            }
            if (check_terrain_hazards && CannotKill(object) == 0 && !object->immune_to_kill_terrain &&
                api.field_0x287 == 0 && api.water_height != 2000000.0f) {
                const i32 layer = static_cast<i8>(api.field_0x27f);
                const bool tractor_swamp =
                    layer == 9 && object->id == id_TRACTOR && WORLD->area != NULL && WORLD->area == DAGOBAH_ADATA;
                if ((layer == 3 || tractor_swamp || (TerLayer[layer].flags & 0x20) != 0 ||
                     ((api.character_data->model_flags & 0x2000) == 0 &&
                      (api.character_data->game_character->flags_090 & 0x04000000) == 0)) &&
                    NoLayerKill(object) == 0 && object->character_context != 0x5d) {
                    const u32 layer_flags = TerLayer[static_cast<i8>(api.field_0x27f)].flags;
                    const bool exempt_context =
                        static_cast<i8>(api.flags_low) >= 0 &&
                        (object->character_context == 0x46 || object->character_context == 0x47);
                    const bool rescue_below = ((layer_flags & 1) != 0 || tractor_swamp) &&
                                              api.water_height > api.position.y &&
                                              !(VehicleArea != 0 && BonusArea != 0 &&
                                                !(api.character_data->game_character->field_0x28 <= 0.0f));
                    const bool rescue_above = (layer_flags & 0x20) != 0 && api.collision_max.y > api.water_height;
                    if (!((rescue_below || rescue_above) && !exempt_context)) {
                        if ((api.character_data->model_flags & 0x40) == 0 && object->id != id_SNAKE &&
                            api.field_0x27f == 9 && api.water_height > api.collision_max.y) {
                            if (BonusWinner == -1) {
                                const i32 coins = LoseCoins(object, 2);
                                if (coins > 0) {
                                    AddPickups(coins, 0, 0, 0, &api.upper_position, NULL, 2.0f,
                                               static_cast<i8>(api.field_0x27c), 1.0f, 2000000.0f, NULL, 1, 0, false);
                                }
                            }
                            InstantKillParts(object, 1, 2.0f);
                            KillPlayer(object, 3, 1, NULL);
                        }
                    } else {
                        if (!(object->doomed_escape_locator != NULL && static_cast<i8>(api.flags_low) >= 0)) {
                            ClearLastSafeTakeOver(object);
                            Player_ClearContext(object, 1);
                            object->context_animation = 5;
                            if (object->character_context != -1 &&
                                api.character_model->model_data_b[api.anim_packet.requested_animation] != NULL) {
                                object->context_animation = api.anim_packet.requested_animation;
                            }
                            object->character_context = 0x2b;
                            object->field_0xe31 = 0;
                            if ((TerLayer[static_cast<i8>(api.field_0x27f)].flags & 0x20) == 0) {
                                if (api.field_0x27f == 6) {
                                    api.velocity.y = -0.25f;
                                    object->field_0xe36 = 2;
                                    NewBuzz(object->pad_gamepad->pad, 0.1f, 0);
                                } else if (WORLD->current_level != VADERC_LDATA) {
                                    object->field_0xe36 = 1;
                                } else {
                                    api.velocity.y = -0.5f;
                                    object->field_0xe36 = 4;
                                    NewBuzz(object->pad_gamepad->pad, 0.1f, 0);
                                }
                            } else {
                                object->field_0xe36 = 3;
                            }
                            object->turn_braking = 0.0f;
                            PlayDieSfx(object);
                            object->current_hp = 0;
                            if (static_cast<i8>(api.flags_low) < 0 && object->coinpacket != NULL &&
                                object->coinpacket->coins != 0 && BonusWinner == -1) {
                                const i32 coins = LoseCoins(object, 2);
                                if (coins > 0) {
                                    f32 height = api.water_height;
                                    if (height != 2000000.0f &&
                                        (TerLayer[static_cast<i8>(api.field_0x27f)].flags & 1) == 0) {
                                        height = 2000000.0f;
                                    }
                                    AddPickups(coins, 0, 0, 0, &api.collision_position, NULL, 2.0f,
                                               static_cast<i8>(api.field_0x27c), 1.0f, height, NULL, 1, 0, false);
                                }
                                object->coinpacket->scale = 1.5f;
                            }
                        } else {
                            if (object->doomed_escape_take_damage ||
                                TouchHacks::AiPlayerTakeDamageOnKillRescue(*object)) {
                                ObjHitObj(NULL, object, 1, 0, 0, 1);
                            }
                            if (api.field_0x287 == 0) {
                                StartBigJump(object, &object->doomed_escape_locator->position, 0, 1.0f, 1.0f, 0, 0);
                            }
                        }
                    }
                }
            }
            // Original 0x1036a0 refreshes these even if the hazard handler killed
            // the object. The bypass and level-transition routes retain old state.
            if (check_terrain_hazards) {
                api.is_underwater = static_cast<u8>(UnderWater(object));
                api.intersects_water = static_cast<u8>(IntersectWater(object));
            }
            // Original 0x102ddb emits the splash only on a dry-to-water transition.
            if (api.intersects_water != 0 && (entry_is_underwater | entry_intersects_water) == 0) {
                bool splash = object->character_context == 0x1f || object->character_context == 0 ||
                              (CInfo[object->character_context].flags & 4) != 0 || object->character_context == 0x0e ||
                              object->character_context == 0x0d;
                if (!splash) {
                    const i32 animation = CurrentAnim(&api.anim_packet);
                    splash = animation == 0x28 || animation == 5 || static_cast<u32>(animation - 0x4b) <= 1;
                }
                if (splash) {
                    AddWaterSplash(object, &api.collision_position);
                }
            }
            if (api.model_draw_result != 0 && object->character_context != 0x40 && object->character_context != 0x2c) {
                GameObjectRotation(object, 2);
            }
            // The jump callback returns to the common saved-button restoration
            // at 0x102ed4, including when it changes the object's gamepad.
            const u32 held_buttons = object->pad_gamepad->buttons_held;
            const u32 pressed_buttons = object->pad_gamepad->buttons_pressed;
            if ((api.field_0x1f8 & 0x180) == 0x80 && (entry_menu_id != -1 || MiniCutCam == 2)) {
                object->pad_gamepad->buttons_held = 0;
                object->pad_gamepad->buttons_pressed = 0;
            }
            Tag_Check(object);
            PreResetCode(object);
            api.character_data->move_fn(object);
            PostResetCode(object);
            if ((api.character_data->model_flags & 0x00200000) == 0) {
                BigJumpCode(object);
            }
            object->pad_gamepad->buttons_held = held_buttons;
            object->pad_gamepad->buttons_pressed = pressed_buttons;
        }

        if (!object->immune_to_kill_terrain && CurTerr != NULL && api.field_0x287 == 0 &&
            (WORLD->current_level->flags & 0xe0) == 0 &&
            static_cast<f32>(CurTerr->minimum_height) - 5.0f > api.position.y) {
            if (api.model_draw_result != 0) {
                InstantKillParts(object, 0, 0.0f);
            }
            KillPlayer(object, 3, 1, NULL);
        }
    }

    // Common epilogue at 0x102b60.
    entry_pad->allocated_5a &= 0xe9;
    object->force_push_target = 0;
    entry_pad->operator_data = NULL;
    NuVecRotateYValZ(&object->facing_direction, 1.0f, object->apiobj.field_0x276);
}

// Advances the character model's animation packet once the animate callback has picked the clip.
static void AnimatePlayerModel(GameObject_s *object, CHARACTERMODEL_s *model) {
    ANIMPACKET_s &packet = object->apiobj.anim_packet;
    GAMEPAD_s *pad = object->pad_gamepad;
    if (object->apiobj.field_0x287 != 0 && (object->field_0x1018 == 0.0f || object->apiobj.field_0x287 == 1))
        return;

    const f32 direction = object->moving_backwards ? -1.0f : 1.0f;
    f32 movement_speed;
    if (object->apiobj.character_model->model_data_b[1] != NULL) {
        movement_speed = pad->animation_input_magnitude;
        if (movement_speed > 0.0f && object->id == id_GONKDROID && Cheat_IsOn(8) == 0)
            movement_speed = object->apiobj.character_data->game_character->walk_speed;
    } else if ((object->apiobj.character_data->game_character->flags_090 &
                GAMECHARACTER_FLAG_ANIMATION_SPEED_FROM_VELOCITY) != 0) {
        const f32 forward_speed = object->apiobj.velocity.x * object->facing_direction.x +
                                  object->apiobj.velocity.z * object->facing_direction.z;
        movement_speed = 0.0f > forward_speed ? 0.0f : forward_speed;
    } else {
        movement_speed = pad->input_magnitude;
    }

    // The original passes signed movement into UpdateAnimPacket.  Clips with
    // CHARACTER_ANIMATION_FLAG_REVERSE_WITH_MOVEMENT (including the acrobatic
    // jump clips) start at their end frame and play backwards while the
    // character is travelling backwards.
    f32 time_multiplier = 1.0f;
    if (object->character_context == 0x2d && object->field_0x788 != NULL)
        time_multiplier = GizBuildItMul(object);
    UpdateAnimPacket(model, &packet, (FRAMETIME * 30.0f) * time_multiplier, movement_speed * direction,
                     time_multiplier * FRAMETIME,
                     object->apiobj.character_data->game_character->backwards_speed_multiplier);
    if (((packet.flags & ANIMPACKET_FLAG_ANIMATION_CHANGED) != 0) &&
        ((packet.blending == 0 ? packet.animation_index : packet.blend_animation_b) == 0x5f)) {
        f32 *time = packet.blending == 0 ? &packet.current_time : &packet.blend_target_time;

        const f32 duration = AnimDuration(object->id, 0x5f, 0.0f, 0.0f, 0);
        i32 count = static_cast<i32>(duration / 0.3f);
        if (NuFmod(duration, 3.0f) > 0.15f)
            ++count;
        const i32 phase = qrand() / (0xffff / count + 1);
        CHARACTERMODEL_s *current_model = object->apiobj.character_model;
        const f32 start =
            static_cast<f32>(phase) *
                (0.3f * static_cast<ANIMLIST_s *>(current_model->model_data_a[0x5f])->playback_rate) +
            1.0f;
        if (NuAnimEndFrame(current_model->model_data_b[0x5f]) > start)
            *time = start;
        object->idle_phase_odd = phase;
    }
    AutoWeaponOnOff(object);
    AddFootSteps(object);
}

void AnimatePlayer(GameObject_s *object) {
    ANIMPACKET_s &packet = object->apiobj.anim_packet;
    packet.previous_animation = packet.animation_index;
    object->mini_animation.previous_animation = object->mini_animation.animation_index;
    CHARACTERMODEL_s *model = object->apiobj.character_model;

    if ((object->apiobj.field_0x1f4 & APIOBJECT_STATE_FLAG_IGNORE_DOORS) == 0) {
        object->apiobj.character_data->animate_fn(object);
    }

    if (object->ai.animation_override_from != -1 &&
        ((object->ai.animation_override_from == 0xe9 && object->character_context != 0x1c) ||
         object->ai.animation_override_from == packet.requested_animation)) {
        packet.requested_animation = object->ai.animation_override_to;
    }

    if (model != NULL) {
        AnimatePlayerModel(object, model);
    }
}

i32 DrawGameObjectsProcess() {
    GameObject_s *object = Obj;
    for (i32 index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {
        object->apiobj.field_0x1f4 |= 0x800;
        if ((object->apiobj.field_0x1f8 & 0x1001) != 0x1001)
            continue;
        const u8 previous_draw_pending = object->apiobj.field_0x288 & 1;
        object->apiobj.field_0x288 = 0;
        object->drawn_last_frame = previous_draw_pending;
        object->locators_updated = 0;
        if (object->apiobj.field_0x287 != 0 && (object->field_0x101c > 0.0f || object->field_0x1018 == 0.0f))
            continue;
        if ((object->field_0xe20 & 0x20) != 0 && object->character_context != 0x23 && object->character_context != 0x24)
            continue;
        if (object->character_context == 0x0f && object->field_0x7a3 == 1 && object->field_0x788 != NULL &&
            (static_cast<TELEPORT_s *>(object->field_0x788)->flags & 4) == 0)
            continue;
        if (object->character_context != 0x39 && object->character_context != 0x3b) {
            if (CharClipToBlobShadows != 0 && WORLD->area != KAMINO_ADATA && WORLD->area != HOTHBATTLE_ADATA &&
                WORLD->area != DEATHSTARBATTLE2_ADATA && object->field_0xf04_bit7 &&
                object->apiobj.field_0x27c == -1 && !object->is_boss &&
                object->ai_update_distance > static_cast<u8>(WORLD->current_level->blob_shadow_fade_far))
                continue;

            NUVEC scale;
            NUVEC position;
            position.x = object->apiobj.position.x;
            position.y = object->apiobj.position.y;
            if ((object->apiobj.field_0x1f4 & 0x100) != 0)
                position.y += object->character_bottom * object->apiobj.field_0xa8;
            position.z = object->apiobj.position.z;
            NuVecAdd(&position, &position, &object->render_offset);
            object->model_drawn_last_frame = object->apiobj.model_draw_result;
            object->apiobj.model_draw_result = 1;
            scale.x = object->apiobj.field_0xa8;
            const f32 drop_scale = DropInOutScale(object);
            scale.x *= drop_scale;
            scale.y = scale.z = scale.x;
            NUMTX matrix;
            NUMTX shadow;
            NUMTX reflected;
            NUMTX orientation;
            NuMtxSetScale(&matrix, &scale);
            switch (object->field_0x1086) {
                case 0:
                    NuMtxSetRotationYInline(&orientation, NUANG_180DEG);
                    if (object->apiobj.pitch_angle != 0)
                        ShopRotateX(&orientation, object->apiobj.pitch_angle);
                    if (const NUANG yaw = object->apiobj.field_0x276)
                        ShopRotateY(&orientation, yaw);
                    if (object->apiobj.roll_angle != 0)
                        ShopRotateZ(&orientation, object->apiobj.roll_angle);
                    NuMtxMulVU0(&matrix, &matrix, &orientation);
                    NuMtxTranslate(&matrix, &position);
                    break;
                case 1:
                    NuMtxSetRotationYInline(&orientation, object->apiobj.field_0x276 + NUANG_180DEG);
                    if (object->apiobj.pitch_angle != 0)
                        ShopRotateX(&orientation, object->apiobj.pitch_angle);
                    if (object->apiobj.roll_angle != 0)
                        ShopRotateZ(&orientation, object->apiobj.roll_angle);
                    NuMtxMulVU0(&matrix, &matrix, &orientation);
                    NuMtxTranslate(&matrix, &position);
                    break;
                default:
                case 2:
                    NuMtxSetRotationYInline(&orientation, object->apiobj.field_0x276 + NUANG_180DEG);
                    if (object->apiobj.roll_angle != 0)
                        ShopRotateZ(&orientation, object->apiobj.roll_angle);
                    if (object->apiobj.pitch_angle != 0)
                        ShopRotateX(&orientation, object->apiobj.pitch_angle);
                    NuMtxMulVU0(&matrix, &matrix, &orientation);
                    NuMtxTranslate(&matrix, &position);
                    break;
                case 3:
                    NuMtxSetRotationYInline(&orientation, NUANG_180DEG);
                    if (object->apiobj.roll_angle != 0)
                        ShopRotateZ(&orientation, object->apiobj.roll_angle);
                    if (object->apiobj.pitch_angle != 0)
                        ShopRotateX(&orientation, object->apiobj.pitch_angle);
                    if (const NUANG yaw = object->apiobj.field_0x276)
                        ShopRotateY(&orientation, yaw);
                    NuMtxMulVU0(&matrix, &matrix, &orientation);
                    NuMtxTranslate(&matrix, &position);
                    break;
                case 4:
                    matrix = object->vehicle_orientation;
                    NuMtxPreScale(&matrix, &scale);
                    NuMtxPreRotateY(&matrix, NUANG_180DEG);
                    NuMtxTranslate(&matrix, &position);
                    break;
                case 5:
                    matrix = object->vehicle_orientation;
                    NuMtxPreScale(&matrix, &scale);
                    NuMtxPreRotateY(&matrix, NUANG_180DEG);
                    break;
            }
            if (object->movement_lean_angle != 0) {
                i32 angle = object->movement_lean_angle;
                if (PODSPRINT_ADATA != NULL && WORLD->area == PODSPRINT_ADATA)
                    angle = static_cast<i32>(angle * PodSprint_RollMul(object));
                NuMtxPreRotateZ(&matrix, angle);
            }
            if (object->secondary_lean_angle != 0)
                NuMtxPreRotateX(&matrix, object->secondary_lean_angle);
            if (object->tertiary_lean_angle != 0)
                NuMtxPreRotateY(&matrix, object->tertiary_lean_angle);
            ApplyExtraRotation(object, &matrix);
            if (object->field_0x1086 != 4 && (object->character_context == 0x23 || object->character_context == 0x24)) {
                const f32 distance =
                    object->apiobj.character_data->collision_radius * object->apiobj.character_data->model_scale * 7.5f;
                f32 offset = 1.0f - drop_scale;
                if (object->character_context != 0x23)
                    offset = -offset;
                offset *= distance;
                NUVEC displacement;
                NuVecMtxTransformVU0(&displacement, &v001, &orientation);
                NuVecScale(&displacement, &displacement, offset);
                NuVecAdd(reinterpret_cast<NUVEC *>(&matrix.m30), reinterpret_cast<NUVEC *>(&matrix.m30), &displacement);
            }
            if (object->use_model_origin <= 1 &&
                (object->id == id_ATST || object->id == id_ATST_LOWRES || object->id == id_ATAT))
                matrix.m31 += object->character_bottom * object->apiobj.field_0xa8;
            object->apiobj.field_0xb8 = matrix;
            if ((object->portal_enabled && WORLD->rooms_visible_ptr[object->room_id] == 0) ||
                (scale.x == 0.0f && scale.y == 0.0f && scale.z == 0.0f)) {
                object->apiobj.model_draw_result = 0;
                continue;
            }
            object->apiobj.field_0x1f4 ^= 0x800;
            object->has_shadow_matrix = 0;
            object->field_0x1088 = 0;
            if (object->field_0x1087 != 0 && object->field_0x1020 != 2000000.0f &&
                static_cast<u32>(static_cast<u8>(WORLD->current_level->reflection_range)) >
                    object->ai_update_distance) {
                object->field_0x1088 = MatrixReflection(&matrix, object->field_0x1087, object->field_0x1020,
                                                        WORLD->current_level->unknown_0cc, &reflected);
                object->apiobj.field_0x138 = reflected;
            }
            if (object->apiobj.field_0x287 == 0 && object->apiobj.field_0x218 != 2000000.0f &&
                (object->apiobj.field_0x1f4 & 0x40) != 0 &&
                object->apiobj.character_data->game_character->shadow_locators == 0) {
                NuMtxSetIdentity(&shadow);
                ShopRotateY(&shadow, object->apiobj.field_0x276 + NUANG_180DEG);
                if (object->field_0x1060 != 0)
                    ShopRotateZ(&shadow, object->field_0x1060);
                if (object->field_0x105e != 0)
                    ShopRotateX(&shadow, object->field_0x105e);
                shadow.m30 = object->apiobj.position.x;
                shadow.m31 = object->apiobj.field_0x218 + 0.005f;
                shadow.m32 = object->apiobj.position.z;
                object->apiobj.field_0xf8 = shadow;
                object->has_shadow_matrix = 1;
            }
        }
    }
    return 0;
}

i32 AnakinGreenSabre(GameObject_s *obj) {
    i32 result = 0;
    if (FreePlay == 0 && obj->id == id_ANAKINPADAWAN && WORLD->area != NULL) {
        if (WORLD->area == JEDI_ADATA || WORLD->area == DOOKU_ADATA)
            result = 1;
    }
    return result;
}

void ConfigureComplexShadow(GameObject_s *object) {
    NUVEC shadow_direction;
    if (object != NULL) {
        shadow_direction.x = 65536.0f;
        shadow_direction.y = object->apiobj.collision_position.y;
        shadow_direction.z = object->apiobj.field_0x218 - 0.1f;
    } else {
        shadow_direction = {0.0f, -6.25f, 0.0f};
    }

    const f32 shadow_distance = VehicleArea != 0 ? 150.0f : 30.0f;
    NuRndrShadowDirCol(&shadow_direction, 0x17000000, shadow_distance, shadow_distance);
}

i32 GameDrawCharacterModel(CHARACTERMODEL_s *model, ANIMPACKET_s *animation, NUMTX *matrix, NUMTX *secondary_matrix,
                           NUMTX *reflection_matrix, NUMTX *auxiliary_matrix, GameObject_s *object, u32 flags) {
    NUMTXVU0 special_matrix;
    NUMTXVU0 scaled_matrix;
    NUMTXVU0 scaled_reflection;
    NUMTXVU0 output_matrices[256];
    i32 drag_bomb = 0;
    if (object != NULL && object->id == id_DRAGBOMB && Cheat_IsOn(5) && WORLD->lev_objs[0x135].active) {
        ResetShadowMapRendering();
        special_matrix.mtx = *matrix;
        NuSpecialDrawAt(&WORLD->lev_objs[0x135].special, &special_matrix.mtx);
        if (reflection_matrix != NULL) {
            special_matrix.mtx = *reflection_matrix;
            NuRndrStartReflectionRender(1);
            NuSpecialDrawAt(&WORLD->lev_objs[0x135].special, &special_matrix.mtx);
            NuRndrEndReflectionRender();
        }
        NUVEC scale = {0.5f, 0.5f, 0.5f};
        scaled_matrix.mtx = *matrix;
        NuMtxPreScale(&scaled_matrix.mtx, &scale);
        matrix = &scaled_matrix.mtx;
        if (reflection_matrix != NULL) {
            scaled_reflection.mtx = *reflection_matrix;
            NuMtxPreScale(&scaled_reflection.mtx, &scale);
            reflection_matrix = &scaled_reflection.mtx;
        }
        drag_bomb = 1;
    }

    if (TimingBarSet == 5)
        TBOPENFN("chrs", 5);
    i32 complex_shadow = 0;
    if (!(object != NULL && (object->apiobj.character_data->model_flags & 0x10000) != 0 &&
          (WORLD->area == NULL || WORLD->area != DOGFIGHT_ADATA))) {
        model->hierarchy->suppress_shadow_surface_points = 1;
    } else {
        model->hierarchy->suppress_shadow_surface_points = 0;
        if (reflection_matrix != NULL) {
            ConfigureComplexShadow(object);
            complex_shadow = 1;
        }
    }
    drawcharactermodel_keepmergeaction = game_keepmergeaction;
    MakeLayerList = GCDataList[model->model_id].make_layer_list;
    i32 result = APIDrawCharacterModel(model, object != NULL ? object->apiobj.character_data : NULL, animation, matrix,
                                       secondary_matrix, reflection_matrix, NULL, auxiliary_matrix, object, flags,
                                       object != NULL && JointRotation_On ? object->joint_modifiers : NULL,
                                       object != NULL && JointRotation_On ? object->field_0x1089 : 0, Paused, FRAMETIME,
                                       &output_matrices[0].mtx, NULL, WORLD->debris_sys);
    if (TimingBarSet == 5)
        TBCLOSEFN("chrs", 5);

    i32 draw_shadow = 0;
    if (result == 0 && object != NULL) {
        if (auxiliary_matrix != NULL) {
            for (i32 i = 0; i < 16; ++i) {
                if (model->points_of_interest[i] != NULL) {
                    auxiliary_matrix[i] = object->apiobj.field_0xb8;
                    *NUMTX_GET_ROW_VEC(&auxiliary_matrix[i], 3) = object->apiobj.collision_position;
                    auxiliary_matrix[i].m31 -=
                        (object->character_bottom + object->character_top) * object->apiobj.field_0xa8 * 0.5f;
                }
            }
        }
    } else if (result != 0 && (object == NULL ||
                               (!object->hide_shadow && (object->apiobj.character_data->model_flags & 0x10000) == 0))) {
        draw_shadow = 1;
    } else {
        draw_shadow = 0;
    }
    if (g_lowEndLevelBehaviour != 0 && object != NULL && !object->apiobj.player_controlled)
        draw_shadow = 0;

    if (draw_shadow) {
        if (object != NULL && secondary_matrix != NULL) {
            if (WORLD->current_level->blob_shadow_alpha != 0 && object->shadow_opacity > 0.0f &&
                object->surface_normal.y > 0.0f &&
                (object->apiobj.water_height == -1.0f ||
                 (TerLayer[static_cast<i8>(object->apiobj.field_0x27f)].flags & 1) == 0)) {
                if (object->id == id_MOUSEDROID && WORLD->lev_objs[0xa2].active) {
                    special_matrix.mtx = *secondary_matrix;
                    NuSpecialDrawAtAlpha(&WORLD->lev_objs[0xa2].special, &special_matrix.mtx,
                                         object->shadow_opacity * object->surface_normal.y);
                } else if (CHARSHADOWS_ON) {
                    GAMECHARACTERDATA_s *config = object->apiobj.character_data->game_character;
                    i32 alpha = config->blob_shadow_alpha;
                    if (config->blob_shadow_alpha == 0xff)
                        alpha = static_cast<u8>(WORLD->current_level->blob_shadow_alpha);
                    if (alpha > 0) {
                        f32 radius = config->shadow_radius;
                        if (!(radius < 99.0f))
                            radius = object->apiobj.character_data->collision_radius;
                        if (radius > 0.0f) {
                            f32 drop_scale = DropInOutScale(object);
                            NuRndrAddShadow(NUMTX_GET_ROW_VEC(secondary_matrix, 3),
                                            drop_scale * radius * object->apiobj.field_0xa8,
                                            static_cast<i32>(alpha * object->shadow_opacity * object->surface_normal.y),
                                            object->field_0x105e, 0, object->field_0x1060);
                        }
                    }
                }
            }
        }
    }
    if (complex_shadow)
        ConfigureComplexShadow(NULL);
    if (drag_bomb)
        EnableShadowMapRendering(0);
    return result;
}

static void DrawCharacterAttachments(GameObject_s *object, NUMTX *joint_matrices) {
    extern i16 id_BATMAN, id_GLIDEPACK, id_CATWOMAN, id_PENGUIN, id_WHIP, id_UMBRELLA;
    i32 character_id;
    ANIMPACKET_s animation;
    SUIT_s *suit = static_cast<SUIT_s *>(object->suit);
    if (suit != NULL && (suit->flags & 2) != 0) {
        if (object->id != id_BATMAN)
            return;
        character_id = id_GLIDEPACK;
        AnimPacket_MiniToFull(&object->mini_animation, &animation);
    } else if (object->id == id_CATWOMAN && (AnimPlaying(&object->apiobj.anim_packet, 0x51, 1, 1) ||
                                             AnimPlaying(&object->apiobj.anim_packet, 0x55, 1, 1) ||
                                             AnimPlaying(&object->apiobj.anim_packet, 0x56, 1, 1) ||
                                             AnimPlaying(&object->apiobj.anim_packet, 0x94, 1, 1))) {
        character_id = id_WHIP;
        animation = object->apiobj.anim_packet;
        if (animation.blending != 0 && animation.blend_animation_b != 0x51 && animation.blend_animation_b != 0x55 &&
            animation.blend_animation_b != 0x56 && animation.blend_animation_b != 0x94)
            return;
    } else if (object->id == id_PENGUIN) {
        character_id = id_UMBRELLA;
        AnimPacket_MiniToFull(&object->mini_animation, &animation);
    } else {
        return;
    }
    if (character_id == -1)
        return;
    i32 current_animation = CurrentAnim(&object->apiobj.anim_packet);
    CHARACTERMODEL_s *model = object->apiobj.character_model;
    ANIMLIST_s *configuration = static_cast<ANIMLIST_s *>(model->model_data_a[current_animation]);
    if (configuration != NULL && (configuration->misc_flags & 8) != 0)
        return;
    i32 locator = object->apiobj.character_data->game_character->extra_character_locator;
    if (locator == -1 || model->points_of_interest[locator] == NULL)
        return;
    i16 model_index = apicharsys->playermodelids[character_id];
    if (model_index == -1)
        return;
    CHARACTERMODEL_s *attachment_model = &apicharsys->models[model_index];
    NUMTX reflected;
    NUMTX matrix = joint_matrices[locator];
    NUMTX *reflection = NULL;
    if (object->field_0x1088 != 0 && object->field_0x1020 != 2000000.0f &&
        MatrixReflection(&matrix, object->field_0x1087, object->field_0x1020, WORLD->current_level->unknown_0cc,
                         &reflected)) {
        reflection = &reflected;
    }
    GameDrawCharacterModel(attachment_model, &animation, &matrix, NULL, reflection, NULL, NULL, 0xffffffff);
}

void UpdateCharacterLoad() {
    const i32 menu_id = GetMenuID();
    if (menu_id == 13) {
        return;
    }
    if (menu_id >= 15 && menu_id <= 19) {
        return;
    }

    if (LOADEROFF != 0 || BGLOAD == 0 || waiting_for_character != -1 || hub_character_ready != -1 ||
        bgGetProcActive() != NULL || global_dlist_manager.ndisplay_lists > 0xfd) {
        return;
    }

    const i32 required_buffer =
        (static_cast<i32>((static_cast<f32>(CHARACTERBUFFERSIZE) / 7077888.0f) * 1048576.0f) + 0x3ff) & ~0x3ff;
    if (required_buffer > static_cast<i32>(characterbuffer_end.addr - characterbuffer_ptr.addr)) {
        return;
    }

    i32 candidates[0x154];
    i32 candidate_count = 0;

    if (id_BARMAN != -1 && APICharacterLoaded(id_BARMAN) == NULL) {
        candidates[candidate_count++] = id_BARMAN;
    } else if (id_CANTINABAND != -1 && APICharacterLoaded(id_CANTINABAND) == NULL) {
        candidates[candidate_count++] = id_CANTINABAND;
    } else if (id_WEIRDO1 != -1 && APICharacterLoaded(id_WEIRDO1) == NULL) {
        candidates[candidate_count++] = id_WEIRDO1;
    } else if ((id_WEIRDO2 != -1) && APICharacterLoaded(id_WEIRDO2) == NULL) {
        candidates[candidate_count++] = id_WEIRDO2;
    } else if ((id_JABBA != -1) && APICharacterLoaded(id_JABBA) == NULL) {
        candidates[candidate_count++] = id_JABBA;
    } else if ((id_MOSEISLEYCITIZEN != -1) && APICharacterLoaded(id_MOSEISLEYCITIZEN) == NULL) {
        candidates[candidate_count++] = id_MOSEISLEYCITIZEN;
    } else if ((id_CANTINAALIEN != -1) && APICharacterLoaded(id_CANTINAALIEN) == NULL) {
        candidates[candidate_count++] = id_CANTINAALIEN;
    } else if (id_WOMPRAT != -1 && APICharacterLoaded(id_WOMPRAT) == NULL) {
        candidates[candidate_count++] = id_WOMPRAT;
    } else {
        i32 pack_index = 0;
        for (STOREPACK *pack = StorePack; pack != StorePack + 11; ++pack, ++pack_index) {
            if (g_lowEndLevelBehaviour != 0 && Hub_LowEnd_IconsInsteadOfModels != 0) {
                continue;
            }
            if (Store_IsPackUnlocked(pack_index) != 0) {
                continue;
            }
            if (pack->id == NULL) {
                continue;
            }

            const i32 id = *pack->id;
            if (id != -1 && APICharacterLoaded(id) == NULL) {
                candidates[candidate_count++] = id;
                break;
            }
        }

        if (candidate_count == 0) {
            for (i32 id = 0; id < CHARCOUNT; ++id) {
                if (id == id_DROIDEKA || (CDataList[id].model_flags & 0x04002000) != 0 ||
                    APICharacterLoaded(id) != NULL) {
                    continue;
                }
                if (static_cast<i32>(CDataList[id].field5_0x14) + apicharsys->loaded_animation_count >
                    apicharsys->animation_capacity) {
                    continue;
                }
                if (InCollectList_Index(id, NULL, 0) == -1 || Collection_Got(id) == 0) {
                    continue;
                }
                candidates[candidate_count++] = id;
            }
        }
    }

    if (candidate_count == 0) {
        return;
    }

    i32 candidate = 0;
    if (candidate_count != 1) {
        candidate = qrand() / ((0xffff / candidate_count) + 1);
    }
    waiting_for_character = candidates[candidate];
    WaitingForCharacterTime = 0.0f;
    bgPostRequest(LoadSingleCharacter, NULL, NULL, 0);
}

i32 ActivePlayerInRange(nuvec_s *position, float range_squared, float *distance_squared) {
    for (i32 i = 0; i < 8; i++) {
        if (Player[i] != NULL && Player[i]->apiobj.player_controlled) {
            const f32 distance = NuVecDistSqr(&Player[i]->apiobj.collision_position, position, NULL);
            if (distance < range_squared) {
                if (distance_squared != NULL) {
                    *distance_squared = distance;
                }
                return 1;
            }
        }
    }
    return 0;
}

i32 AvailableToPlayer(u32 character_flags, i32 weapon_action, i32 context, i32 require_all) {
    for (i32 i = 0; i < 8; i++) {
        GameObject_s *object = Player[i];
        if (object == NULL || object->apiobj.character_data == NULL)
            continue;
        if (character_flags != 0) {
            if ((object->apiobj.character_data->model_flags & character_flags) == character_flags) {
                if (require_all == 0)
                    return 1;
            } else if (require_all != 0) {
                continue;
            }
        }
        if (weapon_action != -1) {
            if (static_cast<i8>(object->apiobj.character_data->game_character->uses_weapon_action) == weapon_action) {
                if (require_all == 0)
                    return 1;
            } else if (require_all != 0) {
                continue;
            }
        }
        if (context == 0 || object->field_0x108e == context)
            return 1;
    }

    if (FreePlay != 0) {
        for (i32 index = 0; index < apicharsys->character_count; ++index) {
            i32 model = apicharsys->playermodelids[index];
            if (model == -1)
                continue;
            if (FreePlay == 0 || !apicharsys->models[model].used_in_area ||
                !((Game_CharacterSave != NULL && (Game_CharacterSave[index] & 1) != 0) ||
                  (static_cast<i32>(GCDataList[index].flags_090) < 0 && Cheats_CheckFlags(0x100) != 0)))
                continue;
            if (character_flags != 0) {
                if ((CDataList[index].model_flags & character_flags) == character_flags) {
                    if (require_all == 0)
                        return 1;
                } else if (require_all != 0) {
                    continue;
                }
            }
            if (weapon_action == -1 || static_cast<i8>(GCDataList[index].uses_weapon_action) == weapon_action)
                return 1;
        }
    }
    return 0;
}

GameObject_s *GetOtherActivePlayer(GameObject_s *object) {
    GameObject_s *other;
    if (Player[0] == object)
        other = Player[1];
    else if (Player[1] == object)
        other = Player[0];
    else
        return NULL;
    if (other != NULL && static_cast<i8>(other->apiobj.field_0x1f8) < 0)
        return other;
    return NULL;
}

// Swap the default hips/body/limbs layer of each detail level (nextgen, high, low) present in the
// mask for the same detail level of another colour, starting at SpecialLayer[hips/body/limbs].
static void SwapHipsLayers(u32 *mask, i32 hips) {
    if ((*mask & SpecialLayer[20].mask) != 0) {
        *mask = (*mask & ~SpecialLayer[20].mask) | SpecialLayer[hips].mask;
    } else if ((*mask & SpecialLayer[21].mask) != 0) {
        *mask = (*mask & ~SpecialLayer[21].mask) | SpecialLayer[hips + 1].mask;
    }
}

static void SwapBodyLayers(u32 *mask, i32 body) {
    if ((*mask & SpecialLayer[8].mask) != 0) {
        *mask = (*mask & ~SpecialLayer[8].mask) | SpecialLayer[body].mask;
    } else if ((*mask & SpecialLayer[9].mask) != 0) {
        *mask = (*mask & ~SpecialLayer[9].mask) | SpecialLayer[body + 1].mask;
    } else if ((*mask & SpecialLayer[10].mask) != 0) {
        *mask = (*mask & ~SpecialLayer[10].mask) | SpecialLayer[body + 2].mask;
    }
}

static void SwapLimbLayers(u32 *mask, i32 limbs) {
    if ((*mask & SpecialLayer[30].mask) != 0) {
        *mask = (*mask & ~SpecialLayer[30].mask) | SpecialLayer[limbs].mask;
    } else if ((*mask & SpecialLayer[31].mask) != 0) {
        *mask = (*mask & ~SpecialLayer[31].mask) | SpecialLayer[limbs + 1].mask;
    } else if ((*mask & SpecialLayer[32].mask) != 0) {
        *mask = (*mask & ~SpecialLayer[32].mask) | SpecialLayer[limbs + 2].mask;
    }
}

// Shares the original translation-unit-local layer table with FixUpLayers.
u32 AdjustLayerBits(u32 mask, GameObject_s *object) {
    GAMECHARACTERDATA *data = object->apiobj.character_data->game_character;
    u32 cape = 0;
    i32 cape_layer = data->cape_layer;
    if (cape_layer != -1)
        cape = 1u << cape_layer;
    u32 hair = 0;
    i32 hair_layer = data->hair_layer;
    if (hair_layer != -1)
        hair = 1u << hair_layer;
    if (object->field_0x108e != 0)
        mask &= ~hair;
    SUIT_s *suit = static_cast<SUIT_s *>(object->suit);
    if (suit != NULL && object->id == id_BATMAN) {
        if ((suit->flags & 4) != 0) {
            mask = (mask & ~cape) | SpecialLayer[0].mask;
            mask = (mask & ~SpecialLayer[3].mask) | SpecialLayer[5].mask;
            SwapHipsLayers(&mask, 24);
            mask = (mask & ~SpecialLayer[17].mask) | SpecialLayer[19].mask;
        } else if ((suit->flags & 2) != 0) {
            mask &= ~cape;
        } else if ((suit->flags & 8) != 0) {
            mask = (mask & ~cape) | SpecialLayer[1].mask | SpecialLayer[7].mask;
            mask = (mask & ~SpecialLayer[3].mask) | SpecialLayer[4].mask;
            SwapHipsLayers(&mask, 22);
            mask = (mask & ~SpecialLayer[17].mask) | SpecialLayer[18].mask;
            SwapBodyLayers(&mask, 14);
        } else if ((suit->flags & 1) != 0) {
            mask |= SpecialLayer[2].mask;
            SwapBodyLayers(&mask, 11);
        }
    } else if (suit != NULL && object->id == id_ROBIN) {
        if ((suit->flags & 0x10) != 0) {
            mask = (mask & ~(hair | cape)) | SpecialLayer[27].mask;
            SwapLimbLayers(&mask, 39);
        } else if ((suit->flags & 0x40) != 0) {
            mask = (mask & ~cape) | SpecialLayer[26].mask;
            SwapLimbLayers(&mask, 36);
        } else if ((suit->flags & 0x20) != 0) {
            mask = (mask & ~cape) | SpecialLayer[28].mask;
            SwapLimbLayers(&mask, 33);
        } else if ((suit->flags & 0x80) != 0) {
            mask = (mask & ~cape) | SpecialLayer[29].mask;
        }
    }
    if (object->id == id_BODYGUARD) {
        if (object->current_hp <= 1)
            mask &= ~0x10u;
    } else if (object->id == id_GEONOSIAN) {
        if (object->random_layer_variant)
            mask |= 0x20;
        else
            mask |= 0x40;
    } else if (CharacterCustomiser != NULL && object->id == CharacterCustomiser->character_ids[0]) {
        if ((CharacterCustomiser->piece_sets[5][static_cast<u16>(Game.customizer[0].pieces[5])].layer_flags & 0x40) == 0)
            mask |= cape;
    } else if (CharacterCustomiser != NULL && object->id == CharacterCustomiser->character_ids[1]) {
        if ((CharacterCustomiser->piece_sets[5][static_cast<u16>(Game.customizer[1].pieces[5])].layer_flags & 0x40) == 0)
            mask |= cape;
    } else if (object->id == id_CHEWBACCA) {
        if (Cheat_IsOn(4) != 0)
            mask |= 0xc0;
    }
    data = object->apiobj.character_data->game_character;
    if (data->ride_layers_off != 0 && object->field_0xcc0 != NULL && object->field_0x7a5 == 0x3b)
        mask &= ~data->ride_layers_off;
    return mask;
}

void FixUpLayers() {
    for (i32 model_index = 0; model_index < apicharsys->loaded_model_count; ++model_index) {
        CHARACTERMODEL_s *model = &apicharsys->models[model_index];
        GAMECHARACTERDATA_s *character = &GCDataList[model->model_id];

        for (i32 layer_index = 0; layer_index < character->layer_count; ++layer_index) {
            GAMECHARACTERLAYER_s *layer = &character->layers[layer_index];
            layer->hierarchy_layer_index = NuHGobjGetLayerIndex(layer->name, model->hierarchy);
        }
    }

    for (u32 i = 0; i < sizeof(SpecialLayer) / sizeof(SpecialLayer[0]); ++i) {
        SpecialLayer[i].mask = 0;
        if (SpecialLayer[i].character_id != NULL && *SpecialLayer[i].character_id != -1) {
            SpecialLayer[i].mask = 1 << LayerFromName(&GCDataList[*SpecialLayer[i].character_id], SpecialLayer[i].name);
        }
    }
}

i32 ObjLookingWithLeftStick(GameObject_s *object) {
    i32 result = 1;
    if (object->character_id_0x7a5 == 0x4d) {
        if (object->field_0x7a3 == 0) {
            result = 2;
        }
    } else if (object->character_id_0x7a5 == 0x52) {
        result = 2;
    }
    return result;
}

i32 SuperWeirdo(GameObject_s *object) {
    if (object->apiobj.is_player && (Game.field_0x7c26[1] & 1) != 0 && CharacterCustomiser != NULL &&
        (object->id == CharacterCustomiser->character_ids[0] || object->id == CharacterCustomiser->character_ids[1])) {
        return 1;
    }
    return 0;
}

i32 Player_HasPurpleForce(GameObject_s *obj) {
    if (Cheat_IsOn(0x1c))
        return 1;
    return obj != NULL && obj->field_0xdec > 0.0f;
}

static void DrawWeapons(GameObject_s *object, i32 reflection, f32 weapon_scale) {
    NUVEC hilt_scale_vec;
    i32 models[4] = {-1, -1, -1, -1};
    i32 hilt = -1;
    i32 reflected_models[4] = {-1, -1, -1, -1};
    if (weapon_scale <= 0.0f) {
        return;
    }
    GAMECHARACTERDATA *data = object->apiobj.character_data->game_character;
    if (data->field_0x94 & 0x200000) {
        return;
    }
    i32 sabre = 0;
    u16 rotation = 0;
    for (i32 hand = 0; hand < 4; ++hand) {
        data = object->apiobj.character_data->game_character;
        const i32 joint = data->weapon_joints[hand];
        if (joint != -1 && object->apiobj.character_model->points_of_interest[joint] != NULL) {
            const i32 disguise = Cheat_IsOn(15);
            // Services may replace the character data; the reference reloads it.
            data = object->apiobj.character_data->game_character;
            if (disguise && (data->uses_weapon_action == 8 || data->uses_weapon_action == 1)) {
                models[0] = 0x59;
            } else {
                models[0] = data->weapon_model;
            }
            if (models[0] != -1) {
                if (object->id == id_JANGOFETT) {
                    rotation = 0xd1c8;
                } else if (models[0] == 0x65 || models[0] == 0x67 || models[0] == 0x69 || models[0] == 0x6b) {
                    i32 red, green, blue, purple;
                    if (object->apiobj.field_0x27c != -1 && (Cheat_IsOn(25))) {
                        red = 1;
                        green = blue = purple = 0;
                    } else if (object->apiobj.field_0x27c != -1 && Player_HasPurpleForce(object)) {
                        purple = 1;
                        red = green = blue = 0;
                    } else {
                        red = models[0] == 0x65 ? 1 : 0;
                        green = models[0] == 0x67 ? 1 : 0;
                        blue = models[0] == 0x69 ? 1 : 0;
                        purple = models[0] == 0x6b ? 1 : 0;
                    }

                    DrawWeapon_SetSabreObjects(object, red, green, blue, purple, models, &hilt);
                    sabre = true;
                }
            } else {
                if ((object->apiobj.character_data->model_flags & 0x90) != 0x80) {
                    i32 red = 0, green = 0, blue = 0, purple = 0;
                    if (object->id == id_BOB) {
                        if (object->random_layer_variant)
                            green = 1;
                        else
                            blue = 1;
                    } else if (AnakinGreenSabre(object)) {
                        green = 1;
                    } else {
                        const u8 color = object->apiobj.character_data->game_character->variant;
                        if (color == 0)
                            red = 1;
                        else if (color == 1)
                            green = 1;
                        else if (color == 2)
                            blue = 1;
                        else if (color == 3)
                            purple = 1;
                    }
                    if (red || green || blue || purple) {
                        if ((object->apiobj.field_0x27c != -1) && Cheat_IsOn(25)) {
                            red = 1;
                            green = blue = purple = 0;
                        } else if (object->apiobj.field_0x27c != -1 && Player_HasPurpleForce(object) == 1) {
                            purple = 1;
                            red = green = blue = 0;
                        } else if (green && object->id == id_GRIEVOUS && (hand == 0 || hand == 3)) {
                            blue = 1;
                            green = 0;
                        }
                    }
                    if (red || green || blue || purple) {
                        DrawWeapon_SetSabreObjects(object, red, green, blue, purple, models, &hilt);
                        sabre = true;
                    }
                } else {
                    models[0] = 0xd;
                }
            }
            i32 count = 0;
            for (i32 part = 0; part < 4; ++part) {
                if (models[part] != -1) {
                    if (part != 3) {
                        ++count;
                    }
                    reflected_models[part] = LevelObject_GetReflection(models[part]);
                }
            }
            if (count != 0) {
                NUMTX blade_matrix = object->joint_matrices[joint];
                NUMTX hilt_matrix;
                NUVEC scale = {weapon_scale, weapon_scale, weapon_scale};
                if (hilt != -1) {

                    hilt_scale_vec.x = weapon_scale + weapon_scale;
                    hilt_matrix = blade_matrix;
                    if (hilt_scale_vec.x > 1.0f) {
                        hilt_scale_vec.x = 1.0f;
                    }
                    hilt_scale_vec.z = hilt_scale_vec.x;
                    hilt_scale_vec.y = hilt_scale_vec.x;
                    NuMtxPreScale(&hilt_matrix, &hilt_scale_vec);
                }
                if (rotation != 0) {
                    NuMtxPreRotateX(&blade_matrix, rotation);
                }
                NuMtxPreScale(&blade_matrix, &scale);
                u8 saved_matrix[sizeof(NUMTX)];
                memcpy(saved_matrix, &blade_matrix, sizeof(blade_matrix));
                for (i32 side = 0;; ++side) {
                    for (i32 part = 0; part < 4; ++part) {
                        if (!(side && models[part] == hilt) && models[part] != -1) {
                            if (part == 3) {
                                blade_matrix.m30 += object->weapon_trail_offset.x;
                                blade_matrix.m31 += object->weapon_trail_offset.y;
                                blade_matrix.m32 += object->weapon_trail_offset.z;
                            }
                            NUMTX *matrix = models[part] == hilt ? &hilt_matrix : &blade_matrix;
                            Draw3DObjectMtx(NULL, models[part], matrix);
                            if (reflection) {
                                i32 model = reflected_models[part];
                                if (model == -1 || !WORLD->lev_objs[model].active) {
                                    model = models[part];
                                }
                                NUMTX reflected;
                                if (MatrixReflection(matrix, object->field_0x1087, object->field_0x1020,
                                                     WORLD->current_level->unknown_0cc, &reflected)) {
                                    NuRndrStartReflectionRender(0);
                                    Draw3DObjectMtx(NULL, model, &reflected);
                                    NuRndrEndReflectionRender();
                                }
                            }
                        }
                    }
                    if (side || object->id != id_DARTHMAUL || object->apiobj.field_0x27c == -1 ||
                        (Cheat_IsOn(25) != 1 && (object->apiobj.field_0x27c == -1 || !Player_HasPurpleForce(object)))) {
                        break;
                    }
                    memcpy(&blade_matrix, saved_matrix, sizeof(blade_matrix));
                    NUVEC reverse = {1.0f, -1.0f, 1.0f};
                    NuMtxPreScale(&blade_matrix, &reverse);
                }
            }
        }
        if (sabre && object->id != id_GRIEVOUS) {
            return;
        }
    }
}

// The catapult's boulder stays hidden after it has been launched (quick shoot context with the boulder flag set and no
// shot pending) and flickers back in as the context timer runs out.
static bool CatapultBoulderHidden(GameObject_s *object) {
    return object->field_0x7a5 == 0x0a && (object->context_flags & 0x40) != 0 &&
           static_cast<i8>(object->quick_shoot_bolt_id) == -1 &&
           !(object->context_animation_timer < 0.5f && PickupFlickerFrame % PickUpFlickerFrames < PickUpFlickerTest);
}

static void DrawParaphernalia(GameObject_s *object) {
    if (draw_para == 0)
        return;
    // Keep the effect matrices alive throughout the rendering callbacks.
    NUMTX matrix, reflected, special_reflected;
    NUMTX communicate_matrix, communicate_reflected;
    NUMTX thrust_matrix, thrust_reflected;
    NUMTX placement_matrix, placement_reflected;
    NUMTX removal_matrix, removal_reflected;
    NUMTX shield_matrix, shield_reflected;
    NUMTX hand_matrix, hand_reflected;
    NUMTX attachment_matrices[16];
    // Function-scope temporaries: the original keeps these in their own stack slots instead of sharing them with
    // the per-block scaling vectors.
    NUVEC position;
    NUANGVEC rotation;
    NUVEC effect_vector;
    GameObject_s *carried = object->field_0xcc0;
    if (carried != NULL && object->field_0x7a5 != 0x3b &&
        (object->apiobj.character_data->game_character->flags_098[0] & 0x40) == 0) {
        carried->field_0x1088 = object->field_0x1088;
        carried->field_0x1087 = object->field_0x1087;
        carried->field_0x1020 = object->field_0x1020;
        i32 locator = object->apiobj.character_data->game_character->ride_locator;
        if (!(locator != -1 && object->apiobj.character_model->points_of_interest[locator] != NULL)) {
            // The original fallback does not initialize its temporary Z component.
            // Zero gives this otherwise undefined path a deterministic position.
            position.x = 0.0f;
            position.y = object->apiobj.field_0x1e0;
            position.z = 0.0f;
            NuVecMtxRotate(&position, &position, &object->apiobj.field_0xb8);
            NuVecAdd(&position, &position, &object->apiobj.collision_position);
            matrix = object->apiobj.field_0xb8;
            matrix.m30 = position.x;
            matrix.m31 = position.y;
            matrix.m32 = position.z;
        } else {
            matrix = object->joint_matrices[locator];
        }
        NUMTX *reflection = NULL;
        if (carried->field_0x1087 && carried->field_0x1020 != 2000000.0f &&
            (!(static_cast<u32>(static_cast<u8>(WORLD->current_level->reflection_range)) <=
               object->ai_update_distance)) &&
            MatrixReflection(&matrix, carried->field_0x1087, carried->field_0x1020, WORLD->current_level->unknown_0cc,
                             &reflected))
            reflection = &reflected;
        u32 layers = carried->id == id_ANAKINJEDISCARRED
                         ? carried->apiobj.character_data->game_character->layer_mask_special
                         : carried->apiobj.character_data->game_character->layer_mask_medium;
        layers = AdjustLayerBits(layers, carried);
        if (GameDrawCharacterModel(carried->apiobj.character_model, &carried->apiobj.anim_packet, &matrix, NULL,
                                   reflection, attachment_matrices, NULL, layers)) {
            if (carried->field_0x108e)
                DrawObjectOnCharacter(WORLD, carried, carried->field_0x108e + 0xf9, NULL,
                                      carried->apiobj.character_data->game_character->helmet_locator, -1,
                                      attachment_matrices, carried->field_0x1088, layers, NULL, NULL, 1.0f, 1.0f);
            if (Cheat_IsOn(2))
                DrawObjectOnCharacter(WORLD, carried, 0xe7, NULL,
                                      carried->apiobj.character_data->game_character->head_locator, -1,
                                      attachment_matrices, carried->field_0x1088, layers, NULL, NULL, 1.0f, 1.0f);
            DrawCharacterAttachments(carried, attachment_matrices);
            if (carried->id == id_WEIRDO1 || carried->id == id_WEIRDO2)
                Customiser_DrawAccessories(CharacterCustomiser, carried, attachment_matrices);
        }
    } else {
        if (object->holding_victim && object->field_0x780 != NULL) {
            GameObject_s *passenger = static_cast<GameObject_s *>(object->field_0x780);
            i32 joint = object->apiobj.character_data->game_character->weapon_joints[0];
            if (joint != -1 && object->apiobj.character_model->points_of_interest[joint] != NULL) {
                matrix = object->joint_matrices[joint];
            } else {
                rotation.x = -0x4000;
                rotation.y = object->apiobj.field_0x276;
                rotation.z = 0;
                NuMtxSetRotationXYVU0(&matrix, &rotation);
                matrix.m30 = object->apiobj.position.x +
                             NuTrigTable[object->apiobj.field_0x276 / 2] * object->apiobj.field_0x1dc * 1.75f;
                matrix.m31 = object->apiobj.collision_min.y +
                             (object->apiobj.collision_max.y - object->apiobj.collision_min.y) * 0.6f;
                matrix.m32 = object->apiobj.position.z +
                             NU_COS_LUT(object->apiobj.field_0x276) * object->apiobj.field_0x1dc * 1.75f;
            }
            GameDrawCharacterModel(passenger->apiobj.character_model, &passenger->apiobj.anim_packet, &matrix, NULL,
                                   NULL, NULL, NULL,
                                   passenger->apiobj.character_data->game_character->layer_mask_medium);
        }
    }
    GAMECHARACTERDATA_s *config = object->apiobj.character_data->game_character;
    if ((config->flags_094[0] & 1) != 0) {
        if (BonusArea && VehicleArea) {
            CharMiniKit_Draw(object->id, &object->apiobj.field_0xb8, object->field_0x1087, object->field_0x1020,
                             WORLD->current_level->unknown_0cc);
        }
    } else {
        if (object->apiobj.character_data->has_scene_element) {
            matrix = config->thingy_locator != -1 &&
                             object->apiobj.character_model->points_of_interest[config->thingy_locator] != NULL &&
                             object->apiobj.model_draw_result
                         ? object->joint_matrices[config->thingy_locator]
                         : object->apiobj.field_0xb8;
            reflected = object->apiobj.field_0x138;
            CharScene_Draw(WORLD, object->id, &matrix, object->field_0x1088 ? &reflected : NULL);
        } else if (object->id == id_CATAPULT && !CatapultBoulderHidden(object)) {
            dco_prerotatez = 0xc000;
            DrawObjectOnCharacter(WORLD, object, 0xf0, NULL,
                                  object->apiobj.character_data->game_character->weapon_shoot_joints[0], -1,
                                  object->joint_matrices, 0, object->field_0x1054, NULL, NULL, 1.0f, 1.0f);
        }
    }
    NUMTX *joints = object->joint_matrices;
    config = object->apiobj.character_data->game_character;
    if (config->uses_weapon_action == 1 && AnimPlaying(&object->apiobj.anim_packet, 0x60, 1, 1)) {
        DrawObjectOnCharacter(WORLD, object, 9, NULL, object->apiobj.character_data->game_character->weapon_joints[0],
                              -1, joints, object->field_0x1088, object->field_0x1054, NULL, NULL, 1.0f, 1.0f);
    } else if (object->weapon_scale > 0.0f) {
        DrawWeapons(object, object->field_0x1088, object->weapon_scale);
        if (object->timer_d50 > 0.0f) {
            dco_locatorposonly = 1;
            DrawObjectOnCharacter(WORLD, object, 0x35, NULL,
                                  object->apiobj.character_data->game_character->weapon_shoot_joints[0], -1, joints,
                                  object->field_0x1088, object->field_0x1054, NULL, NULL, 1.0f, 1.0f);
        }
    } else {
        f32 scale = 0.0f;
        f32 *weapon_time = NULL;
        if (object->apiobj.character_data->game_character->uses_weapon_action == 9) {
            if ((weapon_time = AnimPlaying(&object->apiobj.anim_packet, 0x5e, 1, 0)) != NULL) {
                f32 frame = *weapon_time;
                if (frame >= 18.0f && frame <= 65.0f) {
                    if (frame <= 27.0f)
                        scale = (frame - 18.0f) / 9.0f;
                    else if (frame < 55.0f)
                        scale = 1.0f;
                    else
                        scale = 1.0f - (frame - 55.0f) / 10.0f;
                }
            }
        }
        DrawWeapons(object, object->field_0x1088, scale);
    }
    if (object->field_0xd24 > 0.0f || object->timer_d28 > 0.0f) {
        ResetShadowMapRendering();
        GAMECHARACTERDATA_s *shield_config = object->apiobj.character_data->game_character;
        const u8 render_reflection = object->field_0x1088;
        const i32 locator = shield_config->shield_locator;
        f32 scale;
        if (object->field_0xe37 != 0 || (shield_config->field_0xf5 == 0) || !(object->timer_d28 > 0.0f))
            scale = object->field_0xd24;
        else
            scale = (GameTimer.update_count & 3) < 2 ? 1.0f : 0.0f;
        if (!(scale <= 0.0f)) {
            NUVEC scaling = {scale, scale, scale};
            NuMtxSetScale(&shield_matrix, &scaling);
            if (locator != -1 && object->apiobj.character_model->points_of_interest[locator] != NULL)
                NuMtxTranslate(&shield_matrix, reinterpret_cast<NUVEC *>(&joints[locator].m30));
            else
                NuMtxTranslate(&shield_matrix, &object->apiobj.collision_position);
            Draw3DObjectMtx(NULL, 0x6f + (object->timer_d28 > 0.0f), &shield_matrix);
            if (render_reflection && MatrixReflection(&shield_matrix, object->field_0x1087, object->field_0x1020,
                                                      WORLD->current_level->unknown_0cc, &shield_reflected)) {
                NuRndrStartReflectionRender(0);
                Draw3DObjectMtx(NULL, 0x92 + (object->timer_d28 > 0.0f), &shield_reflected);
                NuRndrEndReflectionRender();
            }
        }
        EnableShadowMapRendering(0);
    }
    if (object->communicate_blend > 0.0f) {
        const u8 render_reflection = object->field_0x1088;
        GAMECHARACTERDATA_s *communicate_config = object->apiobj.character_data->game_character;
        const i32 locator = communicate_config->thingy_locator;
        if (locator != -1 && object->apiobj.character_model->points_of_interest[locator] != NULL) {
            i32 model_id;
            if (object->apiobj.character_data->model_flags & 0x40) {
                f32 scale = object->communicate_blend * object->apiobj.field_0xa8;
                NUVEC scaling = {scale, scale, scale};
                NuMtxSetScale(&communicate_matrix, &scaling);
                NuMtxRotateY(&communicate_matrix, static_cast<u16>(object->apiobj.field_0x276 + 0x8000));
                communicate_matrix.m31 = joints[locator].m31;
                communicate_matrix.m30 = joints[locator].m30;
                communicate_matrix.m32 = joints[locator].m32;
                if (object->apiobj.field_0x27f == 9 && object->apiobj.water_height > communicate_matrix.m31)
                    communicate_matrix.m31 = object->apiobj.water_height;
                model_id = 0x19;
            } else {
                model_id = (communicate_config->flags_094[0] >> 7) ? 0x0e : -1;
                communicate_matrix = joints[locator];
                if (object->communicate_blend != 1.0f) {
                    effect_vector.x = effect_vector.y = effect_vector.z = object->communicate_blend;
                    NuMtxPreScale(&communicate_matrix, &effect_vector);
                }
            }
            if (model_id != -1 && WORLD->lev_objs[model_id].active) {
                NuSpecialDrawAt(&WORLD->lev_objs[model_id].special, &communicate_matrix);
                i32 reflection_id = LevelObject_GetReflection(model_id);
                if (reflection_id != -1 && (WORLD->lev_objs[reflection_id].active != 0) && (render_reflection != 0) &&
                    (MatrixReflection(&communicate_matrix, object->field_0x1087, object->field_0x1020,
                                      WORLD->current_level->unknown_0cc, &communicate_reflected) != 0)) {
                    NuRndrStartReflectionRender(0);
                    NuSpecialDrawAt(&WORLD->lev_objs[reflection_id].special, &communicate_reflected);
                    NuRndrEndReflectionRender();
                }
            }
        }
    }
    if (object->field_0x7a5 == 0x22) {
        if ((WORLD->area != NULL && WORLD->area == HUB_ADATA) || WORLD->current_level == BLOCKADERUNNERB_LDATA ||
            WORLD->current_level == DOOKUC_LDATA) {
            effect_vector.x = object->apiobj.collision_position.x;
            effect_vector.y = object->character_bottom * object->apiobj.field_0xa8 + object->apiobj.position.y +
                              (object->character_top - object->character_bottom) * 0.5f * object->apiobj.field_0xa8;
            effect_vector.z = object->apiobj.collision_position.z;
            f32 radius = NuFmax(object->apiobj.field_0x1dc, object->apiobj.field_0x1e0) * 1.75f;
            f32 alpha;
            if (object->field_0x768 < 0.2f) {
                alpha = object->field_0x768 / 0.2f;
            } else if (object->context_animation_timer < 0.2f) {
                alpha = object->context_animation_timer / 0.2f;
            } else {
                alpha = 1.0f;
            }
            DrawForceGlowSprite(&effect_vector, radius, 0xdf, alpha, object);
        }
    } else if (object->force_glow_timer > 0.0f && object->field_0xd8c > 0.0f &&
               WORLD->lev_objs[object->field_0xe1e].active != 0 &&
               (object->apiobj.character_data->game_character->flags_090 & 0x400) == 0) {
        DrawForceGlowSprite(&object->force_glow_position, object->field_0xd8c, object->field_0xe1e,
                            object->force_glow_timer / FORCEGLOWTIME, object);
    }
    if (Cheat_IsOn(2) == 1)
        DrawObjectOnCharacter(WORLD, object, 0xe7, NULL, object->apiobj.character_data->game_character->head_locator,
                              -1, joints, object->field_0x1088, object->field_0x1054, NULL, NULL, 1.0f, 1.0f);
    if (object->field_0x108e) {
        i32 locator;
        if ((object->id == id_CHEWBACCA || object->id == id_WOOKIEE) && object->field_0x108e != 5 &&
            object->field_0x108e != 6)
            locator = 9;
        else
            locator = object->apiobj.character_data->game_character->helmet_locator;
        DrawObjectOnCharacter(WORLD, object, object->field_0x108e + 0xf9, NULL, locator, -1, joints,
                              object->field_0x1088, object->field_0x1054, NULL, NULL, 1.0f, 1.0f);
    }
    if (object->apiobj.model_draw_result && object->apiobj.character_data->game_character->thrust_locators &&
        object->thrust_effect_scale > 0.0f) {
        const u8 render_reflection = object->field_0x1088;
        if (WORLD->lev_objs[0x77].active && WORLD->lev_objs[0x78].active) {
            i32 effect_index = 0;
            for (i32 locator = 0; locator < 16; ++locator) {
                if ((object->apiobj.character_data->game_character->thrust_locators & (1 << locator)) == 0 ||
                    object->apiobj.character_model->points_of_interest[locator] == NULL)
                    continue;
                NUVEC scaling;
                scaling.x =
                    object->thrust_effect_scale +
                    ((object->reserved_e27[effect_index++] / 255.0f - 0.5f) * 0.5f) * object->thrust_effect_scale;
                if (!(scaling.x <= 0.0f)) {
                    scaling.y = scaling.z = scaling.x;
                    thrust_matrix = joints[locator];
                    NuMtxPreScale(&thrust_matrix, &scaling);
                    Draw3DObjectMtx(NULL, 0x77, &thrust_matrix);
                    Draw3DObjectMtx(NULL, 0x78, &thrust_matrix);
                    if (render_reflection &&
                        MatrixReflection(&thrust_matrix, object->field_0x1087, object->field_0x1020,
                                         WORLD->current_level->unknown_0cc, &thrust_reflected)) {
                        i32 first = LevelObject_GetReflection(0x77);
                        if (!WORLD->lev_objs[first].active)
                            first = 0x77;
                        i32 second = LevelObject_GetReflection(0x78);
                        if (!WORLD->lev_objs[second].active)
                            second = 0x77;
                        NuRndrStartReflectionRender(0);
                        Draw3DObjectMtx(NULL, first, &thrust_matrix);
                        Draw3DObjectMtx(NULL, second, &thrust_matrix);
                        NuRndrEndReflectionRender();
                    }
                }
            }
        }
    }
    if (object->field_0x7a5 == 0x2d)
        GizDrawBuildItPiece(object, object->field_0x1088);
    if (object->field_0x7a5 == 0x48) {
        if (object->apiobj.character_model->model_data_b[object->context_animation] != NULL &&
            object->field_0x7a3 == 0) {
            const u8 render_reflection = object->field_0x1088;
            const i32 locator = object->apiobj.character_data->game_character->place_locator;
            f32 *placement_time;
            if (WORLD->lev_objs[0xec].active && locator != -1) {
                if (object->apiobj.character_model->points_of_interest[locator] != NULL) {
                    if ((placement_time = AnimPlaying(&object->apiobj.anim_packet, object->context_animation, 1, 0)) !=
                        NULL) {
                        f32 animation_end =
                            NuAnimEndFrame(object->apiobj.character_model->model_data_b[object->context_animation]);
                        f32 start = AnimListFrame(object->apiobj.character_model, object->context_animation, 0);
                        if (!(start >= animation_end)) {
                            if (start < 1.0f)
                                start = 1.0f;
                            if (!(start > *placement_time)) {
                                f32 finish =
                                    AnimListFrame(object->apiobj.character_model, object->context_animation, 1);
                                if (!(start >= finish)) {
                                    f32 scale = 1.0f;
                                    if (!(animation_end < finish))
                                        animation_end = finish;
                                    if (animation_end > *placement_time)
                                        scale = (*placement_time - start) / (animation_end - start);
                                    NUVEC scaling = {scale, scale, scale};
                                    placement_matrix = joints[locator];
                                    NuMtxPreRotateY(&placement_matrix, object->context_y_rotation);
                                    NuMtxPreScale(&placement_matrix, &scaling);
                                    NuSpecialDrawAt(&WORLD->lev_objs[0xec].special, &placement_matrix);
                                    if (WORLD->lev_objs[0xed].active != 0)
                                        NuSpecialDrawAt(&WORLD->lev_objs[0xed].special, &placement_matrix);
                                    if (render_reflection &&
                                        MatrixReflection(&placement_matrix, object->field_0x1087, object->field_0x1020,
                                                         WORLD->current_level->unknown_0cc, &placement_reflected)) {
                                        NuSpecialDrawAt(&WORLD->lev_objs[0xec].special, &placement_reflected);
                                        if (WORLD->lev_objs[0xed].active)
                                            NuSpecialDrawAt(&WORLD->lev_objs[0xed].special, &placement_matrix);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        if (object->field_0x7a5 == 0x49) {
            if (object->apiobj.character_model->model_data_b[object->context_animation] != NULL &&
                object->field_0x7a3 != 0) {
                const u8 render_reflection = object->field_0x1088;
                const i32 locator = object->apiobj.character_data->game_character->place_locator;
                f32 *placement_time;
                if (WORLD->lev_objs[0xec].active && locator != -1 &&
                    object->apiobj.character_model->points_of_interest[locator] != NULL &&
                    (placement_time = AnimPlaying(&object->apiobj.anim_packet, object->context_animation, 1, 0)) !=
                        NULL) {
                    f32 animation_end =
                        NuAnimEndFrame(object->apiobj.character_model->model_data_b[object->context_animation]);
                    f32 start = AnimListFrame(object->apiobj.character_model, object->context_animation, 0);
                    if (!(start >= animation_end)) {
                        if (start < 1.0f)
                            start = 1.0f;
                        if (!(start > *placement_time)) {
                            f32 finish = AnimListFrame(object->apiobj.character_model, object->context_animation, 1);
                            if (!(start >= finish)) {
                                f32 scale = 1.0f;
                                f32 last = AnimListFrame(object->apiobj.character_model, object->context_animation, 2);
                                if (last < finish)
                                    last = finish;
                                f32 decay_start = animation_end >= finish ? finish : animation_end;
                                f32 decay_end = animation_end < last ? animation_end : last;
                                bool show = true;
                                if (!(decay_start >= *placement_time)) {
                                    if (decay_end > *placement_time && decay_end > decay_start)
                                        scale = 1.0f - (*placement_time - decay_start) / (decay_end - decay_start);
                                    else
                                        show = false;
                                }
                                if (show) {
                                    NUVEC scaling = {scale, scale, scale};
                                    removal_matrix = joints[locator];
                                    NuMtxPreRotateY(&removal_matrix, object->context_y_rotation);
                                    NuMtxPreScale(&removal_matrix, &scaling);
                                    NuSpecialDrawAt(&WORLD->lev_objs[0xec].special, &removal_matrix);
                                    if (WORLD->lev_objs[0xed].active)
                                        NuSpecialDrawAt(&WORLD->lev_objs[0xed].special, &removal_matrix);
                                    if (render_reflection &&
                                        MatrixReflection(&removal_matrix, object->field_0x1087, object->field_0x1020,
                                                         WORLD->current_level->unknown_0cc, &removal_reflected)) {
                                        NuSpecialDrawAt(&WORLD->lev_objs[0xec].special, &removal_reflected);
                                        if (WORLD->lev_objs[0xed].active)
                                            NuSpecialDrawAt(&WORLD->lev_objs[0xed].special, &removal_matrix);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (object->field_0xe22 & 0x40) {
        dco_prerotatez = 0x4000;
        const u32 layers = object->field_0x1054;
        const i32 render_reflection = object->field_0x1088;
        const i32 locator = object->apiobj.character_data->game_character->throw_locator;
        const i32 model_id = Batarang_GetObjectFromCharID(object->id);
        DrawObjectOnCharacter(WORLD, object, model_id, NULL, locator, -1, joints, render_reflection, layers, NULL, NULL,
                              1.0f, 1.0f);
    }
    if (object->field_0x7a5 == 0x46)
        Grapple_DrawLine(object);
    if ((object->field_0xe22 & 0x80) || object->field_0x7a5 == 0x58)
        SuperCarry_DrawObject(object);
    DrawCharacterAttachments(object, joints);
    if (object->field_0x7a5 == 0x5d) {
        const u8 render_reflection = object->field_0x1088;
        if (WORLD->lev_objs[0xf7].active) {
            const i32 locator = object->apiobj.character_data->game_character->hand_locators[0];
            if ((locator != -1) && object->apiobj.character_model->points_of_interest[locator] != NULL) {
                NuMtxSetTranslation(&hand_matrix, reinterpret_cast<NUVEC *>(&joints[locator].m30));
                Draw3DObjectMtx(NULL, 0xf7, &hand_matrix);
                if (render_reflection && MatrixReflection(&hand_matrix, object->field_0x1087, object->field_0x1020,
                                                          WORLD->current_level->unknown_0cc, &hand_reflected)) {
                    NuRndrStartReflectionRender(0);
                    Draw3DObjectMtx(NULL, 0xf7, &hand_reflected);
                    NuRndrEndReflectionRender();
                }
            }
        }
    }
    if ((object->torpedo != NULL) && object->torpedo->count != 0)
        DrawTorpedos(object);
    config = object->apiobj.character_data->game_character;
    if (config->uses_weapon_action == 0) {
        Customiser_DrawAccessories(CharacterCustomiser, object, NULL);
        config = object->apiobj.character_data->game_character;
    }
    if (((config->flags_090 & 0x01000000) != 0) && object->force_glow_timer > 0.0f && object->field_0xd8c > 0.0f)
        Transform_DrawTarget(&object->force_glow_position,
                             (1.4f + 0.20000004768371582f * object->force_glow_timer) * object->field_0xd8c,
                             0.4f + 0.6f * object->force_glow_timer);
    config = object->apiobj.character_data->game_character;
    f32 *special_time = NULL;
    if (config->uses_weapon_action == 1) {
        i32 locator = config->thingy_locator;
        if (locator == -1 || object->apiobj.character_model->points_of_interest[locator] == NULL ||
            (special_time = AnimPlaying(&object->apiobj.anim_packet, 0x6b, 1, 1)) == NULL)
            return;
        f32 frame = *special_time;
        if ((frame >= 70.0f && frame <= 210.0f) || (frame >= 310.0f && frame <= 433.0f)) {
            matrix = joints[locator];
            NuMtxPreRotateZ(&matrix, -0x4000);
            NuSpecialDrawAt(&WORLD->lev_objs[0x0a].special, &matrix);
            if (object->field_0x1088 && MatrixReflection(&matrix, object->field_0x1087, object->field_0x1020,
                                                         WORLD->current_level->unknown_0cc, &special_reflected))
                NuSpecialDrawAt(&WORLD->lev_objs[0x0a].special, &special_reflected);
        } else {
            f32 distance = 1.0f;
            i32 chosen = -1;
            for (u32 i = 10; i < 18; ++i) {
                if (NuSpecialExistsFn(&LevHSpecial[i])) {
                    f32 next =
                        NuVecDistSqr(&object->apiobj.collision_position, NuSpecialGetDrawPos(&LevHSpecial[i]), NULL);
                    if (next < distance) {
                        distance = next;
                        chosen = i;
                    }
                }
            }
            if (chosen != -1)
                NuSpecialDrawAt(&WORLD->lev_objs[0x0a].special, NuSpecialGetDrawMtx(&LevHSpecial[chosen]));
        }
    } else if (object->id == id_TWOFACE && (special_time = AnimPlaying(&object->apiobj.anim_packet, 1, 0, 0)) != NULL) {
        f32 start = AnimListFrame(object->apiobj.character_model, 1, 0);
        if (start >= 1.0f) {
            f32 finish = AnimListFrame(object->apiobj.character_model, 1, 1);
            f32 frame = *special_time;
            if (!(finish < start) && frame < finish && frame > start) {
                f32 fraction = (frame - start) / (finish - start);
                f32 scale;
                if (fraction < 0.1f)
                    scale = fraction / 0.1f;
                else if (fraction < 0.9f)
                    scale = 1.0f;
                else
                    scale = 1.0f - (fraction - 0.9f) / 0.1f;
                NUVEC scaling = {scale, scale, scale};
                NuMtxSetScale(&matrix, &scaling);
                NuMtxRotateX(&matrix, static_cast<u16>(static_cast<i32>(-65536.0f * fraction)));
                NuMtxRotateY(&matrix, object->apiobj.field_0x276);
                NuMtxTranslate(&matrix, reinterpret_cast<NUVEC *>(&joints[0].m30));
                matrix.m31 += 0.2f * NuTrigTable[(static_cast<i32>(fraction * 32768.0f) >> 1) & 0x7fff];
                DrawObjectOnCharacter(WORLD, object, 0xf9, NULL, 0, -1, &matrix, object->field_0x1088,
                                      object->field_0x1054, NULL, NULL, 1.0f, 1.0f);
            }
        }
    }
}

void DrawGameObjectsDraw(i32) {
    extern f32 FORCEGLOWTIME;
    EnableShadowMapRendering(0);

    GameObject_s *object = Obj;
    for (i32 index = 0; index < HIGHGAMEOBJECT; ++index, ++object) {

        if ((object->apiobj.field_0x1f4 & 0x800) != 0) {
            if (object->field_0xcc0 != NULL && object->field_0x7a5 == 0x3b) {
                object->apiobj.model_draw_result = object->field_0xcc0->apiobj.model_draw_result;
            }
            continue;
        }

        CHARACTERMODEL_s *model = object->apiobj.character_model;
        NUMTX *tertiary_matrix = object->field_0x1088 != 0 ? &object->apiobj.field_0x138 : NULL;
        NUMTX *secondary_matrix = object->has_shadow_matrix ? &object->apiobj.field_0xf8 : NULL;
        const u8 drawn = static_cast<u8>(GameDrawCharacterModel(model, &object->apiobj.anim_packet,
                                                                &object->apiobj.field_0xb8, secondary_matrix,
                                                                tertiary_matrix, &object->field_0x7f4, object,
                                                                object->field_0x1054));

        object->apiobj.model_draw_result = static_cast<u8>(drawn);
        object->locators_updated = drawcharactermodel_locatorsupdated;

        if (drawn != 0) {
            DrawParaphernalia(object);
        } else if ((object->force_highlighted || object->character_context == 8) && object->force_glow_timer > 0.0f &&
                   object->field_0xd8c > 0.0f && WORLD->lev_objs[object->field_0xe1e].active != 0 &&
                   (object->apiobj.character_data->game_character->flags_090 & 0x400) == 0) {
            DrawForceGlowSprite(&object->force_glow_position, object->field_0xd8c, object->field_0xe1e,
                                object->force_glow_timer / FORCEGLOWTIME, object);
        }

        if (object->snake_body != NULL) {
            DrawSnakeBody(object);
        }

        object->apiobj.field_0x288 = 1;
        if (object->apiobj.model_draw_result != 0) {
            object->has_been_drawn = 1;
        }

        if (Paused == 0 && object->apiobj.character_data->draw_fn != NULL) {
            object->apiobj.character_data->draw_fn(object);
        }
    }

    ResetShadowMapRendering();
}

void DrawGameObjects() {
    const f32 saved_far_clip = global_camera.unknown_64;
    const f32 object_far_clip = VehicleArea != 0 ? 50.0f : 20.0f;
    if (!(global_camera.unknown_64 < object_far_clip)) {
        global_camera.unknown_64 = object_far_clip;
    }

    NuCameraSet(&global_camera);
    DrawGameObjectsDraw(0);

    global_camera.unknown_64 = saved_far_clip;
    NuCameraSet(&global_camera);
}

