#include "decomp.h"
#include <stddef.h>

#include "MechInputTouch_types.h"
#include "MechInputTouchMainController.h"
#include "nu2api/nucore/NuInputDevice.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nu3d/nu3d_includes.h"

u32 colourRed = 0xff0000ff;
u32 colourBlack = 0xff000000;
u32 colourPurple = 0xffff00ff;
u32 colourWhite = 0xffffffff;
u32 colourBlue = 0xffff0000;
u32 colourGreen = 0xff00ff00;
extern struct numtl_s *g_nuMtlHandleNull;

void MechInputTouchButton::ClearTouchLocked(bool force) {
    if (!force) {
        MechSystems::Get()->input_touch_system.SetTouchLockedBy(touch_locked_by, NULL, false);
    }
    touch_locked_by = 0xff;
}

bool MechInputTouchButton::CouldTouchBeLockedBy(u32 touch_id) {
    return MechSystems::Get()->input_touch_system.CouldTouchBeLockedBy(touch_id, this);
}

i32 MechInputTouchButton::FindPossibleTriggeringIndexFromID(u32 touch_id) {
    for (i32 i = 0; i < 10; i++) {
        if (possible_triggering_touch_ids[i] == touch_id)
            return i;
    }
    return -1;
}

MechInputTouchButton::MechInputTouchButton(NuTouchInputElement::TYPE type, i32 index, i32 id)
    : NuTouchInputElement(type, index, 0) {
    touch_locked_by = 0xff;
    has_pending_touches = false;
    button_id = id;
    possible_triggering_touch_ids[0] = 0xff;
    possible_triggering_touches[0] = false;
    possible_triggering_touch_ids[1] = 0xff;
    possible_triggering_touches[1] = false;
    possible_triggering_touch_ids[2] = 0xff;
    possible_triggering_touches[2] = false;
    possible_triggering_touch_ids[3] = 0xff;
    possible_triggering_touches[3] = false;
    possible_triggering_touch_ids[4] = 0xff;
    possible_triggering_touches[4] = false;
    possible_triggering_touch_ids[5] = 0xff;
    possible_triggering_touches[5] = false;
    possible_triggering_touch_ids[6] = 0xff;
    possible_triggering_touches[6] = false;
    possible_triggering_touch_ids[7] = 0xff;
    possible_triggering_touches[7] = false;
    possible_triggering_touch_ids[8] = 0xff;
    possible_triggering_touches[8] = false;
    possible_triggering_touch_ids[9] = 0xff;
    possible_triggering_touches[9] = false;
}

MechInputTouchButton::MechInputTouchButton(i32 index, u32 id, float x, float y, float width, float height, i32 button)
    : NuTouchInputElement(NuTouchInputElement::TYPE_BUTTON, index, id, x, y, width, height) {
    touch_locked_by = 0xff;
    has_pending_touches = false;
    button_id = button;
    possible_triggering_touch_ids[0] = 0xff;
    possible_triggering_touches[0] = false;
    possible_triggering_touch_ids[1] = 0xff;
    possible_triggering_touches[1] = false;
    possible_triggering_touch_ids[2] = 0xff;
    possible_triggering_touches[2] = false;
    possible_triggering_touch_ids[3] = 0xff;
    possible_triggering_touches[3] = false;
    possible_triggering_touch_ids[4] = 0xff;
    possible_triggering_touches[4] = false;
    possible_triggering_touch_ids[5] = 0xff;
    possible_triggering_touches[5] = false;
    possible_triggering_touch_ids[6] = 0xff;
    possible_triggering_touches[6] = false;
    possible_triggering_touch_ids[7] = 0xff;
    possible_triggering_touches[7] = false;
    possible_triggering_touch_ids[8] = 0xff;
    possible_triggering_touches[8] = false;
    possible_triggering_touch_ids[9] = 0xff;
    possible_triggering_touches[9] = false;
}

