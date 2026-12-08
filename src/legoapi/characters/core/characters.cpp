// Original translation unit reconstructed from the reference address map.
// Functions are defined in original address order.

#include "nu2api/nu3d/nuportal.h"
#include "decomp.h"
#include "gameapi/ai/aisys/aisys.h"
#include "globals.h"
#include "legoapi/legoapi_types.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nucamera.h"
#include "nu2api/nu3d/nutex.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/core/charconfig.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/characters/motion.h"
#include "legoapi/items/base/apiobject.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/menus/screens/store.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmos/trigger/ai.h"
#include "legoapi/props/doors/door.h"
#include "legoapi/world/level.h"
#include "legoapi/world/world.h"
#include "legoapi/world/mission.h"
#include "nu2api/nucore/bgproc.h"
#include "nu2api/nu3d/nudlist.h"
#include "nu2api/nu3d/nuspecial.h"
#include "nu2api/nucore/nustring.h"

#include <string.h>
#include <stdio.h>
#include <math.h>
#include "nu2api/numath/nutrig.h"
#include "gameapi/edtools/edui.h"
#include "MechInputTouch/MechInputTouch_types.h"
#include "gameframework/saveload.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/world/area.h"
#include "legoapi/audio/audio.h"
#include "legoapi/audio/sfx.h"
#include "legoapi/render/core/render.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nufile/nufile.h"
#include "nu2api/numath/nufloat.h"
#include "batman.h"
#include "gameapi/gui/apimenu.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/menus/core/gamehint.h"
#include "gamelib/util/gamelib_util_types.h"
#include "legoapi/render/light/fade_material.h"
#include "legoapi/render/fx/edsplines.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/nu3d/nurndrstat.h"
#include "nu2api/nuandroid/ios_graphics.h"
#include "nu2api/nucore/nuvuvec.hpp"
#include "nu2api/nu3d/nurndr.h"
#include "legoapi/characters/motion/animlist.h"
#include "legoapi/core/input/timer.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/render/core/SwipeDecalRenderer.h"
#include "nu2api/nu3d/android/nugscn_android.h"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nuanim3.h"
#include "nu2api/nucore/nuhgobj.h"
#include "legoapi/misc/supportall.h"
#include "nu2api/nucore/nuthread.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nu3d/nupostparams.h"
#include "legoapi/core/startup/main.h"
#include "legoapi/menus/screens/movies.h"
#include "nu2api/nucore/nupad.h"
#include "nu2api/nucore/nuvideo.h"
#include "legoapi/misc/androidbatman.h"
#include "legoapi/props/system/socksys.h"
#include "nu2api/nucore/numemory.h"
#include "gameapi/edtools/gameapi_edtools_types.h"
#include "nu2api/nucore/nutime.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/numusic/sfx.h"
#include "legoapi/render/fx/game_deb.h"
#include "nu2api/nu3d/android/nutimebar_plain.h"
#include <stddef.h>
#include <float.h>
#include "gameapi/edtools/edanim_internal.h"
#include "gameapi/edtools/edgra.h"
#include "nu2api/nu3d/android/nuobject_android.h"
#include <stdlib.h>
#include <cstdio>
#include "nu2api/nu3d/nuspline.h"
#include <new>
#include "nu2api/numath/nuvec4.h"
#include <stdarg.h>
#include <GLES2/gl2.h>
#include "nu2api/nu3d/android/nutex_ios_ex.h"
#include "nu2api/nucore/common.h"
#include "nu2api/nu3d/nuspecial_internal.h"
#include "nu2api/nu3d/nurendercontext.h"
#include "legoapi/actions/character/speederchase.h"
#include "legoapi/gizmo/base/GizBlowupObjectInterface.h"
#include "legoapi/render/fx/spline_position.h"
#include "nu2api/numath/nuang.h"
#include "legoapi/characters/core/characters.h"

CHARACTERDATA *CDataList = NULL;
i32 CHARCOUNT = 0;
CHARCAT_s *CharCategory = NULL;
i32 CHARCATEGORYCOUNT = 0;
GAMECHARACTERDATA *GCDataList = NULL;
u8 *Game_CharacterSave = NULL;
i32 drawcharicon_find = 0;
f32 drawcharicon_hspecial_dz = 0.0f;
i16 drawcharicon_hspecial_spin = 0;
i32 drawcharicon_i_panel = -1;
f32 drawcharicon_hspecial_scale = 1.0f;

static CHARSCENE_s *CharScene_Area;

// The original table at 0x006281a0.  These are the material animation
// scripts made available before the permanent things scene is loaded.

i32 CharIDFromName(char *name) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if (NuStrICmp(CDataList[i].file, name) == 0) {
            return i;
        }
    }

    return -1;
}

CHARACTERDATA *CDataFromName(char *name) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if (NuStrICmp(CDataList[i].file, name) == 0) {
            return &CDataList[i];
        }
    }

    return nullptr;
}

// Retail copies the first argument into the fourth and appends the animation name there.
i32 RedirectAnim(char *directory, ANIMREDIRECT *redirects, ANIMLIST_s *animation, char *path) {
    if (redirects != NULL) {
        for (ANIMREDIRECT *redirect = redirects; redirect->name != NULL; ++redirect) {
            if (redirect->animation_id != animation->animation_id)
                continue;
            if (NuStrICmp(redirect->name, animation->name) == 0) {
                NuStrCpy(path, directory);
                NuStrCat(path, animation->name);
                animation->flags &= ~CHARACTER_ANIMATION_FLAG_BSA;
                return 1;
            }
        }
    }
    return 0;
}

