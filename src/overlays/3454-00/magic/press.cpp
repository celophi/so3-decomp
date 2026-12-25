#include "overlays/3454-00/magic/press.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/magic/press_object.h"

class BattleActor;
class BattleEffect;
struct BattleIndexedData;
class LibTransform;

struct Battle385070Object4;

extern u8 D_16C2C0[];
extern u8 D_16C2E4[];

class Battle385070Object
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

    u8 unk04[0x54];
    LibTransform* unk58;
    u8 unk5c[0x234];
    u8 unk290[24];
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
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
    u8 unk459[0x7];
    s32 unk460;
    s32 unk464;
};

struct Battle385070Object4Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle385070Object4
{
    u8 unk00[0x48];
    BattleSequencer* unk48;
    u8 unk4c[0x8];
    BattleActor* unk54;
    s32 unk58;
    u8 unk5c[0x7A];
    union
    {
    u8 unkd6;
    Battle385070Object4Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    Battle385070Object* unke0;
    s16 unke4;
    s16 unke6;
};

struct Battle385070Object2Base
{
    u8 unk00[0x18];
};

class Battle385070Object2 : public Battle385070Object2Base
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
 * @brief Drop the weight of Press on the first target.
 * @param self Spell script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void create_press_effect(Battle385070Object4* self)
{
    Battle385070Object* made = (Battle385070Object*)new (0) BattlePressEffect;
    Battle385070Object* effect = made;

    if (effect != 0)
    {
        effect->unk334 = self->unk58;
        effect->unk338 = self->unk54;
        ((Battle385070Object2*)effect->unk290)->func_slot2C();
        effect->unk358 = 0;
        effect->unk35c = 0x1D;
        bool has_failed = 1;
        effect->unk458 = 0;

        if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 0), battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 1),
                                battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 2), 0) &
            0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    effect->unk394 = from_sixteenths(self->unk54->get_chain_bonus());
                }

                s32 smoke_data = battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 4);
                effect->unk460 = battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 3);
                effect->unk464 = smoke_data;
                effect->unk39a = 2;
                has_failed = 0;
                self->unke4 = slot;
                self->unke6 = 2;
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
    self->unk48 = battle_start_sequencer(self->unk54, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 7));
    BattleSequencer* sequencer = self->unk48;

    if (sequencer != 0 && effect != 0)
    {
        sequencer->transform = effect->unk58;
        sequencer->owns_transform = 0;
    }
}

struct Battle3852B0Object9
{
    u8 unk00[0x8];
};

struct Battle3852B0Object6Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle3852B0Object6
{
    Battle3852B0Object9 unk00[2];
    u8 unk10[0x4];
    u8 unk14;
    u8 unk15[0x3];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    s32 unk54;
    u8 unk58[0x7E];
    union
    {
    u8 unkd6;
    Battle3852B0Object6Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    BattleMagicScriptEffect unke0[3];
};

class Battle3852B0Object4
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
    u8 unk90[91];
    s8 unkeb;
    u8 unkec[0x1BC];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    u8 unk338[0x65];
    u8 unk39d;
    u8 unk39e[0x4];
    s8 unk3a2;
    u8 unk3a3[0xD5];
    s8 unk478;
    s8 unk479;
    s8 unk47a;
};

struct Battle3852B0Object4Layout
{
    u8* unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[91];
    s8 unkeb;
    u8 unkec[0x1BC];
    u8* unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    u8 unk338[0x65];
    u8 unk39d;
    u8 unk39e[0x4];
    s8 unk3a2;
    u8 unk3a3[0xD5];
    s8 unk478;
    s8 unk479;
    s8 unk47a;
};

struct Battle3852B0Object4LayoutInit : Battle3852B0Object4Layout
{
    Battle3852B0Object4LayoutInit()
    {
    (s32) func_003B3430(this);
    }

    ~Battle3852B0Object4LayoutInit();
};

struct Battle3852B0Object4LayoutMade : Battle3852B0Object4LayoutInit
{
    Battle3852B0Object4LayoutMade()
    {
    unk00 = D_16C2C0;
    unk2a8 = D_16C2E4;
    unk478 = 0;
    unk479 = 0;
    unk47a = 0;
    }
};

