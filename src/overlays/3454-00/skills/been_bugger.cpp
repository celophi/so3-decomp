
#include "overlays/3454-00/skills/been_bugger.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2E0910Object3
{
    FieldVec4A unk00;
};

/**
 * @brief Hit an actor with the current uppercut. The upward push varies a little.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void BattleBeenBuggerEffect::hit_actor_with_been_bugger(void* origin, Battle2E0910Object3* point, void* hit_actor)
{
    FieldVec4A position = point->unk00;
    BattleActor* attacker = (BattleActor*)this->attacker;
    attacker->overrides_knockback_resistance = 1;
    attacker->knockback_resistance = (void*)0x20;
    bool enabled = 1;
    float extra_lift = battle_random_scaled(6.0f);

    switch (window_index)
    {
    case 1:
        attacker->overrides_knockback = enabled;
        attacker->overrides_hit_sound = enabled;
        attacker->knockback_forward = 15.0f;
        attacker->knockback_up = 68.0f + extra_lift;
        attacker->hit_sound = 360;
        break;
    case 2:
        attacker->overrides_knockback = enabled;
        attacker->knockback_forward = 20.0f;
        attacker->knockback_up = 62.0f + extra_lift;
        break;
    case 3:
        attacker->overrides_knockback = enabled;
        attacker->overrides_hit_sound = enabled;
        attacker->knockback_forward = 35.0f;
        attacker->knockback_up = 30.0f + extra_lift;
        attacker->hit_sound = 360;
        break;
    case 4:
        attacker->overrides_knockback = enabled;
        attacker->overrides_hit_sound = enabled;
        attacker->knockback_forward = 10.0f;
        attacker->knockback_up = 70.0f + extra_lift;
        attacker->hit_sound = 0x169;
        break;
    }

    battle_apply_attack_hit(attacker, hit_actor, &position, attack_kind, attack_index, origin, (s32)(power_rate * power), 0, 0);
    is_finished = 1;
    has_hit = 1;
    attacker->overrides_knockback = 0;
    attacker->overrides_hit_sound = 0;
    attacker->overrides_knockback_resistance = 0;
}

/**
 * @brief Load the attack and choose how it hits.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleGeneralAttack::load_been_bugger_effect(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    hit_mode = 2;
    hit_target_flags = 3;
    return (load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF) != 0;
}

/**
 * @brief Stop Been Bugger early and fade out its attack.
 */
void BattleCliffActor::stop_cliff_been_bugger()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.clear();
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

class BattleActor;
struct BattleIndexedData;

class BattleBeenBuggerEffect;

extern float D_3E03B0[];
extern const u8 D_3E0DA8[];

/**
 * @brief Sets where a target comes from.
 * @param target The target.
 * @param kind The kind of the origin.
 * @param index The index of the origin.
 */
static inline void set_origin(BattleBeenBuggerEffect* target, s32 kind, s32 index)
{
    target->set_attack(kind, index);
}

/**
 * @brief Run Cliff's Been Bugger. Each time the player chains it, the next uppercut depends on how high the target is.
 */
