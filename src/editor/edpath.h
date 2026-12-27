#pragma once

#include "editor/aieditor_settings.h"
#include "editor/aieditor_state.h"
#include "editor/edpath_types.h"
#include "gameapi/ai/aisys/aisys.h"

struct nupad_s;
struct eduimenu_s;

typedef void AIEDITORPATHNODECALLBACK(EDAIPATHNODE_s *node);
extern "C" {
    extern char *(*EdGetCnxFlagNames)(u32 flags);
    extern AIEDITORPATHNODECALLBACK *AIPathNodeDeletedFn;
    void InitFn_AIPathNodeDeleted(AIEDITORPATHNODECALLBACK *function);
    void pathEditor_OnPathCheck(nuvec_s *point, EDAIPATHCHECK_s *result, EDAIPATH_s *path, f32 tolerance);
    void pathEditor_QuickOnPathCheck(nuvec_s *point, EDAIPATHCHECK_s *previous, EDAIPATHCHECK_s *result);
    void pathEditorSaveData(AIPATHSYS_s *system);
    AIPATHSYS_s *pathEditorCreateData(VARIPTR *cursor, VARIPTR *end, void **scratch_cursor, void **scratch_end);
}

eduimenu_s *pathEditor_Process(nupad_s *pad);
void pathEditorDrawConnectionInfo(nuvec_s *position, float scale, nuvec_s *direction, u32 flags, i32 mode);
