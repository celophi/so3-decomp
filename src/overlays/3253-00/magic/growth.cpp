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
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    position = ((BattleActor*)this->target)->position;
    func_003AD2A0((Battle3B2750Object11*)this);

    if (battle_part_is_finished(&part_set) && !has_live_particles((Battle3B5CC0Object7*)&unk290))
    {
        is_finished = 1;
    }
}

/**
 * @brief Load the effect and scale it to the size of its target.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 load_growth(BattleGrowthEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A scale;

    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    get_target_scale((Battle3B5900Object2*)&self->unk290, &scale, 0);
    self->model_scale = scale;
    return 1;
}

/** @brief Destroy the object. */
BattleGrowthEffect::~BattleGrowthEffect()
{
}

/**
 * @brief Start the effect of Growth on every target and apply the spell to it.
 * @param self Spell script.
 */
void create_growth_effects(BattleMagicScript* self)
{
    for (s32 index = 0; index < self->target_count; index++)
    {
        BattleModelObject* target_actor = self->targets[index];
        BattleGrowthEffect* effect = new (127, D_3E8AF8) BattleGrowthEffect;

        if (effect != 0)
        {
            effect->target = target_actor;
            effect->unk338 = self->caster;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            effect->attack_kind = 0;
            effect->attack_index = 0x15;
            bool has_failed = true;

            if (effect->load((void*)battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 1), 0, 0) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

                if (slot >= 0)
                {
                    self->effects[index].slot = slot;
                    has_failed = false;
                    self->effects[index].pool = 2;
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->effects[index].effect = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (152, D_3E8AF8) BattleDebugText, D_3E8B10);
        }

        battle_apply_attack_hit((void*)self->caster, target_actor, &target_actor->position, 0, 0x15, 0, 0x100, 0, 0);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 2));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (159, D_3E8AF8) BattleDebugText, D_3E8B20);
    }
}

/**
 * @brief Run the spell Growth. It ends when the effects of all targets are over; the caster is free after 60 ticks.
 * @param self Spell script.
 */
void update_growth_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 1.0f);
            create_growth_effects(self);
            self->step = 1;
            break;
        case 1:
            s32 all_finished = 1;
            all_finished &= 0xFF;

            for (s32 index = 0; index < self->target_count; index++)
            {
                BattleEffect* effect = self->effects[index].effect;

                if (effect != 0)
                {
                    if (effect->is_finished != 0)
                    {
                        battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->effects[index].pool, self->effects[index].slot);
                        self->effects[index].effect = 0;
                    }
                    else
                    {
                        all_finished = 0;
                    }
                }
            }

            if (all_finished != 0)
            {
                self->step = 2;
            }

            break;
        case 2:
            if (self->unkd6_bits.overrides_silent_hit != 0)
            {
                self->unkd6_bits.slows_in_air = 1;
                self->file_index = 0;
                self->unkd6_bits.ignores_invincibility = 0;
            }

            break;
        default:
            self->step = 2;
            break;
        }

        if (self->unkd6_bits.overrides_silent_hit == 0)
        {
            float time = self->timer;
            time += g_frame_ticks;

            if (!(time < 60.0f))
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }

            self->timer = time;
        }
    }
}
