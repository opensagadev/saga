// Original translation unit reconstructed from the reference address map.
// Functions are defined in original address order.

#include "decomp.h"
#include "legoapi/actions/combat/fighting.h"
#include "legoapi/actions/combat/hits.h"
#include "MechInputTouch/MechInputTouch_types.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/characters/core/players.h"
#include "nu2api/nu3d/nutex.h"
#include "globals.h"
#include "legoapi/world/world.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmo/base/GizBlowupObjectInterface.h"
#include "legoapi/characters/motion/animlist.h"
#include "legoapi/characters/motion/action_info.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/actions/character/speederchase.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"

#include <stdlib.h>
#include "legoapi/items/collect/torpedo.h"
#include "gamelib/util/gamelib_util_types.h"
#include "legoapi/audio/sfx.h"
#include "legoapi/gizmos/door/securitydoors.h"
#include "legoapi/props/system/socksys.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/render/fx/spline_position.h"
#include "legoapi/world/level.h"
#include "legoapi/world/mission.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/nuang.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/nu3d/nutexanm.h"
#include "legoapi/gizmo/base/gizactions.h"
#include "legoapi/items/base/apiobject.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/numath/nuvec4.h"
#include "nu2api/numusic/sfx.h"
#include <float.h>
#include <string.h>
#include "gameapi/ai/aisys/aisys.h"
#include "gameapi/ai/aisys/aipath.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/numechptr.hpp"
#include "nu2api/nucore/nuvuvec.hpp"
#include "nu2api/nu3d/nuspline.h"
#include <stdio.h>
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nurndrstat.h"
#include "nu2api/nufile/nufile.h"
#include <math.h>
#include "legoapi/audio/audio.h"
#include "gameapi/edtools/edui.h"
#include "legoapi/characters/core/CharacterObjectInterface.h"
#include "legoapi/menus/screens/store.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/core/input/timer.h"
#include "nu2api/nucore/numemory.h"
#include "nu2api/nufile/nufpar.h"
#include "legoapi/items/base/animpacket.h"
#include "legoapi/gizmo/base/GizBuildItObjectInterface.h"
#include "legoapi/gizmo/base/GizForceObjectInterface.h"
#include "legoapi/gizmo/base/GizLeverObjectInterface.h"
#include "legoapi/gizmo/base/GizObstacleObjectInterface.h"
#include "legoapi/gizmo/base/GizPanelObjectInterface.h"
#include "legoapi/gizmo/base/GizTurretObjectInterface.h"
#include "legoapi/gizmo/base/HatMachineObjectInterface.h"
#include "legoapi/gizmo/base/TeleportObjectInterface.h"
#include "legoapi/gizmos/trigger/ai.h"
#include "gameframework/saveload.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "legoapi/world/levels/podrace.h"
#include <stdint.h>
#include "nu2api/nucore/nulist.h"
#include "gameapi/ai/aisys/aiscript_types.h"
#include "editor/edpath.h"
#include "nu2api/nucore/common.h"
#include "editor/aieditor_state.h"
#include "nu2api/numath/nuplane.h"
#include "editor/aieditor_settings.h"
#include "nu2api/nu3d/numtl.h"
#include "editor/edpath_types.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/render/core/SwipeDecalRenderer.h"
#include "nu2api/nu3d/nudlist.h"
#include "nu2api/nu3d/android/nugscn_android.h"
#include "nu2api/nucore/bgproc.h"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nuthread.h"
#include "nu2api/nu3d/nuprim.h"
#include "nu2api/nu3d/nupostparams.h"
#include "legoapi/render/fx/game_deb.h"
#include <stddef.h>
#include <ctype.h>
#include "legoapi/world/areas.h"
#include "nu2api/numusic/numusic.h"
#include <stdarg.h>
#include <limits.h>
#include "legoapi/actions/movement/climbing.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/ai/game/creature.h"

i32 (*Fighting_WeaponInActionFn)(GameObject_s *) = NULL;
i32 (*Fighting_WeaponOutActionFn)(GameObject_s *) = NULL;
i32 WeaponInOut_NoAIJediSfx = 0;
i32 (*CanStartHoldFn)(GameObject_s *) = NULL;
i32 (*Punch_GetDamageFn)(GameObject_s *, GameObject_s *);
void (*Punch_HitExtraCodeFn)(GameObject_s *, nuvec_s *);
void (*Punch_HitHoldFn)(GameObject_s *, GameObject_s *);

