#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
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
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Stop Splitting Sky: release its sounds, and fade the hit effect out.
 */
void BattleNelActor::stop_splitting_sky()
{
    ability_active = 0;
    BattleSequencer* sequencer = this->sequencer;

    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            ability_effect.object = 0;
            ability_effect.pool = -1;
            ability_effect.slot = -1;
            ability_effect.serial = -1;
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
    FieldVec4A start_position;
    FieldVec4A start_rotation;

    if (g_battle->status->phase >= 6)
    {
        motion_player.set_repeat(0);
        action_step = 100;
        ability_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
        stop_nel_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (69, g_fujin_seiraiha_cpp_name) BattleDebugText, g_fujin_seiraiha_sequencer_text);
        }

        BattleGeneralAttack* attack = new (72, g_fujin_seiraiha_cpp_name) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->set_actors(target, this);
            s32 ability = this->ability;
            attack->set_attack(2, ability);
            attack->follows_owner_position = 1;
            attack->follows_owner_rotation = 1;
            start_position = position;
            attack->position = start_position;
            start_rotation = rotation;
            attack->rotation = start_rotation;
            s32 shape = battle_get_indexed_entry(ability_data, 2);
            shape = battle_copy_aligned(shape, battle_get_indexed_entry(ability_data, 3) - shape);
            bool has_failed = 1;

            if (shape != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 1), shape, 1) & 0xFF)
                {
                    BattleEffectManager* effects = get_effect_manager();
                    s32 slot = effects->add(attack, 1, 2);

                    if (slot >= 0)
                    {
                        attack->pool = 2;
                        attack->slot = slot;
                        attack->hit_interval = 25.0f;
                        has_failed = 0;
                        attack->add_window(4, 175.0f, 213.0f);
                        ability_effect.pool = 2;
                        ability_effect.slot = slot;
                        ability_effect.serial = effects->get_serial(2, slot);
                    }
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        if (attack == 0)
        {
            battle_show_debug_text(new (120, g_fujin_seiraiha_cpp_name) BattleDebugText, g_fujin_seiraiha_object_text);
        }

        ability_effect.object = attack;
        break;
    case 1:
        if (motion_player.get_marker((float*)&marker))
        {
            action_step++;
            unk2f40 = 0.0f;
            motion_player.set_repeat(1);
            BattleGeneralAttack* looping_attack = (BattleGeneralAttack*)ability_effect.object;

            if (looping_attack != 0)
            {
                bool is_loaded = ability_effect.is_registered();

                if (is_loaded)
                {
                    looping_attack->motion_player.set_repeat(1);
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
            motion_player.set_repeat(0);
            BattleGeneralAttack* ending_attack = (BattleGeneralAttack*)ability_effect.object;

            if (ending_attack != 0)
            {
                bool is_still_loaded = ability_effect.is_registered();

                if (is_still_loaded)
                {
                    ending_attack->motion_player.set_repeat(0);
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
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
