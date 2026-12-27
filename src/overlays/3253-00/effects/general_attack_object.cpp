#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_owner.h"


/**
 * @brief Apply the current hit window to an actor. The overrides only last for this hit.
 * @param self Attack to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void apply_attack_window_hit(BattleGeneralAttack* self, void* origin, void* point, void* hit_actor)
{
    BattleActor* owner = (BattleActor*)self->attacker;
    BattleAttackWindow* window = &self->windows[self->window_index];

    if (window->override_flags & BattleAttackWindow::HITS_SILENTLY)
    {
        owner->overrides_silent_hit = 1;
        owner->silent_hit = 1;
    }

    if (window->override_flags & BattleAttackWindow::OVERRIDES_KNOCKBACK)
    {
        owner->overrides_knockback = 1;
        float up = window->knockback_up;
        owner->knockback_forward = window->knockback_forward;
        owner->knockback_up = up;
    }

    if (window->override_flags & BattleAttackWindow::OVERRIDES_HIT_SOUND)
    {
        owner->overrides_hit_sound = 1;
        owner->hit_sound = window->hit_sound;
    }

    if (window->override_flags & BattleAttackWindow::OVERRIDES_KNOCKBACK_POWER)
    {
        owner->overrides_knockback_power = 1;
        owner->knockback_power = (void*)window->knockback_power;
    }

    if (window->override_flags & BattleAttackWindow::OVERRIDES_KNOCKBACK_RESISTANCE)
    {
        owner->overrides_knockback_resistance = 1;
        owner->knockback_resistance = (void*)window->knockback_resistance;
    }

    if (window->override_flags & BattleAttackWindow::OVERRIDES_DOWN_CHANCE)
    {
        owner->overrides_down_chance = 1;
        owner->down_chance = window->down_chance;
    }

    if (self->attacker == 0)
    {
        debug_report_error(323, g_general_attack_object_cpp_name, 0x18A97, 0, 0, 0, 0);
    }

    if (self->attack_kind == -1)
    {
        debug_report_error(324, g_general_attack_object_cpp_name, 0x18A98, 0, 0, 0, 0);
    }

    if (self->attack_index == -1)
    {
        debug_report_error(325, g_general_attack_object_cpp_name, 0x18A98, 0, 0, 0, 0);
    }

    battle_apply_attack_hit(owner, hit_actor, point, self->attack_kind, self->attack_index, origin, self->power, 0, 0);
    self->has_hit = 1;
    owner->overrides_silent_hit = 0;
    owner->overrides_knockback = 0;
    owner->overrides_hit_sound = 0;
    owner->overrides_knockback_power = 0;
    owner->overrides_knockback_resistance = 0;
    owner->overrides_down_chance = 0;
}

/**
 * @brief Replace the chance to knock the target down for a range of hit windows.
 * @param first First window.
 * @param last Last window, included.
 * @param chance Chance out of 255.
 */
void BattleGeneralAttack::set_windows_down_chance(s32 first, s32 last, s32 chance)
{
    s32 index = first;
    BattleAttackWindow* window = &windows[index];

    while (last >= index)
    {
        index++;
        window->override_flags |= BattleAttackWindow::OVERRIDES_DOWN_CHANCE;
        window->down_chance = chance;
        window++;
    }
}

/**
 * @brief Use one knockback resistance for every hit window that was added.
 * @param resistance Knockback resistance.
 */
void BattleGeneralAttack::set_all_windows_resistance(s32 resistance)
{
    s32 count = window_count;
    BattleAttackWindow* window = windows;
    s32 index = 0;

    while (index < count)
    {
        window->override_flags |= BattleAttackWindow::OVERRIDES_KNOCKBACK_RESISTANCE;
        window->knockback_resistance = resistance;
        window++;
        index++;
    }
}

/**
 * @brief Replace the chance that a hit knocks the target down.
 * @param index Hit window.
 * @param chance Chance out of 255.
 */
void BattleGeneralAttack::set_window_down_chance(s32 index, s32 chance)
{
    BattleAttackWindow* window = &windows[index];
    window->override_flags |= BattleAttackWindow::OVERRIDES_DOWN_CHANCE;
    window->down_chance = chance;
}

/**
 * @brief Replace the knockback resistance that the target's record would give.
 * @param index Hit window.
 * @param resistance Knockback resistance.
 */
void BattleGeneralAttack::set_window_knockback_resistance(s32 index, s32 resistance)
{
    BattleAttackWindow* window = &windows[index];
    window->override_flags |= BattleAttackWindow::OVERRIDES_KNOCKBACK_RESISTANCE;
    window->knockback_resistance = resistance;
}

/**
 * @brief Replace the knockback power that the attacker's record would give.
 * @param index Hit window.
 * @param power Knockback power.
 */
