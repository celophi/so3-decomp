#include "overlays/3253-00/magic/gravitation.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/magic/gravitation_object.h"

struct Battle265660Object2;

/**
 * @brief Start the gravity field on the ground below the first target.
 * @param self Spell script.
 */
void create_gravitation_effect(BattleMagicScript* self)
{
    float ground;
    FieldVec4A position;
    BattleModelObject* target_actor = self->targets[0];
    BattleGravitationEffect* effect = new (120, D_3E8BB0) BattleGravitationEffect;

    if (effect != 0)
    {
        effect->target = target_actor;
        effect->unk338 = self->caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->attack_kind = 0;
        effect->attack_index = 24;
        effect->has_filters = 1;
        position = target_actor->position;
        battle_sample_ground_height((BattleStage*)(Battle265660Object2*)g_battle->app->stage_holder->stage, &position, (Battle265660Object3*)&ground);
        position.y = ground - 20.0f;
        effect->position = position;
        s32 shape_data = battle_get_indexed_entry(&self->data, 1);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&self->data, 2) - shape_data);
        bool has_failed = true;

        if (shape_data != 0)
        {
            if (effect->load((void*)battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 2), shape_data, 1) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

                if (slot >= 0)
                {
                    has_failed = false;
                    effect->unk290 = 2;
                    effect->unk294 = slot;
                }
            }
        }

        if (has_failed)
        {
            delete effect;
            effect = 0;
            FlushCache(0);
        }
    }

    if (effect == 0)
    {
        battle_show_debug_text(new (160, D_3E8BB0) BattleDebugText, D_3E8BC0);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 3));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (165, D_3E8BB0) BattleDebugText, D_3E8BE0);
    }
}

/** @brief Destroy the object. */
BattleGravitationEffect::~BattleGravitationEffect()
{
}

/**
 * @brief Run the spell Gravitation. The caster is free after 120 ticks and the spell ends after 720.
 * @param self Spell script.
 */
void update_gravitation_spell(BattleMagicScript* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 2.0f);
            create_gravitation_effect(self);
            self->step = 1;
            break;
        case 1:
            if (self->timer < 120.0f)
            {
                if (status->phase >= 6)
                {
                    goto block_10;
                }
            }
            else
            {
            block_10:
                self->unkd6_bits.overrides_silent_hit = 1;
                self->step = 2;
            }

            break;
        case 2:
            if (!(self->timer < 720.0f))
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

        self->timer += g_frame_ticks;
    }
}