static inline i32 HeadTurnAllowed(GameObject_s *object) {
    i16 animation;
    if (!object->apiobj.anim_packet.blending) {
        animation = object->apiobj.anim_packet.animation_index;
    } else {
        animation = object->apiobj.anim_packet.blend_animation_b;
        if (animation >= 0 && animation < apicharsys->model_id_capacity &&
            object->apiobj.character_model->model_data_b[animation] != NULL &&
            (static_cast<ANIMLIST_s *>(object->apiobj.character_model->model_data_a[animation])->flags & 0x40)) {
            return 0;
        }
        animation = object->apiobj.anim_packet.blend_animation_a;
    }

    i32 allowed = 1;
    if (animation >= 0 && animation < apicharsys->model_id_capacity &&
        object->apiobj.character_model->model_data_b[animation] != NULL) {
        allowed =
            (static_cast<ANIMLIST_s *>(object->apiobj.character_model->model_data_a[animation])->flags & 0x40) == 0;
    }
    return allowed;
}

void CharScenes_Init(variptr_u *buf, variptr_u *) {
    const usize size = static_cast<usize>(CHARCOUNT) * sizeof(*CharScene_Area);
    const usize area = ALIGN(buf->addr, 4);
    CharScene_Area = reinterpret_cast<CHARSCENE_s *>(area);
    buf->addr = area + size;
    memset(reinterpret_cast<void *>(area), 0, size);
}

void CharScenes_LevelLoad(WORLDINFO *world) {
    if (CHARCOUNT <= 0) {
        return;
    }

    for (i32 i = 0; i < CHARCOUNT; i++) {
        CHARSCENE_s *entry = &world->minikit.character_scenes[i];
        entry->scene = NULL;

        // Check if we should load this character scene
        if ((CharScene_Area == NULL || CharScene_Area[i].scene == NULL) && CDataList[i].has_scene_element &&
            world->cutscene_sys != NULL) {
            // Check if this character is in a cutscene
            u32 *cutscene_flags = *(u32 **)((char *)world->cutscene_sys + 8);
            u32 flag = (cutscene_flags[i >> 5] >> (i & 0x1f)) & 1;
            if (flag != 0) {
                // Load the character scene
                char path[128];
                VARIPTR buf_end = world->unknown_0108;
                sprintf(path, "chars\\%s\\%s.gsc", CDataList[i].dir, CDataList[i].file);
                NUGSCN *scene = NuGScnRead(&world->giz_buffer, buf_end, path);
                entry->scene = scene;
                if (scene != NULL) {
                    NuSpecialFind(scene, &entry->special_scene, CDataList[i].file, 1);
                }
            }
        }
    }
}

static NUGSCN **IconScene;
static char IconPath[0x40] = "stuff\\icons\\";

struct nuhspecial_s;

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

union variptr_u;

// This alignment affects PodRaceAUpdate codegen even though the linked address is 32-byte aligned.

DECOMP_ASSERT(sizeof(speedervals) == 0x70, "Speeder chase tuning table size");

void CharScenes_AreaLoad(APICHARACTERMODELLIST_s *list, variptr_u *buf, variptr_u buf_end) {
    char path[128];
    if (CharScene_Area == NULL) {
        return;
    }

    for (i32 i = 0; i < apicharsys->loaded_model_count; ++i) {
        const i32 model_id = apicharsys->models[i].model_id;
        CHARSCENE_s &entry = CharScene_Area[model_id];
        if (entry.scene == NULL && CDataList[model_id].has_scene_element) {
            // The original reuses the loop counter as InModelList's output index.
            if (InModelList(list, model_id, &i) == 0 || list[i].count == 0) {
                continue;
            }

            sprintf(path, "chars\\%s\\%s.gsc", CDataList[model_id].dir, CDataList[model_id].file);
            entry.scene = NuGScnRead(buf, buf_end, path);
            if (entry.scene != NULL) {
                NuSpecialFind(entry.scene, &entry.special_scene, CDataList[model_id].file, 1);
            }
        }
    }
}

nuhspecial_s *CharScene_FindHSpecial(WORLDINFO_s *world, i32 character_id) {
    nuhspecial_s *special = NULL;
    if (CharScene_Area != NULL && CharScene_Area[character_id].scene != NULL) {
        special = &CharScene_Area[character_id].special_scene;
    } else if (world->minikit.character_scenes[character_id].scene != NULL) {
        special = &world->minikit.character_scenes[character_id].special_scene;
    }
    if (special != NULL && NuSpecialExistsFn(special) == 0) {
        special = NULL;
    }
    return special;
}

void CharScene_Draw(WORLDINFO_s *world, i32 character_id, numtx_s *matrix, numtx_s *reflection_matrix) {
    nuhspecial_s *special = CharScene_FindHSpecial(world, character_id);
    if (special != NULL) {
        if (matrix != NULL) {
            NuSpecialDrawAt(special, matrix);
        }
        if (reflection_matrix != NULL) {
            NuSpecialDrawAt(special, reflection_matrix);
        }
    }
}

void CharScenes_LevelDump(WORLDINFO_s *world) {
    CHARSCENE_s *scenes = world->minikit.character_scenes;
    if (scenes != NULL) {
        for (i32 i = 0; i < CHARCOUNT; ++i) {
            if (world->minikit.character_scenes[i].scene != NULL) {
                NuGScnRemove(world->minikit.character_scenes[i].scene);
            }
            world->minikit.character_scenes[i].scene = NULL;
        }
    }
}

