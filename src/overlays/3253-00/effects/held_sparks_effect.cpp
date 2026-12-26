#include "overlays/3253-00/effects/held_sparks_effect.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"

class Battle3AAD70Object;
class Battle3AADD0Object3;
class Battle3AADD0Object;
class Battle3AAE80Object;
class Battle3AB000Object;
struct Battle3AAE80Object3;

class Battle3AAD70Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    u8 unk04[0x24];
    Battle3AAD70Object* unk28;
};

struct Battle3AAD70ObjectBase
{
    u8 unk00[0xC];
};

class Battle3AAD70Object : public Battle3AAD70ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();
};

/**
 * @brief Release this object once its sparks are gone.
 * @param self Object that holds a spark emitter.
 */
void update_spark_holder(Battle3AAD70Object2* self)
{
    Battle3AAD70Object* emitter = self->unk28;

    if (emitter != 0)
    {
        if (emitter->func_slot18() == 0)
        {
            goto block_3;
        }
    }
    else
    {
    block_3:
        self->func_slot20();
    }
}

struct Battle3AADD0Object2
{
    u8 unk00[0x28];
    Battle3AADD0Object* unk28;
    u8 unk2c[0x4];
    u8 unk30[1];
};

class Battle3AADD0Object
{
public:
    Battle3AADD0Object3* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(s32 value0);
};

class Battle3AADD0Object3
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

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotFC();
};

/**
 * @brief Create the sparks from the stored settings and emit them once.
 * @param self Object that holds a spark emitter.
 * @return One, or zero when the sparks could not be made.
 */
s32 start_held_sparks(Battle3AADD0Object2* self)
{
    Battle3AADD0Object* emitter = self->unk28;

    if (emitter != 0)
    {
        if (emitter->func_slot0C((s32)self->unk30) != 0)
        {
            self->unk28->unk00->func_slotFC();
        }
        else
        {
            Battle3AADD0Object* failed_emitter = self->unk28;

            if (failed_emitter != 0)
            {
                failed_emitter->func_slot08(1);
            }

            self->unk28 = 0;
            FlushCache(0);
            return 0;
        }
    }
    else
    {
        return 0;
    }

    return 1;
}

extern u8 D_168D20[];
extern u8 D_168D50[];

struct Battle3AAE80Object2
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3AAE80Object3* unk1c;
    s32 unk20;
    u8 unk24[0x4];
    Battle3AAE80Object* unk28;
};

struct Battle3AAE80ObjectBase
{
    u8 unk00[0xC];
};

class Battle3AAE80Object : public Battle3AAE80ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle3AAE80Object3
{
    s32 unk00[1];
};

/**
 * @brief Destroy the object with its spark emitter and its sounds.
 * @param self Object to destroy.
 * @param flags Positive to also free the memory.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A5C40(Battle3AAE80Object2* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_168D20;
        Battle3AAE80Object* emitter = self->unk28;

        if (emitter != 0)
        {
            emitter->func_slot08(1);
        }

        self->unk28 = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 sound = self->unk1c->unk00[i];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[i] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_157610;
                lib_object_detach_owner(self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_157600;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_1575F0;
                    }
                }
            }
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3AB000Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x1];
    s8 unk25;
    u8 unk26[0x2];
    Battle3AB000Object* unk28;
    u8 unk2c[0x4];
    u8 unk30[0x4];
};

struct Battle3AB000ObjectBase
{
    s32 unk00;
    s32 unk04;
    s8 unk08;
    u8 unk09[0x3];
};

class Battle3AB000Object : public Battle3AB000ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10(s32 value0);
};

/**
 * @brief Create an emitter of elastic lines.
 * @param self Effect to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A5DC0(Battle3AB000Object2* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk00 = (s32)D_168D20;
    Battle3AB000Object* target2 = (Battle3AB000Object*)operator new(0x10, 449, D_3EA2A0);

    if (target2 != 0)
    {
        *(s32*)((u8*)target2 + 0xC) = (s32)D_15EDA0;
        target2->unk00 = 0;
        target2->unk04 = 0;
        target2->unk08 = 0;
        *(s32*)((u8*)target2 + 0xC) = (s32)D_168D50;
    }

    self->unk28 = target2;
    Battle3AB000Object* target = self->unk28;

    if (target != 0)
    {
        target->func_slot10((s32)self->unk30);
    }

    if (self->unk28 == 0)
    {
        battle_show_debug_text(new (453, D_3EA2A0) BattleDebugText, D_3EA2C0);
    }

    return self;
}