f32 PUNCHGAP = 0.3f;
f32 PUNCHCHARGAP = 0.6f;
i32 CanPunchGirls = 1;

extern BLADE_s BladeTab[4];

// Original action/context lookup data, with its arrays and pointers in one owner.

extern i32 LevFlag[4];

extern "C" {
extern AICONDITIONDEF lego_aiconditiondefs[178];

    static_assert(sizeof(lego_aiconditiondefs) / sizeof(lego_aiconditiondefs[0]) == 178,
                  "complete game AI condition registry");

}

// ThingManager objects return to the theMemoryManager pool (D0 @0x425a50).
inline void ThingManager::operator delete(void *thing, usize size) {
    theMemoryManager.FreePool(thing, size);
}

// ---- Misc player/gameobject helpers relocated from doorstubs.cpp ----

// This alignment affects PodRaceAUpdate codegen even though the linked address is 32-byte aligned.

DECOMP_ASSERT(sizeof(speedervals) == 0x70, "Speeder chase tuning table size");

struct nuvec_s;

extern AIACTIONDEF api_aiactiondefs[55];
extern AICONDITIONDEF api_aiconditiondefs[50];

DECOMP_ASSERT(sizeof(api_aiactiondefs) == 0x294, "API action registry size");

DECOMP_ASSERT(sizeof(api_aiconditiondefs) == 0x258, "API condition registry size");

struct EDCREATURE_s;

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

static inline void FastWeaponInSfx(GameObject_s *object) {
    if (object->weapon_scale_state == WEAPON_SCALE_RETRACTING)
        return;
    const i32 current_animation = CurrentAnim(&object->apiobj.anim_packet);
    if (current_animation != -1) {
        ANIMLIST_s *animation =
            static_cast<ANIMLIST_s *>(object->apiobj.character_model->model_data_a[current_animation]);
        if (animation != NULL && (animation->flags & CHARACTER_ANIMATION_FLAG_GUN_ON) != 0)
            return;
    }
    const u32 model_flags = object->apiobj.character_data->model_flags;
    if ((model_flags & CHARACTER_MODEL_FLAG_JEDI) != 0) {
        if (object->apiobj.field_0x27c != -1 || WeaponInOut_NoAIJediSfx == 0) {
            GameAudio_PlaySfx(0x3d, &object->apiobj.collision_position, GameAudio_GetPlrSfxBits(object), 1);
        }
    } else if ((model_flags & CHARACTER_MODEL_FLAG_ALTERNATE_WEAPON) != 0) {
        GameAudio_PlaySfx(0x42, &object->apiobj.collision_position, 0, 1);
    }
}

static inline void FastWeaponOutSfx(GameObject_s *object) {
    if (object->weapon_scale_state == WEAPON_SCALE_EXTENDING)
        return;
    const i32 current_animation = CurrentAnim(&object->apiobj.anim_packet);
    if (current_animation != -1) {
        ANIMLIST_s *animation =
            static_cast<ANIMLIST_s *>(object->apiobj.character_model->model_data_a[current_animation]);
        if (animation != NULL && (animation->flags & CHARACTER_ANIMATION_FLAG_GUN_OFF) != 0)
            return;
    }
    const u32 model_flags = object->apiobj.character_data->model_flags;
    if ((model_flags & CHARACTER_MODEL_FLAG_JEDI) != 0) {
        if (object->apiobj.field_0x27c != -1 || WeaponInOut_NoAIJediSfx == 0) {
            GameAudio_PlaySfx(0x3e, &object->apiobj.collision_position, GameAudio_GetPlrSfxBits(object), 1);
        }
    } else if ((model_flags & CHARACTER_MODEL_FLAG_ALTERNATE_WEAPON) != 0) {
        GameAudio_PlaySfx(0x43, &object->apiobj.collision_position, 0, 1);
    }
}