void CharScenes_AreaDump() {
    if (CharScene_Area == NULL) {
        return;
    }
    for (i32 i = 0; i < CHARCOUNT; ++i) {
        if (CharScene_Area[i].scene != NULL) {
            NuGScnRemove(CharScene_Area[i].scene);
        }
        CharScene_Area[i].scene = NULL;
    }
}

void IconScenes_Init(char *path, variptr_u *buf, variptr_u *) {
    const usize table_size = static_cast<usize>(CHARCOUNT) * sizeof(*IconScene);
    IconScene = reinterpret_cast<NUGSCN **>(ALIGN(buf->addr, 4));
    buf->addr = reinterpret_cast<usize>(IconScene) + table_size;
    memset(IconScene, 0, table_size);

    if (path != NULL && NuStrLen(path) <= 0x3f) {
        NuStrCpy(IconPath, path);
    }
}

NUGSCN *IconScene_FindById(i32 character_id) {
    if (character_id < 0 || character_id >= CHARCOUNT) {
        return NULL;
    }
    return IconScene[character_id];
}

void IconScenes_Load(APICHARACTERMODELLIST_s *list, i32, variptr_u *buf, variptr_u *buf_end) {
    if (list == NULL || IconScene == NULL) {
        return;
    }

    for (; list->model_id != -1; ++list) {
        const i32 character_id = list->model_id;
        if (IconScene[character_id] != NULL || list->count == 0) {
            continue;
        }

        const i32 object_index = CDataList[character_id].field20_0x42;
        if (object_index == -1) {
            continue;
        }

        char path[0x100];
        NuStrCpy(path, IconPath);
        NuStrCat(path, LevelObject_FindNameFromIndex(object_index));
        NuStrCat(path, ".gsc");
        IconScene[character_id] = NuGScnRead(buf, *buf_end, path);
        if (IconScene[character_id] != NULL && IconScene[character_id]->display_list != NULL) {
            IconScene[character_id]->display_list->flags |= NU_DISPLAYSCENE_FLAG_NEEDS_BUILD;
        }
    }
}

void IconScenes_Dump() {
    if (IconScene == NULL) {
        return;
    }

    for (i32 i = 0; i < CHARCOUNT; ++i) {
        if (IconScene[i] != NULL) {
            NuGScnRemove(IconScene[i]);
            IconScene[i] = NULL;
        }
    }
}

void DrawCharIcon(i32 character_id, float x, float y, float z, float scale, i32 frame_object_id, float character_alpha,
                  float frame_alpha, i32 draw_character, nuhspecial_s *override_special) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    const u16 character_spin = static_cast<u16>(drawcharicon_hspecial_spin);
    drawcharicon_hspecial_spin = 0;

    if (ObjTabList == NULL || world == NULL) {
        return;
    }

    nuhspecial_s special;
    if (drawcharicon_find != 0) {
        NuSpecialFind(things_scene, &special, ObjTabList[frame_object_id].name, 1);
    } else {
        special = world->lev_objs[frame_object_id].special;
    }

    if (NuSpecialExistsFn(&special) != 0) {
        DrawPanel3DObject(x, y, z + 1.0f, scale, scale, scale, 0, 0, 0, &special, 0, frame_alpha);
    }

    if (draw_character != 0) {
        if (override_special != NULL && NuSpecialExistsFn(override_special) != 0) {
            const f32 special_scale = scale * drawcharicon_hspecial_scale;
            DrawPanel3DObject(x, y, z + 1.0f + drawcharicon_hspecial_dz, special_scale, special_scale, special_scale, 0,
                              character_spin, 0, override_special, 0, character_alpha);
        } else {
            i32 icon_object_id;
            if (character_id == -1) {
                icon_object_id = LEGOOBJ_ICON_QUESTION;
            } else {
                icon_object_id = CDataList[character_id].field20_0x42;
                if (icon_object_id != -1 && GCDataList[character_id].uses_weapon_action == 0 &&
                    icon_object_id != LEGOOBJ_ICON_WEIRDO) {
                    ++icon_object_id;
                }
            }

            if (icon_object_id != -1) {
                if (drawcharicon_find != 0) {
                    NUGSCN *icon_scene = character_id == -1 ? NULL : IconScene_FindById(character_id);
                    if (icon_scene != NULL) {
                        NuSpecialFind(icon_scene, &special, ObjTabList[icon_object_id].name, 1);
                    } else {
                        NuSpecialFind(things_scene, &special, ObjTabList[icon_object_id].name, 1);
                    }
                } else {
                    special = world->lev_objs[icon_object_id].special;
                }

                if (NuSpecialExistsFn(&special) != 0) {
                    DrawPanel3DObject(x, y, z + 1.0f, scale, scale, scale, 0, 0, 0, &special, 0, character_alpha);
                }
            }
        }
    }

    drawcharicon_find = 0;
    drawcharicon_i_panel = -1;
}

i32 LayerFromName(GAMECHARACTERDATA_s *character, char *name) {
    for (i32 i = 0; i < character->layer_count; ++i) {
        if (NuStrICmp(name, character->layers[i].name) == 0) {
            return character->layers[i].mask_bit;
        }
    }
    return -1;
}

