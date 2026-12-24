#include "include_asm.h"
#include "overlays/3454-00/text_002AF470.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/tracks.h"
#include "overlays/3454-00/battle_objects.h"
#include "main/resident_data.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/height_grid.h"
#include "overlays/lib/animation_channels.h"
#include "ee.h"
#include "main/object.h"
#include "main/sound.h"
#include "overlays/3454-00/battle_checks.h"
#include "main/main.h"
#include "sdk/main/libkernl_00121940.h"

void func_002B3100(void* object, void* context);

struct Battle3776F0Object2;

void func_003776F0(void* self, Battle3776F0Object2* object, u32 value, void* object2, u32 value2);

struct ObjectPointer04
{
    u32 unk00;
    void* unk04;
};

u32 func_473390(u32 value, const void* data);

u32 func_473940(u32 value, const void* data);

void func_002A1390(void* object);

void func_002919A0(void* object);

extern u8 D_3E0878[];
extern const u8 D_3E06A8[];
extern const u8 D_3E07B8[];

struct N57Owner2F0C
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2EB8];
    u32 unk2f0c;
};

struct N57Owner2F24
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2ED0];
    u32 unk2f24;
};

struct ConstantByteSetterOwnertext_002AF470
{
    u8 unk00[0x4];
    u8 unk04;
    u8 unk05[0x5B];
    u8 unk60;
    u8 unk61[0xAC];
    u8 unk10d;
    u8 unk10e[0x395];
    u8 unk4a3;
};

struct HalfwordGetterOwnertext_002AF470
{
    u8 unk00[0x18];
    s16 unk18;
};

struct ByteGetterOwnertext_002AF470
{
    u8 unk00[0xCD1];
    u8 unkcd1;
    u8 unkcd2[0x8];
    u8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0x7];
    u8 unkce7;
    u8 unkce8[0x22E];
    u8 unkf16;
};

struct WordGetterOwnertext_002AF470
{
    u8 unk00[0xD30];
    u32 unkd30;
    u32 unkd34;
    u32 unkd38;
};

struct NestedWordResultOwnertext_002AF470
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x418];
    u32 unk46c;
};

void func_002AF0F0(void* object0);

void func_002AF470(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_002AF0F0(self);
    ee_restore_stack(stack);
}

void func_002AF470(void* object0);

void func_002AF0F0(void* object0);

void func_002AF4B0(BattlePartSet* self, s32 value, s32 value2, s32 value3, float amount)
{
    self->unk14 = value;
    self->unk18 = amount;
    self->unk20 = value2;
    self->unk21 = value3;

    if (self->unk22 != 0)
    {
        if (D_1B6468->unk2c_bits.bit3 == 0)
        {
            D_1B6468->unk2c_bits.bit3 = 1;
            func_002AF470(self);
            D_1B6468->unk2c_bits.bit3 = 0;
            return;
        }
    }

    func_002AF0F0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002AF540);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002AF5E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", __dt__16FieldMotionBlendFv);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002AF710);

s32 func_002AF910(BattleBodyPart* self, s32 value)
{
    if (value >= self->unka4 || value < 0)
    {
        return 0;
    }

    return self->unk0c + value * 8;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002AF950);

void func_002AF950(void* object0);

void func_002AFA60(BattleBodyPart* self, s32 value)
{
    self->frame = 0.0f;
    self->unk94 = 0;
    self->unk98 = 0.0f;
    clear_vector((LibVector4*)&self->unk1f0);
    self->unk202 = 1;
    self->unk203 = 0;
    self->unk209 = 0;
    self->unk201 = 1;
    self->unk206 = 0;
    self->unk208 = 0;
    self->unk209 = 0;
    self->unk20b = 0;
    self->unk207 = 0;
    self->unk207 = 0;
    self->unk204 = 0;
    self->unk200 = 2;

    if (self->unk20c == 0)
    {
        func_002AF950(self);
    }

    if (value == 0)
    {
        lib_animation_apply((LibAnimation*)self->unkb0, 0, 0.0f);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002AFB00);

class Battle2B0020Object;

struct Battle2B0020Object2
{
    u8 unk00[0x8];
    Battle2B0020Object* unk08;
    void* unk0c;
    u8 unk10[0xA0];
    u8 unkb0[112];
    s32 unk120;
    u8 unk124[0xE9];
    u8 unk20d;
    u8 unk20e[0x2];
    s32 unk210;
};

struct Battle2B0020ObjectBase
{
    u8 unk00[0xC];
};

class Battle2B0020Object : public Battle2B0020ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_15F9E8[];

void operator delete(void* object);

void func_004BDD10(void* object0);

extern u8 D_15ED00[];
extern u8 D_15BCE0[];
extern u8 D_15BCB0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void func_004C0370(void* object0, s16 value1);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B0020(Battle2B0020Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk210 = (s32)D_15F9E8;
        operator delete(self->unk0c);
        self->unk0c = 0;

        if (self->unk20d != 0)
        {
            Battle2B0020Object* target = self->unk08;

            if (target != 0)
            {
                target->func_slot08(1);
            }

            self->unk08 = 0;
            func_004BDD10(self->unkb0);
        }

        void* state = &self->unk120;

        if (state != 0)
        {
            self->unk120 = (s32)D_15ED00;

            if (state != 0)
            {
                self->unk120 = (s32)D_15BCE0;

                if (state != 0)
                {
                    self->unk120 = (s32)D_15BCB0;

                    if (state != 0)
                    {
                        self->unk120 = (s32)D_15BE60;
                        lib_object_detach_owner(state);
                        s32 state2 = (s32)&self->unk120;

                        if (state2 != 0)
                        {
                            self->unk120 = (s32)D_15BE50;

                            if (state2 != 0)
                            {
                                self->unk120 = (s32)D_15BE40;
                            }
                        }
                    }
                }
            }
        }

        func_004C0370(self->unkb0, -1);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2B0140Object3
{
    u8 unk00[0x4];
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    u8 unk10[64];
    u8 unk50[64];
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x4];
    s32 unka4;
    u8 unka8[0x8];
    u8 unkb0[112];
    u8 unk120[208];
    FieldVec4A unk1f0;
    u8 unk200[0x1];
    s8 unk201;
    s8 unk202;
    s8 unk203;
    s8 unk204;
    s8 unk205;
    s8 unk206;
    s8 unk207;
    s8 unk208;
    s8 unk209;
    s8 unk20a;
    s8 unk20b;
    s8 unk20c;
    s8 unk20d;
    u8 unk20e[0x2];
    s32 unk210;
};

struct Battle2B0140Object
{
    s32 unk00;
};

struct Battle2B0140Object2
{
    s32 unk00;
};

extern u8 D_15F9E8[];

void func_004C04A0(void* object0);

void func_004C2E60(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B0140(Battle2B0140Object3* self)
{
    self->unk210 = (s32)D_15F9E8;
    func_004C04A0(self->unkb0);
    func_004C2E60(self->unk120);
    self->unk90 = 0;
    Battle2B0140Object* target2 = (Battle2B0140Object*)self->unk10;
    self->unk94 = 0;
    Battle2B0140Object2* target = (Battle2B0140Object2*)self->unk50;
    self->unk98 = 0;
    self->unk9c = 0;
    self->unka4 = 0;
    clear_vector((LibVector4*)&self->unk1f0);

    for (s32 i = 0; i < 0x10; i++)
    {
        target->unk00 = 0;
        target2->unk00 = 0;
        target++;
        target2++;
    }

    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = 0;
    self->unk202 = 1;
    self->unk203 = 0;
    self->unk204 = 0;
    self->unk201 = 1;
    self->unk205 = 0;
    self->unk206 = 0;
    self->unk207 = 0;
    self->unk208 = 0;
    self->unk209 = 0;
    self->unk20a = 0;
    self->unk20b = 0;
    self->unk20c = 0;
    self->unk20d = 0;
    self->unk207 = 0;
    return self;
}

struct Battle2B0240Object
{
    s32 unk00;
};

extern u8 D_15ED00[];
extern u8 D_15BCE0[];
extern u8 D_15BCB0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B0240(Battle2B0240Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15ED00;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BCE0;

            if (self != 0)
            {
                self->unk00 = (s32)D_15BCB0;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE60;
                    lib_object_detach_owner(self);

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE50;

                        if (self != 0)
                        {
                            self->unk00 = (s32)D_15BE40;
                        }
                    }
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B02F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B0350);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", set_translation__18LibAnimationTargetFfff);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B0410);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B0530);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", set_orientation_components__18LibAnimationTargetFffff);

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Copy the scale and keep its change from the previous scale.
 * @param value New scale.
 */
void LibAnimationTarget::copy_scale(const LibVector4* value)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = value->x - previous->x;
        scale_delta.y = value->y - previous->y;
        scale_delta.z = value->z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    copy_vector(&scale, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Copy the scale and keep its change from the previous scale.
 * @param value New scale.
 */
void LibAnimationTarget::set_scale_vector(const LibVector4* value)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = value->x - previous->x;
        scale_delta.y = value->y - previous->y;
        scale_delta.z = value->z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    copy_vector(&scale, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Set the scale's xyz and keep its change from the previous scale.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
void LibAnimationTarget::set_scale(float x, float y, float z)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = x - previous->x;
        scale_delta.y = y - previous->y;
        scale_delta.z = z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    scale.x = x;
    scale.y = y;
    scale.z = z;
}
#pragma pop

void func_002B0880(void* object)
{
}

s32 func_002B0890(void* object)
{
    return 4;
}

void func_002B08A0(ObjectPointer04* self)
{
    func_002B1380(self->unk04);
}

void func_002B08C0(ObjectPointer04* self)
{
    func_002B1300(self->unk04);
}

void func_002B08E0(void* object)
{
}

/** Store 0x1 at receiver offset 0x10D. */
void func_002B08F0(ConstantByteSetterOwnertext_002AF470* self)
{
    self->unk10d = 0x1;
}

/** Store 0x1 at receiver offset 0x10D. */
void func_002B0900(ConstantByteSetterOwnertext_002AF470* self)
{
    self->unk10d = 0x1;
}

/** Store 0x1 at receiver offset 0x10D. */
void func_002B0910(ConstantByteSetterOwnertext_002AF470* self)
{
    self->unk10d = 0x1;
}

s32 func_002B0920(void* object)
{
    return 1;
}

struct N57Word14And178
{
    u8 unk00[0x14];
    u32 unk14;
    u8 unk18[0x160];
    u32 unk178;
};

/** Copy the word at receiver offset 0x178 to offset 0x14. */
void func_002B0930(N57Word14And178* self)
{
    self->unk14 = self->unk178;
}

void func_002B0940(void* object)
{
}

class Battle2B0950Object2;

struct Battle2B0950Object
{
    u8 unk00[0x30];
    Battle2B0950Object2* unk30;
};

class Battle2B0950Object2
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

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

};

void func_002B0950(Battle2B0950Object* self)
{
    self->unk30->func_slotFC();
}

struct Battle2B0980ObjectBase
{
    u8 unk00[0xC];
};

class Battle2B0980Object : public Battle2B0980ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();

};

