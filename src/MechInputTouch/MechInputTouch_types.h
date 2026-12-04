#ifndef MECHINPUTTOUCH_TYPES_H
#define MECHINPUTTOUCH_TYPES_H
#pragma once

#include "nu2api/nucore/fixed_width.h"
#include "nu2api/nucore/hashedkey.hpp"
#include "nu2api/nucore/numechptr.hpp"
#include "nu2api/nucore/numemory.h"
#include "nu2api/nucore/nulist.h"
#include "legoapi/items/objects/basething.h"
#include "legoapi/render/core/SwipeDecalRenderer.h"
#include "nu2api/nucore/NuTouchInputElement.h"
#include "nu2api/nucore/nuvuvec.hpp"
#include "decomp.h"

struct AIPATHCNX_s;
struct AIPATH_s;
struct AISYS_s;
struct GameObject_s;
struct GIZTURRET_s;
struct HudRadarPulse;
struct JumpTriggerPacket;
struct MechAddon;
struct MechAutoJumpConnection;
struct MechAutoJumpManager;
struct MechAutofireAddon;
struct MechEdgeStopAddon;
struct MechInputTouchBonusCavalryController;
struct MechInputTouchButton;
struct MechInputTouchButtonControlled;
struct MechInputTouchButtonFaker;
struct MechInputTouchDeathStarTurretController;
struct MechInputTouchGestureBasedController;
struct MechInputTouchGestureTracker;
struct MechInputTouchGestureTrackingSystem;
struct MechInputTouchMainController;
struct MechInputTouchMainDummyButton;
struct MechInputTouchMainDummyStick;
struct MechInputTouchMenuController;
struct MechInputTouchPodraceController;
struct MechInputTouchSpeederChaseController;
struct MechInputTouchSystem;
struct MechInputTouchVirtualConsoleController;
struct MechJumpAutoPilotAddon;
struct MechObjectInterface;
struct MechSystems;
struct MENU_s;
struct MoveToMarker;
struct MechTempPosInterface;
struct MechTouchTask;
struct MechTouchTaskAstroJetPack;
struct MechTouchTaskAttack;
struct MechTouchTaskBigJump;
struct MechTouchTaskBlock;
struct MechTouchTaskBuildIt;
struct MechTouchTaskGoTo;
struct MechTouchTaskHatMachine;
struct MechTouchTaskJump;
struct MechTouchTaskPanel;
struct MechTouchTaskPlannedDoubleClickGoTo;
struct MechTouchTaskPlannedGoTo;
struct MechTouchTaskPullLever;
struct MechTouchTaskTag;
struct MechTouchTaskUseForce;
struct MechTouchTaskUseTeleport;
struct MechTouchTaskUseZipUp;
struct MechTouchUI;
struct MechTouchUICharIcon;
struct MechTouchUIElement;
struct MechTouchUIPartySelector;
struct MechTouchUIPauseButton;
struct MechTouchUIPlayerButton;
struct MechTouchUITagButton;
struct MechTouchUITexButton;
struct NuInputTouch;
struct NuInputTouchData;
struct NuTouchInputElement;
struct NuVec2;
struct NuVirtualTouchDevice;
struct SwipeDecalRenderer;
struct ThingProcessData;
struct ThingRenderData;
struct ThingResetData;
struct TouchHolder;
struct WORLDINFO_s;
struct nuvec_s;

struct AIPATHCNX_s;
struct AIPATH_s;
struct AISYS_s;
struct MechAutoJumpVector {
    f32 x;
    f32 y;
    f32 z;
};
struct MechAutoJumpConnection {
    NULISTLNK link;
    AIPATH_s *path;
    AIPATHCNX_s *connection;
    i32 direction;
    u8 active;
    u8 use_path_direction;
    u8 is_using;
    u8 allow_streak;
    f32 cooldown;
    u32 base_colour;
    u32 colour;
    MechAutoJumpVector base_colour_components;
    f32 streak_alpha;
    void *streak_handle;
    f32 streak_reserved;
};
DECOMP_ASSERT(sizeof(MechAutoJumpConnection) == 0x3c, "MechAutoJumpConnection size");
struct NuVec2 {
    float x;
    float y;
};
struct JumpTriggerPacket {
    i32 type;
    GameObject_s *player;
    TouchHolder *touch_holder;
    VuVec velocity;
    u8 field_1c[0x10];
    NuVec2 start;
    NuVec2 end;
};
DECOMP_ASSERT(offsetof(JumpTriggerPacket, player) == 0x4, "Jump trigger player offset");
DECOMP_ASSERT(offsetof(JumpTriggerPacket, touch_holder) == 0x8, "Jump trigger touch holder offset");
DECOMP_ASSERT(offsetof(JumpTriggerPacket, velocity) == 0xc, "Jump trigger velocity offset");
DECOMP_ASSERT(offsetof(JumpTriggerPacket, start) == 0x2c, "Jump trigger start offset");
DECOMP_ASSERT(offsetof(JumpTriggerPacket, end) == 0x34, "Jump trigger end offset");
struct TouchSwipeSample {
    TouchSwipeSample() {
        position.x = 0.0f;
        position.y = 0.0f;
        time = 0.0f;
    }

    NuVec2 position;
    f32 time;
    VuVec object_position;
    VuVec object_velocity;
};
DECOMP_ASSERT(sizeof(TouchSwipeSample) == 0x2c, "Touch swipe sample ABI");
struct TouchHolder {
    TouchHolder() {
        touch_id = -1;
        is_down = 0;
        field_0x6 = 0;
        consumed = 0;
        click_candidate = 0;
        clicked = 0;
        down_position.x = 0.0f;
        down_position.y = 0.0f;
        previous_target_object = NuMechPtr<MechObjectInterface, 4>();
        sample_countdown = 0.0f;
        held_time = 0.0f;
        click_timer = 0.0f;
        double_click_timer = 0.0f;
        release_timer = 0.0f;
        oldest_click_timer = 0.0f;
    }

    i32 touch_id;
    u8 clicked;
    bool is_down;
    u8 field_0x6;
    u8 consumed;
    u8 click_candidate;
    u8 field_0x9[3];
    NuVec2 down_position;
    NuMechPtr<MechObjectInterface, 4> target_object;
    NuMechPtr<MechObjectInterface, 4> previous_target_object;
    NuVec2 touch_position;
    TouchSwipeSample swipe_samples[20];
    f32 held_time;
    f32 click_timer;
    f32 double_click_timer;
    f32 release_timer;
    f32 oldest_click_timer;
    f32 sample_countdown;
};
DECOMP_ASSERT(sizeof(TouchHolder) == 0x3bc, "Touch holder ABI");
DECOMP_ASSERT(offsetof(TouchHolder, swipe_samples) == 0x34, "Touch holder swipe offset");
DECOMP_ASSERT(offsetof(TouchHolder, is_down) == 5, "Touch holder down flag offset");
DECOMP_ASSERT(offsetof(TouchHolder, consumed) == 7, "Touch holder consumed flag offset");
DECOMP_ASSERT(offsetof(TouchHolder, target_object) == 0x14, "Touch holder target offset");
DECOMP_ASSERT(offsetof(TouchHolder, previous_target_object) == 0x20, "Touch holder previous target offset");
DECOMP_ASSERT(offsetof(TouchHolder, touch_position) == 0x2c, "Touch holder position offset");
DECOMP_ASSERT(offsetof(TouchHolder, held_time) == 0x3a4, "Touch holder held time offset");
struct MechInputTouchGestureTracker {
    virtual bool OnDown(GameObject_s &, TouchHolder &);
    virtual bool OnRelease(GameObject_s &, TouchHolder &);
    virtual bool OnClick(GameObject_s &, TouchHolder &);
    virtual bool OnDoubleClick(GameObject_s &, TouchHolder &);
    virtual bool OnHold(GameObject_s &, TouchHolder &);
    virtual bool OnSwipe(GameObject_s &, TouchHolder &, i32);
};
struct ClickToPressStartGestureTracker : MechInputTouchGestureTracker {
    bool OnClick(GameObject_s &, TouchHolder &) override;
};
typedef void (*MechTouchUICallback)(MechTouchUIElement &, TouchHolder &);
float GetAspectRatio();

struct MechTouchUIElement : NuMechPtr<MechTouchUIElement, 4>::ManagedBase {
    MechTouchUIElement()
        : position(), radius_x(0.0f), radius_y(0.0f), on_down(NULL), on_click(NULL), on_hold(NULL), on_release(NULL),
          on_leave(NULL), hovered(0), disabled(0), visible(1), rectangular(0), owner(NULL) {
    }
    MechTouchUIElement(VuVec const &pos, float radius)
        : position(pos), radius_x(GetAspectRatio() * radius), radius_y(radius), on_down(NULL), on_click(NULL),
          on_hold(NULL), on_release(NULL), on_leave(NULL), hovered(0), disabled(0), visible(1), rectangular(0), owner(NULL) {
    }
    virtual ~MechTouchUIElement() {
    }
    virtual void Process(float);
    virtual void Render();

