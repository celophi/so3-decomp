#include "overlays/3454-00/magic/ifrit_sword.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle387300Object3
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
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

/**
 * @brief Start the attack of Ifrit Sword at the caster, with four windows in which it hits.
 * @param self Spell script.
 */
void create_ifrit_sword_attack(BattleMagicScript* self)
{
    Battle387300Object3 settings;
    settings.unk20 = 0;
    settings.unk1c = 0;
    settings.unk14 = 0;
    settings.unk18 = 0;
    settings.unk00 = (s32)&self->data;
    settings.unk04 = 0;
    settings.unk08 = 2;
    settings.unk0c = 1;
    settings.unk10 = (s32)&self->caster->position;
    settings.unk18 = (s32)&self->caster->rotation;
    settings.unk24 = self->caster;
    settings.unk28 = (s32)self->targets[0];
    settings.unk30 = 8;
    settings.unk34 = 30.0f;
    settings.unk2c = 0;
    BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

    if (attack != 0)
    {
        if (self->unkd6_bits.touches_ground != 0)
        {
            attack->power_rate = from_sixteenths(self->caster->get_chain_bonus());
        }

        attach_child_effect((Battle3B2F80Object*)attack, 0, battle_get_indexed_entry(&self->data, 3), battle_get_indexed_entry(&self->data, 4));
        add_attack_window((Battle3C8390Object2*)attack, 4, 30.0f, 210.0f);
        add_attack_window((Battle3C8390Object2*)attack, 8, 32.0f, 212.0f);
        add_attack_window((Battle3C8390Object2*)attack, 0x10, 39.0f, 51.0f);
        add_attack_window((Battle3C8390Object2*)attack, 0x10, 130.0f, 165.0f);
    }

    if (self->unkd6_bits.has_experience_bonus == 0)
    {
        self->sequencer = battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 5));
    }
}

/**
 * @brief Run the spell Ifrit Sword. The caster is free after 180 ticks and the spell ends after 420.
 * @param self Spell script.
 */
void update_ifrit_sword_spell(BattleMagicScript* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            if (self->unkd6_bits.has_experience_bonus == 0)
            {
                create_magic_start_rings(self, 0, 3.0f);
            }

            create_ifrit_sword_attack(self);
            self->step = 1;
            break;
        case 1:
            if (self->timer < 180.0f)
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