/**
 * @brief Take the object of a slot off its layer.
 * @param slot Slot to free.
 */
static inline void release_slot(BattleMagicScriptEffect* slot)
{
    battle_remove_effect((Battle2440D0Object3*)(g_battle->app->effects), (s32)slot->pool, (u32)slot->slot);
    slot->effect = 0;
}

/**
 * @brief Run the spell Press: drop the weight, send three bunnies away from where it landed and end when they are gone.
 * @param self Spell script.
 */
void update_press_spell(Battle3852B0Object6* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->unk14)
        {
        case 0:
            create_magic_start_rings((BattleMagicScript*)self, 0, 1.5f);
            create_press_effect((Battle385070Object4*)self);
            self->unk14 = 1;
            break;
        case 1:
        {
            BattleMagicScriptEffect* slot = &self->unke0[0];
            Battle3852B0Object4* first = (Battle3852B0Object4*)slot->effect;

            if (first != 0)
            {
                if (first->unk39d != 0)
                {
                    release_slot(slot);

                    if (g_battle->status->phase <= 5)
                    {
                        self->unk14 = 2;
                        FieldVec4A position = first->unk60;
                        position.y -= 50.0f;
                        float heading = battle_random_below(3.1415927f);

                        for (s32 bunny_index = 0; bunny_index < 3; bunny_index++)
                        {
                            Battle3852B0Object4* bunny = (Battle3852B0Object4*)new (0) Battle3852B0Object4LayoutMade;

                            if (bunny != 0)
                            {
                                FieldVec4A heading_vector;
                                FieldVec4A direction;
                                bunny->unk334 = self->unk54;
                                bunny->unk60 = position;
                                func_004CC2D0(heading, &heading_vector);
                                heading += 2.0943952f + battle_random_below(0.37699112f);
                                clear_vector((LibVector4*)&direction);
                                direction.w = 1.0f;
                                direction.x = heading_vector.w;
                                direction.z = heading_vector.z;
                                func_004CCC50(bunny->unk90, &direction, 0.0f);
                                bunny->unk2b0 = direction;
                                bunny->unk3a2 = 0;
                                bool has_failed = true;

                                if (bunny->func_slot54(battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)5),
                                                       battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)6), 0, 0) &
                                    0xFF)
                                {
                                    s32 slot_index = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), bunny, (s32)1, (s32)2);

                                    if (slot_index >= 0)
                                    {
                                        bunny->unkeb = 0;
                                        self->unke0[bunny_index].slot = slot_index;
                                        has_failed = false;
                                        self->unke0[bunny_index].pool = 2;
                                    }
                                }

                                if (has_failed)
                                {
                                    bunny->func_slot10();
                                    bunny = 0;
                                    func_00121FE0(0);
                                }
                            }

                            self->unke0[bunny_index].effect = (BattleEffect*)bunny;
                        }
                    }
                    else
                    {
                        self->unk14 = 3;
                    }
                }
            }
            else
            {
                self->unk14 = 3;
            }

            break;
        }
        case 2:
        {
            bool all_finished = true;

            for (s32 index = 0; index < 3; index++)
            {
                BattleMagicScriptEffect* slot = &self->unke0[index];

                if (self->unke0[index].effect != 0)
                {
                    if (((Battle3852B0Object4*)self->unke0[index].effect)->unk39d != 0)
                    {
                        release_slot(slot);
                    }
                    else
                    {
                        all_finished = false;
                    }
                }
            }

            if (all_finished)
            {
                self->unk14 = 3;
            }

            break;
        }
        case 3:
            if (self->unkd6_bits.bit1 != 0)
            {
                self->unkd6_bits.bit4 = 1;
                self->unk50 = 0;
                self->unkd6_bits.bit0 = 0;
            }

            break;
        default:
            self->unk14 = 3;
            break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float time = self->unk18;
            time += D_1B6688;
            float new_time = time;

            if (!(new_time < 90.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = new_time;
        }
    }
}
