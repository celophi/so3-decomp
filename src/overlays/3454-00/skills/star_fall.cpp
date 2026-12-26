#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleEffect;
struct BattleIndexedData;

class LibTransform;

extern u8 D_3E0A68[];
extern u8 D_3E0A70[];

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

    BattleEffect* effect = star_fall_effect.object;

    if (effect != 0)
    {
        bool is_loaded = star_fall_effect.is_registered();

        if (is_loaded != 0)
        {
            effect->is_fading = 1;
            effect->fade_rate = 0.035714287f;
        }

        star_fall_effect.clear();
    }
}

/**
 * @brief Update Star Fall: at frame 60 create the attack at the target with its ten hit windows, and let two sounds follow nodes of it.
 */
void BattleRogerActor::update_star_fall_skill()
{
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
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 60.0f))
        {
            action_step++;
            release_sequencer(3);

            BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(ability)];
            sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, (s32)5));
            BattleAttackSettings settings;
            settings.data = ability_data;
            settings.model_entry = 0;
            settings.animation_entry = 2;
            settings.shape_entry = 1;
            settings.position = &target->position;
            settings.emitter_count = 8;
            settings.attacker = this;
            settings.target = target;
            settings.attack_kind = 2;
            settings.attack_index = ability;
            settings.hit_interval = 20.0f;
            BattleGeneralAttack* attack = create_attack_from_settings(&settings);

            if (attack != 0)
            {
                attack->power_rate = from_sixteenths(get_chain_bonus());
                attack->add_window(4, 86.0f, 200.0f);
                attack->add_window(0x10, 114.0f, 238.0f);
                s32 third_window = attack->add_window(0x20, 213.0f, 220.0f);
                s32 fourth_window = attack->add_window(0x20, 221.0f, 256.0f);
                attack->add_window(8, 225.0f, 250.0f);
                s32 sixth_window = attack->add_window(0x20, 265.0f, 270.0f);
                s32 seventh_window = attack->add_window(0x20, 271.0f, 307.0f);
                s32 eighth_window = attack->add_window(0x40, 326.0f, 330.0f);
                s32 ninth_window = attack->add_window(0x40, 336.0f, 420.0f);
                s32 last_window = attack->add_window(0x40, 430.0f, 442.0f);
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
                attack->set_window_power_rate(third_window, 0.7f);
                attack->set_window_power_rate(fourth_window, 0.7f);
                attack->set_window_power_rate(sixth_window, 0.7f);
                attack->set_window_power_rate(seventh_window, 0.7f);
                attack->set_window_power_rate(eighth_window, 0.7f);
                attack->set_window_power_rate(ninth_window, 0.7f);
                attack->set_window_power_rate(last_window, 0.7f);
                star_fall_effect.pool = settings.pool;
                star_fall_effect.slot = settings.slot;
                star_fall_effect.serial = settings.serial;
                first_sound_sequencer = start_transform_sequencer((LibTransform*)(void*)lib_find_renderable_entry(attack->model, (const char*)D_3E0A68),
                                                               (void*)battle_get_indexed_entry(ability_data, (s32)6), 0);
                second_sound_sequencer = start_transform_sequencer((LibTransform*)(void*)lib_find_renderable_entry(attack->model, (const char*)D_3E0A70),
                                                               (void*)battle_get_indexed_entry(ability_data, (s32)7), 0);
            }

            star_fall_effect.object = attack;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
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
