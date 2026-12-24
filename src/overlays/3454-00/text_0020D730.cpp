#include "include_asm.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/text_0020D730.h"
#include "overlays/boot/tracks.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/vector_curve.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "main/object.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/clip_region.h"
#include "main/release_queue.h"
#include "main/resident_data.h"

typedef struct N66Vector4Source { float x; float y; float z; float w; } N66Vector4Source;

void lib_vector_segment_interpolate(void* object);

float lib_float_segment_interpolate(void* object, float key);

void func_00217720(void* object);

void func_00218270(void* object);

void func_00217280(void* object);

struct Battle217D70Object;

void func_00217D70(Battle217D70Object* self);

void func_4CE4C0(float* output, const float* input);

extern u8 g_default_bounding_sphere[];
extern u8 D_177BE0[];
extern u8 D_174440[];
extern u8 D_1730F0[];
extern u8 D_15D2D0[];
extern u8 D_15D2C0[];
extern u8 D_15D2B0[];
extern u8 D_15D300[];

void func_00218990(void);

void func_00219390(void);

class Battle219400Object;

void* func_00219400(Battle219400Object* value);

void func_00216AB0(void* object);

void func_00216B10(void* object);

void func_00216B70(void* object);

typedef struct WrapperPointerSlots
{
    u8 pad00[0x10];
    void* field10;
    u8 pad14[8];
    void* field1C;
} WrapperPointerSlots;

typedef struct N59Receiver0_0020D730
{
    u32 unk00;
    u8 pad04[0xC];
    void* vtable;
} N59Receiver0_0020D730;

typedef struct ConstantByteSetterOwnertext_0020D730
{
    u8 unk00[0x60];
    u8 unk60;
} ConstantByteSetterOwnertext_0020D730;

typedef struct HalfwordGetterOwnertext_0020D730
{
    u8 unk00[0x18];
    s16 unk18;
    s16 unk1a;
    u8 unk1c[0x4];
    s16 unk20;
    s16 unk22;
    u8 unk24[0x4];
    s16 unk28;
    s16 unk2a;
    u8 unk2c[0xC];
    s16 unk38;
    s16 unk3a;
    u8 unk3c[0xC];
    s16 unk48;
    s16 unk4a;
} HalfwordGetterOwnertext_0020D730;

typedef struct WordGetterOwnertext_0020D730
{
    u8 unk00[0x4];
    u32 unk04;
    u8 unk08[0x8];
    u32 unk10;
    u8 unk14[0x4];
    u32 unk18;
    u8 unk1c[0x4];
    u32 unk20;
    u8 unk24[0xC];
    u32 unk30;
    u8 unk34[0xC];
    u32 unk40;
} WordGetterOwnertext_0020D730;

typedef struct ClearForwardWordOwnertext_0020D730
{
    u8 unk00[0x48];
    u32 unk48;
    u32 unk4c;
} ClearForwardWordOwnertext_0020D730;

/** Four consecutive words cleared by the small reset helpers. */
typedef struct FourWordClearOwnertext_0020D730
{
    u32 words[4];
} FourWordClearOwnertext_0020D730;

typedef struct FlagQuadwordOwnertext_0020D730 { u8 unk00[0x20]; unsigned __int128 slots[3]; u8 ready; } FlagQuadwordOwnertext_0020D730;

typedef struct FlagFloatQuadOwnertext_0020D730
{
    u8 unk00[0x30];
    float values[4];
    u8 unk40[0x10];
    u8 flag50;
} FlagFloatQuadOwnertext_0020D730;

typedef struct FlagFloatTripleOwnertext_0020D730 { u8 pad00[0x40]; float values[3]; u8 pad4C[4]; u8 flag50; } FlagFloatTripleOwnertext_0020D730;

typedef struct PackedModePair
{
    u8 lowMode : 4;
    u8 highMode : 4;
    u8 hasModeFour : 1;
    u8 unk01_1_7 : 7;
} PackedModePair;

typedef struct PackedModesOwner
{
    u8 unk00[0x22];
    PackedModePair at22;
    u8 unk24[0x6];
    PackedModePair at2a;
    u8 unk2c[0x6];
    PackedModePair at32;
    u8 unk34[0xE];
    PackedModePair at42;
    u8 unk44[0xE];
    PackedModePair at52;
} PackedModesOwner;

typedef struct FloatKeyScanEntry_text_0020D730_08
{
    float key00;
    u8 unk04[0x4];
} FloatKeyScanEntry_text_0020D730_08;

typedef struct FloatDiffEntry_text_0020D730_08
{
    u32 unk00;
    float value;
} FloatDiffEntry_text_0020D730_08;

typedef struct FloatDiffEntry_text_0020D730_10
{
    u32 unk00;
    float value;
    u8 unk08[8];
} FloatDiffEntry_text_0020D730_10;

typedef struct FloatKeyScanOwner_text_0020D730_08
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_08* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_0020D730_08;

typedef struct FloatKeyScanEntry_text_0020D730_10
{
    float key00;
    u8 unk04[0x8];
    float key0c;
} FloatKeyScanEntry_text_0020D730_10;

typedef struct FloatKeyScanOwner_text_0020D730_10
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_10* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_0020D730_10;

typedef struct FloatKeyScanEntry_text_0020D730_20
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x10];
} FloatKeyScanEntry_text_0020D730_20;

typedef struct FloatKeyScanOwner_text_0020D730_20
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_20* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_0020D730_20;

typedef struct FloatKeyScanEntry_text_0020D730_30
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x20];
} FloatKeyScanEntry_text_0020D730_30;

typedef struct FloatKeyScanOwner_text_0020D730_30
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_30* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_0020D730_30;

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0020D730);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0020DE80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0020EB20);

struct Battle20EF00Object
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

float func_002705C0(void* object0, void* object1, s32 value2);

void func_0020EF00(void* self, Battle20EF00Object* object, float amount)
{
    FieldVec4A vector = object->unk20;
    vector.x = amount;
    vector.y = amount;
    vector.z = amount;
    func_002705C0(object, &vector, 0);
}

struct Battle20EF40Object
{
    u8 unk00[0x130];
    s32 unk130[11];
    void* unk15c;
    u8 unk160[0x4C];
    s32 unk1ac;
    u8 unk1b0[0x38];
    u8 unk1e8;
};

void func_0020EF00(void* self, Battle20EF00Object* object, float amount);

void func_0020EF40(Battle20EF40Object* self)
{
    if (self->unk1e8 != 0)
    {
        func_0020EF00(self, (Battle20EF00Object*)self->unk15c, 1.0f);
        return;
    }

    for (s32 i = 0; i < self->unk1ac; i++)
    {
        func_0020EF00(self, (Battle20EF00Object*)self->unk130[i], 1.0f);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0020EFD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0020F850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0020F990);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_00210530);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_00210BA0);

struct Battle210CF0Object;

struct Battle210CF0Object2
{
    u8 unk00[0x164];
    Battle210CF0Object* unk164;
    u8 unk168[0x4];
    s32 unk16c[11];
    s32 unk198;
    s32 unk19c;
    s32 unk1a0;
    s32 unk1a4;
    s32 unk1a8;
    u8 unk1ac[0x1C];
    float unk1c8;
    float unk1cc;
    s32 unk1d0;
    u8 unk1d4[0xC];
    u8 unk1e0;
    s8 unk1e1;
    u8 unk1e2[0x3];
    s8 unk1e5;
    u8 unk1e6[0x1];
    s8 unk1e7;
    s8 unk1e8;
};

struct Battle210CF0Object
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
    s8 unk3d;
};

void func_00210530(void* object0);

void func_00210CF0(Battle210CF0Object2* self, s8 value, s32 value2, s32 value3, s8 value4, float amount)
{
    self->unk1e0 = 0xFF;
    self->unk1e1 = value;
    s32 state = 0;
    self->unk1a0 = value2;
    self->unk1e5 = value4;
    self->unk1cc = amount;
    self->unk1d0 = 0;
    self->unk1e7 = 0;

    if (value2 & 0x10)
    {
        self->unk1e8 = 1;
    }
    else
    {
        self->unk1e8 = 0;
    }

    if (value3 != 0)
    {
        self->unk19c = value3;
        s32 value19c = self->unk19c;

        if ((value19c & 5) == 5)
        {
            if (value19c & 2)
            {
                self->unk1e7 = 1;
            }
            else
            {
                self->unk1a4 = 0;
                state++;
            }
        }

        if ((value19c & 9) == 9)
        {
            state++;
            self->unk1a4 = 1;
        }

        if ((value19c & 6) == 6)
        {
            if (value19c & 1)
            {
                self->unk1e7 = 1;
            }
            else
            {
                state++;
                self->unk1a4 = 2;
            }
        }

        if ((value19c & 10) == 10)
        {
            state++;
            self->unk1a4 = 3;
        }

        if ((value19c & 7) == 7)
        {
            state++;
            self->unk1a4 = 4;
        }

        if ((value19c & 0xB) == 0xB)
        {
            state++;
            self->unk1a4 = 5;
        }
    }
    else
    {
        if ((value2 & 0xB) == 0xB)
        {
            state++;
            self->unk1a4 = 5;
            self->unk19c = 0xB;
        }

        if ((value2 & 7) == 7)
        {
            state++;
            self->unk1a4 = 4;
            self->unk19c = 7;
        }

        if ((value2 & 10) == 10)
        {
            state++;
            self->unk1a4 = 3;
            self->unk19c = 10;
        }

        if ((value2 & 6) == 6)
        {
            if (value2 & 1)
            {
                self->unk1e7 = 1;
            }
            else
            {
                self->unk1a4 = 2;
                state++;
                self->unk19c = 6;
            }
        }

        if ((value2 & 9) == 9)
        {
            state++;
            self->unk1a4 = 1;
            self->unk19c = 9;
        }

        if ((value2 & 5) == 5)
        {
            if (value2 & 2)
            {
                self->unk1e7 = 1;
            }
            else
            {
                self->unk1a4 = 0;
                self->unk19c = 5;
                state++;
            }
        }
    }

    self->unk1a8 = state;
    self->unk1c8 = -240.0f;
    Battle210CF0Object* target = self->unk164;

    if (target != 0)
    {
        target->unk18 = -300.0f + self->unk1c8;
        target->unk1c = 68.0f;
        target->unk3c = 1;
        target->unk3d = 1;
    }

    self->unk198 = 0;

    for (s32 i = 0; i < 0xB; i++)
    {
        self->unk16c[i] = 0;
    }

    D_1B6468->unk2c_bits.bit4 = 0;
    func_00210530(self);
}

