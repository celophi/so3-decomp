#include "overlays/3253-00/interface/battle_kernel.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/magic_manager.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/interface/battle_end.h"
#include "overlays/3253-00/interface/bonus_announcement.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/interface/screen_mask.h"
#include "overlays/3253-00/system/battle_app.h"
#include "overlays/3253-00/system/packet_helpers.h"
#include "overlays/3253-00/system/screen_pass.h"
#include "overlays/3253-00/system/select_target.h"
#include "overlays/3253-00/system/versus_result.h"
#include "overlays/3253-00/system/versus_timer.h"

class BattleActor;

class BattlePlayerActor;

struct Battle21D990Object
{
    u8 unk00[0xBE];
    s8 unkbe;
};
struct Battle21CF80Object;
class Battle21CF80Object2;
struct Battle21CF80Object3;
class Battle21CF80Object4;
struct Battle21D990Object;
class Battle21F1B0Object10;
class Battle21F1B0Object11;
struct Battle21F1B0Object12;
struct Battle21F1B0Object13;
struct Battle21F1B0Object4;
struct Battle21F1B0Object5;
struct Battle21F1B0Object6;
class Battle21F1B0Object7;
class Battle21F1B0Object8;
class Battle21F1B0Object9;
struct Battle21F460Object10;
struct Battle21F460Object11;
struct Battle21F460Object12;
struct Battle21F460Object2;
struct Battle21FBA0Object12;
class Battle21FBA0Object5;
struct Battle21FBA0Object6;
struct Battle21FBA0Object7;
class Battle21FBA0Object8;
struct Battle242570Object5;
struct Battle244290Object2;
struct Battle2492C0Object6;
struct Battle24FE90Object;
struct Battle264E00Object;
struct Battle273110Object4;
struct Battle273110Object5;
struct Battle273450Object;
struct Battle274900Object2;
class Battle2A0720Object4;
struct BattleObjectB84;

void func_0024AD90(void* effects);

void func_0036AEB0(BattleMagicScript* script);

extern u8 D_158980[];
extern const char D_3E0B00[];
extern const char D_3E0B10[];
extern const char D_3E0B30[];
extern const char D_3E0B50[];
extern ItemCreationAllocationRecord* D_1B6578;
extern u8 D_3DD070[];

void func_00121F00(s32 value0, void* object1);

void func_004F6F40(void* object0, u8 value1, u8 value2, u8 value3, u8 value4);

s32 func_00408720(s32 value0);

float func_004E7600(void* object0, void* object1);

/** Pack a corner given in fixed-point units. */

/** Mix one channel of two packed colors, eighteen steps apart. */

/**
 * @brief Return the active pressed buttons of a pad.
 * @param pads Pads.
 * @param index Pad index.
 * @return Button bits.
 */
static inline s32 pressed_buttons(const BattlePads* pads, const s32& index)
{
    return pads->pads[index].pressed & pads->pads[index].button_mask;
}

/**
 * @brief Return the active held buttons of a pad.
 * @param pads Pads.
 * @param index Pad index.
 * @return Button bits.
 */
static inline s32 held_buttons(s32 index, const BattlePads* pads)
{
    return pads->pads[index].held & pads->pads[index].button_mask;
}

s32 func_00100E70(u32 size, s32 line, const char* file);

/** Camera values the kernel sets. */
struct BattleKernelCamera
{
    u8 unk00[0x148];
    BattleActor* followed_actor;
    u8 unk14c[0x30];
    float mode_time_left;
    u8 unk180[0x14];
    float unk194;
    float unk198;
    float unk19c;
    u8 unk1a0[0x66];
    s8 closeup_side;
};

/** Marker over the player's target. */
struct BattleKernelMarker
{
    u8 unk00[0xE0];
    s8 cursor_step;
    s8 gauge_step;
    u8 unke2[0x2];
    BattleActor* actor;
    BattleActor* target;
};

struct BattleKernelArrows
{
    u8 unk00[0x118];
    s8 unk118;
};

/** All of the battle kernel, which runs the phases of a battle and reads the player's buttons. */
struct BattleKernelFields
{
    u8 unk00[0x14];
    s32 right_x;
    s32 right_y;
    s32 left_x;
    s32 left_y;
    u8 unk24[0xC];
    FieldVec4A unk30;
    BattleCharacterManager* characters;
    BattleKernelCamera* camera;
    u8 unk48[0x4];
    BattleTargetSelector* selector;
    BattleKernelMarker* target_marker;
    BattleKernelMarker* member_marker;
    BattleKernelArrows* arrows;
    BattleActor* target;
    BattleActor* item_target;
    BattleActor* escape_view_actor;
    u8 unk68[0x4];
    s32 held_buttons;
    s32 pressed_buttons;
    float idle_time;
    float attack_hold_times[2];
    s32 unk80;
    float target_range;
    float escape_view_time;
    s32 target_side;
    s32 phase;
    s32 step;
    s32 selection_step;
    s32 unk9c;
    s32 escape_view_step;
    s32 gauge_value;
    s32 selection_kind;
    s32 selectable_targets;
    u16 attack_buttons[2];
    u16 menu_buttons;
    u16 target_buttons;
    u16 previous_member_buttons;
    u16 next_member_buttons;
    u16 unkbc;
    u16 unkbe;
    u8 can_switch_member : 1;
    u8 is_selecting_item_target : 1;
    u8 is_item_target_chosen : 1;
    u8 can_open_menu : 1;
    u8 is_strategy_page_open : 1;
    u8 is_interface_closed : 1;
    u8 has_moved : 1;
    u8 uses_stick : 1;
    u8 waits_for_release : 1;
    u8 has_attacked : 1;
    u8 unkc1_2_7 : 6;
    u8 is_attack_handled[2];
    s32 shutdown_time;
    u8 has_shutdown_timed_out;
    u8 are_buffers_allocated;
};

/** @brief Destroy the kernel. */
FieldGlowBurst::~FieldGlowBurst()
{
}

/**
 * @brief Report the list kind of the kernel.
 * @return Two.
 */
s32 FieldGlowBurst::get_default_list_kind()
{
    return 2;
}

/**
 * @brief Forget how long the attack buttons were held, and ignore them until they are released.
 * @param self Battle kernel.
 */
static inline void ignore_held_attacks(BattleKernelFields* self)
{
    for (s32 i = 0; i < 2; i++)
    {
        self->attack_hold_times[i] = 0;
        self->is_attack_handled[i] = 0;
    }

    self->waits_for_release = 1;
}

/**
 * @brief Forget how long the attack buttons were held, and ignore them until they are released.
 * @param kernel Battle kernel.
 */
void reset_attack_input(Battle21CBF0Object2* kernel)
{
    ignore_held_attacks((BattleKernelFields*)kernel);
}

/** @brief Tell the trophies that the player did something. */
static inline void note_player_input()
{
    BattleTrophies* trophies = g_battle->status->trophies;

    if (trophies->is_disabled == 0)
    {
        trophies->unk16 = 1;
    }
}

s32 select_slot_ability(void* object0, u8 value1, s32 value2, s32 value3);

void press_player_buttons(void* object0, u8 value1);

/**
 * @brief Turn the player's light and heavy attack buttons into short and long presses and hand them to the actor. A
 *        button held for less than 11 frames counts as short when it is released.
 * @param self Battle kernel.
 * @param actor Actor the player controls.
 */