i32 MakeLayerList_Name(CHARACTERMODEL_s *model, i16 *output, u32 mask) {
    if (output == NULL || model == NULL)
        return 0;
    GAMECHARACTERDATA_s *data = &GCDataList[model->model_id];
    i32 count = 0;
    u32 flag = 1;
    for (i32 bit = 0; bit < 32; ++bit, flag <<= 1) {
        if ((mask & flag) == 0 || bit >= data->layer_count)
            continue;
        i32 layer;
        if (data->layer_lookup == NULL) {
            for (layer = 0; layer < data->layer_count; ++layer) {
                if (data->layers[layer].mask_bit == bit)
                    break;
            }
            if (layer == data->layer_count)
                continue;
        } else {
            layer = data->layer_lookup[bit];
            if (layer == -1)
                continue;
        }
        const i16 hierarchy_layer = data->layers[layer].hierarchy_layer_index;
        if (hierarchy_layer != -1) {
            ++count;
            *output++ = hierarchy_layer;
        }
    }
    return count;
}

void CharCategories_Init(CHARCATEGORY *categories) {
    CharCategory = categories;
    CHARCATEGORYCOUNT = 0;
    if (categories != NULL) {
        for (; categories->name != NULL; categories++)
            CHARCATEGORYCOUNT++;
    }
}

i32 CharCategory_FindByName(char *name) {
    if (CharCategory != NULL) {
        for (i32 i = 0; i < CHARCATEGORYCOUNT; i++) {
            if (NuStrICmp(CharCategory[i].name, name) == 0)
                return i;
        }
    }
    return -1;
}

i32 CharCategory_IsCategory(GameObject_s *object, i32 index) {
    if (index < 0 || index >= CHARCATEGORYCOUNT)
        return 0;
    CHARCAT_s *category = &CharCategory[index];
    if (category->model_flags != 0) {
        if ((category->model_flags & 8) != 0 &&
            object->apiobj.character_data->game_character->flag094_1_7)
            return 0;
        if ((object->apiobj.character_data->model_flags & category->model_flags) != category->model_flags)
            return 0;
    }
    if (category->game_flags != 0 &&
        (object->apiobj.character_data->game_character->flags_090 & category->game_flags) !=
            category->game_flags)
        return 0;
    return 1;
}

// Original characters.cpp cluster: SetMoveAndAnimateFunctions (ELF 0x460dc0)
// follows the scene/category helpers and precedes character model loading.
void SetMoveAndAnimateFunctions(u32 model_flag_mask, u32 model_flag_value, u32 game_flag_mask, u32 game_flag_value,
                                i32 movement_type, void *move_function, void *animate_function, void *draw_function) {
    for (i32 i = 0; i < CHARCOUNT; ++i) {
        if (model_flag_mask != 0 && (CDataList[i].model_flags & model_flag_mask) != model_flag_value)
            continue;
        if (game_flag_mask != 0 && (GCDataList[i].flags_090 & game_flag_mask) != game_flag_value)
            continue;
        if (movement_type != -1 && static_cast<i8>(GCDataList[i].uses_weapon_action) != movement_type)
            continue;
        if (move_function != NULL)
            CDataList[i].move_fn = reinterpret_cast<CHARACTERUPDATEFN>(move_function);
        if (animate_function != NULL)
            CDataList[i].animate_fn = reinterpret_cast<CHARACTERUPDATEFN>(animate_function);
        if (draw_function != NULL)
            CDataList[i].draw_fn = reinterpret_cast<CHARACTERUPDATEFN>(draw_function);
    }
}

void GameLoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append, VARIPTR *buf, VARIPTR *buf_end, i32 area_models,
                             i32 area) {
    if (area_models != 0 && CutScenePlayer_Active() != 0 && area != -1 && &ADataList[area] != HUB_ADATA) {
        area_models = 0;
    }

    APILoadCharacterModels(list, append, buf, *buf_end, area_models);
}

i32 InModelListDataFlags(APICHARACTERMODELLIST_s *models, u32 model_flags, u32 game_flags, i32 require_hats,
                         i32 reject_flag_40) {
    if (models == nullptr)
        return 0;
    for (; models->model_id != -1; ++models) {
        if (Collection_Got(models->model_id) == 0)
            continue;
        const i32 id = models->model_id;
        if ((GCDataList[id].flags_090 & game_flags) != game_flags ||
            (CDataList[id].model_flags & model_flags) != model_flags)
            continue;
        if (reject_flag_40 != 0 && (GCDataList[id].flags_094[1] & 0x40) != 0)
            continue;
        if ((model_flags & 8) != 0 && GCDataList[id].flag094_1_7)
            continue;
        if (require_hats != 0) {
            if (CanWearHatsInFreePlay(id) == 0)
                continue;
        }
        return 1;
    }
    return 0;
}

i32 RandomIDFromFlags(u32 model_flags, u32 game_flags, i32 require_hat, APICHARACTERMODELLIST_s *excluded,
                      i32 exclude_hidden) {
    i16 candidates[500];
    i32 count = 0;
    const u32 big_head = model_flags & 8;
    CHARACTERDATA *character = CDataList;
    for (i32 id = 0; id < CHARCOUNT; ++id, ++character) {
        if (excluded != NULL && InModelList(excluded, id, NULL) != 0) {
            continue;
        }
        if (Game_Customiser != NULL &&
            (Game_Customiser->character_ids[0] == id || Game_Customiser->character_ids[1] == id)) {
            continue;
        }
        GAMECHARACTERDATA *game_character = character->game_character;
        if (character->move_fn == Move_DEFAULT || (game_character->flags_090 & game_flags) != game_flags ||
            (character->model_flags & model_flags) != model_flags ||
            (exclude_hidden != 0 && (game_character->flags_094[1] & 0x40) != 0) ||
            (big_head != 0 && game_character->flag094_1_7) || Collection_Got(id) == 0) {
            continue;
        }
        if (require_hat != 0 && CanWearHatsInFreePlay(id) == 0) {
            continue;
        }
        if (count < 500) {
            candidates[count++] = id;
        }
    }
    if (count == 0) {
        return -1;
    }
    if (count != 1) {
        return candidates[qrand() / (0xffff / count + 1)];
    }
    return candidates[0];
}

