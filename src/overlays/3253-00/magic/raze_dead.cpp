#include "overlays/3253-00/magic/raze_dead.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleEffect;

/**
 * @brief Update the effect and apply the spell to the target after 140 ticks. Finish once the particles are gone.
 */
void BattleRazeDeadEffect::update()
{
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003AD2A0((Battle3B2750Object11*)this);

    switch (state)
    {
    case 0:
        float time = timer + g_frame_ticks;
        timer = time;

        if (!(time < 140.0f))
        {
            state++;
            battle_apply_attack_hit(unk338, this->target, &position, attack_kind, attack_index, 0, 0x100, 0, 0);
        }

        break;
    case 1:
        if (battle_part_is_finished(&part_set))
        {
            stop_effect_emitters(&unk290);
            state++;
            return;
        }

        break;
    default:
        if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            is_finished = 1;
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleRazeDeadEffect::~BattleRazeDeadEffect()
{
}

/**
 * @brief Start the effect of Raze Dead on the first target. If it cannot be made, the spell is applied right away.
 * @param self Spell script.
 */
void create_raze_dead_effect(BattleMagicScript* self)
{
    BattleModelObject* target_actor = self->targets[0];
    FieldVec4A position = target_actor->position;
    BattleRazeDeadEffect* effect = new (121, D_3E8578) BattleRazeDeadEffect;

    if (effect != 0)
    {
        effect->target = target_actor;
        effect->unk338 = self->caster;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        effect->attack_kind = 0;
        effect->attack_index = 27;
        effect->unk458[0] = 0;
        bool has_failed = true;
        effect->position = position;
        effect->rotation = target_actor->rotation;

        if (effect->load((void*)battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 1), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                self->effects[0].slot = slot;
                self->effects[0].pool = 2;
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

    self->effects[0].effect = effect;

    if (effect == 0)
    {
        battle_apply_attack_hit((void*)self->caster, target_actor, &position, 0, 27, 0, 0x100, 0, 0);
    }

    if (effect == 0)
    {
        battle_show_debug_text(new (156, D_3E8578) BattleDebugText, D_3E8590);
    }

    self->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(target_actor, (void*)battle_get_indexed_entry(&self->data, 2));

    if (self->sequencer == 0)
    {
        battle_show_debug_text(new (160, D_3E8578) BattleDebugText, D_3E85B0);
    }
}

/**
 * @brief Run the spell Raze Dead. It ends when its effect is over; the caster is free after 60 ticks.
 * @param self Spell script.
 */
void update_raze_dead_spell(BattleMagicScript* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 1.0f);
            create_raze_dead_effect(self);
            self->step = 1;
            break;
        case 1:
            u8 is_finished = 1 & 0xFF;
            BattleEffect* effect = self->effects[0].effect;

            if (effect != 0)
            {
                if (effect->is_finished == 0)
                {
                    is_finished = 0;
                }
                else
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->effects[0].pool, self->effects[0].slot);
                    self->effects[0].effect = 0;
                }
            }

            if (!!is_finished)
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