void handle_attack_buttons(BattleKernelFields* self, BattlePlayerActor* actor)
{
    if (self->held_buttons & (self->attack_buttons[0] | self->attack_buttons[1]))
    {
        note_player_input();
    }

    if (self->waits_for_release && (self->held_buttons & (self->attack_buttons[0] | self->attack_buttons[1])))
    {
        return;
    }

    self->waits_for_release = 0;
    self->has_attacked = 0;

    for (s32 i = 0; i < 2; i++)
    {
        s32 buttons;
        u8 flags = 0;

        if (i == 0)
        {
            buttons = self->attack_buttons[0];
        }
        else
        {
            buttons = self->attack_buttons[1];
        }

        float held = self->attack_hold_times[i];

        if (self->held_buttons & buttons)
        {
            held += g_battle->frame_step;

            if (i == 0)
            {
                flags |= 0x14;
            }
            else
            {
                flags |= 0x28;
            }

            if (select_slot_ability(actor, flags, (s32)self->target, 0) == 3 && (self->pressed_buttons & buttons))
            {
                if (i == 0)
                {
                    self->is_attack_handled[i] = 1;
                    held = 0.0f;
                    flags |= 1;
                }
                else
                {
                    self->is_attack_handled[i] = 1;
                    held = 0.0f;
                    flags |= 2;
                }
            }

            if (held < 11.0f)
            {
                if (i == 0)
                {
                    flags &= ~4;
                }
                else
                {
                    flags &= ~8;
                }
            }
        }
        else
        {
            if (!(held < 1.0f) && held <= 11.0f && (self->is_attack_handled[i] == 0 || (self->pressed_buttons & buttons)))
            {
                if (i == 0)
                {
                    flags |= 1;
                }
                else
                {
                    flags |= 2;
                }
            }

            self->is_attack_handled[i] = 0;
            held = 0.0f;
        }

        BattleData_18_108* tutorial = g_battle->app->tutorial;

        if (tutorial != 0)
        {
            u32 blocked = tutorial->unk18;

            if (blocked & 2)
            {
                flags &= ~1;
            }

            if (blocked & 4)
            {
                flags &= ~2;
            }

            if (blocked & 8)
            {
                flags &= ~0xC;
            }
        }

        self->attack_hold_times[i] = held;

        if (flags)
        {
            BattleData_18_108* prompt = g_battle->app->tutorial;

            if (prompt != 0 && prompt->unk16 == 9 && (flags & 3))
            {
                prompt->unk16 = 0;
            }

            actor->selected_target = self->target;
            press_player_buttons(actor, flags);
            self->has_attacked = 1;
            return;
        }
    }
}

struct Battle21CF80Object3
{
    FieldVec4A unk00;
};

class Battle21CF80Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88(s32 value0, void* value1);

    u8 unk04[0x8C];
    u8 unk90[1];
};

struct Battle21CF80Object
{
    u8 unk00[0x44];
    Battle21CF80Object4* unk54;
};

class Battle21CF80Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C(void* value0);
};

/**
 * @brief Start a dodge when the stick points backwards or sideways from the way the actor faces.
 * @param self Battle kernel.
 * @param actor Actor to move.
 * @param stick Direction of the stick, relative to the camera.
 * @return One when a dodge was started, else zero.
 */
s32 try_dodge(Battle21CF80Object* self, Battle21CF80Object2* actor, Battle21CF80Object3* stick)
{
    FieldVec4A facing;
    FieldVec4A direction;
    bool can_dodge;
    s32 motion;
    direction = stick->unk00;
    func_004E7600(actor->unk90, &facing);
    self->unk54->func_slot1C(&direction);
    float turn = atan2f(direction.z, direction.x) - atan2f(facing.z, facing.x);

    if (!(turn < 3.1415927f))
    {
        turn -= 6.2831855f;
    }
    else if (turn <= -3.1415927f)
    {
        turn += 6.2831855f;
    }

    float angle = ee_abs(turn);
    can_dodge = 0;

    if (!(angle <= 2.3561945f))
    {
        can_dodge = 1;
        motion = 0xC;
    }
    else
    {

        if (!(turn < 1.134464f) && turn <= 2.3561945f)
        {
            can_dodge = 1;
            motion = 0xD;
        }
        else if (turn <= -1.1170107f && !(turn < -2.3561945f))
        {
            can_dodge = 1;
            motion = 0xE;
        }
    }

    if (can_dodge)
    {
        func_004EA000(&direction);
        direction.x *= 22.0f;
        direction.y = -7.5f;
        direction.z *= 22.0f;
        actor->func_slot88(motion, &direction);
        return 1;
    }

    return 0;
}

/**
 * @brief Answer a dodge without doing anything, for actors that can't dodge.
 * @return Always zero.
 */
s32 BattleActor::start_dodge(s32, void*)
{
    return 0;
}

/**
 * @brief Clear a direction.
 * @param direction Direction to clear.
 */
static inline void reset_direction(FieldVec4A* direction)
{
    clear_vector((LibVector4*)direction);
    direction->w = 1.0f;
}

/**
 * @brief Move the controlled actor by the stick or the direction buttons, and start a dodge when the player asks for
 *        one.
 * @param self Battle kernel.
 */
void handle_movement_input(BattleKernelFields* self)
{
    BattleActor* actor = self->characters->actors[g_battle->status->controlled_member];
    u8 state = actor->state;

    if ((state == 0 || state == 4) && (actor->is_blocked != 0 || actor->is_on_ground != 0 || does_motion_set_height(&actor->part_set)))
    {
        if (!(character_status_flags(actor->record) & 0x10))
        {
            FieldVec4A direction;
            bool uses_stick;
            BattleState* battle = g_battle;
            float strength = 0.0f;
            reset_direction(&direction);
            BattleData_18_108* tutorial = battle->app->tutorial;

            if (tutorial == 0 || !(tutorial->unk18 & 1))
            {
                s32 stick_x = self->left_x;
                s32 stick_y = self->left_y;

                if (abs(stick_x) > 8 || abs(stick_y) > 8)
                {
                    direction.x = stick_x / 80.0f;
                    direction.z = -stick_y / 80.0f;
                    float size_x = ee_abs(direction.x);
                    float size_z = ee_abs(direction.z);

                    if (!(size_x <= size_z))
                    {
                        if (!(size_x <= 0.5f))
                        {
                            float scale = 1.0f / size_x;
                            direction.x *= scale;
                            direction.z *= scale;
                            size_x = ee_abs(direction.x);
                            size_z = ee_abs(direction.z);
                        }
                    }
                    else if (!(size_z <= 0.5f))
                    {
                        float scale = 1.0f / size_z;
                        direction.x *= scale;
                        direction.z *= scale;
                        size_x = ee_abs(direction.x);
                        size_z = ee_abs(direction.z);
                    }

                    strength = ee_max(size_x, size_z);

                    if (strength < 0.5f)
                    {
                        reset_direction(&direction);
                    }
                    else
                    {
                        self->has_moved = 1;
                    }

                    uses_stick = true;
                    self->uses_stick = 1;
                }
                else
                {
                    if (self->held_buttons & 0x80)
                    {
                        direction.x = -1.0f;
                    }

                    if (self->held_buttons & 0x20)
                    {
                        direction.x = 1.0f;
                    }

                    if (self->held_buttons & 0x10)
                    {
                        direction.z = 1.0f;
                    }

                    if (self->held_buttons & 0x40)
                    {
                        direction.z = -1.0f;
                    }

                    if (self->held_buttons & 0xF0)
                    {
                        self->has_moved = 1;
                        strength = 1.0f;
                    }

                    uses_stick = false;
                    self->uses_stick = 0;
                }

                if (direction.x != 0.0f || direction.z != 0.0f)
                {
                    if (tutorial != 0 && tutorial->unk16 == 1)
                    {
                        tutorial->unk16 = 0;
                    }

                    note_player_input();
                }
            }

            s32 dodges_with_buttons = (u8)g_battle->settings->unk23_bits.bit5;

            if (state == 0 && ((dodges_with_buttons == 0 && (self->held_buttons & 0x100) && (self->pressed_buttons & 0xF0)) ||
                               (dodges_with_buttons != 0 && !uses_stick && self->has_moved)))
            {
                if ((tutorial == 0 || !(tutorial->unk18 & 0x80)) &&
                    try_dodge((Battle21CF80Object*)self, (Battle21CF80Object2*)actor, (Battle21CF80Object3*)&direction))
                {
                    if (tutorial != 0 && tutorial->unk16 == 2)
                    {
                        tutorial->unk16 = 0;
                    }

                    note_player_input();
                }
            }
            else if (strength <= 0.5f)
            {
                if (state == 4)
                {
                    actor->path_movement = direction;
                    battle_actor_set_state((Battle2A0720Object4*)actor, 0);
                }
            }
            else if (state == 0)
            {
                actor->path_movement = direction;
                battle_actor_set_state((Battle2A0720Object4*)actor, 4);
            }
            else
            {
                actor->path_movement = direction;
            }
        }
    }
}