    VuVec position;
    float radius_x;
    float radius_y;
    MechTouchUICallback on_down;
    MechTouchUICallback on_click;
    MechTouchUICallback on_hold;
    MechTouchUICallback on_release;
    MechTouchUICallback on_leave;
    bool hovered;
    u8 disabled;
    bool visible;
    bool rectangular;
    TouchHolder *owner;
};
struct NuInputTouch;
struct NuInputTouchData;
struct NuVirtualTouchDevice;
struct nupad_s;
struct ThingProcessData {
    float t; // frame time for this pass
    u32 paused;
    nupad_s **pads; // -> the caller's nupad_s* pair on its stack
    i32 flags;      // 2 = process pass
};
struct ThingRenderData {};
struct ThingResetData {};
struct WORLDINFO_s;
struct nuvec_s;

struct MechAddon {
    enum ProcessStage : i32 { PROCESS_STAGE_0 = 0 };
    enum RenderStage : i32 { RENDER_STAGE_0 = 0 };
    MechAddon(MechObjectInterface &object, const HashedKey &id) : target(&object), hash_id(id.value), next(NULL) {
    }
    virtual ~MechAddon() {
    }
    virtual void OnAdded() {
    }
    virtual void OnRemoved() {
    }
    virtual bool OnProcess(ProcessStage, f32) {
        return true;
    }
    virtual void OnRender(RenderStage) {
    }
    NuMechPtr<MechObjectInterface, 4> target;
    u32 hash_id;
    MechAddon *next;
};
DECOMP_ASSERT(sizeof(MechAddon) == 0x18, "MechAddon ABI");
DECOMP_ASSERT(offsetof(MechAddon, next) == 0x14, "MechAddon next offset");
DECOMP_ASSERT(sizeof(MechAddon::ProcessStage) == 4, "MechAddon process stage ABI");
struct MechAutoJumpManager : BaseThing {
    char const *GetName() override {
        return "MechAutoJumpManager";
    }
    MechAutoJumpConnection *AddAutoJumpConnection(AIPATH_s *, AIPATHCNX_s *, i32, bool, i32, bool);
    void DeleteJumpConnection(MechAutoJumpConnection *);
    void DeleteJumpConnectionsAndStreaks();
    void Init();
    MechAutoJumpManager(AISYS_s *);
    void PreProcessJumpConnections();
    void Process();
    void ProcessJumpConnections();
    void Render();
    virtual ~MechAutoJumpManager();

    NULISTHDR streaks;
    NULISTHDR jump_connections;
    AISYS_s *ai_sys;
    float streak_time;
};
DECOMP_ASSERT(sizeof(MechAutoJumpManager) == 0x28, "MechAutoJumpManager size");
struct MechAutofireAddon : MechAddon {
    static HashedKey s_hashId;
    MechAutofireAddon(MechObjectInterface &);
    bool OnProcess(MechAddon::ProcessStage, float) override;
    ~MechAutofireAddon() override;
    static void operator delete(void *allocation) {
        NU_FREE(allocation);
    }
    GameObject_s *character;
};
DECOMP_ASSERT(sizeof(MechAutofireAddon) == 0x1c, "MechAutofireAddon ABI");
DECOMP_ASSERT(offsetof(MechAutofireAddon, character) == 0x18, "MechAutofireAddon character offset");
struct MechEdgeStopAddon : MechAddon {
    static HashedKey s_hashId;
    MechEdgeStopAddon(MechObjectInterface &);
    bool OnProcess(MechAddon::ProcessStage, float) override;
    ~MechEdgeStopAddon() override;
    GameObject_s *character;
    f32 stop_timer;
    f32 jump_start_height;
    u8 was_jumping : 1;
};
DECOMP_ASSERT(sizeof(MechEdgeStopAddon) == 0x28, "MechEdgeStopAddon ABI");
DECOMP_ASSERT(offsetof(MechEdgeStopAddon, character) == 0x18, "MechEdgeStopAddon character offset");
DECOMP_ASSERT(offsetof(MechEdgeStopAddon, stop_timer) == 0x1c, "MechEdgeStopAddon timer offset");
DECOMP_ASSERT(offsetof(MechEdgeStopAddon, jump_start_height) == 0x20, "MechEdgeStopAddon height offset");
struct MechInputTouchButton : NuTouchInputElement {
    void ClearTouchLocked(bool);
    bool CouldTouchBeLockedBy(u32);
    i32 FindPossibleTriggeringIndexFromID(u32);
    MechInputTouchButton(NuTouchInputElement::TYPE, i32, i32);
    MechInputTouchButton(i32, u32, float, float, float, float, i32);
    virtual ~MechInputTouchButton() {
    }
    virtual void Render();
    virtual void Update(NuInputTouchData const *);
    virtual void Reset();
    virtual char const *GetName();
    virtual char const *GetDebugText();
    void SetTouchLocked(u32, bool);

    bool possible_triggering_touches[10];
    u32 possible_triggering_touch_ids[10];
    float touch_history[44];
    u32 touch_locked_by;
    i32 button_id;
    bool has_pending_touches;
    bool is_pressed;
};
struct MechInputTouchButtonControlled : MechInputTouchButton {
    MechInputTouchButtonControlled(MechInputTouchMainController &, i32);
    virtual ~MechInputTouchButtonControlled() {
    }
    virtual void Reset();
    virtual bool ControlledUpdate(NuInputTouchData const *);
    virtual void ControlledRender();
    virtual void ControlledReset();

    i32 controller_index;
};
struct MechInputTouchButtonFaker : MechInputTouchButton {
    MechInputTouchButtonFaker(i32, u32, float, float, float, float);
    void Render() override;
    void Update(NuInputTouchData const *) override;
    u8 IsPressed() const override {
        return is_pressed;
    }
};
struct GestureTrackerRegistration {
    MechInputTouchGestureTracker *tracker;
    i32 priority;
};
struct MechInputTouchGestureTrackingSystem : NuTouchInputElement {
    TouchHolder *GetTouch(NuInputTouch const &);
    void LookForClicks(GameObject_s &);
    void LookForDown(GameObject_s &);
    void LookForGestures(GameObject_s &);
    void LookForHold(GameObject_s &);
    void LookForRelease(GameObject_s &);
    void LookForSwipe(GameObject_s &);
    MechInputTouchGestureTrackingSystem();
    void Process(GameObject_s &, NuInputTouchData const &);
    void ReadData(GameObject_s &, NuInputTouchData const &);
    void RegisterGestureTracker(MechInputTouchGestureTracker &, i32);
    void UnregisterGestureTracker(MechInputTouchGestureTracker &);
    void Update(NuInputTouchData const *) override;
    void Render() override {
    }
    ~MechInputTouchGestureTrackingSystem() override;

    // Retail constructs each holder in order and destroys the array in reverse.
    TouchHolder holders[10];
    GestureTrackerRegistration trackers[10];
};
DECOMP_ASSERT(sizeof(MechInputTouchGestureTrackingSystem) == 0x25d8, "Gesture tracking system ABI");
DECOMP_ASSERT(offsetof(MechInputTouchGestureTrackingSystem, holders) == 0x30, "Gesture touch holder offset");
DECOMP_ASSERT(offsetof(MechInputTouchGestureTrackingSystem, trackers) == 0x2588, "Gesture tracker registration offset");
struct MechInputTouchMainController : NuTouchInputElement {
    // Names follow the diamond layout of the virtual console's face buttons.
    enum eButtonTypes {
        BUTTON_LEFT = 0,
        BUTTON_UP = 1,
        BUTTON_DOWN = 2,
        BUTTON_RIGHT = 3,
    };
    f32 stick_values[4];
    union {
        u32 buttons_pressed;
        u8 button_pressed[4];
    };
    union {
        u32 buttons_were_pressed;
        u8 button_was_pressed[4];
    };
    union {
        u32 buttons_repeat;
        u8 button_repeats[4];
    };
    float buttons_repeat_timers[4];
    float field_5c;
    float field_60;
    i32 player_id;
    u8 field_68;
    u8 pad_69[3];

