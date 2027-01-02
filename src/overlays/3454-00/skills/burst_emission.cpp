#include "overlays/3454-00/skills/burst_emission.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/Init.h"

struct BattleIndexedData;

class BattleBurstEmissionEffect;

/**
 * @brief Update the burst: it hits as long as Maria keeps firing, then plays the end of its motion and is released after its last particle.
 */
void BattleBurstEmissionEffect::update()
{
    float marker;
    FieldVec4A center;
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();

    switch (state)
    {
    case 0:
        if (is_looping != 0 || is_canceled != 0)
        {
            state = 1;
            hit_interval = 10.0f;
        }

        break;
    case 1:
        if (g_battle->status->phase > 5 || is_canceled != 0)
        {
            state = 2;
            motion_player.set_repeat(0);
            motion_player.set_frame(50.0f);
            return;
        }

        center = position;
        test_effect_hit(&center, HITS_ANYTHING, FIRST_HIT_SHAPE);

        if (is_looping == 0)
        {
            motion_player.get_marker(&marker);

            if (!(marker < 2.0f))
            {
                state = 2;
                return;
            }
        }

        break;
    case 2:
        BattleRootParticle* particles = hit_particles;

        if (particles != 0)
        {
            particles->is_finished = 1;
            hit_particles = 0;
        }

        if (motion_player.is_finished())
        {
            state = 3;
            return;
        }

        break;
    case 3:
        if (!((BattleEffectOwner*)(&pool))->has_live_particles())
        {
            static_cast<BattleEffectOwner&>(*this).release();
            return;
        }

        break;
    default:
        static_cast<BattleEffectOwner&>(*this).release();
        break;
    }
}

/** @brief Destroy the object. */
BattleBurstEmissionEffect::~BattleBurstEmissionEffect()
{
}

/**
 * @brief Stop Burst Emission: end its sounds and tell the burst to end.
 */
void BattleMariaActor::stop_burst_emission()
{
    ability_active = 0;
    BattleSequencer* running_sequencer = this->sequencer;

    if (running_sequencer != 0)
    {
        running_sequencer->signals[6] = 1;
    }

    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleBurstEmissionEffect* effect = (BattleBurstEmissionEffect*)ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_canceled = 1;
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

/**
 * @brief Update Burst Emission. The firing part repeats as long as the button is pressed again in time and the fury can be paid.
 */
void BattleMariaActor::update_burst_emission_skill()
{
    float marker;
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    u8 step = action_step;
    BattleBurstEmissionEffect* current_effect = (BattleBurstEmissionEffect*)ability_effect.object;

    switch (step)
    {
    case 0:
        stop_maria_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        motion_player.set_repeat((u8)0);
        action_step++;
        release_sequencer(3);

        sequencer = battle_start_sequencer(
            this,
            (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&this->ability_data[find_ability_slot(ability)])), 6));
        BattleBurstEmissionEffect* made = new (0) BattleBurstEmissionEffect;
        BattleBurstEmissionEffect* effect = made;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            void* manager = (void*)ability;
            effect->set_attack(2, (s32)manager);
            effect->loops_motion = 0;
            effect->position = start_position = position;
            effect->rotation = start_rotation = rotation;
            void* ability_data = &this->ability_data[find_ability_slot(ability)];
            effect->hit_particle_data = battle_get_indexed_entry((BattleIndexedData*)ability_data, 3);
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, 1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, 2), shape_data, 1) &
                    0xFF)
                {
                    s32 effect_slot;
                    BattleEffectManager* effects = g_battle->app->effects;
                    effect_slot = effects->add(effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        float chain_bonus = from_sixteenths(get_chain_bonus());
                        has_failed = 0;
                        effect->power_rate = chain_bonus;
                        effect->hit_mode = HIT_EVERY_ACTOR;
                        effect->pool = 2;
                        effect->slot = effect_slot;
                        ability_effect.pool = 2;
                        ability_effect.slot = effect_slot;
                        ability_effect.serial = effects->get_serial(2, effect_slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = effect;
        break;
    case 1:
        motion_player.get_marker((float*)((void*)&marker));

        if (!(marker < 1.0f))
        {
            action_step++;
            skill_timer = 0.0f;
            motion_player.set_repeat((u8)1);

            if (current_effect != 0)
            {
                current_effect->is_looping = 1;
                current_effect->motion_player.set_repeat((u8)1);
            }
        }

        break;
    case 2:
        if (action_counter2 == 0 && check_chain_input(0x1A, 0, -100) != 0)
        {
            action_counter2 = 1;
        }

        float loop_time = skill_timer + g_frame_ticks;
        skill_timer = loop_time;

        if (!(loop_time < 4.0f))
        {
            skill_timer = 0.0f;

            if (action_counter2 != 0 && pay_skill_step_fury(0x1A, 0, 1) != 0)
            {
                action_counter2 = 0;
                return;
            }

            action_step++;
            motion_player.set_repeat((u8)0);

            if (current_effect != 0)
            {
                current_effect->is_looping = 0;
                current_effect->motion_player.set_repeat((u8)0);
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