bool func_002B0980(s32 value)
{
    return !((Battle2B0980Object*)(value + 0x30))->func_slot18();
}

class Battle2B09B0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual float func_slot1C();

    virtual s32 func_slot20();

    virtual void func_slot24();

    u8 unk04[0x18];
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    u8 unk2c;
    u8 unk2d[0x1];
    u8 unk2e;
};

void func_002B09B0(Battle2B09B0Object* self)
{
    u8 value2c = self->unk2c;
    BattleData_68* target = D_1B6468->unk68;

    if (has_missing_bits(target->unk02, value2c) == 0)
    {
        if (self->unk2e == 0)
        {
            if (target->unk01 <= 4)
            {
                float scale = self->unk28 - g_frame_ticks;
                self->unk28 = scale;

                if (scale <= 0.0f)
                {
                    self->unk28 = scale + self->unk24;
                    self->func_slot1C();
                }

                if (!(self->unk1c < 0.0f))
                {
                    float scale2 = self->unk20 + g_frame_ticks;
                    self->unk20 = scale2;

                    if (!(scale2 < self->unk1c))
                    {
                        self->unk2e = 1;
                    }
                }
            }
            else
            {
                self->unk2e = 1;
            }
        }
        else if (self->func_slot20() != 0)
        {
            self->func_slot24();
        }
    }
}

s32 func_002B0AD0(void* object)
{
    return 4;
}

struct SmallConditionalInput04
{
    u8 unk00[4];
    float unk04;
};

s32 func_002B0AF0(void* object, const void* value, float* zero_output, float* small_output)
{
    const SmallConditionalInput04* state = (const SmallConditionalInput04*)value;

    if (!(state->unk04 <= 0.0f))
    {
        *zero_output = 0.0f;
        *small_output = 0.05f;
        return 1;
    }

    return 0;
}

extern u8 D_15BE40[];

extern u8 D_15BE50[];

extern u8 D_15BE60[];

extern const u8 D_15EF30[];

struct FieldVtableB5CE0
{
    const void* vtable;
};

void* func_002B0B30(void* receiver, s16 value)
{
    FieldVtableB5CE0* object = (FieldVtableB5CE0*)receiver;

    if (receiver != 0)
    {
        object->vtable = D_15EF30;

        if (receiver != 0)
        {
            object->vtable = D_15BE60;
            lib_object_detach_owner(receiver);

            if (receiver != 0)
            {
                object->vtable = D_15BE50;

                if (receiver != 0)
                {
                    object->vtable = D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            operator delete(receiver);
        }
    }

    return receiver;
}

s32 func_002B0BC0(void* object)
{
    return 14;
}

extern u8 D_15EF50[];

struct FieldVtableB5D80
{
    const void* vtable;
};

void* func_002B0BD0(void* receiver, s16 value)
{
    FieldVtableB5D80* object = (FieldVtableB5D80*)receiver;

    if (receiver != 0)
    {
        object->vtable = D_15EF50;

        if (receiver != 0)
        {
            object->vtable = D_15BE60;
            lib_object_detach_owner(receiver);

            if (receiver != 0)
            {
                object->vtable = D_15BE50;

                if (receiver != 0)
                {
                    object->vtable = D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            operator delete(receiver);
        }
    }

    return receiver;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B0C90);

struct FieldWord14And338
{
    u8 unk00[0x14];
    u32 unk14;
    u8 unk18[0x320];
    u32 unk338;
};

void func_002B0D70(FieldWord14And338* self)
{
    self->unk14 = self->unk338;
}

void operator delete(void* object);

BattleClass15F060::~BattleClass15F060()
{
}

/** Store 0x8 at receiver offset 0x60. */
void func_002B0E10(ConstantByteSetterOwnertext_002AF470* self)
{
    self->unk60 = 0x8;
}

void operator delete[](void* object);

void func_0026B5B0(void* object0);

void operator delete(void* object);

/** Free the owned array and leave the global table of these effects. */
inline BattleClass15F2F0::~BattleClass15F2F0()
{
    if (unk4e8 != 0)
    {
        delete[] unk4e8;
        unk4e8 = 0;
    }

    func_0026B5B0(this);
}

BattleClass15F270::~BattleClass15F270()
{
}

void func_002B0EF0(u8* receiver, void* value1, void* value2, void* value3)
{
    u8* adjusted = receiver;

    if (adjusted != 0) {
        adjusted = adjusted + 0x290;
    }

    func_003776F0(receiver + 0x460, (Battle3776F0Object2*)adjusted, (u32)value1, value2, 1);
}

/** Store 0x8 at receiver offset 0x60. */
void func_002B0F30(ConstantByteSetterOwnertext_002AF470* self)
{
    self->unk60 = 0x8;
}

/** Store 0x1 at receiver offset 0x4A3. */
void func_002B0F40(ConstantByteSetterOwnertext_002AF470* self)
{
    self->unk4a3 = 0x1;
}

struct Battle2B0F50Object
{
    s32 unk00;
};

extern u8 D_15F5A0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B0F50(Battle2B0F50Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F5A0;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** Store 0x1 at receiver offset 0x4. */
void func_002B0FE0(ConstantByteSetterOwnertext_002AF470* self)
{
    self->unk04 = 0x1;
}

extern u8 D_15F640[];

void* func_002B0FF0(void* receiver, s16 value)
{
    FieldVtableB5D80* object = (FieldVtableB5D80*)receiver;

    if (receiver != 0)
    {
        object->vtable = D_15F640;

        if (receiver != 0)
        {
            object->vtable = D_15BE60;
            lib_object_detach_owner(receiver);

            if (receiver != 0)
            {
                object->vtable = D_15BE50;

                if (receiver != 0)
                {
                    object->vtable = D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            operator delete(receiver);
        }
    }

    return receiver;
}

/** Return the signed halfword at receiver offset 0x18. */
s16 func_002B1080(const void* object)
{
    const HalfwordGetterOwnertext_002AF470* receiver = (const HalfwordGetterOwnertext_002AF470*)object;
    return receiver->unk18;
}

void func_002B1090(void* object)
{
}

/** Return the word at receiver offset 0xD30. */
u32 func_002B10A0(const void* object)
{
    const WordGetterOwnertext_002AF470* receiver = (const WordGetterOwnertext_002AF470*)object;
    return receiver->unkd30;
}

/** Return the word at receiver offset 0xD34. */
u32 func_002B10B0(const void* object)
{
    const WordGetterOwnertext_002AF470* receiver = (const WordGetterOwnertext_002AF470*)object;
    return receiver->unkd34;
}

/** Return the word at receiver offset 0xD38. */
u32 func_002B10C0(const void* object)
{
    const WordGetterOwnertext_002AF470* receiver = (const WordGetterOwnertext_002AF470*)object;
    return receiver->unkd38;
}

/** Return the unsigned byte at receiver offset 0xCDF. */
u8 func_002B10D0(const void* object)
{
    const ByteGetterOwnertext_002AF470* receiver = (const ByteGetterOwnertext_002AF470*)object;
    return receiver->unkcdf;
}

/** Return the unsigned byte at receiver offset 0xCDA. */
u8 func_002B10E0(const void* object)
{
    const ByteGetterOwnertext_002AF470* receiver = (const ByteGetterOwnertext_002AF470*)object;
    return receiver->unkcda;
}

/** Return the unsigned byte at receiver offset 0xCD1. */
u8 func_002B10F0(const void* object)
{
    const ByteGetterOwnertext_002AF470* receiver = (const ByteGetterOwnertext_002AF470*)object;
    return receiver->unkcd1;
}

/** Return the unsigned byte at receiver offset 0xCE7. */
u8 func_002B1100(const void* object)
{
    const ByteGetterOwnertext_002AF470* receiver = (const ByteGetterOwnertext_002AF470*)object;
    return receiver->unkce7;
}

s32 func_002B1110(void* object)
{
    return 0;
}

s32 func_002B1120(void* object)
{
    return 0;
}

s32 func_002B1130(void* object)
{
    return 0;
}

void func_002B1140(void* object)
{
}

s32 func_002B1150(void* object)
{
    return 0;
}

s32 func_002B1160(void* object)
{
    return 0;
}

/** Return the unsigned byte at receiver offset 0xF16. */
u8 func_002B1170(const void* object)
{
    const ByteGetterOwnertext_002AF470* receiver = (const ByteGetterOwnertext_002AF470*)object;
    return receiver->unkf16;
}

struct Battle2B1180Object
{
    u8 unk00[0xCC8];
    s32 unkcc8;
    u8 unkccc[0x48];
    s32 unkd14;
};

s32 func_002B1180(Battle2B1180Object* self)
{
    s32 state = self->unkcc8 & 0x83410F5C;
    return self->unkd14 ^ state;
}

s32 func_002B11A0(void* object)
{
    return 0;
}

s32 func_002B11B0(void* object)
{
    return 0;
}

s32 func_002B11C0(void* object)
{
    return 0;
}

s32 func_002B11D0(void* object)
{
    return 0;
}

s32 func_002B11E0(void* object)
{
    return 0;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledSlerpQuaternionTrack* slerp_quaternion_track_pool_allocate(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}
#pragma pop

struct FieldListResult
{
    u32 unk00;
    s32 count;
    u64* values;
};

struct FieldListReceiver
{
    virtual void slot00() = 0;

    virtual void slot04() = 0;

    virtual void slot08() = 0;

    virtual void slot0C() = 0;

    virtual void slot10() = 0;

    virtual void slot14() = 0;

    virtual void slot18() = 0;

    virtual void slot1C() = 0;

    virtual void slot20() = 0;

    virtual void slot24() = 0;

    virtual FieldListResult* getList() = 0;
};

s32 func_002B1300(void* receiver)
{
    FieldListReceiver* object = (FieldListReceiver*)receiver;
    FieldListResult* list = object->getList();

    if (list != 0)
    {
        s32 count = list->count;
        u64* values = list->values;
        s32 i = 0;

        while (i < count)
        {
            if (*values != 0)
            {
                return 1;
            }

            i++;
            values++;
        }
    }

    return 0;
}

struct FieldBitsetResult
{
    s32 count;
    u32 unk04;
    u64* words;
};

s32 func_002B1380(void* receiver)
{
    FieldListReceiver* object = (FieldListReceiver*)receiver;
    FieldBitsetResult* list = (FieldBitsetResult*)object->getList();

    if (list == 0)
    {
        return 0;
    }

    s32 count = list->count;
    s32 set_count = 0;
    u32 index = 0;

    while ((s32)index < count)
    {
        if ((list->words[index >> 6] >> (index & 0x3F)) & 1)
        {
            set_count++;
        }

        index++;
    }

    return set_count;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1410);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1500);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1510);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1520);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1530);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1540);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1570);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1580);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1590);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B15D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1600);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1620);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1630);

