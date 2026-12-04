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
char *ASCII_DOWN = const_cast<char *>("\xc2\xa3");
char *txt_UNKNOWN = const_cast<char *>("?");
u8 PlayerRGB[2][3] = {{0, 127, 255}, {0, 255, 0}};

// ------------------------------------------------------------------------
// Frame rate & timestep
// ------------------------------------------------------------------------
extern "C" {
    i32 g_signedinUser = -1;
}
f32 nusound_fade_start = 2.0f;
f32 nusound_fade_end = 15.0f;
USING_EXTRA_ACTIONS_FN UsingExtraActionsFn = NULL;

// ------------------------------------------------------------------------
// Super buffer / memory arena
// ------------------------------------------------------------------------
i32 SUPERBUFFERSIZE = 0x2EB8EEB;

// ------------------------------------------------------------------------
// Title & display strings
// ------------------------------------------------------------------------
char *iconname = "lego.ico";
char unicodename[64] = "LEGO Star Wars Saga";

// ------------------------------------------------------------------------
// Character customiser
// ------------------------------------------------------------------------
f32 catwoman_stun_time = 2.0f;

// ------------------------------------------------------------------------
// Completion & bonus points
// ------------------------------------------------------------------------

// Gameplay panel layout and animation state.  The non-zero constants are the
// original panel coordinates; the animation values are reset by Panel_Clear.
f32 STATSPOSY = 0.745f;
f32 STATSPOS2Y = 1.255f;
f32 PANEL_HEARTY = -0.045f;
f32 PANEL_HITPOINTSX = 0.65f;
f32 COINTOTAL_SCOREDY = -0.005f;
f32 COINTOTAL_COINDX = 0.05f;
f32 COINTOTAL_COINSIZE = 0.5f;
f32 COINTOTAL_SCORESIZE = 0.5f;
f32 PANEL_COINADJUSTDY = -0.006f;
f32 PANEL_SCORESCALE = 0.375f;
f32 PANEL_COINSCALE_END = 0.35f;
f32 PANEL_SCOREX = 0.61f;
f32 PANEL_COINSCALE_START = 1.0f;
f32 PANEL_COINY = 0.045f;
f32 PANEL_COINX = 0.65f;
i32 cointotal_i_obj[2] = {187, 187};

// ------------------------------------------------------------------------
// Audio & music
// ------------------------------------------------------------------------
spacelevel_action_config_s Actions_DogFightA = {
    0.0f, 1.0f, 2, 10.0f, 0.0f, 7.5f, 1, 7.5f, 7.5f, 3, 0.0f, 0,
};
EXPLOSION Explosion[8] = {};
i32 i_explosion = 0;

// ------------------------------------------------------------------------
// Camera
// ------------------------------------------------------------------------
char *partdebris_name[64] = {
    "TRAINING_P",   "PART_MOUSE", "PART_BLACK_3", "DRAG_PART_1", "SMALL_PART_2", "RAT_PART",
    "BOULDER_PART", "POPCORN",    "PART_THROW",   "ENG_POP",     "DOOKU_PART",   "MAUL_P_1",
    "MAUL_P_2",     "MAUL_P_3",   "SPEAR_HIT",    "RED_BRICK",   "POD_ROCK",
};

// ------------------------------------------------------------------------
// Render / compatibility options
// ------------------------------------------------------------------------
u8 g_forceSysMemVbs = 0;
i32 LEGOCAMMODE_DOORCUT = -1;
i32 LEGOCAMMODE_OBSTACLE = -1;

// ------------------------------------------------------------------------
// Gameplay timers & area state
// ------------------------------------------------------------------------
DETONATOR_s Detonator[10] = {};

// ------------------------------------------------------------------------
// Bonus / arcade / challenge mode
// ------------------------------------------------------------------------
i32 BonusWinner = -1;

// ------------------------------------------------------------------------
// Player & character objects
// ------------------------------------------------------------------------
i32 CHARSHADOWS_ON = 1;
TERRAIN_LAYER_s TerLayer[17] = {
    {1.0f, 0, -1, 0}, {2.0f, 0, -1, 0}, {2.0f, 0, -1, 0}, {1.0f, 1, -1, 0}, {1.0f, 0, -1, 0}, {1.0f, 0x20, -1, 0},
    {1.0f, 1, -1, 0}, {1.0f, 0, -1, 0}, {1.0f, 0, -1, 0}, {1.0f, 0, -1, 0}, {1.0f, 0, -1, 0}, {1.0f, 0, -1, 0},
    {1.0f, 0, -1, 0}, {1.0f, 0, -1, 0}, {1.0f, 0, -1, 0}, {1.0f, 0, -1, 0}, {1.0f, 0, -1, 0},
};
extern GameObject_s *CutDeadVehiclePlayer;
i32 wait_till_next_frame = 0;
GameObject_s **game_objects = NULL;
i32 LedgeTerrain_On = 0;
f32 PUNCHGAP = 0.3f;
f32 PUNCHCHARGAP = 0.6f;

