#include "overlays/3253-00/skills/aerial_raid.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;

/**
 * @brief Start one of the two endings of the Aerial Raid attack and place it at the actor.
 * @param step New step of the attack. Ten holds the attack at its next stop, any other value jumps to the second ending.
 */
void BattleAerialRaidEffect::start_aerial_raid_ending(u8 step)
{
    third_step = step;

    if (step == 10)
    {
        motion_player.set_hold(1);
        enable_window(0);
    }
    else
    {
        motion_player.set_frame(155.0f);
        enable_window(1);
    }

    FieldVec4A position;
    vu0_move_against_xyz(&position, &((BattleActor*)attacker)->position, &direction, 313.558f);
    position.y = get_ground_height(&position);
    this->position = position;
}

/** @brief Update the attack. In the held ending it waits for its last frame, then for its particles. */
void BattleAerialRaidEffect::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleGeneralAttack::update();

        switch (third_step)
        {
        case 10:
            if (motion_player.is_held() != 0)
            {
                advances_motion = 0;
                stop_effect_emitters(&pool);
                third_step++;
                return;
            }

            break;
        case 0xB:
            if (!((BattleEffectOwner*)(&pool))->has_live_particles())
            {
                is_finished = 1;
                static_cast<BattleEffectOwner&>(*this).release();
            }

            break;
        }
    }
}

/**
 * @brief Stop Aerial Raid early and fade out its attack.
 */
void BattleCliffActor::stop_cliff_aerial_raid()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = (BattleEffect*)skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.object = 0;
            skill_effect.pool = -1;
            skill_effect.slot = -1;
            skill_effect.serial = -1;
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

/**
 * @brief Run Cliff's Aerial Raid. Chaining the skill chooses the other ending. An actor that no player controls takes one by chance.
 */
void BattleCliffActor::update_cliff_aerial_raid()
{
    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step = 1;

        release_sequencer(3);

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(ability)], 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (75, g_aerial_raid_cpp_name) BattleDebugText, g_aerial_raid_sequencer_text);
        }

        BattleAerialRaidEffect* effect = new (79, g_aerial_raid_cpp_name) BattleAerialRaidEffect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            effect->set_attack(2, ability);
            effect->emitter_count = 6;
            FieldVec4A position = this->position;
            effect->position = position;
            FieldVec4A rotation = this->rotation;
            effect->rotation = rotation;
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            s32 shape_source = battle_get_indexed_entry(data, 1);
            void* shape_or_effects = (void*)battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_or_effects != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 2), (s32)shape_or_effects, 1) & 0xFF)
            {
                s32 slot;
                BattleEffectManager* effects = g_battle->app->effects;
                slot = effects->add(effect, 1, 2);

                if (slot >= 0)
                {
                    effect->pool = 2;
                    effect->slot = slot;
                    has_failed = 0;
                    effect->shape_follows_node = 1;
                    effect->shape_node = lib_find_named_entry(effect->model, g_adummy05_text);
                    effect->hit_interval = 10.0f;
                    effect->add_window(4, 69.0f, 77.0f);
                    effect->add_window(4, 183.0f, 202.0f);
                    effect->set_windows_enabled(0);
                    skill_effect.pool = 2;
                    skill_effect.slot = slot;
                    skill_effect.serial = effects->get_serial(2, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
                FlushCache(0);
            }
        }

        skill_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (135, g_aerial_raid_cpp_name) BattleDebugText, g_aerial_raid_effect_text);
        }

        break;
    case 1:
    {
        if (action_counter2 == 0 && check_chain_input(0x16, 0, -1) != 0)
        {
            action_counter2 = 1;
        }

        float marker;

        if (motion_player.get_marker(&marker))
        {
            release_sequencer(3);

            u8 is_controlled = player_controlled;
            BattleActionData* action_data = this->action_data[22];
            BattleActionTiming* timing;
            u8 step;

            if ((is_controlled != 0 && action_counter2 == 0) || (is_controlled == 0 && (resident_next_random_word() & 0xFF) < 0xC0))
            {
                action_step = 2;
                motion_player.set_hold(1);
                timing = &action_data->timings[0];
                step = 10;
                play_emitter_sound(sound_emitter, 0x1D6, 0x7F, 0);
            }
            else
            {
                action_step = 4;
                motion_player.set_frame(155.0f);
                timing = &action_data->timings[1];
                step = 20;
            }

            BattleAerialRaidEffect* effect = (BattleAerialRaidEffect*)skill_effect.object;

            if (effect != 0)
            {
                bool is_loaded = skill_effect.is_registered();

                if (is_loaded)
                {
                    effect->power = timing->unk06;
                    effect->start_aerial_raid_ending(step);
                }
                else
                {
                    skill_effect.object = 0;
                }
            }
        }

        break;
    }
    case 2:
        if (!(motion_player.get_frame() < 76.0f))
        {
            play_emitter_sound(sound_emitter, 0x17D, 100, 0);
            action_step = 3;
        }

        break;
    case 3:
        if (motion_player.is_held() != 0)
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    case 4:
        if (!(motion_player.get_frame() < 175.0f))
        {
            play_emitter_sound(sound_emitter, 0x17E, 0x7F, 0);
            action_step = 5;
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
}