    MechInputTouchMainController(i32);
    void RemoveUnpressedButtons(NuInputTouchData &, NuInputTouchData const &);
    void Render() override;
    void ResetButtons();
    void Update(NuInputTouchData const *) override;
    void UpdateButtons();
    float GetStickX() const override {
        return stick_values[0];
    }
    float GetStickY() const override {
        return stick_values[1];
    }
    void SetStickX(float x) {
        stick_values[0] = x;
    }
    void SetStickY(float y) {
        stick_values[1] = y;
    }
    virtual i32 GetPlayerId() const {
        return player_id;
    }
    ~MechInputTouchMainController() override;
};
DECOMP_ASSERT(sizeof(MechInputTouchMainController) == 0x6c, "Main touch controller ABI");
DECOMP_ASSERT(offsetof(MechInputTouchMainController, button_pressed) == 0x40, "Current touch buttons offset");
DECOMP_ASSERT(offsetof(MechInputTouchMainController, button_was_pressed) == 0x44, "Previous touch buttons offset");
DECOMP_ASSERT(offsetof(MechInputTouchMainController, button_repeats) == 0x48, "Repeated touch buttons offset");
DECOMP_ASSERT(offsetof(MechInputTouchMainController, buttons_repeat_timers) == 0x4c, "Touch repeat timers offset");

struct MechInputTouchDeathStarTurretController : MechInputTouchMainController, MechInputTouchGestureTracker {
    void Activate() override;
    void Deactivate() override;
    MechInputTouchDeathStarTurretController(i32);
    bool OnDown(GameObject_s &, TouchHolder &) override;
    bool OnRelease(GameObject_s &, TouchHolder &) override;
    bool OnSwipe(GameObject_s &, TouchHolder &, i32) override;
    void Update(NuInputTouchData const *) override;
    ~MechInputTouchDeathStarTurretController() override;

    u8 active;
    u8 pad_71[3];
    TouchHolder *aim_touch;
    GIZTURRET_s *turret;
};
DECOMP_ASSERT(sizeof(MechInputTouchDeathStarTurretController) == 0x7c, "Death Star turret touch controller ABI");
DECOMP_ASSERT(offsetof(MechInputTouchDeathStarTurretController, active) == 0x70, "Death Star turret active offset");
DECOMP_ASSERT(offsetof(MechInputTouchDeathStarTurretController, aim_touch) == 0x74, "Death Star turret touch offset");
DECOMP_ASSERT(offsetof(MechInputTouchDeathStarTurretController, turret) == 0x78, "Death Star turret object offset");

struct MechInputTouchBonusCavalryController : MechInputTouchMainController, MechInputTouchGestureTracker {
    void Activate() override;
    void Deactivate() override;
    MechInputTouchBonusCavalryController(i32);
    bool OnDown(GameObject_s &, TouchHolder &) override;
    bool OnRelease(GameObject_s &, TouchHolder &) override;
    void Update(NuInputTouchData const *) override;
    ~MechInputTouchBonusCavalryController() override;

    u8 active;
    u8 pad_71[3];
    TouchHolder *touch;
};
DECOMP_ASSERT(sizeof(MechInputTouchBonusCavalryController) == 0x78, "Bonus cavalry touch controller ABI");
DECOMP_ASSERT(offsetof(MechInputTouchBonusCavalryController, active) == 0x70, "Bonus cavalry touch active offset");
DECOMP_ASSERT(offsetof(MechInputTouchBonusCavalryController, touch) == 0x74, "Bonus cavalry touch pointer offset");

struct MechInputTouchMainDummyButton : NuTouchInputElement {
    MechInputTouchMainController *controller;
    u32 button_type;

    void Render() override {
    }
    void Update(NuInputTouchData const *) override {
    }
    u8 IsPressed() const override;
    MechInputTouchMainDummyButton(MechInputTouchMainController &, u32, MechInputTouchMainController::eButtonTypes);
};
struct MechInputTouchMainDummyStick : NuTouchInputElement {
    MechInputTouchMainController *controller;

    void Render() override {
    }
    void Update(NuInputTouchData const *) override {
    }
    float GetStickX() const override {
        return controller->stick_values[2];
    }
    float GetStickY() const override {
        return controller->stick_values[3];
    }
    virtual i32 GetPlayerId() const {
        return controller->GetPlayerId();
    }
    MechInputTouchMainDummyStick(MechInputTouchMainController &, NuTouchInputElement::TYPE);
};
struct MechInputTouchMenuController : MechInputTouchMainController, MechInputTouchGestureTracker {
    static i32 AnyTouchesThisFrame; // original bss, consumed by startup/menu presentation
    static bool PackButtonPressed;  // original 1-byte bss (read/cleared by NuMain)
    static i32 PackButtonID;        // original data, initially -1 (menu id for in-app purchase pack)
    static f32 PackButtonW;
    static f32 PackButtonX;
    static f32 PackButtonY;
    static bool PackButtonActive;
    static NuVec2 LastTouchPos;
    void Activate();
    void Deactivate();
    MechInputTouchMenuController(i32);
    bool OnClick(GameObject_s &, TouchHolder &) override;
    bool OnDoubleClick(GameObject_s &, TouchHolder &) override;
    bool OnDown(GameObject_s &, TouchHolder &) override;
    bool OnHold(GameObject_s &, TouchHolder &) override;
    bool OnRelease(GameObject_s &, TouchHolder &) override;
    bool OnSwipe(GameObject_s &, TouchHolder &, i32) override;
    void Render() override;
    void Update(NuInputTouchData const *) override;
    void UpdateButtons(i32);
    ~MechInputTouchMenuController() override;

    TouchHolder *field_70;
    MENU_s *field_74;
    u8 field_78;
};
DECOMP_ASSERT(offsetof(MechInputTouchMenuController, field_70) == 0x70, "Menu touch controller first state offset");
DECOMP_ASSERT(offsetof(MechInputTouchMenuController, field_78) == 0x78, "Menu touch controller flag offset");
DECOMP_ASSERT(sizeof(MechInputTouchMenuController) == 0x7c, "Menu touch controller ABI");
struct MechInputTouchPodraceController : MechInputTouchMainController, MechInputTouchGestureTracker {
    static void operator delete(void *allocation) {
        NU_FREE(allocation);
    }
    void Activate() override;
    void Deactivate() override;
    MechInputTouchPodraceController(i32);
    bool OnDown(GameObject_s &, TouchHolder &) override;
    bool OnRelease(GameObject_s &, TouchHolder &) override;
    void Update(NuInputTouchData const *) override;
    ~MechInputTouchPodraceController() override;

    u8 active;
    u8 pad_71[3];
    TouchHolder *steering_touch;
};
DECOMP_ASSERT(sizeof(MechInputTouchPodraceController) == 0x78, "Podrace controller ABI");
DECOMP_ASSERT(offsetof(MechInputTouchPodraceController, steering_touch) == 0x74,
              "Podrace controller steering touch offset");
struct MechInputTouchSpeederChaseController : MechInputTouchMainController, MechInputTouchGestureTracker {
    void Activate();
    void Deactivate();
    bool IsDownSwipe(NuVec2 const &, NuVec2 const &);
    i32 IsSwipeAgainstDirection(NuVec2 const &, NuVec2 const &, bool);
    i32 IsSwipeWithDirection(NuVec2 const &, NuVec2 const &, bool);
    bool IsUpSwipe(NuVec2 const &, NuVec2 const &);
    MechInputTouchSpeederChaseController(i32);
    bool OnClick(GameObject_s &, TouchHolder &) override;
    bool OnDoubleClick(GameObject_s &, TouchHolder &) override;
    bool OnDown(GameObject_s &, TouchHolder &) override;
    bool OnRelease(GameObject_s &, TouchHolder &) override;
    bool OnSwipe(GameObject_s &, TouchHolder &, i32) override;
    void Update(NuInputTouchData const *) override;
    ~MechInputTouchSpeederChaseController() override;
    static void operator delete(void *allocation) {
        NU_FREE(allocation);
    }