// Original 0x4f2e50, 258 bytes. The original returns an integer.
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent, f32 gap) {
    i32 result = 0;
    if (object->force_target != NULL) {
        NUVEC forward, difference;
        NuVecRotateY(&forward, &v001, object->apiobj.field_0x276);
        f32 distance = NuVecDistSqr(&opponent->apiobj.position, &object->apiobj.position, &difference);
        f32 dot = forward.x * difference.x + forward.z * difference.z;
        if ((static_cast<i8>(object->context_flags) < 0 && dot <= 0.0f) ||
            (static_cast<i8>(object->context_flags) >= 0 && dot >= 0.0f)) {
            f32 radius = object->apiobj.field_0x1dc + opponent->apiobj.field_0x1dc + gap;
            result = distance < radius * radius;
        }
    }
    return result;
}

void SetWeaponOut(GameObject_s *object) {
    const i8 context = object->character_context;
    if (context != -1 && (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
        object->character_context = -1;
    }
    object->weapon_scale = 1.0f;
    object->weapon_out_timer = 0.0f;
    object->field_0xe22 |= GAMEOBJECT_E22_FLAG_WEAPON_ANIMATION;
    object->weapon_scale_state = WEAPON_SCALE_IDLE;
}

void FastWeaponOut(GameObject_s *object, i32 force_sound) {
    const i8 context = object->character_context;
    if (context != -1 && (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
        object->character_context = -1;
    }
    if ((force_sound != 0) && object->weapon_scale == 0.0f)
        FastWeaponOutSfx(object);
    object->weapon_scale_rate = 5.0f;
    object->weapon_out_timer = 0.0f;
    object->weapon_scale_state = WEAPON_SCALE_EXTENDING;
}

void SlowWeaponOut(GameObject_s *object) {
    if (LEGOCONTEXT_WEAPONOUT != -1 && Fighting_WeaponOutActionFn != NULL) {
        const i32 action = Fighting_WeaponOutActionFn(object);
        if (action != -1 && object->apiobj.character_model->model_data_b[action] != NULL) {
            const f32 end = NuAnimEndFrame(object->apiobj.character_model->model_data_b[action]);
            f32 start = AnimListFrame(object->apiobj.character_model, action, 0);
            if (start < 1.0f)
                start = 1.0f;
            if (start >= 1.0f && start < end) {
                const f32 finish = AnimListFrame(object->apiobj.character_model, action, 1);
                if (finish > end || finish > start) {
                    object->context_animation = action;
                    object->character_context = LEGOCONTEXT_WEAPONOUT;
                    object->context_animation_timer =
                        AnimDuration(object->id, object->context_animation, 0.0f, 0.0f, 1);
                    object->weapon_scale = 0.0f;
                    object->weapon_out_timer = 0.0f;
                    return;
                }
            }
        }
    }
    FastWeaponOut(object, 1);
}

void KeepWeaponOut(GameObject_s *object) {
    object->weapon_scale = 1.0f;
    object->field_0xe22 |= GAMEOBJECT_E22_FLAG_WEAPON_ANIMATION;
    object->weapon_scale_state = WEAPON_SCALE_IDLE;
    object->keep_weapon_out = 1;
}

void SetWeaponIn(GameObject_s *object) {
    const i8 context = object->character_context;
    if (context != -1 && (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
        object->character_context = -1;
    }
    object->weapon_scale = 0.0f;
    object->field_0xe22 &= ~GAMEOBJECT_E22_FLAG_WEAPON_ANIMATION;
    object->weapon_scale_state = WEAPON_SCALE_IDLE;
}

void FastWeaponIn(GameObject_s *object, i32 force_sound) {
    const i8 context = object->character_context;
    if (context != -1 && (context == LEGOCONTEXT_WEAPONIN || context == LEGOCONTEXT_WEAPONOUT)) {
        object->character_context = -1;
    }
    if ((force_sound != 0) && object->weapon_scale == 1.0f)
        FastWeaponInSfx(object);
    object->weapon_scale_rate = 5.0f;
    object->weapon_scale_state = WEAPON_SCALE_RETRACTING;
}

void SlowWeaponIn(GameObject_s *object) {
    if (LEGOCONTEXT_WEAPONIN != -1) {
        // Retail indexes the model data without checking for a -1 action.
        const i32 action = Fighting_WeaponInActionFn != NULL ? Fighting_WeaponInActionFn(object) : -1;
        if (object->apiobj.character_model->model_data_b[action] != NULL) {
            const f32 end = NuAnimEndFrame(object->apiobj.character_model->model_data_b[action]);
            f32 start = AnimListFrame(object->apiobj.character_model, action, 0);
            if (start < 1.0f)
                start = 1.0f;
            if (start >= 1.0f && start < end) {
                const f32 finish = AnimListFrame(object->apiobj.character_model, action, 1);
                if (finish > end || finish > start) {
                    object->context_animation = action;
                    object->character_context = LEGOCONTEXT_WEAPONIN;
                    object->context_animation_timer =
                        AnimDuration(object->id, object->context_animation, 0.0f, 0.0f, 1);
                    object->weapon_scale = 1.0f;
                    return;
                }
            }
        }
    }
    FastWeaponIn(object, 1);
}

void WeaponOutCode(GameObject_s *object) {
    object->weapon_out_timer += FRAMETIME;
    if (TouchHacks::ShouldKeepWeaponOut(*object)) {
        object->weapon_out_timer = 0.0f;
        if ((object->field_0xe22 & GAMEOBJECT_E22_FLAG_WEAPON_ANIMATION) == 0 && object->character_context != 7) {
            if (object->weapon_scale_state == WEAPON_SCALE_IDLE && object->apiobj.field_0x27d != 0 &&
                object->pad_gamepad->input_magnitude == 0.0f) {
                void **models = object->apiobj.character_model->model_data_b;
                i32 action = 17;
                if (object->apiobj.character_data->game_character->uses_weapon_action == 0)
                    action = (object->apiobj.character_data->model_flags & 0x80) != 0 ? 127 : 17;
                if (models[action] != NULL &&
                    (object->character_context == -1 || (CInfo[object->character_context].flags & 4) != 0)) {
                    SlowWeaponOut(object);
                } else {
                    FastWeaponOut(object, 1);
                }
            } else {
                FastWeaponOut(object, 1);
            }
        }
    } else if (TouchHacks::ShouldPutWeaponAway(*object) &&
               (object->field_0xe22 & GAMEOBJECT_E22_FLAG_WEAPON_ANIMATION) != 0 && object->character_context != 6) {
        SlowWeaponIn(object);
    }
    if (LEGOCONTEXT_WEAPONOUT == -1 || object->character_context != LEGOCONTEXT_WEAPONOUT)
        return;
    if (object->pad_gamepad->input_magnitude > 0.0f &&
        (object->apiobj.character_data->game_character->field_0x94 & 0x1000) == 0) {
        if (object->weapon_scale == 0.0f && object->weapon_scale_state != WEAPON_SCALE_EXTENDING) {
            FastWeaponOut(object, 0);
        }
        object->character_context = -1;
        return;
    }
    ANIMPACKET_s &packet = object->apiobj.anim_packet;
    const i16 context_animation = object->context_animation;
    if ((packet.blending && packet.blend_animation_b != context_animation) ||
        (!packet.blending && packet.animation_index != context_animation)) {
        object->weapon_scale = 0.0f;
        return;
    }
    const f32 start = AnimListFrame(object->apiobj.character_model, object->context_animation, 0);
    object->context_animation_timer -= FRAMETIME;
    if (!(object->context_animation_timer <= 0.0f)) {
        if (object->weapon_scale != 0.0f || object->weapon_scale_state == WEAPON_SCALE_EXTENDING ||
            packet.requested_animation != object->context_animation)
            return;
        const f32 time = *(packet.blending ? &packet.blend_target_time : &packet.current_time);
        if (!(time >= start))
            return;
    } else {
        object->character_context = -1;
        if (object->weapon_scale != 0.0f)
            return;
    }
    const f32 end = AnimListFrame(object->apiobj.character_model, object->context_animation, 1);
    object->weapon_scale_state = WEAPON_SCALE_EXTENDING;
    object->weapon_scale_rate = 1.0f / AnimDuration(object->id, object->context_animation, start, end, 0);
    if ((object->apiobj.character_data->model_flags & CHARACTER_MODEL_FLAG_JEDI) != 0) {
        if (object->apiobj.field_0x27c != -1 || WeaponInOut_NoAIJediSfx == 0) {
            GameAudio_PlaySfx(0x3e, &object->apiobj.collision_position, GameAudio_GetPlrSfxBits(object), 1);
        }
    } else {
        GameAudio_PlaySfx(0x43, &object->apiobj.collision_position, 0, 1);
    }
    ResetCharacterIdle(object, 1, GetDefaultIdle(object));
}

void WeaponInCode(GameObject_s *object) {
    if (LEGOCONTEXT_WEAPONIN == -1 || object->character_context != LEGOCONTEXT_WEAPONIN)
        return;
    GAMECHARACTERDATA *data = object->apiobj.character_data->game_character;
    if (object->pad_gamepad->input_magnitude > 0.0f && (data->field_0x94 & 0x1000) == 0) {
        if (object->weapon_scale == 1.0f && object->weapon_scale_state != WEAPON_SCALE_RETRACTING) {
            FastWeaponIn(object, 0);
        }
        object->character_context = -1;
        return;
    }
    ANIMPACKET_s &packet = object->apiobj.anim_packet;
    const i16 animation = packet.blending ? packet.blend_animation_b : packet.animation_index;
    if (animation != object->context_animation) {
        object->weapon_scale = 1.0f;
        return;
    }
    const f32 start = AnimListFrame(object->apiobj.character_model, object->context_animation, 0);
    object->context_animation_timer -= FRAMETIME;
    if (object->context_animation_timer <= 0.0f) {
        object->character_context = -1;
        if (object->weapon_scale != 1.0f)
            return;
    } else {
        if (object->weapon_scale != 1.0f || object->weapon_scale_state == WEAPON_SCALE_RETRACTING ||
            packet.requested_animation != object->context_animation)
            return;
        const f32 time = packet.blending ? packet.blend_target_time : packet.current_time;
        if (!(time >= start))
            return;
    }
    const f32 end = AnimListFrame(object->apiobj.character_model, object->context_animation, 1);
    object->weapon_scale_state = WEAPON_SCALE_RETRACTING;
    object->weapon_scale_rate = 1.0f / AnimDuration(object->id, object->context_animation, start, end, 0);
    if ((object->apiobj.character_data->model_flags & CHARACTER_MODEL_FLAG_JEDI) != 0) {
        if (object->apiobj.field_0x27c != -1 || WeaponInOut_NoAIJediSfx == 0) {
            GameAudio_PlaySfx(0x3d, &object->apiobj.collision_position, GameAudio_GetPlrSfxBits(object), 1);
        }
    } else {
        GameAudio_PlaySfx(0x42, &object->apiobj.collision_position, 0, 1);
    }
    ResetCharacterIdle(object, 1, GetDefaultIdle(object));
}

void KeepWeaponIn(GameObject_s *object) {
    object->weapon_scale = 0.0f;
    object->field_0xe22 &= ~GAMEOBJECT_E22_FLAG_WEAPON_ANIMATION;
    object->weapon_scale_state = WEAPON_SCALE_IDLE;
    object->keep_weapon_out = 0;
}

void AutoWeaponOnOff(GameObject_s *object) {
    const i8 context = object->character_context;
    if (context != -1 && (context == LEGOCONTEXT_WEAPONOUT || context == LEGOCONTEXT_WEAPONIN))
        return;
    const i32 index = CurrentAnim(&object->apiobj.anim_packet);
    if (index == -1)
        return;
    ANIMLIST_s *animation = static_cast<ANIMLIST_s *>(object->apiobj.character_model->model_data_a[index]);
    const u32 flags = animation->flags;
    const ANIMPACKET_s &packet = object->apiobj.anim_packet;
    if ((flags & CHARACTER_ANIMATION_FLAG_GUN_OFF) != 0) {
        if (object->weapon_scale > 0.0f) {
            if ((packet.flags & ANIMPACKET_FLAG_ANIMATION_CHANGED) != 0) {
                if (packet.blending != 0)
                    FastWeaponIn(object, 0);
                else
                    SetWeaponIn(object);
            } else if (object->weapon_scale_state != WEAPON_SCALE_RETRACTING) {
                SetWeaponIn(object);
            }
        }
    } else if ((flags & CHARACTER_ANIMATION_FLAG_GUN_ON) != 0 && object->weapon_scale < 1.0f) {
        if ((packet.flags & ANIMPACKET_FLAG_ANIMATION_CHANGED) != 0) {
            if (packet.blending != 0)
                FastWeaponOut(object, 0);
            else
                SetWeaponOut(object);
        } else if (object->weapon_scale_state != WEAPON_SCALE_EXTENDING) {
            SetWeaponOut(object);
        }
    }
}

void WeaponScalingCode(GameObject_s *object) {
    switch (object->weapon_scale_state) {
        case WEAPON_SCALE_EXTENDING:
            object->weapon_scale = SeekLinearF(object->weapon_scale, 1.0f, object->weapon_scale_rate * FRAMETIME);
            if (object->weapon_scale >= 1.0f) {
                object->weapon_scale_state = WEAPON_SCALE_IDLE;
                object->field_0xe22 |= GAMEOBJECT_E22_FLAG_WEAPON_ANIMATION;
            }
            break;
        case WEAPON_SCALE_RETRACTING:
            object->weapon_scale = SeekLinearF(object->weapon_scale, 0.0f, object->weapon_scale_rate * FRAMETIME);
            if (object->weapon_scale <= 0.0f) {
                object->weapon_scale_state = WEAPON_SCALE_IDLE;
                object->field_0xe22 &= ~GAMEOBJECT_E22_FLAG_WEAPON_ANIMATION;
            }
            break;
        default:
            break;
    }
}

i32 NewBlockAction(GameObject_s *object) {
    i32 actions[3];
    i32 count = 0;
    for (i32 action = 0; count < 3 && action < apicharsys->model_id_capacity; ++action) {
        if ((ActionInfo[action].flags & 8) != 0 && object->apiobj.character_model->model_data_b[action] != NULL) {
            actions[count++] = action;
        }
    }
    if (count == 0)
        return 0;
    i32 action;
    if (count > 1) {
        do {
            action = actions[qrand() / (0xffff / count + 1)];
        } while (action == object->previous_block_animation);
    } else {
        action = actions[0];
    }
    object->previous_block_animation = action;
    object->context_animation = action;
    return 1;
}

void BlockSfx(GameObject_s *object) {
    GameObject_s *target = object->force_target;
    if (target != NULL) {
        const u32 context_flags = CInfo[target->character_context].flags;
        if ((context_flags & 0x4000000) != 0 || ((context_flags & 0x8000000) != 0 && (target->jump_flags & 2) != 0)) {
            const i32 sfx_bits = GameAudio_GetPlrSfxBits(target);
            GameAudio_PlaySfx(0x3f, &object->apiobj.collision_position, sfx_bits, 0);
        }
    }
}

i32 CanStepBack(GameObject_s *object) {
    i8 context = object->character_context;
    if ((CInfo[context].flags & 0x10000) != 0 ||
        (LEGOCONTEXT_JUMP != -1 && LEGOCONTEXT_JUMP == context && object->action_movement_state == 3)) {
        return 1;
    }
    GAMECHARACTERDATA *character = object->apiobj.character_data->game_character;
    if ((character->flags_090 & 0x8000) != 0 && LEGOCONTEXT_COMBO != 0 && LEGOCONTEXT_COMBO == context) {
        return 1;
    }
    return 0;
}

i32 StepBackFromTarget(GameObject_s *object) {
    NUVEC *target_position;
    float inner_distance;
    float outer_distance;
    if (object->blowup_target != NULL) {
        target_position = &object->blowup_target->mid_position;
        if ((LEGOCONTEXT_COMBO != -1 && LEGOCONTEXT_COMBO == object->character_context) ||
            (LEGOCONTEXT_JUMP != -1 && LEGOCONTEXT_JUMP == object->character_context &&
             object->action_movement_state == 3)) {
            float target_radius = object->blowup_target->target_scale;
            inner_distance = object->apiobj.collision_radius * 1.75f + target_radius;
            outer_distance = object->apiobj.collision_radius * 2.25f + target_radius;
        } else {
            inner_distance = object->apiobj.collision_radius * 0.75f + object->blowup_target->target_scale;
            outer_distance = object->apiobj.collision_radius * 1.25f + object->blowup_target->target_scale;
        }
    } else {
        GAMECHARACTERDATA *character = object->apiobj.character_data->game_character;
        if ((character->flags_090 & 0x8000) == 0 || object->force_target == NULL) {
            return 0;
        }
        if ((LEGOCONTEXT_COMBO == -1 || LEGOCONTEXT_COMBO != object->character_context) &&
            (LEGOCONTEXT_JUMP == -1 || LEGOCONTEXT_JUMP != object->character_context ||
             object->action_movement_state != 3)) {
            return 0;
        }
        float target_radius = object->force_target->apiobj.field_0x1dc;
        target_position = &object->force_target->apiobj.collision_position;
        inner_distance = object->apiobj.field_0x1dc * 1.75f + target_radius;
        outer_distance = object->apiobj.field_0x1dc * 2.25f + target_radius;
    }
    float speed = AnimSpeed(object->apiobj.character_model, object->context_animation);
    if (speed != 0.0f) {
        float distance_squared = NuVecXZDistSqr(&object->apiobj.collision_position, target_position, NULL);
        if (!(distance_squared >= outer_distance * outer_distance)) {
            float blend = 1.0f;
            if (!(inner_distance * inner_distance >= distance_squared)) {
                blend = 1.0f - (NuFsqrt(distance_squared) - inner_distance) / (outer_distance - inner_distance);
            }
            speed = (-speed - speed) * blend + speed;
            object->target_velocity.x = NU_SIN_LUT(object->apiobj.movement_facing_angle) * speed;
            object->target_velocity.z = speed * NU_COS_LUT(object->apiobj.movement_facing_angle);
            return 1;
        }
    }
    return 0;
}

void ComboHitFrame(GameObject_s *object, i32 damage) {
    object->context_hit_landed = 1;
    object->sabre_flags |= 5;
    object->sabre_damage = damage;
    if ((object->apiobj.flags_low & 0x80) && Player_HasDoubleWeaponDamage(object)) {
        object->sabre_damage <<= 1;
    }
    BlockSfx(object);
}

void StartHold(GameObject_s *object) {
    if (CanStartHoldFn == NULL)
        return;
    if (CanStartHoldFn(object) == 2) {
        object->hold_timer = 0.0f;
        object->character_context = -1;
        return;
    }
    if (LEGOCONTEXT_HOLD != -1 && NewBlockAction(object) != 0) {
        object->context_animation_timer = 0.3f;
        object->character_context = LEGOCONTEXT_HOLD;
        PlaySabreSfx(NULL, object, NULL, 1);
        return;
    }
    object->character_context = -1;
}

void HoldCode(GameObject_s *object) {
    if (LEGOCONTEXT_HOLD != -1 && object->character_context == LEGOCONTEXT_HOLD) {
        if (object->context_animation_timer > 0.0f)
            object->context_animation_timer -= FRAMETIME;
        else if ((object->pad_gamepad->buttons_held & GAMEPAD_ACTION) == 0)
            object->character_context = -1;
    }
}

void HoldCode_Copy(GameObject_s *object) {
    if (LEGOCONTEXT_HOLD != -1 && object->character_context == LEGOCONTEXT_HOLD) {
        if (object->context_animation_timer > 0.0f)
            object->context_animation_timer -= FRAMETIME;
        else if ((object->pad_gamepad->buttons_held & GAMEPAD_ACTION) == 0)
            object->character_context = -1;
    }
}

void Punch_Hit(GameObject_s *attacker, GameObject_s *target, float, float gap) {
    NUVEC *hit_position = NULL;
    attacker->context_hit_landed = 1;

    if (LEGOCONTEXT_PUNCH != -1 && attacker->character_context == LEGOCONTEXT_PUNCH) {
        ANIMLIST_s *animation =
            static_cast<ANIMLIST_s *>(attacker->apiobj.character_model->model_data_a[attacker->context_animation]);
        if (animation != NULL) {
            attacker->attack_locator = animation->locator;
        }
    }

    if (target != NULL) {
        if ((target->apiobj.field_0x1f8 & 0x1001) == 0x1001 && target->apiobj.field_0x287 == 0 &&
            !(target->apiobj.collision_min.y > attacker->apiobj.collision_max.y) &&
            !(attacker->apiobj.collision_min.y > target->apiobj.collision_max.y)) {
            if (LEGOCONTEXT_HOLD != -1 && target->character_context == LEGOCONTEXT_HOLD) {
                NewBlockAction(target);
                hit_position = &target->apiobj.collision_position;
                if (Punch_HitHoldFn != NULL) {
                    Punch_HitHoldFn(attacker, target);
                }
            } else if (!(target->apiobj.player_controlled &&
                         ((LEGOCONTEXT_PUNCH != -1 && target->character_context == LEGOCONTEXT_PUNCH) ||
                          (LEGOCONTEXT_JUMP != -1 && target->character_context == LEGOCONTEXT_JUMP &&
                           attacker->action_movement_state == 3))) &&
                       ObjOpponentStillThere(attacker, target, gap) != 0) {
                i32 damage;
                if (Punch_GetDamageFn == NULL)
                    damage = 1;
                else
                    damage = Punch_GetDamageFn(attacker, target);
                if (damage != -1 && Cheats_CheckFlags(0x800) != 0) {
                    damage *= 2;
                }

                u32 context_flags = CInfo[target->character_context].flags;
                if ((context_flags & 0x80) == 0) {
                    if ((context_flags & 0x04000000) != 0 ||
                        ((context_flags & 0x08000000) != 0 && (target->jump_flags & 2) != 0) ||
                        CannotKill(target) != 0) {
                        NewRumble(attacker->pad_gamepad->pad, 0.5f, 0);
                        NewRumble(target->pad_gamepad->pad, 0.5f, 0);
                        if (static_cast<i32>(CInfo[target->character_context].flags) >= 0) {
                            target->apiobj.movement_facing_angle =
                                NuAtan2D(attacker->apiobj.collision_position.x - target->apiobj.collision_position.x,
                                         attacker->apiobj.collision_position.z - target->apiobj.collision_position.z);
                        }
                    } else {
                        ObjHitObj(attacker, target, damage, static_cast<u16>(ObjHitObj_Flags(attacker) | 0x40), 0,
                                  1);
                    }
                    hit_position = &target->apiobj.collision_position;
                }

                if ((target->apiobj.field_0x1f8 & 2) == 0) {
                    f32 impulse = target->apiobj.character_data->game_character->run_speed;
                    if (attacker->apiobj.scaled_radius > 1.0f) {
                        impulse /= attacker->apiobj.scaled_radius;
                    }
                    u16 angle = attacker->apiobj.movement_facing_angle;
                    if (static_cast<i8>(attacker->context_flags) < 0) {
                        angle -= 0x8000;
                    }
                    target->apiobj.velocity.x += NU_SIN_LUT(angle) * impulse;
                    target->apiobj.velocity.z += NU_COS_LUT(angle) * impulse;
                }
            }
        }
    } else {
        GIZMOBLOWUP_s *blowup = attacker->blowup_target;
        if (blowup != NULL && (blowup->status_flags & 0x804001) == 0x804000 &&
            !(blowup->bounds_min.y > attacker->apiobj.collision_max.y) &&
            !(attacker->apiobj.collision_min.y > blowup->bounds_max.y)) {
            hit_position = &blowup->mid_position;
            if (GizmoBlowupBlowup(blowup, 1, 1, 1, NULL, 1) != 0) {
                NewBuzz(attacker->pad_gamepad->pad, 0.1f, 0);
            }
            NewRumble(attacker->pad_gamepad->pad, 0.5f, 0);
        }
    }

    if (hit_position != NULL) {
        attacker->movement_runtime_flags |= 1;
        if (attacker->apiobj.player_controlled != 0) {
            GameCam_HitJudder();
        }
    } else {
        attacker->movement_runtime_flags &= ~1;
    }
    if (Punch_HitExtraCodeFn != NULL) {
        Punch_HitExtraCodeFn(attacker, hit_position);
    }
}

