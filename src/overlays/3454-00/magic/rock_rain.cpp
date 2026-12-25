#include "overlays/3454-00/magic/rock_rain.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle3818D0Object5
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
    u8 unk38[0x8];
};

/**
 * @brief Start the attack of Rock Rain on the ground below the first target.
 * @param self Spell script.
 */
void create_rock_rain_attack(BattleMagicScript* self)
{
    Battle3818D0Object5 settings;
    FieldVec4A position;
    settings.unk20 = 0;
    settings.unk00 = (s32)&self->data;
    settings.unk1c = 0;
    settings.unk04 = 1;
    settings.unk14 = 0;
    settings.unk08 = 2;
    settings.unk18 = 0;
    settings.unk0c = 0;
    BattleModelObject* target_actor = self->targets[0];
    position = target_actor->position;
    float ground = get_ground_height(&position);
    settings.unk10 = (s32)&position;
    position.y = ground;
    settings.unk24 = self->caster;
    settings.unk30 = 10;
    settings.unk34 = 40.0f;
    settings.unk28 = target_actor;
    settings.unk2c = 0;
    BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

    if (attack != 0)
    {
        if (self->unkd6_bits.touches_ground != 0)
        {
            attack->power_rate = from_sixteenths(self->caster->get_chain_bonus());
        }

        add_attack_window((Battle3C8390Object2*)attack, 4, 90.0f, 320.0f);
    }

    self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 3));
    BattleSequencer* sequencer = self->sequencer;

    if (sequencer != 0 && attack != 0)
    {
        sequencer->transform = (LibTransform*)attack->sound_emitter;
        sequencer->owns_transform = 0;
    }
}

/**
 * @brief Run the spell Rock Rain. The caster is free after 150 ticks and the spell ends after 600.
 * @param self Spell script.
 */
void update_rock_rain_spell(BattleMagicScript* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 0, 2.5f);
            create_rock_rain_attack(self);
            self->step = 1;
            break;
        case 1:
            if (self->timer < 150.0f)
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
            if (!(self->timer < 600.0f))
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
