#include "overlays/3253-00/interface/battle_kernel.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/system/debug_menu.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3454-00/battle_tutorial.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3454-00/battle_magic_manager.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/interface/battle_end.h"
#include "overlays/3253-00/interface/bonus_announcement.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/interface/field_forward_read.h"
#include "overlays/3253-00/interface/screen_mask.h"
#include "overlays/3253-00/system/packet_helpers.h"
#include "overlays/3253-00/system/screen_pass.h"
#include "overlays/3454-00/system/SelectTarget.h"
#include "overlays/3253-00/system/versus_result.h"
#include "overlays/3253-00/system/versus_timer.h"
#include "overlays/3454-00/battle_script.h"
#include "overlays/3454-00/battle_items.h"
#include "overlays/lib/vector.h"

class BattleActor;

class BattlePlayerActor;

struct Battle242570Object5;
class Battle2A0720Object4;
struct BattleObjectB84;

extern const char g_battle_start_text[];
extern const char g_battle_timeout_text[];
extern const char g_main_game_st_format[];
extern const char g_kernel_st_format[];
extern u8 D_3DD070[];

s32 func_00408720(s32 value0);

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

/** @brief Destroy the kernel. */
BattleKernel::~BattleKernel()
{
}

/**
 * @brief Report the list kind of the kernel.
 * @return Two.
 */
s32 BattleKernel::get_default_list_kind()
{
    return 2;
}

/**
 * @brief Forget how long the attack buttons were held, and ignore them until they are released.
 * @param self Battle kernel.
 */
static inline void ignore_held_attacks(BattleKernel* self)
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
void reset_attack_input(BattleKernel* kernel)
{
    ignore_held_attacks(kernel);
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
void handle_attack_buttons(BattleKernel* self, BattlePlayerActor* actor)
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

        BattleTutorial* tutorial = g_battle->app->tutorial;

        if (tutorial != 0)
        {
            u32 blocked = tutorial->flags;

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
            BattleTutorial* prompt = g_battle->app->tutorial;

            if (prompt != 0 && prompt->awaited_action == 9 && (flags & 3))
            {
                prompt->awaited_action = 0;
            }

            actor->selected_target = self->target;
            press_player_buttons(actor, flags);
            self->has_attacked = 1;
            return;
        }
    }
}

/**
 * @brief Start a dodge when the stick points backwards or sideways from the way the actor faces.
 * @param self Battle kernel.
 * @param actor Actor to move.
 * @param stick Direction of the stick, relative to the camera.
 * @return One when a dodge was started, else zero.
 */
