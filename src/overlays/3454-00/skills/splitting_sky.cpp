#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Stop Splitting Sky: release its sounds, end the motion loop of the hit effect and fade it out.
 */
void BattleNelActor::stop_splitting_sky()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                set_motion_repeat(&effect->part_set, 0);
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

/**
 * @brief Update Splitting Sky. The hitting part of the motion repeats as long as the button is pressed again in time and the fury can be paid.
 */
void BattleNelActor::update_splitting_sky_skill()
{
    s32 marker;

    if (g_battle->status->phase >= 6)
    {
        set_motion_repeat(&part_set, 0);
        action_step = 100;
        ability_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
    {
        stop_nel_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 5));
        BattleAttackSettings settings;
        settings.model_entry = 0;
        settings.data = ability_data;
        settings.animation_entry = 1;
        settings.shape_entry = 2;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 10.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->follows_owner_position = 1;
            attack->follows_owner_rotation = 1;
            attack->follows_owner_direction = 0;
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->add_window(4, 175.0f, 213.0f);
            ability_effect.pool = settings.pool;
            ability_effect.slot = settings.slot;
            ability_effect.serial = settings.serial;
        }

        ability_effect.object = attack;
        break;
    }
    case 1:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            action_step++;
            unk2f40 = 0.0f;
            set_motion_repeat(&part_set, 1);
            BattleGeneralAttack* looping_attack = (BattleGeneralAttack*)ability_effect.object;

            if (looping_attack != 0)
            {
                bool is_loaded = ability_effect.is_registered();

                if (is_loaded)
                {
                    battle_set_part_frame((BattlePartSet*)looping_attack->part_set.parts, battle_get_part_frame(&part_set));
                    set_motion_repeat((BattlePartSet*)looping_attack->part_set.parts, 1);
                    return;
                }

                ability_effect.object = 0;
            }
        }

        break;
    case 2:
        if (action_counter2 == 0 && check_chain_input(0x1A, 0, -100) != 0)
        {
            action_counter2 = 1;
        }

        float loop_time = unk2f40 + g_frame_ticks;
        unk2f40 = loop_time;

        if (!(loop_time < 4.0f))
        {
            unk2f40 = 0.0f;

            if (action_counter2 != 0 && pay_skill_step_fury(0x1A, 0, 1) != 0)
            {
                action_counter2 = 0;
                return;
            }

            action_step++;
            set_motion_repeat(&part_set, 0);
            BattleGeneralAttack* ending_attack = (BattleGeneralAttack*)ability_effect.object;

            if (ending_attack != 0)
            {
                bool is_still_loaded = ability_effect.is_registered();

                if (is_still_loaded)
                {
                    set_motion_repeat((BattlePartSet*)ending_attack->part_set.parts, 0);
                }

                ability_effect.object = 0;
            }

            BattleSequencer* looping_sequencer = sequencer;

            if (looping_sequencer != 0)
            {
                looping_sequencer->signals[7] = 1;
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
