#include "overlays/3253-00/skills/been_bugger.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Hit an actor with the current uppercut.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void BattleBeenBuggerEffect::hit_actor_with_been_bugger(void* origin, const LibVector4* point, void* hit_actor)
{
    FieldVec4A position = *(const FieldVec4A*)point;
    BattleActor* attacker = (BattleActor*)this->attacker;
    attacker->overrides_knockback_resistance = 1;
    attacker->knockback_resistance = (void*)0x20;
    bool enabled = 1;

    switch (window_index)
    {
    case 1:
        attacker->overrides_knockback = enabled;
        attacker->overrides_hit_sound = enabled;
        attacker->knockback_forward = 0.0f;
        attacker->knockback_up = 65.0f;
        attacker->hit_sound = 0x136;
        break;
    case 2:
        attacker->overrides_knockback = enabled;
        attacker->knockback_forward = 0.0f;
        attacker->knockback_up = 62.0f;
        break;
    case 3:
        attacker->overrides_knockback = enabled;
        attacker->overrides_hit_sound = enabled;
        attacker->knockback_forward = 0.0f;
        attacker->knockback_up = 10.0f;
        attacker->hit_sound = 0x136;
        break;
    case 4:
        attacker->overrides_knockback = enabled;
        attacker->overrides_hit_sound = enabled;
        attacker->knockback_forward = 0.0f;
        attacker->knockback_up = 70.0f;
        attacker->hit_sound = 0x137;
        break;
    }

    check_attacker(attacker, 106, D_3E4290);
    check_attack_number(attack_kind, 107, D_3E4290);
    check_attack_number(attack_index, 108, D_3E4290);
    battle_apply_attack_hit(attacker, hit_actor, &position, attack_kind, attack_index, origin, 0x100, 0, 0);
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
        BattleEffect* effect = (BattleEffect*)skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.object = 0;
            skill_effect.pool = -1;
            skill_effect.slot = -1;
            skill_effect.serial = -1;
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

extern float D_3E1D60[];
extern const u8 D_3E42F8[];

float func_004E7600(void* object0, void* object1);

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
    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 1, 0);
        set_motion_hold(&part_set, 1);
        action_step++;

        release_sequencer(3);

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(ability)], 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (79, D_3E42A8) BattleDebugText, D_3E42C0);
        }

        BattleBeenBuggerEffect* effect = new (83, D_3E42A8) BattleBeenBuggerEffect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            effect->set_attack(2, ability);
            effect->model->linked = model;
            FieldVec4A position = this->position;
            effect->position = position;
            FieldVec4A rotation = this->rotation;
            effect->rotation = rotation;
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            s32 shape_source = battle_get_indexed_entry(data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), shape_data, 1) & 0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(effect, 1, 4);

                if (slot >= 0)
                {
                    effect->pool = 4;
                    effect->slot = slot;
                    has_failed = 0;
                    effect->shape_follows_node = 1;
                    effect->shape_node = lib_find_named_entry(effect->model, (const char*)D_3E3390);
                    effect->hit_interval = 8.0f;
                    effect->add_window(4, 39.0f, 43.0f);
                    effect->add_window(4, 104.0f, 109.0f);
                    effect->add_window(4, 170.0f, 176.0f);
                    effect->add_window(4, 222.0f, 226.0f);
                    effect->add_window(4, 238.0f, 242.0f);
                    effect->set_windows_enabled(0);
                    effect->enable_window(0);
                    skill_effect.pool = 4;
                    skill_effect.slot = slot;
                    skill_effect.serial = manager->get_serial(4, slot);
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

        if (effect == 0)
        {
            battle_show_debug_text(new (141, D_3E42A8) BattleDebugText, D_3E42E0);
        }

        store_model_direction();
        break;
    case 1:
        turn_to_actor(target, 0.0f);

        if (!(battle_get_part_frame(&part_set) < 33.0f))
        {
            BattleEffect* effect = skill_effect.object;

            if (effect != 0)
            {
                bool is_loaded = skill_effect.is_registered();

                if (is_loaded)
                {
                    FieldVec4A direction;
                    func_004E7600(&this->rotation, &direction);
                    vu0_move_against_xyz(&effect->position, &this->position, &direction, 102.284f);
                    const FieldVec4A* own_rotation = &this->rotation;
                    FieldVec4A rotation = *own_rotation;
                    effect->rotation = rotation;
                    effect->direction = direction;
                    effect->takes_rotation_direction = 0;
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
        if (action_counter2 == 0 && check_chain_input(0x18, 0, -1) != 0)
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
                    turn_to_actor(target, 0.0f);
                    FieldVec4A target_position = target->position;
                    float target_height = get_ground_height(&target_position) - target_position.y;
                    s32 sequence = 5;
                    s32 section;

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

                    float section_frame = D_3E1D60[section];
                    battle_set_part_frame(&part_set, section_frame);

                    release_sequencer(20);

                    sequencer = battle_start_sequencer(
                        this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(ability)], sequence));
                    BattleGeneralAttack* effect = (BattleGeneralAttack*)skill_effect.object;

                    if (effect != 0)
                    {
                        bool is_loaded = skill_effect.is_registered();

                        if (is_loaded)
                        {
                            battle_set_part_frame(&effect->part_set, section_frame);
                            effect->set_windows_enabled(0);
                            effect->enable_window(section);

                            if (section == 3)
                            {
                                effect->enable_window(section + 1);
                            }

                            FieldVec4A position = this->position;
                            effect->position = position;
                            FieldVec4A rotation = this->rotation;
                            effect->rotation = rotation;
                            FieldVec4A direction;
                            func_004E7600(&rotation, &direction);
                            effect->direction = direction;
                            effect->takes_rotation_direction = 0;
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
                    battle_actor_set_state((Battle2A0720Object4*)this, 0);
                    ability_active = 0;

                    release_sequencer(3);

                    BattleEffect* effect = skill_effect.object;

                    if (effect != 0)
                    {
                        bool is_loaded = skill_effect.is_registered();

                        if (is_loaded)
                        {
                            effect->is_fading = 1;
                            effect->fade_rate = 0.25f;
                        }

                        skill_effect.object = 0;
                    }
                }

                resume_motion(&part_set);
            }
            else
            {
                unk545_2 = 1;
                aligns_to_model = 1;
                ability_active = 0;
                battle_actor_set_state((Battle2A0720Object4*)this, 0);

                release_sequencer(3);
            }
        }

        break;
    }
}