/**
 * @brief Check whether the battle is decided, and store its outcome.
 * @param self Battle kernel.
 * @return Whether the battle is over.
 */
bool battle_check_outcome(BattleKernelFields* self)
{
    BattleCharacterManager* characters = self->characters;
    bool is_decided = false;
    s32 party_count = 0;
    s32 enemy_count = 0;
    s32 escaped_count = 0;

    for (s32 i = 0; i < 11; i++)
    {
        BattleActor* actor = characters->actors[i];

        if (actor != 0 && !battle_actor_is_down(actor))
        {
            s32 is_out = is_out_of_battle((const BattleObjectB84*)actor) & 0xFF;

            if (actor->is_enemy == 0)
            {
                party_count++;

                if (is_out != 0)
                {
                    escaped_count++;
                }
            }
            else
            {
                enemy_count++;
            }
        }
    }

    if (enemy_count <= 0)
    {
        is_decided = true;
        g_battle->status->unk07_bits.outcome = 0;
    }

    if (g_battle->status->unk07_bits.is_escaping != 0 && escaped_count == party_count)
    {
        is_decided = true;
        g_battle->status->unk07_bits.outcome = 2;
    }

    if (party_count <= 0)
    {
        is_decided = true;
        g_battle->status->unk07_bits.outcome = 1;
    }

    if (g_battle->unk2c_bits.is_tutorial != 0 && g_battle->unk2c_bits.is_tutorial_finished != 0)
    {
        is_decided = true;
        g_battle->status->unk07_bits.outcome = 3;
    }

    if (is_decided)
    {
        g_battle->status->requested_pause_flags &= ~0x10;
    }

    return is_decided;
}

#pragma inline_depth(4)

void start_target_selection(void* object0, s32 value1, s32 value2, s32 value3, u8 value4, float value5);

/**
 * @brief Run the target selector and take over the target when it closes.
 * @param self Battle kernel.
 * @return -1 while the selection runs, 0 when it was canceled, 3 when the menu was opened instead, otherwise the
 *         button that chose the target.
 * TODO: My guess is that the third argument of the selector's start marks the sides that are lit up.
 */
s32 update_target_selection(BattleKernelFields* self)
{
    switch (self->selection_step)
    {
    case 0:
        s32 sides;
        s32 marked_sides;
        u8 has_one_target;
        float range = self->target_range;
        s32 kind = self->selection_kind;

        switch (kind)
        {
        case 3:
            sides = 7;
            has_one_target = 1;
            marked_sides = 7;
            break;
        case 0:
            sides = 6;
            has_one_target = 1;
            marked_sides = 6;
            break;
        case 1:
            sides = self->selectable_targets;
            has_one_target = 1;
            marked_sides = sides;
            break;
        case 2:
            sides = self->selectable_targets;
            marked_sides = 0;
            has_one_target = 0;
            break;
        }

        start_target_selection(self->selector, kind, sides, marked_sides, has_one_target, range);
        BattleTargetSelector* selector = self->selector;
        selector->is_active = 1;
        ((Battle21D990Object*)selector)->unkbe = 1;
        set_camera_mode((Battle2492C0Object6*)self->camera, 2, 1);

        if (self->selection_kind == 0)
        {
            self->target_side = 0;
        }
        else if (self->selectable_targets & 0x10)
        {
            self->target_side = 0;
        }
        else if ((self->selectable_targets & 3) == 3)
        {
            self->target_side = 0;
        }
        else if (self->selectable_targets & 1)
        {
            self->target_side = 1;
        }
        else
        {
            self->target_side = 2;
        }

        self->camera->closeup_side = self->target_side;
        self->selection_step++;
        break;
    case 1:
        if (self->held_buttons & self->target_buttons)
        {
            self->camera->closeup_side = 0;
        }
        else if (self->selection_kind != 3)
        {
            self->camera->closeup_side = self->target_side;
        }

        if (self->selection_kind == 0)
        {
            set_player_target(self, (BattleActor*)self->selector->selectable_targets[self->selector->selected_index], 0);
        }

        if (self->can_open_menu && try_open_menu(self) == 1)
        {
            BattleTargetSelector* closed_selector = self->selector;
            closed_selector->result = 3;
            finish_target_selection(closed_selector);
        }

        BattleTargetSelector* open_selector = self->selector;

        if (is_equal((u8)open_selector->is_active, 0))
        {
            s32 result = open_selector->result;

            if (result != 3 && self->selection_kind != 3)
            {
                if (self->selection_kind == 2 && result == 1)
                {
                    set_item_targets((Battle274900Object2*)self->characters->actors[g_battle->status->controlled_member], open_selector->chosen_count,
                                     (const s32*)&open_selector->chosen_targets);
                }
                else
                {
                    self->item_target = (BattleActor*)open_selector->selectable_targets[open_selector->selected_index];
                }
            }

            self->selection_step = 0;
            return result;
        }

        break;
    }

    return -1;
}

/**
 * @brief Change the player's target and point the target marker at it.
 * @param self Battle kernel.
 * @param new_target New target; the nearest enemy is taken when it is null or not an enemy.
 * @param forced Nonzero to update the marker even when the target stays the same.
 */
void set_player_target(BattleKernelFields* self, BattleActor* new_target, s32 forced)
{
    if (g_battle->status->phase == 4)
    {
        BattleActor* actor = self->characters->actors[g_battle->status->controlled_member];

        // TODO: My guess is that the test for null was in a helper taking a pointer to the target; the order of the loads only comes out right this way.
        if (*(const BattleActor**)&new_target == 0 || new_target->is_enemy == 0)
        {
            find_nearest_actor(self->characters, (Battle273110Object4*)actor, (Battle273110Object5*)&new_target, 2);
        }

        if (new_target != 0 && (self->target == 0 || battle_actor_is_down(self->target) || new_target != self->target || forced != 0))
        {
            self->target = new_target;

            if (self->selection_kind != 0)
            {
                resident_sound_play(g_sound, 10, 0, 0, 0x7F, 0x40, 0);
            }

            BattleKernelMarker* marker = self->target_marker;
            BattleActor* target = new_target;

            if (actor != 0 && target != 0)
            {
                marker->cursor_step = 1;
                marker->gauge_step = 1;
                marker->actor = actor;
                marker->target = target;
            }
        }
    }
}

struct Battle21DE40Range
{
    float limit;
    float unk04;
    float unk08;
};

extern Battle21DE40Range D_3DD110[];

/**
 * @brief Read the status of a battle.
 * @param battle Battle.
 * @return Status.
 */
static inline const BattleStatus* status_of(const BattleState* battle)
{
    return battle->status;
}

/**
 * @brief Read the party index of a character.
 * @param member Character.
 * @return Party index.
 */
static inline u8 index_of(const BattleActor* member)
{
    return member->battle_slot;
}

/**
 * @brief Let the camera follow a character when it is the controlled one, or while the party escapes any that is
 *        still in the battle.
 * @param camera Camera.
 * @param member Character to follow.
 */
static inline void follow_actor(BattleKernelCamera* camera, BattleActor* member)
{
    bool is_followed = false;

    if (status_of(g_battle)->controlled_member == index_of(member))
    {
        is_followed = true;
    }
    else if (g_battle->status->unk07_bits.is_escaping != 0 && !battle_actor_is_down(member) && !is_out_of_battle((const BattleObjectB84*)member))
    {
        is_followed = true;
    }

    if (is_followed)
    {
        camera->followed_actor = member;
    }
}

/**
 * @brief Let the player take over the previous or next party member, and move the marker, the camera and the target
 *        along.
 * @param self Battle kernel.
 */
