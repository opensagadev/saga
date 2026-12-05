#include "decomp.h"
#include "globals.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/characters/motion.h"
#include "legoapi/legoapi_types.h"
#include "nu2api/numath/nuvec.h"

static CHARPIVOT *CharPivot;



void CharPivot_Init(CHARPIVOT *table) {
    CharPivot = table;
    if (table != NULL) {
        for (; table->name != NULL; ++table)
            table->character_id = CharIDFromName(table->name);
    }
}

void CharPivot_Check(GameObject_s *object, NUVEC *velocity) {
    if (object->apiobj.field_0x276 == object->previous_movement_angle || CharPivot == NULL)
        return;
    for (CHARPIVOT *pivot = CharPivot; pivot->name != NULL; ++pivot) {
        if (object->id != pivot->character_id)
            continue;
        if (pivot->animation != -1) {
            f32 *frame = AnimPlaying(&object->apiobj.anim_packet, pivot->animation, 1, 1);
            if (frame == NULL || !(*frame >= pivot->start_frame) || !(*frame <= pivot->end_frame))
                continue;
        }
        if (pivot->point_of_interest == -1) {
            object->apiobj.field_0x276 = object->previous_movement_angle;
            object->apiobj.movement_facing_angle = object->previous_movement_angle;
            object->apiobj.facing_angle = object->previous_movement_angle;
        } else if (object->apiobj.character_model->points_of_interest[pivot->point_of_interest] != NULL) {
            i32 rotation = -RotDiff(object->previous_movement_angle, object->apiobj.field_0x276);
            NUVEC point = *NUMTX_GET_ROW_VEC(&object->joint_matrices[pivot->point_of_interest], 3);
            NUVEC offset, previous_point;
            NuVecSub(&offset, &point, &object->apiobj.position);
            NuVecRotateY(&previous_point, &offset, rotation);
            NuVecAdd(&previous_point, &previous_point, &object->apiobj.start_position);
            NuVecSub(&offset, &point, &previous_point);
            NuVecScale(&offset, &offset, 1.0f / FRAMETIME);
            velocity->x -= offset.x;
            velocity->z -= offset.z;
        }
        return;
    }
}
