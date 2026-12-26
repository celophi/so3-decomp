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
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

class BattlePlayerActor;

struct BattleGeneralAttack;

extern u8 D_3E02C0[];

/**
 * @brief Run Albel's Mugen Souhazan. Two pairs of slashes follow each other for as long as the player chains it.
 */
void BattleAlbelActor::update_albel_mugen_souhazan()
{
    s32 marker;

    if (g_battle->status->phase >= 6)
    {
        skill_effect.object = 0;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
    {
        prepare_skill();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step = 1;
        release_sequencer(3);

        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, (s32)5));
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
        settings.hit_interval = 12.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->add_window(4, 63.0f, 73.0f);
            s32 second_window = attack->add_window(8, 83.0f, 90.0f);
            s32 third_window = attack->add_window(0x10, 109.0f, 116.0f);
            s32 last_window = attack->add_window(0x20, 129.0f, 135.0f);
            s32 last_window_index = last_window;
            attack->windows[third_window].is_enabled = 0;
            attack->windows[last_window].is_enabled = 0;
            attack->set_all_windows_resistance((s32)0x20);
            attack->set_window_sound(second_window, (u32)0x16E);
            attack->set_window_knockback(second_window, (float)35.0f, (float)16.0f);
            attack->set_window_sound(last_window_index, (u32)0x16E);
            attack->set_window_knockback(last_window_index, (float)35.0f, (float)16.0f);
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = attack;
        break;
    }
    case 1:
        if (action_counter2 == 0 && ((BattlePlayerActor*)((void*)this))->check_chain_input((s32)0x1A, (s32)0, -1) != 0)
        {
            action_counter2 = 1;
        }

        if (get_motion_marker(&part_set, (float*)((void*)&marker)))
        {
            action_step = 6;
            set_motion_hold(&part_set, (u8)1);
            release_sequencer(20);

            sequencer = battle_start_sequencer(
                this, (void*)battle_get_indexed_entry(
                          (BattleIndexedData*)(void*)(&ability_data[find_ability_slot(ability)]), (s32)6));
            return;
        }
    default:
        break;
    case 2:
        if (action_counter2 == 0 && ((BattlePlayerActor*)((void*)this))->check_chain_input((s32)0x1A, (s32)0, -1) != 0)
        {
            action_counter2 = 1;
        }

        if (is_motion_held(&part_set) != 0)
        {
            BattleGeneralAttack* first_attack = skill_effect.object;

            if (first_attack != 0)
            {
                bool is_first_attack_loaded = skill_effect.is_registered();

                if (!is_first_attack_loaded)
                {
                    skill_effect.object = 0;
                    first_attack = 0;
                }
            }

            bool ends_first = 1;

            if (g_battle->status->phase < 6 && action_counter2 != 0 && ((BattlePlayerActor*)((void*)this))->pay_skill_step_fury((s32)0x1A, (s32)0, (s32)1) != 0)
            {
                battle_set_part_frame(&part_set, (float)93.0f);

                if (first_attack != 0)
                {
                    battle_set_part_frame(&first_attack->part_set, (float)93.0f);
                    first_attack->windows[2].is_enabled = 1;
                    first_attack->windows[3].is_enabled = 1;
                }

                action_step = 8;
                action_counter2 = 0;
                BattleSequencer* chain_sequencer = sequencer;
                ends_first = 0;

                if (chain_sequencer != 0)
                {
                    g_battle->app->sequencers->schedule_release(chain_sequencer, 20);
                    sequencer = 0;
                }

                sequencer = battle_start_sequencer(
                    this, (void*)battle_get_indexed_entry(
                              (BattleIndexedData*)(void*)(&ability_data[find_ability_slot(ability)]), (s32)7));
            }

            if (ends_first)
            {
                battle_set_part_frame(&part_set, (float)190.0f);

                if (first_attack != 0)
                {
                    battle_set_part_frame(&first_attack->part_set, (float)190.0f);
                }

                skill_effect.object = 0;
                action_step = 5;
            }

            resume_motion(&part_set);
            return;
        }

        break;
    case 3:
        if (action_counter2 == 0 && ((BattlePlayerActor*)((void*)this))->check_chain_input((s32)0x1A, (s32)0, -1) != 0)
        {
            action_counter2 = 1;
        }

        if (is_motion_held(&part_set) != 0)
        {
            BattleGeneralAttack* second_attack = skill_effect.object;

            if (second_attack != 0)
            {
                bool is_second_attack_loaded = skill_effect.is_registered();

                if (!is_second_attack_loaded)
                {
                    skill_effect.object = 0;
                    second_attack = 0;
                }
            }

            bool ends_second = 1;

            if (g_battle->status->phase < 6 && action_counter2 != 0 && ((BattlePlayerActor*)((void*)this))->pay_skill_step_fury((s32)0x1A, (s32)0, (s32)1) != 0)
            {
                skip_motion_movement(&part_set);
                battle_set_part_frame(&part_set, (float)55.0f);

                if (second_attack != 0)
                {
                    battle_set_part_frame(&second_attack->part_set, (float)55.0f);
                    second_attack->windows[0].is_enabled = 1;
                    second_attack->windows[1].is_enabled = 1;
                    FieldVec4A heading;
                    ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&heading);
                    vu0_move_against_xyz(&second_attack->position, &position, &heading, 38.701f);
                    const FieldVec4A* direction = &rotation;
                    second_attack->rotation = *direction;
                }

                action_step = 6;
                action_counter2 = 0;
                BattleSequencer* second_chain_sequencer = sequencer;
                ends_second = 0;

                if (second_chain_sequencer != 0)
                {
                    g_battle->app->sequencers->schedule_release(second_chain_sequencer, 20);
                    sequencer = 0;
                }

                sequencer = battle_start_sequencer(
                    this, (void*)battle_get_indexed_entry(
                              (BattleIndexedData*)(void*)(&ability_data[find_ability_slot(ability)]), (s32)6));
            }

            if (ends_second)
            {
                battle_set_part_frame(&part_set, (float)142.0f);

                if (second_attack != 0)
                {
                    battle_set_part_frame(&second_attack->part_set, (float)190.0f);
                }

                skill_effect.object = 0;
                action_step = 4;
            }

            resume_motion(&part_set);
            return;
        }

        break;
    case 4:
        if (is_motion_held(&part_set) != 0)
        {
            ability_active = 0;
            set_motion_hold(&part_set, (u8)0);
            resume_motion(&part_set);
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* held_sequencer = sequencer;

            if (held_sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(held_sequencer, 3);
                sequencer = 0;
                return;
            }
        }

        break;
    case 5:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            set_motion_hold(&part_set, (u8)0);
            resume_motion(&part_set);
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* finished_sequencer = sequencer;

            if (finished_sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(finished_sequencer, 3);
                sequencer = 0;
                return;
            }
        }

        break;
    case 9:
    case 8:
    case 7:
    case 6:
        Battle2B7510Object* turn = (Battle2B7510Object*)((s32)D_3E02C0 + (step - 6) * 0x10);

        if (!(battle_get_part_frame(&part_set) < turn->unk00))
        {
            turn_to_actor(target, turn->unk04);
            action_step += 4;
            return;
        }

        break;
    case 0xD:
    case 0xC:
    case 0xB:
    case 10:
        Battle2B17D0Object5* move = (Battle2B17D0Object5*)((s32)D_3E02C0 + (step - 10) * 0x10);

        if (!(battle_get_part_frame(&part_set) < move->unk08))
        {
            BattleGeneralAttack* running_attack = skill_effect.object;

            if (running_attack != 0)
            {
                FieldVec4A move_direction;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&move_direction);
                vu0_move_against_xyz(&running_attack->position, &position, &move_direction, move->unk0c);
                const FieldVec4A* direction = &rotation;
                running_attack->rotation = *direction;
            }

            u8 next_step = action_step;

            if (next_step == 0xB)
            {
                action_step = 2;
                return;
            }

            if (next_step == 0xD)
            {
                action_step = 3;
                return;
            }

            action_step = next_step - 3;
        }

        break;
    }
}
