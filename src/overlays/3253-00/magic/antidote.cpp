#include "overlays/3253-00/magic/antidote.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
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

struct Battle393170Object
{
    u8 unk00[0x290];
    u8 unk290[212];
    float unk364;
};

/**
 * @brief Stop the particles and the sounds on the first call and count the ticks since then.
 * @param self Effect to work on.
 */
void fade_out_antidote(Battle393170Object* self)
{
    if (self->unk364 == 0.0f)
    {
        stop_effect_emitters(self->unk290);
        ((BattleEffectOwner*)self->unk290)->BattleEffectOwner::fade_out();
    }

    self->unk364 += g_frame_ticks;
}

class BattleActor;
class BattleEffect;

/** @brief Keep the effect at its target and finish it once its animation and particles are over. */
void BattleAntidoteEffect::update()
{
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, unk2a4) || status->phase >= 9)
    {
        return;
    }

    position = ((BattleActor*)this->target)->position;

    if (!battle_part_is_finished(&part_set))
    {
        func_003AD2A0((Battle3B2750Object11*)this);

        if (!!battle_part_is_finished(&part_set))
        {
            stop_effect_emitters(((u8*)&unk290));
        }
    }
    else if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
    {
        is_finished = 1;
    }

    timer += D_1B66B4;
}

/**
 * @brief Load the effect and scale it to the size of its target.
 * @param self Object to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Whether the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 load_antidote(BattleAntidoteEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A scale;

    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    get_target_scale((Battle3B5900Object2*)&self->unk290, &scale, 2);
    self->model_scale = scale;
    return 1;
}

/** @brief Destroy the object. */
BattleAntidoteEffect::~BattleAntidoteEffect()
{
}

/**
 * @brief Start the effect of Antidote on every target and apply the spell to it.
 * @param self Spell script.
 */
void create_antidote_effects(BattleMagicScript* self)
{
    for (s32 index = 0; index < self->target_count; index++)
    {
        BattleModelObject* target_actor = self->targets[index];
        BattleAntidoteEffect* effect = new (128, D_3E9278) BattleAntidoteEffect;

        if (effect != 0)
        {
            effect->target = target_actor;
            effect->unk338 = self->caster;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            effect->attack_kind = 0;
            effect->attack_index = 0x13;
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
            battle_show_debug_text(new (153, D_3E9278) BattleDebugText, D_3E9290);
        }

        battle_apply_attack_hit((void*)self->caster, target_actor, &target_actor->position, 0, 0x13, 0, 0x100, 0, 0);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 2));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (160, D_3E9278) BattleDebugText, D_3E92B0);
    }
}

/**
 * @brief Run the spell Antidote. It ends when the effects of all targets are over; the caster is free after 60 ticks.
 * @param self Spell script.
 */
void update_antidote_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 1.0f);
            create_antidote_effects(self);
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
