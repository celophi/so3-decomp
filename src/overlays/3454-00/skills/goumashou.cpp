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
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/skills/albel.h"

struct BattleIndexedData;

extern Battle2B2050Object2 D_3E0320[];

/** @brief Run Albel's Goumashou: one attack with four hit windows, turning to the target twice. */
void BattleAlbelActor::update_albel_goumashou()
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
        sequencer = (BattleSequencer*)((int)battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, (s32)5)));
        BattleAttackSettings settings;
        settings.data = skill_data;
        settings.model_entry = 0;
        settings.animation_entry = 2;
        settings.shape_entry = 1;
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
            attack->shape_node = (void*)lib_find_named_entry(attack->model, (const char*)D_3E06E0);
            s32 first_window = attack->add_window(4, 52.0f, 58.0f);
            s32 second_window = attack->add_window(4, 69.0f, 75.0f);
            s32 third_window = attack->add_window(8, 92.0f, 101.0f);
            s32 last_window = attack->add_window(8, 114.0f, 124.0f);
            attack->set_all_windows_resistance((s32)0x20);
            attack->set_window_knockback(first_window, (float)60.0f, (float)0.0f);
            attack->set_window_knockback(second_window, (float)60.0f, (float)0.0f);
            attack->set_window_knockback(third_window, (float)46.0f, (float)20.0f);
            attack->set_window_down_chance(third_window, (u32)0xFF);
            attack->set_window_knockback(last_window, (float)60.0f, (float)25.0f);
            attack->set_window_down_chance(last_window, (u32)0xFF);
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = (BattleGeneralAttack*)attack;
        break;
    }
    case 1:
    case 3:
        Battle2B7510Object* turn = (Battle2B7510Object*)&D_3E0320[action_step >> 1];

        if (!(battle_get_part_frame(&part_set) < turn->unk00))
        {
            turn_to_actor(target, turn->unk04);
            action_step++;
        }

        break;
    case 2:
    case 4:
        s32 index = (action_step - 1) >> 1;
        Battle2B2050Object2* move = &D_3E0320[index];

        if (!(battle_get_part_frame(&part_set) < move->unk08))
        {
            BattleEffect* running_attack = (BattleEffect*)skill_effect.object;

            if (running_attack != 0)
            {
                FieldVec4A heading;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&heading);
                vu0_move_against_xyz(&running_attack->position, &position, &heading, move->unk0c);
                const FieldVec4A* direction = &rotation;
                running_attack->rotation = *direction;

                if (index == 0)
                {
                    running_attack->hit_interval = 4.0f;
                }
                else
                {
                    running_attack->hit_interval = 15.0f;
                }
            }

            action_step++;

            if (action_step >= 5)
            {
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
