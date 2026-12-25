#include "overlays/3454-00/magic/dark_circle.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/cure_condition.h"
#include "overlays/3454-00/magic/dark_circle_object.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle3912B0Object2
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
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleModelObject* unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x39];
    s8 unk399;
    u8 unk39a[0x266];
    s32 unk600;
    BattleDarkCircleSoul unk604[11];
    s32 unk688;
};

struct Battle3912B0Object3Base
{
    u8 unk00[0x18];
};

class Battle3912B0Object3 : public Battle3912B0Object3Base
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
};

/**
 * @brief Start the dark circle on the ground below the first target, with its sequence.
 * @param self Spell script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void create_dark_circle(BattleMagicScript* self)
{
    bool has_failed;
    BattleModelObject* target_actor = self->targets[0];
    Battle3912B0Object2* effect = (Battle3912B0Object2*)new (0) BattleDarkCircleEffect;

    if (effect != 0)
    {
        effect->unk334 = target_actor;
        effect->unk338 = (s32)(void*)self->caster;
        ((Battle3912B0Object3*)&effect->unk290)->func_slot2C();
        effect->unk358 = 0;
        effect->unk35c = 0xE;
        effect->unk399 = 8;
        effect->unk600 = (s32)&self->data;
        FieldVec4A position = target_actor->position;
        position.y = get_ground_height(&position);
        has_failed = 1;
        effect->unk60 = position;

        if (effect->func_slot54(battle_get_indexed_entry(&self->data, 0), battle_get_indexed_entry(&self->data, 2), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                effect->unk290 = 2;
                effect->unk294 = slot;
            }
        }

        if (has_failed)
        {
            effect->func_slot10();
            FlushCache(0);
        }
    }

    self->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(self->caster, (void*)battle_get_indexed_entry(&self->data, 4));
}

/**
 * @brief Run the spell Dark Circle. The caster is free after 120 ticks, or earlier when the battle is over, and the spell ends after 420.
 * @param self Spell script.
 */
void update_dark_circle_spell(BattleMagicScript* self)
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->step)
        {
        case 0:
            create_magic_start_rings(self, 0, 2.0f);
            create_dark_circle(self);
            self->step = 1;
            break;
        case 1:
            if (self->timer < 120.0f)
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