static CHARVARIANT *CharVariant;
static i32 CHARVARIANTCOUNT;

void CharVariants_Init(CHARVARIANT *variants, i32 count) {
    if (count > 0 && variants != NULL) {
        CharVariant = variants;
        CHARVARIANTCOUNT = count;
    }
}

i32 CharVariant_Find(char *name) {
    if (CharVariant != NULL && CHARVARIANTCOUNT > 0) {
        for (i32 i = 0; i < CHARVARIANTCOUNT; ++i) {
            if (NuStrICmp(CharVariant[i].name, name) == 0)
                return i;
        }
    }
    return -1;
}

void AddFootSteps(GameObject_s *object) {
    ANIMPACKET_s &packet = object->apiobj.anim_packet;
    if (packet.blending != 0 || packet.animation_index == -1)
        return;
    CHARACTERMODEL_s *model = object->apiobj.character_model;
    const i32 animation = packet.animation_index;
    if (model->model_data_b[animation] == NULL)
        return;
    ANIMLIST_s *config = static_cast<ANIMLIST_s *>(model->model_data_a[animation]);
    if ((config->flags & CHARACTER_ANIMATION_FLAG_FOOTSTEPS) == 0 || packet.previous_time == packet.current_time)
        return;
    const i32 advancing = (packet.flags & ANIMPACKET_FLAG_LOOPED) != 0 ? packet.previous_time > packet.current_time
                                                                       : packet.current_time > packet.previous_time;
    bool crossed = false;
    if ((config->flags & 0x10000) == 0) {
        if (!(packet.previous_time > packet.current_time)) {
            if (!advancing)
                return;
            for (i32 i = 2; i < 4; ++i) {
                const f32 frame = config->event_frames[i];
                if (frame >= 1.0f && packet.current_time >= frame && frame > packet.previous_time)
                    crossed = true;
            }
        } else {
            if (!advancing)
                return;
            for (i32 i = 2; i < 4; ++i) {
                const f32 frame = config->event_frames[i];
                if (frame >= 1.0f && (packet.current_time >= frame || frame > packet.previous_time))
                    crossed = true;
            }
        }
    } else {
        if (!advancing)
            return;
        if (!(packet.previous_time > packet.current_time)) {
            for (i32 i = 0; i < 4; ++i) {
                const f32 frame = config->event_frames[i];
                if (frame >= 1.0f && packet.current_time >= frame && frame > packet.previous_time)
                    crossed = true;
            }
        } else {
            for (i32 i = 0; i < 4; ++i) {
                const f32 frame = config->event_frames[i];
                if (!(frame < 1.0f) && (packet.current_time >= frame || frame > packet.previous_time))
                    crossed = true;
            }
        }
    }
    if (crossed)
        PlayFootStepSfx(object);
}

void SetHeadTarget(GameObject_s *object, NUVEC *position, i8 priority, f32 time, f32 minimum_delay, f32 maximum_delay) {
    if (position != NULL) {
        if (object->head_target == NULL ||
            (position != object->head_target && object->head_target_priority <= priority)) {
            i32 random = qrand();
            f32 fraction = static_cast<f32>(random) * 1.5259022e-05f;
            object->head_target = position;
            object->head_target_priority = priority;
            f32 delay = maximum_delay * fraction + (1.0f - fraction) * minimum_delay;
            object->head_target_timer = time + delay;
            object->head_target_delay = delay;
        }
        object->head_target_position = *object->head_target;
    } else {
        object->head_target = NULL;
        object->head_target_priority = 0;
        object->head_target_timer = 0.0f;
        object->head_target_delay = 0.0f;
    }
}

void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target, signed char, float, float, float) {
    if (target != NULL && object != NULL && target->apiobj.character_data != NULL) {
        i32 joint = target->apiobj.character_data->game_character->head_locator;
        if (joint != -1)
            SetHeadTarget(object, reinterpret_cast<NUVEC *>(&target->joint_matrices[joint].m30), 2, 1.0f, 0.0f, 0.0f);
        else
            SetHeadTarget(object, &target->apiobj.collision_position, 2, 1.0f, 0.0f, 0.0f);
    }
}

