#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/albel.h"
#include "overlays/3454-00/system/battle_setup.h"

/** @brief Run Albel's Souhazan: two slashes, turning to the target before the second. */
void BattleAlbelActor::update_albel_souhazan()
{
    if (g_battle->status->phase >= 6)
    {
        skill_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
    {
        prepare_skill();

        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, 5));
        BattleAttackSettings settings;
        settings.data = skill_data;
        settings.shape_entry = 1;
        settings.model_entry = 0;
        settings.animation_entry = 2;
        settings.position = &this->position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 14.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            s32 first_window = attack->add_window(4, 29.0f, 42.0f);
            s32 second_window = attack->add_window(4, 49.0f, 57.0f);
            attack->set_window_knockback_resistance(first_window, (u32)0x20);
            attack->set_window_knockback_resistance(second_window, (u32)0x20);
            attack->set_window_knockback(second_window, (float)60.0f, (float)10.0f);
            attack->set_window_sound(second_window, (u32)0x16E);
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = attack;
        break;
    }
    case 1:
        if (!(battle_get_part_frame(&part_set) < 49.0f))
        {
            turn_to_actor(target, (float)0.050000004f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 52.0f))
        {
            action_step++;
            BattleGeneralAttack* running_attack = skill_effect.object;

            if (running_attack != 0)
            {
                bool is_attack_loaded = skill_effect.is_registered();

                if (is_attack_loaded)
                {
                    FieldVec4A position;
                    FieldVec4A direction;
                    ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
                    vu0_move_against_xyz(&position, (u8*)&this->position, &direction, 267.563f);
                    running_attack->position = position;
                    FieldVec4A* source = &rotation;
                    *(FieldVec4A*)((u8*)running_attack + 0x90) = *source;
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
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