// ------------------------------------------------------------------------
// Character preview / free-play model lists
// ------------------------------------------------------------------------
i32 CHARACTERBUFFERSIZE = 0x800000;
f32 COLLECTION_DEFAULTSCALE = 0.6f;
i16 tBATMANSUIT = 0;
i16 tSHADOWSUIT = 0;
i16 tGLIDESUIT = 0;
i16 tDEMOLITIONSUIT = 0;
i16 tSONARSUIT = 0;
i16 tROBINSUIT = 0;
i16 tWATERSUIT = 0;
i16 tTECHNOLOGYSUIT = 0;
i16 tMAGNETSUIT = 0;
i16 tATTRACTSUIT = 0;

// ------------------------------------------------------------------------
// Level object tables
// ------------------------------------------------------------------------
i32 KNOBS = -1;

i32 LEGOOBJ_ICON_WEIRDO = -1;
i32 LEGOOBJ_ICON_QUESTION = -1;
i32 LEGOOBJ_GRAPPLE_HOOK = -1;
i32 LEGOOBJ_FLOORTARGET = -1;

// ------------------------------------------------------------------------
// Level hack data & progress
// ------------------------------------------------------------------------
GameAnimSysProgress gameanimsysprogress = {0, 0, NULL};

// ------------------------------------------------------------------------
// Level streaming & loading
// ------------------------------------------------------------------------
i32 other_level = -1;
i32 other_level_override = -1;
// The original .data initialises BGLOAD to 1 (background loading enabled).
i32 BGLOAD = 1;

// ------------------------------------------------------------------------
// Level script arrays (Lev*)
// ------------------------------------------------------------------------
i32 LevSafePlatID[2] = {-1, -1};

// ------------------------------------------------------------------------
// Network / multiplayer (podrace, gunship, mines)
// ------------------------------------------------------------------------
i32 troopers_gdeb[4] = {-1, -1, -1, -1};
i16 id_STAP = -1;
// Unmangled globals from the original binary (C linkage). Initial values
// match the .data image of res/libTTapp.so.
extern "C" {
    float pod_animtime[2] = {1.0f, 1.0f};
}
float podanimendframe = 1.0f;
float pacemaker_alpha_table[0x8000] = {0};

// ------------------------------------------------------------------------
// Loading screen (LoadPerm) globals
// ------------------------------------------------------------------------
// Original .data @0x622ef0: PermDataLoaded starts at 1.
i32 PermDataLoaded = 1;

