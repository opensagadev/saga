// Original translation unit reconstructed from the reference address map.
// Functions are defined in original address order.

#include "decomp.h"
#include "globals.h"
#include "legoapi/core/input/timing.h"
#include "legoapi/gizmos/fx/gizmopickups.h"
#include "legoapi/legoapi_types.h"
#include "nu2api/nu3d/android/nutimebar_plain.h"
#include "nu2api/nu3d/nuqfnt.h"
#include "nu2api/nu3d/nutex.h"
#include "legoapi/items/collect/torpedo.h"
#include "gameapi/ai/aisys/aisys.h"
#include "gameapi/edtools/edui.h"
#include "gameapi/gui/apimenu.h"
#include "gamelib/util/gamelib_util_types.h"
#include "legoapi/world/mission.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/render/fx/spline_position.h"
#include "nu2api/nucore/nupad.h"
#include "nu2api/numath/nuvec.h"
#include "legoapi/world/level.h"
#include "legoapi/world/world.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/core/CharacterObjectInterface.h"
#include "legoapi/characters/core/charconfig.h"
#include "legoapi/menus/core/gamemessages.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/menus/screens/store.h"
#include "MechInputTouch/MechInputTouch_types.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/world/area.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/core/input/timer.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nucore/numemory.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nuspecial.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuhgobj.h"
#include <stdio.h>
#include <string.h>
#include "legoapi/items/base/apiobject.h"
#include <new>
#include "nu2api/numath/nuang.h"
#include "legoapi/world/levels/levels.h"
#include <stdlib.h>
#include "nu2api/nu3d/nurndrstat.h"
#include "legoapi/render/fx/edsplines.h"
#include "nu2api/nu3d/numtl.h"
#include "nu2api/nucore/nuvuvec.hpp"
#include <math.h>
#include "gameframework/saveload.h"
#include "legoapi/characters/motion/animlist.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/render/core/SwipeDecalRenderer.h"
#include "nu2api/nu3d/nudlist.h"
#include "nu2api/nu3d/android/nugscn_android.h"
#include "nu2api/nucore/bgproc.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nuthread.h"
#include "nu2api/nufile/nufile.h"
#include "nu2api/nu3d/nuprim.h"
#include "nu2api/nu3d/nupostparams.h"
#include "nu2api/nucore/nutime.h"
#include "nu2api/nufile/nufpar.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/gizmos/trigger/ai.h"
#include "nu2api/nu3d/nugscn.h"
#include "batman.h"
#include "legoapi/core/startup/main.h"
#include "legoapi/menus/screens/movies.h"
#include "nu2api/nucore/nuvideo.h"
#include "legoapi/misc/androidbatman.h"
#include "gameapi/edtools/gameapi_edtools_types.h"
#include "legoapi/render/fx/game_deb.h"
#include <stddef.h>
#include <float.h>
#include "gameapi/edtools/edanim_internal.h"
#include "gameapi/edtools/edgra.h"
#include "nu2api/nu3d/android/nuobject_android.h"
#include <cstdio>
#include "nu2api/nu3d/nuspline.h"
#include "nu2api/numath/nuvec4.h"
#include <stdarg.h>
#include <GLES2/gl2.h>
#include "nu2api/nu3d/android/nutex_ios_ex.h"
#include "nu2api/nucore/common.h"
#include "nu2api/nu3d/nuspecial_internal.h"
#include "nu2api/nu3d/nurendercontext.h"
#include "legoapi/actions/character/speederchase.h"
#include "legoapi/gizmo/base/GizBlowupObjectInterface.h"
#include "editor/edpath.h"
#include "nu2api/nucore/nulist.h"
#include "legoapi/items/base/animpacket.h"
#include "legoapi/characters/motion/action_info.h"
#include "legoapi/gizmos/door/securitydoors.h"
#include "gameapi/ai/aisys/aipath.h"
#include "nu2api/nucore/numechptr.hpp"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/gizmo/base/GizBuildItObjectInterface.h"
#include "legoapi/gizmo/base/GizForceObjectInterface.h"
#include "legoapi/gizmo/base/GizLeverObjectInterface.h"
#include "legoapi/gizmo/base/GizObstacleObjectInterface.h"
#include "legoapi/gizmo/base/GizPanelObjectInterface.h"
#include "legoapi/gizmo/base/GizTurretObjectInterface.h"
#include "legoapi/gizmo/base/HatMachineObjectInterface.h"
#include "legoapi/gizmo/base/TeleportObjectInterface.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "legoapi/world/levels/podrace.h"
#include <stdint.h>
#include "gameapi/ai/aisys/aiscript_types.h"
#include "editor/aieditor_state.h"
#include "nu2api/numath/nuplane.h"
#include "editor/aieditor_settings.h"
#include "editor/edpath_types.h"
#include <ctype.h>
#include <limits.h>
#include "legoapi/misc/supportall_types.h"

