#include "include_asm.h"
#include "overlays/3454-00/text_0025DFE0.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/lib/tracks.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "main/dma_queue.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/battle_data.h"
#include "main/main.h"
#include "overlays/lib/height_grid.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/lib/model.h"
#include "overlays/lib/clip_region.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/link_system.h"
#include "main/utility.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "main/packet.h"
#include "overlays/3454-00/battle_checks.h"
#include "ee.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_widgets.h"

inline LibMarker::~LibMarker()
{
}

inline LibMovingWidget::~LibMovingWidget()
{
}

extern u8 D_15EF20[];

struct Battle263400Object4;

void func_00263400(Battle263400Object4* self);

struct WrapperPointer200
{
    u8 pad00[0x200];
    void* field200;
};

void func_43B6A0(void);

void func_4D0020(void* object);

void func_4D7620(void* object);

extern u8 D_15BE00[];

struct N59Receiver78_0025DFE0
{
    u8 pad00[0x10];
    void* vtable;
    u8 pad14[0x64];
    u32 unk78;
};

void func_4D00B0(void* object);

void func_002651E0(void* object);

struct ConstantByteSetterOwnertext_0025DFE0
{
    u8 unk00[0x60];
    u8 unk60;
};

struct WordNonzeroOwnertext_0025DFE0
{
    u8 unk00[0x704];
    u32 unk704;
};

struct ByteGetterOwnertext_0025DFE0
{
    u8 unk00[0x794];
    u8 unk794;
};

struct ByteFlagState210text_0025DFE0
{
    u8 unk00[0x210];
    u8 unk210;
    u8 unk211[0x38C];
    u8 unk59d_0_2 : 3;
    u8 unk59d_3 : 1;
    u8 unk59d_4_7 : 4;
};

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0025DFE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0025E7A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0025E910);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0025F570);

struct Battle25F8D0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x62];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0xC];
    u8 unkf0[16];
    u8 unk100[16];
    u8 unk110[16];
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12c;
    s8 unk130;
    s8 unk131;
    s8 unk132;
    s8 unk133;
};

struct Battle1FF220Object;

void* func_001FF220(Battle1FF220Object* self);

extern u8 D_15EBC0[];

extern u8 D_15EC3C[];

u8 func_001FECC0(void* object0, s32 value1);

void func_001F28C0(void* object0);

void func_001F27E0(void* object0);

void func_001F2740(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0025F8D0(Battle25F8D0Object* self)
{
    func_001FF220((Battle1FF220Object*)self);
    self->unk00 = (s32)D_15EBC0;
    self->unkd0 = (s32)D_15EC3C;
    self->unk6c = 0x4004;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;
    self->unk120 = 0;
    self->unk130 = 0;
    self->unk124 = 4;
    self->unk131 = 0;
    self->unk128 = 9;
    self->unk132 = 0;
    self->unk12c = 0xD;
    self->unk133 = 0;
    func_001FECC0(self, 50);
    func_001F28C0(self->unk100);
    func_001F27E0(self->unkf0);
    func_001F2740(self->unk110);
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0025F980);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002601B0);

struct Battle2603B0Object
{
    u8 unk00[0xE0];
    s8 unke0;
    u8 unke1[0x27];
    s32 unk108;
    u8 unk10c[0x4];
    s32 unk110;
    s32 unk114;
};

void func_002603B0(Battle2603B0Object* self, void* object, s32 value, s32 value2)
{
    if (object != 0)
    {
        self->unk108 = (s32)object;
        self->unk110 = value;

        if (value2 == 0)
        {
            if (value > 0 && value <= 0x1D)
            {
                self->unk114 = 0;
            }
            else
            {
                self->unk114 = 1;
            }
        }
        else if (value2 == 1)
        {
            self->unk114 = 1;
        }
        else
        {
            self->unk114 = 2;
        }

        self->unke0 = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260420);

class Battle2607C0Object;

struct Battle2607C0Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x38];
    Battle2607C0Object* unk10c;
};

class Battle2607C0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15EC50[];
extern u8 D_15ECCC[];
extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001FEE00(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002607C0(Battle2607C0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EC50;
        self->unkd0 = (s32)D_15ECCC;
        Battle2607C0Object* target = self->unk10c;

        if (target != 0)
        {
            target->func_slot10();
            self->unk10c = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            func_001FEE00(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00260870);

s32 func_002609D0(void* object)
{
    return 3;
}

struct BattleValueField67680
{
    u8 pad00[0x0C];
    u8 active;
    u8 pad0D[0x07];
    u32 value14;
};

void func_002609E0(BattleValueField67680* self, u32 value)
{
    self->value14 = value;
    self->active = 1;
}

s32 func_002609F0(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", __dt__20FieldDelayedLinkListFv);

void func_00260AC0(void* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        ((LibLinkNodeArray*)self)->LibLinkNodeArray::update();
    }
}

s32 func_00260B00(void* object)
{
    return 5;
}

BattleClass15D3E0::~BattleClass15D3E0()
{
}

void BattleClass15D3E0::update()
{
    if (has_missing_bits(D_1B6468->unk68->unk02, unkaf0) == 0)
    {
        LibImageModel::update();
    }
}

s32 func_00260BF0(void* object)
{
    return 7;
}

/**
 * @brief Apply the source blend mode and copy its inherited transform state.
 * @param source Blend transform to copy.
 */
void LibBlendTransform::copy_blend_state(const LibBlendTransform* source)
{
    set_blend_mode(source->blend_mode);
    LibTransform::copy_offset_transform_state(source);
}

void* func_00260CC0(void* object)
{
    return (u8*)object + 0x90;
}

void* func_00260CD0(void* object)
{
    return (u8*)object + 0x1D0;
}

void* func_00260CE0(void* object)
{
    return (u8*)object + 0x1E0;
}

void* func_00260CF0(void* object)
{
    return (u8*)object + 0x1F0;
}

s32 func_00260D00(void* object)
{
    return 0;
}

/**
 * @brief Return the image record while an image is set.
 * @return The record, or null.
 */
void* LibImageModel::get_data()
{
    if (image != 0)
    {
        return &record;
    }

    return 0;
}

BattleClass15D4D0::~BattleClass15D4D0()
{
}

void BattleClass15D4D0::update()
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        LibImageModel::update();
    }
}

BattleClass15D5C0::~BattleClass15D5C0()
{
}

void BattleClass15D5C0::update()
{
    if (has_missing_bits(D_1B6468->unk68->unk02, unk4a0) == 0)
    {
        LibParticleEmitter::update();
    }
}

s32 func_00260EC0(void* object)
{
    return 6;
}

/** Run the paired update helpers in order. */
void func_00260ED0(void* object)
{
    func_43B6A0();
    func_4D0020(object);
}

BattleClass15D660::~BattleClass15D660()
{
}

void BattleClass15D660::update()
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        LibParticleEmitter::update();
    }
}