    TouchHolder *touch_holder;
    f32 swipe_y;
    f32 cooldown;
    bool active;
    bool swipe_direction;
};
DECOMP_ASSERT(sizeof(MechInputTouchSpeederChaseController) == 0x80, "Speeder chase touch controller ABI");
struct MechInputTouchSystem {
    static i32 s_baseControlMode;
    static i32 s_actualTouchMode;
    virtual ~MechInputTouchSystem() {
    }
    virtual char const *GetName();
    void AddChangeLayoutButtons(NuVirtualTouchDevice &, i32);
    i32 ChooseTouchLayout(bool);
    static void ConvertToScreenCoords(float, float, float &, float &);
    bool CouldTouchBeLockedBy(u32, MechInputTouchButton *);
    void CreateGamePanels();
    void CreateGamePlayLayoutBlank(NuVirtualTouchDevice &, i32);
    void CreateGamePlayLayoutConsoleMode(NuVirtualTouchDevice &, i32);
    void CreateGamePlayLayoutGestureBased(NuVirtualTouchDevice &, i32);
    void CreateGamePlayLayoutGestureBased_Cavalry(NuVirtualTouchDevice &, i32);
    void CreateGamePlayLayoutGestureBased_DeathStarTurret(NuVirtualTouchDevice &, i32);
    void CreateGamePlayLayoutGestureBased_Podrace(NuVirtualTouchDevice &, i32);
    void CreateGamePlayLayoutGestureBased_SpeederChase(NuVirtualTouchDevice &, i32);
    static f32 DetermineMoveDir2D(GameObject_s &, VuVec const &, bool, VuVec &);
    static void FindTargetForce(WORLDINFO_s *, GameObject_s &, VuVec const &, VuVec const &, float &,
                                MechObjectInterface *&, bool &, bool);
    static MechObjectInterface *FindTargetObject(GameObject_s &, VuVec const &, i32, MechObjectInterface *,
                                                 MechTempPosInterface *);
    void Init();
    MechInputTouchSystem();
    virtual void ProcessEvenWhenPaused(ThingProcessData *);
    void ResetAllOwners();
    void SetTouchLockedBy(u32, MechInputTouchButton *, bool);
    MechInputTouchButton *TouchLockedBy(u32);

    i32 control_mode;
    u8 initialized;
    MechInputTouchButton *locked_buttons[10];
    u32 locked_touch_ids[10];
};
struct MechInputTouchVirtualConsoleController : MechInputTouchMainController, MechInputTouchGestureTracker {
    static i16 s_textures[9];
    static f32 s_noInputTimer;
    static float s_defaultDPadPosX;
    static float s_defaultDPadPosY;
    static float s_defaultButtonsPosX;
    static float s_defaultButtonsPosY;
    static float s_defaultDPadPosX_SmallScreen;
    static float s_defaultDPadPosY_SmallScreen;
    static float s_defaultButtonsPosX_SmallScreen;
    static float s_defaultButtonsPosY_SmallScreen;

    void Activate() override;
    void Deactivate() override;
    static void LoadPerm();
    MechInputTouchVirtualConsoleController(i32);
    bool OnDown(GameObject_s &, TouchHolder &) override;
    bool OnRelease(GameObject_s &, TouchHolder &) override;
    void ProcessDragMovement(GameObject_s &);
    void ResetButtonPositionsToDefault();
    bool ShouldBeActive();
    void Update(NuInputTouchData const *) override;
    void UpdateButtonPositions();
    void UpdateDPadPos();
    ~MechInputTouchVirtualConsoleController() override;
    static void operator delete(void *allocation) {
        NU_FREE(allocation);
    }

    u8 active;
    u8 pad_71[3];
    TouchHolder *dpad_touch;
    TouchHolder *drag_touch;
    MechTouchUIElement *buttons[4];
    MechTouchUIElement *dpad;
    MechTouchUIElement *lock_button;
    MechTouchUIElement *button_mover;
};
DECOMP_ASSERT(sizeof(MechInputTouchVirtualConsoleController) == 0x98, "virtual controller ABI");
DECOMP_ASSERT(offsetof(MechInputTouchVirtualConsoleController, dpad_touch) == 0x74,
              "virtual controller D-pad touch offset");
DECOMP_ASSERT(offsetof(MechInputTouchVirtualConsoleController, dpad) == 0x8c, "virtual controller D-pad offset");
struct MechJumpAutoPilotAddon : MechAddon {
    static HashedKey s_hashId;
    void AnalyseJumpTrajectory();
    void CalculateModifiedJumpTrajectory();
    void LookForBottomInt(VuVec const &);
    void LookForLandingPoint();
    bool LookForLandingSpotAroundPoint(VuVec const &);
    void LookForTerrInt(VuVec const &);
    MechJumpAutoPilotAddon(MechObjectInterface &);
    void ModifyJump();
    bool OnProcess(MechAddon::ProcessStage, float) override;
    void ProcJumpingToCertainDoom();
    void Recalculate();
    virtual ~MechJumpAutoPilotAddon();
    GameObject_s *character;
    i32 state;
    f32 elapsed_time;
    VuVec field_24;
    VuVec field_34;
    VuVec field_44;
    VuVec field_54;
    VuVec field_64;
    VuVec field_74;
    VuVec field_84;
    f32 field_94;
    f32 speed_scale;
    bool field_9c;
    bool field_9d;
    bool started;
};
DECOMP_ASSERT(sizeof(MechJumpAutoPilotAddon) == 0xa0, "Jump autopilot addon ABI");
DECOMP_ASSERT(offsetof(MechJumpAutoPilotAddon, character) == 0x18, "Jump autopilot character offset");
DECOMP_ASSERT(offsetof(MechJumpAutoPilotAddon, field_24) == 0x24, "Jump autopilot start position offset");
DECOMP_ASSERT(offsetof(MechJumpAutoPilotAddon, field_44) == 0x44, "Jump autopilot trajectory position offset");
DECOMP_ASSERT(offsetof(MechJumpAutoPilotAddon, field_64) == 0x64, "Jump autopilot bottom hit offset");
DECOMP_ASSERT(offsetof(MechJumpAutoPilotAddon, field_84) == 0x84, "Jump autopilot landing position offset");
DECOMP_ASSERT(offsetof(MechJumpAutoPilotAddon, speed_scale) == 0x98, "Jump autopilot speed scale offset");
DECOMP_ASSERT(offsetof(MechJumpAutoPilotAddon, started) == 0x9e, "Jump autopilot started offset");
struct GIZOBSTACLE_s;
struct GIZMOBLOWUP_s;
struct GIZFORCE_s;
struct GIZBUILDIT_s;
struct LEVER_s;
struct TELEPORT_s;
struct HATMACHINE_s;
struct GIZPANEL_s;
struct GIZTURRET_s;
struct PART_s;

struct MechObjectInterface : NuMechPtr<MechObjectInterface, 4>::ManagedBase {
    virtual ~MechObjectInterface() {
    }
    virtual void GetPos(VuVec &, i32) const {
    }
    virtual void GetFloorTargetPos(VuVec &, i32) const;
    virtual f32 GetRadius() const {
        return 0.0f;
    }
    virtual f32 GetHeight() const {
        const f32 radius = GetRadius();
        return radius + radius;
    }
    virtual const char *GetTargetName() const {
        return "???";
    }
    virtual i32 GetObjectType() const {
        return 0;
    }
    virtual void TargetedFlash() {
    }
    virtual bool IsDead() {
        return 1;
    }
    virtual void *GetTgtVoidPtr() {
        return NULL;
    }
    virtual GameObject_s *GetCharacterObject() {
        return NULL;
    }
    virtual GIZOBSTACLE_s *GetGizObstacle() {
        return NULL;
    }
    virtual GIZMOBLOWUP_s *GetGizBlowup() {
        return NULL;
    }
    virtual GIZFORCE_s *GetGizForce() {
        return NULL;
    }
    virtual GIZBUILDIT_s *GetGizBuildit() {
        return NULL;
    }
    virtual LEVER_s *GetGizLever() {
        return NULL;
    }
    virtual TELEPORT_s *GetTeleport() {
        return NULL;
    }
    virtual HATMACHINE_s *GetHatMachine() {
        return NULL;
    }
    virtual GIZPANEL_s *GetPanel() {
        return NULL;
    }
    virtual GIZTURRET_s *GetGizTurret() {
        return NULL;
    }
    virtual PART_s *GetPart() {
        return NULL;
    }
};
DECOMP_ASSERT(sizeof(MechObjectInterface) == 8, "MechObjectInterface ABI");
DECOMP_ASSERT(sizeof(NuMechPtr<MechObjectInterface, 4>) == 12, "Mech object reference ABI");

struct MechTouchUIAnimation {
    f32 *target;
    f32 from;
    f32 to;
    f32 elapsed;
    f32 duration;
    f32 delay;
    f32 value;