/** @brief Destroy the object. */
BattleClass15FA10::~BattleClass15FA10()
{
}

struct Battle2B16E0Object;

struct Battle2B16E0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[368];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002628E0(void* owner, void* target, s32 value);

struct Battle243D50Object;

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

struct BattlePartSet;

float func_002AEF40(BattlePartSet* self);

void func_002B16E0(BattleClass15FAF0* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2B16E0Object* target = (Battle2B16E0Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result && func_002AEF40((BattlePartSet*)target->unk1f0) <= 50.0f)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B17D0);

struct Battle2B1CE0Object;

struct Battle2B1CE0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[368];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

float func_002AEF40(BattlePartSet* self);

void func_002B1CE0(BattleClass15FAF0* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2B1CE0Object* target = (Battle2B1CE0Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result && func_002AEF40((BattlePartSet*)target->unk1f0) <= 57.0f)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B1DD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B2050);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B22F0);

class Battle2B2AF0Object2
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

    u8 unk04[0x28C];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xC3];
    float unk368;
    u8 unk36c[0x31];
    u8 unk39d;
    u8 unk39e[0xC2];
    u8 unk460;
};

struct Battle2B2AF0ObjectBase
{
    u8 unk00[0x18];
};

class Battle2B2AF0Object : public Battle2B2AF0ObjectBase
{
public:
    virtual void func_slot08();

    virtual float func_slot0C();
};

float func_003B2750(void* object0);

void func_002B2AF0(Battle2B2AF0Object2* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        func_003B2750(self);

        if (self->unk460 == 1 && self->unk39d == 0)
        {
            self->func_slot58();

            if (self->unk39d != 0)
            {
                ((Battle2B2AF0Object*)self->unk290)->func_slot0C();
            }
        }

        self->unk368 += g_frame_ticks;
    }
}

struct Battle2B2BA0Object3;
struct Battle2B2BA0Object;

struct Battle2B2BA0Object3
{
    u8 unk00[0x55E];
    u8 unk55e;
};

struct Battle2B2BA0Object
{
    u8 unk00[0x380];
    float unk380;
    float unk384;
};

void func_002B2BA0(BattleClass15FA90* self)
{
    float scale;

    if ((Battle2B2BA0Object*)self->unk460 != 0)
    {
        float value468 = self->unk468;

        if (((Battle2B2BA0Object3*)(Battle2B2BA0Object3*)self->unk338)->unk55e == 5)
        {
            scale = value468;
            scale += 0.2f;
            scale = ee_min(scale, 3.0f);
        }
        else
        {
            scale = value468;
            scale -= 0.2f;
            scale = ee_max(scale, 1.0f);
        }

        self->unk468 = scale;
        Battle2B2BA0Object* target = (Battle2B2BA0Object*)self->unk460;
        target->unk380 = scale;
        target->unk384 = scale;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B2C30);

struct Battle2B2F00Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[616];
    s8 unk458;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

void func_002AED60(BattlePartSet* object, u8 value);

s32 func_002B2F00(Battle2B2F00Object* self, void* object, s32 value)
{
    self->unk458 = 0;

    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    func_002AED60((BattlePartSet*)self->unk1f0, 1);
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B2F50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B3100);

struct Battle2B3260Object;
struct Battle2B3260Object2;

struct Battle2B3260Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x3B];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0x7];
    s8 unk3a9;
    u8 unk3aa[0xC6];
    u8 unk470;
};

struct Battle2B3260Object2
{
    u8 unk00[0x460];
    s8 unk460;
};

void func_002628E0(void* owner, void* target, s32 value);

void func_002B3260(BattleClass15FAF0* self)
{
    Battle2B3260Object* target3 = (Battle2B3260Object*)self->unk2f10;

    if (target3 != 0 && target3->unk470 == 0)
    {
        self->unkcd1 = 0;
        self->unkcda = 0;
        void* valuebb8 = (void*)(s32)self->unkbb8;

        if (valuebb8 != 0)
        {
            func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
            self->unkbb8 = 0;
        }

        self->unk568 &= ~self->unk2f1c & 0xFF;

        if (D_1B6468->unk68->unk01 < 6)
        {
            Battle2B3260Object* target2 = (Battle2B3260Object*)self->unk2f10;
            target2->unk3a9 = 1;
            target2->unk360 = 0x3D124925;
            ((Battle2B3260Object*)(Battle2B3260Object*)self->unk2f10)->unk39f = 1;
            ((Battle2B3260Object*)(Battle2B3260Object*)self->unk2f10)->unk3a1 = 1;
        }

        self->unk2f10 = 0;
        self->unk2f14 = -1;
        self->unk2f18 = -1;
        Battle2B3260Object2* target = (Battle2B3260Object2*)self->unk2f24;

        if (target != 0)
        {
            target->unk460 = 1;
            self->unk2f24 = 0;
        }
    }
}

