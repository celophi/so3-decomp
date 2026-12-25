#include "overlays/3454-00/magic/deep_freeze.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle390F90Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    BattleActor* unk24;
    BattleModelObject* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    u8 unk3c[0x4];
};

/**
 * @brief Start the attack of Deep Freeze on the ground below the first target, with its sequence.
 * @param self Spell script.
 */
void create_deep_freeze_attack(BattleMagicScript* self)
{
    Battle390F90Object5 settings;
    FieldVec4A position;
    settings.unk20 = 0;
    settings.unk00 = (s32)&self->data;
    settings.unk1c = 0;
    settings.unk08 = 2;
    settings.unk14 = 0;
    settings.unk0c = 1;
    settings.unk18 = 0;
    settings.unk04 = 0;
    BattleModelObject* target_actor = self->targets[0];
    position = target_actor->position;
    float ground_y = get_ground_height(&position);
    settings.unk10 = (s32)&position;
    position.y = ground_y;
    settings.unk24 = self->caster;
    settings.unk30 = 9;
    settings.unk34 = 45.0f;
    settings.unk28 = target_actor;
    settings.unk2c = 0;
    BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

    if (attack != 0)
    {
        if (self->unkd6_bits.touches_ground != 0)
        {
            attack->power_rate = from_sixteenths(self->caster->get_chain_bonus());
        }

        attack->releases_at_end = 0;
        add_attack_window((Battle3C8390Object2*)attack, 4, 95.0f, 314.0f);
        self->effects[0].slot = settings.unk38;
        self->effects[0].pool = settings.unk3a;
    }

    self->effects[0].effect = attack;
    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 3));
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
            create_magic_start_rings(self, 0, 2.0f);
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