void BattleGeneralAttack::set_window_knockback_power(s32 index, s32 power)
{
    BattleAttackWindow* window = &windows[index];
    window->override_flags |= BattleAttackWindow::OVERRIDES_KNOCKBACK_POWER;
    window->knockback_power = power;
}

/**
 * @brief Replace the hit sound of one hit window.
 * @param index Hit window.
 * @param sound Sound to play on a hit.
 */
void BattleGeneralAttack::set_window_sound(s32 index, s32 sound)
{
    BattleAttackWindow* window = &windows[index];
    window->override_flags |= BattleAttackWindow::OVERRIDES_HIT_SOUND;
    window->hit_sound = sound;
}

/**
 * @brief Replace the knockback of one hit window.
 * @param index Hit window.
 * @param forward Push away from the hit.
 * @param up Push upward.
 */
void BattleGeneralAttack::set_window_knockback(s32 index, float forward, float up)
{
    BattleAttackWindow* window = &windows[index];
    window->override_flags |= BattleAttackWindow::OVERRIDES_KNOCKBACK;
    window->knockback_forward = forward;
    window->knockback_up = up;
}

/**
 * @brief Make the hits of one window silent.
 * @param index Hit window.
 */
void BattleGeneralAttack::silence_window(s32 index)
{
    BattleAttackWindow* window = &windows[index];
    window->override_flags |= BattleAttackWindow::HITS_SILENTLY;
}

/**
 * @brief Turn all ten hit windows on or off.
 * @param enabled Nonzero to let the windows hit.
 */
void BattleGeneralAttack::set_windows_enabled(u8 enabled)
{
    BattleAttackWindow* window = windows;

    for (s32 i = 0; i < WINDOW_COUNT; i++)
    {
        window->is_enabled = enabled;
        window++;
    }
}

/**
 * @brief Add a window of animation frames in which the attack can hit.
 * @param shape_mask Shapes of the attack that are tested, one bit each.
 * @param start_frame First frame that hits.
 * @param end_frame Last frame that hits.
 * @return Index of the window.
 */
s32 BattleGeneralAttack::add_window(s32 shape_mask, float start_frame, float end_frame)
{
    if (window_count >= WINDOW_COUNT)
    {
        debug_report_error(165, g_general_attack_object_cpp_name, 0x18A96, 0, 0, 0, 0);
    }

    s32 index = window_count;
    BattleAttackWindow* window = &windows[index];
    window_count++;
    window->start_frame = start_frame;
    window->end_frame = end_frame;
    window->override_flags = 0;
    window->shape_mask = shape_mask;
    window->is_enabled = 1;
    return index;
}

/** @brief Test the hit windows against the frame of the animation, and end the attack with the animation. */
void BattleGeneralAttack::update()
{
    u8 ignored_pauses = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, ignored_pauses) || status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    battle_update_shape_lines((BattleShapeLines*)shape_lines);
    bool has_ended = false;

    if (!is_fading)
    {
        if (!ends_with_animation || !motion_player.is_finished())
        {
            BattleMotionPlayer* player = &motion_player;
            float frame = 0.0f;

            if (player != 0)
            {
                frame = player->get_frame();
            }

            s32 can_hit = g_battle->status->phase < 5;
            BattleAttackWindow* window = windows;

            for (s32 index = 0; index < WINDOW_COUNT; index++, window++)
            {
                if (window != 0 && window->is_enabled && !(frame < window->start_frame))
                {
                    if (can_hit)
                    {
                        FieldVec4A hit_origin = position;
                        BattleActor* hit_target = (BattleActor*)target;

                        if (hit_target != 0)
                        {
                            hit_origin.y -= 0.5f * hit_target->height;
                        }

                        window_index = index;
                        test_effect_hit((Battle3B5870Object*)&pool, &hit_origin, hit_target_flags, window->shape_mask);
                    }

                    if (!(frame < window->end_frame))
                    {
                        window->is_enabled = 0;
                    }
                }
            }
        }
        else
        {
            stop_emitters(emitters, emitter_count);
            has_ended = true;
        }
    }
    else
    {
        stop_emitters(emitters, emitter_count);
        has_ended = true;
    }

    if (has_ended && !has_live_particles())
    {
        is_finished = 1;

        if (releases_at_end)
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }
    }
}

/**
 * @brief Load the attack so that it can hit several actors.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the attack.
 * @return Whether loading worked.
 */
u8 BattleGeneralAttack::load_general_attack(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    unk458[0] = 0;
    hit_mode = 2;
    hit_target_flags = 3;
    return (load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF) != 0;
}

/** @brief Create an attack without hit windows. */
BattleGeneralAttack::BattleGeneralAttack()
{
    BattleAttackWindow* window = windows;

    for (s32 i = 0; i < WINDOW_COUNT; i++)
    {
        window->is_enabled = 0;
        window++;
    }

    window_count = 0;
    window_index = 0;
    has_hit = 0;
    ends_with_animation = 1;
    releases_at_end = 1;
}
