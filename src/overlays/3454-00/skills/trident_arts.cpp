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
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

extern Battle2D0EB0Object6 D_3E0400[];

/**
 * @brief Stop Trident Arts: release its sounds and fade the hit effect out.
 */
void BattleMariaActor::stop_trident_arts()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        ability_effect.release(0.035714287f);
    }
    else
    {
        ability_effect.object = 0;
    }
}

/**
 * @brief Update Trident Arts: create an attack with three hit windows. Maria turns to the target before the second and the third kick.
 */
void BattleMariaActor::update_trident_arts_skill()
{
    s32 kick;
    u8 step = action_step;

    switch (step)
    {
    case 0:
    {
        stop_maria_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&part_set, (u8)0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(ability)];
        sequencer = (BattleSequencer*)((int)battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, (s32)5)));
        BattleAttackSettings settings;
        settings.data = ability_data;
        settings.model_entry = 0;
        settings.animation_entry = 1;
        settings.shape_entry = 2;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.parent = model;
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
            attack->shape_node = (void*)lib_find_named_entry(attack->model, (const char*)D_3E05E8);
            s32 first_window = attack->add_window(4, 14.0f, 22.0f);
            s32 second_window = attack->add_window(4, 50.0f, 59.0f);
            s32 third_window = attack->add_window(4, 83.0f, 96.0f);
            attack->set_window_knockback(first_window, 20.0f, 45.0f);
            attack->set_window_knockback_resistance(first_window, 0x20);
            attack->set_window_knockback(second_window, 40.0f, 50.0f);
            attack->set_window_knockback_resistance(second_window, 0x20);
            attack->set_window_knockback(third_window, 70.0f, 35.0f);
            attack->set_window_knockback_resistance(third_window, 0x20);
            ability_effect.pool = settings.pool;
            ability_effect.slot = settings.slot;
            ability_effect.serial = settings.serial;
        }

        ability_effect.object = attack;
        break;
    }
    case 1:
    case 3:
        kick = step != 1;
        Battle2D0EB0Object6* turn_entry = &D_3E0400[kick];

        if (!(battle_get_part_frame(&part_set) < turn_entry->unk00))
        {
            turn_to_actor(target, turn_entry->unk04);
            action_step++;
        }

        break;
    case 2:
    case 4:
        kick = step != 2;
        float frame = battle_get_part_frame(&part_set);
        Battle2D0EB0Object6* follow_entry = &D_3E0400[kick];

        if (!(frame < follow_entry->unk08))
        {
            BattleEffect* current_attack = ability_effect.object;

            if (current_attack != 0)
            {
                current_attack->rotation = rotation;
            }

            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