void handle_member_switch(BattleKernelFields* self)
{
    if (g_battle->status->unk07_bits.is_escaping != 0)
    {
        return;
    }

    BattleData_18_108* tutorial = g_battle->app->tutorial;

    if (tutorial != 0 && (tutorial->unk18 & 0x40))
    {
        return;
    }

    s32 next = g_battle->status->controlled_member;
    s32 previous = next;

    if (self->pressed_buttons & self->previous_member_buttons)
    {
        next--;

        if (next < 0)
        {
            next = self->characters->party_count - 1;
        }

        if (tutorial != 0 && tutorial->unk16 == 3)
        {
            tutorial->unk16 = 0;
        }
    }

    if (self->pressed_buttons & self->next_member_buttons)
    {
        next++;

        if (next > self->characters->party_count - 1)
        {
            next = 0;
        }

        if (tutorial != 0 && tutorial->unk16 == 3)
        {
            tutorial->unk16 = 0;
        }
    }

    if (previous != next)
    {
        BattleActor* old_member = self->characters->actors[previous];

        if (old_member->state == 4)
        {
            battle_actor_set_state((Battle2A0720Object4*)old_member, 0);
        }

        g_battle->status->controlled_member = next;
        self->idle_time = 0;
        const BattleCharacterManager* characters = self->characters;
        BattleActor* member = characters->actors[next];
        BattleKernelMarker* marker = self->member_marker;
        marker->cursor_step = 1;
        marker->gauge_step = 0;
        marker->target = member;
        func_00112FE0(D_1B6624, 0, 0, 0, 0x7F, 0x40, 0);
        follow_actor(self->camera, member);

        if (self->step != 1)
        {
            set_camera_mode((Battle2492C0Object6*)self->camera, 0, 1);
            BattleKernelCamera* camera = self->camera;
            camera->unk194 = 1.0f;
            camera->unk198 = 0.0f;
            camera->unk19c = 0.0f;
            self->idle_time = 0;
        }
        else
        {
            float first;
            float second;
            FieldVec4A offset = old_member->position;
            FieldVec4A position = member->position;
            offset.x -= position.x;
            offset.y -= position.y;
            offset.z -= position.z;
            float distance = vector_length(&offset);
            s32 i = 0;

            while (i < 4)
            {
                if (!(distance <= D_3DD110[i].limit))
                {
                    first = D_3DD110[i].unk04;
                    second = D_3DD110[i].unk08;
                    break;
                }

                i++;
            }

            set_camera_mode((Battle2492C0Object6*)self->camera, 7, 1);
            BattleKernelCamera* camera = self->camera;
            camera->unk194 = 1.0f;
            camera->unk198 = first;
            camera->unk19c = second;
        }

        if (old_member->target != 0 && old_member->target->is_enemy == 0)
        {
            u8 old_state = old_member->state;

            if (old_state == 0 || old_state == 8 || old_state == 0x10 || old_state == 4)
            {
                BattleActor* nearest;
                find_nearest_actor(self->characters, (Battle273110Object4*)old_member, (Battle273110Object5*)&nearest, 2);
                old_member->target = nearest;
            }
        }

        if (member->target == 0)
        {
            set_player_target(self, 0, 1);
        }
        else
        {
            set_player_target(self, member->target, 1);
        }

        for (s32 i = 0; i < 2; i++)
        {
            self->attack_hold_times[i] = 0;
            self->is_attack_handled[i] = 0;
        }

        self->waits_for_release = 1;
    }
}

struct Battle21E2C0ObjectBitsf4
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21E2C0Object
{
    u8 unk00[0x84];
    float unkb0;
    u8 unkb4[0x20];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x10];
    union
    {
        u8 unkf4;
        Battle21E2C0ObjectBitsf4 unkf4_bits;
    };
};

struct Battle21E2C0Object3
{
    u8 unk00[0x10];
};

struct Battle21E2C0Object2
{
    s16 unk00;
    s16 unk02;
};

/**
 * @brief Find the record of an item.
 * @param records Item records.
 * @param number Item number, 1 to 3000.
 * @return Record, or 0 when the number is out of range.
 */
static inline Battle21E2C0Object3* find_record(Battle21E2C0Object3* records, s32 number)
{
    bool valid = false;

    if (number > 0 && number <= 3000)
    {
        valid = true;
    }

    if (!valid)
    {
        return 0;
    }

    return &records[number - 1];
}

/**
 * @brief Start choosing the target of an item. The factors of the item decide which sides can be chosen and how far
 *        it reaches.
 * @param self Battle kernel.
 * @param item_number Number of the item, 1 to 3000.
 */
void start_item_target_selection(Battle21E2C0Object* self, s16 item_number)
{
    Battle21E2C0Object3* record = find_record((Battle21E2C0Object3*)D_1B6578, item_number);
    s32 selectable = 0;
    float range = 100.0f;

    for (s32 i = 0; i < 8; i++)
    {
        s32 factor = lib_allocation_factor((ItemCreationAllocationRecord*)record, i) & 0xFFFF;

        if (factor != 0)
        {
            selectable |= func_00408720(factor);

            for (u32 j = 0; j < 40; j++)
            {
                if (factor == ((Battle21E2C0Object2*)D_3DD070)[j].unk00)
                {
                    float factor_range = ((Battle21E2C0Object2*)D_3DD070)[j].unk02;

                    if (range < factor_range)
                    {
                        range = factor_range;
                    }
                }
            }
        }
    }

    if (selectable == 0)
    {
        selectable = 6;
    }

    self->unkf4_bits.bit1 = 1;
    self->unkdc = 2;
    self->unke0 = selectable;
    self->unkb0 = range;
}

/**
 * @brief Open the battle menu when its buttons are pressed and nothing forbids it.
 * @param self Battle kernel.
 * @return Whether the menu was opened.
 */
u8 try_open_menu(BattleKernelFields* self)
{
    if (self->has_attacked)
    {
        return 0;
    }

    s32 menu_buttons = self->menu_buttons;

    if (menu_buttons != (menu_buttons & self->pressed_buttons))
    {
        return 0;
    }

    BattleStatus* status = g_battle->status;
    BattleMenuControl* menu = g_battle->app->menu;

    if (status->unk07_bits.is_escaping != 0 || menu->step != 0 || g_battle->unk2c_bits.is_menu_blocked != 0)
    {
        return 0;
    }

    BattleTrophies* trophies = status->trophies;

    if (trophies->is_disabled == 0)
    {
        trophies->unk16 = 1;
    }

    BattleData_18_108* tutorial = g_battle->get_unk18()->tutorial;

    if (tutorial != 0 && (tutorial->unk18 & 0x10))
    {
        return 0;
    }

    BattleStatus* requested = g_battle->status;
    requested->requested_pause_flags |= 2;
    BattleStatus* current = g_battle->status;
    current->pause_flags |= 2;
    menu->step = 1;
    set_camera_mode((Battle2492C0Object6*)self->camera, 7, 1);
    self->idle_time = 0;
    self->step = 1;
    ignore_held_attacks(self);
    self->can_open_menu = 0;
    return 1;
}

struct Battle21E710Object5
{
    u8 unk00[0x38];
    u8 unk38;
    u8 unk39;
};

/**
 * @brief Read the ticks since the last frame.
 * @param battle Battle data.
 * @return Ticks.
 */
static inline float ticks_of(const BattleState* battle)
{
    return battle->frame_ticks;
}

/**
 * @brief Advance a timer and start it over at its limit.
 * @param timer Timer to advance.
 * @param limit Limit in ticks.
 * @param ticks Ticks to add.
 */
static inline void advance_timer(float& timer, float limit, float ticks)
{
    float value = timer;

    if (!(value < limit))
    {
        value = 0.0f;
    }

    value += ticks;
    timer = value;
}

/**
 * @brief Run one frame of the fight for the player: loss timers, member switch, movement, attacks, target selection,
 *        camera and menu.
 * @param self Battle kernel.
 */