i32 PAL = 0;
f32 DEFAULTFRAMETIME = 0;
f32 MAXFRAMETIME = 0;
f32 DEFAULTFPS = 0;
f32 FRAMETIME = 0;
i32 FPSDISPLAY = 0;
f32 game_pulse = 0.0f;
f32 global_pulse = 0.0f;
TIMER GlobalTimer;

TIMER GameTimer;
TIMER GamePlayTimer;
TIMER OverallGamePlayTimer;
TIMER PauseTimer = {0};
TIMER JoinInTimer = {0};
TIMER SuperStoryTimer = {};
TIMER BonusTimer = {0};
TIMER LevelTimer;
TIMER AreaTimer;
f32 DoubleScoreTime = 0.0f;

f32 LevelNameTime;
f32 LevelNameMul;
f32 LastTouchTime;

i32 TimingBarSet = 0;
i32 app_tbgameset;
i32 app_tbplayerset;
i32 app_tbaiset;
i32 app_tbdrawset;
i32 ENGINETIMEBAR;
i32 do_multiframe_update;
MAIN_FRAME_COUNTERS_s MainFrameCounters = {};
i32 PickupFlickerFrame;


static i32 TBGAMECOUNT;
static i32 TBDRAWCOUNT;
static i32 TBPLAYERCOUNT;
static i32 TBAICOUNT;

static TIMINGBAR_LABEL GameTB[12];
static TIMINGBAR_LABEL PlayerTB[12];
static TIMINGBAR_LABEL AITB[12];
static TIMINGBAR_LABEL DrawTB[12];

static inline void TBSTART(i32 slot, i32 type) {
    i32 set;
    switch (type) {
        case 2:
            set = app_tbgameset;
            break;
        case 3:
            set = app_tbplayerset;
            break;
        case 4:
            set = app_tbaiset;
            break;
        case 5:
            set = app_tbdrawset;
            break;
        default:
            return;
    }
    _NuTimeBarSlotBegin(set, slot, NULL);
}

static inline void TBEND(i32 slot, i32 type) {
    i32 set;
    switch (type) {
        case 2:
            set = app_tbgameset;
            break;
        case 3:
            set = app_tbplayerset;
            break;
        case 4:
            set = app_tbaiset;
            break;
        case 5:
            set = app_tbdrawset;
            break;
        default:
            return;
    }
    _NuTimeBarSlotEnd(set, slot);
}

void ResetTimer(TIMER *timer, f32 reset_time) {
    timer->last_time_elapsed = reset_time;
    timer->time_elapsed = reset_time;
    timer->time_elapsed_mod_seconds = NuFmod(reset_time, 1.0f);
    timer->update_count = 0;
}

void UpdateTimer(TIMER *timer) {
    timer->last_time_elapsed = timer->time_elapsed;
    timer->time_elapsed += FRAMETIME;
    timer->time_elapsed_mod_seconds += FRAMETIME;

    while (timer->time_elapsed_mod_seconds >= 1.0f) {
        timer->time_elapsed_mod_seconds -= 1.0f;
    }

    if (timer->update_count == 0xffffffff)
        return;

    timer->update_count++;
}

void TBRESET() {
    TBGAMECOUNT = 0;
    TBDRAWCOUNT = 0;
    TBPLAYERCOUNT = 0;
    TBAICOUNT = 0;
}

