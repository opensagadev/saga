// Original translation unit reconstructed from the reference address map.
// Functions are defined in original address order.

#include "decomp.h"
#include "nu2api/nucore/NuInputDevice.h"
#include "nu2api/nucore/NuInputManager.h"
#include "nu2api/nucore/NuTouchInputButton.h"
#include "nu2api/nucore/NuTouchInputElement.h"
#include "nu2api/nucore/NuTouchInputStick.h"
#include "nu2api/nucore/NuVirtualTouchDevice.h"
#include "nu2api/nucore/nupad.h"
#include "nu2api/numath/nutrig.h"
#include "legoapi/misc/supportall.h"
#include "legoapi/render/core/screen.h"

#include "nu2api/nucore/nuvuvec.hpp"
#include "nu2api/nu3d/nuprim.h"
#include "nu2api/numath/nuvec4.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <math.h>
#include <float.h>
#include <GLES2/gl2.h>
#if defined(__SSE__)
#include <xmmintrin.h>
#endif
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/numemory.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/nu3d/nutex.h"
#include "nu2api/nu3d/nutexanm.h"
#include "nu2api/nu3d/android/nutex_ios_ex.h"
#include "nu2api/nucore/common.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/nucore/nugcutscene.h"
#include "nu2api/nufile/nufile.h"
#include "nu2api/nu3d/nudlist.h"
#include "nu2api/nu3d/numtl.h"
#include "nu2api/nu3d/nurndrstat.h"
#include "nu2api/nu3d/nuvport.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/numath/numtx.h"
#include "globals.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/world/level.h"
#include "legoapi/world/world.h"
#include "legoapi/props/doors/door.h"
#include "gamelib/util/gamelib_util_types.h"
#include "nu2api/nu3d/nuprim_internal.h"
#include "nu2api/nuandroid/ios_graphics.h"
#include "batman.h"
#include "gameapi/edtools/edgra.h"
#include "legoapi/core/startup/main.h"
#include "legoapi/render/core/render.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/menus/core/gamehint.h"
#include "MechInputTouch/MechInputTouch_types.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/render/light/fade_material.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/world/levels/levels.h"
#include "gameframework/saveload.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion/animlist.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/world/mission.h"
#include "legoapi/world/world_shared.h"
#include "legoapi/render/core/SwipeDecalRenderer.h"
#include "nu2api/nu3d/android/nugscn_android.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nu3d/nupostparams.h"
#include "legoapi/render/fx/particles.h"
#include "legoapi/actions/character/streaks.h"
#include "gameapi/ai/aisys/aisys.h"
#include "gameapi/edtools/edui.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/render/fx/spline_position.h"
#include "legoapi/characters/core/CharacterObjectInterface.h"
#include "legoapi/menus/screens/store.h"
#include "legoapi/props/system/socksys.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nu3d/nuportal.h"
#include "legoapi/items/base/apiobject.h"
#include <new>
#include "nu2api/numath/nuang.h"
#include <stdlib.h>
#include "nu2api/nucore/nutime.h"
#include "nu2api/nufile/nufpar.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/gizmos/trigger/ai.h"
#include "legoapi/world/areas.h"
#include "nu2api/numusic/numusic.h"
#include "legoapi/menus/screens/movies.h"
#include "nu2api/nucore/nuvideo.h"
#include "legoapi/misc/androidbatman.h"
#include "gameapi/edtools/gameapi_edtools_types.h"
#include "legoapi/render/fx/game_deb.h"
#include <stddef.h>
#include "gameapi/edtools/edanim_internal.h"
#include <cstdio>
#include "nu2api/nu3d/nuspline.h"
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
#include "nu2api/nucore/nupad_interface.h"

NuInputManager *inputManager;
NuVirtualTouchDevice *inputTouchDevice;
bool used_touch_IDs[10];
i32 white = 0x32ffffff;
i32 grey = 0x32646464;

i32 NuInputDevicePS::GetIdentifierPS(u32) {
    STUBBED();
    return 0;
}

