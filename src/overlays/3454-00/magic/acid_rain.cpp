#include "overlays/3454-00/magic/acid_rain.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/acid_rain_object.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;
class LibTransform;

class Battle394850Object;

struct Battle394790ObjectBase
{
    u8 unk00[0x18];
};

class Battle394790Object : public Battle394790ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Let go of the smoke of the rain. */
BattleAcidRainEffect::~BattleAcidRainEffect()
{
    s32 value250 = (s32)smoke;

    if (value250 != 0)
    {
        ((Battle394790Object*)(value250 + 0xD0))->func_slot0C();
        smoke = 0;
    }
}

struct Battle394850Object4
{
    u8 unk00[0x48];
    BattleSequencer* unk48;
    u8 unk4c[0x8];
    void* unk54;
    s32 unk58;
    u8 unk5c[0x7C];
    u8 unkd8[8];
    Battle394850Object* unke0;
    s16 unke4;
    s16 unke6;
};

class Battle394850Object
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x54];
    LibTransform* unk58;
    u8 unk5c[0x74];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x88];
    s32 unk174;
    s32 unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0xC];
    s8 unk1ac;
    u8 unk1ad[0x9F];
    s32 unk24c;
    s32 unk250;
    s32 unk254;
};

class Battle394850Object2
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
 * @brief Start the rain on the first target, with its sequence.
 * @param self Spell script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void create_acid_rain(Battle394850Object4* self)
{
    s32 target_actor = self->unk58;
    Battle394850Object* allocated = (Battle394850Object*)new (0) BattleAcidRainEffect;
    Battle394850Object* effect = allocated;

    if (effect != 0)
    {
        effect->unk174 = target_actor;
        effect->unk178 = (s32)self->unk54;
        ((Battle394850Object2*)effect->unkd0)->func_slot2C();
        effect->unk198 = 0;
        effect->unk19c = 0x1C;
        bool has_failed = 1;
        effect->unk254 = battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 1);

        if (effect->func_slot50(battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 0), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                self->unke4 = slot;
                self->unke6 = 2;
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            effect->func_slot10();
            effect = 0;
            FlushCache(0);
        }
    }

    self->unke0 = effect;
    self->unk48 = battle_start_sequencer(self->unk54, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 2));
    BattleSequencer* sequencer = self->unk48;

    if (sequencer != 0 && effect != 0)
    {
        sequencer->transform = effect->unk58;
        sequencer->owns_transform = 0;
    }
}