void HeadMovement(GameObject_s *object) {
    f32 previous;
    NUVEC direction;
    if (CInfo[object->character_context].flags & 0x200000) {
        return;
    }
    if (!(object->apiobj.character_data->game_character->field_0x94 & 0x40000000) &&
        !(object->apiobj.character_data->model_flags & 0x20000)) {
        CHARACTERDATA *character = object->apiobj.character_data;

        if (object->field_0x1089 < 3 && character->game_character->head_joint != -1) {
            object->head_turn_restricted = 0;
            const i32 allowed = HeadTurnAllowed(object);

            f32 first = 0.0f;
            f32 second = 0.0f;
            if (object->head_target != NULL && object->head_target_timer >= object->head_target_delay &&
                character->game_character->head_locator != -1 && allowed) {
                object->head_turn_restricted = 1;

                NuVecInvMtxTransform(&direction, &object->head_target_position,
                                     &object->joint_matrices[character->game_character->head_locator]);
                if (direction.z < 0.0f) {
                    f32 angle = NuAtan2(-direction.y, NuFsqrt(direction.x * direction.x + direction.z * direction.z));
                    first = object->joint_modifiers[object->field_0x1089].rotation.y - angle;
                    f32 limit = character->game_character->field_0x54;
                    if (first >= limit)
                        first = limit;
                    else if (first <= -limit)
                        first = -limit;
                    angle = NuAtan2(-direction.x, -direction.z);
                    second = angle + object->joint_modifiers[object->field_0x1089].rotation.z;
                    limit = character->game_character->field_0x50;
                    if (second >= limit)
                        second = limit;
                    else if (second <= -limit)
                        second = -limit;
                    else
                        object->head_turn_restricted = 0;
                }
            }
            object->joint_modifiers[object->field_0x1089].joint_index = character->game_character->head_joint;
            object->joint_modifiers[object->field_0x1089].flags = static_cast<NUJOINTANIM_FLAGS>(0);
            f32 blend = character->game_character->field_0x58 * FRAMETIME;

            if (blend > 1.0f) {
                blend = 1.0f;
                previous = 0.0f;
            } else {
                previous = 1.0f - blend;
            }
            object->joint_modifiers[object->field_0x1089].rotation.x = 0.0f;
            object->joint_modifiers[object->field_0x1089].rotation.y =
                first * blend + object->joint_modifiers[object->field_0x1089].rotation.y * previous;
            object->joint_modifiers[object->field_0x1089].rotation.z =
                second * blend + object->joint_modifiers[object->field_0x1089].rotation.z * previous;
            i32 limit = static_cast<i32>(character->game_character->field_0x54 * 10430.3779296875f);
            object->joint_modifiers[object->field_0x1089].rotation_limit_start[1] = limit;
            object->joint_modifiers[object->field_0x1089].rotation_limit_end[1] = -limit;
            limit = static_cast<i32>(character->game_character->field_0x50 * 10430.3779296875f);
            object->joint_modifiers[object->field_0x1089].rotation_limit_start[2] = limit;
            object->joint_modifiers[object->field_0x1089].rotation_limit_end[2] = -limit;
            if (object->joint_modifiers[object->field_0x1089].rotation.y > 0.0017453293548896909f ||
                object->joint_modifiers[object->field_0x1089].rotation.y < -0.0017453293548896909f ||
                object->joint_modifiers[object->field_0x1089].rotation.z > 0.0017453293548896909f ||
                object->joint_modifiers[object->field_0x1089].rotation.z < -0.0017453293548896909f) {
                object->joint_modifiers[object->field_0x1089].flags = NUJOINTANIM_ROTATION;
                if (allowed) {
                    if (object->joint_modifiers[object->field_0x1089].rotation.y != 0.0f)
                        object->joint_modifiers[object->field_0x1089].flags =
                            static_cast<NUJOINTANIM_FLAGS>(NUJOINTANIM_ROTATION | NUJOINTANIM_LIMIT_ROTATION_Y);
                    if (object->joint_modifiers[object->field_0x1089].rotation.z != 0.0f)
                        object->joint_modifiers[object->field_0x1089].flags = static_cast<NUJOINTANIM_FLAGS>(
                            object->joint_modifiers[object->field_0x1089].flags | NUJOINTANIM_LIMIT_ROTATION_Z);
                }
            }
            if (object->head_target != NULL) {
                object->head_target_timer -= FRAMETIME;
                if (object->head_target_timer < 0.0f) {
                    object->head_target_timer = 0.0f;
                    object->head_target_delay = 0.0f;
                    object->head_target = NULL;
                    object->head_target_priority = 0;
                }
            }
            object->field_0x1089 = object->field_0x1089 + 1;
        }
    } else if (!(object->apiobj.character_data->game_character->field_0x94 & 0x40000000)) {
        CHARACTERDATA *character = object->apiobj.character_data;

        if (object->field_0x1089 > 2 || character->game_character->head_joint == -1) {
            return;
        }

        const i32 allowed = HeadTurnAllowed(object);

        f32 first = 0.0f;
        f32 second = 0.0f;
        if (object->head_target != NULL && object->head_target_timer >= object->head_target_delay &&
            character->game_character->head_locator != -1 && allowed) {

            NuVecInvMtxTransform(&direction, &object->head_target_position,
                                 &object->joint_matrices[character->game_character->head_locator]);
            if (direction.z < 0.0f) {
                f32 angle = NuAtan2(-direction.x, -direction.z);
                first = object->joint_modifiers[object->field_0x1089].rotation.x - angle;
                f32 limit = character->game_character->field_0x50;
                if (first >= limit)
                    first = limit;
                else if (first <= -limit)
                    first = -limit;
                angle = NuAtan2(-direction.y, -direction.z);
                second = object->joint_modifiers[object->field_0x1089].rotation.y - angle;
                limit = character->game_character->field_0x54;
                if (second >= limit)
                    second = limit;
                else if (second <= -limit)
                    second = -limit;
            }
        }
        object->joint_modifiers[object->field_0x1089].joint_index = character->game_character->head_joint;
        object->joint_modifiers[object->field_0x1089].flags = static_cast<NUJOINTANIM_FLAGS>(0);
        f32 blend = character->game_character->field_0x58 * FRAMETIME;
        f32 previous;
        if (blend > 1.0f) {
            blend = 1.0f;
            previous = 0.0f;
        } else {
            previous = 1.0f - blend;
        }
        object->joint_modifiers[object->field_0x1089].rotation.z = 0.0f;
        object->joint_modifiers[object->field_0x1089].rotation.x =
            first * blend + object->joint_modifiers[object->field_0x1089].rotation.x * previous;
        object->joint_modifiers[object->field_0x1089].rotation.y =
            second * blend + object->joint_modifiers[object->field_0x1089].rotation.y * previous;
        i32 limit = static_cast<i32>(character->game_character->field_0x50 * 10430.3779296875f);
        object->joint_modifiers[object->field_0x1089].rotation_limit_start[0] = limit;
        object->joint_modifiers[object->field_0x1089].rotation_limit_end[0] = -limit;
        limit = static_cast<i32>(character->game_character->field_0x54 * 10430.3779296875f);
        object->joint_modifiers[object->field_0x1089].rotation_limit_start[1] = limit;
        object->joint_modifiers[object->field_0x1089].rotation_limit_end[1] = -limit;
        if (object->joint_modifiers[object->field_0x1089].rotation.x > 0.0017453293548896909f ||
            object->joint_modifiers[object->field_0x1089].rotation.x < -0.0017453293548896909f ||
            object->joint_modifiers[object->field_0x1089].rotation.y > 0.0017453293548896909f ||
            object->joint_modifiers[object->field_0x1089].rotation.y < -0.0017453293548896909f) {
            object->joint_modifiers[object->field_0x1089].flags = NUJOINTANIM_ROTATION;
            if (allowed) {
                if (object->joint_modifiers[object->field_0x1089].rotation.x != 0.0f)
                    object->joint_modifiers[object->field_0x1089].flags =
                        static_cast<NUJOINTANIM_FLAGS>(NUJOINTANIM_ROTATION | NUJOINTANIM_LIMIT_ROTATION_X);
                if (object->joint_modifiers[object->field_0x1089].rotation.y != 0.0f)
                    object->joint_modifiers[object->field_0x1089].flags = static_cast<NUJOINTANIM_FLAGS>(
                        object->joint_modifiers[object->field_0x1089].flags | NUJOINTANIM_LIMIT_ROTATION_Y);
            }
        }
        if (object->head_target != NULL) {
            object->head_target_timer -= FRAMETIME;
            if (object->head_target_timer < 0.0f) {
                object->head_target_timer = 0.0f;
                object->head_target_delay = 0.0f;
                object->head_target = NULL;
                object->head_target_priority = 0;
            }
        }
        object->field_0x1089 = object->field_0x1089 + 1;
    } else {
        if (object->field_0x1089 < 3 && object->apiobj.character_data->game_character->head_joint != -1) {
            object->head_turn_restricted = 0;
            const i32 allowed = HeadTurnAllowed(object);

            f32 first = 0.0f;
            f32 second = 0.0f;
            if (object->head_target != NULL && object->head_target_timer >= object->head_target_delay &&
                object->apiobj.character_data->game_character->head_locator != -1 && allowed) {
                object->head_turn_restricted = 1;

                NuVecInvMtxTransform(
                    &direction, &object->head_target_position,
                    &object->joint_matrices[object->apiobj.character_data->game_character->head_locator]);
                if (direction.z < 0.0f) {
                    f32 angle = NuAtan2(-direction.y, NuFsqrt(direction.x * direction.x + direction.z * direction.z));
                    first = angle - object->joint_modifiers[object->field_0x1089].rotation.y;
                    f32 limit = object->apiobj.character_data->game_character->field_0x54;
                    if (first >= limit)
                        first = limit;
                    else if (first <= -limit)
                        first = -limit;
                    angle = NuAtan2(-direction.x, -direction.z);
                    second = -angle - object->joint_modifiers[object->field_0x1089].rotation.z;
                    limit = object->apiobj.character_data->game_character->field_0x50;
                    if (second >= limit)
                        second = limit;
                    else if (second <= -limit)
                        second = -limit;
                    else
                        object->head_turn_restricted = 0;
                }
            }
            CHARACTERDATA *character = object->apiobj.character_data;
            object->joint_modifiers[object->field_0x1089].joint_index = character->game_character->head_joint;
            object->joint_modifiers[object->field_0x1089].flags = static_cast<NUJOINTANIM_FLAGS>(0);
            f32 blend = character->game_character->field_0x58 * FRAMETIME;
            f32 previous;
            if (blend > 1.0f) {
                blend = 1.0f;
                previous = 0.0f;
            } else {
                previous = 1.0f - blend;
            }
            object->joint_modifiers[object->field_0x1089].rotation.x = 0.0f;
            object->joint_modifiers[object->field_0x1089].rotation.y =
                first * blend + object->joint_modifiers[object->field_0x1089].rotation.y * previous;
            object->joint_modifiers[object->field_0x1089].rotation.z =
                second * blend + object->joint_modifiers[object->field_0x1089].rotation.z * previous;
            i32 limit = static_cast<i32>(character->game_character->field_0x54 * 10430.3779296875f);
            object->joint_modifiers[object->field_0x1089].rotation_limit_start[1] = limit;
            object->joint_modifiers[object->field_0x1089].rotation_limit_end[1] = -limit;
            limit = static_cast<i32>(character->game_character->field_0x50 * 10430.3779296875f);
            object->joint_modifiers[object->field_0x1089].rotation_limit_start[2] = limit;
            object->joint_modifiers[object->field_0x1089].rotation_limit_end[2] = -limit;
            if (object->joint_modifiers[object->field_0x1089].rotation.y > 0.0017453293548896909f ||
                object->joint_modifiers[object->field_0x1089].rotation.y < -0.0017453293548896909f ||
                object->joint_modifiers[object->field_0x1089].rotation.z > 0.0017453293548896909f ||
                object->joint_modifiers[object->field_0x1089].rotation.z < -0.0017453293548896909f) {
                object->joint_modifiers[object->field_0x1089].flags = NUJOINTANIM_ROTATION;
                if (allowed) {
                    if (object->joint_modifiers[object->field_0x1089].rotation.y != 0.0f)
                        object->joint_modifiers[object->field_0x1089].flags =
                            static_cast<NUJOINTANIM_FLAGS>(NUJOINTANIM_ROTATION | NUJOINTANIM_LIMIT_ROTATION_Y);
                    if (object->joint_modifiers[object->field_0x1089].rotation.z != 0.0f)
                        object->joint_modifiers[object->field_0x1089].flags = static_cast<NUJOINTANIM_FLAGS>(
                            object->joint_modifiers[object->field_0x1089].flags | NUJOINTANIM_LIMIT_ROTATION_Z);
                }
            }
            if (object->head_target != NULL) {
                object->head_target_timer -= FRAMETIME;
                if (object->head_target_timer < 0.0f) {
                    object->head_target_timer = 0.0f;
                    object->head_target_delay = 0.0f;
                    object->head_target = NULL;
                    object->head_target_priority = 0;
                }
            }
            object->field_0x1089 = object->field_0x1089 + 1;
        }
    }
}