    MechTouchUIAnimation() {
        Initialize();
    }
    void Initialize() {
        target = &value;
        elapsed = 0.0f;
        duration = -1.0f;
        delay = 0.0f;
    }
    void Start(f32 start, f32 end, f32 time) {
        from = start;
        to = end;
        elapsed = 0.0f;
        duration = time;
        delay = 0.0f;
    }
    bool IsActive() const {
        return !(duration < 0.0f) && !(elapsed >= duration + delay);
    }
    void Process(f32 frame_time) {
        if (IsActive()) {
            elapsed += frame_time;
            if (elapsed > duration + delay) {
                elapsed = duration + delay;
            }
            if (elapsed >= delay) {
                *target = ((elapsed - delay) / duration) * (to - from) + from;
            }
        }
    }
};
struct MechTouchColourAnimation {
    VuVec *target;
    VuVec from;
    VuVec to;
    f32 elapsed;
    f32 duration;
    f32 delay;
    VuVec value;
    MechTouchColourAnimation() : target(&value), elapsed(0.0f), duration(-1.0f), delay(0.0f) {
    }
    bool IsActive() const {
        return !(duration < 0.0f) && !(elapsed >= duration + delay);
    }
    void Process(f32 frame_time) {
        if (IsActive()) {
            elapsed += frame_time;
            if (elapsed > duration + delay) {
                elapsed = duration + delay;
            }
            if (elapsed >= delay) {
                f32 fraction = (elapsed - delay) / duration;
                *target = VuVec((to.x - from.x) * fraction + from.x, (to.y - from.y) * fraction + from.y,
                                (to.z - from.z) * fraction + from.z, 0.0f);
            }
        }
    }
};
struct MoveToMarker : NuMechPtr<MoveToMarker, 4>::ManagedBase {
    void BlowUp();
    void FadeOut();
    MoveToMarker(MechObjectInterface &);
    void Process(float);
    void Render();
    VuVec position;
    MechTouchColourAnimation colour;
    f32 field_58;
    f32 field_5c;
    f32 height;
    MechTouchUIAnimation rotation;
    MechTouchUIAnimation scale;
    MechTouchUIAnimation secondary_rotation;
    MechTouchUIAnimation radius;
    MechTouchUIAnimation alpha;
    NuMechPtr<MechObjectInterface, 4> target;
    i32 field_fc;
    i32 field_100;
    f32 field_104;
    union {
        u8 flags;
        struct {
            u8 field_108_0 : 1;
            u8 field_108_1 : 1;
            u8 fading_out : 1;
            u8 field_108_3 : 1;
            u8 blowing_up : 1;
            u8 temporary_target : 1;
            u8 persistent : 1;
            u8 field_108_7 : 1;
        };
    };
};
DECOMP_ASSERT(sizeof(MoveToMarker) == 0x10c, "Move marker ABI");
DECOMP_ASSERT(offsetof(MoveToMarker, colour) == 0x18, "Move marker colour offset");
DECOMP_ASSERT(offsetof(MoveToMarker, rotation) == 0x64, "Move marker rotation offset");
DECOMP_ASSERT(offsetof(MoveToMarker, target) == 0xf0, "Move marker target offset");
DECOMP_ASSERT(offsetof(MoveToMarker, flags) == 0x108, "Move marker flags offset");

struct MechAddonCollection {
    explicit MechAddonCollection(MechObjectInterface &object) : target(&object), first(NULL) {
    }
    MechAddon *Find(const HashedKey &id) {
        for (MechAddon *addon = first; addon != NULL; addon = addon->next) {
            if (addon->hash_id == id.value) {
                return addon;
            }
        }
        return NULL;
    }
    ~MechAddonCollection() {
        MechAddon *addon = first;
        while (addon != NULL) {
            MechAddon *next = addon->next;
            addon->OnRemoved();
            delete addon;
            addon = next;
        }
    }
    virtual void Add(MechAddon &addon) {
        if (target.Get() != addon.target.Get())
            return;
        if (first != NULL) {
            for (MechAddon *current = first; current != NULL; current = current->next) {
                if (current == &addon)
                    return;
            }
            MechAddon *last = first;
            while (last->next != NULL)
                last = last->next;
            last->next = &addon;
        } else {
            first = &addon;
        }
        addon.OnAdded();
    }
    virtual void Remove(MechAddon &addon) {
        MechAddon *current = first;
        MechAddon *previous = NULL;
        while (current != NULL && current != &addon) {
            previous = current;
            current = current->next;
        }
        if (current != NULL) {
            if (previous != NULL)
                previous->next = current->next;
            else
                first = current->next;
            current->OnRemoved();
            delete current;
        }
    }
    virtual void Process(MechAddon::ProcessStage stage, f32 elapsed) {
        MechAddon *addon = first;
        while (addon != NULL) {
            MechAddon *next = addon->next;
            if (!addon->OnProcess(stage, elapsed))
                Remove(*addon);
            addon = next;
        }
    }
    virtual void Render(MechAddon::RenderStage stage) {
        // The original loop at 0x46f780 does not advance its current pointer.
        MechAddon *addon = first;
        while (addon != NULL)
            addon->OnRender(stage);
    }
    NuMechPtr<MechObjectInterface, 4> target;
    MechAddon *first;
};
DECOMP_ASSERT(sizeof(MechAddonCollection) == 0x14, "MechAddonCollection ABI");
DECOMP_ASSERT(offsetof(MechAddonCollection, first) == 0x10, "MechAddonCollection head offset");
struct MechTempPosInterface : MechObjectInterface {
    VuVec position;
    f32 radius;
    MechTempPosInterface() : position(VuVec_Zero), radius(0.2f) {
    }
    void GetPos(VuVec &result, i32) const override {
        result.xyz = position.xyz;
    }
    void GetFloorTargetPos(VuVec &, i32) const override;
    f32 GetRadius() const override {
        return radius;
    }
    f32 GetHeight() const override {
        return 0.2f;
    }
    const char *GetTargetName() const override {
        return "(TEMPPOS)";
    }
    i32 GetObjectType() const override {
        return 1;
    }
    MechTempPosInterface(VuVec const &);
    MechTempPosInterface(nuvec_s const &);
};
DECOMP_ASSERT(sizeof(MechTempPosInterface) == 0x1c, "Temporary position interface size");
DECOMP_ASSERT(offsetof(MechTempPosInterface, position) == 8, "Temporary target position offset");
DECOMP_ASSERT(offsetof(MechTempPosInterface, radius) == 0x18, "Temporary target radius offset");

struct MechInputTouchGestureBasedController : MechInputTouchMainController, MechInputTouchGestureTracker {
    struct StickMode {
        u32 value;
    };
    void Activate();
    void Deactivate();
    void KillTasks(bool);
    MechInputTouchGestureBasedController(i32, MechInputTouchGestureBasedController::StickMode);
    bool MenuDisable();
    bool OnClick(GameObject_s &, TouchHolder &) override;
    bool OnDoubleClick(GameObject_s &, TouchHolder &) override;
    bool OnDown(GameObject_s &, TouchHolder &) override;
    bool OnHold(GameObject_s &, TouchHolder &) override;
    bool OnRelease(GameObject_s &, TouchHolder &) override;
    bool OnSwipe(GameObject_s &, TouchHolder &, i32) override;
    bool PerformCloseMechanic(GameObject_s &, TouchHolder &);
    void ProcessAutoJumpOverGap(GameObject_s *);
    void ProcessAutoJumpWhenStuck(GameObject_s &);
    void ProcessDragMovement(GameObject_s &);
    void Render() override;
    bool StartJumpUsingAIPath(JumpTriggerPacket const &, i32);
    void StartNewTask(MechTouchTask *, TouchHolder &, bool, bool);
    bool TriggerJumpTask(JumpTriggerPacket const &, bool, bool, bool);
    void Update(NuInputTouchData const *) override;
    ~MechInputTouchGestureBasedController() override;

    MechTempPosInterface temporary_position;
    StickMode stick_mode;
    TouchHolder *field_90;
    TouchHolder *field_94;
    f32 field_98;
    f32 field_9c;
    f32 field_a0;
    u8 active;
    u8 field_a5;
    u8 field_a6;
    u8 pad_a7;
    TouchHolder *smart_bomb_touch;
    NuMechPtr<MechTouchUIElement, 4> tag_button;
};
DECOMP_ASSERT(sizeof(MechInputTouchGestureBasedController) == 0xb8, "Gesture touch controller ABI");
DECOMP_ASSERT(offsetof(MechInputTouchGestureBasedController, temporary_position) == 0x70,
              "Gesture controller temporary target offset");
DECOMP_ASSERT(offsetof(MechInputTouchGestureBasedController, stick_mode) == 0x8c,
              "Gesture controller stick mode offset");
DECOMP_ASSERT(offsetof(MechInputTouchGestureBasedController, active) == 0xa4, "Gesture controller active flag offset");
DECOMP_ASSERT(offsetof(MechInputTouchGestureBasedController, field_90) == 0x90,
              "Gesture controller first touch offset");
DECOMP_ASSERT(offsetof(MechInputTouchGestureBasedController, field_94) == 0x94,
              "Gesture controller second touch offset");