extern "C" {
#include "nu2api/nucore/nucore_plain_types.h"
#undef NUGCUT_CURVE_VALUE

    // ---------------------------------------------------------------------------
    // Input / pad / key / mouse
    // ---------------------------------------------------------------------------

    static inline void NuPadCopyTouchFields(NuInputTouch *destination, const NuInputTouch *source) {
        destination->unknown_04 = source->unknown_04;
        destination->unknown_00 = source->unknown_00;
        destination->unknown_08 = source->unknown_08;
        destination->unknown_01 = source->unknown_01;
        destination->unknown_0c = source->unknown_0c;
        destination->unknown_02 = source->unknown_02;
        destination->unknown_10 = source->unknown_10;
        destination->unknown_14 = source->unknown_14;
    }
    // ---------------------------------------------------------------------------
    // Culling / visibility / portals / occlusion
    // ---------------------------------------------------------------------------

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

extern "C" {
extern AICONDITIONDEF lego_aiconditiondefs[178];

    static_assert(sizeof(lego_aiconditiondefs) / sizeof(lego_aiconditiondefs[0]) == 178,
                  "complete game AI condition registry");

}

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

inline EdClassObjectNameControl::~EdClassObjectNameControl() {
}

inline void EdClassObjectNameControl::operator delete(void *memory) {
    theMemoryManager.FreePool(memory, sizeof(EdClassObjectNameControl));
}

inline EdSubSystem::~EdSubSystem() {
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

extern "C" {
extern AICONDITIONDEF lego_aiconditiondefs[178];

}

void NuPad_Interface_InputManagerInitialise(void) {
    NuInputDevice *touch_dev;
    u32 i;

    inputManager = new NuInputManager();
    inputManager->UpdateAll(0.0f);

    touch_dev = inputManager->GetFirstDeviceByType(NUPADTYPE_TOUCH);
    if (touch_dev != NULL) {
        inputTouchDevice = new NuVirtualTouchDevice(4);
        inputTouchDevice->CreateDefaultLayout(0);

        touch_dev->AddTranslator(inputTouchDevice);
    }

    for (i = 0; i < 10; i++) {
        used_touch_IDs[i] = false;
    }
}

void NuPad_Interface_InputManagerUpdate(f32 delta_time) {
    inputManager->UpdateAll(delta_time);
}

u32 NuPad_Interface_NuPadRead(i32 port, u8 *analog_left_x, u8 *analog_left_y, u8 *analog_right_x, u8 *analog_right_y,
                              u8 *analog_l1, u8 *analog_l2, u8 *analog_r1, u8 *analog_r2, u32 *digital_buttons,
                              u8 *unknown, i32 *analog_button_flags) {
    NuInputDevice *device;

    device = inputManager->GetDevice(port);

    if (device == NULL) {
        return 0;
    }

    *analog_left_x = (device->GetAnalogValue(NUPADANALOGVALUE_LEFT_X) + 1.0f) * 127.0f;
    *analog_left_y = (device->GetAnalogValue(NUPADANALOGVALUE_LEFT_Y) + 1.0f) * 127.0f;
    *analog_right_x = (device->GetAnalogValue(NUPADANALOGVALUE_RIGHT_X) + 1.0f) * 127.0f;
    *analog_right_y = (device->GetAnalogValue(NUPADANALOGVALUE_RIGHT_Y) + 1.0f) * 127.0f;

    *analog_l1 = device->GetAnalogValue(NUPADANALOGVALUE_L1) * 127.0f;
    *analog_l2 = device->GetAnalogValue(NUPADANALOGVALUE_L2) * 127.0f;
    *analog_r1 = device->GetAnalogValue(NUPADANALOGVALUE_R1) * 127.0f;
    *analog_r2 = device->GetAnalogValue(NUPADANALOGVALUE_R2) * 127.0f;

    *digital_buttons = device->GetButtons();

    return device->IsConnected();
}

void NuPad_Interface_Render(void) {
    NuRndrBeginScene(-1);
    if (inputTouchDevice != NULL)
        inputTouchDevice->Render();
    NuRndrEndScene();
}

i32 NuPad_Interface_GetMaxDevices(void) {
    return inputManager->GetMaxDevices();
}

void NuPad_UpdateTouchScreenData(void) {
    NuInputDevice *device = inputManager->GetDevice(0);
    if (device != NULL) {
        NuInputDevicePS::ReadTouchDataPS(0, &device->touch_data);
    }
}

extern "C" {
    void NuPad_Interface_TouchScreenInput(i32 x, i32 y, i32 prior_x, i32 prior_y, i32 is_down, i32 is_up, i32 is_move,
                                          i32 is_cancelled) {
        NuInputDevice *device = inputManager->GetDevice(0);
        if (device == NULL) {
            return;
        }

        // The retail routine writes directly to the touch data at device+0x198.
        NuInputTouchData *data = reinterpret_cast<NuInputTouchData *>(reinterpret_cast<u8 *>(device) + 0x198);
        f32 width = static_cast<f32>(g_backingWidth);
        f32 height = static_cast<f32>(g_backingHeight);
        f32 old_x = static_cast<f32>(prior_x) / width;
        f32 old_y = static_cast<f32>(prior_y) / height;

        if (is_cancelled != 0) {
            f32 aspect = width / height;
            i32 count = data->touch_count;
            f32 nearest_distance = FLT_MAX;
            i32 nearest;
            for (i32 i = 0; i < count; ++i) {
                f32 dx = (data->touch_events[i].unknown_04 - old_x) * aspect;
                f32 dy = data->touch_events[i].unknown_08 - old_y;
                f32 distance = dx * dx + dy * dy;
                if (distance < nearest_distance) {
                    nearest_distance = distance;
                    nearest = i;
                }
            }
            if (nearest_distance > 0.04f) {
                memset(data->touch_events, 0, sizeof(data->touch_events));
                data->touch_count = 0;
                memset(used_touch_IDs, 0, sizeof(used_touch_IDs));
                return;
            }
            used_touch_IDs[data->touch_events[nearest].unknown_14] = false;
            NuInputTouch *dest = &data->touch_events[nearest];
            NuInputTouch *source = dest + 1;
            for (i32 i = nearest + 1; i < count; ++i) {
                NuPadCopyTouchFields(dest, source);
                dest++;
                source++;
            }
            count--;
            data->touch_events[count].unknown_04 = 0.0f;
            data->touch_events[count].unknown_08 = 0.0f;
            data->touch_events[count].unknown_0c = 0.0f;
            data->touch_events[count].unknown_10 = 0.0f;
            data->touch_events[count].unknown_00 = 0;
            data->touch_events[count].unknown_01 = 0;
            data->touch_events[count].unknown_02 = 0;
            data->touch_events[count].unknown_14 = 0;
            data->touch_count = count;
            return;
        }

        f32 new_x = static_cast<f32>(x) / width;
        f32 new_y = static_cast<f32>(y) / height;
        if (is_move != 0) {
            i32 free_id = 0;
            while (free_id < 10 && used_touch_IDs[free_id]) {
                ++free_id;
            }
            for (i32 i = 0; i < 10; ++i) {
                if (!data->touch_events[i].unknown_00 && !data->touch_events[i].unknown_01 &&
                    !data->touch_events[i].unknown_02) {
                    data->touch_events[i].unknown_04 = new_x;
                    data->touch_events[i].unknown_00 = 0;
                    data->touch_events[i].unknown_08 = new_y;
                    data->touch_events[i].unknown_01 = 0;
                    data->touch_events[i].unknown_0c = 0.0f;
                    data->touch_events[i].unknown_10 = 0.0f;
                    data->touch_events[i].unknown_02 = 1;
                    data->touch_events[i].unknown_14 = free_id;
                    used_touch_IDs[free_id] = true;
                    ++data->touch_count;
                    return;
                }
            }
            return;
        }

        if (is_up != 0) {
            i32 selected = 10;
            for (i32 i = 0; i < 10; ++i) {
                NuInputTouch *touch = &data->touch_events[i];
                if ((touch->unknown_02 || touch->unknown_00) &&
                    ((touch->unknown_04 == old_x && touch->unknown_08 == old_y) ||
                     (touch->unknown_0c == old_x && touch->unknown_10 == old_y))) {
                    selected = i;
                    break;
                }
            }
            used_touch_IDs[data->touch_events[selected].unknown_14] = false;
            i32 count = data->touch_count;
            NuInputTouch *source = &data->touch_events[selected + 1];
            for (i32 i = selected + 1; i < count; ++i) {
                NuPadCopyTouchFields(source - 1, source);
                ++source;
            }
            count--;
            data->touch_count = count;
            data->touch_events[count].unknown_04 = 0.0f;
            data->touch_events[count].unknown_08 = 0.0f;
            data->touch_events[count].unknown_0c = 0.0f;
            data->touch_events[count].unknown_10 = 0.0f;
            data->touch_events[count].unknown_00 = 0;
            data->touch_events[count].unknown_01 = 0;
            data->touch_events[count].unknown_02 = 0;
            data->touch_events[count].unknown_14 = 0;
            return;
        }

        if (is_down != 0) {
            i32 selected = 10;
            for (i32 i = 0; i < 10; ++i) {
                NuInputTouch *touch = &data->touch_events[i];
                if ((touch->unknown_02 || touch->unknown_00) && touch->unknown_04 == old_x &&
                    touch->unknown_08 == old_y) {
                    selected = i;
                    break;
                }
            }
            data->touch_events[selected].unknown_04 = new_x;
            data->touch_events[selected].unknown_08 = new_y;
            data->touch_events[selected].unknown_0c = old_x;
            data->touch_events[selected].unknown_10 = old_y;
            data->touch_events[selected].unknown_00 = 1;
            data->touch_events[selected].unknown_01 = 0;
            data->touch_events[selected].unknown_02 = 0;
        }
    }

extern "C" void NuPad_Interface_ResetAllTouches(void) {
    NuInputDevice *device = inputManager->GetDevice(0);

    memset(device->touch_data.touch_events, 0, sizeof(device->touch_data.touch_events));
    device->touch_data.touch_count = 0;
    memset(used_touch_IDs, 0, sizeof(used_touch_IDs));
}

}
