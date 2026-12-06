#ifndef LEGOAPI_MENUS_CORE_GAMEHINT_H
#define LEGOAPI_MENUS_CORE_GAMEHINT_H

#include "decomp.h"
#include "legoapi/legoapi_types.h"
#include "nu2api/nucore/nuvuvec.hpp"

// Hint system (module legoapi/menus/core, gamehint.cpp).

extern HINTSYS_s hintsys;

// The hint icon's slide, scale and pop animations (MechInputTouch_types.h).
struct MechTouchColourAnimation;
struct MechTouchUIAnimation;

extern MechTouchColourAnimation hintIconPos;
extern MechTouchUIAnimation hintIconScale;
extern MechTouchUIAnimation hintYPop;
f32 CurrentHintAlpha();
f32 CurrentHintButtonScale();
void Hint_Draw(i32 viewport);
void MenuUpdateHints(MENU_s *menu);
void MenuDrawHints(MENU_s *menu);

HINT_s *Hint_FindHint(i32 hint_id);
i32 Hint_CurrentId();
i32 Hint_isComplete(HINT_s *hint);
i32 Hint_isComplete(i32 hint_id);
void Hint_SaveBits(i32 hint_id, i32 complete);
void Hint_SetComplete(HINT_s *hint);
void Hint_SetComplete(i32 hint_id);
i32 Hint_isAvailable(i32 hint_id);

#endif

// Declared here for the other units that use them.
struct HINT_s;
extern HINT_s Hints_LSW[55];
extern i32 id_HINT_LSW_AUTOJUMP;
extern i32 id_HINT_LSW_AUTOJUMP_FAIL;
extern u8 show_hatmachine_hint;
extern u8 show_unlock_customiser_hint;
extern u8 show_unlock_minikitviewer_hint;
extern u8 show_unlock_shop_hint;
i32 HINT_COMPLETE(i32 hint_id);
void CLEAR_HINT_COMPLETE(i32 hint_id);
void DrawHint_LSW(HINT_s *hint, i32 max_lines);
void SET_HINT_COMPLETE(i32 hint_id);
void initGameHintSys_LSW(void);
