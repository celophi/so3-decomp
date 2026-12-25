#include "overlays/3454-00/magic/blood_scylla.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/magic/blood_scylla_object.h"

class BattleActor;

class Battle392D90Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xC0];
    s8 unk458;
    u8 unk459[0x17];
    s32 unk470;
    u8 unk474[0x44];
    s32 unk4b8;
    s32 unk4bc;
    s32 unk4c0;
    s32 unk4c4;
};

class Battle392D90Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();
};

/**
 * @brief Start the effect at the caster, facing the same way, with a second model attached to it. The sequence only starts when the script has start rings.
 * @param self Spell script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void create_blood_scylla(BattleMagicScript* self)
{
    FieldVec4A position;
    FieldVec4A rotation;
    bool has_failed;
    s32 slot;
    Battle392D90Object* effect = (Battle392D90Object*)new (0) BattleBloodScyllaEffect;

    if (effect != 0)
    {
        effect->unk334 = (s32)self->targets[0];
        effect->unk338 = self->caster;
        ((Battle392D90Object2*)&effect->unk290)->func_slot2C();
        effect->unk358 = 0;
        effect->unk35c = 0xF;
        has_failed++;
        effect->unk60 = position = self->caster->position;
        effect->unk90 = rotation = self->caster->rotation;
        effect->unk458 = 0;

        if (effect->func_slot54(battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 1), 0, 0) & 0xFF)
        {
            slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                if (self->unkd6_bits.touches_ground != 0)
                {
                    effect->unk394 = from_sixteenths(self->caster->get_chain_bonus());
                }

                attach_child_effect((Battle3B2F80Object*)effect, 0, battle_get_indexed_entry(&self->data, 2), battle_get_indexed_entry(&self->data, 3));
                s32 cure_animation_data = battle_get_indexed_entry(&self->data, 5);
                effect->unk4b8 = battle_get_indexed_entry(&self->data, 4);
                effect->unk4bc = cure_animation_data;
                effect->unk290 = 2;
                effect->unk294 = slot;
                effect->unk298 = 3;
                effect->unk29c = 0;
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            effect->func_slot10();
            FlushCache(0);
        }
    }

    if (self->unkd6_bits.has_experience_bonus == 0)
    {
        self->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 6));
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
                create_magic_start_rings(self, 0, 6.0f);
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