void update_battle_control(BattleKernelFields* self)
{
    if (g_battle->status->pause_flags & 0x21)
    {
        return;
    }

    func_0036AEB0(g_battle->app->item_effects);
    self->has_moved = 0;

    if (status_of(g_battle)->pause_flags == 0)
    {
        float ticks = ticks_of(g_battle);

        if (status_of(g_battle)->party_effects & 0x100)
        {
            advance_timer(g_battle->status->hp_loss_timer, 30.0f, ticks);
        }
        else
        {
            g_battle->status->hp_loss_timer = 0;
        }

        advance_timer(g_battle->status->mp_loss_timer, 30.0f, ticks);
        advance_timer(g_battle->status->mp_recovery_timer, 300.0f, ticks);
    }

    switch (self->step)
    {
    case 0:
    {
        handle_movement_input(self);
        handle_member_switch(self);
        BattlePlayerActor* member = (BattlePlayerActor*)self->characters->actors[g_battle->status->controlled_member];
        handle_attack_buttons(self, member);
        u8 state = member->state;

        if (state == 0 || state == 4 || state == 8 || state == 0x10)
        {
            if (self->has_moved && state != 8 && state != 0x10)
            {
                set_camera_mode((Battle2492C0Object6*)self->camera, 0, 1);
                BattleKernelCamera* camera = self->camera;
                camera->unk194 = 1.0f;
                camera->unk198 = 0;
                camera->unk19c = 0;
                self->idle_time = 0;
            }
            else
            {
                self->idle_time += g_battle->frame_step;
                s32 limit = member->previous_state == 4 ? 70 : 95;

                if (!(self->idle_time <= limit) && self->camera->mode_time_left <= 0.0f)
                {
                    if (g_battle->app->tutorial == 0 || g_battle->app->tutorial->unk1d == 0)
                    {
                        set_camera_mode((Battle2492C0Object6*)self->camera, 1, 0);
                        self->idle_time = 95.0f;
                    }
                }
            }

            if (state == 0 || state == 4)
            {
                if (!(g_battle->settings->unk23_bits.bit2 & 0xFF) || self->target == 0 || battle_actor_is_down(self->target))
                {
                    set_player_target(self, 0, 0);
                }

                if ((member->state == 0 || member->state == 4) && !battle_actor_is_down(member) && !is_out_of_battle((const BattleObjectB84*)member) &&
                    !(member->disable_flags & 0x1F) && !(character_flags(member->record) & 0x36) &&
                    (g_battle->app->tutorial == 0 || !(g_battle->app->tutorial->unk18 & 0x200)) && (g_battle->settings->unk23_bits.bit2 & 0xFF) &&
                    (self->pressed_buttons & self->target_buttons))
                {
                    battle_actor_set_state((Battle2A0720Object4*)self->characters->actors[g_battle->status->controlled_member], 0);
                    self->selection_kind = 0;
                    self->target_range = 0;
                    self->step = 2;
                    func_00112FE0(D_1B6624, 1, 0, 0, 0x7F, 0x40, 0);
                    ignore_held_attacks(self);
                    break;
                }
            }
        }
        else
        {
            self->idle_time = 0;
        }

        if (g_battle->status->unk07_bits.is_escaping != 0)
        {
            if (self->escape_view_step == 0)
            {
                set_camera_mode((Battle2492C0Object6*)self->camera, 0xB, 1);
                self->escape_view_time = 35.0f;
                self->escape_view_actor = self->characters->actors[g_battle->status->controlled_member];
                self->escape_view_step++;
            }
            else
            {
                self->escape_view_time -= g_battle->frame_step;

                if (self->escape_view_time <= 0.0f && is_out_of_battle((const BattleObjectB84*)self->escape_view_actor))
                {
                    for (s32 i = 0; i < 11; i++)
                    {
                        BattleActor* other = self->characters->actors[i];

                        if (other != 0 && !battle_actor_is_down(other) && !is_out_of_battle((const BattleObjectB84*)other) &&
                            !(character_flags(other->record) & 4) && other->is_enemy == 0 && self->escape_view_actor != other)
                        {
                            self->escape_view_actor = other;
                            self->escape_view_time = 15.0f;
                        }
                    }

                    follow_actor(self->camera, self->escape_view_actor);
                }
            }
        }

        try_open_menu(self);
        break;
    }

    case 1:
    {
        BattleMenuControl* menu = g_battle->app->menu;

        if (self->can_switch_member && menu->step == 2 && menu->windows->is_closed == 0)
        {
            handle_member_switch(self);
        }

        if (self->is_selecting_item_target)
        {
            s32 result = update_target_selection(self);
            self->arrows->unk118 = 1;

            if (result >= 0)
            {
                if (result == 0)
                {
                    self->is_item_target_chosen = 0;
                    set_camera_mode((Battle2492C0Object6*)self->camera, 7, 1);
                }
                else
                {
                    self->is_item_target_chosen = 1;
                }

                self->is_selecting_item_target = 0;
                self->arrows->unk118 = 0;
            }
        }

        if (g_battle->app->menu->step == 0)
        {
            set_camera_mode((Battle2492C0Object6*)self->camera, 0, 1);
            BattleKernelCamera* camera = self->camera;
            camera->unk194 = 1.0f;
            camera->unk198 = 0;
            camera->unk19c = 0;
            self->can_open_menu = 1;
            self->step = 0;
        }

        break;
    }

    case 2:
    {
        s32 result = update_target_selection(self);

        if (result >= 0)
        {
            BattlePlayerActor* member;
            BattleData_18_108* tutorial = g_battle->app->tutorial;

            if (result == 0 || (tutorial != 0 && tutorial->unk16 == 5))
            {
                if (tutorial != 0 && tutorial->unk16 == 5)
                {
                    tutorial->unk16 = 0;
                }

                set_camera_mode((Battle2492C0Object6*)self->camera, 7, 1);
            }
            else if (result != 3)
            {
                member = (BattlePlayerActor*)self->characters->actors[g_battle->status->controlled_member];

                if (!func_00297650(member))
                {
                    set_camera_mode((Battle2492C0Object6*)self->camera, 3, 1);
                    BattleKernelCamera* camera = self->camera;
                    camera->unk194 = 1.0f;
                    camera->unk198 = 110.0f;
                    camera->unk19c = 35.0f;
                }

                if (tutorial != 0 && tutorial->unk16 == 9)
                {
                    tutorial->unk16 = 0;
                }

                if (result == 1)
                {
                    member->selected_target = self->target;
                    press_player_buttons(member, 1);
                }
                else
                {
                    member->selected_target = self->target;
                    press_player_buttons(member, 2);
                }
            }
            else
            {
                break;
            }

            self->idle_time = 0;
            self->can_open_menu = 1;
            self->step = 0;
        }

        break;
    }
    }

    if (status_of(g_battle)->unk07_bits.is_escaping == 0 && !self->is_strategy_page_open && (self->pressed_buttons & 0x200))
    {
        BattleData_18_108* tutorial = g_battle->app->tutorial;

        if (tutorial == 0 || !(tutorial->unk18 & 0x20))
        {
            Battle21E710Object5* equipment = (Battle21E710Object5*)self->characters->actors[g_battle->status->controlled_member]->get_equipment();
            s32 strategy = equipment->unk38;
            s32 previous_strategy = equipment->unk39;
            func_00112FE0(D_1B6624, 1, 0, 0, 0x7F, 0x40, 0);

            if (strategy == 5)
            {
                if (previous_strategy == 5)
                {
                    equipment->unk38 = 0;
                }
                else
                {
                    equipment->unk38 = previous_strategy;
                }
            }
            else
            {
                equipment->unk39 = strategy;
                equipment->unk38 = 5;
            }
        }

        if (tutorial != 0 && tutorial->unk16 == 4)
        {
            tutorial->unk16 = 0;
        }

        note_player_input();
    }
}

struct Battle21F1B0Object
{
    u8 unk00[0x4C];
    Battle21F1B0Object8* unk4c;
    Battle21F1B0Object9* unk50;
    Battle21F1B0Object10* unk54;
    Battle21F1B0Object11* unk58;
};

struct Battle21F1B0Object12
{
    u8 unk00[0x80];
    BattleClass15C5A0* unk80;
    Battle21F1B0Object6* unk84;
    Battle21F1B0Object7* unk88;
    u8 unk8c[0x4];
    Battle21F1B0Object4* unk90;
    Battle21F1B0Object5* unk94;
    BattleCooldownIcons* unk98;
};

struct Battle21F1B0Object13Bits8
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle21F1B0Object13
{
    u8 unk00[0x7];
    u8 unk07;
    union
    {
        u8 unk08;
        Battle21F1B0Object13Bits8 unk08_bits;
    };
};

struct Battle21F1B0Object4Bits2598
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle21F1B0Object4
{
    u8 unk00[0x2594];
    float unk2594;
    union
    {
        u8 unk2598;
        Battle21F1B0Object4Bits2598 unk2598_bits;
    };
};

struct Battle21F1B0Object5
{
    u8 unk00[0xE0];
    u8 unke0;
    u8 unke1[0x6F];
    s8 unk150;
};

