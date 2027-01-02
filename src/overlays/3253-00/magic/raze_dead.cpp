#include "overlays/3253-00/magic/raze_dead.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/Init.h"

class BattleEffect;

/**
 * @brief Update the effect and apply the spell to the target after 140 ticks. Finish once the particles are gone.
 */
void BattleRazeDeadEffect::update()
{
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
        float time = timer + g_frame_ticks;
        timer = time;

        if (!(time < 140.0f))
        {
            state++;
            battle_apply_attack_hit(attacker, this->target, &position, attack_kind, attack_index, 0, 0x100, 0, 0);
        }

        break;
    case 1:
        if (motion_player.is_finished())
        {
            stop_effect_emitters();
            state++;
            return;
        }

        break;
    default:
        if (!((BattleEffectOwner*)(&pool))->has_live_particles())
        {
            is_finished = 1;
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleRazeDeadEffect::~BattleRazeDeadEffect()
{
}

/**
 * @brief Start the effect of Raze Dead on the first target. If it cannot be made, the spell is applied right away.
 */
void BattleMagicScript::create_raze_dead_effect()
{
    BattleModelObject* target_actor = targets[0];
    FieldVec4A position = target_actor->position;
    BattleRazeDeadEffect* effect = new (121, g_raze_dead_cpp_name) BattleRazeDeadEffect;

    if (effect != 0)
    {
        effect->target = (BattleActor*)target_actor;
        effect->attacker = caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->set_attack(0, 27);
        effect->loops_motion = 0;
        bool has_failed = true;
        effect->position = position;
        effect->rotation = target_actor->rotation;

        if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 1), 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(effect, 1, 2);

            if (slot >= 0)
            {
                effects[0].slot = slot;
                effects[0].pool = 2;
                has_failed = false;
                effect->pool = 2;
                effect->slot = slot;
            }
        }

        if (has_failed)
        {
            effect->destroy();
            effect = 0;
            FlushCache(0);
        }
    }

    effects[0].effect = effect;

    if (effect == 0)
    {
        battle_apply_attack_hit((void*)caster, target_actor, &position, 0, 27, 0, 0x100, 0, 0);
    }

    if (effect == 0)
    {
        battle_show_debug_text(new (156, g_raze_dead_cpp_name) BattleDebugText, g_raze_dead_object_text);
    }

    sequencer = (BattleSequencer*)(s32)battle_start_sequencer(target_actor, (void*)battle_get_indexed_entry(&data, 2));

    if (sequencer == 0)
    {
        battle_show_debug_text(new (160, g_raze_dead_cpp_name) BattleDebugText, g_raze_dead_sequencer_text);
    }
}

/**
 * @brief Run the spell Raze Dead. It ends when its effect is over; the caster is free after 60 ticks.
 */
void BattleMagicScript::update_raze_dead_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            create_magic_start_rings(1.0f);
            create_raze_dead_effect();
            step = 1;
            break;
        case 1:
            u8 is_finished = 1 & 0xFF;
            BattleEffect* effect = effects[0].effect;

            if (effect != 0)
            {
                if (effect->is_finished == 0)
                {
                    is_finished = 0;
                }
                else
                {
                    g_battle->app->effects->remove(effects[0].pool, effects[0].slot);
                    effects[0].effect = 0;
                }
            }

            if (!!is_finished)
            {
                step = 2;
            }

            break;
        case 2:
            if (state.is_caster_free != 0)
            {
                state.is_finished = 1;
                file_data = 0;
                state.is_running = 0;
            }

            break;
        default:
            step = 2;
            break;
        }

        if (state.is_caster_free == 0)
        {
            float time = timer;
            time += g_frame_ticks;

            if (!(time < 60.0f))
            {
                state.is_caster_free = 1;
            }

            timer = time;
        }
    }
}