void BattleCliffActor::update_cliff_been_bugger()
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    FieldVec4A heading;
    FieldVec4A rotation;
    FieldVec4A target_position;
    FieldVec4A new_position;
    FieldVec4A new_rotation;
    FieldVec4A new_direction;
    s32 section;
    s32 sequence;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 1, 0);
        set_motion_hold(&part_set, (u8)1);
        action_step++;
        release_sequencer(3);

        sequencer = battle_start_sequencer(
            this, (void*)battle_get_indexed_entry((BattleIndexedData*)(&ability_data[find_ability_slot(ability)]), (s32)5));
        BattleBeenBuggerEffect* new_effect = new (0) BattleBeenBuggerEffect;

        BattleBeenBuggerEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors((void*)target, this);
            set_origin(effect, 2, ability);
            effect->model->linked = model;
            start_position = position;
            effect->position = start_position;
            start_rotation = this->rotation;
            effect->rotation = start_rotation;
            void* skill_data = &ability_data[find_ability_slot(ability)];
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)2);
            s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)3) - shape_start);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0),
                                        battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1), shape_data, 1) &
                    0xFF)
                {
                    BattleEffectManager* effects = g_battle->app->effects;
                    s32 slot = effects->add(effect, (s32)1, (s32)4);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(get_chain_bonus());
                        effect->pool = 4;
                        effect->slot = slot;
                        effect->shape_follows_node = 1;
                        has_failed = 0;
                        effect->shape_node = (void*)lib_find_named_entry(effect->model, (const char*)D_3E06E0);
                        effect->hit_interval = 8.0f;
                        effect->add_window((s8)4, (float)39.0f, (float)43.0f);
                        effect->add_window((s8)4, (float)104.0f, (float)109.0f);
                        effect->add_window((s8)4, (float)170.0f, (float)176.0f);
                        effect->add_window((s8)4, (float)222.0f, (float)226.0f);
                        effect->add_window((s8)4, (float)238.0f, (float)242.0f);
                        effect->set_windows_enabled((s8)0);
                        effect->windows[0].is_enabled = 1;
                        skill_effect.pool = 4;
                        skill_effect.slot = slot;
                        skill_effect.serial = effects->get_serial((s32)4, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        skill_effect.object = effect;
        store_model_direction();
        break;
    case 1:
        turn_to_actor(target, (float)0.0f);

        if (!(battle_get_part_frame(&part_set) < 33.0f))
        {
            BattleBeenBuggerEffect* running_effect = (BattleBeenBuggerEffect*)skill_effect.object;

            if (running_effect != 0)
            {
                bool is_loaded = skill_effect.is_registered();

                if (is_loaded)
                {
                    ((FieldVec4B*)&this->rotation)->lib_quaternion_inverse_z_direction(&heading);
                    vu0_move_against_xyz(&running_effect->position, &position, &heading, 102.284f);
                    const FieldVec4A* direction = &this->rotation;
                    rotation = *direction;
                    running_effect->rotation = rotation;
                    running_effect->direction = heading;
                    running_effect->takes_rotation_direction = 0;
                }
                else
                {
                    skill_effect.object = 0;
                }
            }

            action_step++;
        }

        break;
    default:
        if (action_counter2 == 0 && check_chain_input((s32)0x18, (s32)0, (u32)-1) != 0)
        {
            action_counter2 = 1;
        }

        if (is_motion_held(&part_set) != 0)
        {
            skip_motion_movement(&part_set);

            if (g_battle->status->phase <= 5)
            {
                if (action_counter2 != 0 && pay_skill_step_fury(0x18, 0, 1) != 0)
                {
                    action_counter2 = 0;
                    turn_to_actor(target, (float)0.0f);
                    target_position = target->position;
                    float target_height = get_ground_height(&target_position) - target_position.y;
                    sequence = 5;

                    if (!(target_height < 660.0f))
                    {
                        section = 2;
                        sequence += 1;
                    }
                    else if (target_height <= 500.0f)
                    {
                        if (!((s32)resident_next_random_word() & 3))
                        {
                            section = 3;
                            sequence += 3;
                        }
                        else
                        {
                            section = 1;
                            sequence += 2;
                        }
                    }
                    else if (target_height <= 550.0f)
                    {
                        section = 3;
                        sequence += 3;
                    }
                    else if ((s32)resident_next_random_word() & 1)
                    {
                        section = 1;
                        sequence += 2;
                    }
                    else
                    {
                        section = 2;
                        sequence += 1;
                    }

                    float section_frame = D_3E03B0[section];
                    battle_set_part_frame(&part_set, section_frame);
                    release_sequencer(20);

                    sequencer = battle_start_sequencer(
                        this, (void*)battle_get_indexed_entry(
                                  (BattleIndexedData*)(&ability_data[find_ability_slot(ability)]), sequence));
                    BattleBeenBuggerEffect* chained_effect = (BattleBeenBuggerEffect*)skill_effect.object;

                    if (chained_effect != 0)
                    {
                        bool is_still_loaded = skill_effect.is_registered();

                        if (is_still_loaded)
                        {
                            battle_set_part_frame(&chained_effect->part_set, section_frame);
                            chained_effect->set_windows_enabled((s8)0);
                            chained_effect->windows[section].is_enabled = 1;

                            if (section == 3)
                            {
                                chained_effect->windows[section + 1].is_enabled = 1;
                            }

                            new_position = position;
                            chained_effect->position = new_position;
                            new_rotation = this->rotation;
                            chained_effect->rotation = new_rotation;
                            ((FieldVec4B*)&new_rotation)->lib_quaternion_inverse_z_direction(&new_direction);
                            chained_effect->direction = new_direction;
                            chained_effect->takes_rotation_direction = 0;
                        }
                        else
                        {
                            skill_effect.object = 0;
                        }
                    }
                }
                else
                {
                    unk545_2 = 1;
                    aligns_to_model = 1;
                    battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
                    ability_active = 0;
                    release_sequencer(3);

                    BattleBeenBuggerEffect* ended_effect = (BattleBeenBuggerEffect*)skill_effect.object;

                    if (ended_effect != 0)
                    {
                        bool is_ended_effect_loaded = skill_effect.is_registered();

                        if (is_ended_effect_loaded)
                        {
                            ended_effect->is_fading = 1;
                            ended_effect->fade_rate = 0.25f;
                        }

                        skill_effect.object = 0;
                    }
                }

                resume_motion(&part_set);
                return;
            }

            unk545_2 = 1;
            aligns_to_model = 1;
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
            release_sequencer(3);
        }

        break;
    }
}