/** @brief Destroy the object. */
FieldExtraMatrixTransform::~FieldExtraMatrixTransform()
{
}

void BattleClass15D7A0::update_state()
{
}

void func_00261020(u8* self)
{
    self[0x60] = self[0xA8];
}

struct Battle225760Object;

void* func_00225760(Battle225760Object* self, s16 value);

void operator delete(void* object);

BattleClass15D7A0::~BattleClass15D7A0()
{
}

void func_002610D0(void* object)
{
}

void func_002610E0(void* object)
{
}

void func_002610F0(void* object)
{
}

/**
 * @brief Return the floating-point value 0.
 * @param object Receiver or first argument; unused.
 * @return 0.0f.
 */
float func_00261100(void* object)
{
    return 0.0f;
}

FieldGlowBurst::~FieldGlowBurst()
{
}

s32 func_002611A0(void* object)
{
    return 2;
}

s32 func_002611B0(void* object)
{
    return 4;
}

void func_002611C0(void* object)
{
}

BattleClass15DEB0::~BattleClass15DEB0()
{
}

void operator delete[](void* object);

void operator delete(void* object);

BattleClass15DF70::~BattleClass15DF70()
{
}

void operator delete[](void* object);

void operator delete(void* object);

BattleClass15E030::~BattleClass15E030()
{
}

void operator delete[](void* object);

void operator delete(void* object);

BattleClass15E0F0::~BattleClass15E0F0()
{
}

struct Battle261730Object
{
    s32 unk00;
};

extern u8 D_15E1B0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00261730(Battle261730Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E1B0;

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

s32 func_002617C0(void* object)
{
    return 4;
}

BattleClass15E260::~BattleClass15E260()
{
}

#pragma push
#pragma inline_depth(7)
/** @brief Destroy the scene. */
FieldScene::~FieldScene()
{
}
#pragma pop

/**
 * @brief Create an object of kind 0x11; the base scene ignores the shape and data.
 * @param shape Emitter shape.
 * @param data Shape data.
 * @return The new object, or null.
 */
void* LibScene::create_emitter(u8 shape, void* data)
{
    return create_object(0x11);
}

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

BattleClass15E490::~BattleClass15E490()
{
}

/** Return the unsigned byte at receiver offset 0x794. */
struct Battle261A90Object
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
};

