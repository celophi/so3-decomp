#include "overlays/3454-00/interface/battle_kernel.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3454-00/battle_tutorial.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/battle_magic_manager.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/interface/battle_end.h"
#include "overlays/3454-00/interface/bonus_announcement.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/interface/field_forward_read.h"
#include "overlays/3454-00/interface/screen_mask.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/system/SelectTarget.h"
#include "overlays/3454-00/system/versus_result.h"
#include "overlays/3454-00/system/versus_timer.h"
#include "overlays/3454-00/battle_items.h"

class BattleActor;

struct BattleMotionPlayer;
class BattlePlayerActor;

struct Battle20EFD0Object3;
struct Battle20EFD0Object8;
struct Battle20EFD0Object9;
struct Battle21F1B0Object6;
struct Battle242570Object5;
class Battle2A0720Object4;
struct BattleObjectB84;

extern u8 D_1B60F8[4];
extern u8 D_1B60FC[4];
extern u8 D_3DC9C0[];

s32 func_004081D0(s32 value0);

/** Pack a corner given in fixed-point units. */
#define PACK_WINDOW_POSITION(x, y) ((s64)(x) | (s64)(y) << 16 | (s64)0xFFF43D << 32)

/** Mix one channel of two packed colors, eighteen steps apart. */
#define MIX_CHANNEL(from, to, shift, step) (((*(from) >> (shift)) & 0xFF) + (step) * (s32)(((*(to) >> (shift)) & 0xFF) - ((*(from) >> (shift)) & 0xFF)) / 18)

struct Battle20EFD0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle20EFD0Pad
{
    u8 unk00[0x20];
    s32 unk20;
    s32 unk24;
    u8 unk28[0x1C];
};

struct Battle20EFD0Object
{
    Battle20EFD0Pad* unk00;
    u8 unk04[0x14];
    Battle20EFD0Object8* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle20EFD0ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x37];
    s32 unk64;
    Battle20EFD0Object9* unk68;
    u8 unk6c[0x4];
    Battle20EFD0Object3* unk70;
};

/** Test whether a character can't be picked: a fallen enemy, or a fallen ally while the manager allows them. */
#define IS_SKIPPED(character)                                                                                                                                  \
    ((battle_get_side((BattleActor*)character, 0) == 1 ||                                                                                                      \
      (((Battle20EFD0Object*)g_battle)->unk2c_bits.bit7 != 0 && battle_get_side((BattleActor*)character, 0) == 0)) &&                                          \
     ((BattleActor*)character)->is_down())

/**
 * @brief Read the newly pressed buttons of a controller.
 * @param manager Battle manager.
 * @param port Controller number.
 * @return Button bits.
 */
static inline s32 pressed_buttons(const Battle20EFD0Object* manager, s32 port)
{
    return manager->unk00[port].unk20 & manager->unk00[port].unk24;
}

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

/**
 * @brief Darken the screen behind the versus pause.
 * @param self Pause of a versus battle; it keeps the fade, or 0 when it could not be made.
 */
void create_pause_fade(BattleVersusPause* self)
{
    BattleScreenFadeSettings settings;
    BattleScreenFade* allocated = new (0) BattleScreenFade(10);
    BattleScreenFade* fade = allocated;

    if (fade != 0)
    {
        settings.start_color = 0x42000000;
        settings.blend_mode = 2;
        settings.end_color = 0x68000000;
        settings.start_delay = 0;
        settings.fade_in_time = 600.0f;
        settings.fade_out_time = 0;
        settings.hold_time = -1.0f;
        settings.end_delay = 0;
        settings.skips_fade_in = 0;

        if (fade->start(&settings, 0xFFF861, 2) != 0)
        {
            ((LibRenderer*)g_renderer)->insert_node_after(g_renderer, fade, -1);
        }
        else
        {
            delete fade;

            fade = 0;
        }
    }

    self->fade = fade;
}

/**
 * @brief Read the frame time of the battle clock.
 * @param battle Battle state.
 * @return Frame time in ticks.
 */
static inline float ticks_of(const BattleState* battle)
{
    return battle->frame_ticks;
}

/**
 * @brief Return the buttons of a mask that went down on a pad.
 * @param mask Buttons to look for.
 * @param index Pad index.
 * @param pads Pads.
 * @return Button bits.
 */
static inline s32 pressed_buttons(s32 mask, s32 index, const BattlePads* pads)
{
    return pads->pads[index].pressed & pads->pads[index].button_mask & mask;
}

/**
 * @brief Return the held buttons of a pad.
 * @param pads Pads.
 * @param index Pad index.
 * @return Button bits.
 */
static inline s32 held_buttons(const BattlePads* pads, const s32& index)
{
    return pads->pads[index].held & pads->pads[index].button_mask;
}

/**
 * @brief Check whether any button of a mask is set.
 * @param mask Buttons to look for.
 * @param buttons Button bits.
 * @return Whether one of them is set.
 */
static inline bool has_button(s32 mask, s32 buttons)
{
    return (buttons & mask) != 0;
}

/**
 * @brief Return how far a fade moves this frame.
 * @param ticks Frame time in ticks.
 * @param speed Speed per tick.
 * @return Distance.
 */
static inline float fade_step(const float ticks, float speed)
{
    return speed * ticks;
}

/**
 * @brief Forget how long a player's attack buttons were held, and ignore them until they are released.
 * @param app Battle app.
 * @param player Player, 0 or 1.
 */
static inline void ignore_held_attacks(BattleApp* app, s32 player)
{
    BattleKernel* kernel = app->kernel;
    float (*all_times)[2] = kernel->attack_hold_times;
    u8(*all_flags)[2] = kernel->is_attack_handled;
    float* times = all_times[player];
    u8* flags = all_flags[player];

    for (s32 i = 0; i < 2; i++)
    {
        times[i] = 0.0f;
        flags[i] = 0;
    }

    kernel->waits_for_release[player] = 1;
}

/**
 * @brief Run the pause of a versus battle: wait for a player to pause, show the blinking texts, then resume, or quit
 *        when the player keeps the cancel button held for 50 ticks.
 * @param self Pause of a versus battle.
 */
