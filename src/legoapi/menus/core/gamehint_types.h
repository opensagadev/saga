#pragma once

#include "decomp.h"
#include "legoapi/render/core/render.h"
#include "legoapi/world/levels/levels.h"

extern "C" i32 editor_active, CutSceneWaiting, PANELOFF;

// Types shared by legoapi/menus/core/gamehint.cpp and legogame/game.cpp.

static inline bool CanShowHintButton() {
    if (NewMode != 0 || NewLData != NULL || editor_active != 0 || !(GameTimer.time_elapsed > 0.0f) ||
        GameTimer.update_count == 0 || WORLD == NULL || WORLD->current_level == TITLES_LDATA ||
        CutSceneWaiting != 0 || Paused != 0 || CUTSTOPGAME != 0 || MiniCutCam != 0 || PANELOFF != 0 ||
        WORLD->current_level == STATUS_LDATA || (WORLD->current_level->flags & 0x400) != 0)
        return false;
    return true;
}

struct MechHintUIButton : MechTouchUITexButton {
    HINT_s *active_hint;
    HINT_s *pending_hint;
    f32 display_elapsed;
    f32 *slide_target;
    f32 slide_from, slide_to, slide_elapsed, slide_duration, slide_delay, slide;
    u8 pulse_active;
    f32 pulse_remaining;

    MechHintUIButton() : MechTouchUITexButton(VuVec(ICONXPOS_TOUCHYFEELY, ICONYPOS_TOUCHYFEELY, 0.0f, 1.0f), 0.075f) {
        slide_elapsed = 0.0f;
        slide_duration = -1.0f;
        slide_delay = 0.0f;
        active_hint = NULL;
        pending_hint = NULL;
        slide_target = &slide;
        on_click = MechHintUIButton_OnClick_Callback;
    }
    ~MechHintUIButton() override {
    }
    void UpdateSlide(f32 frame_time) {
        slide_elapsed += frame_time;
        if (slide_elapsed > slide_duration + slide_delay)
            slide_elapsed = slide_duration + slide_delay;
        if (slide_elapsed >= slide_delay)
            *slide_target = ((slide_elapsed - slide_delay) / slide_duration) * (slide_to - slide_from) + slide_from;
    }
    void ProcessSlide(f32 frame_time) {
        if (!(slide_duration < 0.0f) && !(slide_elapsed >= slide_duration + slide_delay))
            UpdateSlide(frame_time);
    }
    void Hide() {
        if (active_hint != NULL) {
            const f32 blend = AlphaBlendTime;
            pending_hint = NULL;
            slide_from = *slide_target;
            slide_to = -1.5f;
            slide_elapsed = 0.0f;
            slide_delay = 0.0f;
            active_hint = NULL;
            slide_duration = blend;
            alpha.from = *alpha.target;
            pulse_active = 0;
            alpha.to = 0.0f;
            alpha.elapsed = 0.0f;
            alpha.delay = 0.0f;
            alpha.duration = blend;
        }
    }
    void Show(HINT_s *hint) {
        active_hint = hint;
        pending_hint = NULL;
        display_elapsed = 0.0f;
        f32 blend;
        if (TouchHacks::TouchControlsActive || MechInputTouchSystem::s_actualTouchMode == 7) {
            position.y = ICONYPOS_TOUCHYFEELY;
            blend = AlphaBlendTime;
            slide_from = *slide_target;
            slide_to = ICONXPOS_TOUCHYFEELY;
        } else {
            position.y = ICONYPOS_VIRTUALS;
            blend = AlphaBlendTime;
            slide_from = *slide_target;
            slide_to = ICONXPOS_VIRTUALS;
        }
        slide_elapsed = 0.0f;
        slide_delay = 0.0f;
        slide_duration = blend;
        alpha.from = *alpha.target;
        alpha.to = 1.0f;
        alpha.elapsed = 0.0f;
        alpha.duration = blend;
        alpha.delay = 0.0f;
    }
    void StartPulse() {
        static f32 PulseAgainTime = 2.0f;
        pulse_active = 1;
        pulse_remaining = PulseAgainTime;
        if (visible)
            MechSystems::Get()->NewRadarPulse(position, false);
    }
    void Render() override {
        if (NewMode != 0 || NewLData != NULL)
            return;
        LEVEL_OBJECT_RUNTIME *icon = &WORLD->lev_objs[0xd4];
        if (icon->active == 0)
            return;
        const f32 opacity = alpha.value;
        const u16 angle = static_cast<u16>((NuFmod(GameTimer.time_elapsed, 2.5f) / 2.5f) * 65536.0f);
        DrawPanel3DObject(position.x, position.y, 1.0f, scale.value, scale.value, scale.value, 0, angle, 0,
                          &icon->special, 2, opacity);
    }

    void Process(float elapsed) override {
        if (active_hint != NULL) {
            display_elapsed += elapsed;
            if (MechSystems::Get()->PlayerButton().selector != NULL ||
                (active_hint->display_duration > 0.0f && display_elapsed >= active_hint->display_duration))
                Hide();
        }
        HINT_s *next_hint = pending_hint;
        const u8 was_pulsing = pulse_active;
        if (hovered) {
            scale.to = 0.6f;
            scale.value = scale.to;
        } else {
            scale.to = 0.5f;
            scale.value = scale.to;
        }
        scale.elapsed = scale.duration;
        ProcessSlide(elapsed);
        position.x = slide;
        if (next_hint != NULL && (slide_duration < 0.0f || slide_elapsed >= slide_duration + slide_delay))
            Show(next_hint);
        if (was_pulsing) {
            pulse_remaining -= elapsed;
            if (0.0f >= pulse_remaining)
                StartPulse();
        }
        MechTouchUITexButton::Process(elapsed);
        if (visible) {
            visible = 0;
            if (CanShowHintButton())
                visible = 1;
        }
        disabled = (GetMenuID() != -1 && GetMenuID() != 13) || Paused != 0 || NewMode != 0 || NewLData != NULL ||
                   CUTSTOPGAME != 0 || MiniCutCam != 0 || FadeSys.fade > 0.0f || player == NULL;
        if (!pulse_active && (slide_duration < 0.0f || slide_elapsed >= slide_duration + slide_delay) && slide > -1.0f)
            StartPulse();
    }
};

DECOMP_ASSERT(offsetof(MechHintUIButton, display_elapsed) == 0x80, "Touch hint display timer offset");
DECOMP_ASSERT(offsetof(MechHintUIButton, pending_hint) == 0x7c, "Pending touch hint offset");
DECOMP_ASSERT(sizeof(MechHintUIButton) == 0xa8, "MechHintUIButton size");