extern u8 D_15E590[];
extern u8 D_15E644[];

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00261A90(Battle261A90Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E590;
        self->unk640 = (s32)D_15E644;
        func_004A8450(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void* func_00261B00(void* object, void* value)
{
    return value;
}

void* func_00261B10(void* object, void* value)
{
    return value;
}

struct Battle261B20Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15E690[];
extern u8 D_15E70C[];
extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001FEE00(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00261B20(Battle261B20Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E690;
        self->unkd0 = (s32)D_15E70C;

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            func_001FEE00(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** Store 0x6 at receiver offset 0x60. */
void func_00261BB0(ConstantByteSetterOwnertext_0025DFE0* self)
{
    self->unk60 = 0x6;
}

/** Store 0xA at receiver offset 0x60. */
void func_00261BC0(ConstantByteSetterOwnertext_0025DFE0* self)
{
    self->unk60 = 0xA;
}

struct Battle261BD0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15E7B0[];
extern u8 D_15E82C[];
extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001FEE00(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00261BD0(Battle261BD0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E7B0;
        self->unkd0 = (s32)D_15E82C;

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            func_001FEE00(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** Store 0x9 at receiver offset 0x60. */
void func_00261C60(ConstantByteSetterOwnertext_0025DFE0* self)
{
    self->unk60 = 0x9;
}

struct Battle261C70Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

void* func_00261C70()
{
    Battle261C70Object data;
    data.unk0c = 1.0f;
    data.unk00 = 0;
    data.unk04 = 0;
    data.unk08 = 0;
    return &data;
}

struct Battle261CA0Object;
class Battle261CA0Object2;

struct Battle261CA0Object3
{
    s32 unk00;
    u8 unk04[0x3C];
    Battle261CA0Object2* unk40;
    Battle261CA0Object* unk44;
};

struct Battle261CA0Object
{
    u8 unk00[0x96];
    s8 unk96;
    u8 unk97[0x91];
    s32 unk128;
};

class Battle261CA0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15E860[];
extern u8 D_15E840[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00261CA0(Battle261CA0Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E860;

        if (self != 0)
        {
            self->unk00 = (s32)D_15E840;
            Battle261CA0Object* target2 = self->unk44;

            if (target2 != 0)
            {
                target2->unk96 = 0;
                target2->unk128 = 0;
                g_renderer_extra_enabled = 0;
            }

            Battle261CA0Object2* target = self->unk40;

            if (target != 0)
            {
                target->func_slot10();
                self->unk40 = 0;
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

void func_00261D80(u8* self)
{
    self[0x60] = self[0x125];
}

s32 func_00261D90(void* object)
{
    return 4;
}

struct Battle261DA0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15E910[];
extern u8 D_15E98C[];
extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001FEE00(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00261DA0(Battle261DA0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E910;
        self->unkd0 = (s32)D_15E98C;

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            func_001FEE00(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** Store 0x6 at receiver offset 0x60. */
void func_00261E30(ConstantByteSetterOwnertext_0025DFE0* self)
{
    self->unk60 = 0x6;
}

extern u8 D_15BE40[];

extern u8 D_15BE50[];

extern u8 D_15BE60[];

extern const u8 D_15E9A0[];

struct FieldVtableB5CE0
{
    const void* vtable;
};

void* func_00261E40(void* receiver, s16 value)
{
    FieldVtableB5CE0* object = (FieldVtableB5CE0*)receiver;

    if (receiver != 0)
    {
        object->vtable = D_15E9A0;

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

s32 func_00261ED0(void* object)
{
    return 12;
}

FieldLinkFastForwardRequest::~FieldLinkFastForwardRequest()
{
}

s32 func_00261F70(void* object)
{
    return 5;
}

void func_00261F80(void* object)
{
}

s32 func_00261F90(void* object)
{
    return 1;
}

s32 func_00261FA0(void* object)
{
    return 1;
}

s32 func_00261FB0(void* object)
{
    return 5;
}

struct Battle261FC0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15EAA0[];
extern u8 D_15EB1C[];
extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001FEE00(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00261FC0(Battle261FC0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EAA0;
        self->unkd0 = (s32)D_15EB1C;

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            func_001FEE00(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** Store 0x9 at receiver offset 0x60. */
void func_00262050(ConstantByteSetterOwnertext_0025DFE0* self)
{
    self->unk60 = 0x9;
}

struct Battle262060Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15EB30[];
extern u8 D_15EBAC[];
extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001FEE00(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00262060(Battle262060Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EB30;
        self->unkd0 = (s32)D_15EBAC;

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            func_001FEE00(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** Store 0x6 at receiver offset 0x60. */
void func_002620F0(ConstantByteSetterOwnertext_0025DFE0* self)
{
    self->unk60 = 0x6;
}

struct Battle262100Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15EBC0[];
extern u8 D_15EC3C[];
extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001FEE00(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00262100(Battle262100Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EBC0;
        self->unkd0 = (s32)D_15EC3C;

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            func_001FEE00(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** Store 0x9 at receiver offset 0x60. */
void func_00262190(ConstantByteSetterOwnertext_0025DFE0* self)
{
    self->unk60 = 0x9;
}

/** Store 0x7 at receiver offset 0x60. */
void func_002621A0(ConstantByteSetterOwnertext_0025DFE0* self)
{
    self->unk60 = 0x7;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002621B0);

struct BattleResetFields69020
{
    u8 pad00[0x40];
    u32 value40;
    u32 pad44;
    s16 value48;
    s16 pad4A;
    s16 value4C;
    s16 value4E;
    s16 value50;
};

void func_00262460(BattleResetFields69020* self)
{
    self->value48 = 0;
    self->value4C = -1;
    self->value40 = 0;
    self->value4E = -1;
    self->value50 = -1;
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
LibPooledVectorCurveTrack* vector_curve_track_pool_allocate(LibTrackPool<LibPooledVectorCurveTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}
#pragma pop

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002625A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002625D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002625E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002625F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262650);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262660);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262670);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262680);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262690);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002626F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262700);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262800);

struct Battle2628E0Object2
{
    u8 unk00[0x10];
    s32 unk10;
};

struct Battle2628E0Object
{
    u8 unk00[0xA4];
    s32 unka4[1];
};

void func_002628E0(void* owner, void* target, s32 value)
{
    Battle2628E0Object* self = (Battle2628E0Object*)owner;
    Battle2628E0Object2* object = (Battle2628E0Object2*)target;
    s32 state = value;

    if (object != 0)
    {
        s32 value10 = object->unk10;

        if (value10 >= 0 && value10 < 0x24)
        {
            if (state <= 0)
            {
                state = 1;
            }

            self->unka4[value10] = state;
        }
    }
}

struct Battle262920Object3;

struct Battle262920Object
{
    u8 unk00[0x14];
    u8 unk14[1];
};

struct Battle262920Object2
{
    Battle262920Object3* unk00;
};

struct Battle262920Object3
{
    u8 unk00[0x10];
    s32 unk10;
};

s32 func_00262920(Battle262920Object* self, Battle262920Object3* object)
{
    if (object == 0)
    {
        return 0;
    }

    Battle262920Object2* target = (Battle262920Object2*)((Battle262920Object*)self)->unk14;
    s32 state = 0;

    do
    {
        if (target->unk00 == 0)
        {
            object->unk10 = state;
            target->unk00 = object;
            return 1;
        }

        state++;
        target++;
    } while (state < 0x24);

    return 0;
}

class Battle262980Object2;

struct Battle262980Object3
{
    s32 unk00;
    u8 unk04[0x10];
    u8 unk14[1];
};

struct Battle262980Object
{
    Battle262980Object2* unk00;
};

struct Battle262980Object2Base
{
    u8 unk00[0x200];
};

class Battle262980Object2 : public Battle262980Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

extern u8 D_15ECE0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00262980(Battle262980Object3* self, s16 value)
{
    if (self != 0)
    {
        Battle262980Object* target = (Battle262980Object*)self->unk14;
        s32 state = 0;
        self->unk00 = (s32)D_15ECE0;

        do
        {
            Battle262980Object2* target2 = target->unk00;

            if (target2 != 0 && target2 != 0)
            {
                target2->func_slot0C(1);
            }

            state++;
            target++;
        } while (state < 0x24);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262A60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00262B00);

void func_002631C0(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002631D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002632B0);

struct Battle263400Object4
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
    u8 unk24[256];
    u8 unk124[64];
    u8 unk164[144];
    s8 unk1f4;
    s8 unk1f5;
    s8 unk1f6;
    s8 unk1f7;
    s8 unk1f8;
    s8 unk1f9;
    s8 unk1fa;
    s8 unk1fb;
    s8 unk1fc;
};

struct Battle263400Object
{
    s32 unk00;
};

struct Battle263400Object2
{
    s32 unk00;
};

struct Battle263400Object3
{
    s16 unk00;
};

void func_00263400(Battle263400Object4* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    Battle263400Object* target3 = (Battle263400Object*)self->unk24;
    self->unk08 = 0;
    Battle263400Object2* target2 = (Battle263400Object2*)self->unk124;
    self->unk0c = 0;
    self->unk10 = -1;
    self->unk14 = 0;
    self->unk18 = -1;
    self->unk1c = -1;
    self->unk20 = 0;

    for (s32 j = 0; j < 0x10; j++)
    {
        target3->unk00 = -1;
        target2->unk00 = 0;
        target3++;
        target2++;
    }

    Battle263400Object3* target = (Battle263400Object3*)self->unk164;

    for (s32 i = 0; i < 0x30; i++)
    {
        target->unk00 = 0;
        target++;
    }

    self->unk1f4 = 0;
    self->unk1f5 = 0;
    self->unk1f6 = 0;
    self->unk1f7 = 0;
    self->unk1f8 = 0;
    self->unk1f9 = 0;
    self->unk1fa = 0;
    self->unk1fb = 0;
    self->unk1fc = 0;
}

void* func_002634F0(void* object)
{
    ((WrapperPointer200*)object)->field200 = D_15EF20;
    func_00263400((Battle263400Object4*)object);
    return object;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00263530);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", __dt__18FieldShapeResourceFv);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002639A0);

void func_00263EA0(void* object)
{
}

void func_00263EB0(void* object)
{
}

void func_00263EC0(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00263ED0);

struct Battle264560Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[0x4];
    s32 unk18;
    u8 unk1c[0xC];
    s8 unk28;
    s8 unk29;
    s8 unk2a;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15EF50[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00264560(Battle264560Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15EF50;
    self->unk18 = *(s32*)&D_1B6468->unk18->unk64;
    self->unk28 = 0;
    self->unk29 = 0;
    self->unk2a = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002645D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264740);

struct Battle2647A0Object
{
    u8 unk00[0x9C];
    u8 unk9c;
};

s32 func_002647A0(s32 value, void* object)
{
    Battle2647A0Object* target = (Battle2647A0Object*)((s32)object + value);
    return target->unk9c == 4;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002647C0);

s32 func_002647C0(void* object0, s32 value1, void* object2, void* object3, s32 value4, void* object5, s32 value6);

s32 func_00264A40(void* self, s32 value, void* object, s32 value2, void* object2, s32 value3)
{
    s32 state = value2;
    return func_002647C0(self, value, object, &state, 1, object2, value3);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264A70);

struct Battle264D20Object
{
    u8 unk00[0x18];
    s32 unk18[39];
    s16 unkb4[1];
};

struct Battle264D20Object2
{
    u8 unk00[0x6];
    u16 unk06;
    u8 unk08[1];
};

void func_00264D20(Battle264D20Object* self, s32 value, Battle264D20Object2* object)
{
    self->unkb4[value] = object->unk06 - 1;
    self->unk18[value] = (s32)object->unk08;
}

struct Battle264D50Object
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    u8 unk06;
};

struct Battle264D50Object2
{
    float unk00;
    float unk04;
    s16 unk08;
    s16 unk0a;
};

struct Battle264D50Object3
{
    u8 unk00[0x8];
};

struct CachedDescriptorF2520;

struct DescriptorF2520;

void func_001F2520(CachedDescriptorF2520* cache, DescriptorF2520* descriptor);

struct BattleIndexedData;

s32 func_001F24C0(BattleIndexedData* self, s32 index);

s32 func_00264D50(s32 value, s32 value2, Battle264D50Object2* object)
{
    Battle264D50Object3 data;

    if (value2 <= 0 || value2 > 0x1D)
    {
        return 0;
    }

    func_001F2520((CachedDescriptorF2520*)&data, (DescriptorF2520*)D_1B6468->unk68->unk84);
    s32 result = func_001F24C0((BattleIndexedData*)&data, 0xE);
    Battle264D50Object* target = (Battle264D50Object*)(result + (value2 - 1) * 8);
    object->unk08 = target->unk00;
    object->unk00 = target->unk02;
    object->unk04 = target->unk04;
    object->unk0a = target->unk06;
    return 1;
}

struct Battle264E00Object2;

struct Battle264E00Object
{
    u8 unk00[0x8C];
    Battle264E00Object2* unk8c[1];
};

struct Battle264E00Object2
{
    u8 unk00[0xD4];
    u8 unkd4;
};

s32 func_00264E00(Battle264E00Object* self)
{
    for (s32 i = 0; i < 4; i++)
    {
        u8 valued4 = self->unk8c[i]->unkd4;

        if (valued4 != 0 && valued4 != 4)
        {
            return 0;
        }
    }

    return 1;
}

class Battle264E50Object;

struct Battle264E50Object2
{
    s32 unk00;
    u8 unk04[0x88];
    Battle264E50Object* unk8c[1];
};

class Battle264E50Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15EF70[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00264E50(Battle264E50Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EF70;

        for (s32 i = 0; i < 4; i++)
        {
            Battle264E50Object* target = self->unk8c[i];

            if (target != 0)
            {
                lib_object_detach_owner(target);
                self->unk8c[i]->func_slot10();
                self->unk8c[i] = 0;
            }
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00264F40);

class Battle265030Object;

struct Battle265030Object2
{
    u8 unk00[0x78];
    Battle265030Object* unk78;
};

class Battle265030Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

};

void func_00265030(Battle265030Object2* self)
{
    Battle265030Object* target = self->unk78;

    if (target != 0)
    {
        lib_object_detach_owner(target);
        self->unk78->func_slot10();
        self->unk78 = 0;
    }
}

struct Battle265080ObjectBase
{
    u8 unk00[0x10];
};

class Battle265080Object : public Battle265080ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(s32 value0, s32 value1);

    u8 unk14[0x64];
    s32 unk78;
};

void func_00265080(Battle265080Object* self, s32 value)
{
    self->func_slot24(value, -1);
    self->unk78 = value;
}

void* func_002650C0(void* receiver)
{
    N59Receiver78_0025DFE0* object = (N59Receiver78_0025DFE0*)receiver;
    func_4D7620(receiver);
    object->vtable = D_15BE00;
    object->unk78 = 0;
    return receiver;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265100);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002651E0);

struct Battle265540Object
{
    u8 unk00[0x1EC];
    s32 unk1ec;
    u8 unk1f0[0x1];
    s8 unk1f1;
};

void func_00265540(Battle265540Object* self, s8 value)
{
    if (!!value)
    {
        self->unk1f1 = value;
        self->unk1ec++;
        return;
    }

    self->unk1ec--;

    if (self->unk1ec <= 0)
    {
        self->unk1ec = 0;
        self->unk1f1 = value;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265590);

struct Battle265660Object;

struct Battle265660Object3
{
    float unk00;
};

struct Battle265660Object2
{
    u8 unk00[0x194];
    Battle265660Object* unk194;
};

struct Battle265660Object
{
    u8 unk00[0x255];
    u8 unk255;
};

u8 func_00265660(Battle265660Object2* self, void* object, Battle265660Object3* object2)
{
    object2->unk00 = 0.0f;
    Battle265660Object* target = self->unk194;

    if (target == 0)
    {
        return 0;
    }

    object2->unk00 = lib_height_grid_sample((LibHeightGridTransform*)target, (LibVector4*)object);
    return target->unk255 == 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002656C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265780);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002658E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265A50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00265BD0);

class Battle265F20Object;
class Battle265F20Object2;
class Battle265F20Object3;

struct Battle265F20Object4
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0xA4];
    void* unk17c;
    Battle265F20Object* unk180;
    Battle265F20Object2* unk184;
    Battle265F20Object3* unk188;
    void* unk18c;
};

struct Battle265F20ObjectBase
{
    u8 unk00[0x210];
};

class Battle265F20Object : public Battle265F20ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

class Battle265F20Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle265F20Object3Base
{
    u8 unk00[0xC];
};

class Battle265F20Object3 : public Battle265F20Object3Base
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_15EF90[];
extern u8 D_15EFB0[];
extern u8 D_15EFBC[];

void operator delete(void* object);

extern u8 D_15F5F0[];

class BattleModelObject;

void func_00271050(BattleModelObject* self);

extern u8 D_15EEF0[];

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00265F20(Battle265F20Object4* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EF90;
        self->unkd0 = (s32)D_15EFB0;
        self->unkd4 = (s32)D_15EFBC;
        operator delete(self->unk17c);
        self->unk17c = 0;
        Battle265F20Object* target = self->unk180;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        self->unk180 = 0;
        Battle265F20Object2* target2 = self->unk184;

        if (target2 != 0)
        {
            target2->func_slot10();
            self->unk184 = 0;
        }

        Battle265F20Object3* target3 = self->unk188;

        if (target3 != 0)
        {
            target3->func_slot08(1);
        }

        self->unk188 = 0;
        operator delete(self->unk18c);
        self->unk18c = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_15F5F0;
            func_00271050((BattleModelObject*)self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15EEF0;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266080);

struct Battle266270Object
{
    u8 unk00[0x58];
    s32 unk58;
};

void func_00266270(Battle266270Object* self, s32 value, s32 value2)
{
    if (value2 == 2)
    {
        resident_sound_play_at((ResidentSound*)g_sound, 0x255, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, 0);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002662B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266400);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266650);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002667D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266AE0);

struct Battle266C90Object
{
    u8 unk00[0x200];
    u8 unk200[1];
};

void func_002651E0(void* object0);

void func_002683E0(void* object0);

void func_00266C90(Battle266C90Object* self)
{
    func_002651E0(self);
    func_002683E0(((Battle266C90Object*)self)->unk200);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00266CC0);

struct Battle267810ObjectBits4
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle267810Object
{
    s32 unk00;
    union
    {
        u8 unk04;
        Battle267810ObjectBits4 unk04_bits;
    };
    u8 unk05[0x3];
    float unk08;
    float unk0c;
    float unk10;
    s32 unk14;
    u8 unk18[0xC8];
    s32 unke0;
};

void func_00267810(Battle267810Object* self, s32 value, s32 value2)
{
    self->unk00 = value;
    s32 state = D_1B6468->unk2c_bits.bit7 & 0xFF;

    switch (value2)
    {
        case 0:
            self->unk04_bits.bit0 = 1;
            break;
        case 1:
            self->unk04_bits.bit0 = 0;
            self->unk04_bits.bit1 = 0;

            if (state != 0)
            {
                self->unk08 = 180.0f;
                self->unk0c = 300.0f;
            }
            else
            {
                self->unk08 = 480.0f;
                self->unk0c = 480.0f;
            }

            break;
        case 2:
            self->unk04_bits.bit0 = 0;
            self->unk04_bits.bit1 = 1;

            if (state != 0)
            {
                self->unk08 = 24.0f;
                self->unk0c = 108.0f;
            }
            else
            {
                self->unk08 = 180.0f;
                self->unk0c = 300.0f;
            }

            break;
    }

    self->unk10 = 75.0f + 75.0f * resident_random_fraction();
    self->unke0 = 0;
    self->unk14 = 500;
    self->unk04_bits.bit2 = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00267990);

struct Battle267DE0Object2
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1D0];
    s32 unk47c;
    u8 unk480[0x68];
    s32 unk4e8;
};

struct Battle267DE0Object
{
    s32 unk00;
};

extern u8 D_15F2F0[];
extern u8 D_15F314[];
extern u8 D_15F350[];

void operator delete[](void* object);

extern u8 D_3E6690[];

extern s32 D_1B6490;
extern u8 D_15F0C0[];
extern u8 D_15F0E4[];
extern u8 D_15F120[];

struct Battle267EE0Object;

void* func_00267EE0(Battle267EE0Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00267DE0(Battle267DE0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F2F0;
        self->unk2a8 = (s32)D_15F314;
        self->unk47c = (s32)D_15F350;
        void* value4e8 = (void*)self->unk4e8;

        if (value4e8 != 0)
        {
            operator delete[](value4e8);
            self->unk4e8 = 0;
        }

        Battle267DE0Object* target = ((Battle267DE0Object*)D_3E6690);
        s32 state = 30;
    loop_4:

        if (target->unk00 == (s32)self)
        {
            target->unk00 = 0;
            D_1B6490--;
        }
        else
        {
            state--;
            target++;

            if (state > 0)
            {
                goto loop_4;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15F0C0;
            self->unk2a8 = (s32)D_15F0E4;
            self->unk47c = (s32)D_15F120;
            func_00267EE0((Battle267EE0Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle267EE0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x1BC];
    u8 unk290[24];
    s32 unk2a8;
};

extern u8 D_16F580[];
extern u8 D_16F5A4[];

void* func_003B5F70(void* object, s16 value);

extern u8 D_15F9B0[];
struct Battle2B0020Object2;

void* func_002B0020(Battle2B0020Object2* self, s16 value);

void func_00142C10(s32 value0, void* object1);

extern u8 D_15F5F0[];

void func_00271050(BattleModelObject* self);

extern u8 D_15EEF0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00267EE0(Battle267EE0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F580;
        self->unk2a8 = (s32)D_16F5A4;
        func_003B5F70(self->unk290, 0);

        if (self != 0)
        {
            self->unk00 = (s32)D_15F9B0;
            func_00142C10(self->unkd0, (void*)func_002B0020);
            self->unkd0 = 0;
            FlushCache(0);

            if (self != 0)
            {
                self->unk00 = (s32)D_15F5F0;
                func_00271050((BattleModelObject*)self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_15EEF0;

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

struct Battle267FE0Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1D0];
    s32 unk47c;
    u8 unk480[0x68];
    s32 unk4e8;
};

extern u8 D_15EFE0[];
extern u8 D_15F004[];
extern u8 D_15F040[];
extern u8 D_15F2F0[];
extern u8 D_15F314[];
extern u8 D_15F350[];

void operator delete[](void* object);

void func_0026B5B0(void* object0);

struct Battle2680B0Object;

void* func_002680B0(Battle2680B0Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00267FE0(Battle267FE0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EFE0;
        self->unk2a8 = (s32)D_15F004;
        self->unk47c = (s32)D_15F040;

        if (self != 0)
        {
            self->unk00 = (s32)D_15F2F0;
            self->unk2a8 = (s32)D_15F314;
            self->unk47c = (s32)D_15F350;
            void* value4e8 = (void*)self->unk4e8;

            if (value4e8 != 0)
            {
                operator delete[](value4e8);
                self->unk4e8 = 0;
            }

            func_0026B5B0(self);
            func_002680B0((Battle2680B0Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2680B0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x1BC];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1D0];
    s32 unk47c;
};

extern u8 D_15F0C0[];
extern u8 D_15F0E4[];
extern u8 D_15F120[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void* func_003B5F70(void* object, s16 value);

extern u8 D_15F9B0[];

void* func_002B0020(Battle2B0020Object2* self, s16 value);

void func_00142C10(s32 value0, void* object1);

extern u8 D_15F5F0[];

void func_00271050(BattleModelObject* self);

extern u8 D_15EEF0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002680B0(Battle2680B0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F0C0;
        self->unk2a8 = (s32)D_15F0E4;
        self->unk47c = (s32)D_15F120;

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70(self->unk290, 0);

            if (self != 0)
            {
                self->unk00 = (s32)D_15F9B0;
                func_00142C10(self->unkd0, (void*)func_002B0020);
                self->unkd0 = 0;
                FlushCache(0);

                if (self != 0)
                {
                    self->unk00 = (s32)D_15F5F0;
                    func_00271050((BattleModelObject*)self);

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15EEF0;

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
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002681E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002683E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00268550);

s32 func_00268640(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00268650);

struct Battle2686C0Object2;
struct Battle2686C0Object3;

struct Battle2686C0Object
{
    u8 unk00[0x290];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x38];
    Battle2686C0Object2* unk2d0;
    u8 unk2d4[0x7C];
    float unk350;
    u8 unk354[0x46];
    s8 unk39a;
    u8 unk39b[0x4];
    s8 unk39f;
    u8 unk3a0[0xE0];
    float unk480;
};

struct Battle2686C0Object2
{
    u8 unk00[0x30];
    Battle2686C0Object3* unk30;
};

struct Battle2686C0Object3
{
    u8 unk00[0x1C];
    float unk1c;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

s32 func_002686C0(Battle2686C0Object* self, void* object, s32 value)
{
    if (!func_003B31B0(self, object, value))
    {
        return 0;
    }

    s32 result = func_00243E90(D_1B6468->unk18->unkb4, self, 1, 2);

    if (result < 0)
    {
        return 0;
    }

    self->unk290 = 2;
    self->unk294 = result;
    self->unk480 = 1.1f * self->unk2d0->unk30->unk1c;
    self->unk39a = 1;
    self->unk350 = 30.0f;
    self->unk39f = 0;
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00268770);

struct Battle268940Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
};

extern u8 D_15F130[];
extern u8 D_15F150[];
extern u8 D_15F15C[];

void* func_00265F20(Battle265F20Object4* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00268940(Battle268940Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F130;
        self->unkd0 = (s32)D_15F150;
        self->unkd4 = (s32)D_15F15C;
        func_00265F20((Battle265F20Object4*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_002689C0);

void func_00268A70(void* object)
{
    func_002651E0(object);
}

struct Battle268A90Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
};

extern u8 D_15F180[];
extern u8 D_15F1A0[];
extern u8 D_15F1AC[];

void* func_00265F20(Battle265F20Object4* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00268A90(Battle268A90Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F180;
        self->unkd0 = (s32)D_15F1A0;
        self->unkd4 = (s32)D_15F1AC;
        func_00265F20((Battle265F20Object4*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle268B10Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
};

s32 func_00266080(void* object0);

extern u8 D_15F180[];

extern u8 D_15F1A0[];
extern u8 D_15F1AC[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00268B10(Battle268B10Object* self)
{
    func_00266080(self);
    self->unk00 = (s32)D_15F180;
    self->unkd0 = (s32)D_15F1A0;
    self->unkd4 = (s32)D_15F1AC;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00268B60);

void func_00268FB0(u8* self)
{
    *(u8*)(self + 0x64) = 1;
    *(volatile u32*)0x10009020 = 0;
    *(volatile u32*)0x10009030 = *(u32*)(self + 0x110);
    *(volatile u32*)0x1000E010 = 2;
    *(volatile u32*)0x10009000 = 0x105;
}

void func_00268FF0(void* object)
{
    func_4D00B0(object);
}

void func_00269010(s32 value)
{
    s32 state = value;

    if (value != 0)
    {
        state += 0x90;
    }

    resident_dma_queue_push((ResidentDmaQueue*)g_vif1_dma_queue, (DmaSubmission*)state);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00269040);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00269A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00269CD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_00269F70);

struct Battle26A490Object
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
    s32 unk90;
    u8 unk94[0x18];
    s32 unkac;
    u8 unkb0[0x64];
    void* unk114;
    u8 unk118[0x4];
    void* unk11c;
    u8 unk120[0x440];
    s32 unk560;
};

extern u8 D_15F1D0[];
extern u8 D_15F244[];
extern u8 D_15F254[];

void operator delete[](void* object);

extern s32 D_1B6498;

extern u8 D_178A90[];
extern u8 D_15BCE0[];
extern u8 D_15BCB0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0026A490(Battle26A490Object* self, s16 value)
{
    s32 state;

    if (self != 0)
    {
        self->unk00 = (s32)D_15F1D0;
        self->unk90 = (s32)D_15F244;
        self->unkac = (s32)D_15F254;
        operator delete[](self->unk114);
        self->unk114 = 0;
        operator delete[](self->unk11c);
        self->unk11c = 0;
        s32 value560 = self->unk560;

        if (value560 != -1)
        {
            resident_sound_stop((ResidentSound*)g_sound, value560, 0);
        }

        D_1B6498--;

        if (self != 0)
        {
            self->unk00 = (s32)D_178A90;
            s32 value8c = self->unk8c;
            s32 state2 = g_active_layer_mask;
            state = ~value8c;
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

struct Battle26A5E0Object
{
    s32 unk00;
    u8 unk04[0xB];
    s8 unk0f;
    u8 unk10[0x50];
    s8 unk60;
    s8 unk61;
    u8 unk62[0x1];
    s8 unk63;
    u8 unk64[0x1];
    s8 unk65;
    s8 unk66;
    u8 unk67[0x1];
    s8 unk68;
    s8 unk69;
    s16 unk6a;
    s16 unk6c;
    u8 unk6e[0x12];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    s32 unk8c;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    s32 unka0;
    float unka4;
    s8 unka8;
    s8 unka9;
    u8 unkaa[0x2];
    s32 unkac;
    u8 unkb0[0x64];
    s32 unk114;
    u8 unk118[0x4];
    s32 unk11c;
    u8 unk120[0x398];
    float unk4b8;
    float unk4bc;
    float unk4c0;
    float unk4c4;
    u8 unk4c8[0x8];
    float unk4d0;
    u8 unk4d4[0x8C];
    s32 unk560;
    u8 unk564[0x6];
    s8 unk56a;
};

void func_004E0FC0(void* object0);

extern u8 D_178A90[];
extern u8 D_15BC70[];
extern u8 D_16F670[];
extern u8 D_15F1D0[];
extern u8 D_15F244[];
extern u8 D_15F254[];

void* operator new[](u32 size, s32 value);

extern s32 D_1B6498;

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0026A5E0(Battle26A5E0Object* self)
{
    func_004E0FC0(self);
    self->unk00 = (s32)D_178A90;
    self->unk60 = 0;
    self->unk61 = 0;
    self->unk63 = 0;
    self->unk66 = 0;
    self->unk68 = 0;
    self->unk69 = 0;
    self->unk6a = 0x10;
    self->unk6c = 1;
    self->unk80 = 0;
    self->unk88 = 0;
    self->unk8c = 0;
    self->unk0f = 2;
    self->unk90 = (s32)D_15BC70;
    self->unkac = (s32)D_16F670;
    self->unk94 = -1;
    self->unk98 = -1;
    self->unk9c = 0;
    self->unka0 = 0;
    self->unka4 = -1.0f;
    self->unka8 = 0;
    self->unka9 = 0;
    self->unk00 = (s32)D_15F1D0;
    self->unk90 = (s32)D_15F244;
    self->unkac = (s32)D_15F254;
    self->unk6c = 0x4000;
    self->unk65 = 0;
    self->unk6a = 0x400;
    self->unk114 = (s32)operator new[](0x1400, 0);
    self->unk11c = (s32)operator new[](0x400, 0);
    self->unk4b8 = resident_random_fraction();
    self->unk4bc = resident_random_fraction();

    if (D_1B6468->unk68->unk08 & 1)
    {
        self->unk4c0 = 4.0f;
        self->unk4d0 = 2.25f;
    }
    else
    {
        self->unk4c0 = 4.0f;
        self->unk4d0 = 3.0f;
    }

    self->unk4c4 = 4.0f;
    self->unk56a = 1;
    D_1B6498++;
    self->unk560 = -1;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026A760);

struct Battle26A770Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x494];
    float unk4f0;
    u8 unk4f4[0x4];
    s32 unk4f8;
};

float func_00233A30(void* object0, void* object1);

void func_0026A770(Battle26A770Object* self, void* object, s32 value)
{
    if (value == 1)
    {
        self->unk4f8++;

        if (self->unk4f8 >= 5)
        {
            void* valuef0 = D_1B6468->unk68->unkf0;

            if (valuef0 != 0)
            {
                func_00233A30(valuef0, object);
            }
        }
    }

    if (self->unk4f0 <= 0.0f)
    {
        resident_sound_play_at((ResidentSound*)g_sound, 0x255, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, 0);
        self->unk4f0 = 6.0f;
    }
}

struct Battle26A810Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x464];
    u8 unk4c0[52];
    float unk4f4;
};

void func_0026A810(Battle26A810Object* self)
{
    FieldVec4A vector;
    vu0_length_xyz(&vector, self->unk4c0);

    if (!(vector.x <= 200.0f) && self->unk4f4 < 0.0f)
    {
        s32 value58 = self->unk58;
        resident_sound_play_at((ResidentSound*)g_sound, 0x256, (ResidentSoundEmitter*)value58, 0, 0, 0x7F, 0);
        self->unk4f4 = 6.0f;
    }
}

struct Battle26A8C0Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x468];
    float unk4c4;
    u8 unk4c8[0x2C];
    float unk4f4;
};

void func_0026A8C0(Battle26A8C0Object* self)
{
    if (self->unk4c4 <= -200.0f && self->unk4f4 < 0.0f)
    {
        resident_sound_play_at((ResidentSound*)g_sound, 0x256, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, 0);
        self->unk4f4 = 6.0f;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026A940);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026AE10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026AEA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026B080);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026B270);

void func_0026B5A0(void* object)
{
}

struct Battle26B5B0Object
{
    s32 unk00;
};

extern u8 D_3E6690[];
extern s32 D_1B6490;

void func_0026B5B0(void* self)
{
    Battle26B5B0Object* target;
    s32 state = 30;
    target = ((Battle26B5B0Object*)D_3E6690);

    do
    {
        if (target->unk00 == (s32)self)
        {
            target->unk00 = 0;
            D_1B6490--;
            return;
        }

        state--;
        target++;
    } while (state > 0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026B600);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026B710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026BD50);

void func_0026C720(void* object)
{
}

void func_0026C730(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026C740);

struct Battle26C840Object
{
    u8 unk00[0x490];
    u8 unk490;
};

void func_0026BD50(void* object0);

void func_0026C740(void* object0);

void func_00268550(void* object0);

void func_0026C840(Battle26C840Object* self)
{
    func_0026BD50(self);
    func_0026C740(self);

    if (self->unk490 & 1)
    {
        func_00268550(self);
    }
}

void func_0026C840(Battle26C840Object* self);

void func_0026C890(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_0026C840((Battle26C840Object*)self);
    ee_restore_stack(stack);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026C8D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026CB40);

struct Battle26CCA0Object
{
    s32 unk00;
    u8 unk04[0x14];
};

extern s32 D_1B6490;
extern u8 D_3E6704[];

void func_0026CCA0()
{
    D_1B6490 = 0;
    s32 state = 0x1D;
    Battle26CCA0Object* target = ((Battle26CCA0Object*)D_3E6704);

    do
    {
        *(s32*)((u8*)target) = 0;
        *(s32*)((u8*)target - 4) = 0;
        state -= 6;
        *(s32*)((u8*)target - 8) = 0;
        *(s32*)((u8*)target - 0xC) = 0;
        *(s32*)((u8*)target - 0x10) = 0;
        *(s32*)((u8*)target - 20) = 0;
        target--;
    } while (state >= 0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026CCE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026CDF0);

class Battle26D2F0Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual s32 func_slot94(s32 value0, s32 value1);

    u8 unk04[0x566];
    s8 unk56a;
};

struct Battle26D2F0Object2
{
    u8 unk00[0x134];
    Battle26D2F0Object* unk134;
};

s32 func_0026DE60(void* object0, void* object1);

void* func_0026A5E0(Battle26A5E0Object* self);

s32 func_0026D2F0(Battle26D2F0Object2* self, void* object, s32 value)
{
    if (func_0026DE60(self, object) == 0)
    {
        return 0;
    }

    Battle26D2F0Object* target3 = (Battle26D2F0Object*)operator new(0x570, 0);

    if (target3 != 0)
    {
        target3 = (Battle26D2F0Object*)func_0026A5E0((Battle26A5E0Object*)target3);
    }

    self->unk134 = target3;
    Battle26D2F0Object* target = self->unk134;

    if (target != 0)
    {
        if (target->func_slot94((s32)object, value) != 0)
        {
            self->unk134->unk56a = 0;
            return 1;
        }

        Battle26D2F0Object* target2 = self->unk134;

        if (target2 != 0)
        {
            target2->func_slot08(1);
        }

        self->unk134 = 0;
        return 0;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026D3E0);

struct Battle26D6A0Object
{
    u8 unk00[0x64];
    s8 unk64;
    u8 unk65[0x4F];
    s32 unkb4;
    s32 unkb8;
};

void func_0026D6A0(Battle26D6A0Object* self)
{
    self->unk64 = 1;
    *(s32*)0x10009020 = self->unkb8;
    *(s32*)0x10009010 = resident_packet_get_address((void*)self->unkb4);
    *(s32*)0x1000E010 = 2;
    *(s32*)0x10009000 = 0x101;
}

void func_0026D6F0(void* object)
{
    func_4D00B0(object);
}

void func_0026D710(s32 value)
{
    s32 state = value;

    if (value != 0)
    {
        state += 0x90;
    }

    resident_dma_queue_push((ResidentDmaQueue*)g_vif1_dma_queue, (DmaSubmission*)state);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026D740);

class Battle26DD20Object;

struct Battle26DD20Object2
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
    s32 unk90;
    u8 unk94[0x18];
    s32 unkac;
    u8 unkb0[0x4];
    Battle26DD20Object* unkb4;
};

struct Battle26DD20ObjectBase
{
    u8 unk00[0x18];
};

class Battle26DD20Object : public Battle26DD20ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_15F490[];
extern u8 D_15F504[];
extern u8 D_15F514[];
extern u8 D_178A90[];
extern u8 D_15BCE0[];
extern u8 D_15BCB0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0026DD20(Battle26DD20Object2* self, s16 value)
{
    s32 state;

    if (self != 0)
    {
        self->unk00 = (s32)D_15F490;
        self->unk90 = (s32)D_15F504;
        self->unkac = (s32)D_15F514;
        Battle26DD20Object* target = self->unkb4;

        if (target != 0 && target != 0)
        {
            target->func_slot08(1);
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_178A90;
            s32 value8c = self->unk8c;
            s32 state2 = g_active_layer_mask;
            state = ~value8c;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0025DFE0", func_0026DE60);
