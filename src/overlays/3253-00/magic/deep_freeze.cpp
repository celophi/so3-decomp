#include "overlays/3253-00/magic/deep_freeze.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Start the attack of Deep Freeze on the ground below the first target, with its sequence.
 * @param self Spell script.
 */
void create_deep_freeze_attack(BattleMagicScript* self)
{
    BattleGeneralAttack* attack = new (124, D_3E9078) BattleGeneralAttack;

    if (attack != 0)
    {
        BattleActor* target_actor = (BattleActor*)self->targets[0];
        attack->target = target_actor;
        attack->unk338 = self->caster;
        static_cast<BattleEffectOwner&>(*attack).link_owner();
        attack->attack_kind = 0;
        attack->attack_index = 9;
        attack->unk458[0] = 0;
        FieldVec4A position = target_actor->position;
        position.y = get_ground_height(&position);
        attack->position = position;
        s32 shape_data = battle_get_indexed_entry(&self->data, 1);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&self->data, 2) - shape_data);
        bool has_failed = true;

        if (attack->load((void*)battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 2), shape_data, 1) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, attack, 1, 2);

            if (slot >= 0)
            {
                self->effects[0].slot = slot;
                self->effects[0].pool = 2;
                attack->unk290 = 2;
                attack->unk294 = slot;
                attack->releases_at_end = 0;
                attack->hit_mode = 2;
                attack->hit_interval = 45.0f;
                add_attack_window((Battle3C8390Object2*)attack, 4, 95.0f, 314.0f);
                has_failed = false;
            }
        }

        if (has_failed)
        {
            attack->destroy();
            attack = 0;
            FlushCache(0);
        }
    }

    self->effects[0].effect = attack;

    if (attack == 0)
    {
        battle_show_debug_text(new (169, D_3E9078) BattleDebugText, D_3E9090);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 3));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (173, D_3E9078) BattleDebugText, D_3E90B0);
    }

    BattleSequencer* sequencer = self->sequencer;

    if (sequencer != 0 && attack != 0)
    {
        sequencer->transform = (LibTransform*)attack->sound_emitter;
        sequencer->owns_transform = 0;
    }
}

/**
 * @brief Run the spell Deep Freeze. It ends when the attack is over; the caster is free after 120 ticks.
 * @param self Spell script.
 */
void update_deep_freeze_spell(BattleMagicScript* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 2.0f);
            create_deep_freeze_attack(self);
            self->step = 1;
            break;
        case 1:
            if (g_battle->status->phase <= 5)
            {
                BattleMagicScriptEffect* first_entry = self->effects;
                BattleEffect* effect = first_entry->effect;
                BattleMagicScriptEffect* entry = first_entry;

                if (effect != 0)
                {
                    if (effect->is_finished != 0)
                    {
                        battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, entry->pool, entry->slot);
                        first_entry->effect = 0;
                        self->step = 2;
                    }
                }
                else
                {
                    self->step = 2;
                }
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

            if (!(time < 120.0f))
            {
                self->unkd6_bits.overrides_silent_hit = 1;
            }

            self->timer = time;
        }
    }
}