struct Battle21F1B0Object6
{
    u8 unk00[0x129];
    s8 unk129;
};

class Battle21F1B0Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle21F1B0Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle21F1B0Object9
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle21F1B0Object10
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle21F1B0Object11
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Close the battle's gauges, markers and menu when the fight ends. A full bonus gauge is lost when the party
 *        escaped.
 * @param self Battle kernel.
 */
void close_battle_interface(Battle21F1B0Object* self)
{
    ((Battle21F1B0Object12*)g_battle->app)->unk80->is_closing = 1;
    BattleCooldownIcons* cooldown_icons = ((Battle21F1B0Object12*)g_battle->app)->unk98;
    cooldown_icons->is_closing = 1;

    if (cooldown_icons->unke0 < 2)
    {
        cooldown_icons->unke0 = 2;
    }

    bool is_bonus_lost = 0;

    if ((((Battle21F1B0Object13*)g_battle->status)->unk07 & 7) == 2)
    {
        void* bonus_values = (void*)(s32)g_battle->bonus_values;

        if (func_00410A60(bonus_values) >= 0x1900 && ((Battle21F1B0Object13*)g_battle->status)->unk08_bits.bit5 != 0)
        {
            func_00410A90(bonus_values, 0);
            func_00410A10(bonus_values, 0);
            func_004109A0(bonus_values, 0);
            is_bonus_lost = 1;
        }
    }

    Battle21F1B0Object4* bonus_gauge = ((Battle21F1B0Object12*)g_battle->app)->unk90;

    if (bonus_gauge != 0)
    {
        if (is_bonus_lost)
        {
            bonus_gauge->unk2598_bits.bit0 = 1;
            bonus_gauge->unk2594 = 70.0f;
        }
        else
        {
            bonus_gauge->unk2598_bits.bit0 = 1;
        }
    }

    Battle21F1B0Object5* hit_counter = ((Battle21F1B0Object12*)g_battle->app)->unk94;
    hit_counter->unk150 = 1;

    if (hit_counter->unke0 < 2)
    {
        hit_counter->unke0 = 2;
    }

    ((Battle21F1B0Object12*)g_battle->app)->unk84->unk129 = 1;
    Battle21F1B0Object7* menu = ((Battle21F1B0Object12*)g_battle->app)->unk88;

    if (menu != 0)
    {
        func_004D7EB0(menu);
        menu->func_slot10();
    }

    if (self->unk4c != 0)
    {
        func_004D7EB0(self->unk4c);
        self->unk4c->func_slot10();
        self->unk4c = 0;
    }

    if (self->unk50 != 0)
    {
        func_004D7EB0(self->unk50);
        self->unk50->func_slot10();
        self->unk50 = 0;
    }

    if (self->unk54 != 0)
    {
        func_004D7EB0(self->unk54);
        self->unk54->func_slot10();
        self->unk54 = 0;
    }

    if (self->unk58 != 0)
    {
        func_004D7EB0(self->unk58);
        self->unk58->func_slot10();
        self->unk58 = 0;
    }

    func_0013DAA0(0);
}

struct Battle21F460Object
{
    u8 unk00[0x18];
    Battle21F460Object10* unk18;
    u8 unk1c[0x4C];
    Battle21F460Object11* unk68;
};

struct Battle21F460Object9
{
    u8 unk00[0x40];
    Battle21F460Object12* unk40;
    u8 unk44[0x8];
    void* unk4c;
    Battle21F460Object2* unk50;
    void* unk54;
    void* unk58;
    s32 unk5c;
};

struct Battle21F460Object2
{
    u8 unk00[0xE0];
    s8 unke0;
    s8 unke1;
    u8 unke2[0x2];
    BattleData_18_118* unke4;
    s32 unke8;
    u8 unkec[0x6C];
    s32 unk158;
};

struct Battle21F460Object10
{
    u8 unk00[0x8C];
    BattleClass15C500* unk8c;
    void* unk90;
    void* unk94;
    u8 unk98[0x4];
    void* unk9c;
    void* unka0;
    u8 unka4[0x4];
    BattleClass15E690* unka8;
    u8 unkac[0x64];
    BattleData_18_118* unk110;
    u8 unk114[0x4];
};

struct Battle21F460Object11Bits8
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle21F460Object11
{
    u8 unk00;
    u8 unk01[0x7];
    union
    {
        u8 unk08;
        Battle21F460Object11Bits8 unk08_bits;
    };
};

struct Battle21F460Object12
{
    u8 unk00[0x78];
    BattleData_18_118* unk78[1];
};

s32 func_00100E70(u32 size, s32 line, const char* file);

s32 memset_guess(void* value0, s32 value1, s32 value2);

/** @brief Construct the popups with an empty list. */
inline BattleClass15E690::BattleClass15E690()
{
    type_id = 0x4011;
    create_screen_packets(this, 0xC0);
    opacity = 1.0f;
    memset_guess(popups, 0, sizeof(popups));
    init_sprite_tag(&sprite_tag);
}

/**
 * @brief Point the cursor at a character, unless either of them is missing.
 * @param cursor Cursor.
 * @param member Character to point at.
 * @param target Object the cursor follows.
 */
static inline void point_at(Battle21F460Object2* cursor, BattleData_18_118* member, s32 target)
{
    if (member != 0 && target != 0)
    {
        cursor->unke0 = 1;
        cursor->unke1 = 1;
        cursor->unke4 = member;
        cursor->unke8 = target;
    }
}

/**
 * @brief Create the battle's gauges, markers and target selector, and give the player a first target.
 * @param kernel Battle kernel.
 */
void create_battle_interface(void* kernel)
{
    Battle21F460Object9* self = (Battle21F460Object9*)kernel;
    self->unk4c = new (502, D_3E0AC8) BattleTargetSelector;
    self->unk50 = (Battle21F460Object2*)new (503, D_3E0AC8) BattleTargetCursor;
    self->unk54 = new (504, D_3E0AC8) BattleActorMarker;
    self->unk58 = new (505, D_3E0AC8) BattleDirectionArrows;
    BattleClass15C500* member_panels = new (508, D_3E0AC8) BattleClass15C500;

    ((Battle21F460Object*)g_battle)->unk18->unk8c = member_panels;
    member_panels->object_kind |= 4;
    BattleDamageNumbers* damage_numbers = new (513, D_3E0AC8) BattleDamageNumbers;

    ((Battle21F460Object*)g_battle)->unk18->unk9c = damage_numbers;
    BattleTechniqueName* technique_name = new (517, D_3E0AC8) BattleTechniqueName;

    BattleBonusGauge* bonus_gauge = 0;
    ((Battle21F460Object*)g_battle)->unk18->unka0 = technique_name;

    if (((Battle21F460Object*)g_battle)->unk68->unk08_bits.bit5 != 0)
    {
        bonus_gauge = new (532, D_3E0AC8) BattleBonusGauge;
        ((Battle21F460Object*)g_battle)->unk18->unk90 = bonus_gauge;
    }

    BattleClass15E690* word_popups = new (537, D_3E0AC8) BattleClass15E690;
    ((Battle21F460Object*)g_battle)->unk18->unka8 = word_popups;
    BattleClass15C230* hit_counter = new (541, D_3E0AC8) BattleClass15C230;
    ((Battle21F460Object*)g_battle)->unk18->unk94 = hit_counter;
    ((LibUpdateList*)g_renderer)->append_node(damage_numbers, -1);
    ((LibUpdateList*)g_renderer)->append_node(self->unk54, -1);
    ((LibUpdateList*)g_renderer)->append_node(self->unk4c, -1);
    ((LibUpdateList*)g_renderer)->append_node(hit_counter, -1);
    ((LibUpdateList*)g_renderer)->append_node(self->unk50, -1);
    ((LibUpdateList*)g_renderer)->append_node(self->unk58, -1);
    ((LibUpdateList*)g_renderer)->append_node(word_popups, -1);
    ((LibUpdateList*)g_renderer)->append_node(technique_name, -1);

    if (bonus_gauge != 0)
    {
        ((LibUpdateList*)g_renderer)->append_node(bonus_gauge, -1);
    }

    ((LibUpdateList*)g_renderer)->append_node(member_panels, -1);

    BattleData_18_118* member = self->unk40->unk78[((Battle21F460Object*)g_battle)->unk68->unk00];
    find_nearest_actor((BattleCharacterManager*)self->unk40, (Battle273110Object4*)member, (Battle273110Object5*)&self->unk5c, (u8)2);
    point_at(self->unk50, member, self->unk5c);
    ((BattlePlayerActor*)member)->selected_target = (void*)self->unk5c;

    for (s32 i = 0; i < 11; i++)
    {
        BattleData_18_118* other = self->unk40->unk78[i];

        if (other != 0 && ((BattleActor*)other)->is_enemy != 1 && !battle_actor_is_down((BattleActor*)other))
        {
            ((Battle21F460Object*)g_battle)->unk18->unk110 = other;
        }
    }
}

