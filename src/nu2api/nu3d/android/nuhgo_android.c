#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/numath/vuvec_internal.h"
#include "nu2api/numath/nuvu0.h"

void NuHGobjRead(VARIPTR *buffer, char *path) {
    VARIPTR buffer_end;
    buffer_end.addr = static_cast<usize>(-1);
    NuGHGRead(path, buffer, buffer_end);
}

extern "C" void NuHGobjPOILocalMtxFromIX(nuhgobj_s *object, u8 index, NUMTX *joint_matrices, NUMTX *result) {
    nuhgobjpoi_s *point = &object->points_of_interest[index];
    if (point->joint_index == 0xff) {
        *result = point->local_matrix;
    } else {
        NuMtxMulVU0(result, &point->local_matrix, &joint_matrices[point->joint_index]);
    }
}

extern "C" void NuHGobjPOIMtxFromIX(nuhgobj_s *, u8) {
    STUBBED();
}

extern "C" i32 NuHGobjRndr(nuhgobj_s *object, NUMTX *world_matrix, i32 render_count, i16 *render_indices) {
    NUMTXVU0 joint_matrices[256];
    NuHGobjEval(object, 0, NULL, &joint_matrices[0].mtx);
    return NuHGobjRndrMtxDwa(object, world_matrix, render_count, render_indices, &joint_matrices[0].mtx, NULL, 0);
}

extern "C" nuhgobjpoi_s *NuHGobjGetPOI(nuhgobj_s *object, u8 index) {
    u8 point_index;

    if (index < object->point_of_interest_count) {
        point_index = object->point_of_interest_map[index];
        if (point_index != 0xff) {
            return &object->points_of_interest[point_index];
        }
    }
    return NULL;
}
