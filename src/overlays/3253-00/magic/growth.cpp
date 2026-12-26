#include "overlays/3253-00/magic/growth.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Fade the effect out and stop its motion once it is finished.
 * @param effect Effect to work on.
 */
void fade_out_growth(void* effect)
{
    fade_out_effect((Battle3B24E0Object6*)effect);

    if (((BattleEffect*)effect)->is_finished != 0)
    {
        ((u8*)effect)[0xEB] = 0;
    }
}

class BattleActor;
class BattleEffect;

/** @brief Keep the effect at its target and finish it once its animation and particles are over. */
void BattleGrowthEffect::update()
{
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    position = ((BattleActor*)this->target)->position;
    func_003AD2A0((BattleEffect*)this);

    if (battle_part_is_finished(&part_set) && !((BattleEffectOwner*)(&pool))->has_live_particles())
    {
        is_finished = 1;
    }
}

/**
 * @brief Load the effect and scale it to the size of its target.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 BattleGrowthEffect::load_growth(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A scale;

    if (!(load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    ((BattleEffectOwner*)(&pool))->get_target_scale(&scale, 0);
    model_scale = scale;
    return 1;
}

/** @brief Destroy the object. */
BattleGrowthEffect::~BattleGrowthEffect()
{
}

/**
 * @brief Start the effect of Growth on every target and apply the spell to it.
 */
void BattleMagicScript::create_growth_effects()
{
    for (s32 index = 0; index < target_count; index++)
    {
        BattleModelObject* target_actor = targets[index];
        BattleGrowthEffect* effect = new (127, D_3E8AF8) BattleGrowthEffect;

        if (effect != 0)
        {
            effect->target = target_actor;
            effect->attacker = caster;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            effect->attack_kind = 0;
            effect->attack_index = 0x15;
            bool has_failed = true;

            if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 1), 0, 0) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

                if (slot >= 0)
                {
                    effects[index].slot = slot;
                    has_failed = false;
                    effects[index].pool = 2;
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        effects[index].effect = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (152, D_3E8AF8) BattleDebugText, D_3E8B10);
        }

        battle_apply_attack_hit((void*)caster, target_actor, &target_actor->position, 0, 0x15, 0, 0x100, 0, 0);
    }

    sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 2));

    if (sequencer == 0)
    {
        battle_show_debug_text(new (159, D_3E8AF8) BattleDebugText, D_3E8B20);
    }
}

/**
 * @brief Run the spell Growth. It ends when the effects of all targets are over; the caster is free after 60 ticks.
 */
void BattleMagicScript::update_growth_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            ::create_magic_start_rings(this, 1.0f);
            create_growth_effects();
            step = 1;
            break;
        case 1:
            s32 all_finished = 1;
            all_finished &= 0xFF;

            for (s32 index = 0; index < target_count; index++)
            {
                BattleEffect* effect = effects[index].effect;

                if (effect != 0)
                {
                    if (effect->is_finished != 0)
                    {
                        battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, effects[index].pool, effects[index].slot);
                        effects[index].effect = 0;
                    }
                    else
                    {
                        all_finished = 0;
                    }
                }
            }

            if (all_finished != 0)
            {
                step = 2;
            }

            break;
        case 2:
            if (state.is_caster_free != 0)
            {
                state.is_finished = 1;
                file_index = 0;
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