struct Battle21FBA0Object10Bitsf4
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle21FBA0Object10
{
    u8 unk00[0x40];
    Battle273450Object* unk40;
    Battle21FBA0Object6* unk44;
    s32 unk48;
    u8 unk4c[0x1C];
    Battle21FBA0Object5* unk88;
    u8 unk8c[0x24];
    s32 unkbc;
    u32 unkc0;
    u8 unkc4[0x28];
    union
    {
        u8 unkf4;
        Battle21FBA0Object10Bitsf4 unkf4_bits;
    };
};

struct Battle21FBA0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle21FBA0Object
{
    u8 unk00[0x18];
    Battle21FBA0Object12* unk18;
    u8 unk1c[0x10];
    union
    {
        u8 unk2c;
        Battle21FBA0ObjectBits2c unk2c_bits;
    };
    u8 unk2e[0x2];
    s8 unk30;
    u8 unk31[0x28];
    float unk58;
    u8 unk5c[0xC];
    Battle21FBA0Object7* unk68;
};

struct Battle21FBA0Object12
{
    u8 unk00[0x14];
    void* unk14;
    u8 unk18[0x50];
    Battle21FBA0Object8* unk68;
    u8 unk6c[0x44];
    BattleEffectManager* unkb4;
    u8 unkb8[0x40];
};

struct Battle21FBA0Object7
{
    u8 unk00[0x1];
    s8 unk01;
    u8 unk02[0x1];
    u8 unk03;
    u8 unk04[0x98];
    float unka8;
    u8 unkac[0x10];
    s32 unkc0[1];
};

struct Battle21FBA0Object5Bits126
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle21FBA0Object5
{
public:
    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x62];
    s32 unkd0;
    u8 unkd4[0x30];
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    u8 unk114[0x11];
    s8 unk125;
    union
    {
        u8 unk126;
        Battle21FBA0Object5Bits126 unk126_bits;
    };
};

struct Battle21FBA0Object11
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
    float unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

struct Battle21FBA0Object6
{
    u8 unk00[0x50];
    float unk50;
};

class Battle21FBA0Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

s32 func_00100E70(u32 size, s32 line, const char* file);

/**
 * @brief End the battle step by step: close the interface, show the result, fade the screen out and release the
 *        enemies, the magic and the effects.
 * @param kernel Battle kernel.
 */
void update_battle_ending(void* kernel)
{
    Battle21FBA0Object11 fade_settings;
    Battle21FBA0Object10* self = (Battle21FBA0Object10*)kernel;
    u32 step = self->unkc0;

    switch (step)
    {
    case 2:
    case 1:
    case 0:
        self->unkc0 = step + 1;
        break;
    case 3:
        s32 is_versus = 0;

        if (self->unkf4_bits.bit5 == 0)
        {
            close_battle_interface((Battle21F1B0Object*)self);
            self->unkf4_bits.bit5 = 1;
        }

        self->unk48 = (s32) new (392, D_3E0AC8) BattleEnd;

        if (self->unk48 != 0)
        {
            if (((Battle21FBA0Object*)g_battle)->unk30 <= 0)
            {
                ((Battle21FBA0Object*)g_battle)->unk68->unk01 = 6;
            }

            g_update_list->append_node((void*)self->unk48, -1);
            self->unkc0++;
            return;
        }

        break;
    case 4:
        if ((u8)((Battle21FBA0Object*)g_battle)->unk68->unk01 >= 8)
        {
            Battle21FBA0Object5* fade = reinterpret_cast<Battle21FBA0Object5*>(new (405, D_3E0AC8) BattleScreenFade(10));

            if (fade != 0)
            {
                fade_settings.unk00 = 2;
                fade_settings.unk04 = 0;
                fade_settings.unk08 = 0x80000000;
                fade_settings.unk10 = 0;
                fade_settings.unk14 = ((Battle21FBA0Object*)g_battle)->unk68->unka8;
                fade_settings.unk18 = 0;
                fade_settings.unk1c = 0;
                fade_settings.unk20 = 0;
                fade_settings.unk0c = 0;

                if (set_up_screen_fade((Battle24FE90Object*)fade, &fade_settings, 0xFFFC30, 1) != 0)
                {
                    ((LibUpdateList*)g_renderer)->append_node(fade, -1);
                }
                else
                {
                    if (fade != 0)
                    {
                        fade->func_slot08(1);
                    }

                    fade = 0;
                }

                self->unk88 = fade;
                self->unkc0++;
                return;
            }
        }

        break;
    case 5:
        Battle21FBA0Object6* camera = self->unk44;
        float display_scale = camera->unk50;
        display_scale += 0.04f * static_cast<float>(((Battle21FBA0Object*)g_battle)->unk58);

        if (!(display_scale <= 1.0f))
        {
            display_scale = 1.0f;
        }

        camera->unk50 = display_scale;

        if (self->unk88->unk126_bits.bit2 != 0)
        {
            camera->unk50 = 1.0f;
            ((Battle21FBA0Object*)g_battle)->unk68->unk01 = 9;
            Battle21FBA0Object7* status = ((Battle21FBA0Object*)g_battle)->unk68;
            status->unk03 |= 1;
            func_004F4740(((Battle21FBA0Object*)g_battle)->unk18->unk14, 0, 0);
            battle_remove_pool_effects((Battle244290Object2*)(((Battle21FBA0Object*)g_battle)->unk18->unkb4), 4);
            Battle21FBA0Object5* finished_fade = self->unk88;

            if (finished_fade != 0)
            {
                func_004D7EB0(finished_fade);
                self->unk88->func_slot10();
                self->unk88 = 0;
            }

            self->unkc0++;
            return;
        }

        break;
    case 6:
        if (are_magic_scripts_idle((Battle264E00Object*)(((Battle21FBA0Object*)g_battle)->unk18->unk68)) != 0)
        {
            self->unkc0++;
            return;
        }

        break;
    default:
        for (s32 i = 0; i < 2; i++)
        {
            if (destroy_next_actor(self->unk40) == 0)
            {
                for (s32 j = 0; j < 4; j++)
                {
                    void* enemy_file = (void*)((Battle21FBA0Object*)g_battle)->unk68->unkc0[j];

                    if (enemy_file != 0)
                    {
                        func_00121F00(D_1B6620, enemy_file);
                    }
                }

                Battle21FBA0Object8* magic = ((Battle21FBA0Object*)g_battle)->unk18->unk68;

                if (magic != 0)
                {
                    func_004D7EB0(magic);
                    magic->func_slot10();
                }

                func_0024AD90(((Battle21FBA0Object*)g_battle)->unk18->unkb4);
                BattleEffectManager* effects = ((Battle21FBA0Object*)g_battle)->unk18->unkb4;
                effects->is_accepting = 0;
                battle_remove_all_effects(effects);
                self->unkc0 = 0;
                self->unkbc++;
                return;
            }
        }

        break;
    }
}

/** Large blocks of the application that the kernel allocates once. */
struct BattleAppBuffers
{
    u8 unk00[0x1E0];
    u8* unk1e0;
    u8 unk1e4[0x1E];
    u8 unk202;
    u8 unk203[0x139];
    void* unk33c[32];
    void* unk3bc[32];
    s32 unk43c[32];
};

/**
 * @brief Read the application of a battle.
 * @param battle Battle.
 * @return Application.
 */
static inline const BattleData_18* app_of(const BattleState* battle)
{
    return battle->app;
}

