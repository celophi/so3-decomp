#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/lib/vector.h"

class BattleGeneralAttack;
struct BattleIndexedData;

extern const AlbelSlashStep D_3E1C70[];

/**
 * @brief Replace the running sequencer with the one of the next pair of slashes.
 * @param self Actor to work on.
 * @param entry Entry of the skill data that holds the new sequence.
 */
static inline void start_souhazan_section(BattleAlbelActor* self, s32 entry)
{
    self->release_sequencer(20);

    self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[self->find_ability_slot(self->ability)], entry));
}

/**
 * @brief Run Albel's Mugen Souhazan. Two pairs of slashes follow each other for as long as the player chains it.
 */
void BattleAlbelActor::update_albel_mugen_souhazan()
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
        action_step = 1;

        release_sequencer(3);

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(ability)], 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (107, g_mugen_souhazan_cpp_name) BattleDebugText, g_mugen_souhazan_sequencer_text);
        }

        BattleGeneralAttack* attack = new (111, g_mugen_souhazan_cpp_name) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->set_actors(target, this);
            attack->set_attack(2, ability);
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
                s32 slot = manager->add(attack, 1, 2);

                if (slot >= 0)
                {
                    attack->pool = 2;
                    attack->slot = slot;
                    attack->hit_interval = 12.0f;
                    has_failed = 0;
                    attack->add_window(4, 63.0f, 73.0f);
                    s32 second_window = attack->add_window(8, 83.0f, 90.0f);
                    attack->add_window(16, 109.0f, 116.0f);
                    s32 last_window = attack->add_window(32, 129.0f, 135.0f);
                    attack->windows[2].is_enabled = 0;
                    attack->windows[3].is_enabled = 0;
                    attack->set_all_windows_resistance(0x20);
                    attack->set_window_sound(second_window, 0x13C);
                    attack->set_window_knockback(second_window, 35.0f, 16.0f);
                    attack->set_window_sound(last_window, 0x13C);
                    attack->set_window_knockback(last_window, 35.0f, 16.0f);
                    skill_effect.pool = 2;
                    skill_effect.slot = slot;
                    skill_effect.serial = manager->get_serial(2, slot);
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
            battle_show_debug_text(new (174, g_mugen_souhazan_cpp_name) BattleDebugText, g_mugen_souhazan_effect_text);
        }

        break;
    }
    case 1:
    {
        if (action_counter2 == 0 && check_chain_input(0x1A, 0, -1) != 0)
        {
            action_counter2 = 1;
        }

        s32 marker;

        if (motion_player.get_marker((float*)&marker))
        {
            action_step = 6;
            motion_player.set_hold(1);
            start_souhazan_section(this, 6);
        }

        break;
    }
    case 2:
        if (action_counter2 == 0 && check_chain_input(0x1A, 0, -1) != 0)
        {
            action_counter2 = 1;
        }

        if (motion_player.is_held() != 0)
        {
            BattleGeneralAttack* attack = skill_effect.object;

            if (attack != 0)
            {
                bool is_loaded = skill_effect.is_registered();

                if (!is_loaded)
                {
                    skill_effect.object = 0;
                    attack = 0;
                }
            }

            bool has_ended = 1;

            if (g_battle->status->phase < 6 && action_counter2 != 0 && pay_skill_step_fury(0x1A, 0, 1) != 0)
            {
                motion_player.set_frame(93.0f);

                if (attack != 0)
                {
                    attack->motion_player.set_frame(93.0f);
                    attack->enable_window(2);
                    attack->enable_window(3);
                }

                action_step = 8;
                action_counter2 = 0;
                has_ended = 0;
                start_souhazan_section(this, 7);
            }

            if (has_ended)
            {
                motion_player.set_frame(190.0f);

                if (attack != 0)
                {
                    attack->motion_player.set_frame(190.0f);
                }

                skill_effect.object = 0;
                action_step = 5;
            }

            motion_player.resume();
        }

        break;
    case 3:
        if (action_counter2 == 0 && check_chain_input(0x1A, 0, -1) != 0)
        {
            action_counter2 = 1;
        }

        if (motion_player.is_held() != 0)
        {
            BattleGeneralAttack* attack = skill_effect.object;

            if (attack != 0)
            {
                bool is_loaded = skill_effect.is_registered();

                if (!is_loaded)
                {
                    skill_effect.object = 0;
                    attack = 0;
                }
            }

            bool has_ended = 1;

            if (g_battle->status->phase < 6 && action_counter2 != 0 && pay_skill_step_fury(0x1A, 0, 1) != 0)
            {
                motion_player.skip_movement();
                motion_player.set_frame(55.0f);

                if (attack != 0)
                {
                    attack->motion_player.set_frame(55.0f);
                    attack->enable_window(0);
                    attack->enable_window(1);
                    FieldVec4A heading;
                    ((FieldVec4B*)&this->rotation)->lib_quaternion_inverse_z_direction(&heading);
                    vu0_move_against_xyz(&attack->position, &this->position, &heading, 38.701f);
                    const FieldVec4A* rotation = &this->rotation;
                    attack->rotation = *rotation;
                }

                action_step = 6;
                action_counter2 = 0;
                has_ended = 0;
                start_souhazan_section(this, 6);
            }

            if (has_ended)
            {
                motion_player.set_frame(142.0f);

                if (attack != 0)
                {
                    attack->motion_player.set_frame(190.0f);
                }

                skill_effect.object = 0;
                action_step = 4;
            }

            motion_player.resume();
        }

        break;
    case 4:
        if (motion_player.is_held() != 0)
        {
            ability_active = 0;
            motion_player.set_hold(0);
            motion_player.resume();
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    case 5:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            motion_player.set_hold(0);
            motion_player.resume();
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    case 6:
    case 7:
    case 8:
    case 9:
    {
        const AlbelSlashStep* turn = &D_3E1C70[action_step - 6];

        if (!(motion_player.get_frame() < turn->turn_frame))
        {
            turn_to_actor(target, turn->turn_rate);
            action_step += 4;
        }

        break;
    }
    case 10:
    case 11:
    case 12:
    case 13:
    {
        const AlbelSlashStep* move = &D_3E1C70[action_step - 10];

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
            }

            if (action_step == 11)
            {
                action_step = 2;
            }
            else if (action_step == 13)
            {
                action_step = 3;
            }
            else
            {
                action_step -= 3;
            }
        }

        break;
    }
    }
}
