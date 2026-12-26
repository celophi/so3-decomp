#include "overlays/3253-00/magic/earth_grave.h"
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
 * @brief Start the attack of Earth Grave in front of the caster. It hits in three windows.
 * @param self Spell script.
 */
void create_earth_grave_attack(BattleMagicScript* self)
{
    BattleGeneralAttack* attack = new (113, D_3E9028) BattleGeneralAttack;

    if (attack != 0)
    {
        BattleActor* caster = self->caster;
        FieldVec4A direction;
        attack->rotation = caster->rotation;
        func_004E7600(&caster->rotation, &direction);
        attack->direction = direction;
        attack->takes_rotation_direction = 0;
        FieldVec4A position = caster->position;
        position.y = 0.0f;
        vu0_begin_move_along_xyz(&position, &direction, caster->radius);
        attack->target = self->targets[0];
        attack->unk338 = caster;
        static_cast<BattleEffectOwner&>(*attack).link_owner();
        attack->attack_kind = 0;
        attack->attack_index = 6;
        attack->unk458[0] = 0;
        // TODO: My guess is that the original kept the sum in a vector register type; the store comes this late.
        vu0_end_move_along_xyzw(&attack->position);
        s32 shape_data = battle_get_indexed_entry(&self->data, 0);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&self->data, 1) - shape_data);
        bool was_added = false;

        if (attack->load((void*)battle_get_indexed_entry(&self->data, 1), battle_get_indexed_entry(&self->data, 2), shape_data, 1) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, attack, 1, 2);

            if (slot >= 0)
            {
                attack->unk290 = 2;
                attack->unk294 = slot;
                attack->hit_interval = 20.0f;
                add_attack_window((Battle3C8390Object2*)attack, 4, 32.0f, 80.0f);
                add_attack_window((Battle3C8390Object2*)attack, 8, 50.0f, 80.0f);
                add_attack_window((Battle3C8390Object2*)attack, 0x10, 65.0f, 80.0f);
                was_added = true;
            }
        }

        if (!was_added)
        {
            attack->destroy();
            attack = 0;
            FlushCache(0);
        }
    }

    if (attack == 0)
    {
        battle_show_debug_text(new (176, D_3E9028) BattleDebugText, D_3E9040);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 3));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (180, D_3E9028) BattleDebugText, D_3E9060);
    }
}

/**
 * @brief Run the spell Earth Grave. The caster is free after 90 ticks, or earlier when the battle is over, and the spell ends after 420.
 * @param self Spell script.
 */
void update_earth_grave_spell(BattleMagicScript* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 1.5f);
            create_earth_grave_attack(self);
            self->step = 1;
            break;
        case 1:
            if (self->timer < 90.0f)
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
