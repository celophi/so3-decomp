#include "overlays/3253-00/magic/angel_feather.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/angel_feather_object.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleEffect;

struct Battle393D20Object7
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

/**
 * @brief Start the effect of Angel Feather on every target and apply the spell to it.
 * @param self Spell script.
 */
void create_angel_feather_effects(BattleMagicScript* self)
{
    for (s32 index = 0; index < self->target_count; index++)
    {
        BattleModelObject* target_actor = self->targets[index];
        FieldVec4A position = ((Battle393D20Object7*)target_actor->sound_emitter)->unk20;
        BattleAngelFeatherEffect* effect = new (137, D_3E9310) BattleAngelFeatherEffect;

        if (effect != 0)
        {
            effect->target = target_actor;
            effect->unk338 = self->caster;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            effect->attack_kind = 0;
            effect->attack_index = 0x17;
            bool has_failed = true;
            effect->position = position;
            effect->unk458[0] = 0;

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
            battle_show_debug_text(new (164, D_3E9310) BattleDebugText, D_3E9330);
        }

        battle_apply_attack_hit((void*)self->caster, target_actor, &position, 0, 0x17, 0, 0x100, 0, 0);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 2));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (171, D_3E9310) BattleDebugText, D_3E9350);
    }
}

/**
 * @brief Run the spell Angel Feather. It ends when the effects of all targets are over; the caster is free after 60 ticks.
 * @param self Spell script.
 */
void update_angel_feather_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 1.0f);
            create_angel_feather_effects(self);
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
            float time = self->timer + g_frame_ticks;
            self->timer = time;

            if (!(time < 60.0f))
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }
        }
    }
}