struct Battle2B3340Object;
struct Battle2B3340Object2;

struct Battle2B3340Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[380];
    u8 unk36c;
    u8 unk36d[0x32];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0xCE];
    s8 unk470;
    s8 unk471;
};

struct Battle2B3340Object2
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002AED60(BattlePartSet* object, u8 value);

void func_002AED00(BattlePartSet* object);

void func_002628E0(void* owner, void* target, s32 value);

void func_002B3340(BattleClass15FAF0* self)
{
    if ((Battle2B3340Object*)self->unk2f10 != 0)
    {
        bool result = func_00243D50(D_1B6468->unk18->unkb4, 4, self->unk2f14, self->unk2f18);

        if (result != 0)
        {
            Battle2B3340Object* target2 = (Battle2B3340Object*)self->unk2f10;

            if (target2->unk36c != 3)
            {
                target2->unk36c = 3;
                target2->unk470 = 1;
                target2->unk471 = 1;
                func_002AED60((BattlePartSet*)target2->unk1f0, 0);
                func_002AED00((BattlePartSet*)target2->unk1f0);
                target2->unk39f = 1;
                target2->unk3a1 = 1;
            }
        }

        self->unk2f10 = 0;
        self->unk2f14 = -1;
        self->unk2f18 = -1;
    }

    Battle2B3340Object2* target = (Battle2B3340Object2*)self->unk2f20;

    if (target != 0)
    {
        target->unk1dd = 1;
        self->unk2f20 = 0;
    }

    self->unkcd1 = 0;
    self->unkcda = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    self->unk568 &= ~self->unk2f1c & 0xFF;
}

struct Battle2B3450Object;
struct Battle2B3450Object3;

struct Battle2B3450Object
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

struct Battle2B3450Object3
{
    u8 unk00[0x470];
    u8 unk470;
    u8 unk471;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002B3450(BattleClass15FAF0* self)
{
    if (D_1B6468->unk68->unk01 >= 6)
    {
        Battle2B3450Object* target = (Battle2B3450Object*)self->unk2f20;

        if (target != 0)
        {
            target->unk1dd = 1;
            self->unk2f20 = 0;
        }

        self->unkcd1 = 0;
        self->unkcda = 0;
        void* valuebb8 = self->unkbb8;

        if (valuebb8 != 0)
        {
            func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
            self->unkbb8 = 0;
        }

        self->unk568 &= ~self->unk2f1c & 0xFF;
        goto block_22;
    }

    if ((Battle2B3450Object3*)self->unk2f10 != 0)
    {
        bool result = func_00243D50(D_1B6468->unk18->unkb4, 4, self->unk2f14, self->unk2f18);

        if (result)
        {
            if ((s32)self->unk2f24 != 0 && ((Battle2B3450Object3*)(Battle2B3450Object3*)self->unk2f10)->unk470 != 0)
            {
                self->unk2f24 = 0;
            }

            if (((Battle2B3450Object3*)(Battle2B3450Object3*)self->unk2f10)->unk471 != 0)
            {
                self->unk2f10 = 0;
                self->unk2f14 = -1;
                self->unk2f18 = -1;
                Battle2B3450Object* target2 = (Battle2B3450Object*)self->unk2f20;

                if (target2 != 0)
                {
                    target2->unk1dd = 1;
                    self->unk2f20 = 0;
                }

                self->unkcd1 = 0;
                self->unkcda = 0;
                void* valuebb82 = self->unkbb8;

                if (valuebb82 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                    self->unkbb8 = 0;
                }

                self->unk568 &= ~self->unk2f1c & 0xFF;
                goto block_22;
            }
        }
    }
    else
    {
        self->unkcd1 = 0;
        self->unkcda = 0;
        void* valuebb83 = self->unkbb8;

        if (valuebb83 != 0)
        {
            func_002628E0(D_1B6468->unk18->unkb8, valuebb83, 3);
            self->unkbb8 = 0;
        }

        self->unk568 &= ~self->unk2f1c & 0xFF;
    block_22:
        ;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B3610);

struct Battle2B3A20Object
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x616];
    s32 unkb88;
    u8 unkb8c[0x239C];
    s32 unk2f28[8];
    u8 unk2f48[0x1];
    s8 unk2f49;
};

void func_00286650(void* object0, void* object1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6);

void func_002B3A20(Battle2B3A20Object* self, void* object, s32 value, s32 value2, s32 value3, s32 value4, s32 value5)
{
    if ((s32)object == self->unkb88)
    {
        self->unk2f49 = 1;
    }

    if (self->unk561 == 3 && value5 == 0 && (value3 > 0 || value4 > 0) && self->unk570 == 1)
    {
        self->unk2f28[self->unk571] = (s32)object;
        self->unk571++;
    }

    func_00286650(self, object, value, value2, value3, value4, value5);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B3AB0);

void func_002B3BE0(u8* object, void* context)
{
    if (object[0xCD1] != 0) {
        if (object[0xCDF] == 0x21) {
            func_002B3100(object, context);
        }
    }
}

u8 func_00278710(void* object0, s32 value1);

void func_003D9D20(void* object0, s32 value1);

void func_002B3610(void* object0);

void func_002B22F0(void* object0);

void func_002B17D0(void* object0);

void func_002B60B0(void* object0);

void func_002B1DD0(void* object0);

void func_002B6A60(void* object0);

void func_002B5690(void* object0);

void func_002B3C20(BattleClass15FAF0* self)
{
    if (self->unkcd0 != 0 && func_00278710(self, 0))
    {
        void* value108 = D_1B6468->unk18->unk108;

        if (value108 != 0)
        {
            func_003D9D20(value108, 1);
        }

        return;
    }

    switch (self->unkcdf)
    {
        case 0x25:
        case 0x22:
        case 0x21:
        case 30:
            func_002B3610(self);
            return;
        case 0x1F:
            func_002B22F0(self);
            return;
        case 0x20:
            func_002B17D0(self);
            return;
        case 0x23:
            func_002B60B0(self);
            return;
        case 0x24:
            func_002B1DD0(self);
            return;
        case 0x26:
            func_002B6A60(self);
            return;
        case 0x27:
            func_002B5690(self);
        default:
            return;
    }
}

struct FieldByte570
{
    u8 unk00[0x570];
    u8 value;
};

void func_002B3D20(void* receiver)
{
    FieldByte570* object = (FieldByte570*)receiver;
    func_002919A0(receiver);
    object->value = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B3D50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B40C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B4380);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B4830);

struct Battle2B4A50Object;

struct Battle2B4A50Object
{
    u8 unk00[0x1C];
    s16 unk1c;
    s16 unk1e;
};

void func_002AEF70(BattlePartSet* object, float value);

class BattleActor;

u8 func_00291010(BattleActor* self);

struct BattleObjectB84;

u8 func_00290FD0(const BattleObjectB84* object);

float func_002928D0(void* object0, void* object1, s32 value2, s32 value3);

float func_002AEF40(BattlePartSet* self);