void CloakMovement(GameObject_s *object) {
    const u8 index = object->field_0x1089;
    if (index > 2) {
        return;
    }
    GAMECHARACTERDATA_s *character = object->apiobj.character_data->game_character;
    if (character->cloak_joint == -1) {
        return;
    }

    f32 phase = NuFsqrt((object->joint_modifiers[index].rotation.z - character->field_0x60) /
                        (character->field_0x5c - character->field_0x60));
    f32 high_weight;
    f32 low_weight;
    if (LEGOACT_FALL != -1 &&
        (object->apiobj.anim_packet.blending != 0 ? LEGOACT_FALL == object->apiobj.anim_packet.blend_animation_b
                                                  : LEGOACT_FALL == object->apiobj.anim_packet.animation_index)) {
        phase = FRAMETIME + FRAMETIME + phase;
        if (phase > 1.0f) {
            high_weight = 1.0f;
            low_weight = 0.0f;
        } else {
            high_weight = phase * phase;
            low_weight = 1.0f - high_weight;
        }
    } else {
        phase = phase - (FRAMETIME + FRAMETIME);
        if (phase < 0.0f) {
            high_weight = 0.0f;
            low_weight = 1.0f;
        } else {
            high_weight = phase * phase;
            low_weight = 1.0f - high_weight;
        }
    }

    const u8 current_index = object->field_0x1089;
    const u32 current = current_index;
    object->joint_modifiers[current].joint_index =
        static_cast<u8>(object->apiobj.character_data->game_character->cloak_joint);
    character = object->apiobj.character_data->game_character;
    const f32 angle = high_weight * character->field_0x5c + low_weight * character->field_0x60;
    object->joint_modifiers[current].rotation.z = angle;
    if (angle != 0.0f) {
        object->joint_modifiers[current].flags =
            static_cast<NUJOINTANIM_FLAGS>(NUJOINTANIM_ROTATION | NUJOINTANIM_LIMIT_ROTATION_Z);
        character = object->apiobj.character_data->game_character;
        if (character->field_0x5c < character->field_0x60) {
            object->joint_modifiers[current].rotation_limit_start[2] =
                static_cast<i16>(character->field_0x60 * 10430.378f);
            object->joint_modifiers[current].rotation_limit_end[2] =
                static_cast<i16>(character->field_0x5c * 10430.378f);
        } else {
            object->joint_modifiers[current].rotation_limit_start[2] =
                static_cast<i16>(character->field_0x5c * 10430.378f);
            object->joint_modifiers[current].rotation_limit_end[2] =
                static_cast<i16>(character->field_0x60 * 10430.378f);
        }
    } else {
        object->joint_modifiers[current].flags = static_cast<NUJOINTANIM_FLAGS>(0);
    }
    object->field_0x1089 = current_index + 1;
}