/** @brief Read the controller and run the phase the battle is in: set up, fight, end and release. */
void FieldGlowBurst::update()
{
    BattleKernelFields* self = (BattleKernelFields*)this;
    const BattlePad* pad = &g_battle->pads->pads[0];
    self->held_buttons = pad->held & pad->button_mask;
    const BattlePad* pad2 = &g_battle->pads->pads[0];
    self->pressed_buttons = pad2->pressed & pad2->button_mask;
    const BattlePads* pads = g_battle->pads;

    if (pads->pads[0].sticks_disabled != 0)
    {
        self->right_x = 0;
        self->right_y = 0;
        self->left_x = 0;
        self->left_y = 0;
    }
    else
    {
        self->right_x = pads->pads[0].right_x;
        self->right_y = pads->pads[0].right_y;
        self->left_x = pads->pads[0].left_x;
        self->left_y = pads->pads[0].left_y;
    }

    BattleState* battle = g_battle;
    s32 flags = status_of(battle)->pause_flags;

    if (flags & 8)
    {
        return;
    }

    switch (self->phase)
    {
    case 0:
        create_battle_interface(self);
        printf(D_3E0B00);
        g_battle->status->phase = 4;
        self->phase++;
        break;
    case 1:
    {
        if (!(flags & 3))
        {
            battle->status->battle_frames = status_of(battle)->battle_frames + 1;
        }

        if (self->are_buffers_allocated == 0 && ((BattleAppBuffers*)g_battle->app)->unk202 != 0)
        {
            void* old_heap = resident_exchange_allocation_heap(g_field_allocation_heap);
            u8* spacer = new (225, D_3E0AC8) u8[0x14000];

            for (s32 i = 0; i < 32; i++)
            {
                BattleAppBuffers* app = (BattleAppBuffers*)g_battle->app;
                app->unk33c[i] = new (227, D_3E0AC8) u8[0x10000];
            }

            operator delete(spacer);
            resident_exchange_allocation_heap(old_heap);

            if (g_battle->app->packet_heap != 0)
            {
                void* field_heap = resident_exchange_allocation_heap((void*)g_battle->app->packet_heap);
                u8* spacer1 = new (236, D_3E0AC8) u8[0x100000];
                u8* spacer2 = new (237, D_3E0AC8) u8[0x80000];
                u8* spacer3 = new (238, D_3E0AC8) u8[0x80000];

                for (s32 i = 0; i < 32; i++)
                {
                    BattleAppBuffers* app = (BattleAppBuffers*)g_battle->app;
                    app->unk3bc[i] = new (240, D_3E0AC8) u8[0x40000];
                }

                operator delete(spacer1);
                operator delete(spacer2);
                operator delete(spacer3);
                resident_exchange_allocation_heap(field_heap);
            }

            void* low_spacer = malloc(0xC0000);

            for (s32 i = 0; i < 32; i++)
            {
                BattleAppBuffers* app = (BattleAppBuffers*)g_battle->app;
                app->unk43c[i] = allocate_low_block((Battle1DF530Object*)app, 0x40000, 0x80);
            }

            free(low_spacer);
            self->are_buffers_allocated = 1;
        }

        bool opened = false;

        if (!(g_battle->status->pause_flags & 0x21))
        {
            s32 gauge_value = func_00410A60(g_battle->bonus_values);

            if (gauge_value >= 0x1900 && self->gauge_value != gauge_value && g_battle->status->unk08_bits.has_bonus_gauge != 0)
            {
                BattleBonusAnnouncement* announcement = new (268, D_3E0AC8) BattleBonusAnnouncement;

                if (announcement != 0)
                {
                    init_bonus_announcement((Battle242570Object5*)announcement, 1);
                    ((LibUpdateList*)g_renderer)->append_node(announcement, -1);
                    opened = true;
                    ignore_held_attacks(self);
                }
            }

            self->gauge_value = gauge_value;
        }

        if (g_battle->status->phase >= 5 || battle_check_outcome(self))
        {
            g_battle->status->phase = 5;

            if (!opened && !(status_of(g_battle)->pause_flags & 0x20))
            {
                g_battle->status->requested_pause_flags &= 0xCD;
                self->step = 0;
                self->phase++;
            }
        }
        else
        {
            update_battle_control(self);
            float delay = g_battle->status->hit_stop_time;

            if (!(delay <= 0.0f))
            {
                delay -= g_battle->frame_ticks;

                if (delay <= 0.0f)
                {
                    g_battle->status->requested_pause_flags &= ~0x10;
                }

                g_battle->status->hit_stop_time = delay;
            }
        }

        break;
    }
    case 2:
        update_battle_ending(self);
        break;
    case 3:
        self->step++;

        if (self->step >= 5 && app_of(g_battle)->pending_release_count <= 0)
        {
            destroy_current_stage(g_battle->app->stage_holder);
            self->step = 0;
            self->phase++;
        }

        break;
    default:
        if (app_of(g_battle)->field_file_reader->unke8 & 1)
        {
            LibListObject* debug_scene = (LibListObject*)g_battle->app->debug_scene;

            if (debug_scene != 0)
            {
                func_004D7EB0(debug_scene);
                debug_scene->destroy();
            }

            func_004D7EB0(this);
            release();
            g_battle->status->phase = 10;
            return;
        }

        break;
    }

    if (g_battle->status->phase >= 9)
    {
        if (self->has_shutdown_timed_out == 0)
        {
            self->shutdown_time++;

            if (self->shutdown_time >= 360)
            {
                func_004F4740(g_battle->app->display, 1, 0);
                func_004F6F40(g_battle->app->display, 0x81, 0, 0, 0x60);
                ((BattleAppBuffers*)g_battle->app)->unk1e0[0x3C] = 1;
                self->has_shutdown_timed_out = 1;
            }
        }
        else
        {
            char text[0x80];
            func_004D9590(D_1B6644, D_3E0B10);
            sprintf(text, D_3E0B30, g_battle->status->phase);
            func_004D9590(D_1B6644, text);
            sprintf(text, D_3E0B50, self->phase, self->step, self->selection_step, self->unk9c);
            func_004D9590(D_1B6644, text);
        }
    }
}

/**
 * @brief Construct the battle kernel and copy the button layout from the system settings.
 * @param kernel Battle kernel.
 * @return The kernel.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_battle_kernel(Battle220570Object* kernel)
{
    LibListObject* object = (LibListObject*)kernel;
    BattleKernelFields* self = (BattleKernelFields*)kernel;
    *(void**)object = D_1575F0;
    *(void**)object = D_157600;
    object->previous = 0;
    object->next = 0;
    *(void**)object = D_157610;
    object->is_listed = 0;
    object->object_kind = 0;
    object->owner = 0;
    *(void**)object = D_158980;
    self->phase = 0;
    self->step = 0;
    self->selection_step = 0;
    self->unk9c = 0;
    memset(&self->right_x, 0, 0x10);
    clear_vector((LibVector4*)&self->unk30);
    self->characters = g_battle->app->characters;
    self->camera = (BattleKernelCamera*)g_battle->app->camera;
    self->selector = 0;
    self->target_marker = 0;
    self->member_marker = 0;
    self->target = 0;
    self->item_target = 0;
    self->selection_kind = 0xFF;
    self->target_range = 0;
    self->idle_time = 0;
    self->unk80 = 0;
    self->escape_view_time = 0;
    ignore_held_attacks(self);
    self->can_switch_member = 1;
    self->is_selecting_item_target = 0;
    self->can_open_menu = 1;
    self->is_strategy_page_open = 0;
    self->is_interface_closed = 0;
    self->uses_stick = 0;
    self->has_attacked = 0;
    BattleData_4* settings = g_battle->settings;
    self->attack_buttons[0] = settings->unk00;
    self->attack_buttons[1] = settings->unk02;
    self->menu_buttons = settings->unk04;
    self->target_buttons = settings->unk06;
    self->previous_member_buttons = settings->unk08;
    self->next_member_buttons = settings->unk0a;
    self->unkbc = settings->unk0c;
    self->unkbe = settings->unk0e;
    self->escape_view_step = 0;
    self->gauge_value = func_00410A60(g_battle->bonus_values);
    self->shutdown_time = 0;
    self->has_shutdown_timed_out = 0;
    self->are_buffers_allocated = 0;
    return self;
}
