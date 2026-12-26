#include "overlays/3253-00/magic/blood_scylla.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/magic/blood_scylla_object.h"

/**
 * @brief Start the effect at the caster, facing the same way, with a second model attached to it. The sequence only starts when the script has start rings.
 * @param self Spell script.
 */
void create_blood_scylla(BattleMagicScript* self)
{
    FieldVec4A position;
    FieldVec4A rotation;
    BattleBloodScyllaEffect* effect = new (115, D_3E9230) BattleBloodScyllaEffect;

    if (effect != 0)
    {
        effect->target = self->targets[0];
        effect->unk338 = self->caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->attack_kind = 0;
        effect->attack_index = 15;
        bool has_failed = true;
        effect->position = position = self->caster->position;
        effect->rotation = rotation = self->caster->rotation;
        effect->unk458[0] = 0;

        if (effect->load((void*)battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 1), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                attach_child_effect((Battle3B2F80Object*)effect, 0, battle_get_indexed_entry(&self->data, 2), battle_get_indexed_entry(&self->data, 3));
                s32 cure_animation_data = battle_get_indexed_entry(&self->data, 5);
                effect->cure_model_data = battle_get_indexed_entry(&self->data, 4);
                effect->cure_animation_data = cure_animation_data;
                effect->unk290 = 2;
                effect->unk294 = slot;
                effect->unk298 = 3;
                effect->unk29c = 0;
                has_failed = false;
            }
        }

        if (has_failed)
        {
            effect->destroy();
            effect = 0;
            FlushCache(0);
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (150, D_3E9230) BattleDebugText, D_3E9240);
        }
    }

    if (self->unkd6_bits.has_experience_bonus == 0)
    {
        self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 6));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (156, D_3E9230) BattleDebugText, D_3E9260);
        }
    }
}

/**
 * @brief Run the spell Blood Scylla. The caster is free after 360 ticks, or earlier when the battle is over, and the spell ends after 570.
 * @param self Spell script.
 */
void update_blood_scylla_spell(BattleMagicScript* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            if (self->unkd6_bits.has_experience_bonus == 0)
            {
                create_magic_start_rings(self, 6.0f);
            }

            create_blood_scylla(self);
            self->step = 1;
            break;
        case 1:
            if (self->timer < 360.0f)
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
            if (!(self->timer < 570.0f))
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
