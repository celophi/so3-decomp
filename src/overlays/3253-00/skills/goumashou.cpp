#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/lib/vector.h"

struct BattleIndexedData;

extern const AlbelSlashStep D_3E1CD0[];

/**
 * @brief Run Albel's Goumashou: one attack with four hit windows, turning to the target twice.
 */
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

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(ability)], 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (80, g_goumashou_cpp_name) BattleDebugText, g_goumashou_sequencer_text);
        }

        BattleGeneralAttack* attack = new (84, g_goumashou_cpp_name) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->set_actors(target, this);
            attack->set_attack(2, ability);
            attack->model->linked = model;
            FieldVec4A position = this->position;
            attack->position = position;
            FieldVec4A rotation = this->rotation;
            attack->rotation = rotation;
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            s32 shape_source = battle_get_indexed_entry(data, 1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0 && attack->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 2), shape_data, 1) & 0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(attack, 1, 4);

                if (slot >= 0)
                {
                    attack->pool = 4;
                    attack->slot = slot;
                    attack->hit_interval = 15.0f;
                    has_failed = 0;
                    s32 first_window = attack->add_window(4, 52.0f, 58.0f);
                    s32 second_window = attack->add_window(4, 69.0f, 75.0f);
                    s32 third_window = attack->add_window(8, 92.0f, 101.0f);
                    s32 last_window = attack->add_window(8, 114.0f, 124.0f);
                    attack->set_all_windows_resistance(0x20);
                    attack->set_window_knockback(first_window, 60.0f, 0.0f);
                    attack->set_window_knockback(second_window, 60.0f, 0.0f);
                    attack->set_window_knockback(third_window, 52.0f, 20.0f);
                    attack->set_window_down_chance(third_window, 0xFF);
                    attack->set_window_knockback(last_window, 60.0f, 25.0f);
                    attack->set_window_down_chance(last_window, 0xFF);
                    skill_effect.pool = 4;
                    skill_effect.slot = slot;
                    skill_effect.serial = manager->get_serial(4, slot);
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        skill_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (149, g_goumashou_cpp_name) BattleDebugText, g_goumashou_effect_text);
        }

        break;
    }
    case 1:
    case 3:
    {
        const AlbelSlashStep* turn = &D_3E1CD0[action_step >> 1];

        if (!(motion_player.get_frame() < turn->turn_frame))
        {
            turn_to_actor(target, turn->turn_rate);
            action_step++;
        }

        break;
    }
    case 2:
    case 4:
    {
        s32 index = (action_step - 1) >> 1;
        const AlbelSlashStep* move = &D_3E1CD0[index];

        if (!(motion_player.get_frame() < move->move_frame))
        {
            BattleGeneralAttack* attack = skill_effect.object;

            if (attack != 0)
            {
                FieldVec4A heading;
                ((FieldVec4B*)&this->rotation)->lib_quaternion_inverse_z_direction(&heading);
                vu0_move_against_xyz(&attack->position, &this->position, &heading, move->distance);
                const FieldVec4A* rotation = &this->rotation;
                attack->rotation = *rotation;

                if (index == 0)
                {
                    attack->hit_interval = 4.0f;
                }
                else
                {
                    attack->hit_interval = 15.0f;
                }
            }

            action_step++;

            if (action_step >= 5)
            {
                skill_effect.object = 0;
            }
        }

        break;
    }
    default:
    {
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
    }
}