void func_002B4A50(BattleClass15FAF0* self)
{
    switch (self->action_step)
    {
        case 0:
            if (self->unk2f48 != 0)
            {
                func_002AEF70(&self->part_set, 7.0f);
                self->unk2f48 = 0;
            }

            Battle2B4A50Object* target2 = (Battle2B4A50Object*)self->action_data[self->action];
            target2->unk1c = 0;
            target2->unk1e = 0;
            self->action_step++;
            self->unk571 = 0;
            break;
        case 1:
            u8 value571 = self->unk571;

            for (s32 i = 0; i < value571; i++)
            {
                void* value2f28 = (void*)(s32)self->unk2f28[i];

                if (!func_00291010((BattleActor*)value2f28) && !func_00290FD0((const BattleObjectB84*)value2f28))
                {
                    FieldVec4A vector;
                    clear_vector((LibVector4*)&vector);
                    vector.y = -11.5f;
                    func_002928D0(value2f28, &vector, 0, 1);
                }
            }

            self->unk571 = 0;

            if (!(func_002AEF40(&self->part_set) < 30.0f))
            {
                Battle2B4A50Object* target = (Battle2B4A50Object*)self->action_data[self->action];
                target->unk1c = 40;
                target->unk1e = -20;
                self->action_step++;
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B4BD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B4EC0);

u8 func_00278710(void* object0, s32 value1);

void func_003D9D20(void* object0, s32 value1);

void func_002B3D50(void* object0);

class BattleClass15FAF0;

void func_002B3340(BattleClass15FAF0* self);

void func_00275790(void* object0, float value1);

u8 func_002B4EC0(s32 value0);

void func_002B4A50(BattleClass15FAF0* self);

u8 func_002B4BD0(void* object0);

u8 func_002B4830(s32 value0);

u8 func_002B4380(void* object0);

u8 func_002B40C0(void* object0);

class BattlePlayerActor;

void func_00278330(BattlePlayerActor* self);

void func_002B5090(BattleClass15FAF0* self)
{
    u8 value561 = self->action;

    if (0 <= value561 && value561 <= 5 && func_00278710((void*)self, 4) != 0)
    {
        self->unkcd0 = 1;
        void* value108 = D_1B6468->unk18->unk108;

        if (value108 != 0)
        {
            func_003D9D20(value108, 1);
        }

        return;
    }

    s32 state = 0;

    switch (value561)
    {
        case 0xD:
            func_002B3D50(self);
            break;
        case 0xC:
            if (self->unk573 == 0)
            {
                func_002B3340(self);
                self->unk573++;
            }

            func_00275790(self, 27.0f);
            break;
        case 0:
            state = func_002B4EC0((s32)self) & 0xFF;
            break;
        case 3:
            func_002B4A50(self);
            break;
        case 2:
            state = func_002B4BD0(self) & 0xFF;
            break;
        case 6:
            state = func_002B4830((s32)self) & 0xFF;
            break;
        case 8:
            state = func_002B4380(self) & 0xFF;
            break;
        case 9:
            state = func_002B40C0(self) & 0xFF;
            break;
    }

    if (state == 0)
    {
        func_00278330(self);
    }
}

struct Battle2B5230Object;

struct Battle2B5230Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002B16E0(BattleClass15FAF0* self);

void func_002B5FB0(BattleClass15FAF0* self);

void func_002B3260(BattleClass15FAF0* self);

void func_002B1CE0(BattleClass15FAF0* self);

void func_002B6950(BattleClass15FAF0* self);

void func_002B5570(BattleClass15FAF0* self);

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_00276C80(void* object0, s32 value1, s32 value2);

void func_002B5230(BattleClass15FAF0* self, s32 value, s32 value2)
{
    if (self->unkcd1 != 0)
    {
        u32 state = value & 0xFF;

        if (state - 6 > 1 && state != 0x10)
        {
            if (self->unkcd7 != 0 && state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:
            u8 valuecdf = self->unkcdf;

            switch (valuecdf)
            {
                case 0x20:
                    func_002B16E0(self);
                    break;
                case 0x23:
                    func_002B5FB0(self);
                    break;
                case 0x25:
                case 0x22:
                case 0x21:
                case 30:
                    func_002B3260(self);
                    break;
                case 0x24:
                    func_002B1CE0(self);
                    break;
                case 0x26:
                    func_002B6950(self);
                    break;
                case 0x27:
                    func_002B5570(self);
                    break;
                default:
                    self->unkcd1 = 0;
                    void* valuebb8 = (void*)(s32)self->unkbb8;

                    if (valuebb8 != 0)
                    {
                        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                        self->unkbb8 = 0;
                    }

                    break;
            }
        }
    }

    if ((value2 & 0xFF) == 5)
    {
        Battle2B5230Object* target = (Battle2B5230Object*)self->unk2ef0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ef6, self->unk2ef4, self->unk2ef8);

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2ef0 = 0;
            self->unk2ef6 = -1;
            self->unk2ef4 = -1;
            self->unk2ef8 = -1;
        }
    }

    func_00276C80(self, value, value2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B53F0);

void func_002B5490(void* receiver)
{
    N57Owner2F0C* object = (N57Owner2F0C*)receiver;
    func_002A1390(receiver);
    object->unk2f0c = func_473940(object->unk50, D_3E06A8);
}

struct Battle2B54D0Object
{
    s32 unk00;
    u8 unk04[0x660];
    float unk664;
    u8 unk668[0x2858];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
    s32 unk2ef0;
    u8 unk2ef4[0x1C];
    s32 unk2f10;
    u8 unk2f14[0x4];
    s32 unk2f18;
    u8 unk2f1c[0x4];
    s32 unk2f20;
    s32 unk2f24;
    u8 unk2f28[0x20];
    s8 unk2f48;
};

class Battle27AE10Object2;

void* func_0027AE10(Battle27AE10Object2* self);

extern u8 D_15FAF0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B54D0(Battle2B54D0Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_15FAF0;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;
    self->unk2ef0 = 0;
    self->unk2f10 = 0;
    self->unk2f18 = -1;
    self->unk2f20 = 0;
    self->unk2f24 = 0;
    self->unk664 = 1.0f;
    self->unk2f48 = 0;
    return self;
}

class Battle2B5570Object;
struct Battle2B5570Object2;

class Battle2B5570Object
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

    virtual void func_slot84(s32 value0);

    virtual void func_slot88();

    virtual void func_slot8C();

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

struct Battle2B5570Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002B5570(BattleClass15FAF0* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    Battle2B5570Object* target = (Battle2B5570Object*)self->unk2f0c;

    if (target != 0)
    {
        target->func_slot84(0);
        FieldVec4A vector = ((Battle2B5570Object*)(Battle2B5570Object*)self->unk2f0c)->unk570;
        vector.w = 128.0f;
        Battle2B5570Object* target2 = (Battle2B5570Object*)self->unk2f0c;
        target2->unk570 = vector;
        target2->func_slot8C();
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2B5570Object2* target3 = (Battle2B5570Object2*)self->unk2ec0;

        if (target3 != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target3->unk3a9 = 1;
                target3->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B5690);

struct Battle2B5C60Object;

struct Battle2B5C60Object2
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[212];
    float unk364;
    s32 unk368;
    u8 unk36c[0xF4];
    Battle2B5C60Object* unk460;
    float unk464;
    s8 unk468;
};

struct Battle2B5C60Object
{
    u8 unk00[0x22C];
    float unk22c;
};

void func_003B5E00(void* object);

extern u8 D_3E06D8[];

s32 func_004737E0(s32 value0, void* object1);

void func_002B5C60(Battle2B5C60Object2* self)
{
    if (self->unk364 == 0.0f)
    {
        self->unk468 = 1;
        func_003B5E00(self->unk290);
        self->unkeb = 0;
        self->unk460 = (Battle2B5C60Object*)func_004737E0(self->unk50, D_3E06D8);
        Battle2B5C60Object* target = self->unk460;

        if (target != 0)
        {
            self->unk464 = target->unk22c;
        }

        self->unk368 = 0;
    }

    self->unk364 += g_frame_ticks;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B5CF0);

/** @brief Destroy the object. */
BattleClass15FC10::~BattleClass15FC10()
{
}

struct Battle2B5FB0Object;
struct Battle2B5FB0Object2;

struct Battle2B5FB0Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[216];
    s32 unk368;
    u8 unk36c[0xF4];
    Battle2B5FB0Object2* unk460;
    float unk464;
    s8 unk468;
};

struct Battle2B5FB0Object2
{
    u8 unk00[0x22C];
    float unk22c;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_003B5E00(void* object);

extern u8 D_3E06D8[];

s32 func_004737E0(s32 value0, void* object1);

void func_002B5FB0(BattleClass15FAF0* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2B5FB0Object* target2 = (Battle2B5FB0Object*)self->unk2ec0;

        if (target2 != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target2->unk468 = 1;
                func_003B5E00(target2->unk290);
                target2->unkeb = 0;
                target2->unk460 = (Battle2B5FB0Object2*)func_004737E0(target2->unk50, D_3E06D8);
                Battle2B5FB0Object2* target = target2->unk460;

                if (target != 0)
                {
                    target2->unk464 = target->unk22c;
                }

                target2->unk368 = 0;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B60B0);

class BattleEffectBody;

void func_002AE3F0(BattleEffectBody* self);

extern u8 D_3E06F0[];

extern u8 D_3E0700[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E0710[];

void func_002B6460(BattleClass15FC70* self)
{
    func_002AE3F0(self);
    void* value50 = (void*)self->model;
    self->unk610 = (s32)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E06F0);
    self->unk600 = func_00473940(value50, D_3E0700);
    self->unk604 = func_00473940(value50, D_3E0710);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B64D0);

struct Battle2B6950Object;
struct Battle2B6950Object2;

struct Battle2B6950Object
{
    u8 unk00[0x1FB];
    s8 unk1fb;
};

struct Battle2B6950Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

float func_00270480(void* object0, s32 value1);

float func_00270810(void* object0, void* object1);

void func_002B6950(BattleClass15FAF0* self)
{
    self->unkcd1 = 0;
    Battle2B6950Object* target3 = (Battle2B6950Object*)self->unkbb8;

    if (target3 != 0)
    {
        target3->unk1fb = 1;
    }

    Battle2B6950Object* target = (Battle2B6950Object*)self->unkbb8;

    if (target != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, target, 0xC);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2B6950Object2* target2 = (Battle2B6950Object2*)self->unk2ec0;

        if (target2 != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target2->unk3a9 = 1;
                target2->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }

    func_00270480(self, 0);
    FieldVec4A vector = self->scale;
    vector.w = 1.0f;
    func_00270810(self, &vector);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B6A60);

struct Battle2B7470Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
};

extern u8 D_170160[];
extern u8 D_170184[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void* func_003B5F70(void* object, s16 value);

struct Battle2AEB40Object;

void* func_002AEB40(Battle2AEB40Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B7470(Battle2B7470Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_170160;
        self->unk2a8 = (s32)D_170184;

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70(self->unk290, 0);
            func_002AEB40((Battle2AEB40Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B7510);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B7820);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B7B60);

struct Battle2B7C80Object;

struct Battle2B7C80Object
{
    u8 unk00[0x470];
    u8 unk470[128];
    s32 unk4f0;
    u8 unk4f4[0x10];
    s8 unk504;
};

struct Battle2B7C80Object4
{
    s32 unk00;
    u8 unk04[0x4];
    u8 unk08;
    u8 unk09[0x7];
};

struct Battle2B7C80Object2
{
    u8 unk00[0x4];
    Battle2B7C80Object4 unk04[1];
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_003B5E00(void* object);

void func_002B7C80(BattleClass15FDD0* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2B7C80Object* target = (Battle2B7C80Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                Battle2B7C80Object2* target2 = (Battle2B7C80Object2*)target->unk470;
                target->unk504 = 1;
                s32 value4f0 = target->unk4f0;

                for (s32 i = 0; i < value4f0; i++)
                {
                    if (target2->unk04[i].unk08 != 0)
                    {
                        s32 value4 = target2->unk04[i].unk00;

                        if (value4 != 0)
                        {
                            func_003B5E00((void*)(value4 + 0xD0));
                        }

                        target2->unk04[i].unk08 = 0;
                    }
                }
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B7DA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B8150);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B8480);

class Battle2B8B90Object3;
struct Battle2B8B90Object2;

struct Battle2B8B90Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle2B8B90Object2* unk1c;
    s32 unk20;
    u8 unk24[0x48];
    Battle2B8B90Object3* unk6c[4];
    s32 unk7c[1];
};

class Battle2B8B90Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle2B8B90Object2
{
    s32 unk00[1];
};

extern u8 D_15FD40[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B8B90(Battle2B8B90Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15FD40;

        for (s32 i = 0; i < 4; i++)
        {
            if (self->unk6c[i] != 0)
            {
                resident_sound_stop((ResidentSound*)g_sound, self->unk7c[i], 0);
                self->unk6c[i]->func_slot10();
                self->unk6c[i] = 0;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 j = 0; j < self->unk20; j++)
                {
                    s32 state = self->unk1c->unk00[j];

                    if (state >= 0 && resident_sound_is_active((ResidentSound*)g_sound, state) != 0)
                    {
                        resident_sound_stop((ResidentSound*)g_sound, state, 0);
                        self->unk1c->unk00[j] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE60;
                lib_object_detach_owner(self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE50;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE40;
                    }
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2B8D30Object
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
    u8 unk26[0xE];
    s32 unk34;
    u8 unk38[0x4];
    s32 unk3c;
    u8 unk40[0x4];
    s32 unk44;
    u8 unk48[0x4];
    s32 unk4c;
    u8 unk50[0x4];
    s32 unk54;
    u8 unk58[0x4];
    s32 unk5c;
    u8 unk60[0x4];
    s32 unk64;
    u8 unk68[0x4];
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    u8 unk7c[0x14];
    s32 unk90;
    s8 unk94;
    s8 unk95;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15ED70[];
extern u8 D_15FD40[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B8D30(Battle2B8D30Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk25 = 0;
    self->unk00 = (s32)D_15FD40;
    self->unk34 = 0;
    self->unk3c = 0;
    self->unk44 = 0;
    self->unk4c = 0;
    self->unk54 = 0;
    self->unk5c = 0;
    self->unk64 = 0;
    self->unk6c = 0;
    self->unk70 = 0;
    self->unk74 = 0;
    self->unk78 = 0;
    self->unk90 = 0;
    self->unk94 = 0;
    self->unk95 = 0;
    return self;
}

struct Battle2B8DE0Object
{
    u8 unk00[0x364];
    float unk364;
    u8 unk368[0x4];
    u8 unk36c;
    u8 unk36d[0x132];
    s8 unk49f;
};

void func_002B8DE0(Battle2B8DE0Object* self)
{
    if (self->unk364 == 0.0f)
    {
        self->unk49f = 1;

        if (self->unk36c >= 2)
        {
            self->unk36c = 4;
        }
    }

    self->unk364 += g_frame_ticks;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B8E30);

struct Battle2B9900Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x220];
    u8 unk290[516];
    float unk494;
    float unk498;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

float func_004CC690(float value0);

struct Battle3B5AC0Object2;

s32 func_003B5AC0(Battle3B5AC0Object2* self, s32 value);

s32 func_002B9900(Battle2B9900Object* self, void* object, s32 value)
{
    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    FieldVec4A vector2 = self->unk60;
    self->unk494 = vector2.y;
    float result = func_004CC690(self->unk498);
    vector2.y += 10.0f * result;
    self->unk60 = vector2;
    func_003B5AC0((Battle3B5AC0Object2*)self->unk290, 1);
    return 1;
}

class Battle2B99A0Object;

struct Battle2B99A0Object2
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1DC];
    Battle2B99A0Object* unk488;
};

class Battle2B99A0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15FD70[];
extern u8 D_15FD94[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void* func_003B5F70(void* object, s16 value);

void* func_002AEB40(Battle2AEB40Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B99A0(Battle2B99A0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15FD70;
        self->unk2a8 = (s32)D_15FD94;
        Battle2B99A0Object* target = self->unk488;

        if (target != 0)
        {
            target->func_slot10();
            self->unk488 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70(self->unk290, 0);
            func_002AEB40((Battle2AEB40Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle2B9A60Object;

struct Battle2B9A60Object3
{
    u8 unk00[0x8];
};

class Battle2B9A60Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, s32 value1, s32 value2, float value3);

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

    virtual u8 func_slotC8();

    u8 unk04[0x1EC];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2B9A60Object3 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2B9A60Object* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

class Battle2B9A60Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0xC];
    Battle2B9A60Object2* unk28;
    s32 unk2c;
    s32 unk30;
    u8 unk34[0x58];
    float unk8c;
};

void func_002628E0(void* owner, void* target, s32 value);

s32 func_002777D0(BattlePlayerActor* self, s32 value);

struct BattleIndexedData;

s32 func_001F24C0(BattleIndexedData* self, s32 index);

void* func_003ACF40(void* self, void* object);

void* func_002B8D30(Battle2B8D30Object* self);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

s32 func_00243E00(void* object0, s32 value1, s32 value2);

u8 func_002AEF10(BattlePartSet* self);

float func_002A0720(void* object0, s32 value1);

void func_002B9A60(Battle2B9A60Object2* self)
{
    switch (self->unk570)
    {
        case 0:
            void* valueb4 = (void*)self->unkbb8;

            if (valueb4 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, valueb4, 3);
                self->unkbb8 = 0;
            }

            void* state = &self->unkda4[func_002777D0((BattlePlayerActor*)self, self->unkcdf)];
            self->unkbb8 = (s32)func_003ACF40(self, (void*)func_001F24C0((BattleIndexedData*)state, 0xB));
            Battle2B9A60Object* target = (Battle2B9A60Object*)operator new(0x98, 0);

            if (target != 0)
            {
                target = (Battle2B9A60Object*)func_002B8D30((Battle2B8D30Object*)target);
            }

            if (target != 0)
            {
                valueb4 = D_1B6468->unk18->unkb4;
                s32 result = func_00243E90(valueb4, target, 1, 2);

                if (result >= 0)
                {
                    target->unk8c = from_sixteenths(self->func_slotC8());
                    target->unk14 = 2;
                    target->unk18 = result;
                    s32 valueb88 = self->unkb88;
                    target->unk28 = self;
                    target->unk2c = valueb88;
                    target->unk30 = (s32)state;
                    target->func_slot1C();
                    self->unk2ec6 = 2;
                    self->unk2ec4 = result;
                    self->unk2ec8 = func_00243E00(valueb4, 2, result);
                }
                else
                {
                    if (target != 0)
                    {
                        target->func_slot10();
                        target = 0;
                    }

                    FlushCache(0);
                }
            }

            self->unk2ec0 = target;
            self->unkcd1 = 1;
            self->func_slot20(func_002777D0((BattlePlayerActor*)self, self->unkcdf) * 8 + 0xB8, 0, 0, 0.0f);
            self->unk570++;
            break;
        default:
            if (func_002AEF10((BattlePartSet*)self->unk1f0))
            {
                self->unkcd1 = 0;
                self->unk2ec0 = 0;
                func_002A0720(self, 0);
                void* valuebb8 = (void*)self->unkbb8;

                if (valuebb8 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                    self->unkbb8 = 0;
                }
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002B9CC0);

struct Battle2B9F00Object3
{
    u8 unk00[0x8];
};

class Battle2B9F00Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, s32 value1, s32 value2, float value3);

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

    virtual s32 func_slot6C(s32 value0);

    u8 unk04[0x1EC];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    void* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2B9F00Object3 unkda4[1];
};

struct Battle2B9F00Object2
{
    u8 unk00[0x10];
};

s32 func_002777D0(BattlePlayerActor* self, s32 value);

void func_002628E0(void* owner, void* target, s32 value);

s32 func_001F24C0(BattleIndexedData* self, s32 index);

void* func_003ACF40(void* self, void* object);

float func_002AEF40(BattlePartSet* self);

struct Battle2A23E0Object;

struct Battle2A23E0Object2;

void func_002A23E0(Battle2A23E0Object* self, Battle2A23E0Object2* object, float amount);

u8 func_00291010(BattleActor* self);

u8 func_00290FD0(const BattleObjectB84* object);

float func_002B9CC0(void* object0, s32 value1, void* object2);

u8 func_0028FDF0(BattleActor* self, void* object);

u8 func_003ACC50(void* object0, s32 value1, float value2);

u8 func_002AEF10(BattlePartSet* self);

float func_002A0720(void* object0, s32 value1);

void func_002B9F00(Battle2B9F00Object* self)
{
    Battle2B9F00Object2 data;
    float scale;
    u8 value570 = self->unk570;

    switch (value570)
    {
        case 0:
            self->unkcd1 = 1;
            self->func_slot20(func_002777D0((BattlePlayerActor*)self, self->unkcdf) * 8 + 0xB8, 0, 0, 0.0f);
            self->unk570++;
            void* valuebb8 = (void*)self->unkbb8;

            if (valuebb8 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                self->unkbb8 = 0;
            }

            self->unkbb8 = (s32)func_003ACF40(self, (void*)func_001F24C0((BattleIndexedData*)(&self->unkda4[func_002777D0((BattlePlayerActor*)self, self->unkcdf)]), 4));
            break;
        case 1:
            if (!(func_002AEF40((BattlePartSet*)self->unk1f0) < 40.0f))
            {
                func_002A23E0((Battle2A23E0Object*)self, (Battle2A23E0Object2*)self->unkb88, 0.2f);
                self->unk570++;
            }

            break;
        case 2:
            if (D_1B6468->unk68->unk01 >= 6)
            {
                self->unk570 = value570 + 1;
                return;
            }

            if (!(func_002AEF40((BattlePartSet*)self->unk1f0) < 55.0f))
            {
                self->unk570++;
                s32 state4 = self->func_slot6C(0x67);

                if (state4 < 0)
                {
                    state4 = -state4;
                }

                switch (state4)
                {
                    case 0:
                        scale = -100.0f;
                        break;
                    case 3:
                    case 2:
                    case 1:
                        scale = 0.0f;
                        break;
                    case 7:
                    case 6:
                    case 5:
                    case 4:
                        scale = 200.0f;
                        break;
                    default:
                        scale = 500.0f;
                        break;
                }

                bool state2 = 0;

                if (!(scale < 0.0f) && !func_00291010((BattleActor*)self->unkb88) && !func_00290FD0((const BattleObjectB84*)self->unkb88))
                {
                    func_002B9CC0(self, (s32)self->unkb88, &data);
                    state2 = 1;
                }

                if (state2 && scale != 0.0f)
                {
                    s32 state = func_0028FDF0((BattleActor*)self->unkb88, self) & 0xFF;
                    s32 state3 = 0;
                    BattleData_18_70* target = D_1B6468->unk18->unk70;

                    do
                    {
                        void* value78 = target->unk78;

                        if (value78 != 0 && value78 != self->unkb88 && state == (func_0028FDF0((BattleActor*)value78, self) & 0xFF) && !func_00291010((BattleActor*)value78) && !func_00290FD0((const BattleObjectB84*)value78) && func_003ACC50(&data, (s32)value78, scale) != 0)
                        {
                            func_002B9CC0(self, (s32)value78, 0);
                        }

                        state3++;
                        target = (BattleData_18_70*)((u8*)target + 4);
                    } while (state3 < 0xB);

                    return;
                }
            }

            break;
        default:
            if (func_002AEF10((BattlePartSet*)self->unk1f0))
            {
                self->unkcd1 = 0;
                func_002A0720(self, 0);
                void* valuebb82 = (void*)self->unkbb8;

                if (valuebb82 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                    self->unkbb8 = 0;
                }
            }

            break;
    }
}

u8 func_00278710(void* object0, s32 value1);

void func_002B9A60(Battle2B9A60Object2* self);

void func_002B7DA0(void* object0);

void func_002BDAC0(void* object0);

void func_002BB1B0(s32 value0);

void func_002B9F00(Battle2B9F00Object* self);

void func_002BEFF0(void* object0);

void func_002BE9F0(void* object0);

void func_002BA280(BattleClass15FDD0* self)
{
    if (self->unkcd0 == 0 || !func_00278710(self, 0))
    {
        switch (self->unkcdf)
        {
            case 0x60:
                func_002B9A60((Battle2B9A60Object2*)self);
                return;
            case 100:
            case 0x63:
            case 0x62:
            case 0x61:
                func_002B7DA0(self);
                return;
            case 0x65:
                func_002BDAC0(self);
                return;
            case 0x66:
                func_002BB1B0((s32)self);
                return;
            case 0x67:
                func_002B9F00((Battle2B9F00Object*)self);
                return;
            case 0x68:
                func_002BEFF0(self);
                return;
            case 0x69:
                func_002BE9F0(self);
                break;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BA350);

float func_003AD460(void* object0, void* object1);

s32 func_00277C90(void* object0, s32 value1, s32 value2);

void func_002BA580(BattleClass15FDD0* self)
{
    if (self->action_step == 0)
    {
        BattleActor* target = self->target;
        s32 value55e = target->unk55e;

        if (value55e != 5)
        {
            if (value55e == 0xC)
            {
                goto block_4;
            }

            goto block_11;
        }

    block_4:

        if (func_003AD460(target, self) <= 0.43633232f)
        {
            if (self->action == 0)
            {
                self->action = 3;
                func_00277C90(self, (s32)self->target, 3);

                if (self->unk6b4 < 60.0f)
                {
                    self->unk6b4 = 60.0f;
                    self->unk546_bits.bit1 = 0;
                }
            }
            else
            {
                self->action = 9;
                func_00277C90(self, (s32)self->target, 9);

                if (self->unk6b4 < 120.0f)
                {
                    self->unk6b4 = 120.0f;
                    self->unk546_bits.bit1 = 0;
                }
            }

            return;
        }

    block_11:
        self->action_step++;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BA6B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BA870);

void func_002BABD0(void* object0);

void func_0027A6A0(void* object0);

void func_002BAAA0(BattleClass15FDD0* self)
{
    if (self->unk544_bits.bit5 != 0)
    {
        if (self->unk2f2c != 0 && D_1B6468->unk68->unk01 >= 7)
        {
            func_002BABD0(self);
        }

        func_0027A6A0(self);
    }
}

void func_002BAB10(void* receiver)
{
    N57Owner2F24* object = (N57Owner2F24*)receiver;
    func_002A1390(receiver);
    object->unk2f24 = func_473390(object->unk50, D_3E07B8);
}

struct Battle2BAB50Object
{
    s32 unk00;
    u8 unk04[0x2EBC];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
    u8 unk2ef0[0x3C];
    s8 unk2f2c;
};

void* func_0027AE10(Battle27AE10Object2* self);

extern u8 D_15FDD0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002BAB50(Battle2BAB50Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_15FDD0;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;
    self->unk2f2c = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BABD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BADB0);

struct Battle2BAFF0Object;

struct Battle2BAFF0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[1048];
    s8 unk608;
};

void func_002AED00(BattlePartSet* object);

void func_002AEF70(BattlePartSet* object, float value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

struct Battle3C8350Object;

void func_003C8350(Battle3C8350Object* self, s8 value);

void func_002BAFF0(BattleClass15FDD0* self)
{
    func_002AED00(&self->part_set);
    func_002AEF70(&self->part_set, 200.0f);
    self->action_step = 6;
    self->unk2f10 = 0;
    self->unk2f20 = 0;
    Battle2BAFF0Object* target = (Battle2BAFF0Object*)self->unk2ec0;

    if (target != 0)
    {
        bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

        if (result != 0)
        {
            func_003C8350((Battle3C8350Object*)target, 0);
            func_002AED00((BattlePartSet*)target->unk1f0);
            func_002AEF70((BattlePartSet*)target->unk1f0, 200.0f);
            target->unk608 = 1;
        }

        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BB0B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BB1B0);

/** @brief Destroy the object. */
BattleClass15FEF0::~BattleClass15FEF0()
{
}

struct Battle2BCA50Object
{
    u8 unk00[0x5F6];
    s8 unk5f6;
};

void func_003C8350(Battle3C8350Object* self, s8 value);

void func_002BCA50(Battle2BCA50Object* self)
{
    func_003C8350((Battle3C8350Object*)self, 0);
    self->unk5f6 = 1;
}

struct Battle2BCA80Object
{
    u8 unk00[0x5F6];
    s8 unk5f6;
};

void func_003C8350(Battle3C8350Object* self, s8 value);

void func_002BCA80(Battle2BCA80Object* self)
{
    func_003C8350((Battle3C8350Object*)self, 0);
    self->unk5f6 = 1;
}

struct Battle2BCAB0Object
{
    u8 unk00[0x338];
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x30];
    s32 unk390;
    float unk394;
    u8 unk398[0x25E];
    s8 unk5f6;
    u8 unk5f7[0xD];
    s32 unk604;
};

void func_003C8350(Battle3C8350Object* self, s8 value);

float func_00298760(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

void func_002BCAB0(Battle2BCAB0Object* self, void* object, void* object2, void* object3)
{
    func_003C8350((Battle3C8350Object*)self, 0);
    self->unk604 = (s32)object3;
    self->unk5f6 = 1;
    func_00298760(self->unk338, object3, object2, self->unk358, self->unk35c, object, self->unk394 * self->unk390, 0, 0);
}

struct Battle2BCB50Object;
class Battle2BCB50Object2;

struct Battle2BCB50Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x7B];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xF8];
    u8 unk39d;
    u8 unk39e[0x262];
    Battle2BCB50Object* unk600;
    u8 unk604[0x4];
    u8 unk608;
};

struct Battle2BCB50Object
{
    Battle2BCB50Object2* unk00;
};

class Battle2BCB50Object2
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

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle2BCB50Object3Base
{
    u8 unk00[0x18];
};

class Battle2BCB50Object3 : public Battle2BCB50Object3Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

void func_003C83D0(void* object0);

s32 func_002AED30(BattlePartSet* object);

u8 func_002AEF10(BattlePartSet* self);

void func_003B5E00(void* object);

u8 func_003B5CC0(void* object0);

void func_002BCB50(Battle2BCB50Object4* self)
{
    FieldVec4A vector;

    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        if (self->unk39d == 0)
        {
            Battle2BCB50Object* target = self->unk600;

            if (target != 0)
            {
                Battle2BCB50Object2* target2 = target->unk00;

                if (target2->unk61 == 0)
                {
                    target2->func_slot60();
                }

                vector.x = target2->unk9c;
                vector.y = target2->unkac;
                vector.z = target2->unkbc;
                vector.w = 1.0f;
                self->unk60 = vector;
            }

            func_003C83D0(self);

            if (self->unk608 != 0)
            {
                if (func_002AED30((BattlePartSet*)self->unk1f0) == 0)
                {
                    if (func_002AEF10((BattlePartSet*)self->unk1f0))
                    {
                        goto block_10;
                    }
                }
                else
                {
                block_10:
                    self->unk39d = 1;
                    func_003B5E00(self->unk290);
                    self->unkeb = 0;
                }
            }
        }
        else if (!func_003B5CC0(self->unk290))
        {
            ((Battle2BCB50Object3*)self->unk290)->func_slot0C();
        }
    }
}

struct Battle2BCC80Object
{
    u8 unk00[0x39A];
    s8 unk39a;
    u8 unk39b[0x259];
    s8 unk5f4;
};

struct Battle3C8640Object;

u8 func_003C8640(Battle3C8640Object* self, void* object, s32 value);

s32 func_002BCC80(Battle2BCC80Object* self, void* object, s32 value)
{
    if (!(func_003C8640((Battle3C8640Object*)self, object, value) & 0xFF))
    {
        return 0;
    }

    self->unk39a = 1;
    self->unk5f4 = 0xF;
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BCCD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BCD40);

extern u8 D_3E0800[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E0810[];

extern u8 D_3E0820[];

void func_002BCEC0(BattleClass15FF60* self)
{
    void* value50 = (void*)self->model;
    self->unk460 = (void*)func_00473940(value50, D_3E0800);
    self->unk468 = (void*)func_00473940(value50, D_3E0810);
    self->unk46c = (void*)func_00473940(value50, D_3E0820);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BCF30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BD0D0);

struct Battle2BD890Object2
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1B8];
    s32 unk464;
};

struct Battle2BD890ObjectBase
{
    u8 unk00[0x18];
};

class Battle2BD890Object : public Battle2BD890ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

extern u8 D_15FF60[];
extern u8 D_15FF84[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void* func_003B5F70(void* object, s16 value);

void* func_002AEB40(Battle2AEB40Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002BD890(Battle2BD890Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15FF60;
        self->unk2a8 = (s32)D_15FF84;
        s32 value464 = self->unk464;

        if (value464 != 0)
        {
            ((Battle2BD890Object*)(value464 + 0x820))->func_slot0C();
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70(self->unk290, 0);
            func_002AEB40((Battle2AEB40Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2BD950Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
    u8 unk36d[0xF7];
    s32 unk464;
    u8 unk468[0x8];
    s8 unk470;
};

void* func_003B3430(void* object);

extern u8 D_15FF60[];

extern u8 D_15FF84[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002BD950(Battle2BD950Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_15FF60;
    self->unk2a8 = (s32)D_15FF84;
    self->unk36c = 0;
    self->unk464 = 0;
    self->unk470 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BD9A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BDAC0);

struct Battle2BDE00Object
{
    u8 unk00[0x364];
    float unk364;
};

float func_002BDF60(void* object0);

void func_002BDE00(Battle2BDE00Object* self)
{
    if (self->unk364 == 0.0f)
    {
        func_002BDF60(self);
    }

    self->unk364 += g_frame_ticks;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BDE50);

struct Battle2BDEA0Object
{
    u8 unk00[0x338];
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x30];
    s32 unk390;
    float unk394;
};

float func_00298760(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

void func_002BE290(void* object0, void* object1, void* object2);

void func_002BDEA0(Battle2BDEA0Object* self, void* object, void* object2, void* object3)
{
    func_00298760(self->unk338, object3, object2, self->unk358, self->unk35c, object, self->unk394 * self->unk390, 0, 0);
    func_002BE290(self, object, object3);
}

void func_002BDF20(BattleClass15FFD0* self)
{
    self->unk46c = (void*)func_473390((u32)self->model, D_3E0878);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BDF60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BE170);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BE290);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BE3D0);

class Battle2BE7E0Object;

struct Battle2BE7E0Object2
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1C4];
    Battle2BE7E0Object* unk470[1];
};

class Battle2BE7E0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15FFD0[];
extern u8 D_15FFF4[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void* func_003B5F70(void* object, s16 value);

void* func_002AEB40(Battle2AEB40Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002BE7E0(Battle2BE7E0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15FFD0;
        self->unk2a8 = (s32)D_15FFF4;

        for (s32 i = 0; i < 3; i++)
        {
            Battle2BE7E0Object* target = self->unk470[i];

            if (target != 0)
            {
                target->func_slot10();
                self->unk470[i] = 0;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70(self->unk290, 0);
            func_002AEB40((Battle2AEB40Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2BE8D0Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xA4];
    float unk350;
    u8 unk354[0x19];
    s8 unk36d;
    u8 unk36e[0x102];
    s32 unk470;
    s32 unk474;
    s32 unk478;
    u8 unk47c[0x34];
    s8 unk4b0;
};

void* func_003B3430(void* object);

extern u8 D_15FFD0[];

extern u8 D_15FFF4[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002BE8D0(Battle2BE8D0Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_15FFD0;
    self->unk2a8 = (s32)D_15FFF4;
    self->unk36d = 0;
    self->unk4b0 = 0;
    self->unk470 = 0;
    self->unk474 = 0;
    self->unk478 = 0;
    self->unk350 = 20.0f;
    return self;
}

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

float func_002BDF60(void* object0);

void func_002BE930(BattleClass15FDD0* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        void* value2ec0 = (void*)(s32)self->unk2ec0;

        if (value2ec0 != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                func_002BDF60(value2ec0);
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BE9F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BEFF0);

struct Battle2BF390Object
{
    u8 unk00[0x600];
    FieldVec4A unk600;
    s32 unk610;
};

struct Battle2BF390Object2
{
    FieldVec4A unk00;
};

void func_003C7E70(void* object0, void* object1, void* object2, void* object3);

void func_002BF390(Battle2BF390Object* self, void* object, Battle2BF390Object2* object2, void* object3)
{
    func_003C7E70(self, object, object2, object3);
    self->unk600 = object2->unk00;
    self->unk610 = (s32)object3;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002AF470", func_002BF3E0);
