#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/lib/scene.h"

/**
 * @brief Stop what is left of Star Fall: release its two moving sounds and fade the effect out.
 */
void BattleRogerActor::stop_roger_skill_effects()
{
    BattleSequencer* first_sequencer = first_sound_sequencer;

    if (first_sequencer != 0)
    {
        g_battle->app->sequencers->schedule_release(first_sequencer, 3);
        first_sound_sequencer = 0;
    }

    BattleSequencer* second_sequencer = second_sound_sequencer;

    if (second_sequencer != 0)
    {
        g_battle->app->sequencers->schedule_release(second_sequencer, 3);
        second_sound_sequencer = 0;
    }

    star_fall_effect.release(0.035714287f);
}

/**
 * @brief Update Star Fall: at frame 60 create the attack at the target with its ten hit windows, and let two sounds follow nodes of it.
 */
void BattleRogerActor::update_star_fall_skill()
{
    FieldVec4A target_position;

    if (g_battle->status->phase >= 6)
    {
        BattleSequencer* first_sequencer = first_sound_sequencer;

        if (first_sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(first_sequencer, 3);
            first_sound_sequencer = 0;
        }

        BattleSequencer* second_sequencer = second_sound_sequencer;

        if (second_sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(second_sequencer, 3);
            second_sound_sequencer = 0;
        }
    }

    switch (action_step)
    {
    case 0:
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        for (s32 i = 0; i < 10; i++)
        {
            mines[i].release(0.035714287f);
        }

        end_tri_funnel();
        stop_roger_skill_effects();
        ability_active = 1;
        has_placed_object = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (65, g_star_fall_cpp_name) BattleDebugText, g_star_fall_sequencer00_text);
        }

        BattleGeneralAttack* attack = new (68, g_star_fall_cpp_name) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->set_actors(target, this);
            s32 ability = this->ability;
            attack->set_attack(2, ability);
            attack->emitter_count = 8;
            target_position = target->position;
            attack->position = target_position;
            s32 shape = battle_get_indexed_entry(ability_data, 1);
            shape = battle_copy_aligned(shape, battle_get_indexed_entry(ability_data, 2) - shape);
            bool has_failed = 1;

            if (shape != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 2), shape, 1) & 0xFF)
                {
                    BattleEffectManager* effects = get_effect_manager();
                    s32 slot = effects->add(attack, 1, 2);

                    if (slot >= 0)
                    {
                        attack->pool = 2;
                        has_failed = 0;
                        attack->slot = slot;
                        attack->hit_interval = 10.0f;
                        attack->add_window(4, 86.0f, 200.0f);
                        attack->add_window(0x10, 114.0f, 238.0f);
                        s32 third_window = attack->add_window(0x20, 213.0f, 220.0f);
                        s32 fourth_window = attack->add_window(0x20, 221.0f, 256.0f);
                        attack->add_window(8, 225.0f, 250.0f);
                        s32 sixth_window = attack->add_window(0x20, 265.0f, 270.0f);
                        s32 seventh_window = attack->add_window(0x20, 271.0f, 307.0f);
                        s32 eighth_window = attack->add_window(0x40, 326.0f, 330.0f);
                        s32 ninth_window = attack->add_window(0x40, 336.0f, 420.0f);
                        s32 last_window = attack->add_window(0x40, 430.0f, 435.0f);
                        attack->set_window_knockback(third_window, 10.0f, 30.0f);
                        attack->set_window_knockback(sixth_window, 10.0f, 30.0f);
                        attack->set_window_knockback(eighth_window, 10.0f, 40.0f);
                        attack->set_window_knockback(last_window, 10.0f, 60.0f);
                        attack->set_window_down_chance(third_window, 0xFF);
                        attack->set_window_down_chance(fourth_window, 0xFF);
                        attack->set_window_down_chance(sixth_window, 0xFF);
                        attack->set_window_down_chance(seventh_window, 0xFF);
                        attack->set_window_down_chance(eighth_window, 0xFF);
                        attack->set_window_down_chance(ninth_window, 0xFF);
                        attack->set_window_down_chance(last_window, 0xFF);
                        star_fall_effect.pool = 2;
                        star_fall_effect.slot = slot;
                        star_fall_effect.serial = effects->get_serial(2, slot);
                        first_sound_sequencer = start_transform_sequencer((LibTransform*)(void*)lib_find_renderable_entry(attack->model, g_moai_text),
                                                                                     (void*)battle_get_indexed_entry(ability_data, 6), 0);

                        if (first_sound_sequencer == 0)
                        {
                            battle_show_debug_text(new (125, g_star_fall_cpp_name) BattleDebugText, g_star_fall_sequencer01_text);
                        }

                        second_sound_sequencer = start_transform_sequencer((LibTransform*)(void*)lib_find_renderable_entry(attack->model, g_ufo_text),
                                                                                      (void*)battle_get_indexed_entry(ability_data, 7), 0);

                        if (second_sound_sequencer == 0)
                        {
                            battle_show_debug_text(new (128, g_star_fall_cpp_name) BattleDebugText, g_star_fall_sequencer02_text);
                        }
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

        star_fall_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (138, g_star_fall_cpp_name) BattleDebugText, g_star_fall_object_text);
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(0);

            BattleSequencer* finished_first_sequencer = first_sound_sequencer;

            if (finished_first_sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(finished_first_sequencer, 0);
                first_sound_sequencer = 0;
            }

            BattleSequencer* finished_second_sequencer = second_sound_sequencer;

            if (finished_second_sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(finished_second_sequencer, 0);
                second_sound_sequencer = 0;
            }
        }

        break;
    }
}
