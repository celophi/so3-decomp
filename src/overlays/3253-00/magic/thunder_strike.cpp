#include "overlays/3253-00/magic/thunder_strike.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Start the attack of Thunder Strike on the ground below the first target, with four windows in which it hits.
 * @param self Spell script.
 */
void create_thunder_strike_attack(BattleMagicScript* self)
{
    BattleActor* target_actor = (BattleActor*)self->targets[0];
    BattleGeneralAttack* attack = new (120, D_3E8250) BattleGeneralAttack;

    if (attack != 0)
    {
        attack->target = target_actor;
        attack->unk338 = self->caster;
        static_cast<BattleEffectOwner&>(*attack).link_owner();
        attack->attack_kind = 0;
        attack->attack_index = 13;
        attack->emitter_count = 8;
        FieldVec4A position = target_actor->position;
        position.y = get_ground_height(&position);
        attack->position = position;
        FieldVec4A rotation = target_actor->rotation;
        attack->rotation = rotation;
        s32 shape_data = battle_get_indexed_entry(&self->data, 2);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&self->data, 3) - shape_data);
        bool has_failed = true;

        if (attack->load((void*)battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 1), shape_data, 1) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, attack, 1, 2);

            if (slot >= 0)
            {
                attack->unk290 = 2;
                attack->unk294 = slot;
                has_failed = false;
                attack->hit_interval = 25.0f;
                add_attack_window((Battle3C8390Object2*)attack, 4, 3.0f, 5.0f);
                add_attack_window((Battle3C8390Object2*)attack, 4, 17.0f, 20.0f);
                add_attack_window((Battle3C8390Object2*)attack, 4, 40.0f, 45.0f);
                add_attack_window((Battle3C8390Object2*)attack, 4, 75.0f, 200.0f);
            }
        }

        if (has_failed)
        {
            attack->destroy();
            attack = 0;
            FlushCache(0);
        }
    }

    if (attack == 0)
    {
        battle_show_debug_text(new (166, D_3E8250) BattleDebugText, D_3E8270);
    }

    if (self->unkd6_bits.has_experience_bonus == 0)
    {
        self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 3));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (172, D_3E8250) BattleDebugText, D_3E8290);
        }
    }
}

/**
 * @brief Run the spell Thunder Strike. The caster is free after 240 ticks and the spell ends after 360.
 * @param self Spell script.
 */
void update_thunder_strike_spell(BattleMagicScript* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            if (self->unkd6_bits.has_experience_bonus == 0)
            {
                create_magic_start_rings(self, 4.0f);
            }

            create_thunder_strike_attack(self);
            self->step = 1;
            break;
        case 1:
            if (self->timer < 240.0f)
            {
                if (status->phase >= 6)
                {
                    goto block_12;
                }
            }
            else
            {
            block_12:
                self->unkd6_bits.overrides_silent_hit = 1;
                self->step = 2;
            }

            break;
        case 2:
            if (!(self->timer < 360.0f))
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
