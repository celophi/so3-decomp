#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

/**
 * @brief Stop Current Knuckle early. The attack only fades if its last punch has not come yet.
 */
void BattleCliffActor::stop_cliff_current_knuckle()
{
    ability_active = 0;
    release_sequencer(3);

    BattleEffect* effect = skill_effect.object;

    if (effect != 0)
    {
        if (battle_get_part_frame(&part_set) < 77.0f)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.clear();
            return;
        }

        skill_effect.object = 0;
    }
}

/** @brief Run Cliff's Current Knuckle: three punches, turning to the target before the second and the third. */
void BattleCliffActor::update_cliff_current_knuckle()
{
    u8 step = action_step;

    switch (step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        skill_effect.object = 0;
        release_sequencer(3);

        sequencer = (BattleSequencer*)((int)battle_start_sequencer(
            this, (void*)battle_get_indexed_entry((BattleIndexedData*)(void*)(&ability_data[find_ability_slot(ability)]),
                                                  (s32)5)));
        break;
    case 1:
    {
        action_step = step + 1;
        BattleAttackSettings settings;
        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        settings.model_entry = 0;
        settings.animation_entry = 1;
        settings.shape_entry = 2;
        settings.data = skill_data;
        settings.position = &position;
        settings.rotation = &rotation;
        s32 owner_model = (s32)model;
        settings.parent = (BattleScene*)owner_model;
        settings.emitter_count = 7;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 15.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)lib_find_named_entry(attack->model, (const char*)D_3E0CE0);
            s32 first_window = attack->add_window(4, 19.0f, 30.0f);
            s32 second_window = attack->add_window(4, 44.0f, 52.0f);
            s32 last_window = attack->add_window(4, 77.0f, 85.0f);
            attack->set_window_knockback_resistance(first_window, 0x20);
            attack->set_window_knockback_resistance(second_window, 0x20);
            attack->set_window_knockback(last_window, 60.0f, 25.0f);
            attack->set_window_knockback_resistance(last_window, 0x20);
            attack->set_window_down_chance(last_window, 0xFF);
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = attack;
        break;
    }
    case 2:
        if (!(battle_get_part_frame(&part_set) < 33.0f))
        {
            turn_to_actor(target, (float)0.050000004f);
            action_step++;
        }

        break;
    case 3:
        if (!(battle_get_part_frame(&part_set) < 36.0f))
        {
            action_step++;
            BattleEffect* running_attack = skill_effect.object;

            if (running_attack != 0)
            {
                bool is_loaded = skill_effect.is_registered();

                if (is_loaded)
                {
                    FieldVec4A first_position;
                    FieldVec4A first_direction;
                    ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&first_direction);
                    vu0_move_against_xyz(&first_position, &position, &first_direction, 360.277f);
                    const FieldVec4A* direction = &rotation;
                    running_attack->position = first_position;
                    running_attack->rotation = *direction;
                    return;
                }

                skill_effect.object = 0;
                return;
            }
        }

        break;
    case 4:
        if (!(battle_get_part_frame(&part_set) < 68.0f))
        {
            turn_to_actor(target, (float)0.083333336f);
            action_step++;
            return;
        }

        break;
    case 5:
        if (!(battle_get_part_frame(&part_set) < 73.0f))
        {
            action_step++;
            BattleEffect* turned_attack = skill_effect.object;

            if (turned_attack != 0)
            {
                bool is_still_loaded = skill_effect.is_registered();

                if (is_still_loaded)
                {
                    FieldVec4A second_position;
                    FieldVec4A second_direction;
                    ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&second_direction);
                    vu0_move_against_xyz(&second_position, &position, &second_direction, 442.233f);
                    const FieldVec4A* direction2 = &rotation;
                    turned_attack->position = second_position;
                    turned_attack->rotation = *direction2;
                    return;
                }

                skill_effect.object = 0;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
