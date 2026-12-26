#include "overlays/3253-00/magic/dark_circle.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/cure_condition.h"
#include "overlays/3253-00/magic/dark_circle_object.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Start the dark circle on the ground below the first target, with its sequence.
 * @param self Spell script.
 */
void create_dark_circle(BattleMagicScript* self)
{
    BattleModelObject* target_actor = self->targets[0];
    BattleDarkCircleEffect* effect = new (118, D_3E90C8) BattleDarkCircleEffect;

    if (effect != 0)
    {
        effect->target = target_actor;
        effect->unk338 = self->caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->attack_kind = 0;
        effect->attack_index = 14;
        effect->emitter_count = 8;
        effect->spell_data = &self->data;
        FieldVec4A position = target_actor->position;
        position.y = get_ground_height(&position);
        bool has_failed = true;
        effect->position = position;

        if (effect->load((void*)battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 2), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                has_failed = false;
                effect->unk290 = 2;
                effect->unk294 = slot;
            }
        }

        if (has_failed)
        {
            effect->destroy();
            effect = 0;
            FlushCache(0);
        }
    }

    if (effect == 0)
    {
        battle_show_debug_text(new (175, D_3E90C8) BattleDebugText, D_3E90E0);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 4));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (180, D_3E90C8) BattleDebugText, D_3E9100);
    }
}

/**
 * @brief Run the spell Dark Circle. The caster is free after 120 ticks, or earlier when the battle is over, and the spell ends after 420.
 * @param self Spell script.
 */
void update_dark_circle_spell(BattleMagicScript* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 2.0f);
            create_dark_circle(self);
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
            if (!(self->timer < 420.0f))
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