class Battle210FC0Object;
class Battle210FC0Object2;

class Battle210FC0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle210FC0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

void operator delete(void* object);

BattleClass15C7E0::~BattleClass15C7E0()
{
    if (unk160 != 0)
    {
        unk160->destroy();
        unk160 = 0;
    }

    if (unk164 != 0)
    {
        unk164->destroy();
        unk164 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_00211090);

void func_002115A0(void* object)
{
}

void func_002115B0(void* object)
{
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Copy the position. */
void LibPositionTransform::copy_translation(const LibVector4* value)
{
    copy_vector(&translation, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Copy the position. */
void LibPositionTransform::set_translation_vector(const LibVector4* value)
{
    copy_vector(&translation, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Store the position components and set the homogeneous component to one. */
void LibPositionTransform::set_translation(float x, float y, float z)
{
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
}
#pragma pop

extern u8 D_15BE40[];

extern u8 D_15BE50[];

extern u8 D_15BE60[];

extern u8 D_15BCB0[];

struct FieldVtableB5D80
{
    const void* vtable;
};

void* func_00211600(void* receiver, s16 value)
{
    FieldVtableB5D80* object = (FieldVtableB5D80*)receiver;

    if (receiver != 0)
    {
        object->vtable = D_15BCB0;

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

s32 func_00211690(void* object)
{
    return 3;
}

void func_002116A0(void* object)
{
}

void func_002116B0(void* object, const unsigned __int128* value)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)object;
    receiver->ready = 1;
    receiver->slots[0] = *value;
}

struct Battle2116D0Object
{
    u8 unk00[0x20];
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    u8 unk30[0x20];
    s8 unk50;
};

void func_002116D0(Battle2116D0Object* self, float amount, float amount2, float amount3)
{
    self->unk50 = 1;
    self->unk20 = amount;
    self->unk24 = amount2;
    self->unk28 = amount3;
    self->unk2c = 1.0f;
}

void func_002116F0(void* object, float x, float y, float z, float w)
{
    FlagFloatQuadOwnertext_0020D730* receiver = (FlagFloatQuadOwnertext_0020D730*)object;
    receiver->flag50 = 1;
    receiver->values[0] = x;
    receiver->values[1] = y;
    receiver->values[2] = z;
    receiver->values[3] = w;
}

void func_00211710(void* object, const unsigned __int128* value)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)object;
    receiver->ready = 1;
    receiver->slots[1] = *value;
}

void func_00211730(void* object, const unsigned __int128* value)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)object;
    receiver->ready = 1;
    receiver->slots[1] = *value;
}

void func_00211750(void* object, const float* input)
{
    FlagFloatQuadOwnertext_0020D730* receiver = (FlagFloatQuadOwnertext_0020D730*)object;
    receiver->flag50 = 1;
    func_4CE4C0(receiver->values, input);
}

void func_00211780(void* object, const float* input)
{
    FlagFloatQuadOwnertext_0020D730* receiver = (FlagFloatQuadOwnertext_0020D730*)object;
    receiver->flag50 = 1;
    func_4CE4C0(receiver->values, input);
}

void func_002117B0(u8* object, float x, float y, float z)
{
    N66Vector4Source value;
    object[0x50] = 1;
    value.x = x;
    value.y = y;
    value.z = z;
    value.w = 1.0f;
    func_4CE4C0((float*)(object + 0x30), &value.x);
}

void func_002117F0(void* object, const unsigned __int128* value)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)object;
    receiver->ready = 1;
    receiver->slots[2] = *value;
}

void func_00211810(void* object, const unsigned __int128* value)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)object;
    receiver->ready = 1;
    receiver->slots[2] = *value;
}

void func_00211830(void* object, float x, float y, float z)
{
    FlagFloatTripleOwnertext_0020D730* receiver = (FlagFloatTripleOwnertext_0020D730*)object;
    receiver->flag50 = 1;
    receiver->values[0] = x;
    receiver->values[1] = y;
    receiver->values[2] = z;
}

struct Battle211850Object
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
};