s32 try_dodge(BattleKernel* self, BattleActor* actor, FieldVec4A* stick)
{
    FieldVec4A facing;
    FieldVec4A direction;
    bool can_dodge;
    s32 motion;
    direction = (*stick);
    ((FieldVec4B*)&actor->rotation)->lib_quaternion_inverse_z_direction(&facing);
    ((BattleCameraElement*)self->camera)->turn_by_yaw((FieldVec4A*)&direction);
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
        lib_normalize_vector3((float*)&direction);
        direction.x *= 22.0f;
        direction.y = -7.5f;
        direction.z *= 22.0f;
        actor->start_dodge(motion, &direction);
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
void handle_movement_input(BattleKernel* self)
{
    BattleActor* actor = self->characters->actors[g_battle->status->controlled_member];
    u8 state = actor->state;

    if ((state == 0 || state == 4) && (actor->is_blocked != 0 || actor->is_on_ground != 0 || actor->motion_player.sets_height()))
    {
        if (!(character_status_flags(actor->record) & 0x10))
        {
            FieldVec4A direction;
            bool uses_stick;
            BattleState* battle = g_battle;
            float strength = 0.0f;
            reset_direction(&direction);
            BattleTutorial* tutorial = battle->app->tutorial;

            if (tutorial == 0 || !(tutorial->flags & 1))
            {
                s32 stick_x = self->sticks.left_x;
                s32 stick_y = self->sticks.left_y;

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
                    if (tutorial != 0 && tutorial->awaited_action == 1)
                    {
                        tutorial->awaited_action = 0;
                    }

                    note_player_input();
                }
            }

            s32 dodges_with_buttons = (u8)g_battle->settings->unk25_bit1;

            if (state == 0 && ((dodges_with_buttons == 0 && (self->held_buttons & 0x100) && (self->pressed_buttons & 0xF0)) ||
                               (dodges_with_buttons != 0 && !uses_stick && self->has_moved)))
            {
                if ((tutorial == 0 || !(tutorial->flags & 0x80)) &&
                    try_dodge(self, (BattleActor*)actor, (FieldVec4A*)&direction))
                {
                    if (tutorial != 0 && tutorial->awaited_action == 2)
                    {
                        tutorial->awaited_action = 0;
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
bool battle_check_outcome(BattleKernel* self)
{
    BattleCharacterManager* characters = self->characters;
    bool is_decided = false;
    s32 party_count = 0;
    s32 enemy_count = 0;
    s32 escaped_count = 0;

    for (s32 i = 0; i < 11; i++)
    {
        BattleActor* actor = characters->actors[i];

        if (actor != 0 && !actor->is_down())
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
        g_battle->status->unk07_bits.outcome = BATTLE_OUTCOME_WON;
    }

    if (g_battle->status->unk07_bits.is_escaping != 0 && escaped_count == party_count)
    {
        is_decided = true;
        g_battle->status->unk07_bits.outcome = BATTLE_OUTCOME_ESCAPED;
    }

    if (party_count <= 0)
    {
        is_decided = true;
        g_battle->status->unk07_bits.outcome = BATTLE_OUTCOME_LOST;
    }

    if (g_battle->unk2c_bits.is_tutorial != 0 && g_battle->unk2c_bits.is_tutorial_finished != 0)
    {
        is_decided = true;
        g_battle->status->unk07_bits.outcome = BATTLE_OUTCOME_NO_WINNER;
    }

    if (is_decided)
    {
        g_battle->status->requested_pause_flags &= ~0x10;
    }

    return is_decided;
}

#pragma inline_depth(4)

/**
 * @brief Run the target selector and take over the target when it closes.
 * @param self Battle kernel.
 * @return -1 while the selection runs, then how it ended as a BattleTargetResult.
 */
s32 update_target_selection(BattleKernel* self)
{
    switch (self->selection_step)
    {
    case 0:
        s32 allowed;
        s32 first_mode;
        u8 is_mode_fixed;
        float range = self->target_range;
        s32 kind = self->selection_kind;

        switch (kind)
        {
        case TARGET_SELECTION_VIEW:
            allowed = TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_ONE;
            is_mode_fixed = 1;
            first_mode = TARGETS_PARTY | TARGETS_ENEMIES | TARGETS_ONE;
            break;
        case TARGET_SELECTION_ATTACK:
            allowed = TARGETS_ENEMIES | TARGETS_ONE;
            is_mode_fixed = 1;
            first_mode = TARGETS_ENEMIES | TARGETS_ONE;
            break;
        case TARGET_SELECTION_SKILL:
            allowed = self->selectable_targets;
            is_mode_fixed = 1;
            first_mode = allowed;
            break;
        case TARGET_SELECTION_ITEM:
            allowed = self->selectable_targets;
            first_mode = 0;
            is_mode_fixed = 0;
            break;
        }

        self->selector->start_target_selection(kind, allowed, first_mode, is_mode_fixed, range);
        BattleTargetSelector* selector = self->selector;
        selector->is_active = 1;
        selector->is_packet_ready = 1;
        ((BattleCamera*)self->camera)->set_camera_mode(2, 1);

        if (self->selection_kind == TARGET_SELECTION_ATTACK)
        {
            self->target_side = 0;
        }
        else if (self->selectable_targets & TARGETS_AROUND_USER)
        {
            self->target_side = 0;
        }
        else if ((self->selectable_targets & (TARGETS_PARTY | TARGETS_ENEMIES)) == (TARGETS_PARTY | TARGETS_ENEMIES))
        {
            self->target_side = 0;
        }
        else if (self->selectable_targets & TARGETS_PARTY)
        {
            self->target_side = 1;
        }
        else
        {
            self->target_side = 2;
        }

        self->camera->framed_side = self->target_side;
        self->selection_step++;
        break;
    case 1:
        if (self->held_buttons & self->target_buttons)
        {
            self->camera->framed_side = 0;
        }
        else if (self->selection_kind != TARGET_SELECTION_VIEW)
        {
            self->camera->framed_side = self->target_side;
        }

        if (self->selection_kind == TARGET_SELECTION_ATTACK)
        {
            set_player_target(self, self->selector->selectable_targets[self->selector->selected_index], 0);
        }

        if (self->can_open_menu && try_open_menu(self) == 1)
        {
            BattleTargetSelector* closed_selector = self->selector;
            closed_selector->result = TARGET_RESULT_MENU_OPENED;
            closed_selector->finish_target_selection();
        }

        BattleTargetSelector* open_selector = self->selector;

        if (is_equal(open_selector->is_active, 0))
        {
            s32 result = open_selector->result;

            if (result != TARGET_RESULT_MENU_OPENED && self->selection_kind != TARGET_SELECTION_VIEW)
            {
                if (self->selection_kind == TARGET_SELECTION_ITEM && result == TARGET_RESULT_CHOSEN)
                {
                    set_item_targets((BattlePlayerActor*)self->characters->actors[g_battle->status->controlled_member], open_selector->chosen_count,
                                     open_selector->chosen_targets);
                }
                else
                {
                    self->item_target = open_selector->selectable_targets[open_selector->selected_index];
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
void set_player_target(BattleKernel* self, BattleActor* new_target, s32 forced)
{
    if (g_battle->status->phase == 4)
    {
        BattleActor* actor = self->characters->actors[g_battle->status->controlled_member];

        // TODO: My guess is that the test for null was in a helper taking a pointer to the target; the order of the loads only comes out right this way.
        if (*(const BattleActor**)&new_target == 0 || new_target->is_enemy == 0)
        {
            find_nearest_actor(self->characters, (BattleActor*)actor, (BattleActor**)&new_target, 2);
        }

        if (new_target != 0 && (self->target == 0 || self->target->is_down() || new_target != self->target || forced != 0))
        {
            self->target = new_target;

            if (self->selection_kind != TARGET_SELECTION_ATTACK)
            {
                resident_sound_play(g_sound, 10, 0, 0, 0x7F, 0x40, 0);
            }

            BattleTargetCursor* marker = self->target_marker;
            BattleActor* target = new_target;

            if (actor != 0 && target != 0)
            {
                marker->cursor_step = 1;
                marker->gauge_step = 1;
                marker->owner = (s32)actor;
                marker->target = (s32)target;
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
static inline void follow_actor(BattleCamera* camera, BattleActor* member)
{
    bool is_followed = false;

    if (status_of(g_battle)->controlled_member == index_of(member))
    {
        is_followed = true;
    }
    else if (g_battle->status->unk07_bits.is_escaping != 0 && !member->is_down() && !is_out_of_battle((const BattleObjectB84*)member))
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
void handle_member_switch(BattleKernel* self)
{
    if (g_battle->status->unk07_bits.is_escaping != 0)
    {
        return;
    }

    BattleTutorial* tutorial = g_battle->app->tutorial;

    if (tutorial != 0 && (tutorial->flags & 0x40))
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

        if (tutorial != 0 && tutorial->awaited_action == 3)
        {
            tutorial->awaited_action = 0;
        }
    }

    if (self->pressed_buttons & self->next_member_buttons)
    {
        next++;

        if (next > self->characters->party_count - 1)
        {
            next = 0;
        }

        if (tutorial != 0 && tutorial->awaited_action == 3)
        {
            tutorial->awaited_action = 0;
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
        BattleActorMarker* marker = self->member_marker;
        marker->step = 1;
        marker->timer = 0;
        marker->actor = member;
        resident_sound_play(g_sound, 0, 0, 0, 0x7F, 0x40, 0);
        follow_actor(self->camera, member);

        if (self->step != 1)
        {
            ((BattleCamera*)self->camera)->set_camera_mode(0, 1);
            BattleCamera* camera = self->camera;
            camera->speed = 1.0f;
            camera->max_speed = 0.0f;
            camera->acceleration = 0.0f;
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

            ((BattleCamera*)self->camera)->set_camera_mode(7, 1);
            BattleCamera* camera = self->camera;
            camera->speed = 1.0f;
            camera->max_speed = first;
            camera->acceleration = second;
        }

        if (old_member->target != 0 && old_member->target->is_enemy == 0)
        {
            u8 old_state = old_member->state;

            if (old_state == 0 || old_state == 8 || old_state == 0x10 || old_state == 4)
            {
                BattleActor* nearest;
                find_nearest_actor(self->characters, (BattleActor*)old_member, (BattleActor**)&nearest, 2);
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

struct Battle21E2C0Object2
{
    s16 unk00;
    s16 unk02;
};

/**
 * @brief Start choosing the target of an item. The factors of the item decide which sides can be chosen and how far
 *        it reaches.
 * @param self Battle kernel.
 * @param item_number Number of the item, 1 to 3000.
 */
void start_item_target_selection(BattleKernel* self, s16 item_number)
{
    ItemCreationAllocationRecord* record = find_item_record(g_game_state, item_number);
    s32 selectable = 0;
    float range = 100.0f;

    for (s32 i = 0; i < 8; i++)
    {
        s32 factor = lib_allocation_factor(record, i) & 0xFFFF;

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
        selectable = TARGETS_ENEMIES | TARGETS_ONE;
    }

    self->is_selecting_item_target = 1;
    self->selection_kind = TARGET_SELECTION_ITEM;
    self->selectable_targets = selectable;
    self->target_range = range;
}

/**
 * @brief Open the battle menu when its buttons are pressed and nothing forbids it.
 * @param self Battle kernel.
 * @return Whether the menu was opened.
 */
u8 try_open_menu(BattleKernel* self)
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

    BattleTutorial* tutorial = g_battle->get_unk18()->tutorial;

    if (tutorial != 0 && (tutorial->flags & 0x10))
    {
        return 0;
    }

    BattleStatus* requested = g_battle->status;
    requested->requested_pause_flags |= 2;
    BattleStatus* current = g_battle->status;
    current->pause_flags |= 2;
    menu->step = 1;
    ((BattleCamera*)self->camera)->set_camera_mode(7, 1);
    self->idle_time = 0;
    self->step = 1;
    ignore_held_attacks(self);
    self->can_open_menu = 0;
    return 1;
}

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
void update_battle_control(BattleKernel* self)
{
    if (g_battle->status->pause_flags & 0x21)
    {
        return;
    }

    g_battle->app->item_effects->func_0036AEB0();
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
                ((BattleCamera*)self->camera)->set_camera_mode(0, 1);
                BattleCamera* camera = self->camera;
                camera->speed = 1.0f;
                camera->max_speed = 0;
                camera->acceleration = 0;
                self->idle_time = 0;
            }
            else
            {
                self->idle_time += g_battle->frame_step;
                s32 limit = member->previous_state == 4 ? 70 : 95;

                if (!(self->idle_time <= limit) && self->camera->mode_time_left <= 0.0f)
                {
                    if (g_battle->app->tutorial == 0 || g_battle->app->tutorial->keeps_target_camera == 0)
                    {
                        ((BattleCamera*)self->camera)->set_camera_mode(1, 0);
                        self->idle_time = 95.0f;
                    }
                }
            }

            if (state == 0 || state == 4)
            {
                if (!(g_battle->settings->unk24_bit6 & 0xFF) || self->target == 0 || self->target->is_down())
                {
                    set_player_target(self, 0, 0);
                }

                if ((member->state == 0 || member->state == 4) && !member->is_down() && !is_out_of_battle((const BattleObjectB84*)member) &&
                    !(member->disable_flags & 0x1F) && !(character_flags(member->record) & 0x36) &&
                    (g_battle->app->tutorial == 0 || !(g_battle->app->tutorial->flags & 0x200)) && (g_battle->settings->unk24_bit6 & 0xFF) &&
                    (self->pressed_buttons & self->target_buttons))
                {
                    battle_actor_set_state((Battle2A0720Object4*)self->characters->actors[g_battle->status->controlled_member], 0);
                    self->selection_kind = TARGET_SELECTION_ATTACK;
                    self->target_range = 0;
                    self->step = 2;
                    resident_sound_play(g_sound, 1, 0, 0, 0x7F, 0x40, 0);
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
                ((BattleCamera*)self->camera)->set_camera_mode(0xB, 1);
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

                        if (other != 0 && !other->is_down() && !is_out_of_battle((const BattleObjectB84*)other) &&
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
            self->arrows->is_hidden = 1;

            if (result >= 0)
            {
                if (result == TARGET_RESULT_CANCELED)
                {
                    self->is_item_target_chosen = 0;
                    ((BattleCamera*)self->camera)->set_camera_mode(7, 1);
                }
                else
                {
                    self->is_item_target_chosen = 1;
                }

                self->is_selecting_item_target = 0;
                self->arrows->is_hidden = 0;
            }
        }

        if (g_battle->app->menu->step == 0)
        {
            ((BattleCamera*)self->camera)->set_camera_mode(0, 1);
            BattleCamera* camera = self->camera;
            camera->speed = 1.0f;
            camera->max_speed = 0;
            camera->acceleration = 0;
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
            BattleTutorial* tutorial = g_battle->app->tutorial;

            if (result == TARGET_RESULT_CANCELED || (tutorial != 0 && tutorial->awaited_action == 5))
            {
                if (tutorial != 0 && tutorial->awaited_action == 5)
                {
                    tutorial->awaited_action = 0;
                }

                ((BattleCamera*)self->camera)->set_camera_mode(7, 1);
            }
            else if (result != TARGET_RESULT_MENU_OPENED)
            {
                member = (BattlePlayerActor*)self->characters->actors[g_battle->status->controlled_member];

                if (!member->func_00297650())
                {
                    ((BattleCamera*)self->camera)->set_camera_mode(3, 1);
                    BattleCamera* camera = self->camera;
                    camera->speed = 1.0f;
                    camera->max_speed = 110.0f;
                    camera->acceleration = 35.0f;
                }

                if (tutorial != 0 && tutorial->awaited_action == 9)
                {
                    tutorial->awaited_action = 0;
                }

                if (result == TARGET_RESULT_CHOSEN)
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
        BattleTutorial* tutorial = g_battle->app->tutorial;

        if (tutorial == 0 || !(tutorial->flags & 0x20))
        {
            LibCharacterEquipment* equipment = (LibCharacterEquipment*)self->characters->actors[g_battle->status->controlled_member]->get_equipment();
            s32 strategy = equipment->battle_strategy;
            s32 previous_strategy = equipment->previous_battle_strategy;
            resident_sound_play(g_sound, 1, 0, 0, 0x7F, 0x40, 0);

            if (strategy == 5)
            {
                if (previous_strategy == 5)
                {
                    equipment->battle_strategy = 0;
                }
                else
                {
                    equipment->battle_strategy = previous_strategy;
                }
            }
            else
            {
                equipment->previous_battle_strategy = strategy;
                equipment->battle_strategy = 5;
            }
        }

        if (tutorial != 0 && tutorial->awaited_action == 4)
        {
            tutorial->awaited_action = 0;
        }

        note_player_input();
    }
}

/**
 * @brief Close the battle's gauges, markers and menu when the fight ends. A full bonus gauge is lost when the party
 *        escaped.
 * @param self Battle kernel.
 */
void close_battle_interface(BattleKernel* self)
{
    g_battle->app->radar->is_closing = 1;
    BattleCooldownIcons* cooldown_icons = g_battle->app->cooldown_icons;
    cooldown_icons->is_closing = 1;

    if (cooldown_icons->unke0 < 2)
    {
        cooldown_icons->unke0 = 2;
    }

    bool is_bonus_lost = 0;

    if ((g_battle->status->unk07 & 7) == BATTLE_OUTCOME_ESCAPED)
    {
        LibProtectedValues* bonus_values = g_battle->bonus_values;

        if (bonus_values->get_large_value() >= 0x1900 && g_battle->status->unk08_bits.has_bonus_gauge != 0)
        {
            bonus_values->set_large_value(0);
            bonus_values->set_small_value(0);
            bonus_values->set_checked_word(0);
            is_bonus_lost = 1;
        }
    }

    BattleBonusGauge* bonus_gauge = g_battle->app->bonus_gauge;

    if (bonus_gauge != 0)
    {
        if (is_bonus_lost)
        {
            bonus_gauge->is_closing = 1;
            bonus_gauge->close_delay = 70.0f;
        }
        else
        {
            bonus_gauge->is_closing = 1;
        }
    }

    BattleHitCounter* hit_counter = g_battle->app->hit_counter;
    hit_counter->is_closing = 1;

    if (hit_counter->step < 2)
    {
        hit_counter->step = 2;
    }

    g_battle->app->distance_panel->is_closing = 1;
    BattleMenuControl* menu = g_battle->app->menu;

    if (menu != 0)
    {
        lib_object_detach_owner(menu);
        menu->destroy();
    }

    if (self->selector != 0)
    {
        lib_object_detach_owner(self->selector);
        self->selector->destroy();
        self->selector = 0;
    }

    if (self->target_marker != 0)
    {
        lib_object_detach_owner(self->target_marker);
        self->target_marker->destroy();
        self->target_marker = 0;
    }

    if (self->member_marker != 0)
    {
        lib_object_detach_owner(self->member_marker);
        self->member_marker->destroy();
        self->member_marker = 0;
    }

    if (self->arrows != 0)
    {
        lib_object_detach_owner(self->arrows);
        self->arrows->destroy();
        self->arrows = 0;
    }

    FlushCache(0);
}

/** @brief Construct the popups with an empty list. */
inline BattleWordPopups::BattleWordPopups()
{
    type_id = 0x4011;
    create_screen_packets(0xC0);
    opacity = 1.0f;
    memset(popups, 0, sizeof(popups));
    init_sprite_tag(&sprite_tag);
}

/**
 * @brief Point the cursor at a character, unless either of them is missing.
 * @param cursor Cursor.
 * @param member Character to point at.
 * @param target Object the cursor follows.
 */
static inline void point_at(BattleTargetCursor* cursor, BattleActor* member, BattleActor* target)
{
    if (member != 0 && target != 0)
    {
        cursor->cursor_step = 1;
        cursor->gauge_step = 1;
        cursor->owner = (s32)member;
        cursor->target = (s32)target;
    }
}

/**
 * @brief Create the battle's gauges, markers and target selector, and give the player a first target.
 * @param kernel Battle kernel.
 */
void create_battle_interface(void* kernel)
{
    BattleKernel* self = (BattleKernel*)kernel;
    self->selector = new (502, g_kernel_cpp_name) BattleTargetSelector;
    self->target_marker = new (503, g_kernel_cpp_name) BattleTargetCursor;
    self->member_marker = new (504, g_kernel_cpp_name) BattleActorMarker;
    self->arrows = new (505, g_kernel_cpp_name) BattleDirectionArrows;
    BattleMemberPanels* member_panels = new (508, g_kernel_cpp_name) BattleMemberPanels;

    g_battle->app->member_panels = member_panels;
    member_panels->object_kind |= 4;
    BattleDamageNumbers* damage_numbers = new (513, g_kernel_cpp_name) BattleDamageNumbers;

    g_battle->app->damage_numbers = damage_numbers;
    BattleTechniqueName* technique_name = new (517, g_kernel_cpp_name) BattleTechniqueName;

    BattleBonusGauge* bonus_gauge = 0;
    g_battle->app->technique_name = technique_name;

    if (g_battle->status->unk08_bits.has_bonus_gauge != 0)
    {
        bonus_gauge = new (532, g_kernel_cpp_name) BattleBonusGauge;
        g_battle->app->bonus_gauge = bonus_gauge;
    }

    BattleWordPopups* word_popups = new (537, g_kernel_cpp_name) BattleWordPopups;
    g_battle->app->word_popups = word_popups;
    BattleHitCounter* hit_counter = new (541, g_kernel_cpp_name) BattleHitCounter;
    g_battle->app->hit_counter = hit_counter;
    ((LibUpdateList*)g_renderer)->append_node(damage_numbers, -1);
    ((LibUpdateList*)g_renderer)->append_node(self->member_marker, -1);
    ((LibUpdateList*)g_renderer)->append_node(self->selector, -1);
    ((LibUpdateList*)g_renderer)->append_node(hit_counter, -1);
    ((LibUpdateList*)g_renderer)->append_node(self->target_marker, -1);
    ((LibUpdateList*)g_renderer)->append_node(self->arrows, -1);
    ((LibUpdateList*)g_renderer)->append_node(word_popups, -1);
    ((LibUpdateList*)g_renderer)->append_node(technique_name, -1);

    if (bonus_gauge != 0)
    {
        ((LibUpdateList*)g_renderer)->append_node(bonus_gauge, -1);
    }

    ((LibUpdateList*)g_renderer)->append_node(member_panels, -1);

    BattleActor* member = self->characters->actors[g_battle->status->controlled_member];
    find_nearest_actor(self->characters, member, &self->target, (u8)2);
    point_at(self->target_marker, member, self->target);
    ((BattlePlayerActor*)member)->selected_target = self->target;

    for (s32 i = 0; i < 11; i++)
    {
        BattleActor* other = self->characters->actors[i];

        if (other != 0 && other->is_enemy != 1 && !other->is_down())
        {
            g_battle->app->result_actor = other;
        }
    }
}

/**
 * @brief End the battle step by step: close the interface, show the result, fade the screen out and release the
 *        enemies, the magic and the effects.
 * @param kernel Battle kernel.
 */
void update_battle_ending(void* kernel)
{
    BattleScreenFadeSettings fade_settings;
    BattleKernel* self = (BattleKernel*)kernel;
    u32 step = self->step;

    switch (step)
    {
    case 2:
    case 1:
    case 0:
        self->step = step + 1;
        break;
    case 3:
        s32 is_versus = 0;

        if (self->is_interface_closed == 0)
        {
            close_battle_interface(self);
            self->is_interface_closed = 1;
        }

        self->battle_end = new (392, g_kernel_cpp_name) BattleEnd;

        if (self->battle_end != 0)
        {
            if (g_battle->dying_boss_count <= 0)
            {
                g_battle->status->phase = 6;
            }

            g_update_list->append_node(self->battle_end, -1);
            self->step++;
            return;
        }

        break;
    case 4:
        if (g_battle->status->phase >= 8)
        {
            BattleScreenFade* fade = new (405, g_kernel_cpp_name) BattleScreenFade(10);

            if (fade != 0)
            {
                fade_settings.blend_mode = 2;
                fade_settings.start_color = 0;
                fade_settings.end_color = 0x80000000;
                fade_settings.start_delay = 0;
                fade_settings.fade_in_time = g_battle->status->end_fade_time;
                fade_settings.fade_out_time = 0;
                fade_settings.hold_time = 0;
                fade_settings.end_delay = 0;
                fade_settings.skips_fade_in = 0;

                if (fade->start(&fade_settings, 0xFFFC30, 1) != 0)
                {
                    ((LibUpdateList*)g_renderer)->append_node(fade, -1);
                }
                else
                {
                    delete fade;
                    fade = 0;
                }

                self->screen_fade = fade;
                self->step++;
                return;
            }
        }

        break;
    case 5:
        BattleCamera* camera = self->camera;
        float display_scale = camera->display_scale;
        display_scale += 0.04f * static_cast<float>(g_battle->frame_ticks);

        if (!(display_scale <= 1.0f))
        {
            display_scale = 1.0f;
        }

        camera->display_scale = display_scale;

        if (self->screen_fade->is_finished != 0)
        {
            camera->display_scale = 1.0f;
            g_battle->status->phase = 9;
            BattleStatus* status = g_battle->status;
            status->requested_pause_flags |= 1;
            g_battle->app->display->set_output(0, 0);
            g_battle->app->effects->remove_pool(4);
            BattleScreenFade* finished_fade = self->screen_fade;

            if (finished_fade != 0)
            {
                lib_object_detach_owner(finished_fade);
                self->screen_fade->destroy();
                self->screen_fade = 0;
            }

            self->step++;
            return;
        }

        break;
    case 6:
        if (g_battle->app->magic->are_scripts_idle() != 0)
        {
            self->step++;
            return;
        }

        break;
    default:
        for (s32 i = 0; i < 2; i++)
        {
            if (destroy_next_actor(self->characters) == 0)
            {
                for (s32 j = 0; j < 4; j++)
                {
                    void* enemy_file = (void*)g_battle->status->enemy_file_allocations[j];

                    if (enemy_file != 0)
                    {
                        resident_queue_allocation_release(g_resident_release_queues, enemy_file);
                    }
                }

                BattleMagicManager* magic = g_battle->app->magic;

                if (magic != 0)
                {
                    lib_object_detach_owner(magic);
                    magic->destroy();
                }

                g_battle->app->effects->check_leaks();
                BattleEffectManager* effects = g_battle->app->effects;
                effects->is_accepting = 0;
                effects->remove_all();
                self->step = 0;
                self->phase++;
                return;
            }
        }

        break;
    }
}

/**
 * @brief Read the application of a battle.
 * @param battle Battle.
 * @return Application.
 */
static inline const BattleApp* app_of(const BattleState* battle)
{
    return battle->app;
}

/** @brief Read the controller and run the phase the battle is in: set up, fight, end and release. */
void BattleKernel::update()
{
    const BattlePad* pad = &g_battle->pads->pads[0];
    held_buttons = pad->held & pad->button_mask;
    const BattlePad* pad2 = &g_battle->pads->pads[0];
    pressed_buttons = pad2->pressed & pad2->button_mask;
    const BattlePads* pads = g_battle->pads;

    if (pads->pads[0].sticks_disabled != 0)
    {
        sticks.right_x = 0;
        sticks.right_y = 0;
        sticks.left_x = 0;
        sticks.left_y = 0;
    }
    else
    {
        sticks.right_x = pads->pads[0].right_x;
        sticks.right_y = pads->pads[0].right_y;
        sticks.left_x = pads->pads[0].left_x;
        sticks.left_y = pads->pads[0].left_y;
    }

    BattleState* battle = g_battle;
    s32 flags = status_of(battle)->pause_flags;

    if (flags & 8)
    {
        return;
    }

    switch (phase)
    {
    case 0:
        create_battle_interface(this);
        printf(g_battle_start_text);
        g_battle->status->phase = 4;
        phase++;
        break;
    case 1:
    {
        if (!(flags & 3))
        {
            battle->status->battle_frames = status_of(battle)->battle_frames + 1;
        }

        if (are_buffers_allocated == 0 && g_battle->app->unk202 != 0)
        {
            void* old_heap = resident_exchange_allocation_heap(g_field_allocation_heap);
            u8* spacer = new (225, g_kernel_cpp_name) u8[0x14000];

            for (s32 i = 0; i < 32; i++)
            {
                BattleApp* app = g_battle->app;
                app->unk33c[i] = new (227, g_kernel_cpp_name) u8[0x10000];
            }

            operator delete(spacer);
            resident_exchange_allocation_heap(old_heap);

            if (g_battle->app->packet_heap != 0)
            {
                void* field_heap = resident_exchange_allocation_heap(g_battle->app->packet_heap);
                u8* spacer1 = new (236, g_kernel_cpp_name) u8[0x100000];
                u8* spacer2 = new (237, g_kernel_cpp_name) u8[0x80000];
                u8* spacer3 = new (238, g_kernel_cpp_name) u8[0x80000];

                for (s32 i = 0; i < 32; i++)
                {
                    BattleApp* app = g_battle->app;
                    app->unk3bc[i] = new (240, g_kernel_cpp_name) u8[0x40000];
                }

                operator delete(spacer1);
                operator delete(spacer2);
                operator delete(spacer3);
                resident_exchange_allocation_heap(field_heap);
            }

            void* low_spacer = malloc(0xC0000);

            for (s32 i = 0; i < 32; i++)
            {
                BattleApp* app = g_battle->app;
                app->unk43c[i] = (void*)app->allocate_low_block(0x40000, 0x80);
            }

            free(low_spacer);
            are_buffers_allocated = 1;
        }

        bool opened = false;

        if (!(g_battle->status->pause_flags & 0x21))
        {
            s32 gauge = g_battle->bonus_values->get_large_value();

            if (gauge >= 0x1900 && gauge_value != gauge && g_battle->status->unk08_bits.has_bonus_gauge != 0)
            {
                BattleBonusAnnouncement* announcement = new (268, g_kernel_cpp_name) BattleBonusAnnouncement;

                if (announcement != 0)
                {
                    init_bonus_announcement((Battle242570Object5*)announcement, 1);
                    ((LibUpdateList*)g_renderer)->append_node(announcement, -1);
                    opened = true;
                    ignore_held_attacks(this);
                }
            }

            gauge_value = gauge;
        }

        if (g_battle->status->phase >= 5 || battle_check_outcome(this))
        {
            g_battle->status->phase = 5;

            if (!opened && !(status_of(g_battle)->pause_flags & 0x20))
            {
                g_battle->status->requested_pause_flags &= 0xCD;
                step = 0;
                phase++;
            }
        }
        else
        {
            update_battle_control(this);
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
        update_battle_ending(this);
        break;
    case 3:
        step++;

        if (step >= 5 && app_of(g_battle)->pending_release_count <= 0)
        {
            g_battle->app->stage_holder->destroy_stage();
            step = 0;
            phase++;
        }

        break;
    default:
        if (app_of(g_battle)->field_file_reader->is_finished)
        {
            LibListObject* debug_scene = (LibListObject*)g_battle->app->debug_scene;

            if (debug_scene != 0)
            {
                lib_object_detach_owner(debug_scene);
                debug_scene->destroy();
            }

            lib_object_detach_owner(this);
            destroy();
            g_battle->status->phase = 10;
            return;
        }

        break;
    }

    if (g_battle->status->phase >= 9)
    {
        if (has_shutdown_timed_out == 0)
        {
            shutdown_time++;

            if (shutdown_time >= 360)
            {
                g_battle->app->display->set_output(1, 0);
                g_battle->app->display->set_clear_color(0x81, 0, 0, 0x60);
                g_battle->app->debug_keys->is_always_enabled = 1;
                has_shutdown_timed_out = 1;
            }
        }
        else
        {
            char text[0x80];
            g_screen_text->print(g_battle_timeout_text);
            sprintf(text, g_main_game_st_format, g_battle->status->phase);
            g_screen_text->print(text);
            sprintf(text, g_kernel_st_format, phase, step, selection_step, unk9c);
            g_screen_text->print(text);
        }
    }
}

/** @brief Clear the kernel and copy the button layout from the system settings. */
BattleKernel::BattleKernel()
{
    phase = 0;
    step = 0;
    selection_step = 0;
    unk9c = 0;
    memset(&sticks, 0, sizeof(sticks));
    clear_vector((LibVector4*)&unk30);
    characters = g_battle->app->characters;
    camera = g_battle->app->camera;
    selector = 0;
    target_marker = 0;
    member_marker = 0;
    target = 0;
    item_target = 0;
    selection_kind = 0xFF;
    target_range = 0;
    idle_time = 0;
    unk80 = 0;
    escape_view_time = 0;
    ignore_held_attacks(this);
    can_switch_member = 1;
    is_selecting_item_target = 0;
    can_open_menu = 1;
    is_strategy_page_open = 0;
    is_interface_closed = 0;
    uses_stick = 0;
    has_attacked = 0;
    LibSystemSettings* settings = g_battle->settings;
    attack_buttons[0] = settings->confirm_buttons;
    attack_buttons[1] = settings->cancel_buttons;
    menu_buttons = settings->alternate_buttons;
    target_buttons = settings->extra_buttons;
    previous_member_buttons = settings->unk08[0];
    next_member_buttons = settings->unk08[1];
    unkf0 = settings->unk08[2];
    unkf2 = settings->unk08[3];
    escape_view_step = 0;
    gauge_value = g_battle->bonus_values->get_large_value();
    shutdown_time = 0;
    has_shutdown_timed_out = 0;
    are_buffers_allocated = 0;
}