void TBOPENFN(char *name, i32 type) {
    TIMINGBAR_LABEL *labels;
    i32 *count;
    switch (type) {
        case 2:
            labels = GameTB;
            count = &TBGAMECOUNT;
            break;
        case 3:
            labels = PlayerTB;
            count = &TBPLAYERCOUNT;
            break;
        case 4:
            labels = AITB;
            count = &TBAICOUNT;
            break;
        case 5:
            labels = DrawTB;
            count = &TBDRAWCOUNT;
            break;
        default:
            return;
    }
    const i32 existing_count = *count;
    i32 index;
    for (index = 0; index < existing_count; ++index) {
        if (NuStrCmp(name, labels[index].name) == 0) {
            break;
        }
    }
    if (index < existing_count) {
        TBSTART(index, type);
        return;
    }
    if (!(*count < 12)) {
        return;
    }
    char label[256];
    NuStrCpy(label, name);
    i32 length = NuStrLen(label);
    if (!(length > 0)) {
        return;
    }
    if (length > 10)
        label[10] = '\0';
    NuStrCpy(labels[*count].name, label);
    labels[*count].type = static_cast<u8>(type);
    TBSTART(*count, type);
    ++*count;
}

void TBCLOSEFN(char *name, i32 type) {
    TIMINGBAR_LABEL *label;
    switch (type) {
        case 2:
            label = GameTB;
            for (i32 index = 0, count = TBGAMECOUNT; index < count; ++index, ++label) {
                if (NuStrCmp(name, label->name) == 0) {
                    TBEND(index, type);
                    return;
                }
            }
            break;
        case 3:
            label = PlayerTB;
            for (i32 index = 0, count = TBPLAYERCOUNT; index < count; ++index, ++label) {
                if (NuStrCmp(name, label->name) == 0) {
                    TBEND(index, type);
                    return;
                }
            }
            break;
        case 4:
            label = AITB;
            for (i32 index = 0, count = TBAICOUNT; index < count; ++index, ++label) {
                if (NuStrCmp(name, label->name) == 0) {
                    TBEND(index, type);
                    return;
                }
            }
            break;
        case 5:
            label = DrawTB;
            for (i32 index = 0, count = TBDRAWCOUNT; index < count; ++index, ++label) {
                if (NuStrCmp(name, label->name) == 0) {
                    TBEND(index, type);
                    return;
                }
            }
            break;
    }
}

extern i32 do_multiframe_update;

extern "C" {
extern AICONDITIONDEF lego_aiconditiondefs[178];

    static_assert(sizeof(lego_aiconditiondefs) / sizeof(lego_aiconditiondefs[0]) == 178,
                  "complete game AI condition registry");

}

extern f32 LevelNameTime, LevelNameMul;

struct WORLDINFO_s;

extern i32 LevFlag[4];

// ---- Misc player/gameobject helpers relocated from doorstubs.cpp ----

struct EDCREATURE_s;


extern "C" {
static i32 eduicbRenderCheck(eduimenu_s *, eduiitem_s *item,
                                                                                   i32 x, i32 y, i32 width, i32);
}

extern EdInputContext * Input;

inline EdMatrixControl::~EdMatrixControl() {
    Destroy();
}

inline void EdMatrixControl::operator delete(void *memory) {
    theMemoryManager.FreePool(memory, sizeof(EdMatrixControl));
}

inline void EdStringControl::operator delete(void *memory) {
    theMemoryManager.FreePool(memory, sizeof(EdStringControl));
}

template <> inline void EdValueControl<f32>::operator delete(void *memory) {
    theMemoryManager.FreePool(memory, sizeof(EdValueControl<f32>));
}

inline void EdFloatControl::operator delete(void *memory) {
    theMemoryManager.FreePool(memory, sizeof(EdFloatControl));
}

inline EdVectorControl::~EdVectorControl() {
    Destroy();
}

inline void EdVectorControl::operator delete(void *memory) {
    theMemoryManager.FreePool(memory, sizeof(EdVectorControl));
}

inline void EdClassObjectNameControl::operator delete(void *memory) {
    theMemoryManager.FreePool(memory, sizeof(EdClassObjectNameControl));
}