extern u8 D_15BD30[];
extern u8 D_178A90[];
extern u8 D_15BCE0[];
extern u8 D_15BCB0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00211850(Battle211850Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BD30;

        if (self != 0)
        {
            self->unk00 = (s32)D_178A90;
            s32 value8c = self->unk8c;
            s32 state = ~value8c;
            s32 state2 = g_active_layer_mask;
            self->unk8c = value8c & state;
            g_active_layer_mask &= state;

            if (state2 != g_active_layer_mask)
            {
                g_layer_mask_changed = 1;
            }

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
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void func_00211940(void* object)
{
    ConstantByteSetterOwnertext_0020D730* receiver = (ConstantByteSetterOwnertext_0020D730*)object;
    receiver->unk60 = 0;
}

void func_00211950(void* object)
{
}

s32 func_00211960(void* object)
{
    return 0;
}

s32 func_00211970(float value)
{
    s32 result = 1;

    if (!(value < 0.0f))
    {
        result = 0;
    }

    return result;
}

const void* func_00211990(void)
{
    return g_default_bounding_sphere;
}

void func_002119A0(void* object)
{
}

s32 func_002119B0(void* object)
{
    return 0;
}

void func_002119C0(void* object)
{
}

void func_002119D0(void* object)
{
}

s32 func_002119E0(void* object)
{
    return 3;
}

extern u8 D_15BE90[];

struct FieldVtableB5CE0
{
    const void* vtable;
};

void* func_002119F0(void* receiver, s16 value)
{
    FieldVtableB5CE0* object = (FieldVtableB5CE0*)receiver;

    if (receiver != 0)
    {
        object->vtable = D_15BE90;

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

s32 func_00211A80(void* object)
{
    return 0;
}

/** @brief Destroy the shutdown sequence. */
FieldShutdownSequence::~FieldShutdownSequence()
{
}

struct Battle211B20Object
{
    s32 unk00;
};

extern u8 D_15BF00[];
extern u8 D_15BF40[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00211B20(Battle211B20Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BF00;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BF40;
            BattleData_18* target = D_1B6468->unk18;
            target->unk1e0--;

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

struct Battle211BD0Object
{
    s32 unk00;
};

extern u8 D_15BF20[];
extern u8 D_15BF40[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00211BD0(Battle211BD0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BF20;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BF40;
            BattleData_18* target = D_1B6468->unk18;
            target->unk1e0--;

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

void operator delete(void* object);

BattleClass15BF60::~BattleClass15BF60()
{
}

void operator delete(void* object);

BattleClass15BFF0::~BattleClass15BFF0()
{
}

void func_00211DE0(void* object)
{
    ConstantByteSetterOwnertext_0020D730* receiver = (ConstantByteSetterOwnertext_0020D730*)object;
    receiver->unk60 = 0;
}

/** Build a four-word stack value and return its address. */
void* func_00211DF0(void)
{
    s32 stack[4];
    stack[0] = 0;
    stack[3] = 0x7149F2CA;
    stack[1] = 0;
    s32* result = stack;
    stack[2] = 0;
    return result;
}

/** Store 0x9 at receiver offset 0x60. */
void func_00211E20(void* object)
{
    ConstantByteSetterOwnertext_0020D730* receiver = (ConstantByteSetterOwnertext_0020D730*)object;
    receiver->unk60 = 0x9;
}

void operator delete(void* object);

BattleClass15C1A0::~BattleClass15C1A0()
{
}

void operator delete(void* object);

BattleClass15C230::~BattleClass15C230()
{
}

void operator delete(void* object);

BattleClass15C2C0::~BattleClass15C2C0()
{
}

/** Store 0x9 at receiver offset 0x60. */
void func_00212010(void* object)
{
    ConstantByteSetterOwnertext_0020D730* receiver = (ConstantByteSetterOwnertext_0020D730*)object;
    receiver->unk60 = 0x9;
}

void operator delete(void* object);

BattleClass15C5A0::~BattleClass15C5A0()
{
}

void operator delete(void* object);

BattleClass15C630::~BattleClass15C630()
{
}

void operator delete(void* object);

BattleClass15C6C0::~BattleClass15C6C0()
{
}

void operator delete(void* object);

BattleClass15C750::~BattleClass15C750()
{
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_scalar_track_pool_init(BootTrackPool<BootPooledFloatTrack>* pool, s32 count)
{
    return pool->init(count);
}

struct Battle212580Object
{
    s32 unk00;
};

extern u8 D_177F70[];
extern u8 D_15CDA0[];
extern u8 D_15CD10[];

struct Battle2176B0Object;

void* func_002176B0(Battle2176B0Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00212580(Battle212580Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_177F70;

        if (self != 0)
        {
            self->unk00 = (s32)D_15CDA0;

            if (self != 0)
            {
                self->unk00 = (s32)D_15CD10;
                func_002176B0((Battle2176B0Object*)self, 0);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", __ct__21FieldPooledFloatTrackFv);

struct Battle212660Object
{
    s32 unk00;
};

extern u8 D_15CDA0[];
extern u8 D_15CD10[];

void* func_002176B0(Battle2176B0Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00212660(Battle212660Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CDA0;

        if (self != 0)
        {
            self->unk00 = (s32)D_15CD10;
            func_002176B0((Battle2176B0Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00212730(BootTrackPool<BootPooledFloatTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_vector_track_pool_init(BootTrackPool<BootPooledVectorTrack>* pool, s32 count)
{
    return pool->init(count);
}

FieldPooledVectorTrack::~FieldPooledVectorTrack()
{
}

struct Battle212C30Object
{
    s32 unk00;
    u8 unk04[0x3C];
    u8 unk40[28];
    s32 unk5c;
};

class Battle218F10Object;

void* func_00218F10(Battle218F10Object* self);

extern u8 D_15CB60[];

extern u8 D_15CBF0[];

void func_002157E0(void* object0);

extern u8 D_1781E0[];

extern u8 D_15CC80[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00212C30(Battle212C30Object* self)
{
    func_00218F10((Battle218F10Object*)self);
    self->unk00 = (s32)D_15CB60;
    self->unk00 = (s32)D_15CBF0;
    func_002157E0(self->unk40);
    self->unk5c = (s32)D_1781E0;
    self->unk00 = (s32)D_15CC80;
    return self;
}

struct Battle212C90Object
{
    s32 unk00;
};

extern u8 D_15CBF0[];
extern u8 D_15CB60[];

void func_00217210(s32 value0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00212C90(Battle212C90Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CBF0;

        if (self != 0)
        {
            self->unk00 = (s32)D_15CB60;
            func_00217210((s32)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle212D00Object
{
    s32 unk00;
};

extern u8 D_15CB60[];

void func_00217210(s32 value0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00212D00(Battle212D00Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CB60;
        func_00217210((s32)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00212D60(BootTrackPool<BootPooledVectorTrack>* pool)
{
    pool->release();
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_00212F00);

struct Battle2131D0Object
{
    s32 unk00;
};

extern u8 D_177EE0[];
extern u8 D_15CAD0[];

struct Battle216D10Object;

void* func_00216D10(Battle216D10Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002131D0(Battle2131D0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_177EE0;

        if (self != 0)
        {
            self->unk00 = (s32)D_15CAD0;
            func_00216D10((Battle216D10Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", __ct__31FieldPooledSlerpQuaternionTrackFv);

struct Battle2132A0Object
{
    s32 unk00;
};

extern u8 D_15CAD0[];

void* func_00216D10(Battle216D10Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002132A0(Battle2132A0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CAD0;
        func_00216D10((Battle216D10Object*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_00213300);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_track_pool_init(BootTrackPool<BootPooledFloatCurveTrack>* pool, s32 count)
{
    return pool->init(count);
}

struct Battle213780Object
{
    s32 unk00;
};

extern u8 D_177C70[];
extern u8 D_15CA30[];

struct Battle218200Object;

void* func_00218200(Battle218200Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00213780(Battle213780Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_177C70;

        if (self != 0)
        {
            self->unk00 = (s32)D_15CA30;
            func_00218200((Battle218200Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Construct the keyframe object. */
FieldPooledHermiteTrack::FieldPooledHermiteTrack()
{
}

struct Battle213850Object
{
    s32 unk00;
};

extern u8 D_15CA30[];

void* func_00218200(Battle218200Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00213850(Battle213850Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CA30;
        func_00218200((Battle218200Object*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_002138B0(BootTrackPool<BootPooledFloatCurveTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_vector_track_pool_init(BootTrackPool<BootPooledVectorCurveTrack>* pool, s32 count)
{
    return pool->init(count);
}

FieldPooledHermiteVectorTrack::~FieldPooledHermiteVectorTrack()
{
}

struct Battle213DA0Object
{
    s32 unk00;
    u8 unk04[0x5C];
    u8 unk60[76];
    s32 unkac;
};

class Battle218920Object;

void* func_00218920(Battle218920Object* self);

extern u8 D_15C880[];

void* func_00216980(void* object0);

extern u8 D_15C870[];
extern u8 D_15C980[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00213DA0(Battle213DA0Object* self)
{
    func_00218920((Battle218920Object*)self);
    self->unk00 = (s32)D_15C880;
    func_00216980(self->unk60);
    self->unkac = (s32)D_15C870;
    self->unk00 = (s32)D_15C980;
    return self;
}

struct Battle213E00Object
{
    s32 unk00;
};

extern u8 D_15C880[];

struct Battle217D00Object;

void* func_00217D00(Battle217D00Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00213E00(Battle213E00Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15C880;
        func_00217D00((Battle217D00Object*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00213E60(BootTrackPool<BootPooledVectorCurveTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 func_00214000(BootTrackPool<BootPooledFloatQuaternionTrack>* pool, s32 count)
{
    return pool->init(count);
}

struct Battle2142C0Object
{
    s32 unk00;
};

extern u8 D_177BE0[];

struct Battle2179E0Object;

void* func_002179E0(Battle2179E0Object* self, s16 value);

void operator delete(void* object);

void* func_002142C0(Battle2142C0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_177BE0;
        func_002179E0((Battle2179E0Object*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void* func_00214320(void* object)
{
    func_00218990();
    *(void**)object = D_177BE0;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00214360(BootTrackPool<BootPooledFloatQuaternionTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 func_002144F0(BootTrackPool<BootPooledQuaternionCurveTrack>* pool, s32 count)
{
    return pool->init(count);
}

FieldPooledQuaternionCurveTrack::~FieldPooledQuaternionCurveTrack()
{
}

void* func_00214820(void* object)
{
    func_00219390();
    *(void**)object = D_174440;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00214860(BootTrackPool<BootPooledQuaternionCurveTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_packed_track_pool_init(BootTrackPool<BootPooledQuaternionTrack>* pool, s32 count)
{
    return pool->init(count);
}

FieldPooledPackedQuaternionTrack::~FieldPooledPackedQuaternionTrack()
{
}

void* func_00214D40(void* object)
{
    func_00219400((Battle219400Object*)object);
    *(void**)object = D_1730F0;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00214D80(BootTrackPool<BootPooledQuaternionTrack>* pool)
{
    pool->release();
}

void func_00214F20(void* object)
{
    lib_vector_segment_interpolate(object);
}

void func_00214F40(void* object)
{
}

void func_00214F50(void* object)
{
    if (object != 0)
    {
        ((FieldUnaryCallback*)object)->callback(1);
    }
}

s32 func_00214FD0(void* object)
{
    return 0;
}

s32 func_00214FE0(void* object)
{
    return 0;
}

s32 func_00214FF0(void* object)
{
    return 0;
}

s32 func_00215000(void* object)
{
    return 0;
}

void func_00215010(void* object)
{
}

void func_00215020(void* object)
{
}

/** @brief Return a pooled track to its pool, or delete an ordinary track. */
void LibPooledVectorCurveTrack::release()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

void func_002181B0(void* object0);

extern s32 D_1B6674;

class BootPooledVectorCurveTrack;

void func_002185C0(BootTrackPool<BootPooledVectorCurveTrack>* pool, BootPooledVectorCurveTrack* track);

void func_00215090(void* self)
{
    func_002181B0(self);
    func_002185C0((BootTrackPool<BootPooledVectorCurveTrack>*)D_1B6674, (BootPooledVectorCurveTrack*)self);
}

float func_002150C0(void* object, float key)
{
    return lib_float_segment_interpolate(object, key);
}

/** @brief Return a pooled track to its pool, or delete an ordinary track. */
void LibPooledVectorTrack::release()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

void func_00217660(void* object0);

extern s32 D_1B6668;

class BootPooledVectorTrack;

void func_00218570(BootTrackPool<BootPooledVectorTrack>* pool, BootPooledVectorTrack* track);

void func_00215140(void* self)
{
    func_00217660(self);
    func_00218570((BootTrackPool<BootPooledVectorTrack>*)D_1B6668, (BootPooledVectorTrack*)self);
}

struct ResetVector90_0020D730 { u8 pad[0x90]; FieldVec4B value; };

void func_00215170(void* object)
{
    ((ResetVector90_0020D730*)object)->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_00217280(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_002151B0);

/**
 * @brief Subtract the first three components.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return Difference, keeping the left vector's fourth component.
 */
static inline FieldVec4A sequence_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Write the difference between the last and first key values.
 * @param output Receives the difference.
 */
void LibVectorTrack::get_end_delta(void* output) const
{
    if (key_array != 0)
    {
        *static_cast<FieldVec4B*>(output) = sequence_difference(static_cast<const LibVectorTrackKey*>(key_array)[state.key_count - 1].value,
                                                                 static_cast<const LibVectorTrackKey*>(key_array)[0].value);
    }
}
#pragma pop

void func_00215710(const void* object, FieldVec4B* output)
{
    *output = *(const FieldVec4A*)((const u8*)object + 0xA0);
}

void func_00215730(void* object)
{
    ClearForwardWordOwnertext_0020D730* state = (ClearForwardWordOwnertext_0020D730*)object;
    state->unk48 = 0;
    func_00217720(object);
}

void func_00215750(const void* object, float* output)
{
    const FloatKeyScanOwner_text_0020D730_08* receiver = (const FloatKeyScanOwner_text_0020D730_08*)object;
    FloatDiffEntry_text_0020D730_08* entries = (FloatDiffEntry_text_0020D730_08*)receiver->entries;

    if (entries != 0)
    {
        *output = entries[receiver->count18 - 1].value - entries[0].value;
    }
}

void func_00215780(const void* object, float* value)
{
    *value = *(const float*)((const u8*)object + 0x4C);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_00215790);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_002157E0);

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldVectorHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

void* func_002158B0(void* receiver)
{
    N59Receiver0_0020D730* object = (N59Receiver0_0020D730*)receiver;
    func_00216B30(receiver);
    object->vtable = D_15D300;
    object->unk00 = 0;
    return receiver;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param key Sort key, stored in the value's w.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorKeyTrack::on_append_key(const FieldVec4A* value, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorTrackKey*>(key_array)[state.key_count].value = *value;
    static_cast<LibVectorTrackKey*>(key_array)[state.key_count].value.w = key;
    state.span = key - static_cast<LibVectorTrackKey*>(key_array)[0].value.w;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key, stored in the value's w.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorKeyTrack::on_replace_key(s32 index, float key, const FieldVec4A* value)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorTrackKey*>(key_array)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key, or null.
 * @param value Receives the value, or null.
 * @param first Unused; these keys have no tangents.
 * @param second Unused; these keys have no tangents.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibVectorKeyTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const LibVectorTrackKey*>(key_array)[index].value.w;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = static_cast<const LibVectorTrackKey*>(key_array)[index].value;
    }

    return 1;
}
#pragma pop

struct ResetVectorB0_0020D730 { u8 pad[0xB0]; FieldVec4B value; };

void func_00215AA0(void* object)
{
    ((ResetVectorB0_0020D730*)object)->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_00217D70((Battle217D70Object*)object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_00215AE0);

/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::append_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value.w = key;
    state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    state.key_count++;
    return 1;
}

/**
 * @brief Return a vector, or a zeroed fallback when it is missing.
 * @param vector Optional vector.
 * @param zero Storage for the zero vector.
 * @return The vector, or zero after clearing it.
 */
static inline const FieldVec4A* track_vector(const FieldVec4A* vector, FieldVec4A* zero)
{
    if (!vector)
    {
        zero->x = 0.0f;
        zero->y = 0.0f;
        zero->z = 0.0f;
        zero->w = 0.0f;
        return zero;
    }

    return vector;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Append a keyframe, using zero vectors for missing auxiliary vectors.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key the keyframe sits at.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    return append_curve_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
#pragma pop

/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::replace_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    return 1;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Replace an indexed keyframe, using zero vectors for missing auxiliary vectors.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    return replace_curve_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Insert a keyframe, using zero vectors for missing auxiliary vectors.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorCurveTrack::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    return insert_curve_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Store a single keyframe, using zero vectors for missing auxiliary vectors.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key the keyframe sits at.
 */
void LibVectorCurveTrack::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    set_single_curve_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
#pragma pop

/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the first auxiliary vector.
 * @param second Receives the second auxiliary vector.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibVectorCurveTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value.w;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value;
    }

    if (first)
    {
        *static_cast<FieldVec4B*>(first) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].in_tangent;
    }

    if (second)
    {
        *static_cast<FieldVec4B*>(second) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].out_tangent;
    }

    return 1;
}

/** @brief Reset to a single zero keyframe at key zero. */
void LibVectorCurveTrack::reset_keys()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    set_single_key(&zero, &zero, &zero, 0.0f);
}

void func_002166C0(const void* object, FieldVec4B* output)
{
    *output = *(const FieldVec4A*)((const u8*)object + 0xC0);
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Return the difference between the endpoint vectors.
 * @param output Receives the difference.
 */
void LibVectorCurveTrack::get_end_delta(void* output) const
{
    if (key_array != 0)
    {
        *static_cast<FieldVec4B*>(output) = sequence_difference(static_cast<const LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value,
                                      static_cast<const LibVectorCurveTrackKey*>(key_array)[0].value);
    }
}
#pragma pop

void func_00216760(void* object)
{
    ClearForwardWordOwnertext_0020D730* state = (ClearForwardWordOwnertext_0020D730*)object;
    state->unk4c = 0;
    func_00218270(object);
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a keyframe, with zero for a missing tangent.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibFloatCurveTrack::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    return append_curve_key(static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace a keyframe, with zero for a missing tangent.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @return Nonzero when the keyframe was stored.
 */
bool LibFloatCurveTrack::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    return replace_curve_key(index, key, static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a keyframe, with zero for a missing tangent.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibFloatCurveTrack::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    return insert_curve_key(index, key, static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Store the single keyframe, with zero for a missing tangent.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @param key Sort key.
 */
void LibFloatCurveTrack::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    set_single_curve_key(static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
/** @brief Reset to a single zero keyframe at key zero. */
void LibFloatCurveTrack::reset_keys()
{
    float zero = 0.0f;
    set_single_key(&zero, &zero, &zero, 0.0f);
}
#pragma pop

void func_00216940(const void* object, float* value)
{
    *value = *(const float*)((const u8*)object + 0x50);
}

void func_00216950(const void* object, float* output)
{
    const FloatKeyScanOwner_text_0020D730_10* receiver = (const FloatKeyScanOwner_text_0020D730_10*)object;
    FloatDiffEntry_text_0020D730_10* entries = (FloatDiffEntry_text_0020D730_10*)receiver->entries;

    if (entries != 0)
    {
        *output = entries[receiver->count20 - 1].value - entries[0].value;
    }
}

extern u8 D_15D2F0[];

struct BattleMethodTable4CView
{
    u8 pad00[0x4C];
    const void* methods;
};

void* func_00216980(void* object)
{
    BattleMethodTable4CView* state = (BattleMethodTable4CView*)object;
    state->methods = D_15D2F0;
    return object;
}

/**
 * @brief Set the segment from the keys, values and tangents at its two ends.
 * @param from_key Key the segment starts at.
 * @param to_key Key the segment ends at.
 * @param from_value Value at the start key.
 * @param from_tangent Tangent at the start key.
 * @param to_value Value at the end key.
 * @param to_tangent Tangent at the end key.
 */
void FieldHermiteVectorSegment::set_segment(float from_key, float to_key, const FieldVec4A* from_value, const FieldVec4A* from_tangent,
                                            const FieldVec4A* to_value, const FieldVec4A* to_tangent)
{
    start_value = *from_value;
    start_key = from_key;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = to_key;
    end_tangent = *to_tangent;
    key_span = to_key - from_key;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}

extern u8 D_15D2E0[];

struct BattleMethodTable1CView
{
    u8 pad00[0x1C];
    const void* methods;
};

void* func_00216A00(void* object)
{
    BattleMethodTable1CView* state = (BattleMethodTable1CView*)object;
    state->methods = D_15D2E0;
    return object;
}

#pragma push
#pragma inline_depth(7)
/**
 * @brief Set the segment from the values, tangents and keys at its two ends.
 * @param from_value Value at the start key.
 * @param from_tangent Tangent at the start key.
 * @param to_value Value at the end key.
 * @param to_tangent Tangent at the end key.
 * @param from_key Key the segment starts at.
 * @param to_key Key the segment ends at.
 */
void BootFloatSegmentBase::set_endpoints(const float* from_value, const float* from_tangent, const float* to_value, const float* to_tangent, float from_key,
                                         float to_key)
{
    start_value = *from_value;
    start_key = from_key;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = to_key;
    end_tangent = *to_tangent;
    key_span = to_key - from_key;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}
#pragma pop

void* func_00216A70(void* object)
{
    ((WrapperPointerSlots*)object)->field1C = D_15D2D0;
    func_00216AB0(object);
    return object;
}

void func_00216AB0(void* object)
{
    u8* bytes = (u8*)object;
    *(u16*)(bytes + 0x10) = 0;
    *(u16*)(bytes + 0x12) = 0;
    *(u32*)(bytes + 0x14) = 0;
    *(u32*)(bytes + 0x18) = 0;
}

void* func_00216AD0(void* object)
{
    ((WrapperPointerSlots*)object)->field1C = D_15D2C0;
    func_00216B10(object);
    return object;
}

void func_00216B10(void* object)
{
    u8* bytes = (u8*)object;
    *(u16*)(bytes + 0x10) = 0;
    *(u16*)(bytes + 0x12) = 0;
    *(u32*)(bytes + 0x14) = 0;
    *(u32*)(bytes + 0x18) = 0;
}

void* func_00216B30(void* object)
{
    ((WrapperPointerSlots*)object)->field10 = D_15D2B0;
    func_00216B70(object);
    return object;
}

void func_00216B70(void* object)
{
    u8* bytes = (u8*)object;
    *(u16*)(bytes + 0x4) = 0;
    *(u16*)(bytes + 0x6) = 0;
    *(u32*)(bytes + 0x8) = 0;
    *(u32*)(bytes + 0xC) = 0;
}

struct Battle216B90Object
{
    s32 unk00;
};

extern u8 D_15D220[];

void func_00216C00(void* object0);

extern u8 D_15C920[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00216B90(Battle216B90Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D220;
        func_00216C00(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatKey*>(keys);
    }

    keys = 0;
}

struct Battle216C50Object
{
    s32 unk00;
};

extern u8 D_15D190[];

void func_00216CC0(void* object0);

extern u8 D_15C920[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00216C50(Battle216C50Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D190;
        func_00216CC0(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** 48-byte keyframe of FieldQuaternionCurveTrackBase: a key, a rotation and its control rotation. */
struct FieldQuaternionCurveKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldQuaternionCurveKey();

    float key;
    FieldVec4B value;
    FieldVec4B control;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldQuaternionCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    }

    keys = 0;
}

struct Battle216D10Object
{
    s32 unk00;
};

extern u8 D_15D100[];

void func_00216F80(void* object0);

extern u8 D_15C920[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00216D10(Battle216D10Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D100;
        func_00216F80(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Reset array storage, counts, packed controls, and cached indices.
 */
void LibFloatQuaternionTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

/** Set the low mode and record whether either mode equals four. */
void func_00216E10(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Set the high packed mode and record whether either mode equals four. */
void func_00216E70(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Return the word at receiver offset 0x30. */
u32 func_00216ED0(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk30;
}

/** Return the signed halfword at receiver offset 0x38. */
s16 func_00216EE0(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk38;
}

/** Return the signed halfword at receiver offset 0x3A. */
s16 func_00216EF0(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk3a;
}

void func_00216F00(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldSlerpQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/** Return the word at receiver offset 0x4. */
u32 func_00216F70(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibFloatQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float LibVectorTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorTrackKey* last_entry = key_array + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a key, starting from the cached search index.
 * @param key Key to place.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

FieldVectorTrackBase::~FieldVectorTrackBase()
{
    free_keys();
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/** @brief Reset the keys, counts, modes and cached indices. */
void LibVectorTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibVectorTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->value.w - key_array[0].value.w;
}

/** Set the low packed mode at 0x32 and record whether either mode equals four. */
void func_00217360(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at32.lowMode = mode;
    receiver->at32.hasModeFour = receiver->at32.lowMode == 4 || receiver->at32.highMode == 4;
}

/** Set the high packed mode at 0x32 and record whether either mode equals four. */
void func_002173C0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at32.highMode = mode;
    receiver->at32.hasModeFour = receiver->at32.lowMode == 4 || receiver->at32.highMode == 4;
}

/** Return the word at receiver offset 0x20. */
u32 func_00217420(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk20;
}

/** Return the signed halfword at receiver offset 0x28. */
s16 func_00217430(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk28;
}

/** Return the signed halfword at receiver offset 0x2A. */
s16 func_00217440(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk2a;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_00217450(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<FloatKeyScanOwner_text_0020D730_10*>(object);
    s16 count = receiver->count28;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

void func_002174A0(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/** Return the key span between the first and last entries. */
float func_002174C0(void* object)
{
    const FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_10*>(object);
    s32 count = receiver->count28;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_10* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_10* lastEntry = entries + --count;
    float first = entries[0].key0c;
    float last = lastEntry->key0c;
    return last - first;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].value.w)
        {
            LibVectorTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void LibVectorTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Wrap a key by the first-to-last key span.
 * @param key Key to wrap.
 * @return Key with the whole spans it is past the first key removed.
 */
float LibVectorTrackBase::wrap_key(float key) const
{
    LibVectorTrackKey* last = key_array + (state.key_count - 1);
    float first = key_array[0].value.w;
    float span = last->value.w - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}
#pragma pop

/** Return the word at receiver offset 0x4. */
u32 func_00217650(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibVectorTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

struct Battle2176B0Object
{
    s32 unk00;
};

extern u8 D_15CFE0[];

void func_00217990(void* object0);

extern u8 D_15C920[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002176B0(Battle2176B0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CFE0;
        func_00217990(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Reset the keys, counts, modes and cached indices. */
void LibQuaternionTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Allocate storage for a number of keyframes, dropping any keys the track owned.
 * @param count Keyframes to hold.
 */
void LibQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] key_array;
    key_array = new (0) LibQuaternionTrackKey[count];
    state.key_capacity = count;

    if (!key_array)
    {
        state.key_capacity = 0;
    }
}
#pragma pop

/** Set the low packed mode at 0x22 and record whether either mode equals four. */
void func_00217850(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.lowMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/** Set the high packed mode at 0x22 and record whether either mode equals four. */
void func_002178B0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.highMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/** Return the word at receiver offset 0x10. */
u32 func_00217910(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk10;
}

/** Return the signed halfword at receiver offset 0x18. */
s16 func_00217920(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk18;
}

/** Return the signed halfword at receiver offset 0x1A. */
s16 func_00217930(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk1a;
}

/**
 * @brief Return the floating-point value 0.
 * @param object Receiver or first argument; unused.
 * @return 0.0f.
 */
float func_00217940(void* object)
{
    return 0.0f;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the value.
 */
void LibFloatTrackBase::evaluate(float key, void* output)
{
    *static_cast<float*>(output) = sample(key);
}
#pragma pop

/** Return the word at receiver offset 0x4. */
u32 func_00217980(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibFloatTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

struct Battle2179E0Object
{
    s32 unk00;
};

extern u8 D_15CF50[];

void func_00217A50(void* object0);

extern u8 D_15C920[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002179E0(Battle2179E0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CF50;
        func_00217A50(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** 32-byte keyframe of FieldFloatQuaternionTrackBase: a key, two extra values and a rotation quaternion at offset 0x10. */
struct FieldFloatQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldFloatQuaternionKey();

    float key;
    float first;
    float second;
    FieldVec4B value;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    }

    keys = 0;
}

/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibVectorCurveTrackBase::update_cycle_count(float key)
{
    float first = static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorCurveTrackKey* last_entry = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorCurveTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

struct Battle217D00Object
{
    s32 unk00;
};

extern u8 D_15CEC0[];

void func_002181B0(void* object0);

extern u8 D_15C920[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00217D00(Battle217D00Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CEC0;
        func_002181B0(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle217D70ObjectBits52
{
    u8 bit0 : 4;
    u8 bit4 : 4;
};

struct Battle217D70ObjectBits53
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle217D70Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x38];
    s32 unk40;
    u8 unk44[0x4];
    s16 unk48;
    s16 unk4a;
    s16 unk4c;
    s16 unk4e;
    s16 unk50;
    union
    {
        u8 unk52;
        Battle217D70ObjectBits52 unk52_bits;
    };
    union
    {
        u8 unk53;
        Battle217D70ObjectBits53 unk53_bits;
    };
};

void func_00217D70(Battle217D70Object* self)
{
    self->unk04 = 0;
    self->unk52_bits.bit0 = 1;
    self->unk52_bits.bit4 = 1;
    self->unk4a = 0;
    self->unk48 = 0;
    self->unk4c = -1;
    self->unk40 = 0;
    self->unk4e = -1;
    self->unk50 = -1;
    self->unk53_bits.bit0 = 0;
    self->unk53_bits.bit1 = 0;
}

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibVectorCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
    state.span = last->value.w - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
}

/** Set the low packed mode at 0x52 and record whether either mode equals four. */
void func_00217E50(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.lowMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/** Set the high packed mode at 0x52 and record whether either mode equals four. */
void func_00217EB0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.highMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/** Return the word at receiver offset 0x40. */
u32 func_00217F10(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk40;
}

/** Return the signed halfword at receiver offset 0x48. */
s16 func_00217F20(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk48;
}

/** Return the signed halfword at receiver offset 0x4A. */
s16 func_00217F30(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk4a;
}

s32 func_00217F40(void* object)
{
    return 0;
}

s32 func_00217F50(void* object)
{
    return 0;
}

s32 func_00217F60(void* object)
{
    return 0;
}

void func_00217F70(void* object)
{
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_00217F80(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_30* receiver = static_cast<FloatKeyScanOwner_text_0020D730_30*>(object);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

void func_00217FD0(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Return the last-to-first key difference, or zero below two records.
 * @return Difference between the last and first scalar keys, or zero.
 */
float LibVectorCurveTrackBase::get_key_span() const
{
    s32 last_index;
    LibVectorCurveTrackKey* last_entry;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last_entry = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
    return last_entry->value.w - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
        {
            LibVectorCurveTrackKey* entry = static_cast<LibVectorCurveTrackKey*>(key_array) + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void LibVectorCurveTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibVectorCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibVectorCurveTrackKey* entries = static_cast<LibVectorCurveTrackKey*>(key_array);
    LibVectorCurveTrackKey* last = entries + last_index;
    float first = entries[0].value.w;
    float span = last->value.w - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/** Return the word at receiver offset 0x4. */
u32 func_002181A0(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibVectorCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<LibVectorCurveTrackKey*>(key_array);
    }

    key_array = 0;
}
#pragma pop

struct Battle218200Object
{
    s32 unk00;
};

extern u8 D_15CE30[];

void func_00218520(void* object0);

extern u8 D_15C920[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00218200(Battle218200Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CE30;
        func_00218520(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Reset array storage, counts, packed controls, and cached indices.
 */
void LibFloatCurveTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void LibFloatCurveTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] key_array;
    key_array = new (0) LibFloatCurveTrackKey[count];
    state.key_capacity = count;

    if (!key_array)
    {
        state.key_capacity = 0;
    }
}
#pragma pop

/** Set the low packed mode at 0x2A and record whether either mode equals four. */
void func_002183A0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at2a.lowMode = mode;
    receiver->at2a.hasModeFour = receiver->at2a.lowMode == 4 || receiver->at2a.highMode == 4;
}

/** Set the high packed mode at 0x2A and record whether either mode equals four. */
void func_00218400(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at2a.highMode = mode;
    receiver->at2a.hasModeFour = receiver->at2a.lowMode == 4 || receiver->at2a.highMode == 4;
}

/** Return the word at receiver offset 0x18. */
u32 func_00218460(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk18;
}

/** Return the signed halfword at receiver offset 0x20. */
s16 func_00218470(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk20;
}

/** Return the signed halfword at receiver offset 0x22. */
s16 func_00218480(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk22;
}

s32 func_00218490(void* object)
{
    return 0;
}

s32 func_002184A0(void* object)
{
    return 0;
}

s32 func_002184B0(void* object)
{
    return 0;
}

void func_002184C0(void* object)
{
}

/**
 * @brief Return the floating-point value 0.
 * @param object Receiver or first argument; unused.
 * @return 0.0f.
 */
float func_002184D0(void* object)
{
    return 0.0f;
}

struct Battle2184E0Object2
{
    float unk00;
};

class Battle2184E0Object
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

    virtual float func_slot80();

};

void func_002184E0(Battle2184E0Object* self, Battle2184E0Object2* object)
{
    object->unk00 = self->func_slot80();
}

/** Return the word at receiver offset 0x4. */
u32 func_00218510(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibFloatCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void func_00218570(BootTrackPool<BootPooledVectorTrack>* pool, BootPooledVectorTrack* track)
{
    pool->free(track);
}

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void func_002185C0(BootTrackPool<BootPooledVectorCurveTrack>* pool, BootPooledVectorCurveTrack* track)
{
    pool->free(track);
}

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibFloatCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibFloatCurveTrackKey* entries = key_array;
    LibFloatCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/**
 * @brief Find the value stored with the first exactly equal scalar key.
 * @param key Scalar key to find.
 * @return The first matching value, or zero when the key is absent.
 */
float LibFloatCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibFloatCurveTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0.0f;
}

/** Return the key span between the first and last entries. */
float func_00218700(void* object)
{
    const FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_10*>(object);
    s32 count = receiver->count20;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_10* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_10* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_00218750(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<FloatKeyScanOwner_text_0020D730_10*>(object);
    s16 count = receiver->count20;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibFloatCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibFloatCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibFloatCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->key - key_array[0].key;
}
#pragma pop

/** @brief Clear the pooled flag and reset the keyframe state. */
FieldHermiteTrackBase::FieldHermiteTrackBase()
{
    pooled = false;
    reset();
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldHermiteVectorTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldHermiteVectorKey*>(keys);
    keys = new (0) FieldHermiteVectorKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

void* func_00218910(void* value)
{
    return value;
}

struct Battle218920ObjectBits53
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle218920Object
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

    u8 unk04[0x4F];
    union
    {
        u8 unk53;
        Battle218920ObjectBits53 unk53_bits;
    };
};

extern u8 D_15C920[];
extern u8 D_15CEC0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00218920(Battle218920Object* self)
{
    *(s32*)((u8*)self) = (s32)D_15C920;
    *(s32*)((u8*)self) = (s32)D_15CEC0;
    self->unk53_bits.bit2 = 0;
    self->func_slot60();
    return self;
}

FieldFloatQuaternionTrackBase::FieldFloatQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibWordTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    float first = key_array[0].key;
    float span = key_array[last_index].key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Read the value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or zero when no key matches.
 */
float LibFloatTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibFloatTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0.0f;
}
#pragma pop

/** Return the key span between the first and last entries. */
float func_00218AF0(void* object)
{
    const FloatKeyScanOwner_text_0020D730_08* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_08*>(object);
    s32 count = receiver->count18;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_08* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_08* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_00218B40(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_08* receiver = static_cast<FloatKeyScanOwner_text_0020D730_08*>(object);
    s16 count = receiver->count18;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single keyframe through on_set_single_key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @param key Sort key.
 */
void LibSlerpQuaternionTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), key);
}
#pragma pop

void func_00218BC0(void* object)
{
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a keyframe through on_insert_key.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibSlerpQuaternionTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, static_cast<const FieldVec4A*>(value));
}
#pragma pop

s32 func_00218C00(void* object)
{
    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace a keyframe through on_replace_key.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionTrackBase::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_replace_key(index, key, static_cast<const FieldVec4A*>(value));
}
#pragma pop

s32 func_00218C40(void* object)
{
    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a keyframe through on_append_key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionTrackBase::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return on_append_key(static_cast<const FieldVec4A*>(value), key);
}
#pragma pop

s32 func_00218C80(void* object)
{
    return 0;
}

/**
 * @brief Use external key storage and cache its key span.
 * @param count Key count.
 * @param keys External keys.
 */
void LibWordTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    state.external_keys = 1;
    key_array = (LibWordTrackKey*)keys;
    state.key_capacity = count;
    state.key_count = count;
    state.span = key_array[last_index].key - key_array[0].key;
}

FieldFloatTrackBase::FieldFloatTrackBase()
{
    state.pooled = false;
    reset();
}

class Battle218D50Object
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

};

void func_00218D50(Battle218D50Object* self)
{
    self->func_slot74();
}

void func_00218D80(void* object)
{
}

class Battle218D90Object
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

};

void func_00218D90(Battle218D90Object* self)
{
    self->func_slot70();
}

s32 func_00218DC0(void* object)
{
    return 0;
}

class Battle218DD0Object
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

};

void func_00218DD0(Battle218DD0Object* self)
{
    self->func_slot6C();
}

s32 func_00218E00(void* object)
{
    return 0;
}

class Battle218E10Object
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

};

void func_00218E10(Battle218E10Object* self)
{
    self->func_slot68();
}

s32 func_00218E40(void* object)
{
    return 0;
}

struct Battle218E50ObjectBits33
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle218E50Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x22];
    s16 unk2a;
    u8 unk2c[0x7];
    union
    {
        u8 unk33;
        Battle218E50ObjectBits33 unk33_bits;
    };
};

void operator delete[](void* object);

void* operator new[](u32 size, s32 value);

extern u8 D_218F00[];

s32 func_00142F10(s32 value0, void* object1, void* object2, s32 value3, s32 value4);

void func_00218E50(Battle218E50Object* self, s32 value)
{
    self->unk33_bits.bit1 = 0;
    s32 value4 = self->unk04;

    if (value4 != 0)
    {
        operator delete[]((void*)(value4 - 0x10));
    }

    self->unk04 = func_00142F10((s32)operator new[](value * 0x10 + 0x10, 0), D_218F00, 0, 0x10, value);
    self->unk2a = value;

    if (self->unk04 == 0)
    {
        self->unk2a = 0;
    }
}

void* func_00218F00(void* value)
{
    return value;
}

struct Battle218F10ObjectBits33
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle218F10Object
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

    u8 unk04[0x2F];
    union
    {
        u8 unk33;
        Battle218F10ObjectBits33 unk33_bits;
    };
};

extern u8 D_15C920[];
extern u8 D_15D070[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00218F10(Battle218F10Object* self)
{
    *(s32*)((u8*)self) = (s32)D_15C920;
    *(s32*)((u8*)self) = (s32)D_15D070;
    self->unk33_bits.bit2 = 0;
    self->func_slot60();
    return self;
}

/** 32-byte keyframe of FieldSlerpQuaternionTrackBase: a key and a value at offset 0x10. */
struct FieldSlerpQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldSlerpQuaternionKey();

    float key;
    FieldVec4B value;
};

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float FieldSlerpQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    FieldSlerpQuaternionKey* entries = static_cast<FieldSlerpQuaternionKey*>(keys);
    FieldSlerpQuaternionKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldSlerpQuaternionTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldSlerpQuaternionKey*>(keys)[index].key)
        {
            const FieldSlerpQuaternionKey* entry = static_cast<const FieldSlerpQuaternionKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/** Return the key span between the first and last entries. */
float func_00219070(void* object)
{
    const FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_20*>(object);
    s32 count = receiver->count38;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_20* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_20* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002190C0(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<FloatKeyScanOwner_text_0020D730_20*>(object);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

class Battle219110Object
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

};

void func_00219110(Battle219110Object* self)
{
    self->func_slot74();
}

void func_00219140(void* object)
{
}

class Battle219150Object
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

};

void func_00219150(Battle219150Object* self)
{
    self->func_slot70();
}

s32 func_00219180(void* object)
{
    return 0;
}

class Battle219190Object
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

};

void func_00219190(Battle219190Object* self)
{
    self->func_slot6C();
}

s32 func_002191C0(void* object)
{
    return 0;
}

class Battle2191D0Object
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

};

void func_002191D0(Battle2191D0Object* self)
{
    self->func_slot68();
}

s32 func_00219200(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_00219210);

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldSlerpQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldSlerpQuaternionKey*>(keys);
    keys = new (0) FieldSlerpQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

void* func_00219310(void* value)
{
    return value;
}

struct Battle219320ObjectBits43
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle219320Object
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

    u8 unk04[0x3F];
    union
    {
        u8 unk43;
        Battle219320ObjectBits43 unk43_bits;
    };
};

extern u8 D_15C920[];
extern u8 D_15D100[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00219320(Battle219320Object* self)
{
    *(s32*)((u8*)self) = (s32)D_15C920;
    *(s32*)((u8*)self) = (s32)D_15D100;
    self->unk43_bits.bit2 = 0;
    self->func_slot60();
    return self;
}

FieldQuaternionCurveTrackBase::FieldQuaternionCurveTrackBase()
{
    state.pooled = false;
    reset();
}

struct Battle219400ObjectBits23
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle219400Object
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

    u8 unk04[0x1F];
    union
    {
        u8 unk23;
        Battle219400ObjectBits23 unk23_bits;
    };
};

extern u8 D_15C920[];
extern u8 D_15D220[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00219400(Battle219400Object* value)
{
    *(s32*)((u8*)value) = (s32)D_15C920;
    *(s32*)((u8*)value) = (s32)D_15D220;
    value->unk23_bits.bit2 = 0;
    value->func_slot60();
    return value;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the incoming tangent.
 * @param second Receives the outgoing tangent.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibFloatCurveTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = key_array[index].key;
    }

    if (value)
    {
        *static_cast<float*>(value) = key_array[index].value;
    }

    if (first)
    {
        *static_cast<float*>(first) = key_array[index].in_tangent;
    }

    if (second)
    {
        *static_cast<float*>(second) = key_array[index].out_tangent;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single entry in the cached entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Sort value.
 */
void LibFloatCurveTrack::set_single_curve_key(const float* value, const float* in_tangent, const float* out_tangent, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.in_tangent = *in_tangent;
    single_key.out_tangent = *out_tangent;
    single_key.key = key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert three values and their key before an existing entry.
 * @param index Nonnegative insertion index, less than the current entry count.
 * @param key Key associated with the inserted entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return One if inserted, or zero if storage, index, or remaining capacity is invalid.
 */
s32 LibFloatCurveTrack::insert_curve_key(s32 index, float key, const float* value, const float* in_tangent, const float* out_tangent)
{
    s32 cursor;

    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_count)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    for (cursor = state.key_count; cursor > index; cursor--)
    {
        LibFloatCurveTrackKey* destination = &key_array[cursor];
        LibFloatCurveTrackKey* source = &key_array[cursor - 1];
        destination->key = source->key;
        destination->value = source->value;
        destination->in_tangent = source->in_tangent;
        destination->out_tangent = source->out_tangent;
    }

    key_array[index].value = *value;
    key_array[index].in_tangent = *in_tangent;
    key_array[index].out_tangent = *out_tangent;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace an indexed three-value entry and update the span for the last entry.
 * @param index Nonnegative entry index, checked against capacity.
 * @param key Key associated with the entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return One if stored, or zero if storage is absent or the index is outside capacity.
 */
bool LibFloatCurveTrack::replace_curve_key(s32 index, float key, const float* value, const float* in_tangent, const float* out_tangent)
{
    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].in_tangent = *in_tangent;
    key_array[index].out_tangent = *out_tangent;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Append three values and their key, updating the span and entry count.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key associated with the new entry.
 * @return One if appended, or zero if storage is absent or capacity is exhausted.
 */
bool LibFloatCurveTrack::append_curve_key(const float* value, const float* in_tangent, const float* out_tangent, float key)
{
    if (!key_array)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].in_tangent = *in_tangent;
    key_array[state.key_count].out_tangent = *out_tangent;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.key_count++;
    return 1;
}
#pragma pop

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_00219830);

/**
 * @brief Store a single keyframe in the cached vectors.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key, stored in the value's fourth component.
 */
void LibVectorCurveTrack::set_single_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.in_tangent = *in_tangent;
    single_key.out_tangent = *out_tangent;
    single_key.value.w = key;
}

/**
 * @brief Insert a keyframe at an index.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorCurveTrack::insert_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<LibVectorCurveTrackKey*>(key_array)[i] = static_cast<LibVectorCurveTrackKey*>(key_array)[i - 1];
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    state.key_count++;
    return 1;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single keyframe in the cached key and value.
 * @param value Keyframe value.
 * @param key Sort key.
 */
void LibFloatKeyTrack::on_set_single_key(const float* value, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.key = key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Unused; float keys have no auxiliary values.
 * @param second Unused; float keys have no auxiliary values.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibFloatKeyTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key != 0)
    {
        *key = key_array[index].key;
    }

    if (value != 0)
    {
        *static_cast<float*>(value) = key_array[index].value;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a float entry before an existing index and shift following entries.
 * @param index Nonnegative index less than the current count.
 * @param key Key associated with the entry.
 * @param value Entry value to copy.
 * @return One if inserted, or zero if storage is absent, full, or the index is too large.
 */
s32 LibFloatKeyTrack::on_insert_key(s32 index, float key, const float* value)
{
    s32 cursor;

    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_count)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    for (cursor = state.key_count; cursor > index; cursor--)
    {
        LibFloatTrackKey* destination = &key_array[cursor];
        LibFloatTrackKey* source = &key_array[cursor - 1];
        destination->key = source->key;
        destination->value = source->value;
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace an indexed float entry and update the span when it is the last entry.
 * @param index Nonnegative entry index, checked against capacity.
 * @param key Key associated with the entry.
 * @param value Entry value to copy.
 * @return One if stored, or zero if storage is absent or the index is outside capacity.
 */
bool LibFloatKeyTrack::on_replace_key(s32 index, float key, const float* value)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a float entry and update the cached key span.
 * @param value Entry value to copy.
 * @param key Key associated with the entry.
 * @return One if appended, or zero if storage is absent or full.
 */
bool LibFloatKeyTrack::on_append_key(const float* value, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

/**
 * @brief Store a single keyframe in the cached key, and use it before the first key.
 * @param value Keyframe value.
 * @param key Sort key, stored in the value's w.
 */
void LibVectorKeyTrack::on_set_single_key(const FieldVec4A* value, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.value.w = key;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Insert a keyframe at an index, moving the later keys up.
 * @param index Keyframe index.
 * @param key Sort key, stored in the value's w.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorKeyTrack::on_insert_key(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<LibVectorTrackKey*>(key_array)[i] = static_cast<LibVectorTrackKey*>(key_array)[i - 1];
    }

    static_cast<LibVectorTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorTrackKey*>(key_array)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single keyframe in the cached key and value, and use it before the first key.
 * @param value Keyframe value.
 * @param key Sort key.
 */
void LibSlerpQuaternionKeyTrack::on_set_single_key(const FieldVec4A* value, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_value = *value;
    single_key = key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Unused; this track has no auxiliary vectors.
 * @param second Unused; this track has no auxiliary vectors.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibSlerpQuaternionKeyTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = key_array[index].key;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = key_array[index].value;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a keyframe at an index.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibSlerpQuaternionKeyTrack::on_insert_key(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        key_array[i] = key_array[i - 1];
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionKeyTrack::on_replace_key(s32 index, float key, const FieldVec4A* value)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionKeyTrack::on_append_key(const FieldVec4A* value, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/** @brief Reset to a single zero keyframe at key zero, then select the cycle end mode. */
void LibFloatTrack::reset_keys()
{
    float zero = 0.0f;
    on_set_single_key(&zero, 0.0f);
    set_before_mode(LIB_TRACK_END_CYCLE);
}
#pragma pop

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021A5E0);

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Reset to a single zero keyframe at key zero, then select the cycle end mode. */
void LibVectorTrack::reset_keys()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    on_set_single_key(&zero, 0.0f);
    set_before_mode(LIB_TRACK_END_CYCLE);
}
#pragma pop

/** Set the low packed mode at 0x42 and record whether either mode equals four. */
void func_0021A9E0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Set the low packed mode at 0x52 and record whether either mode equals four. */
void func_0021AA40(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.lowMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/** Set the low packed mode at 0x22 and record whether either mode equals four. */
void func_0021AAA0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.lowMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldQuaternionHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param value Value to store.
 * @param key Key to store.
 */
void LibLinearFloatHistory::push_sample(const float* value, float key)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

void func_0021AC00(void* object)
{
}

void func_0021AC10(void* object)
{
}

void func_0021AC20(void* object)
{
}

struct Battle21AC30ObjectBits22
{
    u8 bit0 : 4;
    u8 bit4 : 4;
};

struct Battle21AC30ObjectBits23
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21AC30Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
    s32 unk10;
    u8 unk14[0x4];
    s16 unk18;
    s16 unk1a;
    s16 unk1c;
    s16 unk1e;
    s16 unk20;
    union
    {
        u8 unk22;
        Battle21AC30ObjectBits22 unk22_bits;
    };
    union
    {
        u8 unk23;
        Battle21AC30ObjectBits23 unk23_bits;
    };
};

void func_0021AC30(Battle21AC30Object* self)
{
    self->unk04 = 0;
    self->unk22_bits.bit0 = 1;
    self->unk22_bits.bit4 = 1;
    self->unk1a = 0;
    self->unk18 = 0;
    self->unk1c = -1;
    self->unk10 = 0;
    self->unk1e = -1;
    self->unk20 = -1;
    self->unk23_bits.bit0 = 0;
    self->unk23_bits.bit1 = 0;
}

struct Battle21ACC0ObjectBits23
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21ACC0Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x12];
    s16 unk1a;
    u8 unk1c[0x7];
    union
    {
        u8 unk23;
        Battle21ACC0ObjectBits23 unk23_bits;
    };
};

void operator delete[](void* object);

void* operator new[](u32 size, s32 value);

s32 func_00142F10(s32 value0, void* object1, void* object2, s32 value3, s32 value4);

void func_0021ACC0(Battle21ACC0Object* self, s32 value)
{
    self->unk23_bits.bit1 = 0;
    s32 value4 = self->unk04;

    if (value4 != 0)
    {
        operator delete[]((void*)(value4 - 0x10));
    }

    self->unk04 = func_00142F10((s32)operator new[](value * 8 + 0x10, 0), 0, 0, 8, value);
    self->unk1a = value;

    if (self->unk04 == 0)
    {
        self->unk1a = 0;
    }
}

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibQuaternionTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = (float)last->key - (float)key_array[0].key;
}

/** Set the high packed mode at 0x22 and record whether either mode equals four. */
void func_0021ADC0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.highMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/** Return the word at receiver offset 0x10. */
u32 func_0021AE20(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk10;
}

/** Return the signed halfword at receiver offset 0x18. */
s16 func_0021AE30(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk18;
}

/** Return the signed halfword at receiver offset 0x1A. */
s16 func_0021AE40(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk1a;
}

s32 func_0021AE50(void* object)
{
    return 0;
}

/** Partial callback interface with methods at offsets 0x64 through 0x70. */
class FieldCallbackDispatch70
{
public:
    virtual void slot8();

    virtual void slotc();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void slot64();

    virtual void slot68();

    virtual void slot6c();

    virtual void slot70();

    virtual void slot74();

    virtual void slot78();

    virtual float slot7c();
};

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021AE60(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_0021AE90(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021AEA0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_0021AED0(void* object)
{
    return 0;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Insert a keyframe through on_insert_key.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent First auxiliary value.
 * @param out_tangent Second auxiliary value.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibQuaternionTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

void func_0021AF10(void* object)
{
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Store a single keyframe through on_set_single_key.
 * @param value Keyframe rotation.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @param key Sort key.
 */
void LibQuaternionTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), key);
}
#pragma pop

/**
 * @brief Test whether the track has a keyframe at a key.
 * @param key Key to find.
 * @return One when a keyframe sits at the key, otherwise zero.
 */
s32 LibQuaternionTrackBase::has_key(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == key_array[index].key)
        {
            return 1;
        }
    }

    return 0;
}

void func_0021AFB0(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Return the span between the first and last keys.
 * @return Key span, or zero when fewer than two keys are stored.
 */
float LibQuaternionTrackBase::get_key_span() const
{
    s32 last_index;
    LibQuaternionTrackKey* last;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last = key_array + last_index;
    return (float)last->key - (float)key_array[0].key;
}

/**
 * @brief Read the result pointer back after the copy.
 * @param out Result pointer.
 */
static inline void reread_result(FieldVec4A*& out)
{
    // TODO: The game reads the result pointer back through its address after the copy and never uses it. Every
    // non-volatile form I tried gets optimised away, so I'm not sure yet what the original wrote here.
    FieldVec4A* volatile* slot = &out;
    (void)*slot;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief LibQuaternionTrackBase's find_key_value (slot 0x7C): find the keyframe with a key and decode its rotation.
 * @param out Receives the rotation, or zero when the key is absent.
 * @param track Track to search.
 * @param key Key to find.
 */
void quaternion_track_find_key_value(FieldVec4A* out, LibQuaternionTrackBase* track, float key)
{
    s32 index;

    for (index = 0; index < track->state.key_count; index++)
    {
        LibQuaternionTrackKey* entry = track->key_array + index;

        if (key == entry->key)
        {
            FieldVec4A value;
            vu0_decode_short_quaternion(entry);
            vu0_store_decoded_quaternion(&value);
            *out = value;
            reread_result(out);
            return;
        }
    }

    FieldVec4A* result = out;
    result->x = 0.0f;
    result->y = 0.0f;
    result->z = 0.0f;
    result->w = 0.0f;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the rotation.
 */
void LibQuaternionTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionTrackKey* entries = key_array;
    LibQuaternionTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/** Return the word at receiver offset 0x4. */
u32 func_0021B210(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

/**
 * @brief Reset 48-byte record storage, counts, packed controls, and cached indices.
 */
void LibVectorCurveTrackBase::reset_state()
{
    static_cast<LibVectorCurveTrackKey*>(key_array) = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldQuaternionCurveTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    keys = new (0) FieldQuaternionCurveKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibQuaternionCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->key - key_array[0].key;
}

/** Set the high packed mode at 0x52 and record whether either mode equals four. */
void func_0021B3B0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.highMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/** Return the word at receiver offset 0x40. */
u32 func_0021B410(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk40;
}

/** Return the signed halfword at receiver offset 0x48. */
s16 func_0021B420(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk48;
}

/** Return the signed halfword at receiver offset 0x4A. */
s16 func_0021B430(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk4a;
}

s32 func_0021B440(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021B450(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_0021B480(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021B490(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_0021B4C0(void* object)
{
    return 0;
}

class Battle21B4D0Object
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

};

void func_0021B4D0(Battle21B4D0Object* self)
{
    self->func_slot70();
}

void func_0021B500(void* object)
{
}

class Battle21B510Object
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

};

void func_0021B510(Battle21B510Object* self)
{
    self->func_slot74();
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_0021B540(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_30* receiver = static_cast<FloatKeyScanOwner_text_0020D730_30*>(object);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

void func_0021B590(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Return the last-to-first key difference, or zero below two records.
 * @return Difference between the last and first scalar keys, or zero.
 */
float LibQuaternionCurveTrackBase::get_key_span() const
{
    s32 last_index;
    LibQuaternionCurveTrackKey* last_entry;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last_entry = key_array + last_index;
    return last_entry->key - key_array[0].key;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibQuaternionCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibQuaternionCurveTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void LibQuaternionCurveTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibQuaternionCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionCurveTrackKey* entries = key_array;
    LibQuaternionCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/** Return the word at receiver offset 0x4. */
u32 func_0021B760(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

/**
 * @brief Wrap a key across the span and store its signed cycle count.
 * @param key Key position.
 * @return Wrapped key, reflected on odd ping-pong cycles.
 */
float LibWordTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibWordTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a position, starting from the cached search index.
 * @param key Key position.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibWordTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/** @brief Reset the sequence: no keys, both end modes cycling, the search indices cleared. */
void FieldFloatQuaternionTrackBase::reset()
{
    keys = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldFloatQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    keys = new (0) FieldFloatQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/** Set the high packed mode at 0x42 and record whether either mode equals four. */
void func_0021BAF0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Return the word at receiver offset 0x30. */
u32 func_0021BB50(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk30;
}

/** Return the signed halfword at receiver offset 0x38. */
s16 func_0021BB60(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk38;
}

/** Return the signed halfword at receiver offset 0x3A. */
s16 func_0021BB70(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk3a;
}

s32 func_0021BB80(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021BB90(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_0021BBC0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021BBD0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_0021BC00(void* object)
{
    return 0;
}

class Battle21BC10Object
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

};

void func_0021BC10(Battle21BC10Object* self)
{
    self->func_slot70();
}

void func_0021BC40(void* object)
{
}

class Battle21BC50Object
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

};

void func_0021BC50(Battle21BC50Object* self)
{
    self->func_slot74();
}

void func_0021BC80(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldFloatQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/** Return the word at receiver offset 0x4. */
u32 func_0021BCF0(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x68.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @param key Key the keyframe sits at.
 * @return Nonzero when the keyframe was stored.
 */
bool LibQuaternionCurveTrackBase::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return on_append_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x6C.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @return Nonzero when the keyframe was stored.
 */
bool LibQuaternionCurveTrackBase::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_replace_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x70.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibQuaternionCurveTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x74.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @param key Key the keyframe sits at.
 */
void LibQuaternionCurveTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibFloatCurveTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibFloatCurveTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibFloatCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}
#pragma pop

class Battle21C000Object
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

};

void func_0021C000(Battle21C000Object* self)
{
    self->func_slot68();
}

class Battle21C030Object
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

};

void func_0021C030(Battle21C030Object* self)
{
    self->func_slot6C();
}

class Battle21C060Object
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

};

void func_0021C060(Battle21C060Object* self)
{
    self->func_slot70();
}

class Battle21C090Object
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

};

void func_0021C090(Battle21C090Object* self)
{
    self->func_slot74();
}

struct Battle21C0C0Object;

struct Battle21C0C0Object2
{
    u8 unk00[0x4];
    Battle21C0C0Object* unk04;
    u8 unk08[0x30];
    s16 unk38;
};

struct Battle21C0C0Object3
{
    float unk00;
    u8 unk04[0x1C];
};

struct Battle21C0C0Object
{
    Battle21C0C0Object3 unk00[1];
};

float func_0021C0C0(Battle21C0C0Object2* self, float amount)
{
    Battle21C0C0Object* target = self->unk04;
    float scale2 = *(float*)((u8*)target);
    float scale = *(float*)((u8*)target + (self->unk38 - 1) * 32) - scale2;
    float scale3 = (amount - scale2) / scale;

    if (scale3 < 0.0f)
    {
        scale3 -= 1.0f;
    }

    s32 state = scale3;

    if (state != 0)
    {
        return amount - state * scale;
    }

    return amount;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021C150);

/** Return the key span between the first and last entries. */
float func_0021C1B0(void* object)
{
    const FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_20*>(object);
    s32 count = receiver->count38;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_20* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_20* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_0021C200(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<FloatKeyScanOwner_text_0020D730_20*>(object);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

struct Battle21C250Object;

struct Battle21C250Object2Bits43
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21C250Object2
{
    u8 unk00[0x4];
    Battle21C250Object* unk04;
    u8 unk08[0x2C];
    float unk34;
    s16 unk38;
    s16 unk3a;
    u8 unk3c[0x7];
    union
    {
        u8 unk43;
        Battle21C250Object2Bits43 unk43_bits;
    };
};

struct Battle21C250Object3
{
    float unk00;
    u8 unk04[0x1C];
};

struct Battle21C250Object
{
    Battle21C250Object3 unk00[1];
};

void func_0021C250(Battle21C250Object2* self, u32 value, Battle21C250Object* object)
{
    self->unk43_bits.bit1 = 1;
    self->unk04 = object;
    self->unk3a = value;
    self->unk38 = value;
    Battle21C250Object* target = self->unk04;
    self->unk34 = *(float*)((u8*)target + (value - 1) * 32) - *(float*)((u8*)target);
}

void* func_0021C2A0(void* value)
{
    return value;
}

void* func_0021C2B0(void* value)
{
    return value;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021C2C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021C2D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021C2E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021C2F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021C310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021C440);

class Battle21CA70Object;

struct Battle21CA70Object2
{
    s32 unk00;
    u8 unk04[0x24];
    s32 unk28[2];
    Battle21CA70Object* unk30;
};

class Battle21CA70Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15D360[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0021CA70(Battle21CA70Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D360;

        for (s32 i = 0; i < 2; i++)
        {
            void* value28 = (void*)self->unk28[i];

            if (value28 != 0)
            {
                resident_enqueue_object((ResidentReleaseQueues*)g_resident_release_queues, value28);
            }
        }

        Battle21CA70Object* target = self->unk30;

        if (target != 0)
        {
            lib_object_detach_owner(target);
            self->unk30->func_slot10();
            self->unk30 = 0;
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

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle21CB70Object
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
    u8 unk24[0x4];
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    u8 unk34[0x10];
    u16 unk44;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15D360[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0021CB70(Battle21CB70Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15D360;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk30 = 0;
    self->unk44 = D_1B6468->unk04->unk04;
    return self;
}

struct Battle21CBF0Object
{
    u8 unk00[0xA0];
    s32 unka0;
    s32 unka4;
};

struct Battle21CBF0Object2
{
    u8 unk00[0xF7];
    s8 unkf7[4];
    s8 unkfb;
    s8 unkfc;
};

void func_0021CBF0(Battle21CBF0Object2* value, void* object)
{
    s32 state2 = (s32)object * 8;
    Battle21CBF0Object* target2 = (Battle21CBF0Object*)(state2 + (s32)value);
    target2->unka0 = 0;
    s32 state = (s32)object * 2;
    Battle21CBF0Object2* target = value;
    target = (Battle21CBF0Object2*)(state + (s32)target);
    target->unkfb = 0;
    target2->unka4 = 0;
    target->unkfc = 0;
    value->unkf7[(s32)object] = 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021CC20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021CF80);

s32 func_0021D170(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021D180);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0020D730", func_0021D680);
