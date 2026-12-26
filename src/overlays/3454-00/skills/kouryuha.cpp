#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/albel.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

/**
 * @brief Run Albel's Kouryuha: one attack with nine hit windows that overlap.
 */
void BattleAlbelActor::update_albel_kouryuha()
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
        loop_motion_section(6, 3, 3, 0);
        release_sequencer(3);

        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, 5));
        BattleAttackSettings settings;
        settings.data = skill_data;
        settings.model_entry = 0;
        settings.animation_entry = 2;
        settings.shape_entry = 1;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 8.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->add_window(8, 115.0f, 149.0f);
            attack->add_window(0x10, 136.0f, 163.0f);
            attack->add_window(8, 163.0f, 192.0f);
            attack->add_window(0x10, 176.0f, 207.0f);
            attack->add_window(8, 203.0f, 231.0f);
            attack->add_window(0x10, 215.0f, 244.0f);
            attack->add_window(4, 145.0f, 175.0f);
            attack->add_window(4, 185.0f, 220.0f);
            attack->add_window(4, 226.0f, 260.0f);
            attack->set_all_windows_resistance(0x20);
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = attack;
        break;
    }
    case 1:
        if (!(battle_get_part_frame(&part_set) < 93.0f))
        {
            turn_to_actor(target, 0.16666667f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 105.0f))
        {
            BattleGeneralAttack* running_attack = skill_effect.object;

            if (running_attack != 0)
            {
                running_attack->rotation = rotation;
            }

            action_step++;
            return;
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