void HairMovement(GameObject_s *object) {
    constexpr f32 gravity = -1.8325958f;

    const u8 index = object->field_0x1089;
    if (index > 2) {
        return;
    }
    if (object->apiobj.character_data->game_character->cloak_joint_2 == -1) {
        return;
    }

    f32 phase = NuFsqrt(object->joint_modifiers[index].rotation.z / gravity);
    if (LEGOACT_FALL != -1 &&
        (object->apiobj.anim_packet.blending != 0 ? LEGOACT_FALL == object->apiobj.anim_packet.blend_animation_b
                                                  : LEGOACT_FALL == object->apiobj.anim_packet.animation_index)) {
        phase = FRAMETIME + FRAMETIME + phase;
        if (phase > 1.0f) {
            phase = 1.0f;
        }
    } else {
        phase = phase - (FRAMETIME + FRAMETIME);
        if (phase < 0.0f) {
            phase = 0.0f;
        }
    }

    const f32 squared = phase * phase;
    const f32 angle = gravity * squared + (1.0f - squared) * 0.0f;

    const u32 current = object->field_0x1089;
    object->joint_modifiers[current].joint_index =
        static_cast<u8>(object->apiobj.character_data->game_character->cloak_joint_2);
    object->joint_modifiers[current].rotation.z = angle;
    if (angle != 0.0f) {
        object->joint_modifiers[current].flags =
            static_cast<NUJOINTANIM_FLAGS>(NUJOINTANIM_ROTATION | NUJOINTANIM_LIMIT_ROTATION_Z);
        object->joint_modifiers[current].rotation_limit_start[2] = 0;
        object->joint_modifiers[current].rotation_limit_end[2] = static_cast<i16>(0xb556);
    }
    object->field_0x1089 = current + 1;
}

