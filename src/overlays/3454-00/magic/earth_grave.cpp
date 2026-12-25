#include "overlays/3454-00/magic/earth_grave.h"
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

struct Battle390C70Object4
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
 * @brief Start the attack of Earth Grave in front of the caster. It hits in three windows.
 * @param self Spell script.
 */
void create_earth_grave_attack(BattleMagicScript* self)
{
    Battle390C70Object4 settings;
    FieldVec4A direction;
    FieldVec4A position;
    settings.unk20 = 0;
    settings.unk00 = (s32)&self->data;
    settings.unk1c = 0;
    settings.unk04 = 1;
    settings.unk14 = 0;
    settings.unk08 = 2;
    settings.unk18 = 0;
    settings.unk0c = 0;
    BattleActor* caster = self->caster;
    void* rotation = ((u8*)&caster->rotation);
    settings.unk18 = (s32)rotation;
    func_004CCBE0(rotation, &direction);
    settings.unk14 = (s32)&direction;
    position = caster->position;
    position.y = 0.0f;
    vu0_move_along_xyzw(&position, &position, &direction, caster->radius);
    settings.unk10 = (s32)&position;
    settings.unk24 = caster;
    settings.unk28 = (s32)self->targets[0];
    settings.unk30 = 6;
    settings.unk34 = 20.0f;
    settings.unk2c = 0;
    BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

    if (attack != 0)
    {
        if (self->unkd6_bits.touches_ground != 0)
        {
            attack->power_rate = from_sixteenths(self->caster->get_chain_bonus());
        }

        add_attack_window((Battle3C8390Object2*)attack, 4, 32.0f, 80.0f);
        add_attack_window((Battle3C8390Object2*)attack, 8, 50.0f, 80.0f);
        add_attack_window((Battle3C8390Object2*)attack, 0x10, 65.0f, 80.0f);
    }

    self->sequencer = (BattleSequencer*)(int)battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, (s32)3));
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
            create_magic_start_rings(self, 0, 1.5f);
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