void update_versus_pause(BattleVersusPause* self)
{
    if (g_battle->status->pause_flags & 8)
    {
        return;
    }

    if (g_battle->status->phase >= 5)
    {
        lib_object_detach_owner(self);
        self->destroy();
        return;
    }

    switch (self->step)
    {
    case 0:
    {
        self->player = -1;
        s32 count = g_battle->unk2d_bits.player_count >= 2 ? 2 : 1;

        for (s32 i = 0; i < count; i++)
        {
            if (pressed_buttons(self->pause_buttons | 8, i, g_battle->pads))
            {
                self->player = i;
            }
        }

        if (self->player >= 0)
        {
            g_battle->status->requested_pause_flags |= 1;
            g_field_runtime->updates_enabled = 0;
            ignore_held_attacks(g_battle->app, self->player);
            create_pause_fade(self);
            resident_sound_play(g_sound, 0xE, 0, 0, 0x7F, 0x40, 0);
            self->blink_step = 0;
            self->blink_time = 0.0f;
            self->label_alpha = 128.0f;
            self->quit_hold_time = 0.0f;
            self->step++;
        }

        break;
    }

    case 1:
    {
        void* container = g_battle->app->layers[LAYER_MIDDLE];

        if (container != 0)
        {
            for (s32 i = 0; i < 2; i++)
            {
                LibTextWidget* label = new (0) LibTextWidget;

                if (label != 0)
                {
                    label->init_resource_rectangle(-512.0f, -60.0f + i * 60, 0.0f, 0.0f, g_battle->status->battle_messages, i + 0x13, 1);
                    label->unk88 = 1.0f;
                    label->needs_redraw = 1;
                    lib_container_attach_widget((LibContainer*)container, label);
                    self->labels[i] = label;
                }
            }
        }

        self->step++;
        break;
    }

    case 2:
    {
        switch (self->blink_step)
        {
        case 0:
            self->blink_time += ticks_of(g_battle);

            if (!(self->blink_time <= 75.0f))
            {
                self->blink_time = 0.0f;
                self->blink_step++;
            }

            break;
        case 1:
            self->label_alpha -= fade_step(g_battle->frame_ticks, 16.0f);

            if (self->label_alpha <= 0.0f)
            {
                self->label_alpha = 0.0f;
                self->blink_step++;
            }

            break;
        case 2:
            self->blink_time += ticks_of(g_battle);

            if (!(self->blink_time <= 25.0f))
            {
                self->blink_time = 0.0f;
                self->blink_step++;
            }

            break;
        default:
            self->label_alpha += fade_step(g_battle->frame_ticks, 13.0f);

            if (!(self->label_alpha < 128.0f))
            {
                self->label_alpha = 128.0f;
                self->blink_step = 0;
            }

            break;
        }

        LibTextWidget* shown = self->labels[0];

        if (shown != 0)
        {
            shown->draw_alpha = self->label_alpha;
            shown->needs_redraw = 1;
        }

        if (has_button(g_battle->settings->cancel_buttons, held_buttons(g_battle->pads, self->player)))
        {
            self->quit_hold_time += g_battle->frame_ticks;
        }
        else
        {
            self->quit_hold_time = 0.0f;
        }

        bool closing = false;
        s32 quit;

        if (!(self->quit_hold_time < 50.0f))
        {
            quit = closing = true;
        }
        else if ((self->pause_buttons | 8) & pressed_buttons(g_battle->pads, self->player))
        {
            closing = true;
            quit = 0;
        }

        if (closing)
        {
            BattleScreenFade* fade = self->fade;

            if (fade != 0 && fade != 0)
            {
                lib_object_detach_owner(fade);
                self->fade->destroy();
                self->fade = 0;
            }

            g_field_runtime->updates_enabled = 1;
            g_battle->status->requested_pause_flags &= ~1;

            for (s32 i = 0; i < 2; i++)
            {
                LibTextWidget* label = self->labels[i];

                if (label != 0)
                {
                    resident_enqueue_object(g_resident_release_queues, label);
                    self->labels[i] = 0;
                }
            }

            if (quit != 0)
            {
                g_battle->unk2d_bits.is_versus_quit = 1;
                g_battle->status->unk07_bits.outcome = BATTLE_OUTCOME_NO_WINNER;
                g_battle->status->phase = 6;
                resident_sound_play(g_sound, 2, 0, 0, 0x7F, 0x40, 0);
            }

            ignore_held_attacks(g_battle->app, self->player);
            self->step++;
        }

        break;
    }

    default:
        self->step = 0;
        break;
    }
}

/**
 * @brief Destroy the versus pause with its two texts and its fade.
 */
BattleVersusPause::~BattleVersusPause()
{

    for (s32 i = 0; i < 2; i++)
    {
        void* label = labels[i];

        if (label != 0)
        {
            resident_enqueue_object(g_resident_release_queues, label);
        }
    }

    BattleScreenFade* shown_fade = fade;

    if (shown_fade != 0)
    {
        lib_object_detach_owner(shown_fade);
        fade->destroy();
        fade = 0;
    }
}

/** @brief Construct the versus pause, waiting for a player to press start or the menu button. */
BattleVersusPause::BattleVersusPause()
{
    step = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    labels[0] = 0;
    labels[1] = 0;
    fade = 0;
    pause_buttons = g_battle->settings->alternate_buttons;
}

/**
 * @brief Forget how long a player's attack buttons were held, and ignore them until they are released.
 * @param kernel Battle kernel.
 * @param player Player, 0 or 1.
 */
static inline void clear_attack_input(BattleKernel* kernel, s32 player)
{
    for (s32 i = 0; i < 2; i++)
    {
        kernel->attack_hold_times[player][i] = 0;
        kernel->is_attack_handled[player][i] = 0;
    }

    kernel->waits_for_release[player] = 1;
}

/**
 * @brief Forget how long a player's attack buttons were held, and ignore them until they are released.
 * @param kernel Battle kernel.
 * @param player Player, 0 or 1.
 */
void reset_attack_input(BattleKernel* kernel, s32 player)
{
    clear_attack_input(kernel, player);
}

/** Values of one slot; each is an array with an entry per slot. */

s32 select_slot_ability(void* object0, u8 value1, s32 value2, s32 value3);

void press_player_buttons(void* object0, u8 value1);

struct Battle21CC20Slot
{
    u8 unk00[0x74];
    s32 skill;
    u8 unk78[0x14];
    s32 held;
    u8 unk90[0x4];
    s32 pressed;
};

/**
 * @brief Return a slot's values.
 * @param self Object.
 * @param offset Slot number times four.
 * @return Slot values.
 */
static inline const Battle21CC20Slot* slot_at(const BattleKernel* self, s32 offset)
{
    return (const Battle21CC20Slot*)((const u8*)self + offset);
}

/**
 * @brief Test a button mask.
 * @param mask Buttons of a slot.
 * @param buttons Buttons that are down.
 * @return Whether they share a button.
 */
static inline bool has_button_21CC20(s32 mask, s32 buttons)
{
    return (mask & buttons) != 0;
}

/**
 * @brief Return the flag of a slot.
 * @param flags Flags, one per slot.
 * @param slot Slot number.
 * @return Flag.
 */
static inline u8* flag_at(u8* flags, s32 slot)
{
    return &flags[slot];
}