inline void EdControl::operator delete(void *memory) {
    theMemoryManager.FreePool(memory, sizeof(EdControl));
}

// Match each control's allocation type, rather than inheriting the base size.
inline void EdEnumControl::operator delete(void *memory) {
    theMemoryManager.FreePool(memory, sizeof(EdEnumControl));
}

inline void EdBitControl::operator delete(void *memory) {
    theMemoryManager.FreePool(memory, sizeof(EdBitControl));
}

extern "C" {
static i32 eduicbRenderCheck(eduimenu_s *, eduiitem_s *item,
                                                                                   i32 x, i32 y, i32 width, i32);
}

extern "C" {
#ifndef ANDROID
    void NuGetCurrentThreadId(void) {
        STUBBED();
    }
#endif
#ifndef ANDROID
    void NuThreadCreate(void) {
        STUBBED();
    }
#endif
} // extern "C"

// This alignment affects PodRaceAUpdate codegen even though the linked address is 32-byte aligned.

DECOMP_ASSERT(sizeof(speedervals) == 0x70, "Speeder chase tuning table size");

extern "C" {
extern AICONDITIONDEF lego_aiconditiondefs[178];

}

// ThingManager objects return to the theMemoryManager pool (D0 @0x425a50).
inline void ThingManager::operator delete(void *thing, usize size) {
    theMemoryManager.FreePool(thing, size);
}

extern "C" {
extern AICONDITIONDEF lego_aiconditiondefs[178];

}

extern AIACTIONDEF api_aiactiondefs[55];
extern AICONDITIONDEF api_aiconditiondefs[50];

DECOMP_ASSERT(sizeof(api_aiactiondefs) == 0x294, "API action registry size");

DECOMP_ASSERT(sizeof(api_aiconditiondefs) == 0x258, "API condition registry size");

struct eduimenu_s;
struct eduiitem_s;

extern "C" {
    struct EDCREATURE_s;
}

extern "C" {
extern AICONDITIONDEF lego_aiconditiondefs[178];

}

// Original writable flagremaptab at 0x668520, 32 pairs of 32-bit masks.
extern "C" {
extern u32 flagremaptab[32][2];
}

extern "C" {
extern AICONDITIONDEF lego_aiconditiondefs[178];

}

void TimingBars() {
    if (TimingBarSet == 0) {
        return;
    }
    NuFntSet(0);
    NuFntSetPen(0x7fffffff);
    NuFntScale(0x10, 0x20);
    switch (TimingBarSet) {
        case 1:
            NuTimeBarSetRender(1);
            break;
        case 2:
            NuTimeBarSetRender(app_tbgameset);
            break;
        case 3:
            NuTimeBarSetRender(app_tbplayerset);
            break;
        case 4:
            NuTimeBarSetRender(app_tbaiset);
            break;
        case 5:
            NuTimeBarSetRender(app_tbdrawset);
            break;
        default:
            NuTimeBarSetRender(0);
            break;
    }
}

void ResetFrameCounters() {
    MainFrameCounters.warmup_frame = 0;
    MainFrameCounters.every_frame = 0xff;
    MainFrameCounters.alternate_frame = 0xff;
    MainFrameCounters.third_frame = 0xff;
    MainFrameCounters.fourth_frame = 0xff;
}

void UpdateFrameCounters() {
    if (do_multiframe_update == 0) {
        ResetFrameCounters();
        return;
    }

    if (static_cast<i8>(MainFrameCounters.warmup_frame) <= 0) {
        ++MainFrameCounters.warmup_frame;
        return;
    }

    MainFrameCounters.every_frame = 1;
    MainFrameCounters.alternate_frame = (MainFrameCounters.alternate_frame + 1) & 1;
    if (++MainFrameCounters.third_frame == 3) {
        MainFrameCounters.third_frame = 0;
    }
    MainFrameCounters.fourth_frame = (MainFrameCounters.fourth_frame + 1) & 3;
}

i32 PickUpFlickerFrames = 6;
i32 PickUpFlickerTest = 3;

