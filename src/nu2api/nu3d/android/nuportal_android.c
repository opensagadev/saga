#include "nu2api/nu3d/android/nuportal_android.h"
#include "nu2api/nu3d/nugscn.h"
#include "globals.h"

#include <string.h>

u8 PortalVisiFlags[0x271] = {0};

extern "C" void Initialise_PS(NUGSCN *scene) {
    scene->instance_visibility_flags = PortalVisiFlags;
}

extern "C" void FlagRoomInstancesAsVisible(NUROOM *room, NUGSCN *) {
    for (i32 i = 0; i < room->instance_count; ++i) {
        PortalVisiFlags[room->instance_indices[i] >> 3] =
            PortalVisiFlags[room->instance_indices[i] >> 3] | 1 << (room->instance_indices[i] & 7);
    }
}

extern "C" void SetAllInstancesVisible(NUGSCN *scene) {
    memset(PortalVisiFlags, 0xff, sizeof(PortalVisiFlags));
}

void SetAllInstancesHidden(NUGSCN *) {
    memset(PortalVisiFlags, 0, sizeof(PortalVisiFlags));
}

extern "C" void clipRoomAgainstFrustrum(NUGSCN *scene, NUROOM *room, NUFRUSTRUM *frustum) {
    u32 instance_index;
    i32 clip_result;
    u32 i;
    u8 *instance_record;
    // Unused per-instance bounds copies; retail's -O0 frame still reserves them.
    NUPORTALSPHERE sphere;
    NUPORTALBOX box;

    // Retain the null display-list guard: unseen sphere instances require
    // the display list's visibility and override tables below.
    if (scene->display_list != NULL && scene->display_list->flags.center_extent_bounds) {
        for (i = 0; i < static_cast<u32>(static_cast<i32>(room->instance_count)); ++i) {
            instance_index = room->instance_indices[i];
            instance_record = scene->instances + instance_index * 0x50;
            if ((((u8)PortalVisiFlags[instance_index >> 3] >> (instance_index & 7)) & 1) != 0) {
                continue;
            }

            if ((((u8)scene->display_list->portal_visibility_overrides[instance_index >> 3] >> (instance_index & 7)) &
                 1) != 0) {
                PortalVisiFlags[instance_index >> 3] |= 1 << (instance_index & 7);
            } else if ((scene->display_list->visibility_flags[instance_index] & NUDL_INSTANCE_FLAG_VISIBLE) != 0) {
                if ((scene->display_list->visibility_flags[instance_index] & NUDL_INSTANCE_FLAG_NO_VISIBILITY_TEST) !=
                    0) {
                    PortalVisiFlags[instance_index >> 3] |= 1 << (instance_index & 7);
                } else {
                    // Boxes are walked as consecutive center/extent vectors.
                    clip_result =
                        NuPortalClipTestBox((NUVEC *)&((NUVEC4 *)scene->portal_boxes)[instance_index * 2],
                                            (NUVEC *)&((NUVEC4 *)scene->portal_boxes)[instance_index * 2 + 1], frustum);
                    if (clip_result != 0) {
                        PortalVisiFlags[instance_index >> 3] |= 1 << (instance_index & 7);
                    }
                }
            }
        }
    } else {
        for (i = 0; i < static_cast<u32>(static_cast<i32>(room->instance_count)); ++i) {
            instance_index = room->instance_indices[i];
            instance_record = scene->instances + instance_index * 0x50;
            if ((((u8)PortalVisiFlags[instance_index >> 3] >> (instance_index & 7)) & 1) != 0) {
                continue;
            }

            if ((((u8)scene->display_list->portal_visibility_overrides[instance_index >> 3] >> (instance_index & 7)) &
                 1) != 0) {
                PortalVisiFlags[instance_index >> 3] |= 1 << (instance_index & 7);
            } else if ((scene->display_list->visibility_flags[instance_index] &
                        NUDL_INSTANCE_FLAG_NO_VISIBILITY_TEST) != 0) {
                PortalVisiFlags[instance_index >> 3] |= 1 << (instance_index & 7);
            } else {
                clip_result = clipTestSphere(&scene->portal_spheres[instance_index], frustum);
                switch (clip_result) {
                    case 1:
                        PortalVisiFlags[instance_index >> 3] |= 1 << (instance_index & 7);
                        break;
                    case 2:
                        // Boxes are walked as consecutive minimum/maximum vectors.
                        clip_result = clipTestBox((NUVEC *)&((NUVEC4 *)scene->portal_boxes)[instance_index * 2],
                                                  (NUVEC *)&((NUVEC4 *)scene->portal_boxes)[instance_index * 2 + 1],
                                                  frustum->planes, static_cast<i32>(frustum->plane_count));
                        if (clip_result == 0) {
                            break;
                        }
                        PortalVisiFlags[instance_index >> 3] |= 1 << (instance_index & 7);
                        break;
                    case 0:
                        break;
                }
            }
        }
    }
}