void MechInputTouchButton::Reset() {
    if (has_pending_touches) {
        possible_triggering_touch_ids[0] = 0xff;
        possible_triggering_touches[0] = false;
        possible_triggering_touch_ids[1] = 0xff;
        possible_triggering_touches[1] = false;
        possible_triggering_touch_ids[2] = 0xff;
        possible_triggering_touches[2] = false;
        possible_triggering_touch_ids[3] = 0xff;
        possible_triggering_touches[3] = false;
        possible_triggering_touch_ids[4] = 0xff;
        possible_triggering_touches[4] = false;
        possible_triggering_touch_ids[5] = 0xff;
        possible_triggering_touches[5] = false;
        possible_triggering_touch_ids[6] = 0xff;
        possible_triggering_touches[6] = false;
        possible_triggering_touch_ids[7] = 0xff;
        possible_triggering_touches[7] = false;
        possible_triggering_touch_ids[8] = 0xff;
        possible_triggering_touches[8] = false;
        possible_triggering_touch_ids[9] = 0xff;
        possible_triggering_touches[9] = false;
        has_pending_touches = false;
    }

    if (touch_locked_by != 0xff) {
        ClearTouchLocked(false);
    }
}

void MechInputTouchButton::SetTouchLocked(u32 touch_id, bool allow_new) {
    touch_locked_by = touch_id;
    MechSystems::Get()->input_touch_system.SetTouchLockedBy(touch_id, this, allow_new);
}

MechInputTouchButtonFaker::MechInputTouchButtonFaker(i32 index, u32 id, float x, float y, float width, float height)
    : MechInputTouchButton(index, id, x, y, width, height, 0) {
    is_pressed = false;
}

void MechInputTouchButtonFaker::Render() {
    u32 colour = colourWhite;
    if (!is_pressed)
        colour = id;
    if (index == 0x800) {
        NuRndrCircle(x + width * 0.5f, y + height * 0.5f, width * 0.9f, width / height, 0x40, 0.0f, 0.0f, 0.0f, 0.0f,
                     colourWhite, g_nuMtlHandleNull);
        NuRndrCircle(x + width * 0.5f, y + height * 0.5f, width * 0.7f, width / height, 0x40, 0.0f, 0.0f, 0.0f, 0.0f,
                     is_pressed ? colourRed : colourBlack, g_nuMtlHandleNull);
        NuRndrRect(x + width * 0.3f, y + height * 0.25f, 0.0f, width * 0.15f, height * 0.5f, 0.0f, 0.0f, 0.0f, 0.0f,
                   colourWhite, g_nuMtlHandleNull);
        NuRndrRect(x + width * 0.6f, y + height * 0.25f, 0.0f, width * 0.15f, height * 0.5f, 0.0f, 0.0f, 0.0f, 0.0f,
                   colourWhite, g_nuMtlHandleNull);
        return;
    }
    if (is_pressed) {
        NuRndrCircle(x + width * 0.5f, y + height * 0.5f, width, width / height, 0x40, 0.0f, 0.0f, 0.0f, 0.0f,
                     colourWhite, g_nuMtlHandleNull);
    }
    NuRndrCircle(x + width * 0.5f, y + height * 0.5f, width * 0.8f, width / height, 0x40, 0.0f, 0.0f, 0.0f, 0.0f, colour,
                 g_nuMtlHandleNull);
}

void MechInputTouchButtonFaker::Update(NuInputTouchData const *data) {
    is_pressed = false;
    bool found_locked_touch = false;
    u32 count = data->touch_count;
    if (count != 0) {
        u8 const *cursor = reinterpret_cast<u8 const *>(data);
        for (u32 i = 0; i != count; ++i, cursor += sizeof(NuInputTouch)) {
            NuInputTouch const &touch = *reinterpret_cast<NuInputTouch const *>(cursor + 4);
            u32 id = touch.unknown_14;
            if (!CouldTouchBeLockedBy(id)) {
                continue;
            }
            f32 touch_x = touch.unknown_04;
            f32 touch_y = touch.unknown_08;
            if (touch.unknown_02 != 0 && touch_locked_by == 0xff) {
                if (touch_y >= y && touch_x >= x && touch_x <= x + width && touch_y <= y + height) {
                    SetTouchLocked(id, false);
                }
            }
            if (id == touch_locked_by) {
                is_pressed = true;
                found_locked_touch = true;
            }
        }
    }
    if (!found_locked_touch && touch_locked_by != 0xff) {
        ClearTouchLocked(false);
    }
}

MechInputTouchButtonControlled::MechInputTouchButtonControlled(MechInputTouchMainController &main_controller,
                                                               i32 id)
    : MechInputTouchButton(NuTouchInputElement::TYPE_BUTTON, colourPurple, id), controller(&main_controller) {
}