// --- LoadPermData working set ---
// Original bss objects carved out of the startup TU; sizes from nm -S.
LEVELOBJECT ObjTab[0x2ee] = {
    {4, 0, 0, "save_icon"},
    {1, 0, 0, "parallax"},
    {1, 0, 0, "legal"},
    {1, 0, 0, "status_01"},
    {1, 0, 0, "status_02"},
    {1, 0, 0, "status_03"},
    {1, 0, 0, "status_04"},
    {1, 0, 0, "status_05"},
    {1, 0, 0, "status_06"},
    {1, 0, 0, "rod"},
    {1, 0, 0, "phone"},
    {1, 0, 0, "slave1_level"},
    {0, 0, 0, "machinegun"},
    {0, 0, 0, "blaster"},
    {0, 0, 0, "walkie_talkie"},
    {0, 0, 0, "pistolgrey"},
    {0, 0, 0, "pistolchrome"},
    {0, 0, 0, "lightsabrehandle"},
    {0, 0, 0, "doublelightsabrehandle"},
    {0, 0, 0, "bentlightsabre"},
    {0, 0, 0, "gun"},
    {0, 0, 0, "bowcaster"},
    {0, 0, 0, "blaster_blue"},
    {0, 0, 0, "submachinegun"},
    {0, 0, 0, "poop"},
    {0, 0, 0, "peri"},
    {0, 0, 0, "spear"},
    {0, 0, 0, "spearblack"},
    {0, 0, 0, "storm_target"},
    {0, 0, 0, "bounty_target"},
    {0, 0, 0, "lever"},
    {0, 0, 0, "lever_base"},
    {0, 0, 0, "lever_nob1"},
    {0, 0, 0, "lever_nob2"},
    {0, 0, 0, "lever_nob3"},
    {0, 0, 0, "lever_nob4"},
    {0, 0, 0, "lever_nob5"},
    {0, 0, 0, "lever_nob6"},
    {0, 0, 0, "lever_nob7"},
    {0, 0, 0, "lever_nob8"},
    {0, 0, 0, "lever_nob9"},
    {0, 0, 0, "lever_glow"},
    {0, 0, 0, "lever_on"},
    {0, 0, 0, "lever_off"},
    {0, 0, 0, "hack_control"},
    {0, 0, 0, "hack_door1"},
    {0, 0, 0, "hack_door2"},
    {0, 0, 0, "winch_base"},
    {0, 0, 0, "winch_bracket"},
    {0, 0, 0, "winch"},
    {0, 0, 0, "batarang"},
    {0, 0, 0, "robinarang"},
    {0, 0, 0, "bullet"},
    {0, 1, 0, "pistolflash"},
    {0, 0, 0, "signal_base"},
    {0, 0, 0, "bat_signal_off"},
    {0, 0, 0, "bat_signal_on"},
    {0, 0, 0, "bat_signal_light"},
    {0, 0, 0, "robin_signal_off"},
    {0, 0, 0, "robin_signal_on"},
    {0, 0, 0, "robin_signal_light"},
    {0, 0, 0, "grapple_point"},
    {0, 0, 0, "grapple_point1"},
    {0, 0, 0, "tightrope_base1"},
    {0, 0, 0, "tightrope_base2"},
    {0, 0, 0, "metal_bit1"},
    {0, 0, 0, "metal_bit2"},
    {0, 0, 0, "metal_bit3"},
    {0, 0, 0, "metal_bit4"},
    {0, 0, 0, "metal_bit5"},
    {0, 0, 0, "metal_bit6"},
    {0, 0, 0, "metal_bit7"},
    {0, 0, 0, "attract_o_matic"},
    {0, 0, 0, "transform1a"},
    {0, 0, 0, "transform1b"},
    {0, 0, 0, "ledge_1"},
    {0, 0, 0, "ledge_2"},
    {0, 0, 0, "ledge_3"},
    {0, 0, 0, "ledge_4"},
    {0, 0, 0, "ledge_5"},
    {0, 0, 0, "ledge_6"},
    {0, 0, 0, "door_1_l"},
    {0, 0, 0, "door_1_r"},
    {0, 0, 0, "zipup_hook"},
    {0, 0, 0, "zipup_hook1"},
    {0, 0, 0, "zipup_target"},
    {0, 0, 0, "target"},
    {0, 0, 0, "Spinner_default_Base"},
    {0, 0, 0, "Spinner_default_Arm"},
    {0, 0, 0, "carrot"},
    {1, 0, 0, "basketball"},
    {0, 0, 1, "blasterbolt"},
    {0, 0, 1, "blasterboltglow"},
    {0, 0, 1, "blasterbolt_red"},
    {0, 0, 1, "blasterboltglow_red"},
    {0, 0, 1, "blasterbolt_green"},
    {0, 0, 1, "blasterboltglow_green"},
    {0, 0, 1, "blasterbolt_blue"},
    {0, 0, 1, "blasterboltglow_blue"},
    {0, 0, 1, "double_blasterBolt"},
    {0, 0, 1, "double_blasterBoltglow"},
    {0, 0, 1, "lightsabrered"},
    {0, 0, 1, "lightsabreglowred"},
    {0, 0, 1, "lightsabregreen"},
    {0, 0, 1, "lightsabreglowgreen"},
    {0, 0, 1, "lightsabreblue"},
    {0, 0, 1, "lightsabreglow"},
    {0, 0, 1, "lightsabrepurple"},
    {0, 0, 1, "lightsabreglowpurple"},
    {0, 0, 1, "doublelightsabrered"},
    {0, 0, 1, "doublelightsabreglow"},
    {3, 0, 1, "destroyershield"},
    {3, 0, 1, "destroyershield_red"},
    {5, 0, 1, "xwingbolt"},
    {5, 0, 1, "xwingboltglow"},
    {5, 0, 1, "laser_green"},
    {5, 0, 1, "laser_green_glow"},
    {0, 0, 1, "green_blob"},
    {0, 0, 1, "green_blob_glow"},
    {5, 0, 1, "xwing_thruster"},
    {5, 0, 1, "xwing_thruster_glow"},
    {5, 0, 1, "photontorpedo"},
    {5, 0, 1, "photontorpedoglow"},
    {5, 0, 1, "photontorpedoglow1"},
    {5, 0, 1, "jedi_starfighter_blasterBolt"},
    {5, 0, 1, "jedi_starfighter_blasterBoltglow"},
    {0, 0, 2, "blasterbolt_ref"},
    {0, 0, 2, "blasterboltglow_ref"},
    {0, 0, 2, "blasterbolt_red_ref"},
    {0, 0, 2, "blasterboltglow_red_ref"},
    {0, 0, 2, "blasterbolt_green_ref"},
    {0, 0, 2, "blasterboltglow_green_ref"},
    {0, 0, 2, "blasterbolt_blue_ref"},
    {0, 0, 2, "blasterboltglow_blue_ref"},
    {0, 0, 2, "double_blasterbolt_ref"},
    {0, 0, 2, "double_blasterboltGlow_ref"},
    {0, 0, 2, "lightsabrered_ref"},
    {0, 0, 2, "lightsabreglowred_ref"},
    {0, 0, 2, "lightsabregreen_ref"},
    {0, 0, 2, "lightsabreglowgreen_ref"},
    {0, 0, 2, "lightsabreblue_ref"},
    {0, 0, 2, "lightsabreglow_ref"},
    {0, 0, 2, "lightsabrepurple_ref"},
    {0, 0, 2, "lightsabreglowpurple_ref"},
    {0, 0, 2, "doublelightsabrered_ref"},
    {0, 0, 2, "doublelightsabreglow_ref"},
    {3, 0, 2, "destroyershield_ref"},
    {3, 0, 2, "destroyershield_red_ref"},
    {0, 0, 2, "xwingbolt_ref"},
    {0, 0, 2, "xwingboltglow_ref"},
    {0, 0, 2, "laser_green_ref"},
    {0, 0, 2, "laserglow_green_ref"},
    {0, 0, 2, "green_blob_ref"},
    {0, 0, 2, "green_blob_glow_ref"},
    {0, 0, 2, "xwing_thruster_ref"},
    {0, 0, 2, "xwing_thruster_glow_ref"},
    {0, 0, 2, "photontorpedo_ref"},
    {0, 0, 2, "photontorpedo_glow_ref"},
    {0, 0, 2, "photontorpedo_glow1_ref"},
    {5, 0, 2, "jedi_starfighter_blasterBolt_ref"},
    {5, 0, 2, "jedi_starfighter_blasterBoltglow_ref"},
    {3, 0, 0, "question_icon"},
    {3, 0, 0, "mouse_glow"},
    {3, 0, 0, "silhouette_icon"},
    {3, 0, 0, "silhouette_icon1"},
    {0, 0, 0, "icon_back_green"},
    {0, 0, 0, "icon_back_blue"},
    {0, 0, 0, "icon_back_neutral"},
    {0, 0, 0, "icon_back_gold"},
    {0, 0, 0, "coin_side1"},
    {0, 0, 0, "coin_side2"},
    {0, 0, 0, "coin_side3"},
    {0, 0, 0, "coin_side4"},
    {0, 0, 0, "coin_side5"},
    {0, 0, 0, "coin_side6"},
    {0, 0, 0, "coin_side7"},
    {0, 0, 0, "coin_side8"},
    {0, 0, 0, "coin_side9"},
    {0, 0, 0, "coin_side10"},
    {0, 0, 0, "silver_pan_coin1"},
    {0, 0, 0, "silver_pan_coin2"},
    {0, 0, 0, "silver_pan_coin3"},
    {0, 0, 0, "silver_pan_coin4"},
    {0, 0, 0, "silver_coin1"},
    {0, 0, 0, "silver_coin2"},
    {0, 0, 0, "silver_coin3"},
    {0, 0, 0, "silver_coin4"},
    {0, 0, 0, "gold_pan_coin1"},
    {0, 0, 0, "gold_pan_coin2"},
    {0, 0, 0, "gold_pan_coin3"},
    {0, 0, 0, "gold_pan_coin4"},
    {0, 0, 0, "gold_coin1"},
    {0, 0, 0, "gold_coin2"},
    {0, 0, 0, "gold_coin3"},
    {0, 0, 0, "gold_coin4"},
    {0, 0, 0, "blue_pan_coin1"},
    {0, 0, 0, "blue_pan_coin2"},
    {0, 0, 0, "blue_pan_coin3"},
    {0, 0, 0, "blue_pan_coin4"},
    {0, 0, 0, "blue_coin1"},
    {0, 0, 0, "blue_coin2"},
    {0, 0, 0, "blue_coin3"},
    {0, 0, 0, "blue_coin4"},
    {0, 0, 0, "heart"},
    {0, 0, 0, "flat_heart"},
    {0, 0, 0, "silver_heart"},
    {0, 0, 0, "mini_kit_pickup"},
    {0, 0, 0, "char_pickup"},
    {0, 0, 0, "plop"},
    {0, 0, 0, "power_up_glow"},
    {0, 0, 0, "red_brick"},
    {0, 0, 0, "gold_brick"},
    {0, 0, 0, "info"},
    {0, 0, 0, "purple_coin1"},
    {0, 0, 0, "purple_coin2"},
    {0, 0, 0, "purple_coin3"},
    {0, 0, 0, "purple_coin4"},
    {0, 0, 0, "purple_pan_coin1"},
    {0, 0, 0, "purple_pan_coin2"},
    {0, 0, 0, "purple_pan_coin3"},
    {0, 0, 0, "purple_pan_coin4"},
    {0, 0, 0, "ripple_green"},
    {0, 0, 0, "ripple_green1"},
    {0, 0, 0, "ripple_red"},
    {0, 0, 0, "ripple_red1"},
    {0, 0, 0, "ripple_blue"},
    {0, 0, 0, "ripple_blue1"},
    {0, 0, 0, "ripple_purple"},
    {0, 0, 0, "ripple_purple1"},
    {0, 0, 0, "zip_ring"},
    {0, 0, 0, "crate"},
    {0, 0, 0, "moustache"},
    {0, 0, 0, "jango_rocket"},
    {0, 0, 0, "thermal"},
    {0, 0, 0, "thermal_red_off"},
    {0, 0, 0, "thermal_red_on"},
    {0, 0, 0, "bomb_main"},
    {0, 0, 0, "bomb_off"},
    {0, 0, 0, "bomb_red_off"},
    {0, 0, 0, "bomb_red_on"},
    {3, 0, 0, "part_boulder"},
    {3, 0, 0, "pebble_ewok"},
    {3, 0, 0, "photontorpedo_ewok"},
    {3, 0, 0, "photontorpedoglow_ewok"},
    {3, 0, 0, "pebble_wicket"},
    {3, 0, 0, "photontorpedo_wicket"},
    {3, 0, 0, "photontorpedoglow_wicket"},
    {3, 0, 0, "umbrella1"},
    {3, 0, 0, "umbrella2"},
    {3, 0, 0, "twoface_coin"},
    {0, 0, 0, "hat_1"},
    {0, 0, 0, "hat_3"},
    {0, 0, 0, "hat_4"},
    {0, 0, 0, "hat_5"},
    {0, 0, 0, "stormTrooperHelmet"},
    {0, 0, 0, "bountyHelmet"},
    {0, 0, 0, "C3PO_base"},
    {0, 0, 0, "C3PO_pic"},
    {0, 0, 0, "TC14_pic"},
    {0, 0, 0, "C3PO_static"},
    {0, 0, 0, "C3PO_light_on"},
    {0, 0, 0, "C3PO_light_off"},
    {0, 0, 0, "R2_base"},
    {0, 0, 0, "R2_base1"},
    {0, 0, 0, "R2_pic"},
    {0, 0, 0, "R4_pic"},
    {0, 0, 0, "R2_static"},
    {0, 0, 0, "R2_light_on"},
    {0, 0, 0, "R2_light_off"},
    {0, 0, 0, "Bounty_base"},
    {0, 0, 0, "Bounty_pic"},
    {0, 0, 0, "Bounty_static"},
    {0, 0, 0, "Bounty_light_on"},
    {0, 0, 0, "Bounty_light_off"},
    {0, 0, 0, "Bounty_cam"},
    {0, 0, 0, "Bounty_Target"},
    {0, 0, 0, "Storm_base"},
    {0, 0, 0, "Storm_pic"},
    {0, 0, 0, "Storm_static"},
    {0, 0, 0, "Storm_light_on"},
    {0, 0, 0, "Storm_light_off"},
    {0, 0, 0, "Storm_cam"},
    {0, 0, 0, "Storm_Target"},
    {0, 0, 0, "Hat_machine_base"},
    {0, 0, 0, "Hat_machine_down"},
    {0, 0, 0, "Hat_machine_out"},
    {0, 0, 0, "Hat_machine_on"},
    {0, 0, 0, "Hat_machine_off"},
    {0, 0, 0, "lever_helmet"},
    {0, 0, 0, "Hat_machine_down1"},
    {0, 0, 0, "photon2"},
    {0, 0, 0, "photon1"},
    {0, 0, 0, "zip_flower1"},
    {0, 0, 0, "zip_flower2"},
    {0, 0, 0, "zip_flower3"},
    {5, 0, 0, "FalconGlow"},
    {5, 0, 0, "ATAT_PART_1"},
    {1, 0, 0, "vd"},
    {1, 0, 0, "bvd"},
    {1, 0, 0, "dtf"},
    {1, 0, 0, "ca"},
    {1, 0, 0, "blasterbolt"},
    {1, 0, 0, "blasterglow"},
    {1, 0, 0, "blasterbolt_red"},
    {1, 0, 0, "blasterglow_red"},
    {1, 0, 0, "blasterbolt_blue"},
    {1, 0, 0, "blasterglow_blue"},
    {1, 0, 0, "missile"},
    {5, 0, 0, "arrow"},
    {5, 0, 0, "death_star"},
    {5, 0, 0, "lap1"},
    {5, 0, 0, "lap2"},
    {5, 0, 0, "lap3"},
    {0, 0, 0, "Network_Icon"},
    {0, 0, 0, "Network_Icon_Glow"},
    {1, 0, 0, "fmv_blank"},
    {1, 0, 0, "code_blank"},
    {1, 0, 0, "tool_blank"},
    {1, 0, 0, "fmv"},
    {1, 0, 0, "shop_film1b"},
    {1, 0, 0, "shop_film1"},
    {6, 0, 0, "pc_button1"},
    {6, 0, 0, "pc_button2"},
    {6, 0, 0, "pc_button3"},
    {6, 0, 0, "pc_button4"},
    {0xff, 0, 0, NULL}, // terminator
};
LEVELSPLINE SplTab[26] = {
    {NULL, "start", 2, 0, -1, -1},
    {NULL, "start_cam", 2, 0, -1, -1},
    {NULL, "point_cam", 2, 2, -1, -1},
    {NULL, "finish_line", 2, 2, -1, -1},
    {NULL, "cam_start", 2, 2, -1, -1},
    {NULL, "split", 2, 2, -1, -1},
    {NULL, "map_cam", 2, 0, -1, -1},
    {NULL, "map_look", 2, 0, -1, -1},
    {NULL, "e1_entrance", 2, 2, -1, -1},
    {NULL, "e2_entrance", 2, 2, -1, -1},
    {NULL, "e3_entrance", 2, 2, -1, -1},
    {NULL, "e4_entrance", 2, 2, -1, -1},
    {NULL, "e5_entrance", 2, 2, -1, -1},
    {NULL, "e6_entrance", 2, 2, -1, -1},
    {NULL, "jabba_entrance1", 2, 2, -1, -1},
    {NULL, "char_cam", 2, 2, -1, -1},
    {NULL, "Turn_Around_1", 2, 0x400, -1, -1},
    {NULL, "Turn_Around_2", 2, 0x400, -1, -1},
    {NULL, "custard", 4, 4, -1, -1},
    {NULL, "bonus_zone_1", 3, 0, -1, -1},
    {NULL, "bonus_zone_2", 3, 0, -1, -1},
    {NULL, "bonus_zone_3", 3, 0, -1, -1},
    {NULL, "bonus_zone_4", 3, 0, -1, -1},
    {NULL, "bonus_zone_5", 3, 0, -1, -1},
    {NULL, "mission_cam", 2, 2, -1, -1},
    {NULL, NULL, 0, 0, 0, 0},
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
extern i16 tCHEAT_EXTRATOGGLE;
extern i16 tCHEAT_POO;
extern i16 tCHEAT_DISGUISE;
extern i16 tCHEAT_DAISYCHAINS;
extern i16 tCHEAT_C3POBITS;
extern i16 tCHEAT_TOWDEATHSTAR;
extern i16 tCHEAT_SILHOUETTES;
extern i16 tCHEAT_BEEPBEEP;
extern i16 tCHEAT_SUPERGONK;
extern i16 tCHEAT_POOMONEY;
extern i16 tCHEAT_WALKIETALKIEDISABLE;
extern i16 tCHEAT_POWERBRICKDETECTOR;
extern i16 tCHEAT_SUPERSLAP;
extern i16 tCHEAT_FORCEZIPUP;
extern i16 tCHEAT_COINMAGNET;
extern i16 tCHEAT_DISARMTROOPERS;
extern i16 tCHEAT_CHARACTERSTUDS;
extern i16 tCHEAT_PERFECTDEFLECT;
extern i16 tCHEAT_EXPLODINGBLASTERBOLTS;
extern i16 tCHEAT_FORCEPULL;
extern i16 tCHEAT_VEHICLESMARTBOMB;
extern i16 tCHEAT_SUPERASTROMECH;
extern i16 tCHEAT_SUPERJEDISLAM;
extern i16 tCHEAT_SUPERTHERMALDETONATOR;
extern i16 tCHEAT_DEFLECTBOLTS;
extern i16 tCHEAT_DARKSIDE;
extern i16 tCHEAT_SUPERBLASTERS;
extern i16 tCHEAT_FASTFORCE;
extern i16 tCHEAT_PURPLEFORCE;
extern i16 tCHEAT_TRACTORBEAM;
extern i16 tCHEAT_INVINCIBILITY;
extern i16 tCHEAT_X2;
extern i16 tCHEAT_SELFDESTRUCT;
extern i16 tCHEAT_FASTBUILD;
extern i16 tCHEAT_X4;
extern i16 tCHEAT_REGENERATE;
extern i16 tCHEAT_MINIKITDETECTOR;
extern i16 tCHEAT_X6;
extern i16 tCHEAT_SUPERZAPPER;
extern i16 tCHEAT_ROCKETS;
extern i16 tCHEAT_X8;
extern i16 tCHEAT_SUPEREWOKCATAPULT;
extern i16 tCHEAT_INFINITETORPEDOS;
extern i16 tCHEAT_X10;

#define CHEAT_ENTRY(name_, text_, code_, price_, extra_, flag_)                                                        \
    {const_cast<char *>(name_),  &text_, 0, 0, 0, 0xff, -1, const_cast<char *>(code_), price_,                         \
     const_cast<char *>(extra_), flag_}

CHEAT Cheat[45] = {
    CHEAT_ENTRY("extratoggle", tCHEAT_EXTRATOGGLE, "VX8FZ6", 25000, "shop_tool1", 0x100),
    CHEAT_ENTRY("poo", tCHEAT_POO, "F4035S", 8000, "shop_tool2", 0),
    CHEAT_ENTRY("disguises", tCHEAT_DISGUISE, "4HBIHK", 10000, "shop_tool3", 0),
    CHEAT_ENTRY("daisychains", tCHEAT_DAISYCHAINS, "2J0VGC", 5000, "shop_tool4", 0),
    CHEAT_ENTRY("c3pobits", tCHEAT_C3POBITS, "RTI8PX", 10000, "shop_tool5", 0),
    CHEAT_ENTRY("towdeathstar", tCHEAT_TOWDEATHSTAR, "YDQYJR", 5000, "shop_tool6", 0),
    CHEAT_ENTRY("silhouettes", tCHEAT_SILHOUETTES, "J2ZFT7", 10000, "shop_silhouette", 0x1),
    CHEAT_ENTRY("beepbeep", tCHEAT_BEEPBEEP, "V1VV95", 7500, "shop_beepbeep", 0),
    CHEAT_ENTRY("supergonk", tCHEAT_SUPERGONK, "K0HOMF", 50000, "shop_supergonk", 0),
    CHEAT_ENTRY("poomoney", tCHEAT_POOMONEY, "1J2G9Z", 50000, "shop_poomoney", 0x200000),
    CHEAT_ENTRY("walkietalkiedisable", tCHEAT_WALKIETALKIEDISABLE, "9DIHAR", 5000, "shop_walkietalkie", 0),
    CHEAT_ENTRY("powerbrickdetector", tCHEAT_POWERBRICKDETECTOR, "0SY75X", 62500, "shop_powerbrick", 0x40000),
    CHEAT_ENTRY("superslap", tCHEAT_SUPERSLAP, "YHXD63", 5000, "shop_superslap", 0),
    CHEAT_ENTRY("forcezipup", tCHEAT_FORCEZIPUP, "GPHF03", 15000, "shop_forcegrapple", 0),
    CHEAT_ENTRY("coinmagnet", tCHEAT_COINMAGNET, "FE0YXY", 100000, "shop_coinmagnet", 0x238000),
    CHEAT_ENTRY("disarmtroopers", tCHEAT_DISARMTROOPERS, "D0FSCN", 50000, "shop_disarmtroopers", 0),
    CHEAT_ENTRY("characterstuds", tCHEAT_CHARACTERSTUDS, "PSA7PM", 75000, "shop_characterstuds", 0x200000),
    CHEAT_ENTRY("perfectdeflect", tCHEAT_PERFECTDEFLECT, "HTWHIS", 20000, "shop_perfectdeflect", 0x100000),
    CHEAT_ENTRY("explodingblasterbolts", tCHEAT_EXPLODINGBLASTERBOLTS, "GYL04B", 20000, "shop_explodingbolts", 0),
    CHEAT_ENTRY("forcepull", tCHEAT_FORCEPULL, "7XR7Z1", 12000, "shop_forcepull", 0),
    CHEAT_ENTRY("vehiclesmartbomb", tCHEAT_VEHICLESMARTBOMB, "OYS2JP", 15000, "shop_vehiclesmart", 0),
    CHEAT_ENTRY("superastromech", tCHEAT_SUPERASTROMECH, "0OJO5O", 10000, "shop_superastromech", 0),
    CHEAT_ENTRY("superjedislam", tCHEAT_SUPERJEDISLAM, "6DT2CK", 11000, "shop_superjedislam", 0),
    CHEAT_ENTRY("superthermaldetonator", tCHEAT_SUPERTHERMALDETONATOR, "ZURPDI", 25000, "shop_superthermal", 0),
    CHEAT_ENTRY("deflectbolts", tCHEAT_DEFLECTBOLTS, "TPF1LL", 100000, "shop_deflectbolts", 0xb0000),
    CHEAT_ENTRY("darkside", tCHEAT_DARKSIDE, "3O1DUB", 25000, "shop_darkside", 0),
    CHEAT_ENTRY("superblasters", tCHEAT_SUPERBLASTERS, "CRX1LO", 15000, "shop_tool7", 0x32002),
    CHEAT_ENTRY("fastforce", tCHEAT_FASTFORCE, "QTDYVG", 40000, "shop_tool8", 0x412000),
    CHEAT_ENTRY("supersabres", tCHEAT_PURPLEFORCE, "3X7303", 40000, "shop_tool9", 0x12400),
    CHEAT_ENTRY("tractorbeam", tCHEAT_TRACTORBEAM, "LEMPCP", 15000, "shop_tool10", 0x20000),
    CHEAT_ENTRY("invincibility", tCHEAT_INVINCIBILITY, "4T2X0G", 500000, "shop_tool11", 0x32080),
    CHEAT_ENTRY("scorex2", tCHEAT_X2, "R26FOR", 625000, "shop_tool13", 0x230004),
    CHEAT_ENTRY("selfdestruct", tCHEAT_SELFDESTRUCT, "5VPUHC", 25000, "shop_tool12", 0),
    CHEAT_ENTRY("fastbuild", tCHEAT_FASTBUILD, "E7ZZLD", 30000, "shop_tool14", 0x16000),
    CHEAT_ENTRY("scorex4", tCHEAT_X4, "YNHS94", 1250000, "shop_tool15", 0x200008),
    CHEAT_ENTRY("regenerate", tCHEAT_REGENERATE, "JEHZU6", 150000, "shop_tool16", 0x33000),
    CHEAT_ENTRY("minikitdetector", tCHEAT_MINIKITDETECTOR, "WGXC8Y", 125000, "shop_tool17", 0x200),
    CHEAT_ENTRY("scorex6", tCHEAT_X6, "YW9S6L", 2500000, "shop_tool18", 0x200010),
    CHEAT_ENTRY("superzapper", tCHEAT_SUPERZAPPER, "2T7WBD", 14000, "shop_tool19", 0x2000),
    CHEAT_ENTRY("rockets", tCHEAT_ROCKETS, "1P9CGR", 20000, "shop_tool20", 0x2000),
    CHEAT_ENTRY("scorex8", tCHEAT_X8, "VYWFEV", 5000000, "shop_tool21", 0x200020),
    CHEAT_ENTRY("superewokcatapult", tCHEAT_SUPEREWOKCATAPULT, "ALQFGF", 25000, "shop_tool22", 0),
    CHEAT_ENTRY("infinitetorpedos", tCHEAT_INFINITETORPEDOS, "3Z3AFX", 25000, "shop_tool23", 0),
    CHEAT_ENTRY("scorex10", tCHEAT_X10, "OC7VIL", 10000000, "shop_tool24", 0x200040),
    {},
};

#undef CHEAT_ENTRY
CHARVARIANT CharVariants_Game[23] = {
    {"weirdo"},       {"stormtrooper"}, {"fett"},       {"macewindu"}, {"battledroid"},
    {"wookiee"},      {"obiwankenobi"}, {"leia"},       {"clone"},     {"rebel"},
    {"tie"},          {"lando"},        {"luke"},       {"hansolo"},   {"padme"},
    {"walker_2legs"}, {"walker_4legs"}, {"hoverdroid"}, {"critter"},   {"naboostarfighter"},
    {"henchman"},     {NULL},           {NULL},
};

void *theGameThings = NULL;

// Original .data @0x667cb0 / @0x667cc0.
i32 IntroText_TextID = -1;
i32 LANGUAGECOUNT = 6;
// Original .data @0x667ca0/@0x667ca4.
f32 INTROTEXT_Y = 0.175f;
f32 INTROTEXT_SCALE = 0.79f;

// ------------------------------------------------------------------------
// Cutscene & system misc
// ------------------------------------------------------------------------
f32 PauseMenus_X;
i32 PauseMenus_Align;
extern i32 from_save_and_exit;
i32 LEGOMENU_NEWGAME = -1;
i32 LEGOMENU_CREDITS = -1;
i32 LEGOHINT_BUILD = -1;
i32 LEGOHINT_GRAPPLE = -1;
i32 LEGOHINT_SHOOTCAMERAS = -1;
i32 LEGOHINT_PUSHBLOCKS = -1;
i32 LEGOHINT_FREEPLAYTOGGLE = -1;
i32 LEGOSPL_START = -1;

// ------------------------------------------------------------------------
// Main game loop state (shared via batman.h; read/written by NuMain).
// Sizes/types match the original binary's .data/.bss layout.
// ------------------------------------------------------------------------
i32 BURNOUTON = 1;
i32 clear_screen_onstill = 1;
f32 coinimpactwait = 0.0f;
i32 JointRotation_On = 1;
i32 g_introState = 1;
i32 nurndr_tritot_this_frame = 0;
volatile i32 nuvideo_global_vbcnt = 0;
i32 reset_load = 1;
ripple_set_s *ripples = NULL;
i32 ShadowMode = 0;

i32 mechAutoJumpFlags = 0;
i32 mechAutoJumpCantReachFlags = 0;
u64 _0xffffffffffffffff = ~static_cast<u64>(0);
