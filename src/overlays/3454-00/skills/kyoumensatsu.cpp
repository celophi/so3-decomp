#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

extern u8 D_3E0490[];

/**
 * @brief Update Kyoumensatsu: create an attack with seven hit windows. Three times Nel turns to the target and the attack is moved to her new position.
 */
void BattleNelActor::update_kyoumensatsu_skill()
{
    if (g_battle->status->phase >= 6)
    {
        ability_effect.object = 0;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
    {
        stop_nel_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(ability)];
        sequencer = (BattleSequencer*)((int)battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, (s32)5)));
        BattleAttackSettings settings;
        settings.data = ability_data;
        settings.model_entry = 0;
        settings.shape_entry = 1;
        settings.animation_entry = 2;
        settings.position = &position;
        settings.rotation = &rotation;
        s32 model = (s32)this->model;
        settings.parent = (BattleScene*)model;
        settings.emitter_count = 0xB;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 15.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->add_window((s32)4, (float)33.0f, (float)41.0f);
            attack->add_window((s32)4, (float)50.0f, (float)58.0f);
            s32 third_window = attack->add_window((s32)4, (float)75.0f, (float)83.0f);
            s32 fourth_window = attack->add_window((s32)4, (float)94.0f, (float)106.0f);
            s32 fifth_window = attack->add_window((s32)8, (float)140.0f, (float)155.0f);
            s32 sixth_window = attack->add_window((s32)8, (float)160.0f, (float)162.0f);
            s32 seventh_window = attack->add_window((s32)8, (float)209.0f, (float)215.0f);
            attack->set_all_windows_resistance(0x20);
            attack->set_window_knockback(third_window, 22.0f, 28.0f);
            attack->set_window_down_chance(third_window, 0xFF);
            attack->set_window_knockback(fourth_window, 28.0f, 52.0f);
            attack->set_window_down_chance(fourth_window, 0xFF);
            attack->set_window_sound(fourth_window, 0x18D);
            attack->set_window_knockback(fifth_window, 6.0f, 20.0f);
            attack->set_window_down_chance(fifth_window, 0xFF);
            attack->set_window_sound(fifth_window, 0x18E);
            attack->set_window_knockback(sixth_window, 20.0f, 54.0f);
            attack->set_window_down_chance(sixth_window, 0xFF);
            attack->set_window_sound(sixth_window, 0x18E);
            attack->set_window_knockback(seventh_window, 20.0f, 60.0f);
            attack->set_window_down_chance(seventh_window, 0xFF);
            attack->set_window_sound(seventh_window, 0x18D);
            ability_effect.pool = settings.pool;
            ability_effect.slot = settings.slot;
            ability_effect.serial = settings.serial;
        }

        ability_effect.object = attack;
        break;
    }
    case 5:
    case 3:
    case 1:
        Battle2B2050Object2* turn_entry = (Battle2B2050Object2*)((s32)D_3E0490 + (step >> 1) * 0x10);

        if (!(battle_get_part_frame(&part_set) < turn_entry->unk00))
        {
            turn_to_actor(target, turn_entry->unk04);
            action_step++;
        }

        break;
    case 6:
    case 4:
    case 2:
        s32 strike = (step - 1) >> 1;
        Battle2B2050Object2* move_entry = &((Battle2B2050Object2*)D_3E0490)[strike];

        if (!(battle_get_part_frame(&part_set) < move_entry->unk08))
        {
            BattleEffect* current_attack = ability_effect.object;

            if (current_attack != 0)
            {
                FieldVec4A facing;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&facing);
                vu0_move_against_xyz(&current_attack->position, &position, &facing, move_entry->unk0c);
                const FieldVec4A* direction = (const FieldVec4A*)&rotation;
                current_attack->rotation = *direction;

                if (strike == 1)
                {
                    current_attack->hit_interval = 5.0f;
                }
                else if (strike == 2)
                {
                    current_attack->hit_interval = 15.0f;
                }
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