DECOMP_ASSERT(offsetof(MechInputTouchGestureBasedController, smart_bomb_touch) == 0xa8,
              "Gesture controller smart bomb touch offset");
DECOMP_ASSERT(offsetof(MechInputTouchGestureBasedController, tag_button) == 0xac,
              "Gesture controller tag button reference offset");
struct MechTouchTask {
    MechTouchTask(MechInputTouchGestureBasedController &);
    virtual ~MechTouchTask();
    virtual const HashedKey &GetHashId() {
        return HashId;
    }
    virtual void OnStart() {
    }
    virtual void OnStop() {
    }
    virtual void OnSuspend() {
    }
    virtual void OnResume() {
    }
    virtual bool Update() {
        return false;
    }
    virtual void BackgroundProcess() {
    }
    virtual void Render() {
    }
    virtual bool UpdateTarget(MechObjectInterface &) {
        return false;
    }
    virtual i32 IsGoToTask() {
        return 0;
    }
    virtual bool IsBigJumpTask() {
        return false;
    }
    static HashedKey HashId;
    MechTouchTask *next;
    MechInputTouchGestureBasedController *controller;
    GameObject_s *character;
    TouchHolder *touch_holder;
    u8 flags;
};
DECOMP_ASSERT(sizeof(MechTouchTask) == 0x18, "MechTouchTask ABI");
DECOMP_ASSERT(offsetof(MechTouchTask, character) == 0xc, "Touch task character offset");
DECOMP_ASSERT(offsetof(MechTouchTask, touch_holder) == 0x10, "Touch task holder offset");
struct MechTouchTaskAstroJetPack : MechTouchTask {
    static HashedKey HashId;
    MechTouchTaskAstroJetPack(MechInputTouchGestureBasedController &);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    bool Update() override;
    bool started;
    f32 start_timeout;
    f32 grounded_time;
};
DECOMP_ASSERT(sizeof(MechTouchTaskAstroJetPack) == 0x20, "Astro jetpack task ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskAstroJetPack, started) == 0x15, "Astro jetpack started offset");
DECOMP_ASSERT(offsetof(MechTouchTaskAstroJetPack, start_timeout) == 0x18, "Astro jetpack timeout offset");
struct MechTouchTaskBigJump : MechTouchTask {
    static HashedKey HashId;
    MechTouchTaskBigJump(MechInputTouchGestureBasedController &, MechObjectInterface &, signed char);
    MechTouchTaskBigJump(MechInputTouchGestureBasedController &, nuvec_s &, signed char);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    bool IsBigJumpTask() override {
        return true;
    }
    bool Update() override;
    VuVec destination;
    bool started;
    u8 field_29;
    i8 animation;
};
DECOMP_ASSERT(sizeof(MechTouchTaskBigJump) == 0x2c, "Big jump task ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskBigJump, destination) == 0x18, "Big jump destination offset");
DECOMP_ASSERT(offsetof(MechTouchTaskBigJump, animation) == 0x2a, "Big jump animation offset");
struct MechTouchTaskBlock : MechTouchTask {
    static HashedKey HashId;
    MechTouchTaskBlock(MechInputTouchGestureBasedController &);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    bool Update() override;
};
struct MechTouchTaskGoTo : MechTouchTask {
    MechTouchTaskGoTo(MechInputTouchGestureBasedController &, MechObjectInterface *);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    void OnStart() override;
    void OnStop() override;
    void Render() override;
    bool Update() override;
    virtual void UpdateStuck();
    bool UpdateTarget(MechObjectInterface &) override;
    i32 IsGoToTask() override {
        return 1;
    }
    virtual ~MechTouchTaskGoTo();
    static HashedKey HashId;
    NuMechPtr<MechObjectInterface, 4> target;
    f32 movement_x;
    f32 movement_y;
    i32 room;
    f32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3c;
    f32 field_40;
    f32 field_44;
    f32 field_48;
    u8 field_4c;
    u8 field_4d;
    u8 field_4e;
    u8 field_4f;
    u8 field_50;
    u8 field_51;
    u8 pad_52[2];
    NuMechPtr<MoveToMarker, 4> move_to_marker;
};
DECOMP_ASSERT(sizeof(MechTouchTaskGoTo) == 0x60, "MechTouchTaskGoTo ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskGoTo, move_to_marker) == 0x54, "GoTo marker reference offset");
struct MechTouchTaskAttack : MechTouchTaskGoTo {
    static HashedKey HashId;
    MechTouchTaskAttack(MechInputTouchGestureBasedController &, MechObjectInterface *, VuVec const &);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    void OnStart() override;
    void OnStop() override;
    void Render() override;
    bool Update() override;
    u8 field_60;
    u8 pad_61[3];
};
DECOMP_ASSERT(sizeof(MechTouchTaskAttack) == 0x64, "Attack touch task ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskAttack, field_60) == 0x60, "Attack state offset");
struct MechTouchTaskBuildIt : MechTouchTaskGoTo {
    MechTouchTaskBuildIt(MechInputTouchGestureBasedController &, MechObjectInterface *, VuVec const &);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    bool Update() override;
    static HashedKey HashId;
};
struct MechTouchTaskHatMachine : MechTouchTaskGoTo {
    static HashedKey HashId;
    MechTouchTaskHatMachine(MechInputTouchGestureBasedController &, MechObjectInterface *, VuVec const &);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    bool Update() override;
    HATMACHINE_s *machine;
};
DECOMP_ASSERT(sizeof(MechTouchTaskHatMachine) == 0x64, "Hat machine touch task ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskHatMachine, machine) == 0x60, "Hat machine touch task object offset");
struct MechTouchTaskJump : MechTouchTask {
    static HashedKey HashId;
    MechTouchTaskJump(MechInputTouchGestureBasedController &, JumpTriggerPacket const &, bool, bool);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    void OnStop() override;
    bool Update() override;
    i32 frames;
    VuVec velocity;
    NuVec2 stick;
    NuVec2 start;
    NuVec2 end;
    bool started;
    bool landed;
    bool descending;
    bool disable_autopilot;
    bool use_velocity;
};
DECOMP_ASSERT(sizeof(MechTouchTaskJump) == 0x4c, "Jump task ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskJump, velocity) == 0x1c, "Jump task velocity offset");
DECOMP_ASSERT(offsetof(MechTouchTaskJump, started) == 0x44, "Jump task started offset");
struct MechTouchTaskPanel : MechTouchTaskGoTo {
    static HashedKey HashId;
    MechTouchTaskPanel(MechInputTouchGestureBasedController &, MechObjectInterface *, VuVec const &);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    bool Update() override;
};
DECOMP_ASSERT(sizeof(MechTouchTaskPanel) == 0x60, "Panel touch task ABI");
struct MechTouchTaskPlannedDoubleClickGoTo : MechTouchTask {
    static HashedKey HashId;
    void BackgroundProcess() override;
    MechTouchTaskPlannedDoubleClickGoTo(MechInputTouchGestureBasedController &, MechObjectInterface *);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    void OnResume() override;
    void OnStart() override;
    void OnStop() override;
    bool Update() override;
    ~MechTouchTaskPlannedDoubleClickGoTo() override;

    NuMechPtr<MechObjectInterface, 4> target;
    NuMechPtr<MoveToMarker, 4> move_to_marker;
    MechTempPosInterface target_position;
    u8 field_4c;
    bool finished;
    u8 field_4e;
    u8 pad_4f;
};
struct MechTouchPlannedWaypoint {
    u8 active;
    u8 pad_1[3];
    VuVec position;
    i32 field_14;
    MechTempPosInterface target_position;

    MechTouchPlannedWaypoint() : target_position() {
        active = 0;
        position = VuVec_Zero;
        field_14 = 0;
    }
};
DECOMP_ASSERT(sizeof(MechTouchPlannedWaypoint) == 0x34, "Planned waypoint ABI");
DECOMP_ASSERT(offsetof(MechTouchPlannedWaypoint, target_position) == 0x18, "Planned waypoint target offset");

struct MechTouchTaskPlannedGoTo : MechTouchTask {
    static HashedKey HashId;
    void AnalysePath();
    void BackgroundProcess() override;
    void GenerateWaypoints();
    MechTouchTaskPlannedGoTo(MechInputTouchGestureBasedController &, MechObjectInterface *, bool *);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    void OnResume() override;
    void OnStart() override;
    void OnStop() override;
    void SetupForAnalysis();
    bool Update() override;
    ~MechTouchTaskPlannedGoTo() override;

    u32 analysis_state;
    VuVec *path_points;
    i32 field_20;
    i32 path_index;
    i32 path_count;
    VuVec start_position;
    f32 step_x;
    f32 step_z;
    f32 step_y;
    i32 last_index;
    MechTouchTaskGoTo *go_to_task;
    MechTempPosInterface target_position;
    NuMechPtr<MechObjectInterface, 4> target;
    MechTouchPlannedWaypoint waypoints[32];
    i32 current_waypoint;
    u8 field_6fc;
    u8 field_6fd;
    u8 field_6fe;
    u8 field_6ff;
    bool *completion;
    NuMechPtr<MoveToMarker, 4> move_to_marker;
};
DECOMP_ASSERT(sizeof(MechTouchTaskPlannedGoTo) == 0x710, "Planned touch task ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskPlannedGoTo, target_position) == 0x50, "Planned target position offset");
DECOMP_ASSERT(offsetof(MechTouchTaskPlannedGoTo, waypoints) == 0x78, "Planned waypoint array offset");
struct MechTouchTaskPullLever : MechTouchTaskGoTo {
    static HashedKey HashId;
    MechTouchTaskPullLever(MechInputTouchGestureBasedController &, MechObjectInterface *, VuVec const &);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    bool Update() override;
    LEVER_s *lever;
};
DECOMP_ASSERT(sizeof(MechTouchTaskPullLever) == 0x64, "Lever touch task ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskPullLever, lever) == 0x60, "Lever touch task object offset");
struct MechTouchTaskTag : MechTouchTask {
    static HashedKey HashId;
    MechTouchTaskTag(MechInputTouchGestureBasedController &, GameObject_s &);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    bool Update() override;
    GameObject_s *target;
};
DECOMP_ASSERT(sizeof(MechTouchTaskTag) == 0x1c, "Tag touch task ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskTag, target) == 0x18, "Tag touch task target offset");
struct MechTouchTaskUseForce : MechTouchTaskGoTo {
    static HashedKey HashId;
    MechTouchTaskUseForce(MechInputTouchGestureBasedController &, MechObjectInterface *, VuVec const &);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    void OnStart() override;
    void OnStop() override;
    bool Update() override;
    u8 field_60;
    u8 pad_61[3];
};
DECOMP_ASSERT(sizeof(MechTouchTaskUseForce) == 0x64, "Force touch task ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskUseForce, field_60) == 0x60, "Force touch task flag offset");
struct MechTouchTaskUseTeleport : MechTouchTaskGoTo {
    static HashedKey HashId;
    MechTouchTaskUseTeleport(MechInputTouchGestureBasedController &, MechObjectInterface *, VuVec const &);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    bool Update() override;
    NuMechPtr<MechObjectInterface, 4> field_60;
};
DECOMP_ASSERT(sizeof(MechTouchTaskUseTeleport) == 0x6c, "Teleport touch task ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskUseTeleport, field_60) == 0x60, "Teleport touch task reference offset");
struct MechTouchTaskUseZipUp : MechTouchTask {
    static HashedKey HashId;
    MechTouchTaskUseZipUp(MechInputTouchGestureBasedController &);
    const HashedKey &GetHashId() override {
        return HashId;
    }
    void OnStart() override;
    bool Update() override;
};
DECOMP_ASSERT(sizeof(MechTouchTaskBlock) == 0x18, "Block touch task ABI");
DECOMP_ASSERT(sizeof(MechTouchTaskUseZipUp) == 0x18, "Zip-up touch task ABI");
DECOMP_ASSERT(sizeof(MechTouchTaskPlannedDoubleClickGoTo) == 0x50, "Double-click touch task ABI");
DECOMP_ASSERT(offsetof(MechTouchTaskPlannedDoubleClickGoTo, finished) == 0x4d, "Double-click completion flag offset");
struct MechTouchUI : MechInputTouchGestureTracker {
    bool AddUIElement(MechTouchUIElement &);
    void Init();
    MechTouchUI();
    bool OnClick(GameObject_s &, TouchHolder &) override;
    bool OnDoubleClick(GameObject_s &, TouchHolder &) override;
    bool OnDown(GameObject_s &, TouchHolder &) override;
    bool OnHold(GameObject_s &, TouchHolder &) override;
    bool OnRelease(GameObject_s &, TouchHolder &) override;
    MechTouchUIElement *PickElement(NuVec2 &);
    void Process(float);
    bool RemoveUIElement(MechTouchUIElement &);
    void Render();
    ~MechTouchUI();

    MechTouchUIElement *elements[32];
};
struct MechTouchUICharIcon : MechTouchUIElement {
    MechTouchUICharIcon(MechTouchUIPartySelector &, VuVec const &, i32, float);
    void Process(float) override;
    void Render() override;
    void SetupDisabled();
    i32 character_id;
    f32 icon_scale;
    u8 selected;
    u8 field_0x45;
    u8 field_0x46;
    u8 field_0x47;
    f32 *alpha_target;
    f32 alpha_start;
    f32 alpha_end;
    f32 alpha_elapsed;
    f32 alpha_duration;
    f32 alpha_delay;
    f32 icon_alpha;
    MechTouchUIPartySelector *selector;
    u8 field_0x68[0x80 - 0x68];
};
struct MechTouchUIPartySelector {
    void BlendOut();
    bool BlendedOut();
    void Cleanup();
    MechTouchUIPartySelector(MechTouchUIPlayerButton &, i32 *);
    ~MechTouchUIPartySelector();
    i32 icon_count;
    MechTouchUICharIcon *icons[32];
    MechTouchUIPlayerButton *player_button;
    u8 field_0x88;
};
struct MechTouchUIPauseButton : MechTouchUIElement {
    MechTouchUIPauseButton();
    void Process(float) override;
    void Render() override;
    float disable_timer;
    float skip_prompt_timer;
};
struct MechTouchUIPlayerButton : MechTouchUIElement {
    MechTouchUIPlayerButton();
    void Process(float) override;
    void SetupTargetIds();
    void ShowChooser();
    void TriggerTagNext();
    union {
        MechTouchUIPartySelector *selector;
        void *panel_state;
    };
    u8 chooser_mode;
    u8 field_0x41[3];
    i32 target_ids[32];
    i32 free_play_target_ids[32];
    u8 field_0x144[0x164 - 0x144];
};
struct MechTouchUITagButton : MechTouchUIElement {
    void FadeOut();
    MechTouchUITagButton(GameObject_s &, TouchHolder &);
    void Process(float) override;
    void Render() override;
    ~MechTouchUITagButton() override;
    NuMechPtr<MechObjectInterface, 4> target_object;
    TouchHolder *touch_holder;
    MechTouchUIAnimation first_fade;
    MechTouchUIAnimation hover_animation;
    MechTouchUIAnimation size_animation;
    MechTouchUIAnimation second_fade;
    f32 field_0xbc;
    MechTouchUIAnimation timer_animation;
    f32 timer;
    u8 tag_state;
    u8 fading_out;
    u8 touched;
    u8 enabled;
};
struct MechTouchUITexButton : MechTouchUIElement {
    MechTouchUITexButton(VuVec const &, float);
    void Process(float) override;
    void Render() override;
    void UpdateTexture(i16);
    ~MechTouchUITexButton() override;
    struct numtl_s *material;
    f32 *alpha_target;
    f32 alpha_from, alpha_to, alpha_elapsed, alpha_duration, alpha_delay, alpha;
    f32 *scale_target;
    f32 scale_from, scale_to, scale_elapsed, scale_duration, scale_delay, scale;

    void UpdateAlpha(f32 frame_time) {
        alpha_elapsed += frame_time;
        if (alpha_elapsed > alpha_duration + alpha_delay)
            alpha_elapsed = alpha_duration + alpha_delay;
        if (alpha_elapsed >= alpha_delay)
            *alpha_target = ((alpha_elapsed - alpha_delay) / alpha_duration) * (alpha_to - alpha_from) + alpha_from;
    }
    void UpdateScale(f32 frame_time) {
        scale_elapsed += frame_time;
        if (scale_elapsed > scale_duration + scale_delay)
            scale_elapsed = scale_duration + scale_delay;
        if (scale_elapsed >= scale_delay)
            *scale_target = ((scale_elapsed - scale_delay) / scale_duration) * (scale_to - scale_from) + scale_from;
    }
    void ProcessAlpha(f32 frame_time) {
        if (!(alpha_duration < 0.0f) && !(alpha_elapsed >= alpha_duration + alpha_delay))
            UpdateAlpha(frame_time);
    }
    void ProcessScale(f32 frame_time) {
        if (!(scale_duration < 0.0f) && !(scale_elapsed >= scale_duration + scale_delay))
            UpdateScale(frame_time);
    }
};
DECOMP_ASSERT(sizeof(MechTouchUITexButton) == 0x78, "MechTouchUITexButton size");

DECOMP_ASSERT(sizeof(NuVec2) == 0x8, "NuVec2 size");
DECOMP_ASSERT(sizeof(MechInputTouchGestureTracker) == 0x4, "MechInputTouchGestureTracker size");
DECOMP_ASSERT(sizeof(MechTouchUIElement) == 0x3c, "MechTouchUIElement size");
DECOMP_ASSERT(sizeof(MechTouchUI) == 0x84, "MechTouchUI size");
DECOMP_ASSERT(sizeof(MechTouchUIPlayerButton) == 0x164, "MechTouchUIPlayerButton size");
DECOMP_ASSERT(offsetof(MechTouchUIPlayerButton, panel_state) == 0x3c, "Player button panel state offset");
DECOMP_ASSERT(offsetof(MechTouchUIPlayerButton, selector) == 0x3c, "player button selector offset");
DECOMP_ASSERT(offsetof(MechTouchUIPlayerButton, target_ids) == 0x44, "player button target ids offset");
DECOMP_ASSERT(offsetof(MechTouchUIPlayerButton, free_play_target_ids) == 0xc4,
              "player button free-play target ids offset");
DECOMP_ASSERT(sizeof(MechTouchUICharIcon) == 0x80, "MechTouchUICharIcon size");
DECOMP_ASSERT(sizeof(MechTouchUIPartySelector) == 0x8c, "MechTouchUIPartySelector size");
DECOMP_ASSERT(offsetof(MechTouchUIPartySelector, player_button) == 0x84, "party selector player button offset");
DECOMP_ASSERT(sizeof(MechTouchUIPauseButton) == 0x44, "MechTouchUIPauseButton size");
DECOMP_ASSERT(sizeof(MechTouchUITagButton) == 0xe4, "MechTouchUITagButton size");
DECOMP_ASSERT(offsetof(MechTouchUITagButton, target_object) == 0x3c, "tag target offset");
DECOMP_ASSERT(offsetof(MechTouchUITagButton, touch_holder) == 0x48, "tag holder offset");
DECOMP_ASSERT(offsetof(MechTouchUITagButton, first_fade) == 0x4c, "tag first fade offset");
DECOMP_ASSERT(offsetof(MechTouchUITagButton, second_fade) == 0xa0, "tag second fade offset");
DECOMP_ASSERT(offsetof(MechTouchUITagButton, second_fade.value) == 0xb8, "tag fade value offset");
DECOMP_ASSERT(offsetof(MechTouchUITagButton, fading_out) == 0xe1, "tag fade flag offset");
DECOMP_ASSERT(offsetof(MechInputTouchSystem, locked_buttons) == 0xc, "MechInputTouchSystem button offset");
DECOMP_ASSERT(offsetof(MechInputTouchSystem, locked_touch_ids) == 0x34, "MechInputTouchSystem touch id offset");
DECOMP_ASSERT(sizeof(MechInputTouchSystem) == 0x5c, "MechInputTouchSystem size");
// MechSystems is a BaseThing: AddOnceOnlyThings registers it on the
// GameThingManager and ProcessThings dispatches into it every frame.
// Virtual order = vtable for MechSystems @0x66b320 (rel slots):
//   0x08 GetName, 0x18 Reset, 0x1c Process, 0x20 ProcessEvenWhenPaused,
//   0x24 ProcessOnlyWhenPaused, 0x28 Render, 0x2c Display,
//   0x34 EnterLevel(WORLDINFO), 0x38 ExitLevel(WORLDINFO)
// (RemoveDependancies/EnterLevel(ThingLevelData)/ExitLevel(ThingLevelData)/
//  Effects keep the BaseThing slots).
struct MechSystems : BaseThing {
    static u8 SkipTextScroll;
    static MechSystems *s_instance;
    static MechSystems *Get();
    virtual ~MechSystems();
    char const *GetName() override;
    void Reset(ThingResetData *) override;
    void Process(ThingProcessData *) override;
    void ProcessEvenWhenPaused(ThingProcessData *) override;
    void ProcessOnlyWhenPaused(ThingProcessData *) override;
    void Render(ThingRenderData *) override;
    void Display(ThingRenderData *) override;
    virtual void EnterLevel(WORLDINFO_s *);
    virtual void ExitLevel(WORLDINFO_s *);
    MoveToMarker *FindMoveToMarkerAtPos(VuVec const &, bool);
    void HookUpClickToPressStart();
    void Init();
    void LoadPerm();
    MechSystems();
    MoveToMarker *NewMoveToMarker(MechObjectInterface &);
    void NewRadarPulse(VuVec const &, bool);
    void NewSwipeMarker(TouchHolder &, i32, SwipeDecalRenderer::Style);
    MechTouchUITagButton *NewTagButton(GameObject_s &, TouchHolder &);
    void RenderCurrentPlayerHighlight();
    void UnhookClickToPressStart();

    struct numtl_s *location_ping_material;
    struct numtl_s *swipe_material;
    struct numtl_s *tag_hold_background_material;
    struct numtl_s *radar_pulse_material;
    union {
        MechInputTouchGestureBasedController *gesture_controller;
        MechInputTouchMainController *active_main_controller;
    };
    MechInputTouchMenuController *menu_controller;
    MechInputTouchSystem input_touch_system;
    MechInputTouchGestureTrackingSystem gesture_tracking_system;
    // Placement-constructed polymorphic objects need their actual native size
    // and alignment, not the smaller Android byte counts. GCC 4.7 lacks alignas.
    u8 ui_storage[sizeof(MechTouchUI)] __attribute__((aligned(__alignof__(MechTouchUI))));
    u8 player_button_storage[sizeof(MechTouchUIPlayerButton)]
        __attribute__((aligned(__alignof__(MechTouchUIPlayerButton))));
    u8 pause_button_storage[sizeof(MechTouchUIPauseButton)]
        __attribute__((aligned(__alignof__(MechTouchUIPauseButton))));
    // Constructed after the UI controls, as in the original MechSystems ctor.
    u8 click_to_press_start_tracker_storage[sizeof(ClickToPressStartGestureTracker)]
        __attribute__((aligned(__alignof__(ClickToPressStartGestureTracker))));
    MoveToMarker *move_to_markers[32];
    SwipeDecalRenderer *swipe_markers[4];
    MechTouchUITagButton *level_ui_elements[3];
    HudRadarPulse *radar_pulses[4];
    u8 initialized;
    u8 field_0x2939[3];

    MechTouchUI &TouchUI() {
        return *reinterpret_cast<MechTouchUI *>(ui_storage);
    }
    MechTouchUIPlayerButton &PlayerButton() {
        return *reinterpret_cast<MechTouchUIPlayerButton *>(player_button_storage);
    }
    MechTouchUIPauseButton &PauseButton() {
        return *reinterpret_cast<MechTouchUIPauseButton *>(pause_button_storage);
    }
    ClickToPressStartGestureTracker &ClickToPressStartTracker() {
        return *reinterpret_cast<ClickToPressStartGestureTracker *>(click_to_press_start_tracker_storage);
    }
};
DECOMP_ASSERT(sizeof(ClickToPressStartGestureTracker) == sizeof(u32), "click-to-start tracker size");
DECOMP_ASSERT(offsetof(MechSystems, click_to_press_start_tracker_storage) == 0x2888, "click-to-start tracker offset");
DECOMP_ASSERT(offsetof(MechSystems, gesture_tracking_system) == 0x84, "MechSystems gesture tracking system offset");
DECOMP_ASSERT(offsetof(MechSystems, gesture_controller) == 0x20, "MechSystems gesture controller offset");
DECOMP_ASSERT(offsetof(MechSystems, move_to_markers) == 0x288c, "MechSystems move markers offset");
DECOMP_ASSERT(offsetof(MechSystems, swipe_markers) == 0x290c, "MechSystems swipe marker slots offset");
DECOMP_ASSERT(offsetof(MechSystems, level_ui_elements) == 0x291c, "MechSystems level UI elements offset");
DECOMP_ASSERT(offsetof(MechSystems, radar_pulses) == 0x2928, "MechSystems radar pulse slots offset");
DECOMP_ASSERT(offsetof(MechSystems, initialized) == 0x2938, "MechSystems initialized offset");
DECOMP_ASSERT(sizeof(MechSystems) == 0x293c, "MechSystems size");
DECOMP_ASSERT(offsetof(MoveToMarker, scale.value) == 0x98, "Move marker cleanup scale offset");
DECOMP_ASSERT(offsetof(MechTouchUITagButton, first_fade.value) == 0x64, "Tag cleanup fade offset");

#endif // MECHINPUTTOUCH_TYPES_H