void UpdatePickupFlicker() {
    i32 frames = static_cast<i32>(1.0f / FRAMETIME);
    i32 flicker_test;

    if (frames > 30) {
        i32 flicker_frames = frames / 5;
        if (flicker_frames % 2 != 0) {
            ++flicker_frames;
        }
        PickUpFlickerFrames = flicker_frames;
        flicker_test = flicker_frames / 2;
    } else {
        i32 *flicker_frames_ptr = &PickUpFlickerFrames;
        flicker_test = 3;
        *flicker_frames_ptr = 6;
    }

    PickUpFlickerTest = flicker_test;
    i32 next_frame = PickupFlickerFrame + 1;
    if (next_frame < PickUpFlickerFrames) {
        PickupFlickerFrame = next_frame;
    } else {
        PickupFlickerFrame = 0;
    }
}

void GameTiming(WORLDINFO_s *world, float *game_time) {
    f32 level_name_target = 1.0f;
    if (LevelNameTime > 0.0f)
        LevelNameTime -= FRAMETIME;
    else
        level_name_target = 0.0f;
    LevelNameMul = SeekLinearF(LevelNameMul, level_name_target, FRAMETIME + FRAMETIME);

    if (Paused != 0) {
        if (screendump == 0) {
            UpdateTimer(&PauseTimer);
            if (LevelNameTime < 0.5f)
                LevelNameTime = 0.5f;
        }
        DoubleScoreTime = 0.0f;
    } else {
        if (game_time != NULL)
            *game_time += FRAMETIME;
        UpdateTimer(&GameTimer);
        UpdateTimer(&LevelTimer);
        UpdateTimer(&AreaTimer);
        UpdatePickupFlicker();
        UpdateTimer(&JoinInTimer);
        if (CUTSTOPGAME == 0) {
            if (world->current_level != NULL && (world->current_level->flags & LEVEL_GAMEPLAY) != 0 &&
                pause_rndr_on == 0 && (Player[0] != NULL || Player[1] != NULL)) {
                UpdateTimer(&GamePlayTimer);
                UpdateTimer(&OverallGamePlayTimer);
                if (BonusWinner == -1)
                    UpdateTimer(&BonusTimer);
                if ((world->current_level->flags & 0x2000) != 0) {
                    UpdateTimer(&SuperStoryTimer);
                    if (SuperStoryTimer.time_elapsed > 36000.0f)
                        ResetTimer(&SuperStoryTimer, 36000.0f);
                }
                if (world->area != NULL && (world->area->flags & 0x10) != 0) {
                    if (ChallengeMode != 1) {
                        if (Mission_CurrentState(NULL) == 1) {
                            const f32 time_limit = static_cast<f32>(MissionSys->mission->time);
                            UpdateTimer(&MissionSys->timer);
                            if (time_limit <= MissionSys->timer.time_elapsed && netclient == 0)
                                EndMission(MissionSys, 3, 1);
                        }
                    } else {
                        UpdateTimer(&ChallengeTimer);
                        if (Game_AreaSave != NULL &&
                            ChallengeTimer.time_elapsed >= Game_AreaSave[world->level_sub_id].challenge_trial_time)
                            EndChallenge(3, 1);
                    }
                }
            }
            UpdateGameMessages();
            DoubleScoreTime =
                SeekLinearF(DoubleScoreTime, (DoubleScore != 0 && GetMenuID() == -1) ? 1.0f : 0.0f, FRAMETIME);
        } else {
            DoubleScoreTime = 0.0f;
        }
    }
    UpdateTimer(&GlobalTimer);
    menu_flash = NuFmod(GlobalTimer.time_elapsed_mod_seconds, 0.2f) < 0.1f;
    f32 pulse_time = NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    game_pulse = NuTrigTable[static_cast<u16>(static_cast<i32>((pulse_time + pulse_time) * 65536.0f)) / 2];
    pulse_time = NuFmod(GlobalTimer.time_elapsed_mod_seconds, 0.5f);
    global_pulse = NuTrigTable[static_cast<u16>(static_cast<i32>((pulse_time + pulse_time) * 65536.0f)) / 2];
    MainRenderTime = SeekLinearF(MainRenderTime, MainRenderTargetTime, FRAMETIME);
    qrand();
}