/**
 * @brief Turn a player's light and heavy attack buttons into short and long presses and hand them to the actor. A
 *        button held for less than 11 frames counts as short when it is released.
 * @param self Battle kernel.
 * @param slot Player, 0 or 1.
 * @param actor Actor the player controls.
 */
void handle_attack_buttons(BattleKernel* self, s32 slot, BattlePlayerActor* actor)
{
    // TODO: I guessed the byte offset; indexing the arrays gives other registers.
    s32 offset = slot * 4;

    if (*(s32*)(offset + (u8*)self->held_buttons) & (self->attack_buttons[0] | self->attack_buttons[1]))
    {
        BattleTrophies* trophies = g_battle->status->trophies;

        if (trophies != 0 && trophies->is_disabled == 0)
        {
            trophies->unk16 = 1;
        }
    }

    if (self->waits_for_release[slot] != 0 && (*(s32*)(offset + (u8*)self->held_buttons) & (self->attack_buttons[0] | self->attack_buttons[1])))
    {
        return;
    }

    self->waits_for_release[slot] = 0;
    self->has_attacked[slot] = 0;
    u8* used = flag_at(self->has_attacked, slot);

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

        float held = self->attack_hold_times[slot][i];

        if (has_button_21CC20(slot_at(self, offset)->held, buttons))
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

            if (select_slot_ability(actor, flags, slot_at(self, offset)->skill, 0) == 3 && (has_button_21CC20(slot_at(self, offset)->pressed, buttons)))
            {
                if (i == 0)
                {
                    self->is_attack_handled[slot][i] = 1;
                    held = 0.0f;
                    flags |= 1;
                }
                else
                {
                    self->is_attack_handled[slot][i] = 1;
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
            if (!(held < 1.0f) && held <= 11.0f && (self->is_attack_handled[slot][i] == 0 || (has_button_21CC20(slot_at(self, offset)->pressed, buttons))))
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

            self->is_attack_handled[slot][i] = 0;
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

        self->attack_hold_times[slot][i] = held;

        if (flags)
        {
            BattleTutorial* prompt = g_battle->app->tutorial;

            if (prompt != 0 && prompt->awaited_action == 9 && (flags & 3))
            {
                prompt->awaited_action = 0;
            }

            actor->selected_target = (BattleActor*)self->targets[slot];
            press_player_buttons(actor, flags);
            *used = 1;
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
    self->camera->turn_by_yaw((FieldVec4A*)&direction);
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
 * @brief Read the status flags of a character record.
 * @param record Character record.
 * @return Status flags, or 5 when the record's checksum is wrong.
 */
static inline s32 status_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    return record->encoded_flags ^ 0x7DE3F7E3;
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
 * @brief Move an actor by a player's stick or direction buttons, and start a dodge when the player asks for one.
 * @param self Battle kernel.
 * @param index Player, 0 or 1.
 * @param actor Actor the player controls.
 */
void handle_movement_input(BattleKernel* self, s32 index, BattleActor* actor)
{
    u8 state = actor->state;

    if ((state == 0 || state == 4) && (actor->is_blocked != 0 || actor->is_on_ground != 0 || actor->motion_player.sets_height()))
    {
        if (!(status_flags(actor->record) & 0x10))
        {
            FieldVec4A direction;
            bool analog;
            BattleState* battle = g_battle;
            float strength = 0.0f;
            reset_direction(&direction);
            BattleTutorial* tutorial = battle->app->tutorial;

            if (tutorial == 0 || !(tutorial->flags & 1))
            {
                s32 stick_x = self->sticks[index].left_x;
                s32 stick_y = self->sticks[index].left_y;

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
                        clear_vector((LibVector4*)&direction);
                        direction.w = 1.0f;
                    }
                    else
                    {
                        self->has_moved[index] = 1;
                    }

                    analog = true;
                }
                else
                {
                    if (self->held_buttons[index] & 0x80)
                    {
                        direction.x = -1.0f;
                    }

                    if (self->held_buttons[index] & 0x20)
                    {
                        direction.x = 1.0f;
                    }

                    if (self->held_buttons[index] & 0x10)
                    {
                        direction.z = 1.0f;
                    }

                    if (self->held_buttons[index] & 0x40)
                    {
                        direction.z = -1.0f;
                    }

                    if (self->held_buttons[index] & 0xF0)
                    {
                        self->has_moved[index] = 1;
                        strength = 1.0f;
                    }

                    analog = false;
                }

                if (direction.x != 0.0f || direction.z != 0.0f)
                {
                    if (tutorial != 0 && tutorial->awaited_action == 1)
                    {
                        tutorial->awaited_action = 0;
                    }

                    BattleTrophies* trophies = g_battle->status->trophies;

                    if (trophies != 0 && trophies->is_disabled == 0)
                    {
                        trophies->unk16 = 1;
                    }
                }
            }

            s32 dodges_with_stick = (u8)((LibSystemSettings*)g_battle->settings)->unk25_bit1;

            if (state == 0 && ((dodges_with_stick == 0 && (self->held_buttons[index] & 0x100) && (self->pressed_buttons[index] & 0xF0)) ||
                               (dodges_with_stick != 0 && !analog && (u8)self->has_moved[index] != 0)))
            {
                if ((tutorial == 0 || !(tutorial->flags & 0x80)) &&
                    try_dodge(self, (BattleActor*)actor, (FieldVec4A*)&direction))
                {
                    if (tutorial != 0 && tutorial->awaited_action == 2)
                    {
                        tutorial->awaited_action = 0;
                    }

                    BattleTrophies* trophies = g_battle->status->trophies;

                    if (trophies != 0 && trophies->is_disabled == 0)
                    {
                        trophies->unk16 = 1;
                    }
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
    BattleKernel* self2 = self;
    BattleCharacterManager* target7;

    if (self->is_decided != 0)
    {
        return 1;
    }

    bool state6 = 0;
    s32 state4 = 0;
    s32 state3 = 0;
    s32 state5 = 0;
    BattleActor* target2 = 0;
    s32 state2 = 0;
    target7 = self2->characters;

    do
    {
        BattleActor* target = (BattleActor*)target7->actors[0];

        if (target != 0 && !((BattleActor*)target)->is_down())
        {
            s32 state = is_out_of_battle((const BattleObjectB84*)target) & 0xFF;

            if (battle_get_side((BattleActor*)target, 0) == 0)
            {
                target2 = target;
                state4++;

                if (state != 0)
                {
                    state5++;
                }
            }
            else
            {
                state3++;
            }
        }

        state2++;
        target7 = (BattleCharacterManager*)((u8*)target7 + 4);
    } while (state2 < 0xB);

    if (g_battle->unk2c_bits.is_versus != 0)
    {
        if (state4 <= 0)
        {
            BattleStatus* target3 = g_battle->status;
            state6 = 1;
            target3->unk07_bits.outcome = BATTLE_OUTCOME_NO_WINNER;
        }
        else if (state4 <= 1)
        {
            g_battle->status->unk07_bits.outcome = BATTLE_OUTCOME_WON;

            if (target2 != 0)
            {
                g_battle->status->winning_player = target2->controller;
            }

            state6 = 1;
        }
        else
        {
            BattleStatus* target6 = g_battle->status;

            if (target6->time_left <= 0.0f)
            {
                state6 = 1;
                target6->unk07_bits.outcome = BATTLE_OUTCOME_NO_WINNER;
                g_battle->unk2d_bits.is_time_over = 1;
            }
        }
    }
    else
    {
        if (state3 <= 0)
        {
            BattleStatus* target4 = g_battle->status;
            state6 = 1;
            target4->unk07_bits.outcome = BATTLE_OUTCOME_WON;
        }

        if (g_battle->status->unk07_bits.is_escaping != 0 && state5 == state4)
        {
            state6 = 1;
            g_battle->status->unk07_bits.outcome = BATTLE_OUTCOME_ESCAPED;
        }

        if (state4 <= 0)
        {
            state6 = 1;
            g_battle->status->unk07_bits.outcome = BATTLE_OUTCOME_LOST;
        }

        if (g_battle->unk2c_bits.is_tutorial != 0 && g_battle->unk2c_bits.is_tutorial_finished != 0)
        {
            BattleStatus* target5 = g_battle->status;
            state6 = 1;
            target5->unk07_bits.outcome = BATTLE_OUTCOME_NO_WINNER;
        }
    }

    if (state6)
    {
        g_battle->status->requested_pause_flags &= ~0x10;
        self2->is_decided = 1;
    }

    return state6;
}

#pragma inline_depth(4)

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Run the target selector of a player and take over the target when it closes.
 * @param self Battle kernel.
 * @param player Player, 0 or 1.
 * @param member Actor the player controls.
 * @return -1 while the selection runs, then how it ended as a BattleTargetResult.
 */
s32 update_target_selection(BattleKernel* self, s32 player, void* member)
{
    switch (self->selection_steps[player])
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

        self->selectors[player]->start_target_selection(kind, allowed, first_mode, is_mode_fixed, range);
        BattleTargetSelector* selector = self->selectors[player];
        selector->is_active = 1;
        selector->is_packet_ready = 1;
        ((BattleCamera*)self->camera)->set_camera_mode(2, 1);

        if (self->selection_kind == TARGET_SELECTION_ATTACK)
        {
            self->target_side = 0;
        }
        else
        {
            s32 selectable = self->selectable_targets;

            if (selectable & TARGETS_AROUND_USER)
            {
                self->target_side = 0;
            }
            else if ((selectable & (TARGETS_PARTY | TARGETS_ENEMIES)) == (TARGETS_PARTY | TARGETS_ENEMIES))
            {
                self->target_side = 0;
            }
            else if (selectable & TARGETS_PARTY)
            {
                self->target_side = 1;
            }
            else if (selectable & TARGETS_WHOLE_SIDE)
            {
                self->target_side = 0;
            }
            else
            {
                self->target_side = 2;
            }
        }

        self->camera->framed_side = self->target_side;
        self->selection_steps[player]++;
        break;
    case 1:
        if (self->held_buttons[player] & self->target_buttons && g_battle->unk2c_bits.is_versus == 0)
        {
            self->camera->framed_side = 0;
        }
        else if (self->selection_kind != TARGET_SELECTION_VIEW)
        {
            self->camera->framed_side = self->target_side;
        }

        if (self->selection_kind == TARGET_SELECTION_ATTACK)
        {
            BattleTargetSelector* attack_selector = self->selectors[player];
            set_player_target(self, player, (BattleActor*)member, attack_selector->selectable_targets[attack_selector->selected_index], 0);
        }

        if (g_battle->unk2c_bits.is_versus == 0 && self->can_open_menu != 0 && (try_open_menu(self) & 0xFF) == 1)
        {
            BattleTargetSelector* closed_selector = self->selectors[player];
            closed_selector->result = TARGET_RESULT_MENU_OPENED;
            closed_selector->finish_target_selection();
        }

        BattleTargetSelector* open_selector = self->selectors[player];

        if (is_equal(open_selector->is_active, 0))
        {
            s32 result = open_selector->result;

            if (result != TARGET_RESULT_MENU_OPENED)
            {
                s32 finished_kind = self->selection_kind;

                if (finished_kind != TARGET_SELECTION_VIEW)
                {
                    if (finished_kind == TARGET_SELECTION_ITEM && result == TARGET_RESULT_CHOSEN)
                    {
                        set_item_targets((BattlePlayerActor*)member, open_selector->chosen_count, open_selector->chosen_targets);
                    }
                    else
                    {
                        self->item_targets[player] = open_selector->selectable_targets[open_selector->selected_index];
                    }
                }
            }

            self->selection_steps[player] = 0;
            return result;
        }

        break;
    }

    return -1;
}
#pragma pop

/**
 * @brief Change the target of a player and point the target marker at it.
 * @param self Battle kernel.
 * @param player Player, 0 or 1.
 * @param member Actor the player controls.
 * @param new_target New target; the nearest opponent is taken when it is zero or on the member's own side.
 * @param forced Nonzero to update the marker even when the target stays the same.
 */
void set_player_target(BattleKernel* self, s32 player, BattleActor* member, BattleActor* new_target, s32 forced)
{

    if (g_battle->status->phase == 4)
    {
        if (new_target == 0 || battle_get_side(new_target, member) == 0)
        {
            find_nearest_actor(self->characters, member, &new_target, 2);
        }

        BattleActor* current = self->targets[player];

        if (new_target != 0)
        {
            if (current == 0 || current->is_down() || new_target != current || forced != 0)
            {
                self->targets[player] = new_target;

                if (self->selection_kind != TARGET_SELECTION_ATTACK)
                {
                    resident_sound_play(g_sound, 10, 0, 0, 0x7F, 0x40, 0);
                }

                BattleTargetCursor* marker = self->target_markers[player];
                BattleActor* actor = new_target;

                if (member != 0 && actor != 0)
                {
                    if (g_battle->unk2c_bits.is_versus != 0)
                    {
                        if (member->controller == 0)
                        {
                            marker->player_index = 0;
                        }
                        else
                        {
                            marker->player_index = 1;
                        }
                    }

                    marker->cursor_step = 1;
                    marker->gauge_step = 1;
                    marker->owner = (s32)member;
                    marker->target = (s32)actor;
                }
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

extern Battle21DE40Range D_3DCA60[];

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

    if (g_battle->unk2c_bits.is_versus != 0)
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

    if (self->pressed_buttons[0] & self->previous_member_buttons)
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

    if (self->pressed_buttons[0] & self->next_member_buttons)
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
        BattleCharacterManager* party = self->characters;
        BattleActor* member = party->actors[next];
        BattleActorMarker* marker = self->member_marker;
        marker->step = 1;
        marker->timer = 0;
        marker->actor = member;
        resident_sound_play(g_sound, 0, 0, 0, 0x7F, 0x40, 0);
        BattleCamera* camera = self->camera;
        bool followed = false;

        if (status_of(g_battle)->controlled_member == index_of(member))
        {
            followed = true;
        }
        else if (g_battle->status->unk07_bits.is_escaping != 0 && !member->is_down() &&
                 !is_out_of_battle((const BattleObjectB84*)member))
        {
            followed = true;
        }

        if (followed)
        {
            camera->followed_actor = member;
        }

        if (self->step != 1)
        {
            ((BattleCamera*)self->camera)->set_camera_mode((s32)0, (s32)1);
            BattleCamera* view = self->camera;
            view->speed = 1.0f;
            view->max_speed = 0.0f;
            view->acceleration = 0.0f;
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
                if (!(distance <= D_3DCA60[i].limit))
                {
                    first = D_3DCA60[i].unk04;
                    second = D_3DCA60[i].unk08;
                    break;
                }

                i++;
            }

            ((BattleCamera*)self->camera)->set_camera_mode((s32)7, (s32)1);
            BattleCamera* view = self->camera;
            view->speed = 1.0f;
            view->max_speed = first;
            view->acceleration = second;
        }

        BattleActor* old_target = old_member->target;

        if (old_target != 0 && battle_get_side(old_target, 0) == 0)
        {
            u8 old_state = old_member->state;

            if (old_state == 0 || old_state == 8 || old_state == 0x10 || old_state == 4)
            {
                BattleActor* nearest;
                find_nearest_actor(self->characters, old_member, &nearest, 2);
                old_member->target = nearest;
            }
        }

        BattleActor* new_target = member->target;

        if (new_target == 0)
        {
            set_player_target(self, 0, member, 0, 1);
        }
        else
        {
            set_player_target(self, 0, member, new_target, 1);
        }

        clear_attack_input(self, 0);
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
        s32 factor = lib_allocation_factor((ItemCreationAllocationRecord*)record, i) & 0xFFFF;

        if (factor != 0)
        {
            selectable |= func_004081D0(factor);

            for (u32 j = 0; j < 40; j++)
            {
                if (factor == ((Battle21E2C0Object2*)D_3DC9C0)[j].unk00)
                {
                    float factor_range = ((Battle21E2C0Object2*)D_3DC9C0)[j].unk02;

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
    if (self->has_attacked[0] != 0)
    {
        return 0;
    }

    s32 menu_buttons = self->menu_buttons;

    if (menu_buttons != (menu_buttons & self->pressed_buttons[0]))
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

    if (trophies != 0 && trophies->is_disabled == 0)
    {
        trophies->unk16 = 1;
    }

    BattleTutorial* tutorial = g_battle->get_unk18()->tutorial;

    if (tutorial != 0 && tutorial->flags & 0x10)
    {
        return 0;
    }

    BattleStatus* target2 = g_battle->status;
    target2->requested_pause_flags |= 2;
    BattleStatus* target3 = g_battle->status;
    target3->pause_flags |= 2;
    menu->step = 1;
    self->camera->set_camera_mode(7, 1);
    self->idle_time = 0;
    self->step = 1;
    self->attack_hold_times[0][0] = 0;
    self->is_attack_handled[0][0] = 0;
    self->attack_hold_times[0][1] = 0;
    self->is_attack_handled[0][1] = 0;
    self->waits_for_release[0] = 1;
    self->can_open_menu = 0;
    return 1;
}

void press_player_buttons(void* object0, u8 value1);

/**
 * @brief Run the target selection of a player who chooses targets by hand, and attack the target once it is chosen.
 * @param self Battle kernel.
 * @param player Player, 0 or 1.
 * @param member Actor the player controls.
 */
void update_attack_target_selection(BattleKernel* self, s32 player, BattlePlayerActor* member)
{
    s32 result = update_target_selection(self, player, member);

    if (result >= 0)
    {
        BattleTutorial* tutorial = g_battle->app->tutorial;

        if (result == TARGET_RESULT_CANCELED || (tutorial != 0 && tutorial->awaited_action == 5))
        {
            if (tutorial != 0 && tutorial->awaited_action == 5)
            {
                tutorial->awaited_action = 0;
            }

            ((BattleCamera*)self->camera)->set_camera_mode(7, 1);
        }
        else
        {
            if (result == TARGET_RESULT_MENU_OPENED)
            {
                self->is_selecting_target[player] = 0;
                return;
            }

            if (!member->func_00290C00())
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
                member->selected_target = (BattleActor*)self->targets[player];
                press_player_buttons(member, 1);
            }
            else
            {
                member->selected_target = (BattleActor*)self->targets[player];
                press_player_buttons(member, 2);
            }
        }

        self->idle_time = 0;
        self->can_open_menu = 1;
        self->is_selecting_target[player] = 0;
    }
}

/**
 * @brief Advances a timer and starts it over at its limit.
 *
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
 * @brief Run one frame of the fight for the players: loss timers, member switch, movement, attacks, target selection,
 *        camera and menu.
 * @param self Battle kernel.
 */
void update_battle_control(BattleKernel* self)
{
    if (g_battle->status->pause_flags & 0x21)
    {
        return;
    }

    self->has_moved[0] = 0;
    self->has_moved[1] = 0;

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
        s32 count;
        u8 multiplayer = g_battle->unk2c_bits.is_versus;

        if (multiplayer != 0 && g_battle->unk2d_bits.player_count >= 2)
        {
            count = 2;
        }
        else
        {
            count = 1;
        }

        if (multiplayer == 0 && self->is_selecting_target[0] == 0 && self->is_selecting_target[1] == 0)
        {
            handle_member_switch(self);
        }

        u8 busy[2];
        busy[0] = self->is_selecting_target[0];
        busy[1] = self->is_selecting_target[1];

        for (s32 i = 0; i < count; i++)
        {
            BattleActor* member;

            if (multiplayer != 0)
            {
                for (s32 j = 0; j < 0xB; j++)
                {
                    BattleActor* candidate = self->characters->actors[j];

                    if (candidate != 0 && battle_get_side(candidate, 0) == 0 && D_1B60FC[i] == candidate->controller)
                    {
                        member = candidate;
                        break;
                    }
                }
            }
            else
            {
                member = self->characters->actors[g_battle->status->controlled_member];
            }

            if (busy[i] != 0)
            {
                update_attack_target_selection(self, i, (BattlePlayerActor*)member);
                continue;
            }

            handle_movement_input(self, (s32)((void*)i), member);
            handle_attack_buttons(self, i, (BattlePlayerActor*)member);
            u8 state = member->state;

            if (state == 0 || state == 4 || state == 8 || state == 0x10)
            {
                if (multiplayer == 0)
                {
                    if (self->has_moved[0] != 0 && state != 8 && state != 0x10)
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
                }

                if (state == 0 || state == 4)
                {
                    if (!(g_battle->settings->unk24_bit6 & 0xFF) || self->targets[i] == 0 || ((BattleActor*)self->targets[i])->is_down())
                    {
                        set_player_target(self, i, member, 0, 0);
                    }

                    if (member->state == 0 || member->state == 4)
                    {
                        if (!member->is_down() && !is_out_of_battle((const BattleObjectB84*)member) && !(member->disable_flags & 0x1F) &&
                            !(character_flags(member->record) & 0x36))
                        {
                            if ((g_battle->app->tutorial == 0 || !(g_battle->app->tutorial->flags & 0x200)) && (g_battle->settings->unk24_bit6 & 0xFF) &&
                                (self->pressed_buttons[i] & self->target_buttons))
                            {
                                battle_actor_set_state((Battle2A0720Object4*)member, 0);
                                self->selection_kind = TARGET_SELECTION_ATTACK;
                                self->target_range = 0;
                                self->is_selecting_target[i] = 1;
                                resident_sound_play(g_sound, 1, 0, 0, 0x7F, 0x40, 0);

                                for (s32 j = 0; j < 2; j++)
                                {
                                    self->attack_hold_times[i][j] = 0;
                                    self->is_attack_handled[i][j] = 0;
                                }

                                self->waits_for_release[i] = 1;
                            }
                        }
                    }
                }
            }
            else
            {
                self->idle_time = 0;
            }
        }

        if (busy[0] == 0 && busy[1] == 0)
        {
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
                        for (s32 i = 0; i < 0xB; i++)
                        {
                            BattleActor* member = self->characters->actors[i];

                            if (member != 0 && !member->is_down() && !is_out_of_battle((const BattleObjectB84*)member) &&
                                !(character_flags(member->record) & 4))
                            {
                                if (battle_get_side(member, 0) == 0 && self->escape_view_actor != member)
                                {
                                    self->escape_view_actor = member;
                                    self->escape_view_time = 15.0f;
                                }
                            }
                        }

                        BattleCamera* camera = self->camera;
                        BattleActor* member = self->escape_view_actor;
                        bool followed = false;

                        if (status_of(g_battle)->controlled_member == index_of(member))
                        {
                            followed = true;
                        }
                        else if (g_battle->status->unk07_bits.is_escaping != 0 && !member->is_down() &&
                                 !is_out_of_battle((const BattleObjectB84*)member))
                        {
                            followed = true;
                        }

                        if (followed)
                        {
                            camera->followed_actor = member;
                        }
                    }
                }
            }

            if (g_battle->unk2c_bits.is_versus == 0)
            {
                try_open_menu(self);
            }
        }

        break;
    }

    case 1:
    {
        BattleMenuControl* menu = g_battle->app->menu;

        if ((self->can_switch_member) && menu->step == 2 && menu->windows->is_closed == 0)
        {
            handle_member_switch(self);
        }

        if (self->is_selecting_item_target != 0)
        {
            s32 result = update_target_selection(self, 0, self->characters->actors[g_battle->status->controlled_member]);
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
            camera->max_speed = 0.0f;
            camera->acceleration = 0.0f;
            self->can_open_menu = 1;
            self->step = 0;
        }

        break;
    }
    }

    if (status_of(g_battle)->unk07_bits.is_escaping == 0 && self->is_strategy_page_open == 0 && (self->pressed_buttons[0] & 0x200) && g_battle->unk2c_bits.is_versus == 0)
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

        BattleTrophies* trophies = g_battle->status->trophies;

        if (trophies != 0 && trophies->is_disabled == 0)
        {
            trophies->unk16 = 1;
        }
    }
}

struct Battle21F1B0Object6
{
    u8 unk00[0x12A];
    s8 unk12a;
};

/**
 * @brief Close the battle's gauges, markers and menu when the fight ends. A full bonus gauge is lost when the party
 *        escaped.
 * @param self Battle kernel.
 */
void close_battle_interface(BattleKernel* self)
{
    BattleKernel* kernel = self;
    g_battle->app->radar->is_closing = 1;
    BattleCooldownIcons* cooldown_icons = g_battle->app->cooldown_icons;
    cooldown_icons->is_closing = 1;

    if (cooldown_icons->unke0 < 2)
    {
        cooldown_icons->unke0 = 2;
    }

    bool is_bonus_lost = 0;

    if ((((BattleStatus*)g_battle->status)->unk07 & 7) == BATTLE_OUTCOME_ESCAPED)
    {
        void* bonus_values = (void*)(s32)g_battle->bonus_values;

        if (((LibProtectedValues*)bonus_values)->get_large_value() >= 0x1900 && ((BattleStatus*)g_battle->status)->unk08_bits.has_bonus_gauge != 0)
        {
            ((LibProtectedValues*)bonus_values)->set_large_value(0);
            ((LibProtectedValues*)bonus_values)->set_small_value(0);
            ((LibProtectedValues*)bonus_values)->set_checked_word(0);
            is_bonus_lost = 1;
        }
    }

    BattleBonusGauge* bonus_gauge = (BattleBonusGauge*)g_battle->app->bonus_gauge;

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

    for (s32 i = 0; i < 2; i++)
    {
        Battle21F1B0Object6* panel = (Battle21F1B0Object6*)g_battle->app->distance_panels[i];

        if (panel != 0)
        {
            panel->unk12a = 1;
        }
    }

    BattleMenuControl* menu = g_battle->app->menu;

    if (menu != 0)
    {
        lib_object_detach_owner(menu);
        menu->destroy();
    }

    BattleActorMarker* member_marker = kernel->member_marker;

    if (member_marker != 0)
    {
        lib_object_detach_owner(member_marker);
        kernel->member_marker->destroy();
        kernel->member_marker = 0;
    }

    BattleDirectionArrows* direction_markers = kernel->arrows;

    if (direction_markers != 0)
    {
        lib_object_detach_owner(direction_markers);
        kernel->arrows->destroy();
        kernel->arrows = 0;
    }

    for (s32 j = 0; j < 2; j++)
    {
        BattleTargetSelector* selector = kernel->selectors[j];

        if (selector != 0)
        {
            lib_object_detach_owner(selector);
            kernel->selectors[j]->destroy();
            kernel->selectors[j] = 0;
        }

        BattleTargetCursor* target_marker = kernel->target_markers[j];

        if (target_marker != 0)
        {
            lib_object_detach_owner(target_marker);
            kernel->target_markers[j]->destroy();
            kernel->target_markers[j] = 0;
        }
    }

    FlushCache(0);
}

/** @brief Construct the popups with an empty list. */
inline BattleWordPopups::BattleWordPopups()
{
    type_id = 0x4011;
    create_screen_packets(0x288);
    opacity = 1.0f;
    random_color = 0;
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
        if (g_battle->unk2c_bits.is_versus != 0)
        {
            if (member->controller == 0)
            {
                cursor->player_index = 0;
            }
            else
            {
                cursor->player_index = 1;
            }
        }

        cursor->cursor_step = 1;
        cursor->gauge_step = 1;
        cursor->owner = (s32)member;
        cursor->target = (s32)target;
    }
}

/**
 * @brief Create the battle's gauges, markers and target selectors, and give each player a first target.
 * @param kernel Battle kernel.
 */
void create_battle_interface(void* kernel)
{
    BattleHitCounter* hit_counter;
    BattleDamageNumbers* damage_numbers;
    BattleKernel* self = (BattleKernel*)kernel;
    s32 count;

    if (g_battle->unk2c_bits.is_versus == 0)
    {
        BattleTargetSelector* selector = new (0) BattleTargetSelector(-1);

        self->selectors[0] = selector;
        count = 1;
    }
    else
    {
        count = g_battle->unk2d_bits.player_count;

        for (s32 i = 0; i < count; i++)
        {
            BattleTargetSelector* selector = new (0) BattleTargetSelector(i);

            self->selectors[i] = selector;
        }
    }

    for (s32 i = 0; i < count; i++)
    {
        BattleTargetCursor* target_marker = (BattleTargetCursor*)new (0) BattleTargetCursor;

        self->target_markers[i] = target_marker;
    }

    BattleActorMarker* member_marker = new (0) BattleActorMarker;

    self->member_marker = member_marker;
    BattleDirectionArrows* direction_markers = new (0) BattleDirectionArrows;

    self->arrows = direction_markers;
    BattleMemberPanels* member_panels = new (0) BattleMemberPanels;

    g_battle->app->member_panels = (BattleMemberPanels*)member_panels;
    ((BattleMemberPanels*)member_panels)->object_kind |= 4;
    damage_numbers = new (0) BattleDamageNumbers;

    g_battle->app->damage_numbers = damage_numbers;
    void* bonus_gauge;
    BattleTechniqueName* technique_name = new (0) BattleTechniqueName;

    bonus_gauge = 0;
    g_battle->app->technique_name = technique_name;

    if (g_battle->status->unk08_bits.has_bonus_gauge != 0)
    {
        BattleBonusGauge* created = new (0) BattleBonusGauge;

        bonus_gauge = created;
        g_battle->app->bonus_gauge = created;
    }

    BattleWordPopups* word_popups = (BattleWordPopups*)new (0) BattleWordPopups;
    g_battle->app->word_popups = word_popups;
    hit_counter = new (0) BattleHitCounter;
    g_battle->app->hit_counter = hit_counter;
    BattleVersusTimer* versus_timer = 0;

    if (g_battle->unk2c_bits.is_versus != 0)
    {
        versus_timer = new (0) BattleVersusTimer;

        if (versus_timer != 0 && !versus_timer->set_up_versus_timer())
        {
            delete versus_timer;

            versus_timer = 0;
        }
    }

    ((LibUpdateList*)g_renderer)->append_node(damage_numbers, -1);
    ((LibUpdateList*)g_renderer)->append_node(self->member_marker, -1);

    for (s32 i = 0; i < count; i++)
    {
        ((LibUpdateList*)g_renderer)->append_node(self->selectors[i], -1);
    }

    ((LibUpdateList*)g_renderer)->append_node(hit_counter, -1);

    for (s32 i = 0; i < count; i++)
    {
        ((LibUpdateList*)g_renderer)->append_node(self->target_markers[i], -1);
    }

    ((LibUpdateList*)g_renderer)->append_node(self->arrows, -1);
    ((LibUpdateList*)g_renderer)->append_node(word_popups, -1);
    ((LibUpdateList*)g_renderer)->append_node(technique_name, -1);

    if (bonus_gauge != 0)
    {
        ((LibUpdateList*)g_renderer)->append_node(bonus_gauge, -1);
    }

    ((LibUpdateList*)g_renderer)->append_node(member_panels, -1);

    if (versus_timer != 0)
    {
        ((LibUpdateList*)g_renderer)->append_node(versus_timer, -1);
    }

    if (g_battle->unk2c_bits.is_versus != 0)
    {
        BattleVersusPause* pause = new (0) BattleVersusPause;

        g_update_list->append_node(pause, -1);
    }

    s32 is_versus = (u8)g_battle->unk2c_bits.is_versus;
    s32 players;

    if (is_versus != 0 && g_battle->unk2d_bits.player_count >= 2)
    {
        players = 2;
    }
    else
    {
        players = 1;
    }

    BattleActor* member;

    for (s32 i = 0; i < players; i++)
    {
        if (is_versus != 0)
        {
            for (s32 j = 0; j < 11; j++)
            {
                BattleActor* candidate = self->characters->actors[j];

                if (candidate != 0 && D_1B60F8[i] == candidate->controller)
                {
                    member = candidate;
                    break;
                }
            }
        }
        else
        {
            member = self->characters->actors[g_battle->status->controlled_member];
        }

        find_nearest_actor((BattleCharacterManager*)self->characters, (BattleActor*)member, (BattleActor**)&self->targets[i], (u8)2);
        point_at(self->target_markers[i], member, self->targets[i]);
        ((BattlePlayerActor*)member)->selected_target = (BattleActor*)self->targets[i];
    }

    for (s32 i = 0; i < 11; i++)
    {
        BattleActor* member = self->characters->actors[i];

        if (member != 0 && battle_get_side((BattleActor*)member, 0) != 1 && !member->is_down())
        {
            g_battle->app->result_actor = member;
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
        s32 is_versus = g_battle->unk2c_bits.is_versus & 0xFF;

        if (self->is_interface_closed == 0)
        {
            close_battle_interface(self);
            self->is_interface_closed = 1;
        }

        if (is_versus != 0 && g_battle->unk2d_bits.is_versus_quit == 0 && (BattleVersusResult*)g_battle->app->versus_result == 0)
        {
            BattleVersusResult* versus_result = new (0) BattleVersusResult;

            if (versus_result != 0 && versus_result->set_up_versus_result() != 0)
            {
                if (g_battle->unk2d & 1)
                {
                    versus_result->start_versus_result(1);
                }
                else
                {
                    versus_result->start_versus_result(0);
                }

                g_battle->app->versus_result = versus_result;
                ((LibUpdateList*)g_renderer)->append_node(versus_result, -1);
            }
            else
            {
                delete versus_result;
            }
        }

        if (is_versus != 0 && (BattleVersusResult*)g_battle->app->versus_result == 0 && g_battle->unk2d_bits.is_versus_quit == 0)
        {
            return;
        }
        else
        {
            self->battle_end = (BattleEnd*)((s32) new (0) BattleEnd);

            if ((s32)self->battle_end != 0)
            {
                if (g_battle->dying_boss_count <= 0)
                {
                    g_battle->status->phase = 6;
                }

                g_update_list->append_node((void*)(s32)self->battle_end, -1);
                self->step++;
                return;
            }
        }

        break;
    case 4:
        if (g_battle->status->phase >= 8)
        {
            BattleScreenFade* fade = reinterpret_cast<BattleScreenFade*>(new (0) BattleScreenFade(10));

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

                BattleMagicManager* magic = (BattleMagicManager*)g_battle->app->magic;

                if (magic != 0)
                {
                    lib_object_detach_owner(magic);
                    magic->destroy();
                }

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

struct Battle2200F0Object4
{
    u8 unk00[0x30];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    u8 unk40[0x14];
    u8 unk54;
};

/**
 * @brief Read the stage of a battle.
 * @param battle Battle.
 * @return Stage.
 */
static inline const BattleApp* stage_of(const BattleState* battle)
{
    return battle->app;
}

/** @brief Read the controllers and run the phase the battle is in: set up, fight, end and release. */
void BattleKernel::update()
{
    for (s32 i = 0; i < 2; i++)
    {
        const BattlePad* pad = &g_battle->pads->pads[i];
        held_buttons[i] = pad->held & pad->button_mask;
        const BattlePad* pad2 = &g_battle->pads->pads[i];
        pressed_buttons[i] = pad2->pressed & pad2->button_mask;
        Battle2200F0Object4* sticks = (Battle2200F0Object4*)((s32)g_battle->pads + i * 0x44);

        if (sticks->unk54 != 0)
        {
            this->sticks[i].right_x = 0;
            this->sticks[i].right_y = 0;
            this->sticks[i].left_x = 0;
            this->sticks[i].left_y = 0;
        }
        else
        {
            this->sticks[i].right_x = sticks->unk30;
            this->sticks[i].right_y = sticks->unk34;
            this->sticks[i].left_x = sticks->unk38;
            this->sticks[i].left_y = sticks->unk3c;
        }
    }

    const BattleStatus* status = status_of(g_battle);
    s32 flags = status->pause_flags;

    if (flags & 8)
    {
        return;
    }

    switch (phase)
    {
    case 0:
        create_battle_interface(this);
        g_battle->status->phase = 4;

        if (g_battle->unk2c_bits.is_versus != 0)
        {
            camera->framed_side = 0;
            ((BattleCamera*)camera)->set_camera_mode(2, 0);
        }

        phase++;
        break;
    case 1:
    {
        if (!(flags & 0xB))
        {
            g_battle->status->battle_frames = status->battle_frames + 1;

            if (g_battle->unk2c_bits.is_versus != 0)
            {
                float time = g_battle->status->time_left;

                if (time <= 59994.0f)
                {
                    time -= g_battle->frame_ticks;
                    float left = time;

                    if (left <= 0.0f)
                    {
                        left = 0.0f;
                    }

                    g_battle->status->time_left = left;
                }
            }
        }

        bool opened = false;

        if (!(g_battle->status->pause_flags & 0x21))
        {
            s32 gauge_value = ((LibProtectedValues*)g_battle->bonus_values)->get_large_value();

            if (gauge_value >= 0x1900 && this->gauge_value != gauge_value && g_battle->status->unk08_bits.has_bonus_gauge != 0)
            {
                BattleBonusAnnouncement* announcement = new (0) BattleBonusAnnouncement;

                if (announcement != 0)
                {
                    init_bonus_announcement((Battle242570Object5*)announcement, 1);
                    ((LibUpdateList*)g_renderer)->append_node(announcement, -1);
                    attack_hold_times[0][0] = 0;
                    is_attack_handled[0][0] = 0;
                    opened = true;
                    attack_hold_times[0][1] = 0;
                    is_attack_handled[0][1] = 0;
                    waits_for_release[0] = 1;
                }
            }

            this->gauge_value = gauge_value;
        }

        if (*(u8*)&g_battle->status->phase >= 5 || battle_check_outcome(this))
        {
            g_battle->status->phase = 5;

            if (g_battle->unk2c_bits.is_versus != 0)
            {
                ((BattleCamera*)camera)->set_camera_mode(0x12, 1);
            }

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

        if (step >= 5 && stage_of(g_battle)->pending_release_count <= 0)
        {
            g_battle->app->stage_holder->destroy_stage();
            step = 0;
            phase++;
        }

        break;
    default:
        if (g_battle->app->field_file_reader->is_finished)
        {
            lib_object_detach_owner(this);
            destroy();
            g_battle->status->phase = 10;
            return;
        }

        break;
    }
}

/** @brief Clear the kernel and copy the button layout from the system settings. */
BattleKernel::BattleKernel()
{
    phase = 0;
    step = 0;
    unkc4 = 0;
    unkc8 = 0;
    selection_steps[0] = 0;
    selection_steps[1] = 0;
    memset(sticks, 0, sizeof(sticks));
    clear_vector((LibVector4*)&unk40);
    characters = g_battle->app->characters;
    camera = g_battle->app->camera;
    target_markers[0] = 0;
    targets[0] = 0;
    selectors[0] = 0;
    item_targets[0] = 0;
    is_selecting_target[0] = 0;
    has_attacked[0] = 0;
    target_markers[1] = 0;
    targets[1] = 0;
    selectors[1] = 0;
    item_targets[1] = 0;
    is_selecting_target[1] = 0;
    has_attacked[1] = 0;
    member_marker = 0;
    selection_kind = 0xFF;
    target_range = 0;
    idle_time = 0;
    escape_view_time = 0;
    clear_attack_input(this, 0);
    clear_attack_input(this, 1);
    can_switch_member = 1;
    is_selecting_item_target = 0;
    can_open_menu = 1;
    is_strategy_page_open = 0;
    is_interface_closed = 0;
    is_decided = 0;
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
}
