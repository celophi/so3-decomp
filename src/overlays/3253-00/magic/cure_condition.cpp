#include "overlays/3253-00/magic/cure_condition.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;

struct BattlePartSet;

extern u8 D_166570[];
extern u8 D_166594[];

struct Battle391CC0Object2
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x328];
    BattleDarkCircleSoul unk604[11];
    s32 unk688;
};

struct Battle391CC0Object
{
    u8 unk00[0x1A0];
    s32 unk1a0;
    u8 unk1a4[0x38];
    s8 unk1e9;
};

/**
 * @brief Release the dark circle and what it owns.
 * @param self Effect to work on.
 * @param flags Above zero to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038A910(Battle391CC0Object2* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_166570;
        self->unk2a8 = (s32)D_166594;

        for (s32 i = 0; i < self->unk688; i++)
        {
            Battle391CC0Object* target = self->unk604[i].soul;

            if (target != 0)
            {
                bool result =
                    battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk604[i].pool, self->unk604[i].slot, self->unk604[i].serial);

                if (result != 0)
                {
                    target->unk1e9 = 1;
                    target->unk1a0 = 0x3D124925;
                }

                self->unk604[i].soul = 0;
                self->unk604[i].pool = -1;
                self->unk604[i].slot = -1;
                self->unk604[i].serial = -1;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_170160;
            self->unk2a8 = (s32)D_169F14;

            if (self != 0)
            {
                self->unk00 = (s32)D_16F580;
                self->unk2a8 = (s32)D_169344;
                func_003B0E50((Battle3B5F70Object*)self->unk290, 0);
                func_002B39A0((Battle2AEB40Object*)self, 0);
            }
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Fade the effect out and stop its motion once it is finished.
 * @param effect Effect to work on.
 */
void fade_out_cure_condition(void* effect)
{
    fade_out_effect((Battle3B24E0Object6*)effect);

    if (((BattleEffect*)effect)->is_finished != 0)
    {
        ((u8*)effect)[0xEB] = 0;
    }
}

/** @brief Keep the effect at its target and finish it once its animation and particles are over. */
void BattleCureConditionEffect::update()
{
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    position = ((BattleActor*)this->target)->position;

    if (!battle_part_is_finished((BattlePartSet*)part_set.parts))
    {
        func_003AD2A0((Battle3B2750Object11*)this);

        if (!!battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            stop_effect_emitters(&unk290);
        }
    }
    else if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
    {
        is_finished = 1;
    }

    timer += g_frame_ticks;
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
s32 load_cure_condition(BattleCureConditionEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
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
BattleCureConditionEffect::~BattleCureConditionEffect()
{
}

/**
 * @brief Start the effect of Cure Condition on every target and apply the spell to it.
 * @param self Spell script.
 */
void create_cure_condition_effects(BattleMagicScript* self)
{
    for (s32 index = 0; index < self->target_count; index++)
    {
        BattleModelObject* target_actor = self->targets[index];
        BattleCureConditionEffect* effect = new (128, D_3E9170) BattleCureConditionEffect;

        if (effect != 0)
        {
            effect->target = target_actor;
            effect->unk338 = self->caster;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            effect->attack_kind = 0;
            effect->attack_index = 0x14;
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
            battle_show_debug_text(new (153, D_3E9170) BattleDebugText, D_3E9190);
        }

        battle_apply_attack_hit((void*)self->caster, target_actor, &target_actor->position, 0, 0x14, 0, 0x100, 0, 0);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 2));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (160, D_3E9170) BattleDebugText, D_3E91B0);
    }
}

/**
 * @brief Run the spell Cure Condition. It ends when the effects of all targets are over; the caster is free after 60 ticks.
 * @param self Spell script.
 */
void update_cure_condition_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 1.0f);
            create_cure_condition_effects(self);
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
