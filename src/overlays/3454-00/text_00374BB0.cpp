#include "include_asm.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/3454-00/battle_script.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/battle_data.h"
#include "main/resident_data.h"
#include "main/main.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/object.h"
#include "main/sound.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/lib/system_settings.h"
#include "overlays/lib/grid_emitter.h"
#include "ee.h"
#include "main/utility.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/quaternion.h"
#include "overlays/3454-00/battle_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/palette_blend_vu0.h"
#include "vu0.h"
#include "overlays/3454-00/battle_vectors.h"
#include "overlays/3454-00/battle_random.h"
#include "overlays/lib/light_inlines.h"
#include "overlays/lib/animation.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/scene.h"
#include "overlays/boot/boot.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/3454-00/battle_vu0_steps.h"
#include "overlays/lib/segment_vu0.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_trophies.h"
#include "sdk/main/libc_guess_0013A4C0.h"

struct Battle3776F0Object2;

void func_003776F0(void* self, Battle3776F0Object2* object, u32 value, void* object2, u32 value2);

struct Battle3B41F0Object2;

extern u8 D_16F5E0[];
extern u8 D_16F600[];

struct Battle3B5F70Object;

void* func_003B5F70(Battle3B5F70Object* self, s16 value);

class BattleEnemyActor;

struct BattlePartSet;

class FieldVec4A;

struct Battle3C9480Object4;

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

struct Battle374BB0Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1F0];
    s32 unk49c;
};

extern u8 D_16BA60[];
extern u8 D_16BA84[];
extern u8 D_16BAC8[];
extern u8 D_16BE80[];
extern u8 D_16BEA4[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

struct Battle2AEB40Object;

void* func_002AEB40(Battle2AEB40Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00374BB0(Battle374BB0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BA60;
        self->unk2a8 = (s32)D_16BA84;
        self->unk49c = (s32)D_16BAC8;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BE80;
            self->unk2a8 = (s32)D_16BEA4;

            if (self != 0)
            {
                self->unk00 = (s32)D_16F580;
                self->unk2a8 = (s32)D_16F5A4;
                func_003B5F70((Battle3B5F70Object*)self->unk290, 0);
                func_002AEB40((Battle2AEB40Object*)self, 0);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle374C70Object3;

struct Battle374C70Object2
{
    u8 unk00[0x78];
    Battle374C70Object3* unk78[47];
    s32 unk134;
    s32 unk138;

    s32 get_unk138() const
    {
        return unk138;
    }

};

struct Battle374C70Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;

    float get_unk520() const
    {
        return unk520;
    }

    u8 unk524[0x174];
    float unk698;
};

class Battle374C70Object4
{
public:
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
    float unk10;
    float unk14;
    u8 unk18;
    u8 unk19[0x3];

    virtual void func_slot08(s32 value0, s32 value1);
};

struct BattleActor;

u8 func_0028FDF0(BattleActor* self, void* object);

void func_00374C70(Battle374C70Object4* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    Battle374C70Object2* target2 = (Battle374C70Object2*)D_1B6468->unk18->unk70;
    s32 state = target2->unk134 + target2->get_unk138();
    s32 state2 = 0;

    while (state2 < state)
    {
        Battle374C70Object3* target = target2->unk78[state2];

        if (target != 0)
        {
            if (self->unk18 != 1 || (func_0028FDF0((BattleActor*)target, 0) & 0xFF) != 1)
            {
                if (self->unk18 != 2 || func_0028FDF0((BattleActor*)target, 0) != 0)
                {
                    vector2 = target->unk60;
                    float top;
                    float low;
                    float y;
                    top = self->unk04;
                    low = self->unk14;
                    y = vector2.y;
                    low = top - low;

                    if (low <= y)
                    {
                        low = target->unk698;
                        y -= low;

                        if (!(top < y))
                        {
                            clear_vector((LibVector4*)&vector);
                            vector.x = vector2.x - self->unk00;
                            vector.z = vector2.z - self->unk08;
                            float result = vector_length(&vector);

                            if (result < self->unk10 + target->get_unk520())
                            {
                                float scale = 1.0f / result;
                                vector.x *= scale;
                                vector.y *= scale;
                                vector.z *= scale;
                                vector.w *= scale;
                                vector3 = vector;
                                self->func_slot08((s32)target, (s32)&vector);
                            }
                        }
                    }
                }
            }
        }

        state2++;
    }
}

u8 func_00291010(BattleActor* self);

struct BattleObjectB84;

u8 func_00290FD0(const BattleObjectB84* object);

s32 func_00290C30(BattleActor* self);

struct Battle29E210Object;
struct Battle29E210Object2;

void func_0029E210(BattleActor* self, s32 value, s32 value2, s32 value3, Battle29E210Object* object, s32 value4, Battle29E210Object2* object2, s32 value5, u8 value6);

struct BattleScript;

void func_0037BD80(BattleScript* self, s32 value);

void func_00374E50(s32 value, BattleActor* object, s32 value2, s32 value3, void* object2, s32 value4, void* object3)
{
    if (object != 0 && !func_00291010(object) && !func_00290FD0((const BattleObjectB84*)object) && func_00290C30(object) == 0)
    {
        s32 state2 = value2 > 0;
        state2 |= value3 > 0 ? 2 : 0;
        value2 += 0x1014;
        value3 += 0x39F;

        if (value2 > 0x196B3)
        {
            value2 = 0x196B3;
        }

        if (value3 > 0x18A3E)
        {
            value3 = 0x18A3E;
        }

        if (value2 < -0x1768B)
        {
            value2 = -0x1768B;
        }

        if (value3 < -0x18300)
        {
            value3 = -0x18300;
        }

        BattleTrophies* valuef0 = (BattleTrophies*)D_1B6468->unk68->unkf0;

        if (object3 != 0 && func_0028FDF0(object, 0) != 0 && func_0028FDF0((BattleActor*)object3, 0) == 0 && valuef0 != 0)
        {
            func_00234610(valuef0, value2 - 0x1014, value3 - 0x39F, 4, 0, (BattleActor*)object3, object, &object->position, object->unk543_bits.bit5 != 0);
        }

        func_0029E210(object, value2 - 0x1014, value3 - 0x39F, state2, (Battle29E210Object*)object2, value4, 0, 1, 1);

        if (func_0028FDF0(object, 0) != 0 && object3 != 0)
        {
            object->unk543_bits.bit5 = 0;
        }

        if (func_0028FDF0(object, 0) == 0 && valuef0 != 0)
        {
            func_00234440(valuef0, object, value2 - 0x1014, value3 - 0x39F, 0);
        }

        BattleScript* target = (BattleScript*)D_1B6468->unk18->unk114;
        target->unk04 = object;
        func_0037BD80(target, value2 - 0x1014 + (value3 - 0x39F));
        D_1B6468->unk18->unk118 = (BattleData_18_118*)D_1B6468->get_unk18()->unk114->unk08;
    }
}

/** @brief Destroy the object. */
BattleClass16BE10::~BattleClass16BE10()
{
}

struct Battle375240ObjectBase
{
    u8 unk00[0xD0];
};

struct Battle375240ObjectBased0
{
    u8 unkd0[0x150];
    u8 unk220[1];
};

struct Battle375240Object : public Battle375240ObjectBase, public Battle375240ObjectBased0
{
};

void func_00375240(Battle375240Object* self, void* object, void* object2)
{
    func_003776F0(self->unk220, (Battle3776F0Object2*)(Battle375240ObjectBased0*)self, (u32)object, object2, 0);
}

void func_00375280(u8* receiver, void* value1, void* value2, void* value3)
{
    u8* adjusted = receiver;

    if (adjusted != 0) {
        adjusted = adjusted + 0xD0;
    }

    func_003776F0(receiver + 0x220, (Battle3776F0Object2*)adjusted, (u32)value1, value2, 1);
}

/** @brief Destroy the object. */
BattleClass16BDA0::~BattleClass16BDA0()
{
}

class Battle375380Object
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

    virtual void func_slot64(s32 value0, s32 value1);

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual s32 func_slot74(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
    u8 unk4a0[0x4];
    s32 unk4a4;
    s32 unk4a8;
    u8 unk4ac[0x4];
    s32 unk4b0;
};

void* func_003B3430(void* object0);

extern u8 D_15EEC0[];
extern u8 D_16BD20[];
extern u8 D_16BD44[];
extern u8 D_16BD88[];
struct BattleIndexedData;

s32 func_001F24C0(BattleIndexedData* self, s32 index);

struct Battle375380ObjectLayout
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
    u8 unk4a0[0x4];
    s32 unk4a4;
    s32 unk4a8;
    u8 unk4ac[0x4];
    s32 unk4b0;
    u8 unk4b4[0xC];
};

struct Battle375380ObjectLayoutInit : Battle375380ObjectLayout
{
    Battle375380ObjectLayoutInit()
    {
        func_003B3430(this);
    }

    ~Battle375380ObjectLayoutInit();
};

struct Battle375380ObjectLayoutMade : Battle375380ObjectLayoutInit
{
    Battle375380ObjectLayoutMade()
    {
        unk478 = 1;
        unk479 = 1;
        unk00 = (s32)D_16BE80;
        unk2a8 = (s32)D_16BEA4;
        unk49c = (s32)D_15EEC0;
        unk498 = 2;
        unk00 = (s32)D_16BD20;
        unk2a8 = (s32)D_16BD44;
        unk49c = (s32)D_16BD88;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00375380(BattleScript* self, s32 value, s32 value2, s32 value3)
{
    s32 result;
    s32 state3;
    Battle375380Object* target = (Battle375380Object*)new (0) Battle375380ObjectLayoutMade;

    if (target != 0)
    {
        state3 = 0;

        switch (value % 3)
        {
            case 0:
                result = func_001F24C0(self->unk00, 0x16);
                break;
            case 1:
                result = func_001F24C0(self->unk00, 0x17);
                break;
            case 2:
                result = func_001F24C0(self->unk00, 0x18);
                break;
        }

        s32 state2 = value / 3;

        switch (state2)
        {
            case 0:
                state3 = 0x80FF0F0B;
                break;
            case 1:
            case 2:
                state3 = 0x80FF0FFF;
                break;
        }

        if (target->func_slot74(func_001F24C0(self->unk00, 0x15), result, (s32)self->unk04, value % 3, state2) != 0)
        {
            target->func_slot64(state3, state3);
            target->unk4a4 = value2;
            target->unk4a8 = value3;
            target->unk4b0 = (s32)self->unk08;
            resident_sound_play_at(g_sound, 440, self->unk04->sound_emitter, 0, 0, 0x7F, 0);
            return;
        }

        if (target != 0)
        {
            target->func_slot08(1);
        }
    }
}

struct Battle375600Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1F0];
    s32 unk49c;
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00375600(Battle375600Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BD20;
        self->unk2a8 = (s32)D_16BD44;
        self->unk49c = (s32)D_16BD88;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BE80;
            self->unk2a8 = (s32)D_16BEA4;

            if (self != 0)
            {
                self->unk00 = (s32)D_16F580;
                self->unk2a8 = (s32)D_16F5A4;
                func_003B5F70((Battle3B5F70Object*)self->unk290, 0);
                func_002AEB40((Battle2AEB40Object*)self, 0);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle3756C0Object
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

    virtual void func_slot64(s32 value0, s32 value1);

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual s32 func_slot74(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
    u8 unk4a0[0x4];
    s32 unk4a4;
    s32 unk4a8;
    u8 unk4ac[0x4];
    s32 unk4b0;
};

extern u8 D_16BCA0[];
extern u8 D_16BCC4[];
extern u8 D_16BD08[];

struct Battle3756C0ObjectLayout
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
    u8 unk4a0[0x4];
    s32 unk4a4;
    s32 unk4a8;
    u8 unk4ac[0x4];
    s32 unk4b0;
    u8 unk4b4[0xC];
};

struct Battle3756C0ObjectLayoutInit : Battle3756C0ObjectLayout
{
    Battle3756C0ObjectLayoutInit()
    {
        func_003B3430(this);
    }

    ~Battle3756C0ObjectLayoutInit();
};

struct Battle3756C0ObjectLayoutMade : Battle3756C0ObjectLayoutInit
{
    Battle3756C0ObjectLayoutMade()
    {
        unk478 = 1;
        unk479 = 1;
        unk00 = (s32)D_16BE80;
        unk2a8 = (s32)D_16BEA4;
        unk49c = (s32)D_15EEC0;
        unk498 = 2;
        unk00 = (s32)D_16BD20;
        unk2a8 = (s32)D_16BD44;
        unk49c = (s32)D_16BD88;
        unk00 = (s32)D_16BCA0;
        unk2a8 = (s32)D_16BCC4;
        unk49c = (s32)D_16BD08;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_003756C0(BattleScript* self, s32 value, s32 value2, s32 value3)
{
    s32 state5;
    s32 state6;
    s32 state4;
    s32 state3;
    s32 result;
    state5 = state6;
    Battle3756C0Object* target = (Battle3756C0Object*)new (0) Battle3756C0ObjectLayoutMade;

    if (target != 0)
    {
        state4 = 0;
        state3 = 0;

        switch (value % 3)
        {
            case 0:
                result = func_001F24C0(self->unk00, 0x1A);
                state5 = result;
                break;
            case 1:
                result = func_001F24C0(self->unk00, 0x1B);
                state5 = result;
                break;
            case 2:
                result = func_001F24C0(self->unk00, 0x1C);
                state5 = result;
                break;
        }

        s32 state2 = value / 3;

        switch (state2)
        {
            case 0:
                state4 = 0x80FF0F0B;
                state3 = 0x80FF413D;
                break;
            case 1:
                state4 = 0x800F0FFF;
                state3 = 0x803D41FF;
                break;
            case 2:
                state4 = 0x80FF0FFF;
                state3 = 0x80FF41FF;
                break;
        }

        if (target->func_slot74(func_001F24C0(self->unk00, 0x19), state5, (s32)self->unk04, value % 3, state2) != 0)
        {
            target->func_slot64(state4, state3);
            target->unk4a4 = value2;
            target->unk4a8 = value3;
            target->unk4b0 = (s32)self->unk08;
            resident_sound_play_at(g_sound, 490, self->unk04->sound_emitter, 0, 0, 0x7F, 0);
            return;
        }

        if (target != 0)
        {
            target->func_slot08(1);
        }
    }
}

struct Battle375980Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1F0];
    s32 unk49c;
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00375980(Battle375980Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BCA0;
        self->unk2a8 = (s32)D_16BCC4;
        self->unk49c = (s32)D_16BD08;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BD20;
            self->unk2a8 = (s32)D_16BD44;
            self->unk49c = (s32)D_16BD88;

            if (self != 0)
            {
                self->unk00 = (s32)D_16BE80;
                self->unk2a8 = (s32)D_16BEA4;

                if (self != 0)
                {
                    self->unk00 = (s32)D_16F580;
                    self->unk2a8 = (s32)D_16F5A4;
                    func_003B5F70((Battle3B5F70Object*)self->unk290, 0);
                    func_002AEB40((Battle2AEB40Object*)self, 0);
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

class Battle375A70Object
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

    virtual s32 func_slot74(s32 value0, s32 value1, void* value2, s32 value3, s32 value4);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
};

struct Battle375A70ObjectLayout
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
    u8 unk47a[0x1E];
    s8 unk498;
    u8 unk499[0x3];
    s32 unk49c;
    u8 unk4a0[0x10];
};

struct Battle375A70ObjectLayoutInit : Battle375A70ObjectLayout
{
    Battle375A70ObjectLayoutInit()
    {
        func_003B3430(this);
    }

    ~Battle375A70ObjectLayoutInit();
};

struct Battle375A70ObjectLayoutMade : Battle375A70ObjectLayoutInit
{
    Battle375A70ObjectLayoutMade()
    {
        unk478 = 1;
        unk479 = 1;
        unk00 = (s32)D_16BE80;
        unk2a8 = (s32)D_16BEA4;
        unk49c = (s32)D_15EEC0;
        unk498 = 2;
        unk00 = (s32)D_16BA60;
        unk2a8 = (s32)D_16BA84;
        unk49c = (s32)D_16BAC8;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00375A70(BattleScript* self, s32 value)
{
    s32 state2;
    s32 result;
    s32 state = state2;
    Battle375A70Object* target = (Battle375A70Object*)new (0) Battle375A70ObjectLayoutMade;

    if (target != 0)
    {
        switch (value)
        {
            case 0:
                result = func_001F24C0(self->unk00, 30);
                state = result;
                break;
            case 1:
                result = func_001F24C0(self->unk00, 0x1F);
                state = result;
                break;
            case 2:
                result = func_001F24C0(self->unk00, 0x20);
                state = result;
                break;
            case 3:
                result = func_001F24C0(self->unk00, 30);
                state = result;
                break;
            case 4:
                result = func_001F24C0(self->unk00, 0x1F);
                state = result;
                break;
            case 5:
                result = func_001F24C0(self->unk00, 0x20);
                state = result;
                break;
        }

        if (target->func_slot74(func_001F24C0(self->unk00, 0x1D), state, self->unk04, value % 3, value / 3) != 0)
        {
            resident_sound_play_at(g_sound, 0x1B9, self->unk04->sound_emitter, 0, 0, 0x7F, 0);
            return;
        }

        if (target != 0)
        {
            target->func_slot08(1);
        }
    }
}

class Battle375C80Object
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

    virtual s32 func_slot7C(s32 value0, void* value1);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1D0];
    s32 unk47c;
    u8 unk480[0x64];
    s32 unk4e4;
    u8 unk4e8[0x8];
    float unk4f0;
    float unk4f4;
    s32 unk4f8;
};

class Battle375C80Object2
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

    virtual s32 func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
};

struct Battle375C80Object3
{
    u8 unk00[0x8];
    float unk08;
    u8 unk0c[0xC];
    float unk18;
    u8 unk1c[0xC];
    float unk28;
};

s32 func_00100AC0(u32 value0, s32 value1);

struct Battle26AEA0Object;
struct FieldVec4A;

void func_0026AEA0(Battle26AEA0Object* self, const FieldVec4A* position, const FieldVec4A* velocity, float speed);

static inline FieldVec4A add_to(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x += other.x;
    vector.y += other.y;
    vector.z += other.z;
    return vector;
}

static inline FieldVec4A scaled(const FieldVec4A& vector, float scale)
{
    FieldVec4A result = vector;
    return scale_vector(result, scale);
}

/**
 * @brief Read the vertical axis of the first pad's right stick.
 * @param pads Pads.
 * @return Axis, or zero while the sticks are disabled.
 */
static inline s32 get_right_stick_y(const BattlePads* pads)
{
    if (pads->pads[0].sticks_disabled != 0)
    {
        return 0;
    }

    return pads->pads[0].right_y;
}

void func_00375C80(BattleScript* value, BattleActor* value2, s32 value3)
{
    FieldVec4A vector;
    FieldVec4A direction;
    float* depth;
    float* height;
    FieldVec4A moved;
    Battle375C80Object* target = (Battle375C80Object*)new (0) BattleClass15F270;
    vector = value2->position;
    vector.y -= 100.0f;
    Battle375C80Object2* bone = (Battle375C80Object2*)value2->sound_emitter;

    if (bone->unk61 == 0)
    {
        bone->func_slot60();
    }

    Battle375C80Object3* matrix = (Battle375C80Object3*)bone->func_slot64();
    height = &direction.y;
    depth = &direction.z;
    direction.x = matrix->unk08;
    *height = matrix->unk18;
    *depth = matrix->unk28;
    FieldVec4A step = scaled(direction, 150.0f);
    moved = add_to(vector, step);
    float angle = 31.415928f * get_right_stick_y(D_1B6468->pads) / -80.0f;
    *height -= 0.2f;
    direction.x *= 1500.0f;
    *height *= 1500.0f;
    *depth *= 1500.0f;
    direction.w *= 1500.0f;
    FieldVec4A velocity = direction;

    if (target != 0)
    {
        if (target->func_slot7C(0, value2) != 0)
        {
            func_0026AEA0((Battle26AEA0Object*)target, (const FieldVec4A*)&vector, (const FieldVec4A*)&direction, angle);
            target->unk4e4 = value->unk08->func_slotA4();
        }
        else if (target != 0)
        {
            target->func_slot08(1);
        }
    }
}

struct Battle292EA0Object2;

void func_00292EA0(Battle292EA0Object2* self, s32 value);

class Battle294AA0Object3;

void func_00294AA0(Battle294AA0Object3* self, bool force, bool scripted);

struct Battle376050Object7
{
    u8 unk00[0x290];
    u8 unk290[488];
    s8 unk478;
    u8 unk479[0x7];
    FieldVec4A unk480;
    float unk490;
    float unk494;
    u8 unk498[0x8];
    s8 unk4a0;
    u8 unk4a1[0x3];
    s32 unk4a4;
};

void func_00375F30(Battle376050Object7* self, void* object)
{
    if (self->unk4a4 == 0)
    {
        func_00292EA0((Battle292EA0Object2*)object, 0);
        BattleScript* target = (BattleScript*)D_1B6468->unk18->unk114;
        *(s32*)&target->unk04 = (s32)object;
        func_0037BD80(target, 0);
        return;
    }

    func_00294AA0((Battle294AA0Object3*)object, 0, 0);
}

struct Battle375FA0ObjectBase
{
    u8 unk00[0x290];
};

struct Battle375FA0ObjectBase290
{
    u8 unk290[0xD8];
    float unk368;
    u8 unk36c[0x3D];
    u8 unk3a9;
    u8 unk3aa[0xB6];
    u8 unk460[32];
    u8 unk480[32];
    u8 unk4a0;
};

struct Battle375FA0Object : public Battle375FA0ObjectBase, public Battle375FA0ObjectBase290
{
};

class Battle3B2750Object11;

void func_003B2750(Battle3B2750Object11* self);

struct Battle377550Object3;

struct Battle377550Object4;

void func_00377550(Battle377550Object3* self, Battle377550Object4* object);

void func_00374C70(Battle374C70Object4* self);

void func_00375FA0(Battle375FA0Object* self)
{
    func_003B2750((Battle3B2750Object11*)self);

    if (D_1B6468->unk68->unk02 == 0)
    {
        if (self->unk3a9 == 0)
        {
            func_00377550((Battle377550Object3*)self->unk460, (Battle377550Object4*)(Battle375FA0ObjectBase290*)self);
        }
    }

    if (D_1B6468->unk68->unk02 == 0 && self->unk3a9 == 0 && self->unk4a0 == 0 && !(self->unk368 <= 12.0f))
    {
        self->unk4a0 = 1;
        func_00374C70((Battle374C70Object4*)self->unk480);
    }
}

struct Battle376050Object8
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle376050Object
{
    u8 unk00[0x270];
    FieldVec4A unk270;
};

struct Battle376050Object2
{
    u8 unk00[0x270];
    FieldVec4A unk270;
    FieldVec4A unk280;
};

struct Battle376050Object3
{
    u8 unk00[0x270];
    FieldVec4A unk270;
    FieldVec4A unk280;
};

class Battle376050Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108(void* value0, void* value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xE8];
    FieldVec4A unk910;
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0x34];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
    u8 unk9c0[32];
    float unk9e0;
    float unk9e4;
};

struct Battle376050Object5
{
    FieldVec4A unk00;
    u8 unk10[32];
    float unk30;
    float unk34;
};

struct Battle376050Object9
{
    u8 unk00[0x10];
};

struct Battle376050Object6
{
    Battle376050Object9 unk00[1];
};

struct Battle377190Object;
struct Battle377190Object2;

u8 func_00377190(Battle377190Object* self, void* object, s32 value, Battle377190Object2* object2);

extern float D_3DDD90[];
extern float D_3DDDA0[];

u32 func_003B5C90(u8* object, u8 index);

struct Battle3977D0Object;

void* func_003977D0(Battle3977D0Object* self);

struct Battle39B040Object2;

void func_0039B040(Battle39B040Object2* self, s16 value, s32 value2);

extern float D_3DDE00[];
struct Battle3AE210Object;

void func_003AE210(Battle3AE210Object* self, u32 value, u32 value2, float amount, float amount2, float amount3);

extern FieldVec4A D_3DDD30[];
extern u8 D_3DDD60[];

struct Battle243E90Object3;

s32 func_00243E90(Battle243E90Object3* self, void* object, s32 value, s32 value2);

s32 func_00376050(Battle376050Object7* value, s32 value2, s32 value3, Battle376050Object8* value4, s32 value5, s32 value6)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    FieldVec4A vector5;
    FieldVec4A vector6;
    FieldVec4A vector7;
    s32 state;
    value->unk478 = 0;

    if (func_00377190((Battle377190Object*)value, (void*)value2, value3, (Battle377190Object2*)value4) == 0)
    {
        return 0;
    }

    value->unk4a0 = 0;
    vector = value4->unk60;
    float a;
    float b;
    b = D_3DDDA0[value5];
    a = D_3DDD90[value5];
    value->unk480 = vector;
    value->unk490 = a;
    value->unk494 = b;
    value->unk4a4 = value6;

    if (value6 == 1)
    {
        Battle376050Object* target = (Battle376050Object*)func_003B5C90((u8*)value->unk290, 0);
        vector3.x = 10.0f;
        vector3.y = 50.0f;
        vector3.z = 0.0f;
        vector3.w = 0.0f;

        if (target != 0)
        {
            vector2.x = 192.0f;
            vector2.y = 110.0f;
            vector2.z = 11.0f;
            vector2.w = 115.0f;
            target->unk270 = vector2;
        }

        Battle376050Object2* target2 = (Battle376050Object2*)func_003B5C90((u8*)value->unk290, 1);

        if (target2 != 0)
        {
            vector2.x = 98.0f;
            vector2.y = 55.0f;
            vector2.z = 6.0f;
            vector2.w = 115.0f;
            target2->unk270 = vector2;
            target2->unk280 = vector3;
        }

        Battle376050Object3* target3 = (Battle376050Object3*)func_003B5C90((u8*)value->unk290, 2);

        if (target3 != 0)
        {
            vector2.x = 73.0f;
            vector2.y = 57.0f;
            vector2.z = 11.0f;
            vector2.w = 115.0f;
            target3->unk270 = vector2;
            target3->unk280 = vector3;
        }
    }

    if (value6 == 0)
    {
        state = 0x8046FF46;
    }
    else
    {
        state = 0x8046FFFF;
    }

    Battle376050Object4* memory = (Battle376050Object4*)operator new(0xAC0, 0);

    if (memory != 0)
    {
        memory = (Battle376050Object4*)func_003977D0((Battle3977D0Object*)memory);
    }

    Battle376050Object4* target4 = memory;

    if (target4 != 0)
    {
        func_0039B040((Battle39B040Object2*)target4, 40, 0xB);
        func_003AE210((Battle3AE210Object*)target4, state, state, D_3DDE00[value5], 10.0f, -20.0f);
        target4->unk938 = 1;
        vector4.x = 0.0f;
        vector4.y = -1.0f;
        vector4.z = 0.0f;
        vector4.w = 1.0f;
        target4->unk910 = vector4;
        vector5 = value4->unk60;
        vector5.y -= 75.0f;
        target4->func_slot20(&vector5);
        Battle376050Object5* target5 = (Battle376050Object5*)&target4->unk970;
        target4->unk970 = D_3DDD30[value5];
        vu0_scale_xyz(target5->unk10, (void*)((s32)((Battle376050Object6*)D_3DDD60) + value5 * 0x10), 0.5f);
        target5->unk30 = -400.0f;
        target5->unk34 = 0.0f;
        target5->unk34 *= 0.5f;
        clear_vector((LibVector4*)&vector6);
        clear_vector((LibVector4*)&vector7);
        Battle376050Object5* target9 = (Battle376050Object5*)&target4->unk9b0;
        target9->unk00 = vector6;
        vu0_scale_xyz(target9->unk10, &vector7, 0.5f);
        target9->unk30 = -400.0f;
        target9->unk34 = 0.0f;
        target9->unk34 *= 0.5f;
        bool state2 = 0;

        if (target4->func_slot108(target9, target5) != 0)
        {
            s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target4, 0, 2);

            if (result >= 0)
            {
                state2 = 1;
                target4->unk820 = 2;
                target4->unk824 = result;
            }
        }

        if (!state2)
        {
            target4->func_slot10();
            FlushCache(0);
        }
    }

    return 1;
}

struct Battle376410Object4
{
    u8 unk00[0x478];
    s8 unk478;
    u8 unk479[0x7];
    FieldVec4A unk480;
    float unk490;
    float unk494;
    u8 unk498[0x8];
    s8 unk4a0;
    u8 unk4a1[0xB];
    s32 unk4ac;
};

struct Battle376410Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

class Battle376410Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108(void* value0, void* value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xE8];
    FieldVec4A unk910;
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0x34];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
    u8 unk9c0[32];
    float unk9e0;
    float unk9e4;
};

struct Battle376410Object2
{
    FieldVec4A unk00;
    u8 unk10[32];
    float unk30;
    float unk34;
};

extern s32 D_3DDDF0[];

extern float D_3DDDE0[];

s32 func_00376410(Battle376410Object4* value, s32 value2, s32 value3, Battle376410Object5* value4, s32 value5, s32 value6)
{
    FieldVec4A vector5;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    value->unk478 = 0;

    if (func_00377190((Battle377190Object*)value, (void*)value2, value3, (Battle377190Object2*)value4) == 0)
    {
        return 0;
    }

    value->unk4a0 = 0;
    vector5 = value4->unk60;
    float a;
    float b;
    b = D_3DDDA0[value5];
    a = D_3DDD90[value5];
    value->unk480 = vector5;
    value->unk490 = a;
    value->unk494 = b;
    value->unk4ac = 0;
    s32 state = D_3DDDF0[value6];
    Battle376410Object* memory = (Battle376410Object*)operator new(0xAC0, 0);

    if (memory != 0)
    {
        memory = (Battle376410Object*)func_003977D0((Battle3977D0Object*)memory);
    }

    Battle376410Object* target = memory;

    if (target != 0)
    {
        func_0039B040((Battle39B040Object2*)target, 40, 0xB);
        func_003AE210((Battle3AE210Object*)target, state, state, D_3DDDE0[value5], 10.0f, -20.0f);
        target->unk938 = 1;
        vector.y = -1.0f;
        vector.w = 1.0f;
        vector.x = 0.0f;
        vector.z = 0.0f;
        target->unk910 = vector;
        vector2 = value4->unk60;
        vector2.y -= 75.0f;
        target->func_slot20(&vector2);
        Battle376410Object2* target2 = (Battle376410Object2*)&target->unk970;
        target->unk970 = D_3DDD30[value5];
        vu0_scale_xyz(target2->unk10, (void*)((s32)((Battle376050Object6*)D_3DDD60) + value5 * 0x10), 0.5f);
        target2->unk30 = -400.0f;
        target2->unk34 = 0.0f;
        target2->unk34 *= 0.5f;
        clear_vector((LibVector4*)&vector3);
        clear_vector((LibVector4*)&vector4);
        Battle376410Object2* target9 = (Battle376410Object2*)&target->unk9b0;
        target9->unk00 = vector3;
        vu0_scale_xyz(target9->unk10, &vector4, 0.5f);
        target9->unk30 = -400.0f;
        target9->unk34 = 0.0f;
        target9->unk34 *= 0.5f;
        bool state2 = 0;

        if (target->func_slot108(target9, target2) != 0)
        {
            s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target, 0, 2);

            if (result >= 0)
            {
                state2 = 1;
                target->unk820 = 2;
                target->unk824 = result;
            }
        }

        if (!state2)
        {
            target->func_slot10();
            FlushCache(0);
        }
    }

    return 1;
}

struct Battle3766F0Object
{
    u8 unk00[0x480];
    FieldVec4A unk480;
    u8 unk490[0x14];
    s32 unk4a4;
    s32 unk4a8;
    float unk4ac;
    void* unk4b0;
};

float func_004CF5E0(void* object0);

float func_0010C8E0();

void func_00374E50(s32 value, BattleActor* object, s32 value2, s32 value3, void* object2, s32 value4, void* object3);

static inline float random_between(float low, float high)
{
    float range = ee_abs(high - low);

    if (high == low)
    {
        return low;
    }

    return low + range * func_0010C8E0();
}

void func_003766F0(void* object, void* object2)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle3766F0Object* self = (Battle3766F0Object*)object;
    BattleActor* target2 = (BattleActor*)object2;
    vector = self->unk480;
    vector2 = target2->position;
    float height = target2->unk698;
    vector2.y -= 0.5f * height;
    FieldVec4A vector3;
    vector3 = subtract_vector(vector2, vector);
    func_004CF5E0(&vector2);
    FieldVec4A vector4 = scale_vector(vector2, self->unk4ac);
    float spread = 0.3f * self->unk4ac;
    vector2.x += random_between(-spread, spread);
    vector2.z += random_between(-spread, spread);

    if (!(self->unk4ac <= 25.0f))
    {
        func_00374E50((s32)&self->unk480, target2, self->unk4a4, self->unk4a8, &vector2, 1, self->unk4b0);
        return;
    }

    func_00374E50((s32)&self->unk480, target2, self->unk4a4, self->unk4a8, &vector2, 2, self->unk4b0);
}

struct Battle3768E0ObjectBase
{
    u8 unk00[0x290];
};

struct Battle3768E0ObjectBase290
{
    u8 unk290[0xD8];
    float unk368;
    u8 unk36c[0x3D];
    u8 unk3a9;
    u8 unk3aa[0xB6];
    u8 unk460[32];
    u8 unk480[32];
    u8 unk4a0;
};

struct Battle3768E0Object : public Battle3768E0ObjectBase, public Battle3768E0ObjectBase290
{
};

void func_003768E0(Battle3768E0Object* self)
{
    func_003B2750((Battle3B2750Object11*)self);

    if (D_1B6468->unk68->unk02 == 0)
    {
        if (self->unk3a9 == 0)
        {
            func_00377550((Battle377550Object3*)self->unk460, (Battle377550Object4*)(Battle3768E0ObjectBase290*)self);
        }
    }

    if (D_1B6468->unk68->unk02 == 0 && self->unk3a9 == 0 && self->unk4a0 == 0 && !(self->unk368 <= 12.0f))
    {
        self->unk4a0 = 1;
        func_00374C70((Battle374C70Object4*)self->unk480);
    }
}

struct Battle376990Object5
{
    u8 unk00[0x478];
    s8 unk478;
    u8 unk479[0x7];
    FieldVec4A unk480;
    float unk490;
    float unk494;
    s8 unk498;
    u8 unk499[0x7];
    s8 unk4a0;
    u8 unk4a1[0xB];
    float unk4ac;
};

struct Battle376990Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

class Battle376990Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108(void* value0, void* value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xE8];
    FieldVec4A unk910;
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0x30];
    s8 unk96c;
    u8 unk96d[0x3];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
    u8 unk9c0[32];
    float unk9e0;
    float unk9e4;
};

struct Battle376990Object2
{
    FieldVec4A unk00;
    u8 unk10[32];
    float unk30;
    float unk34;
};

extern float D_3DDDB0[];
extern s32 D_3DDDD0[];

extern float D_3DDDC0[];

s32 func_00376990(Battle376990Object5* value, s32 value2, s32 value3, Battle376990Object6* value4, s32 value5, s32 value6)
{
    s32 state;
    bool state2;
    s32 result;
    Battle376990Object* target;
    FieldVec4A vector5;
    Battle376990Object2* target2;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    value->unk478 = 0;

    if (func_00377190((Battle377190Object*)value, (void*)value2, value3, (Battle377190Object2*)value4) == 0)
    {
        return 0;
    }

    value->unk4a0 = 0;
    vector5 = value4->unk60;
    float a;
    float b;
    b = D_3DDDA0[value5];
    a = D_3DDD90[value5];
    value->unk480 = vector5;
    value->unk490 = a;
    value->unk494 = b;
    value->unk4ac = D_3DDDB0[value5];
    value->unk498 = 3;
    state = D_3DDDD0[value6];
    Battle376990Object* memory = (Battle376990Object*)operator new(0xAC0, 0);

    if (memory != 0)
    {
        memory = (Battle376990Object*)func_003977D0((Battle3977D0Object*)memory);
    }

    target = memory;

    if (target != 0)
    {
        func_0039B040((Battle39B040Object2*)target, 0x12, 0xB);
        func_003AE210((Battle3AE210Object*)target, state, state, D_3DDDC0[value5], 10.0f, -20.0f);
        target->unk938 = 1;
        target->unk96c = 0x20;
        vector.y = -1.0f;
        vector.w = 1.0f;
        vector.x = 0.0f;
        vector.z = 0.0f;
        target->unk910 = vector;
        vector2 = value4->unk60;
        vector2.y -= 75.0f;
        target->func_slot20(&vector2);
        target2 = (Battle376990Object2*)&target->unk970;
        target->unk970 = D_3DDD30[value5];
        vu0_scale_xyz(target2->unk10, (void*)((s32)((Battle376050Object6*)D_3DDD60) + value5 * 0x10), 0.5f);
        target2->unk30 = -400.0f;
        target2->unk34 = 0.0f;
        target2->unk34 *= 0.5f;
        clear_vector((LibVector4*)&vector3);
        clear_vector((LibVector4*)&vector4);
        Battle376990Object2* target9 = (Battle376990Object2*)&target->unk9b0;
        target9->unk00 = vector3;
        vu0_scale_xyz(target9->unk10, &vector4, 0.5f);
        target9->unk30 = -400.0f;
        target9->unk34 = 0.0f;
        target9->unk34 *= 0.5f;
        state2 = 0;

        if (target->func_slot108(target9, target2) != 0)
        {
            result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target, 0, 2);

            if (result >= 0)
            {
                state2 = 1;
                target->unk820 = 2;
                target->unk824 = result;
            }
        }

        if (!state2)
        {
            target->func_slot10();
            FlushCache(0);
        }
    }

    return 1;
}

union Battle376C90Color
{
    u32 whole;
    struct
    {
        u8 blue;
        u8 green;
        u8 red;
        u8 alpha;
    } part;
};

struct Battle376C90Object2Base
{
    u8 unk00[0xD0];
};

struct Battle376C90Object2Based0
{
    u8 unkd0[216];
    float unk1a8;
    u8 unk1ac[0x3D];
    u8 unk1e9;
    u8 unk1ea[0x36];
    u8 unk220[32];
    Battle376C90Color unk240;
    float unk244;
};

struct Battle376C90Object2 : public Battle376C90Object2Base, public Battle376C90Object2Based0
{
};

struct Battle376C90Object3
{
    u8 unk00[0x3EC];
    float unk3ec;
};

struct Battle3B3710Object4;

void func_003B3710(Battle3B3710Object4* self);

float func_0043ACA0(void* object0, void* object1);

void func_00376C90(s32 value)
{
    Battle376C90Object2* value_data = (Battle376C90Object2*)value;
    func_003B3710((Battle3B3710Object4*)value_data);

    if (D_1B6468->unk68->unk02 == 0 && value_data->unk1e9 == 0)
    {
        func_00377550((Battle377550Object3*)value_data->unk220, (Battle377550Object4*)((Battle376C90Object2Based0*)value_data));
    }

    if (D_1B6468->unk68->unk02 == 0 && value_data->unk1e9 == 0 && !(value_data->unk1a8 < 33.0f))
    {
        float fade = (54.0f - value_data->unk1a8) / 21.0f;
        fade = ee_max(fade, 0.0f);
        Battle376C90Color color = value_data->unk240;
        color.part.red = (u32)((float)color.part.red * fade);
        color.part.green = (u32)((float)color.part.green * fade);
        color.part.blue = (u32)((float)color.part.blue * fade);
        Battle376C90Object3* target = (Battle376C90Object3*)func_003B5C90((u8*)value_data->unkd0, 0);

        if (target != 0)
        {
            FieldVec4A vector;
            vector.x = (float)(u32)((color.whole >> 16) & 0xFF);
            vector.y = (float)(u32)((color.whole >> 8) & 0xFF);
            vector.z = (float)color.part.blue;
            vector.w = (float)(u32)((color.whole >> 24) & 0xFF);
            func_0043ACA0(target, &vector);
            target->unk3ec = value_data->unk244 * fade;
        }
    }
}

struct Battle376FF0Object2
{
    u8 unk00[0xD0];
    u8 unkd0[8];
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x160];
    s32 unk240;
    float unk244;
};

struct Battle376FF0Object
{
    u8 unk00[0x3EC];
    float unk3ec;
};

struct Battle3772A0Object;

struct Battle3772A0Object2;

u8 func_003772A0(Battle3772A0Object* self, void* object, Battle3772A0Object2* object2);

s32 func_00376FF0(Battle376FF0Object2* self, void* object, void* object2, s32 value)
{
    if (!(func_003772A0((Battle3772A0Object*)self, object, (Battle3772A0Object2*)object2) & 0xFF))
    {
        return 0;
    }

    self->unkd8 = 1;
    self->unkdc = 0x3F666666;
    self->unk240 = value;
    Battle376FF0Object* target = (Battle376FF0Object*)func_003B5C90(self->unkd0, 0);

    if (target != 0)
    {
        self->unk244 = target->unk3ec;
    }

    return 1;
}

s32 func_00377080(BattleEffect* self, void* object, void* object2)
{
    if (!(func_003772A0((Battle3772A0Object*)self, object, (Battle3772A0Object2*)object2) & 0xFF))
    {
        return 0;
    }

    self->unkd8 = 1;
    self->unkdc = 0x3F4CCCCD;
    return 1;
}

struct Battle3770D0Object2
{
    u8 unk00;
};

void func_003770D0(BattleClass16BE80* self)
{
    func_003B2750((Battle3B2750Object11*)self);

    if (D_1B6468->unk68->unk02 == 0)
    {
        void* state = self;
        Battle3770D0Object2* target = (Battle3770D0Object2*)&self->unk3a9;

        if (target->unk00 == 0)
        {
            if (self != 0)
            {
                state = (BattleClass16BE80*)((u8*)state + 0x290);
            }

            func_00377550((Battle377550Object3*)self->unk460, (Battle377550Object4*)state);
        }
    }
}

struct Battle377130Object2
{
    u8 unk00;
};

/** @brief Update the effect, then hand its second base to func_00377550 unless unk3a9 is set. */
void BattleClass16BEF0::update()
{
    func_003B3710((Battle3B3710Object4*)this);

    if (D_1B6468->unk68->unk02 == 0)
    {
        void* state = this;
        Battle377130Object2* target = (Battle377130Object2*)&unk3a9;

        if (target->unk00 == 0)
        {
            if (this != 0)
            {
                state = (u8*)state + 0xD0;
            }

            func_00377550((Battle377550Object3*)unk460, (Battle377550Object4*)state);
        }
    }
}

struct Battle377190ObjectBase
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x220];
};

struct Battle377190ObjectBase290
{
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x94];
    Battle377190Object2* unk334;
    Battle377190Object2* unk338;
    u8 unk33c[0x63];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0x3];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0xB0];
    s8 unk458;
    u8 unk459[0x7];
    u8 unk460[1];
};

struct Battle377190Object : public Battle377190ObjectBase, public Battle377190ObjectBase290
{
};

struct Battle377190Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

class Battle3B31B0Object2;

u8 func_003B31B0(Battle3B31B0Object2* self, void* object, s32 value, s32 value2, s32 value3);

struct Battle377630Object4;

struct Battle377630Object5;

void func_00377630(Battle377630Object4* self, Battle377630Object5* object);

void func_003773A0(void* object0, s32 value1, void* object2);

u8 func_00377190(Battle377190Object* self, void* object, s32 value, Battle377190Object2* object2)
{
    s32 result;
    self->unk334 = object2;
    self->unk338 = object2;
    FieldVec4A vector = object2->unk60;
    self->unk60 = vector;
    self->unk3a5 = 1;
    self->unk3a6 = 0;
    self->unk3a7 = 0;

    if (func_003B31B0((Battle3B31B0Object2*)self, object, value, 0, 0) == 0)
    {
        return 0;
    }

    result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, self, 1, 2);

    if (result < 0)
    {
        return 0;
    }

    self->unk290 = 2;
    self->unk294 = result;
    self->unk458 = 1;
    self->unk39f = 1;
    self->unk3a1 = 1;
    self->unk298 = 3;
    self->unk29c = 0;
    func_00377630((Battle377630Object4*)self->unk460, (Battle377630Object5*)(Battle377190ObjectBase290*)self);
    func_003773A0(self->unk460, (s32)(Battle377190ObjectBase290*)self, object2);
    return 1;
}

struct Battle3772A0ObjectBase
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x60];
};

struct Battle3772A0ObjectBased0
{
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x9C];
    Battle3772A0Object2* unk174;
    Battle3772A0Object2* unk178;
    u8 unk17c[0x63];
    s8 unk1df;
    u8 unk1e0[0x1];
    s8 unk1e1;
    u8 unk1e2[0x3];
    s8 unk1e5;
    s8 unk1e6;
    s8 unk1e7;
    u8 unk1e8[0x38];
    u8 unk220[1];
};

struct Battle3772A0Object : public Battle3772A0ObjectBase, public Battle3772A0ObjectBased0
{
};

struct Battle3772A0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle3B3C00Object2;

u8 func_003B3C00(Battle3B3C00Object2* self, void* object, s32 value, s32 value2);

u8 func_003772A0(Battle3772A0Object* self, void* object, Battle3772A0Object2* object2)
{
    self->unk174 = object2;
    self->unk178 = object2;
    FieldVec4A vector = object2->unk60;
    self->unk60 = vector;
    self->unk1e5 = 1;
    self->unk1e6 = 0;
    self->unk1e7 = 0;

    if (func_003B3C00((Battle3B3C00Object2*)self, object, 0, 0) == 0)
    {
        return 0;
    }

    s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, self, 1, 2);

    if (result < 0)
    {
        return 0;
    }

    self->unkd0 = 2;
    self->unkd4 = result;
    self->unk1df = 1;
    self->unk1e1 = 1;
    func_00377630((Battle377630Object4*)self->unk220, (Battle377630Object5*)(Battle3772A0ObjectBased0*)self);
    func_003773A0(self->unk220, (s32)(Battle3772A0ObjectBased0*)self, object2);
    return 1;
}

struct Battle3773A0Object2
{
    u8 unk00[0x18];
    u8 unk18;
};

struct Battle3773A0Object3
{
    u8 unk00[0x520];
    float unk520;

    float get_unk520() const
    {
        return unk520;
    }

};

struct Battle3773A0Object
{
    u8 unk00[0x220];
    FieldVec4A unk220;
    u8 unk230[0xB0];
    FieldVec4A unk2e0;
    u8 unk2f0[0x108];
    float unk3f8;
    u8 unk3fc[0x84];
    u8 unk480;
};

void func_0043AF60(void* object0, void* object1, float value2);

float func_0043AEE0(void* object0, void* object1, float value2);

void func_0043AEC0(void* object0, void* object1, float value2);

void func_0043AEA0(void* object0, void* object1, float value2);

void func_0043AE80(void* object0, void* object1, float value2);

void func_003773A0(void* object, s32 value, void* object2)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle3773A0Object2* self = (Battle3773A0Object2*)object;
    Battle3773A0Object3* target2 = (Battle3773A0Object3*)object2;

    if (self->unk18 != 0)
    {
        float scale = 0.023255814f * target2->get_unk520();
        scale = ee_max(scale, 0.5f);
        scale = ee_min(scale, 2.5f);
        s32 state = 0;

        while (state < 3)
        {
            Battle3773A0Object* target = (Battle3773A0Object*)func_003B5C90((u8*)((void*)value), state & 0xFF);

            if (target != 0)
            {
                float value3f8 = target->unk3f8;
                vector2 = target->unk220;
                vector2.x *= scale;
                vector2.z *= scale;

                switch (target->unk480)
                {
                    case 0:
                        break;
                    case 3:
                        func_0043AF60(target, &vector2, value3f8);
                        break;
                    case 7:
                        func_0043AEE0(target, &vector2, value3f8);
                        break;
                    case 8:
                        func_0043AEC0(target, &vector2, value3f8);
                        break;
                    case 9:
                        vector = target->unk2e0;
                        vector.x *= scale;
                        vector.z *= scale;
                        target->unk2e0 = vector;
                        func_0043AEA0(target, &vector2, value3f8);
                        break;
                    case 10:
                        vector = target->unk2e0;
                        vector.x *= scale;
                        vector.z *= scale;
                        target->unk2e0 = vector;
                        func_0043AE80(target, &vector2, value3f8);
                        break;
                }
            }

            state++;
        }
    }
}

struct Battle377550Object2;

struct Battle377550Object3
{
    float unk00[4];
    float unk10;
    float unk14;
    u8 unk18[0x1];
    u8 unk19;
};

struct Battle377550Object
{
    u8 unk00[0xAAC];
    s32 unkaac;
};

struct Battle377550Object4
{
    u8 unk00[0x68];
    Battle377550Object2* unk68[1];
};

struct Battle377550Object2
{
    u8 unk00[0x22C];
    float unk22c;
};

void func_00377550(Battle377550Object3* self, Battle377550Object4* object)
{
    if (self->unk19 != 0 && func_003B5C90((u8*)object, 0) != 0)
    {
        Battle377550Object* target2 = (Battle377550Object*)*(s32*)((u8*)func_003B5C90((u8*)object, 0) + 0x3E4);
        s32 state = 0;

        while (state <= 0)
        {
            Battle377550Object2* target = object->unk68[state & 0xFF];

            if (target != 0 && target2 != 0)
            {

                float rate = target2->unkaac;
                float result = self->unk14 * rate;
                result = ee_max(result, 0.0f);
                float average = result + self->unk10;
                average /= 2.0f;
                target->unk22c = result * self->unk00[state];
                self->unk10 = result;
            }

            state++;
        }
    }
}

struct Battle377630Object;
struct Battle377630Object6;
class Battle377630Object3;

struct Battle377630Object4
{
    float unk00;
    u8 unk04[0xC];
    s32 unk10;
    float unk14;
    u8 unk18[0x1];
    u8 unk19;
};

struct Battle377630Object5
{
    u8 unk00[0x68];
    Battle377630Object* unk68;
};

struct Battle377630Object
{
    u8 unk00[0x22C];
    float unk22c;
};

struct Battle377630Object2
{
    u8 unk00[0x3E4];
    Battle377630Object6* unk3e4;
};

struct Battle377630Object6
{
    u8 unk00[0xA80];
    Battle377630Object3* unka80;
};

class Battle377630Object3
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

    virtual s32 func_slot34();

    virtual s32 func_slot38();
};

void func_00377630(Battle377630Object4* self, Battle377630Object5* object)
{
    if (self->unk19 != 0)
    {
        Battle377630Object* target3 = object->unk68;

        if (target3 != 0)
        {
            self->unk00 = target3->unk22c;
            target3->unk22c = 0.0f;
            self->unk10 = 0;
        }

        Battle377630Object2* target2 = (Battle377630Object2*)func_003B5C90((u8*)object, 0);

        if (target2 != 0)
        {
            Battle377630Object3* target = target2->unk3e4->unka80;
            self->unk14 = 1.0f / (target->func_slot34() * target->func_slot38());
        }
    }
}

struct Battle3776F0Object;

struct Battle3776F0Object3
{
    u32 unk00[1];
    s32 unk04;
};

struct Battle3776F0Object2
{
    u8 unk00[0x68];
    Battle3776F0Object* unk68;
};

struct Battle3776F0Object
{
    u8 unk00[0x220];
    float unk220;
    float unk224;
    float unk228;
};

extern u8 D_3DDD20[];

void func_003776F0(void* self, Battle3776F0Object2* object, u32 value, void* object2, u32 value2)
{
    Battle3776F0Object3 data;
    FieldVec4A vector;
    data.unk04 = (s32)object2;
    *(u32*)((u8*)&data) = value;

    for (s32 i = 0; i < 2; i++)
    {
        void* result = (void*)func_003B5C90((u8*)object, i & 0xFF);

        if (result != 0)
        {
            u32 state7 = *(u32*)((u8*)&data + i * 4);

            if (state7 != 0)
            {
                s32 state4 = (state7 >> 0x10) & 0xFF;
                float scale = (float)(u32)state4;
                vector.x = scale;
                s32 state5 = (*(u32*)((u8*)&data + i * 4) >> 8) & 0xFF;
                float scale2 = (float)(u32)state5;
                vector.y = scale2;
                u8 state8 = *(u32*)((u8*)&data + i * 4);
                float scale3 = (float)(u32)state8;
                vector.z = scale3;
                s32 state6 = (*(u32*)((u8*)&data + i * 4) >> 0x18) & 0xFF;
                float scale4 = (float)(u32)state6;
                vector.w = scale4;

                if (value2 != 0)
                {
                    func_0043AC80(result, (unsigned __int128*)&vector, (unsigned __int128*)D_3DDD20);
                }
                else
                {
                    func_0043ACA0(result, (unsigned __int128*)&vector);
                }
            }
        }
    }

    if (value != 0)
    {
        Battle3776F0Object* target = object->unk68;
        s32 state3 = (value >> 0x10) & 0xFF;
        s32 state2 = (value >> 8) & 0xFF;
        s32 state = value & 0xFF;

        if (target != 0)
        {
            float scale5 = (float)(u32)state3;
            target->unk220 = scale5 / 255.0f;
            float scale6 = (float)(u32)state2;
            target->unk224 = scale6 / 255.0f;
            float scale7 = (float)(u32)state;
            target->unk228 = scale7 / 255.0f;
        }
    }
}

struct Battle3779B0Object
{
    void* unk00;
};

void func_003779B0(Battle3779B0Object* self)
{
    operator delete(self->unk00);
    self->unk00 = 0;
}

struct Battle3779E0Object
{
    s32 unk00;
};

struct CachedDescriptorF2520;

struct DescriptorF2520;

void func_001F2520(CachedDescriptorF2520* cache, DescriptorF2520* descriptor);

void func_003779E0(Battle3779E0Object* self, void* object)
{
    void* result = operator new(8, 0);

    if (result != 0)
    {
        func_001F2520((CachedDescriptorF2520*)result, (DescriptorF2520*)object);
    }

    self->unk00 = (s32)result;
}

struct Battle377A40Object47
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0xB28];
    LibCharacterRecord* unkb84;
};

class Battle377A40Burst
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

    virtual void func_slot60(u32 color, u32 color2);

    virtual void func_slot64();

    virtual s32 func_slot68(s32 record, void* target, u32 color);

    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x14C];
    s8 unk238;
    s8 unk239;
};

class Battle377A40Effect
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

    virtual s32 func_slot5C(s32 record, void* target);

    virtual void func_slot60(u32 color, u32 color2);

    virtual void func_slot64(u32 color, u32 color2);

    u8 unk04[0xCC];
    u8 unkd0[8];
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x14C];
    s8 unk238;
    s8 unk239;
};

class Battle377A40PairedEffect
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

    virtual s32 func_slot60(s32 record, s32 record2, void* target);

    virtual void func_slot64(u32 color, u32 color2);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
};

class Battle377A40Light
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
};

extern s32 D_1B65F8;

void* func_003B3430(void* object);

struct Battle37D400Object5;

s32 func_0037D400(Battle37D400Object5* self, BattleActor* object, u32 value);

void func_00375380(BattleScript* self, s32 value, s32 value2, s32 value3);

void func_003756C0(BattleScript* self, s32 value, s32 value2, s32 value3);

void func_00375A70(BattleScript* self, s32 value);

struct Battle2907B0Object3;

s32 func_002907B0(Battle2907B0Object3* self, s32 force, float amount);

struct Battle37BE60Object2;

void func_0037BE60(BattleScript* self, s32 value, Battle37BE60Object2* object, void* object2);

/**
 * @brief Play a sound at the target's position.
 * @param self Effect dispatcher.
 * @param sound Sound index.
 */
static inline void play_sound(BattleScript* self, s32 sound)
{
    resident_sound_play_at(g_sound, sound, self->unk04->sound_emitter, 0, 0, 0x7F, 0);
}

/**
 * @brief Start a two-coloured burst on the target.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param color First colour.
 * @param color2 Second colour.
 */
static inline void play_colored_burst(BattleScript* self, s32 index, u32 color, u32 color2)
{
    s32 record = func_001F24C0(self->unk00, index);
    Battle377A40Burst* effect = (Battle377A40Burst*)new (0) BattleClass16BDA0;

    if (effect != 0)
    {
        if (effect->func_slot68(record, (Battle377A40Object47*)self->unk04, color) != 0)
        {
            effect->func_slot60(color, color2);
        }
        else if (effect != 0)
        {
            effect->func_slot08(1);
        }
    }
}

/**
 * @brief Start an effect on the target.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param scale Scale.
 */
static inline void play_scaled_effect(BattleScript* self, s32 index, float scale)
{
    s32 record = func_001F24C0(self->unk00, index);
    Battle377A40Effect* effect = (Battle377A40Effect*)new (0) BattleClass16BE10;

    if (effect != 0)
    {
        if (effect->func_slot5C(record, (Battle377A40Object47*)self->unk04) != 0)
        {
            effect->unkd8 = 1;
            effect->unkdc = scale;
        }
        else if (effect != 0)
        {
            effect->func_slot08(1);
        }
    }
}

/**
 * @brief Start an effect on the target and set its colours.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param scale Scale.
 * @param color First colour.
 * @param color2 Second colour.
 */
static inline void play_tinted_effect(BattleScript* self, s32 index, float scale, u32 color, u32 color2)
{
    s32 record = func_001F24C0(self->unk00, index);
    Battle377A40Effect* effect = (Battle377A40Effect*)new (0) BattleClass16BE10;

    if (effect != 0)
    {
        if (effect->func_slot5C(record, (Battle377A40Object47*)self->unk04) != 0)
        {
            effect->unkd8 = 1;
            effect->unkdc = scale;
            effect->func_slot60(color, color2);
        }
        else if (effect != 0)
        {
            effect->func_slot08(1);
        }
    }
}

/**
 * @brief Start an effect on the target and blend its colours.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param scale Scale.
 * @param color First colour.
 * @param color2 Second colour.
 */
static inline void play_colored_effect(BattleScript* self, s32 index, float scale, u32 color, u32 color2)
{
    s32 record = func_001F24C0(self->unk00, index);
    Battle377A40Effect* effect = (Battle377A40Effect*)new (0) BattleClass16BE10;

    if (effect != 0)
    {
        if (effect->func_slot5C(record, (Battle377A40Object47*)self->unk04) != 0)
        {
            effect->unkd8 = 1;
            effect->unkdc = scale;
            effect->func_slot64(color, color2);
        }
        else if (effect != 0)
        {
            effect->func_slot08(1);
        }
    }
}

/**
 * @brief Start an effect made of two records on the target.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param index2 Record index of the second model.
 */
static inline void play_paired_effect(BattleScript* self, s32 index, s32 index2)
{
    s32 record = func_001F24C0(self->unk00, index);
    s32 record2 = func_001F24C0(self->unk00, index2);
    Battle377A40PairedEffect* effect = (Battle377A40PairedEffect*)new (0) BattleClass16BE80;

    if (effect != 0 && effect->func_slot60(record, record2, (Battle377A40Object47*)self->unk04) == 0 && effect != 0)
    {
        effect->func_slot08(1);
    }
}

/**
 * @brief Start an effect made of two records on the target and set its colours.
 * @param self Effect dispatcher.
 * @param index Record index of the effect.
 * @param index2 Record index of the second model.
 * @param color First colour.
 * @param color2 Second colour.
 */
static inline void play_colored_paired_effect(BattleScript* self, s32 index, s32 index2, u32 color, u32 color2)
{
    s32 record = func_001F24C0(self->unk00, index);
    s32 record2 = func_001F24C0(self->unk00, index2);
    Battle377A40PairedEffect* effect = (Battle377A40PairedEffect*)new (0) BattleClass16BE80;

    if (effect != 0)
    {
        if (effect->func_slot60(record, record2, (Battle377A40Object47*)self->unk04) != 0)
        {
            effect->func_slot64(color, color2);
        }
        else if (effect != 0)
        {
            effect->func_slot08(1);
        }
    }
}

/**
 * @brief Start a coloured light on the target.
 * @param self Effect dispatcher.
 * @param color Colour.
 */
static inline void start_light(BattleScript* self, u32 color)
{
    Battle377A40Light* light = (Battle377A40Light*)func_00100AC0(0x150, 0);

    if (light != 0)
    {
        light = (Battle377A40Light*)func_0037D400((Battle37D400Object5*)light, self->unk04, color);
    }

    if (light != 0)
    {
        s32 slot = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, light, 1, 2);

        if (slot >= 0)
        {
            light->unk14 = 2;
            light->unk18 = slot;
        }
        else if (light != 0)
        {
            light->func_slot10();
        }
    }
}

void func_00377A40(BattleScript* self, s32 message, Battle377A40Object47* target, BattleActor* source, s32 plays_effect, s32 notifies)
{
    self->unk04 = (BattleActor*)target;
    self->unk08 = source;

    if (plays_effect != 0)
    {
        switch (message)
        {
            case 0x1B0:
            case 0x296:
            case 0x1B1:
            case 0x297:
            case 0x20F:
            case 0x210:
            case 0x211:
            case 1:
            case 0x212:
            case 0x213:
            case 0x2B1:
                play_colored_burst(self, 6, 0x80FF0F0B, 0x80FF413D);
                break;
            case 0x1B2:
            case 2:
            case 0x214:
            case 0x215:
            case 0x2B2:
                play_colored_burst(self, 7, 0x80FF0F0B, 0x80FF413D);
                break;
            case 0x1B3:
            case 3:
            case 0x216:
            case 0x217:
                play_colored_burst(self, 8, 0x80FF0F0B, 0x80FF413D);
                break;
            case 4:
            case 0x218:
            case 0x219:
            case 0x2B3:
                play_colored_burst(self, 9, 0x80FF0F0B, 0x80FF413D);
                break;
            case 5:
                play_colored_burst(self, 10, 0x80FF0F0B, 0x80FF413D);
                break;
            case 0x21A:
            case 0x21B:
            case 0x21C:
            case 6:
            case 0x21D:
            case 0x21E:
                play_colored_burst(self, 6, 0x800B0BFF, 0x803D3DFF);
                break;
            case 7:
            case 0x21F:
            case 0x220:
                play_colored_burst(self, 7, 0x800B0BFF, 0x803D3DFF);
                break;
            case 8:
            case 0x221:
            case 0x222:
                play_colored_burst(self, 8, 0x800B0BFF, 0x803D3DFF);
                break;
            case 9:
            case 0x223:
            case 0x224:
                play_colored_burst(self, 9, 0x800B0BFF, 0x803D3DFF);
                break;
            case 0xA:
                play_colored_burst(self, 10, 0x800B0BFF, 0x803D3DFF);
                break;
            case 0xB:
            case 0x225:
            case 0x226:
                play_colored_burst(self, 6, 0x80FF0FFF, 0x80FF41FF);
                break;
            case 0xC:
            case 0x227:
            case 0x228:
                play_colored_burst(self, 7, 0x80FF0FFF, 0x80FF41FF);
                break;
            case 0xD:
            case 0x229:
            case 0x22A:
                play_colored_burst(self, 8, 0x80FF0FFF, 0x80FF41FF);
                break;
            case 0xE:
            case 0x22B:
            case 0x22C:
                play_colored_burst(self, 9, 0x80FF0FFF, 0x80FF41FF);
                break;
            case 0xF:
                play_colored_burst(self, 10, 0x80FF0FFF, 0x80FF41FF);
                break;
            case 0x130:
            case 0x131:
            case 0x132:
                play_tinted_effect(self, 8, 0.8f, 0x800BFF0B, 0x803DFF3D);
                break;
            case 0x10:
            case 0x11:
                play_sound(self, 0x1C6);
                play_tinted_effect(self, 1, 0.7f, 0x801FBC1F, 0);
                break;
            case 0x12:
            case 0x13:
                play_sound(self, 0x1C6);
                play_tinted_effect(self, 1, 0.7f, 0x80C1B71F, 0);
                break;
            case 0x14:
            case 0x15:
                play_sound(self, 0x1C6);
                play_scaled_effect(self, 1, 0.7f);
                break;
            case 0x16:
            case 0x17:
                play_sound(self, 0x1C6);
                play_tinted_effect(self, 1, 0.7f, 0x802828FF, 0);
                break;
            case 0x18:
            case 0x19:
                play_sound(self, 0x1C6);
                play_tinted_effect(self, 1, 0.7f, 0x80FF1FFC, 0);
                break;
            case 0xF0:
                play_sound(self, 0x1C6);
                play_tinted_effect(self, 1, 0.4f, 0x80FF531F, 0);
                break;
            case 0x1A:
            case 0x1B:
            case 0x1C:
            case 0x1D:
            case 0x1E:
            case 0x1F:
            case 0x20:
                play_scaled_effect(self, 0xB, 0.8f);
                break;
            case 0x98:
            case 0x99:
            case 0x9A:
            case 0x164:
                play_sound(self, 0x1C1);
                play_paired_effect(self, 0x13, 20);
                break;
            case 0xF1:
                play_sound(self, 0x1C2);
                start_light(self, 0x803C803C);
                break;
            case 0xF2:
                play_sound(self, 0x1C2);
                start_light(self, 0x803C8080);
                break;
            case 0xF3:
                play_sound(self, 0x1C2);
                start_light(self, 0x805A5A5A);
                break;
            case 0xF4:
                play_sound(self, 0x1C2);
                start_light(self, 0x80802828);
                break;
            case 0xF5:
                play_sound(self, 0x1C2);
                start_light(self, 0x80802864);
                break;
            case 0xFC:
            case 0x280:
            case 0x281:
            case 0xFD:
            case 0xFE:
                play_sound(self, 0x1C5);
                play_tinted_effect(self, 0xC, 0.8f, 0x806060C8, 0);
                break;
            case 0xFF:
            case 0x282:
            case 0x283:
            case 0x100:
            case 0x101:
                play_sound(self, 0x1C5);
                play_tinted_effect(self, 0xC, 0.8f, 0x80C860C8, 0);
                break;
            case 0x102:
            case 0x284:
            case 0x285:
            case 0x103:
                play_sound(self, 0x1C5);
                play_tinted_effect(self, 0xC, 0.8f, 0x8060C860, 0);
                break;
            case 0x104:
            case 0x105:
            case 0x106:
                play_sound(self, 0x1C5);
                play_tinted_effect(self, 0xC, 0.8f, 0x80C86060, 0);
                break;
            case 0x107:
            case 0x108:
            case 0x109:
                play_sound(self, 0x1C5);
                play_tinted_effect(self, 0xC, 0.8f, 0x80C8C8AF, 0);
                break;
            case 0x113:
            case 0x114:
            case 0x115:
                play_sound(self, 0x1CC);
                play_tinted_effect(self, 3, 0.5f, 0x80C83838, 0);
                break;
            case 0x122:
                play_sound(self, 0x206);
                play_paired_effect(self, 0x11, 0x12);
                break;
            case 0x144:
            case 0x2A5:
                func_00375380(self, 0, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x145:
            case 0x2A6:
                func_00375380(self, 1, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x146:
            case 0x2A7:
                func_00375380(self, 2, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x147:
            case 0x2A8:
                func_00375380(self, 3, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x148:
            case 0x2A9:
                func_00375380(self, 4, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x149:
            case 0x2AA:
                func_00375380(self, 5, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x2AB:
                func_00375380(self, 6, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x2AC:
                func_00375380(self, 7, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x2AD:
                func_00375380(self, 8, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x123:
            case 0x286:
            case 0x287:
                func_003756C0(self, 0, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x124:
            case 0x288:
            case 0x289:
                func_003756C0(self, 1, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x125:
                func_003756C0(self, 2, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x126:
            case 0x28A:
            case 0x28B:
                func_003756C0(self, 3, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x127:
            case 0x28C:
            case 0x28D:
                func_003756C0(self, 4, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x128:
                func_003756C0(self, 5, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x2AE:
                func_003756C0(self, 6, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x2AF:
                func_003756C0(self, 7, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0x2B0:
                func_003756C0(self, 8, self->unk08->func_slotA4(), self->unk08->func_slotA8());
                break;
            case 0xF6:
                func_00375A70(self, 0);
                break;
            case 0xF7:
                func_00375A70(self, 1);
                break;
            case 0xF8:
                func_00375A70(self, 2);
                break;
            case 0xF9:
            case 0x27E:
            case 0x27F:
                func_00375A70(self, 3);
                break;
            case 0xFA:
                func_00375A70(self, 4);
                break;
            case 0xFB:
                func_00375A70(self, 5);
                break;
            case 0x160:
                play_colored_effect(self, 5, 0.8f, 0x801F641F, 0);
                break;
            case 0x161:
                play_colored_effect(self, 5, 0.8f, 0x8071671F, 0);
                break;
            case 0x162:
                play_scaled_effect(self, 5, 0.8f);
                break;
            case 0x163:
                play_colored_effect(self, 5, 0.8f, 0x805A5AFF, 0);
                break;
            case 0x2B4:
            case 0x2B5:
                play_colored_effect(self, 5, 0.8f, 0x80FF1F1F, 0);
                break;
            case 0x166:
            case 0x167:
                play_colored_paired_effect(self, 0xD, 0xE, 0x80FF0F0B, 0x80FF413D);
                break;
            case 0x168:
            case 0x169:
            case 0x143:
                play_colored_paired_effect(self, 0xD, 0xE, 0x800B0BFF, 0x803D3DFF);
                break;
            case 0x17C:
            case 0x17D:
                play_sound(self, 0x1EA);
                play_scaled_effect(self, 0x10, 0.3f);
                break;
            case 0x173:
            {
                s32 hp = read_character_hp(((Battle377A40Object47*)self->unk04)->unkb84);
                func_002907B0((Battle2907B0Object3*)self->unk04, 1, 0.0f);
                func_00375380(self, 2, hp / 2, 0);
                break;
            }
            case 0x174:
            {
                s32 hp = read_character_hp(((Battle377A40Object47*)self->unk04)->unkb84);
                func_002907B0((Battle2907B0Object3*)self->unk04, 1, 0.0f);
                func_00375380(self, 5, 0, hp / 20);
                break;
            }
            case 0x2B6:
                func_00375C80(self, source, 0);
                break;
        }
    }

    if (notifies != 0)
    {
        func_0037BE60(self, message, (Battle37BE60Object2*)target, source);
    }
}

struct Battle37B590Object2
{
    void* unk00;
    BattleActor* unk04;
};

class Battle37B590Object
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

    virtual s32 func_slot5C(s32 value0, s32 value1);

    u8 unk04[0xCC];
    u8 unkd0[8];
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x14C];
    s8 unk238;
    s8 unk239;
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_0037B590(Battle37B590Object2* self, BattleActor* object)
{
    self->unk04 = object;
    resident_sound_play_at(g_sound, 0x1E2, self->unk04->sound_emitter, 0, 0, 0x7F, 0);
    s32 result = func_001F24C0((BattleIndexedData*)self->unk00, 0xF);
    Battle37B590Object* target = (Battle37B590Object*)new (0) BattleClass16BE10;

    if (target != 0)
    {
        if (target->func_slot5C(result, (s32)self->unk04) != 0)
        {
            target->unkd8 = 1;
            target->unkdc = 0.375f;
            return;
        }

        if (target != 0)
        {
            target->func_slot08(1);
        }
    }
}

void func_0037BB30(BattleScript* self, s32 value, s32 value2);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline LibCharacterRecord* get_record(BattleScript* self)
{
    return self->unk04->record;
}

void func_0037B6D0(BattleScript* self, s32 value, s32 value2)
{
    LibCharacterRecord* record = get_record(self);
    s32 max_hp = character_max_hp(record);
    s32 max_mp = character_max_mp(record);
    s32 hp = max_hp / 100 * value;
    hp += max_hp % 100 * value / 100;
    s32 mp = max_mp / 100 * value2;
    mp += max_mp % 100 * value2 / 100;
    func_0037BB30(self, hp, mp);
}
#pragma pop

class BattleActor;

void func_002AD240(BattleActor* self, BattleActor* object);

void func_0037B8C0(BattleScript* self, u32 value)
{
    if (!func_00291010(self->unk04))
    {
        if (resident_random_below(100) < value)
        {
            if (character_hp(self->unk04->record) > 1)
            {
                func_0037BB30(self, -character_hp(self->unk04->record) / 2, 0);
            }
            else
            {
                goto block_16;
            }
        }
        else
        {
        block_16:
            resident_sound_play(g_sound, 0x1B4, 0, 0, 0x7F, 0x40, 0);
            func_002AD240(self->unk04, self->unk08);
        }

        LibCharacterRecord* target = self->unk04->record;
        float scale2 = 0.0625f * target->scaled_max_fury;
        scale2 *= 16.0f;
        scale2 = ee_max(scale2, 0.0f);
        scale2 = ee_min(scale2, 1600.0f);
        scale2 *= 0.0625f;
        float scale = 0.0625f * target->scaled_max_fury;

        if (!(scale2 <= scale))
        {
            scale2 = scale;
        }

        target->scaled_fury = 16.0f * scale2;
    }
}

class Battle29EAA0Object2;

void func_0029EAA0(Battle29EAA0Object2* self, s32 value, s32 value2, s32 value3, s32 value4);

class Battle29E4C0Object3;

void func_0029E4C0(Battle29E4C0Object3* self, s32 value, s32 value2, s32 value3, s32 value4);

struct Battle37BD80Object2;

void func_0037BB30(BattleScript* self, s32 value, s32 value2)
{
    if (!func_00291010(self->unk04))
    {
        value += 0x1E4;
        value2 += 0x129;

        if (value > 0x18883)
        {
            value = 0x18883;
        }

        if (value2 > 0x187C8)
        {
            value2 = 0x187C8;
        }

        if (value <= -0x184BC)
        {
            value = -0x184BB;
        }

        if (value2 <= -0x18577)
        {
            value2 = -0x18576;
        }

        s32 state = value - 0x1E4;

        if (state != 0)
        {
            func_0029EAA0((Battle29EAA0Object2*)self->unk04, -state, 1, 0, 0);
        }

        s32 state2 = value2 - 0x129;

        if (state2 != 0)
        {
            func_0029E4C0((Battle29E4C0Object3*)self->unk04, -state2, 1, 0, 0);
        }

        if (value - 0x1E4 > 0 || value2 - 0x129 > 0)
        {
            resident_sound_play(g_sound, 0x1B4, 0, 0, 0x7F, 0x40, 0);
            func_002AD240(self->unk04, self->unk08);
        }
        else
        {
            resident_sound_play(g_sound, 0x1B6, 0, 0, 0x7F, 0x40, 0);
            func_0037BD80((BattleScript*)(Battle37BD80Object2*)self, -(value - 0x1E4 + (value2 - 0x129)));
            BattleTrophies* valuef0 = (BattleTrophies*)D_1B6468->unk68->unkf0;

            if (func_0028FDF0(self->unk04, 0) == 0)
            {
                if (valuef0 != 0)
                {
                    func_00234440(valuef0, self->unk04, -(value - 0x1E4), -(value2 - 0x129), 0);
                }
            }
            else
            {
                if (valuef0 != 0)
                {
                    BattleActor* target = self->unk04;
                    func_00234610(valuef0, -(value - 0x1E4), -(value2 - 0x129), 4, 0, self->unk08, target, &target->position, target->unk543_bits.bit5 != 0);
                }

                self->unk04->unk543_bits.bit5 = 0;
            }
        }
    }
}

u32 func_001DD4F0(BattlePads* self, s32 index, s32 part, s32 first, s32 second, s32 third);

struct Battle2ADD30Object2;

void func_002ADD30(Battle2ADD30Object2* self, s32 damage);

void func_0037BD80(BattleScript* self, s32 value)
{
    if (value >= 0)
    {
        s32 state = 0;

        if (D_1B6468->unk2c_bits.bit7 == 0)
        {
            if (D_1B6468->unk68->unk00 == self->unk04->unk558)
            {
                state = 1;
            }
        }
        else
        {
            u8 value553 = self->unk04->unk553;

            if (value553 == 0)
            {
                state = 1;
            }
            else if (value553 == 1)
            {
                state = 2;
            }
        }

        if (state != 0)
        {
            func_001DD4F0(D_1B6468->pads, state - 1, 1, 0xFF, 0, 10);
        }

        BattleActor* target = self->unk04;

        if (target->record->stat_limit_type == 0)
        {
            func_002ADD30((Battle2ADD30Object2*)target, value);
        }
    }
}

struct Battle37BE60Object2Bits543
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle37BE60Object2
{
    u8 unk00[0x543];
    union
    {
        u8 unk543;
        Battle37BE60Object2Bits543 unk543_bits;
    };
    u8 unk544[0xAC];
    s32 unk5f0;
};

void func_0037B6D0(BattleScript* self, s32 value, s32 value2);

void func_0037B8C0(BattleScript* self, u32 value);

void func_00292CD0(BattleActor* self, s32 value);

void func_002944F0(BattleActor* self, s32 value);

void func_00293470(BattleActor* self);

struct Battle293880Object3;

void func_00293880(Battle293880Object3* self, s32 value, s32 value2);

void func_00293150(BattleActor* self);

void func_002949A0(BattleActor* self, s32 value);

class Battle2AAB30Object4;

void func_002AAB30(Battle2AAB30Object4* self, float amount, float amount2);

class Battle294670Object2;

void func_00294670(Battle294670Object2* self, bool force);

class Battle293600Object2;

void func_00293600(Battle293600Object2* self, s32 value);

class Battle293B60Object4;

void func_00293B60(Battle293B60Object4* self, s32 value);

u8 func_00290F90(const BattleObjectB84* object);

void func_002AC990(BattleActor* self, s32 value);

void func_0037BE60(BattleScript* self, s32 value, Battle37BE60Object2* object, void* object2)
{
    self->unk04 = (BattleActor*)object;
    self->unk08 = (BattleActor*)object2;

    switch (value)
    {
        case 0x20F:
        case 0x210:
        case 0x211:
            func_0037B6D0(self, 10, 0);
            return;
        case 1:
        case 530:
        case 0x213:
        case 0x2B1:
            func_0037B6D0(self, 30, 0);
            return;
        case 2:
        case 0x214:
        case 0x215:
            func_0037B6D0(self, 50, 0);
            return;
        case 690:
            func_0037B6D0(self, 60, 0);
            return;
        case 3:
        case 0x216:
        case 0x217:
            func_0037B6D0(self, 70, 0);
            return;
        case 4:
        case 0x218:
        case 0x219:
        case 0x2B3:
            func_0037B6D0(self, 90, 0);
            return;
        case 5:
            func_0037B6D0(self, 100, 0);
            return;
        case 0x21A:
        case 0x21B:
        case 540:
            func_0037B6D0(self, 0, 10);
            return;
        case 6:
        case 0x21D:
        case 0x21E:
            func_0037B6D0(self, 0, 30);
            return;
        case 7:
        case 0x21F:
        case 0x220:
            func_0037B6D0(self, 0, 50);
            return;
        case 8:
        case 0x221:
        case 0x222:
            func_0037B6D0(self, 0, 70);
            return;
        case 9:
        case 0x223:
        case 0x224:
            func_0037B6D0(self, 0, 90);
            return;
        case 10:
            func_0037B6D0(self, 0, 100);
            return;
        case 0xB:
        case 0x225:
        case 550:
            func_0037B6D0(self, 30, 30);
            return;
        case 0xC:
        case 0x227:
        case 0x228:
            func_0037B6D0(self, 50, 50);
            return;
        case 0xD:
        case 0x229:
        case 0x22A:
            func_0037B6D0(self, 70, 70);
            return;
        case 0xE:
        case 0x22B:
        case 0x22C:
            func_0037B6D0(self, 90, 90);
            return;
        case 0xF:
            func_0037B6D0(self, 100, 100);
            return;
        case 0x1B0:
        case 0x296:
            func_0037BB30(self, 20, 0);
            return;
        case 0x1B1:
        case 0x297:
            func_0037BB30(self, 50, 0);
            return;
        case 0x1B2:
            func_0037BB30(self, 100, 0);
            return;
        case 0x1B3:
            func_0037BB30(self, 500, 0);
            return;
        case 0x130:
            func_0037B8C0(self, 10);
            return;
        case 0x131:
            func_0037B8C0(self, 20);
            return;
        case 0x132:
            func_0037B8C0(self, 50);
            return;
        case 0x166:
            func_0037BB30(self, -100, 0);
            return;
        case 0x167:
            func_0037BB30(self, -500, 0);
            return;
        case 360:
            func_0037BB30(self, 0, -10);
            return;
        case 0x169:
            func_0037BB30(self, 0, -50);
            return;
        case 0x143:
            func_0037B6D0(self, 0, -90);
            return;
        case 0x10:
        case 0x11:
            func_00292CD0((BattleActor*)object, 0);
            func_002AD240((BattleActor*)object, (BattleActor*)object2);
            return;
        case 0x12:
        case 0x13:
            func_002944F0((BattleActor*)object, 0);
            func_002AD240((BattleActor*)object, (BattleActor*)object2);
            return;
        case 20:
        case 0x15:
            func_00293470((BattleActor*)object);
            func_002AD240((BattleActor*)object, (BattleActor*)object2);
            return;
        case 0x16:
        case 0x17:
            func_00293880((Battle293880Object3*)object, 0, 0);
            func_002AD240((BattleActor*)object, (BattleActor*)object2);
            return;
        case 0x18:
        case 0x19:
            func_00293150((BattleActor*)object);
            func_002AD240((BattleActor*)object, (BattleActor*)object2);
            return;
        case 240:
            func_002949A0((BattleActor*)object, 0);
            func_002AD240((BattleActor*)object, (BattleActor*)object2);
            return;
        case 0x1A:
        case 30:
            if (func_00291010((BattleActor*)object))
            {
                func_002AAB30((Battle2AAB30Object4*)object, 0.3f, 0.3f);
                func_002AD240((BattleActor*)object, (BattleActor*)object2);
            }

            return;
        case 0x1B:
            if (func_00291010((BattleActor*)object))
            {
                func_002AAB30((Battle2AAB30Object4*)object, 0.6f, 0.6f);
                func_002AD240((BattleActor*)object, (BattleActor*)object2);
            }

            return;
        case 0x1C:
            if (func_00291010((BattleActor*)object))
            {
                func_002AAB30((Battle2AAB30Object4*)object, 0.9f, 0.9f);
                func_002AD240((BattleActor*)object, (BattleActor*)object2);
            }

            return;
        case 0x1D:
            if (func_00291010((BattleActor*)object))
            {
                func_002AAB30((Battle2AAB30Object4*)object, 1.0f, 1.0f);
                func_002AD240((BattleActor*)object, (BattleActor*)object2);
            }

            return;
        case 0x1F:
            if (func_00291010((BattleActor*)object))
            {
                func_002AAB30((Battle2AAB30Object4*)object, 0.5f, 0.5f);
                func_002AD240((BattleActor*)object, (BattleActor*)object2);
            }

            return;
        case 0x20:
            if (func_00291010((BattleActor*)object))
            {
                func_002AAB30((Battle2AAB30Object4*)object, 0.7f, 0.7f);
                func_002AD240((BattleActor*)object, (BattleActor*)object2);
            }

            return;
        case 290:
            func_00294AA0((Battle294AA0Object3*)object, 0, 0);
            return;
        case 0x160:
            func_00292EA0((Battle292EA0Object2*)object, 0);
            func_0037BD80((BattleScript*)(Battle37BD80Object2*)self, 0);
            return;
        case 0x161:
            func_00294670((Battle294670Object2*)object, 0);
            return;
        case 0x162:
            func_00293600((Battle293600Object2*)object, 0);
            return;
        case 0x163:
            func_00293B60((Battle293B60Object4*)object, 0);
            return;
        case 0x98:
            if (func_00290F90((const BattleObjectB84*)self->unk04) || D_1B6468->unk2c_bits.bit6 != 0 || func_00290C30(self->unk04) != 0 || ((Battle37BE60Object2*)self->unk04)->unk5f0 & 0x100000 || (u32)resident_random_below(100) > 50)
            {
                ((Battle37BE60Object2*)self->unk04)->unk543_bits.bit5 = 0;
            }
            else
            {
                func_002907B0((Battle2907B0Object3*)self->unk04, 1, 0.0f);
            }

            return;
        case 0x99:
            if (func_00290F90((const BattleObjectB84*)self->unk04) || D_1B6468->unk2c_bits.bit6 != 0 || func_00290C30(self->unk04) != 0 || ((Battle37BE60Object2*)self->unk04)->unk5f0 & 0x100000 || (u32)resident_random_below(100) > 50)
            {
                ((Battle37BE60Object2*)self->unk04)->unk543_bits.bit5 = 0;
            }
            else
            {
                func_002907B0((Battle2907B0Object3*)self->unk04, 1, 0.1f);
            }

            return;
        case 0x9A:
            if (func_00290F90((const BattleObjectB84*)self->unk04) || D_1B6468->unk2c_bits.bit6 != 0 || func_00290C30(self->unk04) != 0 || ((Battle37BE60Object2*)self->unk04)->unk5f0 & 0x100000 || (u32)resident_random_below(100) > 50)
            {
                ((Battle37BE60Object2*)self->unk04)->unk543_bits.bit5 = 0;
            }
            else
            {
                func_002907B0((Battle2907B0Object3*)self->unk04, 1, 0.2f);
            }

            return;
        case 0x164:
            func_002907B0((Battle2907B0Object3*)object, 0, 0.5f);
            return;
        case 0xF1:
        case 0xF2:
        case 0xF3:
        case 0xF4:
        case 0xF5:
            func_002AC990((BattleActor*)object, value);
            return;
        case 0x102:
        case 0x284:
        case 0x285:
            func_002AC990((BattleActor*)object, 0x102);
            return;
        case 0x103:
            func_002AC990((BattleActor*)object, value);
            return;
        case 0xFC:
        case 640:
        case 0x281:
            func_002AC990((BattleActor*)object, 0xFC);
            return;
        case 0xFF:
        case 0x282:
        case 0x283:
            func_002AC990((BattleActor*)object, 0xFF);
            return;
        case 0xFD:
        case 0xFE:
        case 0x100:
        case 0x101:
            func_002AC990((BattleActor*)object, value);
            return;
        case 260:
        case 0x105:
        case 0x106:
        case 0x107:
        case 0x108:
        case 0x109:
            func_002AC990((BattleActor*)object, value);
            return;
        case 0x113:
        case 0x114:
        case 0x115:
            func_002AC990((BattleActor*)object, value);
            return;
        case 0x2B4:
        case 0x2B5:
            func_002AC990((BattleActor*)object, value);
            return;
    }
}

struct Battle37CB90Object5;

class Battle37CE00Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(s32 value0, s32 value1);

    u8 unk04[0x228];
    float unk22c;
};

class Battle37CB90Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    u8 unk04[0xF0];
    Battle37CB90Object5* unkf4[6];
    Battle37CE00Object* unk10c;
    u8 unk110[0x4];
    float unk114;
    u8 unk118;
    u8 unk119;
    u8 unk11a[6];
    float unk120[1];
};

struct Battle37CB90Object5
{
    u8 unk00[0xA56];
    s8 unka56;
};

extern float D_1B6688;

struct Battle37CFD0Object6;

bool func_0037CFD0(Battle37CFD0Object6* self, s32 value);

struct Battle37CE00Object3;

void func_0037CE00(Battle37CE00Object3* self, s32 value);

void func_0037CB90(Battle37CB90Object6* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        if (target->unk01 >= 6)
        {
            self->unk118 = 3;
        }

        Battle37CE00Object* target5 = self->unk10c;
        float value114 = self->unk114;

        if (target5 != 0)
        {
            float value22c = target5->unk22c;
            value22c -= 0.04f * D_1B6688;
            float scale = value22c;
            scale = ee_max(scale, 0.0f);
            self->unk10c->unk22c = scale;

            if (scale <= 0.0f)
            {
                Battle37CE00Object* target2 = self->unk10c;

                if (target2 != 0)
                {
                    target2->func_slot10();
                    self->unk10c = 0;
                }
            }
        }

        u8 value119 = self->unk119;

        if (value119 < 6)
        {
            func_0037CFD0((Battle37CFD0Object6*)self, value119);
            self->unk119++;
        }

        switch (self->unk118)
        {
            case 0:
                s32 state3 = 0;
                s32 state2 = 0;

                while (state2 < 6)
                {
                    if (self->unk11a[state2] <= 0)
                    {
                        if (!(value114 < self->unk120[state2]))
                        {
                            func_0037CE00((Battle37CE00Object3*)self, state2);
                            self->unk120[state2] += 6.0f;
                            self->unk11a[state2]++;
                        }
                    }
                    else
                    {
                        state3++;
                    }

                    state2++;
                }

                if (state3 == 6)
                {
                    self->unk118++;
                }

                break;
            case 1:
                if (!(value114 < 90.0f))
                {
                    self->unk118 = 3;
                }

                break;
            case 3:
                s32 state = 0;

                while (state < 6)
                {
                    if (self->unkf4[state] != 0)
                    {
                        self->unkf4[state]->unka56 = 1;
                        self->unkf4[state] = 0;
                    }

                    state++;
                }

                self->func_slot20(state);
                self->unk118++;
                return;
        }

        value114 += D_1B6688;
        self->unk114 = value114;
    }
}

class Battle37CE00Object;

struct Battle37CE00Object4
{
    u8 unk00[0x10];
};

struct Battle37CE00Object3
{
    u8 unk00[0x30];
    Battle37CE00Object4 unk30[12];
    u8 unkf0[0x4];
    s32 unkf4[6];
    Battle37CE00Object* unk10c;
    s32 unk110;
};

struct Battle37CE00Object2
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    u8 unk40[0x4];
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    u8 unk70[0x10];
    float unk80;
    float unk84;
    float unk88;
    u8 unk8c[0x8];
    s32 unk94;
};

struct Battle39FF00Object2;

s32 func_0039FF00(Battle39FF00Object2* self);

struct Battle39FE30Object2;

void* func_0039FE30(Battle39FE30Object2* self, s32 value);

struct Battle39FE80Object2;

void* func_0039FE80(Battle39FE80Object2* self, s32 value);

struct Battle39FF50Object3;

void func_0039FF50(Battle39FF50Object3* self, s32 value);

void func_0037CE00(Battle37CE00Object3* self, s32 value)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    Battle37CE00Object* target = self->unk10c;
    float scale = 1.0f - value / 9.0f;

    if (target != 0)
    {
        target->func_slot20((s32)&self->unk30[value], 0x41100000);
        self->unk10c->unk22c = scale;
    }

    s32 state2 = (u32)(128.0f * scale);
    s32 state = (self->unk110 & 0xFFFFFF) | (state2 & 0xFF) << 0x18;
    void* valuef4 = (void*)self->unkf4[value];

    if (valuef4 != 0)
    {
        s32 result = func_0039FF00((Battle39FF00Object2*)valuef4);

        if (result >= 0)
        {
            func_0039FE30((Battle39FE30Object2*)valuef4, result);
            Battle37CE00Object2* target2 = (Battle37CE00Object2*)func_0039FE80((Battle39FE80Object2*)valuef4, result);
            vector.x = 400.0f;
            vector.y = 400.0f;
            vector.z = 400.0f;
            vector2.x = 200.0f;
            vector2.y = 200.0f;
            vector2.z = 300.0f;
            target2->unk00 = vector;
            target2->unk10 = vector2;
            target2->unk30 = -150.0f;
            target2->unk34 = -2000.0f;
            target2->unk38 = 120.0f;
            target2->unk3c = 10.0f;
            target2->unk44 = state;
            vector3.x = 400.0f;
            vector3.y = 400.0f;
            vector3.z = 40.0f;
            vector4.x = 200.0f;
            vector4.y = 200.0f;
            vector4.z = 100.0f;
            target2->unk50 = vector3;
            target2->unk60 = vector4;
            target2->unk80 = -150.0f;
            target2->unk84 = -2000.0f;
            target2->unk88 = 10.0f;
            target2->unk94 = state;
            func_0039FF50((Battle39FF50Object3*)valuef4, result);
        }
    }
}

class Battle37CFD0Object4;
struct Battle37CFD0Object7
{
    u8 unk00[0x10];
};

struct Battle37CFD0Object6
{
    Battle37CFD0Object7 unk00[15];
    u8 unkf0[0x4];
    Battle37CFD0Object4* unkf4[17];
    float unk138;
    float unk13c;
    FieldVec4A unk140;
};

struct Battle37CFD0Object
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    u8 unk40[0x50];
    FieldVec4A unk90;
};

class Battle37CFD0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0xE0];
    FieldVec4A unk910;
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0x118];
    s8 unka54;
};

float func_004CC2D0(float angle, void* out);

float func_004CC690(float value0);

float func_004CC4D0(float value0);

struct Battle3A1AD0Object;

void* func_003A1AD0(Battle3A1AD0Object* self);

struct Battle3A16D0Object3;

s32 func_003A16D0(Battle3A16D0Object3* self, s32 value);

float func_00121FE0(s32 value0);

bool func_0037CFD0(Battle37CFD0Object6* self, s32 value)
{
    Battle37CFD0Object4* target;
    FieldVec4A* position;
    bool state;
    FieldVec4A* direction;
    Battle37CFD0Object* target2;
    FieldVec4A vector;
    FieldVec4A moved;
    target2 = (Battle37CFD0Object*)&self->unk00[value];
    direction = &target2->unk90;
    position = &target2->unk30;
    func_004CC2D0(3.1415927f * func_0010C8E0() / 4.0f, &vector);
    float* forward = &vector.z;
    direction->x = *forward * func_004CC690(self->unk13c);
    direction->z = *forward * func_004CC4D0(self->unk13c);
    direction->y = -vector.w;
    *position = self->unk140;
    FieldVec4A step = scaled(*direction, self->unk138);
    add_to(*position, step);
    moved = *position;
    direction->x = -direction->x;
    direction->y = -direction->y;
    direction->z = -direction->z;
    self->unk13c += 1.5707964f + 3.1415927f * func_0010C8E0();
    target = (Battle37CFD0Object4*)func_00100AC0(0xA60, 0);

    if (target != 0)
    {
        target = (Battle37CFD0Object4*)(s32)func_003A1AD0((Battle3A1AD0Object*)target);
    }

    if (target != 0)
    {
        target->unka54 = 0x10;
        state = 0;

        if (func_003A16D0((Battle3A16D0Object3*)target, 1) != 0)
        {
            target->func_slot20((s32)&target2->unk30);
            target->unk910 = *direction;
            target->unk938 = 1;
            target->unk828 = 1;
            target->unk82c = 0x3E4CCCCD;
            func_0039B040((Battle39B040Object2*)target, 0x1B, -1);

            if (target->func_slot108() != 0)
            {
                s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target, 0, 2);

                if (result >= 0)
                {
                    target->unk820 = 2;
                    target->unk824 = result;
                    state = 1;
                    self->unkf4[value] = target;
                }
            }
        }

        if (!state)
        {
            target->func_slot10();
            target = 0;
            func_00121FE0(0);
        }
    }

    return target != 0;
}

struct Battle37D290Object3;

struct Battle37D290Object2
{
    s32 unk00;
    u8 unk04[0x18];
    Battle37D290Object3* unk1c;
    s32 unk20;
    u8 unk24[0xE8];
    Battle37CE00Object* unk10c;
};

struct Battle37D290Object3
{
    s32 unk00[1];
};

extern u8 D_16BF60[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0037D290(Battle37D290Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BF60;
        Battle37CE00Object* target = self->unk10c;

        if (target != 0)
        {
            target->func_slot10();
            self->unk10c = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 state = self->unk1c->unk00[i];

                    if (state >= 0 && resident_sound_is_active(g_sound, state) != 0)
                    {
                        resident_sound_stop(g_sound, state, 0);
                        self->unk1c->unk00[i] = -1;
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

struct Battle37D400Object6
{
    s32 unk00;
};

struct Battle37D400Object5
{
    Battle37D400Object6 unk00[1];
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
    u8 unk26[0xA];
    u8 unk30[96];
    u8 unk90[96];
    BattleActor* unkf0;
    s32 unkf4[6];
    LibLight* unk10c;
    u32 unk110;
    s32 unk114;
    s8 unk118;
    s8 unk119;
    s8 unk11a[6];
    float unk120[6];
    float unk138;
    float unk13c;
    FieldVec4A unk140;
};

class Battle37D400Object4
{
public:
    u8 unk00[0x10];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(s32 value0, s32 value1);
};

extern Battle37D400Object4* D_1B6624;

static inline void construct_entries(u8* entry, u8* end)
{
    do
    {
        entry += 0x10;
    } while (entry != end);
}

static inline void set_color(LibLight* target, float red, float green, float blue, float alpha)
{
    target->color.x = red;
    target->color.y = green;
    target->color.z = blue;
    target->color.w = alpha;
}

static inline float scaled(const float& value, float scale)
{
    return value * scale;
}

s32 func_0037D400(Battle37D400Object5* self, BattleActor* object, u32 value)
{
    self->unk00[0].unk00 = (s32)D_15BE40;
    self->unk00[0].unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    s32 named6 = (s32)D_15BE60;
    self->unk00[0].unk00 = named6;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00[0].unk00 = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk25 = 0;
    self->unk00[0].unk00 = (s32)D_16BF60;
    construct_entries(self->unk30, self->unk90);
    construct_entries(self->unk90, (u8*)&self->unkf0);
    self->unkf0 = object;
    self->unk118 = 0;
    self->unk119 = 0;
    s32 state = 0;
    self->unk114 = 0;

    while (state < 6)
    {
        self->unkf4[state] = 0;
        self->unk11a[state] = 0;
        self->unk120[state] = 6.0f * (float)state;
        state++;
    }

    self->unk10c = 0;
    self->unk110 = value;
    float scale2;
    float radius;
    float height;
    float half = 0.5f;
    height = object->unk698;
    radius = object->unk520;
    scale2 = half * height;
    self->unk138 = ee_max(scale2, radius);
    self->unk138 += 95.0f;
    const FieldVec4A* position = &object->position;
    self->unk140 = *position;
    self->unk140.y -= scale2;
    self->unk13c = 3.1415927f * (2.0f * func_0010C8E0());
    LibLight* target = new (0) LibLight;

    if (target != 0)
    {
        self->unk10c = target;
        target->kind = 5;
        target->falloff = 2;

        switch (target->falloff)
        {
            case 0:
            case 1:
                target->cutoff_attenuation = target->range / target->cutoff_distance;
                break;
            case 2:
                float value268 = target->range;
                float value27c = target->cutoff_distance;
                target->cutoff_attenuation = value268 * value268 / (value27c * value27c);
                break;
        }

        set_color(target, (float)(u32)(self->unk110 & 0xFF) / 255.0f, (float)(u32)((self->unk110 >> 8) & 0xFF) / 255.0f, (float)(u32)((self->unk110 >> 16) & 0xFF) / 255.0f, 1.0f);
        target->range = 250.0f;

        switch (target->falloff)
        {
            case 0:
            case 1:
                target->cutoff_attenuation = target->range / target->cutoff_distance;
                break;
            case 2:
                float value2682 = target->range;
                float value27c2 = target->cutoff_distance;
                target->cutoff_attenuation = value2682 * value2682 / (value27c2 * value27c2);
                break;
        }

        target->mask = 3;
        target->unk289 = 1;
        target->unk288 = 1;
        target->unk28e = 1;
        target->has_cutoff = 1;
        target->cutoff_distance = 600.0f;

        switch (target->falloff)
        {
            case 0:
            case 1:
                target->cutoff_attenuation = target->range / target->cutoff_distance;
                break;
            case 2:
                float value2683 = target->range;
                float value27c3 = target->cutoff_distance;
                target->cutoff_attenuation = value2683 * value2683 / (value27c3 * value27c3);
                break;
        }

        D_1B6624->func_slot24((s32)target, -1);
    }

    return (s32)self;
}

struct Battle37D8E0Object4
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
    BattleActor* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

float func_003AD5A0(void* object0);

struct Battle3AC5F0Object5;

s32 func_003AC5F0(Battle3AC5F0Object5* self);

struct Battle3C8390Object2;

s32 func_003C8390(Battle3C8390Object2* self, s32 value, float amount, float amount2);

BattleClass15EF20* func_003ACF40(void* self, void* object);

void func_0037D8E0(BattleScript* self)
{
    Battle37D8E0Object4 data;
    FieldVec4A vector;
    data.unk20 = 0;
    data.unk1c = 0;
    data.unk14 = 0;
    data.unk18 = 0;
    data.unk00 = (s32)&self->unkd8;
    data.unk04 = 0;
    data.unk08 = 1;
    data.unk0c = 2;
    BattleActor* target2 = (BattleActor*)self->unk58[0];
    vector = target2->position;
    float result = func_003AD5A0(&vector);
    data.unk10 = (s32)&vector;
    vector.y = result;
    data.unk18 = (s32)&target2->rotation;
    data.unk24 = self->unk54;
    data.unk30 = 0xD;
    data.unk34 = 25.0f;
    data.unk28 = target2;
    data.unk2c = 0;
    BattleClass170160* target = (BattleClass170160*)func_003AC5F0((Battle3AC5F0Object5*)&data);

    if (target != 0)
    {
        if (self->unkd6_bits.bit6 != 0)
        {
            target->unk394 = from_sixteenths(self->unk54->func_slotC8());
        }

        func_003C8390((Battle3C8390Object2*)target, 4, 3.0f, 5.0f);
        func_003C8390((Battle3C8390Object2*)target, 4, 17.0f, 20.0f);
        func_003C8390((Battle3C8390Object2*)target, 4, 40.0f, 45.0f);
        func_003C8390((Battle3C8390Object2*)target, 4, 75.0f, 200.0f);
    }

    self->unk48 = func_003ACF40(target2, (void*)func_001F24C0(&self->unkd8, 3));
}

struct Battle386250Object6;

struct Battle386250Object7;

void func_00386250(Battle386250Object6* self, Battle386250Object7* value, float amount);

void func_0037D8E0(BattleScript* self);

void func_0037DAA0(BattleScript* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                if (self->unkd6_bits.bit3 == 0)
                {
                    func_00386250((Battle386250Object6*)self, 0, 4.0f);
                }

                func_0037D8E0(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 240.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_12;
                    }
                }
                else
                {
                block_12:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 360.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

struct Battle37DC00Object
{
    u8 unk00[0x364];
    float unk364;
    u8 unk368[0x4];
    u8 unk36c;
    s8 unk36d;
};

void func_0037DC00(Battle37DC00Object* self)
{
    if (self->unk364 == 0.0f)
    {
        u8 value36c = self->unk36c;

        if (value36c < 2)
        {
            self->unk36c = 2;
            self->unk36d = 1;
        }
        else if (value36c < 4)
        {
            self->unk36d = 1;
        }
    }

    self->unk364 += g_frame_ticks;
}

struct Battle37DC70Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x250];
    u8 unk2d0[56];
    float unk308[11];
    BattleActor* unk334;
    void* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
};

struct Battle37DC70Object2
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle37DC70Object3
{
    BattleActor* unk00;
};

struct Battle37DC70Object6
{
    u8 unk00[0x30];
};

struct Battle272A10Object;

s32 func_00272A10(Battle272A10Object* value, void* value2, void* value3, void* value4, s8 value5, u8 value6, s8 value7, void* value8, void* value9, s32 value10, u8 value11, u8 value12);

float func_00298760(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

void func_0037DC70(Battle37DC70Object5* value, s32 value2)
{
    Battle37DC70Object6 data;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;

    if (D_1B6468->unk68->unk01 <= 5)
    {
        BattleActor* target3 = value->unk334;
        Battle37DC70Object2* target2 = (Battle37DC70Object2*)target3->owner;

        if (target2 != 0)
        {
            s32 result = func_00272A10((Battle272A10Object*)target2, value->unk338, value->unk2d0, &data, 4, (func_0028FDF0(target3, value->unk338) & 0xFF) + 1 & 0xFF, 0, 0, 0, 0, 0, 1);
            vector = value->unk60;
            vector2 = value->unk70;
            vector.y -= 300.0f * vector2.x;
            vu0_load_vf2(&vector);
            Battle37DC70Object3* target = (Battle37DC70Object3*)&data;
            s32 state4 = 0;

            while (state4 < result)
            {
                BattleActor* state2 = target->unk00;
                bool state5 = 0;
                s32 state3 = 0;

                while (state3 < 0xB)
                {
                    if (target2->unk78[state3] == (s32)state2)
                    {
                        if (value->unk308[state3] <= 0.0f && !func_00291010(state2) && !func_00290FD0((const BattleObjectB84*)state2) && func_00290C30(state2) == 0)
                        {
                            state5 = 1;
                            value->unk308[state3] = value->unk350;
                        }

                        break;
                    }

                    state3++;
                }

                if (state5)
                {
                    vu0_load_vf1(((u8*)&state2->position));
                    vu0_store_difference_vf1_vf2(&vector3);
                    func_004CF5E0(&vector3);
                    vector3.w = 0.0f;
                    vu0_load_vf3(&vector3);
                    vu0_store_moved_back_vf1_vf3(&vector4);
                    vector4.y += 0.0001f;
                    func_00298760(value->unk338, state2, &vector4, value->unk358, value->unk35c, &vector, (s32)(value->unk394 * value2), 0, 0);
                }

                target++;
                state4++;
            }
        }
    }
}

struct Battle37DEE0Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    FieldVec4A unk70;
};

class Battle37DEE0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xE8];
    FieldVec4A unk910;
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0x30];
    s8 unk96c;
    u8 unk96d[0x3];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
};

struct Battle37DEE0Object3
{
    FieldVec4A size;
    u8 unk10[32];
    float unk30;
    float unk34;
};

static inline void set_area(Battle37DEE0Object3* area, const FieldVec4A& size, const FieldVec4A& offset, float start, float end)
{
    area->size = size;
    vu0_scale_xyz(area->unk10, &offset, 0.5f);
    area->unk30 = start;
    area->unk34 = end;
    area->unk34 *= 0.5f;
}

static inline void place(FieldVec4A* vector, float x, float y, float z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

void func_0037DEE0(Battle37DEE0Object5* value, u8 value2)
{
    float scale3;
    float scale2;
    s32 state;
    Battle37DEE0Object2* target;
    bool state2;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    FieldVec4A vector5;

    if (D_1B6468->unk68->unk01 <= 5)
    {
        vector = value->unk60;
        vector2 = value->unk70;
        clear_vector((LibVector4*)&vector3);
        clear_vector((LibVector4*)&vector4);
        vector.y -= 300.0f * vector2.x;

        if (value2 == 0)
        {
            vector3.x = 2000.0f;
            vector3.y = 2000.0f;
            vector4.x = -1500.0f;
            vector4.y = -1500.0f;
            scale3 = -500.0f;
            scale2 = -350.0f;
        }
        else
        {
            vector3.x = 1250.0f;
            vector3.y = 1250.0f;
            vector4.x = 1000.0f;
            vector4.y = 1000.0f;
            scale3 = -300.0f;
            scale2 = -200.0f;
        }

        vector5.z = battle_random_fraction();
        vector5.y = -0.5f;
        vector5.x = battle_random_fraction();
        state = 0;

        while (state < 2)
        {
            Battle37DEE0Object2* made = (Battle37DEE0Object2*)func_00100AC0(0xAC0, 0);

            if (made != 0)
            {
                made = (Battle37DEE0Object2*)(s32)func_003977D0((Battle3977D0Object*)made);
            }

            target = made;

            if (target != 0)
            {
                target->unk938 = 1;

                if (value2 == 0)
                {
                    target->unk96c = 0x20;
                    func_003AE210((Battle3AE210Object*)target, 0x80FFE5A0, 0, 400.0f, 50.0f, 10.0f);
                }
                else
                {
                    func_0039B040((Battle39B040Object2*)target, 0x12, 3);
                    func_003AE210((Battle3AE210Object*)target, 0x60808080, 0x60808080, 400.0f, 50.0f, 10.0f);
                }

                target->func_slot20(&vector);
                Battle37DEE0Object3* area = (Battle37DEE0Object3*)&target->unk970;
                target->unk970 = vector3;
                vu0_scale_xyz(area->unk10, &vector4, 0.5f);
                area->unk30 = scale3;
                area->unk34 = scale2;
                area->unk34 *= 0.5f;
                Battle37DEE0Object3* area2 = (Battle37DEE0Object3*)&target->unk9b0;
                area2->size = vector3;
                vu0_scale_xyz(area2->unk10, &vector4, 0.5f);
                area2->unk30 = scale3;
                area2->unk34 = scale2;
                area2->unk34 *= 0.5f;

                if (state > 0)
                {
                    float x = vector5.x;
                    vector5.x = -vector5.z;
                    vector5.z = x;
                }

                target->unk910 = vector5;
                state2 = 0;

                if (target->func_slot108() != 0)
                {
                    s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target, 0, 2);

                    if (result >= 0)
                    {
                        state2 = 1;
                        target->unk820 = 2;
                        target->unk824 = result;
                    }
                }

                if (!state2)
                {
                    target->func_slot10();
                    func_00121FE0(0);
                }
            }

            state++;
        }
    }
}

struct Battle37E2E0Parameters
{
    FieldVec4A position;
    u8 unk10[0x20];
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x14];
    float unk50;
    float unk54;
    u8 unk58[0x8];
    float unk60;
    float unk64;
    u8 unk68[0x8];
    float unk70;
    float unk74;
    u8 unk78[0x4];
    float unk7c;
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    u8 unk90[0x4];
    s32 unk94;
    u8 unk98[0x4];
    float unk9c;
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x10];
    float unkbc;
    float unkc0;
    u8 unkc4[0xC];
    s32 unkd0;
    float unkd4;
    float unkd8;
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x4C];
};

class Battle37E2E0Object
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(void* value0);

    virtual void func_slot10(void* value0);
};

struct Battle37E2E0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x410];
    Battle37E2E0Object* unk480;
    u8 unk484[0x11];
    s8 unk495;
};

struct FieldArgumentStore12;

void* func_0039C290(FieldArgumentStore12* self);

u32 func_003AF360(void* object);

void func_0037E2E0(Battle37E2E0Object2* self)
{
    Battle37E2E0Parameters data;
    Battle37E2E0Object* target = (Battle37E2E0Object*)operator new(0x10, 0);

    if (target != 0)
    {
        target = (Battle37E2E0Object*)(s32)func_0039C290((FieldArgumentStore12*)target);
    }

    if (target != 0)
    {
        target->func_slot10(&data);
        data.position = self->unk60;
        data.position.y -= 300.0f;
        data.unk88 = 1;
        data.unk8c = 8.0f;
        data.unk94 = 3;
        data.unk9c = 300.0f;
        data.unk80 = func_003AF360(D_1B6468->unk18->unke4);
        data.unk30 = 200.0f;
        data.unk34 = 200.0f;
        data.unk38 = 200.0f;
        data.unka0 = 4;
        data.unka8 = 1.5f;
        data.unkd8 = 200.0f;
        data.unk50 = -1.5707964f;
        data.unk54 = 3.7699115f;
        data.unk60 = -0.47123894f;
        data.unk64 = 0.94247788f;
        data.unk70 = -1.5707964f;
        data.unk74 = -3.7699115f;
        data.unk7c = 1.0f;
        data.unkbc = 4.5f;
        data.unkc0 = 4.5f;
        data.unkd0 = 3;
        data.unkd4 = 0.5f;
        data.unkdc = 24;
        data.unke0 = 10;

        if (target->func_slot0C(&data) != 0)
        {
            self->unk480 = target;
        }
        else
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            FlushCache(0);
        }
    }

    self->unk495 = 0;
}

struct Battle37E480Parameters
{
    FieldVec4A position;
    u8 unk10[0x30];
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    u8 unk60[0x4];
    float unk64;
    float unk68;
    float unk6c;
    u8 unk70[0x4];
    float unk74;
    float unk78;
    u8 unk7c[0x10];
    float unk8c;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    u8 unka0[0x4];
    s32 unka4;
    s32 unka8;
    u8 unkac[0x4];
};

class Battle37E480Object
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(void* parameters);

    virtual void func_slot10(void* value0);
};

struct Battle37E480Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x40C];
    Battle37E480Object* unk47c;
    u8 unk480[0x4];
    s32 unk484;
};

void* func_00398230(FieldArgumentStore12* self);

void func_0037E480(Battle37E480Object2* self, float height)
{
    Battle37E480Parameters data;
    Battle37E480Object* target = (Battle37E480Object*)operator new(0x10, 0);

    if (target != 0)
    {
        target = (Battle37E480Object*)(s32)func_00398230((FieldArgumentStore12*)target);
    }

    if (target != 0)
    {
        target->func_slot10(&data);
        data.position = self->unk60;
        data.position.y -= 300.0f;
        data.unk58 = 1;
        data.unk5c = 50.0f;
        data.unk64 = 300.0f;
        data.unk50 = self->unk484;
        data.unk54 = 1;
        data.unk68 = 300.0f;
        data.unk6c = 2000.0f;
        data.unk74 = -100.0f;
        data.unk78 = -200.0f;
        data.unk40 = 128.0f;
        data.unk44 = 92.0f;
        data.unk48 = 255.0f;
        data.unk4c = 128.0f;
        data.unk8c = 15.0f;
        data.unk90 = 5.0f;
        data.unk94 = 5.0f;
        data.unk98 = 20.0f;
        data.unk9c = 5.0f;
        data.unka4 = 6;
        data.unka8 = 300;

        if (target->func_slot0C(&data) != 0)
        {
            self->unk47c = target;
            return;
        }

        if (target != 0)
        {
            target->func_slot08(1);
        }

        FlushCache(0);
    }
}

class Battle37E5E0Object2;
class Battle37E5E0Object3;
class Battle37E5E0Object4;
class Battle37E5E0Object18;
class Battle37E5E0Object5;
class Battle37E5E0Object8;
class Battle37E5E0Object6;
class Battle37E5E0Object19;
struct Battle37E5E0Object9;

struct Battle37E5E0Object12
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x224];
    u8 unk2a4;
    u8 unk2a5[0x63];
    s32 unk308[11];
    BattleActor* unk334;
    u8 unk338[0x30];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e;
    u8 unk36f[0x2E];
    s8 unk39d;
    u8 unk39e[0xC2];
    FieldVec4A unk460;
    Battle37E5E0Object2* unk470;
    Battle37E5E0Object3* unk474;
    Battle37E5E0Object4* unk478;
    Battle37E5E0Object6* unk47c;
    Battle37E5E0Object5* unk480;
    s32 unk484;
    u8 unk488[0xC];
    u8 unk494;
    u8 unk495;
};

class Battle37E5E0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x81C];
    u8 unk820[1];
};

class Battle37E5E0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(void* value0);

    u8 unk04[0x228];
    float unk22c;
    u8 unk230[0x38];
    float unk268;
    u8 unk26c[0x10];
    float unk27c;
    float unk280;
    u8 unk284[0x7];
    u8 unk28b;
};

class Battle37E5E0Object4
{
public:
    Battle37E5E0Object18* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);
};

class Battle37E5E0Object18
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

class Battle37E5E0Object5
{
public:
    Battle37E5E0Object8* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual u8 func_slot18();
};

class Battle37E5E0Object8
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

    virtual float func_slotFC();

    u8 unk04[0xA7C];
    Battle37E5E0Object9* unka80;
    u8 unka84[0x114];
    s32 unkb98;
};

class Battle37E5E0Object6
{
public:
    Battle37E5E0Object19* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(void* value0);

    virtual void func_slot10(void* value0);

    virtual void func_slot14();

    virtual u8 func_slot18();
};

class Battle37E5E0Object19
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

    virtual float func_slotFC();
};

struct Battle37E5E0Object13
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
};

struct Battle37E5E0Object9
{
    u8 unk00[0x80];
    float unk80;
    float unk84;
    float unk88;
};

class Battle37E5E0Object11
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle3B2750Object11;

struct Battle270810Object6;

void func_00270810(Battle270810Object6* self, const FieldVec4A* object);

struct Battle37E2E0Object2;

void func_0037E2E0(Battle37E2E0Object2* self);

void func_003AA9E0(u8* object, float value);

void func_003AA9B0(u8* object, s32 value, u8 value2);

u32 func_003AA980(u8* object, u8 value);

struct Battle37DEE0Object5;

void func_0037DEE0(Battle37DEE0Object5* value, u8 value2);

struct Battle37DC70Object5;

void func_0037DC70(Battle37DC70Object5* value, s32 value2);

struct Battle39C3A0Object;

void func_0039C3A0(Battle39C3A0Object* self, FieldVec4A* object, void* object2, s32 value);

struct Battle37E5E0Parameters
{
    FieldVec4A position;
    u8 unk10[0x30];
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    u8 unk60[0x4];
    float unk64;
    float unk68;
    float unk6c;
    u8 unk70[0x4];
    float unk74;
    float unk78;
    u8 unk7c[0x4];
    float unk80;
    u8 unk84[0x8];
    float unk8c;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    float unka0;
    s32 unka4;
    s32 unka8;
    u8 unkac[0x4];
};

static inline void set_all(FieldVec4A* vector, float value)
{
    vector->x = value;
    vector->y = value;
    vector->z = value;
    vector->w = value;
}

static inline void set_radius(Battle37E5E0Object3* light, float radius)
{
    light->unk268 = radius;

    switch (light->unk28b)
    {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            float value268 = light->unk268;
            float value27c = light->unk27c;
            light->unk280 = value268 * value268 / (value27c * value27c);
            break;
    }
}

static inline float decay(float value, s32 steps, float fraction)
{
    for (s32 i = 0; i < steps; i++)
    {
        value *= 0.96f;
    }

    if (!(fraction <= 0.0f))
    {
        value -= 0.04f * value * fraction;
    }

    return value;
}

void func_0037E5E0(Battle37E5E0Object12* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) || D_1B6468->unk68->unk01 >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    float time = self->unk368;

    switch (self->unk36c)
    {
        case 0:
            {
                FieldVec4A size;
                FieldVec4A position;
                size = self->unk70;
                float scale = size.x;
                scale += 0.033333335f * D_1B6688;
                scale = ee_min(scale, 1.0f);
                set_all(&size, scale);
                self->unk70 = size;
                float shown = 0.75f * scale;
                set_all(&size, shown);
                func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&size);
                position = self->unk334->position;
                float half = 0.5f * (float)self->unk334->unk698;
                position.y += 300.0f - half;
                float ground = func_003AD5A0(&position);
                float height = position.y;

                if (!(scale < 1.0f))
                {
                    self->unk36c = 1;
                    func_0037E480((Battle37E480Object2*)self, ground < height ? height - ground : 0.0f);
                    time = 45.0f;
                    func_0037E2E0((Battle37E2E0Object2*)self);
                }

                height = ee_min(height, ground);
                position.y = height;
                self->unk60 = position;
                position.y -= 300.0f * scale;

                if (self->unk470 != 0)
                {
                    self->unk470->func_slot20(&position);
                    func_003AA9E0((u8*)self->unk470, 430.0f * scale);
                    u8 alpha = (u32)(80.0f * scale);
                    func_003AA9B0((u8*)self->unk470, alpha << 24, 0x81);
                }

                if (self->unk474 != 0)
                {
                    self->unk474->func_slot20(&position);
                    self->unk474->unk22c = scale;
                }

                break;
            }
        case 1:
            {
                FieldVec4A flicker;
                FieldVec4A size;

                if (self->unk478 != 0 && self->unk36d <= 2)
                {
                    self->unk478->unk00->func_slotFC();
                }

                float flash = 0.95f + 0.099999964f * battle_random_fraction();
                set_all(&flicker, flash);
                self->unk70 = flicker;
                size = self->unk40;

                if (!(size.x <= 0.75f))
                {
                    float scale = size.x - 0.033333335f;
                    scale = ee_max(scale, 0.75f);
                    set_all(&size, scale);
                    func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&size);

                    if (self->unk470 != 0)
                    {
                        float fade = (float)(u32)func_003AA980((u8*)self->unk470, 0x81);
                        fade -= 3.5555556f;
                        fade = ee_max(fade, 80.0f);
                        u8 alpha = (u32)fade;
                        func_003AA9B0((u8*)self->unk470, alpha << 24, 0x81);
                    }

                    if (self->unk474 != 0)
                    {
                        float bright = self->unk474->unk22c;
                        bright -= 0.044444446f;
                        bright = ee_max(bright, 1.0f);
                        self->unk474->unk22c = bright;
                        set_radius(self->unk474, 400.0f * bright);
                    }
                }

                if (self->unk495 != 0)
                {
                    self->unk495 = 0;

                    if (self->unk480 != 0)
                    {
                        self->unk480->unk00->func_slotFC();
                    }
                }

                if (!(time < 45.0f))
                {
                    if (self->unk36d <= 2)
                    {
                        if (self->unk36e == 0)
                        {
                            if (self->unk47c == 0 || !(self->unk47c->func_slot18() & 0xFF))
                            {
                                FieldVec4A normal;
                                FieldVec4A large;
                                FieldVec4A burst;
                                set_all(&normal, 1.0f);
                                self->unk70 = normal;
                                set_all(&large, 1.5f);
                                func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&large);

                                if (self->unk470 != 0)
                                {
                                    float fade = 160.0f;
                                    fade = ee_min(fade, 255.0f);
                                    u8 alpha = (u32)fade;
                                    func_003AA9B0((u8*)self->unk470, alpha << 24, 0x81);
                                }

                                if (self->unk474 != 0)
                                {
                                    self->unk474->unk22c = 2.0f;
                                    set_radius(self->unk474, 800.0f);
                                }

                                if (self->unk47c != 0 && D_1B6468->unk68->unk01 <= 5)
                                {
                                    self->unk47c->unk00->func_slotFC();
                                }

                                func_0037DEE0((Battle37DEE0Object5*)self, 0);
                                self->unk495 = 1;
                                set_all(&burst, 1.2f);
                                self->unk70 = burst;
                                self->unk36e = 1;
                            }
                        }
                        else
                        {
                            for (s32 i = 0; i < 11; i++)
                            {
                                self->unk308[i] = 0;
                            }

                            func_0037DC70((Battle37DC70Object5*)self, 0x100);
                            self->unk36e = 0;
                            time = 0.0f;
                            self->unk36d++;
                        }
                    }
                    else
                    {
                        FieldVec4A normal;
                        self->unk36c = 2;
                        self->unk36d = 0;
                        set_all(&normal, 1.0f);
                        self->unk70 = normal;
                    }
                }
                else
                {
                    func_0037DC70((Battle37DC70Object5*)self, 0x1A);
                }

                break;
            }
        case 2:
            self->unk36c = 3;

            if (self->unk480 != 0)
            {
                Battle37E5E0Object13 near_offset;
                Battle37E5E0Object13 far_offset;
                Battle37E5E0Object8* trail = self->unk480->unk00;
                trail->unkb98 = 0x3F99999A;
                near_offset.unk00 = -500.0f;
                near_offset.unk04 = -500.0f;
                near_offset.unk08 = -500.0f;
                far_offset.unk00 = -300.0f;
                far_offset.unk04 = -300.0f;
                far_offset.unk08 = -300.0f;
                func_0039C3A0((Battle39C3A0Object*)trail, (FieldVec4A*)&near_offset, &far_offset, 1);
                Battle37E5E0Object9* shape = trail->unka80;
                shape->unk80 = -200.0f;
                shape->unk84 = -150.0f;
                shape->unk88 = -1.0f;
            }
        case 3:
            {
                FieldVec4A size;
                FieldVec4A position;
                bool last = self->unk36d != 0;
                float rate;

                if (!last)
                {
                    rate = 0.05f;
                }
                else
                {
                    rate = 0.035714287f;
                }

                size = self->unk70;
                float scale = size.x;
                scale -= D_1B6688 * rate;
                scale += 0.1f - 0.2f * battle_random_fraction();

                if (!last)
                {
                    scale = ee_max(scale, 0.15f);
                }
                else
                {
                    scale = ee_max(scale, 0.0f);
                }

                set_all(&size, scale);
                self->unk70 = size;

                if (last)
                {
                    func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&size);
                }

                position = self->unk60;
                position.y -= 300.0f * scale;

                if (self->unk470 != 0)
                {
                    self->unk470->func_slot20(&position);
                    func_003AA9E0((u8*)self->unk470, 430.0f * scale);

                    if (last)
                    {
                        u8 alpha = (u32)scale;
                        func_003AA9B0((u8*)self->unk470, alpha << 24, 0x81);
                    }
                }

                if (self->unk474 != 0)
                {
                    self->unk474->func_slot20(&position);
                    self->unk474->unk22c = scale;
                }

                if (self->unk480 != 0 && !(self->unk480->func_slot18() & 0xFF))
                {
                    if (self->unk480 != 0)
                    {
                        self->unk480->func_slot08(1);
                    }

                    self->unk480 = 0;
                    func_00121FE0(0);
                }

                if ((!last && scale <= 0.2f) || (last && scale <= 0.0f))
                {
                    if (self->unk478 != 0)
                    {
                        if (self->unk478 != 0)
                        {
                            self->unk478->func_slot08(1);
                        }

                        self->unk478 = 0;
                    }

                    if (self->unk47c != 0)
                    {
                        if (self->unk47c != 0)
                        {
                            self->unk47c->func_slot08(1);
                        }

                        self->unk47c = 0;
                    }

                    func_00121FE0(0);

                    if (!last)
                    {
                        self->unk36c = 4;
                    }
                    else
                    {
                        FieldVec4A none;
                        self->unk36c = 5;
                        clear_vector((LibVector4*)&none);
                        func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&none);
                    }

                    time = 0.0f;
                    self->unk460 = self->unk60;
                }

                break;
            }
        case 4:
            if (!(time < 6.0f))
            {
                FieldVec4A size;
                size = self->unk70;
                float scale = size.x;

                if (scale < 1.7f || self->unk494 == 0)
                {
                    FieldVec4A position;
                    scale += 0.068f * D_1B6688;
                    scale = ee_min(scale, 1.7f);
                    set_all(&size, scale);
                    self->unk70 = size;
                    position = self->unk460;
                    position.y += 300.0f * scale;
                    self->unk60 = position;

                    if (self->unk494 == 0 && !(scale < 1.0f))
                    {
                        if (self->unk36e == 0)
                        {
                            func_0037DEE0((Battle37DEE0Object5*)self, 1);
                            self->unk36e = 1;
                        }
                        else
                        {
                            for (s32 i = 0; i < 11; i++)
                            {
                                self->unk308[i] = 0;
                            }

                            func_0037DC70((Battle37DC70Object5*)self, 0x180);
                            self->unk494 = 1;
                        }
                    }

                    if (self->unk474 != 0 && self->unk474->unk22c < 2.0f)
                    {
                        float bright = 2.0f * (0.2f * (time - 6.0f));
                        bright = ee_min(bright, 2.0f);
                        self->unk474->unk22c = bright;
                        set_radius(self->unk474, 600.0f * bright);
                    }
                }
                else
                {
                    FieldVec4A shrunk;
                    shrunk = self->unk40;
                    s32 steps = D_1B6688;
                    float fraction = D_1B6688 - (float)steps;
                    float width = decay(shrunk.x, steps, fraction);
                    set_all(&shrunk, width);
                    func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&shrunk);

                    if (width < 0.05f)
                    {
                        self->unk36c = 5;
                        time = 0.0f;
                    }

                    if (self->unk474 != 0)
                    {
                        float bright = decay(self->unk474->unk22c, steps, fraction);
                        self->unk474->unk22c = bright;
                        set_radius(self->unk474, 600.0f * bright);
                    }

                    if (self->unk470 != 0)
                    {
                        float fade = decay((float)(u32)func_003AA980((u8*)self->unk470, 0x81), steps, fraction);
                        u8 alpha = (u32)fade;
                        func_003AA9B0((u8*)self->unk470, alpha << 24, 0x81);
                    }
                }

                if (self->unk47c == 0 && D_1B6468->unk68->unk01 <= 5)
                {
                    Battle37E5E0Parameters data;
                    Battle37E5E0Object6* made = (Battle37E5E0Object6*)func_00100AC0(0x10, 0);

                    if (made != 0)
                    {
                        made = (Battle37E5E0Object6*)(s32)func_00398230((FieldArgumentStore12*)made);
                    }

                    Battle37E5E0Object6* target = made;

                    if (target != 0)
                    {
                        target->func_slot10(&data);
                        data.position = self->unk60;
                        data.unk58 = 1;
                        data.unk5c = 30.0f;
                        data.unk64 = 50.0f;
                        data.unk50 = self->unk484;
                        data.unk54 = 1;
                        data.unk68 = 600.0f;
                        data.unk6c = 800.0f;
                        data.unk74 = -30.0f;
                        data.unk78 = -350.0f;
                        data.unk40 = 128.0f;
                        data.unk44 = 92.0f;
                        data.unk48 = 255.0f;
                        data.unk4c = 128.0f;
                        data.unk80 = 48.0f;
                        data.unk8c = 30.0f;
                        data.unk90 = 0.0f;
                        data.unk94 = 10.0f;
                        data.unk98 = 30.0f;
                        data.unk9c = 10.0f;
                        data.unka0 = 4.0f;
                        data.unka4 = 10;
                        data.unka8 = 300;

                        if (target->func_slot0C(&data) != 0)
                        {
                            self->unk47c = target;
                            target->unk00->func_slotFC();
                        }
                        else
                        {
                            if (target != 0)
                            {
                                target->func_slot08(1);
                            }

                            func_00121FE0(0);
                        }
                    }
                }
            }
            else
            {
                FieldVec4A size;
                FieldVec4A position;
                size = self->unk70;
                position = self->unk460;
                position.y += 300.0f * size.x;
                self->unk60 = position;
            }

            break;
        case 5:
            if (!(time < 30.0f))
            {
                self->unk39d = 1;

                if (self->unk470 != 0)
                {
                    ((Battle37E5E0Object11*)self->unk470->unk820)->func_slot0C();
                    self->unk470 = 0;
                }

                if (self->unk478 != 0)
                {
                    self->unk478->func_slot08(1);
                }

                self->unk478 = 0;

                if (self->unk47c != 0)
                {
                    self->unk47c->func_slot08(1);
                }

                self->unk47c = 0;

                if (self->unk480 != 0)
                {
                    self->unk480->func_slot08(1);
                }

                self->unk480 = 0;

                if (self->unk474 != 0)
                {
                    self->unk474->func_slot10();
                    self->unk474 = 0;
                }

                func_00121FE0(0);
            }

            break;
    }

    time += D_1B6688;
    self->unk368 = time;
}

class Battle37F930Object;
class Battle37F930Object3;

struct Battle37F930Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x2D0];
    float unk350;
    u8 unk354[0x46];
    s8 unk39a;
    u8 unk39b[0xD5];
    Battle37F930Object* unk470;
    Battle37F930Object3* unk474;
};

class Battle37F930Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x110];
    s32 unk938;
    u8 unk93c[0x14];
    float unk950;
    s32 unk954;
    s32 unk958;
};

class Battle37F930Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x21C];
    s32 unk220;
    float unk224;
    float unk228;
    s32 unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
};

struct Battle270480Object4;

void func_00270480(Battle270480Object4* self, u8 value);

struct Battle3AAC80Object2;

void* func_003AAC80(Battle3AAC80Object2* self);

s32 func_0037F930(Battle37F930Object5* self, void* object, s32 value, s32 value2, s32 value3)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    bool state;

    if (func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&vector);
    self->unk70 = vector;
    func_00270480((Battle270480Object4*)self, 2);
    func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&vector);
    Battle37F930Object* target2 = (Battle37F930Object*)func_00100AC0(0x960, 0);

    if (target2 != 0)
    {
        target2 = (Battle37F930Object*)func_003AAC80((Battle3AAC80Object2*)target2);
    }

    if (target2 != 0 && target2 != 0)
    {
        vector2 = self->unk60;
        vector2.y -= 300.0f;
        target2->func_slot20(&vector2);
        target2->unk950 = 430.0f;
        target2->unk954 = 0xE6FF80;
        target2->unk958 = 0;
        target2->unk938 = 1;
        state = 0;

        if (target2->func_slot108() != 0)
        {
            s32 result = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target2, 0, 2);

            if (result >= 0)
            {
                state = 1;
                target2->unk820 = 2;
                target2->unk824 = result;
                self->unk470 = target2;
            }
        }

        if (!state)
        {
            target2->func_slot10();
            func_00121FE0(0);
        }
    }

    Battle37F930Object3* target = (Battle37F930Object3*)new (0) LibLight;

    if (target != 0)
    {
        self->unk474 = target;
        target->func_slot20(&self->unk60);
        target->unk294 = 5;
        target->unk28b = 2;

        switch (target->unk28b)
        {
            case 0:
            case 1:
                target->unk280 = target->unk268 / target->unk27c;
                break;
            case 2:
                float value27c = target->unk27c;
                float value268 = target->unk268;
                target->unk280 = value268 * value268 / (value27c * value27c);
                break;
        }

        target->unk220 = 0;
        target->unk224 = 0.75f;
        target->unk228 = 1.0f;
        target->unk22c = 0;
        target->unk268 = 400.0f;

        switch (target->unk28b)
        {
            case 0:
            case 1:
                target->unk280 = target->unk268 / target->unk27c;
                break;
            case 2:
                float value27c2 = target->unk27c;
                float value2682 = target->unk268;
                target->unk280 = value2682 * value2682 / (value27c2 * value27c2);
                break;
        }

        target->unk298 = 3;
        target->unk289 = 1;
        target->unk288 = 1;
        target->unk28e = 1;
        target->unk28d = 1;
        target->unk27c = 1000.0f;

        switch (target->unk28b)
        {
            case 0:
            case 1:
                target->unk280 = target->unk268 / target->unk27c;
                break;
            case 2:
                float value27c3 = target->unk27c;
                float value2683 = target->unk268;
                target->unk280 = value2683 * value2683 / (value27c3 * value27c3);
                break;
        }

        g_light_list->append_node(target, -1);
    }

    self->unk39a = 2;
    self->unk350 = 14.0f;
    return 1;
}

struct Battle37FD20ObjectBase
{
    u8 unk00[0x18];
};

class Battle37FD20Object : public Battle37FD20ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle37FD20Object2Base
{
    u8 unk00[0xC];
};

class Battle37FD20Object2 : public Battle37FD20Object2Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle37FD20Object3Base
{
    u8 unk00[0xC];
};

class Battle37FD20Object3 : public Battle37FD20Object3Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle37FD20Object4Base
{
    u8 unk00[0xC];
};

class Battle37FD20Object4 : public Battle37FD20Object4Base
{
public:
    virtual void func_slot08(s32 value0);
};

class Battle37FD20Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

BattleClass16BF90::~BattleClass16BF90()
{
    s32 value470 = (s32)unk470;

    if (value470 != 0)
    {
        ((Battle37FD20Object*)(value470 + 0x820))->func_slot0C();
        unk470 = 0;
    }

    Battle37FD20Object2* target = (Battle37FD20Object2*)unk478;

    if (target != 0)
    {
        target->func_slot08(1);
    }

    unk478 = 0;
    Battle37FD20Object3* target2 = (Battle37FD20Object3*)unk47c;

    if (target2 != 0)
    {
        target2->func_slot08(1);
    }

    unk47c = 0;
    Battle37FD20Object4* target3 = (Battle37FD20Object4*)unk480;

    if (target3 != 0)
    {
        target3->func_slot08(1);
    }

    unk480 = 0;
    Battle37FD20Object5* target4 = (Battle37FD20Object5*)unk474;

    if (target4 != 0)
    {
        target4->func_slot10();
        unk474 = 0;
    }

    FlushCache(0);
}

class Battle37FE70Object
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

    u8 unk04[0x28C];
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
    u8 unk398[0xD8];
    s32 unk470;
    s32 unk474;
    s32 unk478;
    s32 unk47c;
    s32 unk480;
    s32 unk484;
    u8 unk488[0x4];
    u8 unk48c[8];
    s8 unk494;
};

struct Battle37FE70Object2Base
{
    u8 unk00[0x18];
};

class Battle37FE70Object2 : public Battle37FE70Object2Base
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

s32 func_003AD0A0(s32 value0, s32 value1);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_0037FE70(BattleScript* self)
{
    Battle37FE70Object* target = (Battle37FE70Object*)new (0) BattleClass16BF90;
    Battle37FE70Object* target2 = target;

    if (target2 != 0)
    {
        target2->unk334 = (s32)(void*)self->unk58[0];
        target2->unk338 = self->unk54;
        ((Battle37FE70Object2*)target2->unk290)->func_slot2C();
        target2->unk358 = 0;
        target2->unk35c = 2;
        s32 result = func_001F24C0(&self->unkd8, 2);
        s32 result3 = func_003AD0A0(result, func_001F24C0(&self->unkd8, 3) - result);
        bool state = 1;

        if (target2->func_slot54(func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 1), result3, 1) & 0xFF)
        {
            void* result2 = (void*)func_001F24C0(&self->unkd8, 4);
            target2->unk484 = func_001F24C0(&self->unkd8, 3);
            ((LibChunkData*)target2->unk48c)->func_00456D60((LibResourceChunkHeader*)result2);
            s32 result4 = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target2, 1, 2);

            if (result4 >= 0)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    target2->unk394 = from_sixteenths(self->unk54->func_slotC8());
                }

                self->unke0[0].slot = result4;
                state = 0;
                self->unke0[0].pool = 2;
            }
        }

        if (state)
        {
            target2->func_slot10();
            target2 = 0;
            FlushCache(0);
        }
    }

    self->unke0[0].object = (BattleEffect*)target2;
    self->unk48 = (BattleClass15EF20*)(s32)func_003ACF40((void*)self->unk58[0], (void*)func_001F24C0(&self->unkd8, 5));
}

void func_0037FE70(BattleScript* self);

struct Battle2440D0Object3;

void func_002440D0(Battle2440D0Object3* self, s32 kind, u32 index);

void func_003800C0(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 2.5f);
                func_0037FE70(self);
                self->unk14 = 1;
                break;
            case 1:
                BattleEffect* target = self->unke0[0].object;

                if (target != 0)
                {
                    if (target->unk39d != 0 || D_1B6468->unk68->unk01 >= 6)
                    {
                        func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[0].pool, self->unke0[0].slot);
                        self->unke0[0].object = 0;
                        self->unk14 = 2;
                    }
                }
                else
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 == 0)
                {
                    if (D_1B6468->unk68->unk01 >= 6)
                    {
                        goto block_16;
                    }
                }
                else
                {
                block_16:
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float scale = self->unk18 + g_frame_ticks;
            self->unk18 = scale;

            if (!(scale < 150.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }
        }
    }
}

struct Battle380250Object4Bitsd6
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle380250Object4
{
    u8 unk00[0x28];
    float unk28[11];
    void* unk54;
    s32 unk58;
    u8 unk5c[0x28];
    s32 unk84[8];
    s32 unka4[8];
    s32 unkc4;
    s32 unkc8;
    u8 unkcc[0x4];
    s32 unkd0;
    u8 unkd4;
    u8 unkd5;
    union
    {
        u8 unkd6;
        Battle380250Object4Bitsd6 unkd6_bits;
    };
};

s32 func_0010CF80();

s32 func_0010CAA0(s32 value0);

struct Battle1DF530Object;

s32 func_001DF530(Battle1DF530Object* self, u32 value, s32 value2);

s32 func_002ADC80(BattleActor* self, s32 value);

void func_00139928(s32 value0);

s32 func_00110C10(s32 value0, s32 value1);

void func_00380250(Battle380250Object4* self)
{
    switch (self->unkd4)
    {
        case 0:
            if (self->unkd6_bits.bit5 != 0)
            {
                self->unkd4++;
            }

            break;
        case 1:
            if (self->unkd6_bits.bit4 != 0)
            {
                self->unkd4 = 4;
                break;
            }

            if (self->unkc4 > 0)
            {
                if (self->unkc4 >= 2 && (u16)func_0010CF80() <= 0x2AF8)
                {
                    self->unkc8 = func_0010CAA0(self->unkc4 - 1) + 1;
                }
                else
                {
                    self->unkc8 = 0;
                }

                s32 valued5 = self->unkd5;

                if ((u32)(valued5 - 0x12) <= 4 || valued5 == 0x1A)
                {
                    if ((s32)self->unk54 == self->unk58)
                    {
                        self->unkc8 = 0;
                    }
                }

                if (self->unkd6_bits.bit6 != 0)
                {
                    self->unk28[self->unkc8] = 0.0f;
                }

                self->unkd4++;
            }
            else
            {
                self->unkd4 = 4;
                break;
            }

        case 2:
            if (self->unkd6_bits.bit4 != 0)
            {
                self->unkd4 = 4;
                break;
            }

            if (!(D_1B6468->unk68->unk02 & 0x2B))
            {
                self->unk28[self->unkc8] -= D_1B6468->unk58;

                if (self->unk28[self->unkc8] <= 0.0f)
                {
                    if (D_1B6468->unk68->unk01 == 4)
                    {
                        s32 value84 = self->unk84[self->unkc8];
                        s32 result = func_001DF530((Battle1DF530Object*)(D_1B6468->unk18), value84, 0x80);

                        if (result != 0)
                        {
                            func_00121FE0(0);
                            memcpy((void*)result, (void*)self->unka4[self->unkc8], value84);
                            self->unkd0 = func_002ADC80((BattleActor*)self->unk54, result);

                            if (self->unkd0 == -1)
                            {
                                func_00139928(result);
                            }
                        }
                        else
                        {
                            self->unkd0 = -1;
                        }
                    }
                    else
                    {
                        self->unkd0 = -1;
                    }

                    if (self->unkd0 == -1)
                    {
                        self->unkd4 = 4;
                        break;
                    }

                    self->unkd4++;
                }
            }

            break;
        case 3:
            if (func_00110C10(D_1B65F8, self->unkd0) == 0)
            {
                self->unkd4++;
            }

            break;
    }
}

struct Battle380530Object4;

typedef void (Battle380530Object4::*Battle380530Handler)();

struct Battle380530Object4Bitsd6
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle380530Object4
{
    u8 unk00[0x48];
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    u8 unk54[0x80];
    u8 unkd4;
    u8 unkd5;
    union
    {
        u8 unkd6;
        Battle380530Object4Bitsd6 unkd6_bits;
    };
};

void func_002628E0(void* owner, void* target, s32 value);

void func_00380250(Battle380250Object4* self);

extern Battle380530Handler D_3E6720[];

void func_00380530(Battle380530Object4* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        void* value48 = (void*)self->unk48;

        if (value48 != 0)
        {
            func_002628E0(D_1B6468->unk18->unkb8, value48, 20);
            self->unk48 = 0;
        }
    }

    func_00380250((Battle380250Object4*)self);
    s32 valued6 = self->unkd6;

    if (self->unkd6_bits.bit4 != 0 && !(valued6 & 1))
    {
        if (self->unkd6_bits.bit5 == 0 || self->unkd4 >= 4)
        {
            if (self->unkd6_bits.bit3 == 0)
            {
                s32 state = self->unk4c;

                if (state != 0)
                {
                    func_00139928(state);
                    self->unk4c = 0;
                }
            }
            else
            {
                self->unk4c = 0;
                self->unkd6_bits.bit2 = 0;
            }

            self->unk50 = 0;
            void* value482 = (void*)self->unk48;

            if (value482 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, value482, 3);
                self->unk48 = 0;
            }

            self->unkd6_bits.bit4 = 0;
            self->unkd6_bits.bit5 = 0;
            self->unkd4 = 0;
        }
    }

    if (self->unkd6 & 1)
    {
        s32 index = self->unkd5 - 1;

        if (index >= 0 && (u32)index < 29)
        {
            Battle380530Handler* handler = &D_3E6720[index];

            if (*handler != 0)
            {
                (self->**handler)();
            }
        }
    }
}

// TODO: the listed objects made in this file only match with an inline depth of 6; I haven't worked out what the original did.
#pragma inline_depth(6)

struct Battle3B24E0Object6;

void func_003B24E0(Battle3B24E0Object6* self);

void func_003B41F0(Battle3B41F0Object2* self, s32 value, s32 value2, s32 value3);

struct ConstantByteSetterOwnertext_003806E0
{
    u8 unk00[0x1AC];
    u8 unk1ac;
};

struct NestedWordResultOwnertext_003806E0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x40C];
    u32 unk460;
    u32 unk464;
    u8 unk468[0x2C];
    u32 unk494;
};

extern u32 func_473390(u32 value, const void* data);

extern u32 func_4737E0(u32 value, const void* data);

extern u32 func_473040(u32 value, const void* data);

extern const u8 D_3E3FE8[];
extern const u8 D_3E3FF8[];
extern const u8 D_3E41A8[];

struct Battle3806E0ObjectBitsd6
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle3806E0Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x82];
    union
    {
        u8 unkd6;
        Battle3806E0ObjectBitsd6 unkd6_bits;
    };
};

void func_003806E0(Battle3806E0Object* self)
{
    self->unkd6_bits.bit4 = 1;
    self->unk50 = 0;
}

struct Battle380700ObjectBitsd6
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle380700Object
{
    u8 unk00[0x28];
    float unk28[9];
    s32 unk4c;
    void* unk50;
    u8 unk54[0x30];
    s32 unk84[8];
    s32 unka4[8];
    s32 unkc4;
    u8 unkc8[0xE];
    union
    {
        u8 unkd6;
        Battle380700ObjectBitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[1];
};

struct Battle1F2470Object2;

s32 func_001F2470(Battle1F2470Object2* self, s32 value);

s32 func_00380700(Battle380700Object* self, void* object, s32 value)
{
    BattleIndexedData data;

    if (object == 0)
    {
        return 0;
    }

    if (self->unk4c != 0)
    {
        return 0;
    }

    self->unk4c = (s32)object;
    func_001F2520((CachedDescriptorF2520*)&data, (DescriptorF2520*)object);

    if (func_001F24C0(&data, 0) == 0)
    {
        return 0;
    }

    self->unk50 = (void*)func_001F24C0(&data, 0);
    func_001F2520((CachedDescriptorF2520*)self->unkd8, (DescriptorF2520*)self->unk50);
    s32 count;
    s32 state2 = 0;
    self->unkd6_bits.bit3 = value;

    count = data.count;

    for (s32 i = 0; i < count; i++)
    {
        s32 result2 = func_001F2470((Battle1F2470Object2*)&data, i);

        if ((result2 & 0xFF00) == 0x7200)
        {
            self->unk28[state2] = (float)(u32)(result2 & 0xFF);
            self->unka4[state2] = func_001F24C0(&data, i);
            s32 result = func_001F24C0(&data, i + 1);
            self->unk84[state2] = result - func_001F24C0(&data, i);
            state2++;
        }
    }

    self->unkc4 = state2;
    return 1;
}

struct Battle3808A0Object
{
    s32 unk00;
};

struct Battle3808A0Object3
{
    u8 unk00[0x58];
    u8 unk58[116];
    s32 unkcc;
};

struct Battle3808A0Object2
{
    s32 unk00;
};

void func_003808A0(Battle3808A0Object3* self, s32 value, Battle3808A0Object* object)
{
    s32 state = value;
    Battle3808A0Object* target = object;

    if (state > 0xB)
    {
        state = 0xB;
    }

    Battle3808A0Object2* target2 = (Battle3808A0Object2*)self->unk58;
    s32 state2 = 0;

    while (state2 < state)
    {
        target2->unk00 = target->unk00;
        target++;
        target2++;
        state2++;
    }

    self->unkcc = state;
}

struct Battle380960ObjectBitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle380960Object
{
    u8 unk00[0x14];
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58[11];
    s32 unk84;
    s32 unk88;
    s32 unk8c;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s32 unkac;
    s32 unkb0;
    s32 unkb4;
    s32 unkb8;
    s32 unkbc;
    s32 unkc0;
    s32 unkc4;
    s32 unkc8;
    s32 unkcc;
    s32 unkd0;
    s8 unkd4;
    s8 unkd5;
    union
    {
        u8 unkd6;
        Battle380960ObjectBitsd6 unkd6_bits;
    };
    u8 unkd7[0x109];
    FieldVec4A unk1e0;
    FieldVec4A unk1f0;
    FieldVec4A unk200;
    FieldVec4A unk210;
    FieldVec4A unk220;
    FieldVec4A unk230;
    FieldVec4A unk240;
    FieldVec4A unk250;
    FieldVec4A unk260;
    FieldVec4A unk270;
    FieldVec4A unk280;
    FieldVec4A unk290;
    FieldVec4A unk2a0;
    FieldVec4A unk2b0;
    FieldVec4A unk2c0;
    FieldVec4A unk2d0;
};

struct Battle380BC0Object;

void func_00380BC0(Battle380BC0Object* self, s32 value);

void func_00380960(Battle380960Object* self)
{
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk15 = 0;
    self->unk1c = 0;
    self->unk16 = 0;
    self->unk20 = 0;
    self->unk17 = 0;
    self->unk24 = 0;
    FieldVec4A end;
    FieldVec4A start;
    clear_vector((LibVector4*)&end);
    end.w = 1.0f;
    clear_vector((LibVector4*)&start);
    self->unk1e0 = start;
    self->unk260 = end;
    self->unk1f0 = start;
    self->unk270 = end;
    self->unk200 = start;
    self->unk280 = end;
    self->unk210 = start;
    self->unk290 = end;
    self->unk220 = start;
    self->unk2a0 = end;
    self->unk230 = start;
    self->unk2b0 = end;
    self->unk240 = start;
    self->unk2c0 = end;
    self->unk250 = start;
    self->unk2d0 = end;
    func_00380BC0((Battle380BC0Object*)self, 1);
    self->unk50 = 0;
    self->unk4c = 0;
    self->unk48 = 0;
    self->unk28 = 0;
    self->unka4 = 0;
    self->unk84 = 0;
    self->unk2c = 0;
    self->unka8 = 0;
    self->unk88 = 0;
    self->unk30 = 0;
    self->unkac = 0;
    self->unk8c = 0;
    self->unk34 = 0;
    self->unkb0 = 0;
    self->unk90 = 0;
    self->unk38 = 0;
    self->unkb4 = 0;
    self->unk94 = 0;
    self->unk3c = 0;
    self->unkb8 = 0;
    self->unk98 = 0;
    self->unk40 = 0;
    self->unkbc = 0;
    self->unk9c = 0;
    self->unk44 = 0;
    self->unkc0 = 0;
    self->unka0 = 0;
    self->unkc4 = 0;
    self->unkc8 = 0;
    self->unk54 = 0;
    self->unkcc = 0;
    self->unkd0 = -1;

    s32* slot = self->unk58;

    for (s32 i = 0; i < 0xB; i++)
    {
        *slot++ = 0;
    }

    self->unkd5 = 0;
    self->unkd4 = 0;
    self->unkd6_bits.bit0 = 0;
    self->unkd6_bits.bit1 = 0;
    self->unkd6_bits.bit2 = 0;
    self->unkd6_bits.bit3 = 0;
    self->unkd6_bits.bit4 = 0;
    self->unkd6_bits.bit5 = 0;
    self->unkd6_bits.bit6 = 0;
    self->unkd6_bits.bit7 = 0;
}

class Battle380BC0Object3;

struct Battle380BC0Object
{
    u8 unk00[0xE0];
    u8 unke0[1];
};

struct Battle380BC0Object2
{
    Battle380BC0Object3* unk00;
    s16 unk04;
    s16 unk06;
};

class Battle380BC0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

void func_00380BC0(Battle380BC0Object* self, s32 value)
{
    Battle380BC0Object2* target2 = (Battle380BC0Object2*)self->unke0;
    void* valueb4 = D_1B6468->unk18->unkb4;

    if (value != 0)
    {
        s32 state = 0;

        do
        {
            Battle380BC0Object3* target = target2->unk00;

            if (target != 0)
            {
                s32 value4 = target2->unk04;

                if (value4 == -2)
                {
                    if (target != 0)
                    {
                        lib_object_detach_owner(target);
                        target->func_slot10();
                    }
                }
                else if (value4 == -3)
                {
                    if (target != 0)
                    {
                        lib_object_detach_owner(target);
                        target->func_slot10();
                    }
                }
                else if (value4 != -1)
                {
                    func_002440D0((Battle2440D0Object3*)valueb4, target2->unk06, value4);
                }
                else
                {
                    operator delete(target);
                    target2->unk00 = 0;
                }

                target2->unk00 = 0;
            }

            target2->unk04 = -1;
            state++;
            target2->unk06 = 0;
            target2++;
        } while (state < 0x20);

        return;
    }

    for (s32 i = 0; i < 0x20; i++)
    {
        target2->unk00 = 0;
        target2->unk04 = -1;
        target2->unk06 = 0;
        target2++;
    }
}

struct Battle380D70ObjectBitsd6
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle380D70Object
{
    s32 unk00;
    u8 unk04[0x48];
    s32 unk4c;
    u8 unk50[0x86];
    union
    {
        u8 unkd6;
        Battle380D70ObjectBitsd6 unkd6_bits;
    };
};

extern u8 D_16BFF0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00380D70(Battle380D70Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BFF0;
        func_00380BC0((Battle380BC0Object*)self, 1);

        if (self->unkd6_bits.bit3 == 0)
        {
            s32 value4c = self->unk4c;

            if (value4c != 0)
            {
                free((void*)value4c);
                self->unk4c = 0;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner((void*)self);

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
            operator delete((void*)self);
        }
    }

    return self;
}

struct Battle380E40Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[0xC4];
    s32 unkd8;
    s32 unkdc;
};

void func_00380960(Battle380960Object* self);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00380E40(Battle380E40Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_16BFF0;
    self->unkd8 = 0;
    self->unkdc = 0;
    func_00380BC0((Battle380BC0Object*)self, 0);
    func_00380960((Battle380960Object*)self);
    return self;
}

struct Battle380EC0Object3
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

void func_00380EC0(BattleScript* self)
{
    Battle380EC0Object3 data;
    FieldVec4A vector;
    data.unk20 = 0;
    data.unk1c = 0;
    data.unk14 = 0;
    data.unk18 = 0;
    data.unk00 = (s32)&self->unkd8;
    data.unk0c = 0;
    data.unk04 = 1;
    data.unk08 = 2;
    vector = self->unk54->position;
    float result = func_003AD5A0(&vector);
    data.unk10 = (s32)&vector;
    vector.y = result;
    data.unk18 = (s32)&self->unk54->rotation;
    data.unk24 = self->unk54;
    data.unk28 = (s32)self->unk58[0];
    data.unk30 = 0x10;
    data.unk34 = 12.0f;
    data.unk2c = 0;
    BattleClass170160* target = (BattleClass170160*)func_003AC5F0((Battle3AC5F0Object5*)&data);

    if (target != 0)
    {
        if (self->unkd6_bits.bit6 != 0)
        {
            target->unk394 = from_sixteenths(self->unk54->func_slotC8());
        }

        func_003C8390((Battle3C8390Object2*)target, 4, 70.0f, 135.0f);
    }

    self->unk48 = func_003ACF40(self->unk54, (void*)func_001F24C0(&self->unkd8, 3));
}

void func_00380EC0(BattleScript* self);

void func_00381020(BattleScript* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                if (self->unkd6_bits.bit3 == 0)
                {
                    func_00386250((Battle386250Object6*)self, 0, 3.0f);
                }

                func_00380EC0(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 180.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_12;
                    }
                }
                else
                {
                block_12:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 360.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

struct Battle381180Object;

struct Battle381180Object2
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[212];
    float unk364;
    float unk368;
    u8 unk36c[0x31];
    s8 unk39d;
    u8 unk39e[0xC2];
    Battle381180Object* unk460;
};

struct Battle381180Object
{
    u8 unk00[0x28C];
    s32 unk28c;

    s32 get_unk28c() const
    {
        return unk28c;
    }

};

void func_003B5E00(void* object);

struct Battle3B5CC0Object7;

u8 func_003B5CC0(Battle3B5CC0Object7* self);

void func_00381180(Battle381180Object2* self)
{
    if (self->unk368 < 71.0f)
    {
        self->unk368 = 0.0f;
        self->unk364 += D_1B6688;
        float scale2 = 1.0f - 0.035714287f * self->unk364;
        scale2 = ee_max(scale2, 0.0f);
        Battle381180Object* target = self->unk460;
        s32 alpha = (s32)(128.0f * scale2) << 0x18;
        target->unk28c = (target->unk28c & 0xFFFFFF) | alpha;

        if (scale2 <= 0.5f)
        {
            func_003B5E00(self->unk290);

            if (scale2 <= 0.0f)
            {
                self->unkeb = 0;

                if (!func_003B5CC0((Battle3B5CC0Object7*)self->unk290))
                {
                    self->unk39d = 1;
                }
            }
        }
    }
}

void func_00381280(BattleClass16C010* self)
{
    self->unk460 = func_473390((u32)self->model, D_3E3FE8);
}

class Battle3812C0Object2;

struct Battle3812C0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x204];
    Battle3812C0Object2* unk274;
    u8 unk278[0x420];
    float unk698;
};

class Battle3812C0Object2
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

    virtual void func_slot60(s32 value0);

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

u8 func_002AEF10(BattlePartSet* self);

void func_003812C0(BattleClass16C010* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    u8 value2a4 = self->unk2a4;
    BattleData_68* target = D_1B6468->unk68;

    if (has_missing_bits(target->unk02, value2a4) || target->unk01 >= 9)
    {
        return;
    }

    Battle3812C0Object* target3 = (Battle3812C0Object*)self->unk334;
    Battle3812C0Object2* target2 = target3->unk274;

    if (target2 != 0)
    {
        if (target2->unk61 == 0)
        {
            target2->func_slot60((s32)target);
        }

        vector.x = target2->unk9c;
        vector.y = target2->unkac;
        vector.z = target2->unkbc;
        vector.w = 1.0f;
        self->position = vector;
    }
    else
    {
        vector2 = target3->unk60;
        vector2.y -= 0.85f * ((Battle3812C0Object*)self->unk334)->unk698;
        self->position = vector2;
    }

    if (func_002AEF10(&self->part_set))
    {
        if ((bool)!func_003B5CC0((Battle3B5CC0Object7*)&self->unk290))
        {
            self->unk39d = 1;
        }
    }
    else
    {
        func_003B2750((Battle3B2750Object11*)self);

        if (func_002AEF10(&self->part_set))
        {
            func_003B5E00(&self->unk290);
        }
    }

    self->unk368 += g_frame_ticks;
}

s32 func_00381420(void* object, s32 arg2, s32 arg3, s32 value, s32 value2)
{
    return (u8)func_003B31B0((Battle3B31B0Object2*)object, (void*)arg2, arg3, value, value2) != 0;
}

/** @brief Destroy the object. */
BattleClass16C010::~BattleClass16C010()
{
}

BattleClass15EF20* func_003ACF40(void* object0, void* object1);

void func_003814F0(BattleScript* self)
{
    for (s32 i = 0; i < self->unkcc; i++)
    {
        BattleClass15F5C0* target3 = (BattleClass15F5C0*)self->unk58[i];
        BattleClass16C010* target2 = new (0) BattleClass16C010;

        if (target2 != 0)
        {
            target2->unk334 = target3;
            target2->unk338 = (void*)self->unk54;
            static_cast<BattleEffectOwner&>(*target2).owner_slot2C();
            target2->unk358 = 0;
            target2->unk35c = 0x19;
            bool state = 1;

            if (target2->func_slot30((void*)func_001F24C0(&self->unkd8, (s32)0), func_001F24C0(&self->unkd8, (s32)1), 0, 0) & 0xFF)
            {
                s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target2, 1, 2);

                if (result >= 0)
                {
                    self->unke0[i].slot = result;
                    state = 0;
                    self->unke0[i].pool = 2;
                }
            }

            if (state)
            {
                target2->destroy();
                target2 = 0;
                func_00121FE0(0);
            }
        }

        self->unke0[i].object = (BattleEffect*)target2;
        FieldVec4A vector = target3->position;
        vector.y -= 0.75f * target3->unk698;
        func_00298760((void*)self->unk54, target3, &vector, 0, 0x19, 0, 0x100, 0, 0);
    }

    self->unk48 = (BattleClass15EF20*)(int)func_003ACF40((void*)self->unk54, (void*)func_001F24C0(&self->unkd8, (s32)2));
}

void func_003814F0(BattleScript* self);

void func_00381710(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                func_003814F0(self);
                self->unk14 = 1;
                break;
            case 1:
                s32 state = 1;
                state &= 0xFF;

                for (s32 i = 0; i < self->unkcc; i++)
                {
                    BattleEffect* target = self->unke0[i].object;

                    if (target != 0)
                    {
                        if (target->unk39d != 0)
                        {
                            func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[i].pool, self->unke0[i].slot);
                            self->unke0[i].object = 0;
                        }
                        else
                        {
                            state = 0;
                        }
                    }
                }

                if (state != 0)
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

struct Battle3818D0Object5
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
    BattleModelObject* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

void func_003818D0(BattleScript* self)
{
    Battle3818D0Object5 data;
    FieldVec4A vector;
    data.unk20 = 0;
    data.unk00 = (s32)&self->unkd8;
    data.unk1c = 0;
    data.unk04 = 1;
    data.unk14 = 0;
    data.unk08 = 2;
    data.unk18 = 0;
    data.unk0c = 0;
    BattleModelObject* target3 = self->unk58[0];
    vector = target3->position;
    float result = func_003AD5A0(&vector);
    data.unk10 = (s32)&vector;
    vector.y = result;
    data.unk24 = self->unk54;
    data.unk30 = 10;
    data.unk34 = 40.0f;
    data.unk28 = target3;
    data.unk2c = 0;
    BattleClass170160* target2 = (BattleClass170160*)func_003AC5F0((Battle3AC5F0Object5*)&data);

    if (target2 != 0)
    {
        if (self->unkd6_bits.bit6 != 0)
        {
            target2->unk394 = from_sixteenths(self->unk54->func_slotC8());
        }

        func_003C8390((Battle3C8390Object2*)target2, 4, 90.0f, 320.0f);
    }

    self->unk48 = func_003ACF40(self->unk54, (void*)func_001F24C0(&self->unkd8, 3));
    BattleClass15EF20* target = self->unk48;

    if (target != 0 && target2 != 0)
    {
        target->unk0c = (LibTransform*)target2->sound_emitter;
        target->unk1fc = 0;
    }
}

void func_003818D0(BattleScript* self);

void func_00381A50(BattleScript* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 2.5f);
                func_003818D0(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 150.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_10;
                    }
                }
                else
                {
                block_10:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 600.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

struct Battle381BA0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

void func_00381BA0(BattleClass16C070* self)
{
    u8 value2a4 = self->unk2a4;
    BattleData_68* target = D_1B6468->unk68;

    if (has_missing_bits(target->unk02, value2a4) || target->unk01 >= 9)
    {
        return;
    }

    self->position = ((Battle381BA0Object2*)self->unk334)->unk60;
    func_003B2750((Battle3B2750Object11*)self);

    if (func_002AEF10(&self->part_set))
    {
        self->unk39d = 1;
    }

    self->unk368 += g_frame_ticks;
}

struct Battle381C40Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[1];
};

struct Battle3B5900Object2;

struct Battle3B5900Object3;

void func_003B5900(Battle3B5900Object2* self, Battle3B5900Object3* object, s32 value);

s32 func_00381C40(Battle381C40Object* self, void* object, s32 value, s32 value2, s32 value3)
{
    FieldVec4A vector;

    if (!(func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) & 0xFF))
    {
        return 0;
    }

    func_003B5900((Battle3B5900Object2*)self->unk290, (Battle3B5900Object3*)&vector, 0);
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C070::~BattleClass16C070()
{
}

void func_00381D40(BattleScript* self)
{
    for (s32 i = 0; i < self->unkcc; i++)
    {
        BattleModelObject* value58 = self->unk58[i];
        BattleClass16C070* effect = new (0) BattleClass16C070;

        if (effect != 0)
        {
            effect->unk334 = value58;
            effect->unk338 = (void*)self->unk54;
            static_cast<BattleEffectOwner&>(*effect).owner_slot2C();
            effect->unk358 = 0;
            effect->unk35c = 0x1A;
            bool state = true;

            if (effect->func_slot30((void*)func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 1), 0, 0) & 0xFF)
            {
                s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, effect, 1, 2);

                if (result >= 0)
                {
                    self->unke0[i].slot = result;
                    state = false;
                    self->unke0[i].pool = 2;
                }
            }

            if (state)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->unke0[i].object = (BattleEffect*)effect;
        func_00298760((void*)self->unk54, value58, &value58->position, 0, 0x1A, 0, 0x100, 0, 0);
    }

    self->unk48 = func_003ACF40((void*)self->unk54, (void*)func_001F24C0(&self->unkd8, 2));
}

void func_00381D40(BattleScript* self);

void func_00381F30(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                func_00381D40(self);
                self->unk14 = 1;
                break;
            case 1:
                s32 state = 1;
                state &= 0xFF;

                for (s32 i = 0; i < self->unkcc; i++)
                {
                    BattleEffect* target = self->unke0[i].object;

                    if (target != 0)
                    {
                        if (target->unk39d != 0)
                        {
                            func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[i].pool, self->unke0[i].slot);
                            self->unke0[i].object = 0;
                        }
                        else
                        {
                            state = 0;
                        }
                    }
                }

                if (state != 0)
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

void func_003820F0(BattleClass16C0D0* self)
{
    u8 value2a4 = self->unk2a4;
    BattleData_68* target = D_1B6468->unk68;

    if (has_missing_bits(target->unk02, value2a4) || target->unk01 >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);

    switch (self->unk36c)
    {
        case 0:
            float scale = self->unk368 + g_frame_ticks;
            self->unk368 = scale;

            if (!(scale < 140.0f))
            {
                self->unk36c++;
                func_00298760(self->unk338, self->unk334, &self->position, self->unk358, self->unk35c, 0, 0x100, 0, 0);
            }

            break;
        case 1:
            if (func_002AEF10(&self->part_set))
            {
                func_003B5E00(&self->unk290);
                self->unk36c++;
                return;
            }

            break;
        default:
            if (!func_003B5CC0((Battle3B5CC0Object7*)&self->unk290))
            {
                self->unk39d = 1;
            }

            break;
    }
}

/** @brief Destroy the object. */
BattleClass16C0D0::~BattleClass16C0D0()
{
}

class Battle3822C0Object2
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
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleModelObject* unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0xEB];
    s8 unk458;
};

struct Battle3822C0Object3Base
{
    u8 unk00[0x18];
};

class Battle3822C0Object3 : public Battle3822C0Object3Base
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

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_003822C0(BattleScript* self)
{
    BattleModelObject* target3 = self->unk58[0];
    FieldVec4A vector = target3->position;
    Battle3822C0Object2* target = (Battle3822C0Object2*)new (0) BattleClass16C0D0;
    Battle3822C0Object2* target2 = target;

    if (target2 != 0)
    {
        target2->unk334 = target3;
        target2->unk338 = (s32)(void*)self->unk54;
        ((Battle3822C0Object3*)&target2->unk290)->func_slot2C();
        target2->unk358 = 0;
        target2->unk35c = 0x1B;
        target2->unk458 = 0;
        bool state = 1;
        target2->unk60 = vector;
        target2->unk90 = target3->rotation;

        if (target2->func_slot54(func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 1), 0, 0) & 0xFF)
        {
            s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target2, 1, 2);

            if (result >= 0)
            {
                self->unke0[0].slot = result;
                self->unke0[0].pool = 2;
                state = 0;
                target2->unk290 = 2;
                target2->unk294 = result;
            }
        }

        if (state)
        {
            target2->func_slot10();
            target2 = 0;
            FlushCache(0);
        }
    }

    self->unke0[0].object = (BattleEffect*)target2;

    if (target2 == 0)
    {
        func_00298760((void*)self->unk54, target3, &vector, 0, 0x1B, 0, 0x100, 0, 0);
    }

    self->unk48 = (BattleClass15EF20*)(s32)func_003ACF40(target3, (void*)func_001F24C0(&self->unkd8, 2));
}

void func_003822C0(BattleScript* self);

void func_00382490(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                func_003822C0(self);
                self->unk14 = 1;
                break;
            case 1:
                u8 state = 1 & 0xFF;
                BattleEffect* target = self->unke0[0].object;

                if (target != 0)
                {
                    if (target->unk39d == 0)
                    {
                        state = 0;
                    }
                    else
                    {
                        func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[0].pool, self->unke0[0].slot);
                        self->unke0[0].object = 0;
                    }
                }

                if (!!state)
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

class Battle382610Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    float unk1c;
    s32 unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    u8 unk30[12];
    s32 unk3c;
};

struct Battle382610Object9
{
    FieldVec4A unk00;
    u8 unk10[0x20];
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x4];
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[0x34];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    u8 unk98[0x4];
    float unk9c;
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x8];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    u8 unkc4[0xC];
    s32 unkd0;
    float unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x4C];
};

class Battle382610Object2
{
public:
    u8 unk00[0xC];

    virtual void func_slot08();

    virtual s32 func_slot0C(Battle382610Object9* params);

    virtual void func_slot10(Battle382610Object9* params);
};

struct Battle382610Object5
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    u8 unk38[0x8];
};

class Battle382610Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108(void* value0, void* value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x13C];
    s8 unk96c;
    u8 unk96d[0x3];
    Battle382610Object5 unk970;
    Battle382610Object5 unk9b0;
};

void func_00382610(BattleClass16C130* self)
{
    Battle382610Object* target = (Battle382610Object*)new (0) BattleClass15EE40;

    if (target != 0)
    {
        Battle382610Object9 params;
        ((Battle382610Object2*)target->unk30)->func_slot10(&params);
        BattleData* state = D_1B6468;
        params.unk00 = self->position;
        params.unk88 = 3;
        params.unk8c = 50.0f;
        params.unk90 = 25.0f;
        params.unk94 = 3;
        params.unk9c = 20.0f;
        params.unk80 = func_003AF360((void*)state->unk18->unke4);
        params.unka0 = 0xD;
        params.unka8 = 1.4f;
        params.unk30 = 1000.0f;
        params.unk34 = 1000.0f;
        params.unk38 = 1000.0f;
        params.unk40 = -700.0f;
        params.unk44 = -700.0f;
        params.unk48 = -700.0f;
        params.unkb4 = -200.0f;
        params.unkb8 = -350.0f;
        bool failed = true;
        params.unkbc = 2.4f;
        params.unkc0 = 2.4f;
        params.unkd0 = 3;
        params.unkd4 = 1.0f;
        params.unkdc = 50;
        params.unke0 = 3;
        target->unk1c = 1.0f;

        if (((Battle382610Object2*)target->unk30)->func_slot0C(&params) != 0)
        {
            s32 slot = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target, 1, 2);

            if (slot >= 0)
            {
                failed = false;
                target->unk14 = 2;
                target->unk18 = slot;
            }
        }

        if (failed)
        {
            target->func_slot10();
            func_00121FE0(0);
        }
    }

    void* made = (void*)func_00100AC0(0xAC0, 0);

    if (made != 0)
    {
        made = (void*)(s32)func_003977D0((Battle3977D0Object*)made);
    }

    target = (Battle382610Object*)made;

    if (((Battle382610Object4*)target) != 0)
    {
        func_0039B040((Battle39B040Object2*)(((Battle382610Object4*)target)), 0x1C, -1);
        FieldVec4A position = self->position;
        ((Battle382610Object4*)target)->func_slot20(&position);
        func_003AE210((Battle3AE210Object*)(((Battle382610Object4*)target)), 0x804060FF, 0x804060FF, 120.0f, 20.0f, 0.0f);
        ((Battle382610Object4*)target)->unk828 = 0;
        ((Battle382610Object4*)target)->unk82c = 0;
        FieldVec4A size;
        FieldVec4A speed;
        clear_vector((LibVector4*)&size);
        size.x = size.y = 1200.0f;
        clear_vector((LibVector4*)&speed);
        speed.x = speed.y = -800.0f;
        Battle382610Object5* first = &((Battle382610Object4*)target)->unk970;
        ((Battle382610Object4*)target)->unk970.unk00 = size;
        vu0_scale_xyz(&first->unk10, &speed, 0.5f);
        first->unk30 = -200.0f;
        first->unk34 = -350.0f;
        first->unk34 *= 0.5f;
        size.x = size.y = 900.0f;
        speed.x = speed.y = -600.0f;
        Battle382610Object5* second = &((Battle382610Object4*)target)->unk9b0;
        second->unk00 = size;
        vu0_scale_xyz(&second->unk10, &speed, 0.5f);
        second->unk30 = -200.0f;
        second->unk34 = -350.0f;
        second->unk34 *= 0.5f;
        ((Battle382610Object4*)target)->unk96c = 0xC;
        bool added = false;

        if (((Battle382610Object4*)target)->func_slot108(second, first) != 0)
        {
            s32 slot = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), ((Battle382610Object4*)target), 0, 2);

            if (slot >= 0)
            {
                added = true;
                ((Battle382610Object4*)target)->unk820 = 2;
                ((Battle382610Object4*)target)->unk824 = slot;
            }
        }

        if (!added)
        {
            ((Battle382610Object4*)target)->func_slot10();
            func_00121FE0(0);
        }
    }
}

struct Battle382A30Object
{
    u8 unk00[0x478];
    s8 unk478;
};

void func_00382A30(Battle382A30Object* self)
{
    self->unk478 = 1;
    func_003B24E0((Battle3B24E0Object6*)self);
}

struct Battle3ADD30Object;

void func_003ADD30(void* self, void* object, Battle3ADD30Object* object2, float amount, s32 value);

void func_00382610(BattleClass16C130* self);

void func_00382A50(BattleClass16C130* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;

    if (!!has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) || D_1B6468->unk68->unk01 >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    vector = self->position;
    vector2 = self->unk2b0;

    if (vector_distance(&vector, ((u8*)&self->unk460)) <= 150.0f)
    {
        self->unk39d = 1;
    }

    func_003ADD30(&vector, ((u8*)&self->unk460), (Battle3ADD30Object*)&vector2, self->unk470 * g_frame_ticks, 0);
    self->unk470 += 0.004363323f * g_frame_ticks;
    self->unk470 = ee_min(self->unk470, 0.34906584f);
    self->unk2b0 = vector2;
    const void* operand647_1 = &vector;
    const void* operand606_2 = &vector2;
    vu0_move_along_xyz(&vector, operand647_1, operand606_2, 35.0f * g_frame_ticks);
    self->position = vector;

    if (!!self->unk39d && self->unk478 == 0 && D_1B6468->unk68->unk01 <= 4)
    {
        func_00382610(self);
    }
}

struct Battle382C20Object2;

struct Battle382C20Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x2C4];
    Battle382C20Object2* unk334;
    u8 unk338[0x13C];
    float unk474;
};

struct Battle382C20Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

s32 func_00382C20(Battle382C20Object* self, void* object, s32 value, s32 value2, s32 value3)
{
    FieldVec4A vector;
    FieldVec4A vector2;

    if (func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) == 0)
    {
        return 0;
    }

    vector = self->unk60;
    vector2 = self->unk334->unk60;
    vector2.y = -1200.0f;
    self->unk474 = 0.02f * vector_distance(&vector, &vector2);
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C130::~BattleClass16C130()
{
}

struct Battle382D70Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[380];
    s8 unk36c;
};

void func_00382D70(Battle382D70Object* self)
{
    self->unk36c = 2;

    if (func_002AEF10((BattlePartSet*)self->unk1f0))
    {
        self->unkeb = 0;
    }
}

struct Battle382DB0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle382DB0Object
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

void func_00382DB0(Battle382DB0Object* self, void* object, s32 value, Battle382DB0Object2* object2)
{
    FieldVec4A vector = object2->unk60;
    vector.y -= 0.75f * object2->unk698;
    func_00298760(self->unk338, object2, &vector, self->unk358, self->unk35c, object, self->unk394 * self->unk390, 0, 0);
}

void func_00382E30(BattleClass16C190* self)
{
    self->unk464 = (void*)func_4737E0((u32)self->model, D_3E3FF8);
}

struct Battle382E70Object5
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
    s32 unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle382E70Object
{
    float unk00;
    float unk04;
};

class Battle382E70Object3
{
public:
    void* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);
};

struct Battle382E70Object2
{
    u8 unk00[0x22C];
    float unk22c;
};

struct Battle3AC3F0Object5;

void* func_003AC3F0(Battle3AC3F0Object5* self);

struct Battle3B5870Object;

void func_003B5870(Battle3B5870Object* self, void* object, u8 value, s8 value2);

extern u8 D_3E3F60[];

struct Battle3A5C30Object2;

struct Battle3A5C30Object3;

struct Battle3A5C30Object4;

void func_003A5C30(Battle3A5C30Object2* self, Battle3A5C30Object3* object, Battle3A5C30Object4* object2);

void func_00382E70(BattleClass16C190* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    Battle382E70Object5 data;
    FieldVec4A vector5;

    if (!has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)self);
        u8 value36c = self->unk36c;
        float scale2 = self->unk368;

        switch (value36c)
        {
            case 0:
                if (func_002AEF10(&self->part_set))
                {
                    self->unkeb = 0;
                    self->unk36c = 1;
                    self->unk470 = 0;
                    self->unk350 = 30.0f;
                    data.unk1c = 0;
                    data.unk18 = 0;
                    data.unk10 = 0;
                    data.unk14 = 0;
                    data.unk30 = 0;
                    data.unk00 = self->unk460;
                    data.unk04 = 7;
                    data.unk08 = 8;
                    vector5 = self->position;
                vector5.y = func_003AD5A0(&vector5) - 35.0f;
                data.unk0c = (s32)&vector5;
                    data.unk20 = (s32)self->unk338;
                    data.unk24 = (s32)self->unk334;
                    func_003AC3F0((Battle3AC3F0Object5*)&data);
                }

                return;
            case 1:
                vector = self->position;
                vector.y = 0.0f;
                func_003B5870((Battle3B5870Object*)&self->unk290, &vector, 0xF, 4);

                if (self->unk468 != 0)
                {
                    u8 state3 = self->unk470;
                    s32 state = 3.0f * g_frame_ticks;
                    s32 state2 = 0;

                    while (state2 < state)
                    {
                        Battle382E70Object* target2 = (Battle382E70Object*)((s32)D_3E3F60 + (state3 & 0xFF) * 8);
                        state3++;

                        if (state3 >= 10)
                        {
                            state3 = 0;
                        }

                        clear_vector((LibVector4*)&vector2);
                        vector2.x = target2->unk00;
                        vector2.z = target2->unk04;
                        vector3 = vector2;
                        vector3.x += 200.0f - 400.0f * battle_random_fraction();
                        vector3.y = 1000.0f;
                        vector3.z += 200.0f - 400.0f * battle_random_fraction();
                        func_003A5C30((Battle3A5C30Object2*)((Battle382E70Object3*)self->unk468)->unk00, (Battle3A5C30Object3*)&vector2, (Battle3A5C30Object4*)&vector3);
                        state2++;
                    }

                    self->unk470 = state3;
                }

                if (!(scale2 < 120.0f))
                {
                    scale2 = 0.0f;
                    self->unk36c = 2;
                }

                break;
            case 2:
                vector4 = self->scale;
                float scale = vector4.x * (1.0f - 0.025f * scale2);
                scale = ee_max(scale, 0.0f);
                vector4.w = scale;
                func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&vector4);
                Battle382E70Object2* target3 = (Battle382E70Object2*)self->unk464;

                if (target3 != 0)
                {
                    target3->unk22c *= scale;
                }

                if (scale == 0.0f)
                {
                    self->unk36c++;
                    self->unk39d = 1;
                    Battle382E70Object3* target = (Battle382E70Object3*)self->unk468;

                    if (target != 0)
                    {
                        target->func_slot08(1);
                    }

                    self->unk468 = 0;
                    FlushCache(0);
                }

                break;
            default:
                self->unk39d = 1;
                break;
        }

        scale2 += g_frame_ticks;
        self->unk368 = scale2;
    }
}

struct Battle3832B0Object4;
class Battle3832B0Object;

struct Battle3832B0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x2C4];
    Battle3832B0Object4* unk334;
    u8 unk338[0x130];
    Battle3832B0Object* unk468;
    s32 unk46c;
};

struct Battle3832B0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

class Battle3832B0Object
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(void* value0);

    virtual void func_slot10(void* value0);
};

struct Battle3832B0Object3
{
    u8 unk00[0x4];
    float unk04;
    u8 unk08[0x18];
    s32 unk20;
    s32 unk24;
    u8 unk28[0x4];
    float unk2c;
    u8 unk30[0x4];
    s32 unk34;
    u8 unk38[0xC];
    s32 unk44;
    float unk48;
    s32 unk4c;
    s32 unk50;
    float unk54;
    float unk58;
    s32 unk5c;
    float unk60;
    s32 unk64;
    float unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    u8 unk78[0x8];
};

void* func_003A4C10(FieldArgumentStore12* self);

s32 func_003832B0(Battle3832B0Object2* self, void* object, s32 value, s32 value2, s32 value3)
{
    FieldVec4A vector;
    Battle3832B0Object3 data;
    FieldVec4A vector2;

    if (func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) == 0)
    {
        return 0;
    }

    vector = self->unk334->unk60;
    vector.y = -1200.0f;
    self->unk60 = vector;
    Battle3832B0Object* target = (Battle3832B0Object*)operator new(0x10, 0);

    if (target != 0)
    {
        target = (Battle3832B0Object*)func_003A4C10((FieldArgumentStore12*)target);
    }

    if (target != 0)
    {
        target->func_slot10(&vector2);
        vector2 = self->unk60;
        data.unk04 = 1.0f;
        func_004CF5E0(&data);
        data.unk44 = 0x3F860A92;
        data.unk68 = 3.0f;
        data.unk20 = self->unk46c;
        data.unk2c = 1.0f;
        data.unk34 = 1;
        data.unk48 = 600.0f;
        data.unk50 = 0xC51C4000;
        data.unk54 = -3200.0f;
        data.unk58 = 12.0f;
        data.unk6c = 0x3F1C61AA;
        data.unk64 = 0x44BB8000;
        data.unk5c = 2;
        data.unk60 = 0.25f;
        data.unk70 = 0x24;
        data.unk74 = 0xF;
        data.unk24 = 0;
        data.unk4c = 0;

        if (target->func_slot0C(&vector2) != 0)
        {
            self->unk468 = target;
        }
        else
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            FlushCache(0);
        }
    }

    return 1;
}

BattleClass16C190::~BattleClass16C190()
{
    Battle382E70Object3* target = (Battle382E70Object3*)unk468;

    if (target != 0)
    {
        if (target != 0)
        {
            target->func_slot08(1);
        }

        unk468 = 0;
        FlushCache(0);
    }
}

class Battle383520Object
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

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
    u8 unkc0[0x1D0];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleClass15F5C0* unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0xF3];
    FieldVec4A unk460;
    s32 unk470;
    u8 unk474[0x4];
    s8 unk478;
};

struct Battle383520Object4
{
    u8 unk00[0x54];
    BattleActor* unk54;
    BattleClass15F5C0* unk58;
    u8 unk5c[0x7C];
    u8 unkd8[16];
    Battle383520Object* unke8;
    s16 unkec;
    s16 unkee;
};

struct Battle383520Object3Base
{
    u8 unk00[0x18];
};

class Battle383520Object3 : public Battle383520Object3Base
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

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00383520(Battle383520Object4* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle383520Object* target2 = (Battle383520Object*)new (0) BattleClass16C130;
    Battle383520Object* target = target2;

    if (target != 0)
    {
        BattleClass15F5C0* target3 = self->unk58;
        target->unk334 = target3;
        target->unk338 = self->unk54;
        ((Battle383520Object3*)target->unk290)->func_slot2C();
        target->unk358 = 0;
        target->unk35c = 0xB;
        target2 = (Battle383520Object*)self->unk54->unk264;

        if (*((u8*)target2 + 0x61) == 0)
        {
            target2->func_slot60();
        }

        bool state = 1;
        vector.x = target2->unk90.w;
        vector.y = target2->unkac;
        vector.z = target2->unkbc;
        vector.w = 1.0f;
        target->unk60 = vector;
        vector2 = target3->position;
        vector2.y = -1200.0f;
        target->unk90 = self->unk54->rotation;
        target->unk460 = vector2;

        if (target->func_slot54(func_001F24C0((BattleIndexedData*)self->unkd8, 5), func_001F24C0((BattleIndexedData*)self->unkd8, 6), 0, 0) & 0xFF)
        {
            s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target, 1, 2);

            if (result >= 0)
            {
                self->unkec = result;
                self->unkee = 2;
                state = 0;
            }
        }

        if (state)
        {
            target->func_slot10();
            target = 0;
            FlushCache(0);
        }
    }

    self->unke8 = target;
}

struct Battle383700Object2;
class Battle383700Object3;
struct Battle383700Object9Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle383700Slot
{
    Battle383700Object2* unk00;
    s16 unk04;
    s16 unk06;
};

struct Battle383700Object9
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x2];
    u8 unk17;
    float unk18;
    float unk1c;
    u8 unk20[0x30];
    s32 unk50;
    BattleActor* unk54;
    BattleClass15F5C0* unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle383700Object9Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    Battle383700Object3* unke0;
    s16 unke4;
    s16 unke6;
    Battle383700Slot unke8;
};

struct Battle383700Object2
{
    u8 unk00[0x39D];
    u8 unk39d;
};

class Battle383700Object3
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

    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleClass15F5C0* unk334;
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
    s32 unk468;
    s32 unk46c;
};

class Battle383700Object4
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

struct Battle383700Object11
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    void* unk20;
    void* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle383700Object5
{
    u8 unk00[0x298];
    s32 unk298;
    float unk29c;
};

struct Battle383700Object8
{
    u8 unk00[0x4];
    s16 unk04;
    s16 unk06;
};

void func_00383520(Battle383520Object4* self);

class BattleClass170160;

void func_003B3060(BattleClass170160* self, void* object, s32 value);

void func_00383700(Battle383700Object9* value)
{
    bool state3;
    Battle383700Object3* target4;
    s32 state;
    bool state2;
    s32 result2;
    s32 result3;
    BattleClass15F5C0* target6;
    Battle383700Object8* target7;
    Battle383700Object11 data;
    FieldVec4A vector;

    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (value->unk14)
        {
            case 0:
                if (value->unkd6_bits.bit3 == 0)
                {
                    func_00386250((Battle386250Object6*)value, 0, 4.0f);
                }

                func_00383520((Battle383520Object4*)value);
                value->unk14 = 1;
                value->unk17 = value->unk54->func_slotC8();
                break;
            case 1:
                u8 start = 0;
                Battle383700Slot* slot = &value->unke8;

                if (slot->unk00 != 0)
                {
                    if (slot->unk00->unk39d != 0)
                    {
                        func_002440D0((Battle2440D0Object3*)(D_1B6468->unk18->unkb4), slot->unk06, slot->unk04);
                        slot->unk00 = 0;

                        if (D_1B6468->unk68->unk01 <= 4)
                        {
                            start = true;
                        }
                        else
                        {
                            value->unk14 = 3;
                        }
                    }
                }
                else
                {
                    start = 1;
                }

                if (start)
                {
                    value->unk14 = 2;
                    state3 = 0;
                    Battle383700Object3* target = (Battle383700Object3*)new (0) BattleClass16C190;
                    target4 = target;

                    if (target4 != 0)
                    {
                        target4->unk334 = value->unk58;
                        target4->unk338 = value->unk54;
                        ((Battle383700Object4*)target4->unk290)->func_slot2C();
                        target4->unk358 = 0;
                        target4->unk35c = 0xB;
                        void* state4 = value->unkd8;
                        target4->unk458 = 0;
                        target4->unk460 = (s32)state4;
                        target4->unk46c = func_001F24C0((BattleIndexedData*)state4, (s32)9);
                        result2 = func_001F24C0((BattleIndexedData*)value->unkd8, (s32)1);
                        result3 = func_003AD0A0(result2, func_001F24C0((BattleIndexedData*)value->unkd8, (s32)2) - result2);
                        state2 = 1;

                        if (target4->func_slot54(func_001F24C0((BattleIndexedData*)value->unkd8, (s32)0), func_001F24C0((BattleIndexedData*)value->unkd8, (s32)2), result3, 1) & 0xFF)
                        {
                            s32 result4 = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target4, 1, 2);

                            if (result4 >= 0)
                            {
                                if (value->unkd6_bits.bit6 != 0)
                                {
                                    target4->unk394 = from_sixteenths(value->unk17);
                                }

                                target4->unk39a = 2;
                                value->unke4 = result4;
                                value->unke6 = 2;
                                state2 = 0;
                                state3 = 1;
                                func_003B3060((BattleClass170160*)target4, (void*)func_001F24C0((BattleIndexedData*)value->unkd8, (s32)10), 0);
                            }
                        }

                        if (state2)
                        {
                            target4->func_slot10();
                            target4 = 0;
                            func_00121FE0(0);
                        }
                    }

                    value->unke0 = target4;

                    if (state3)
                    {
                        data.unk1c = 0;
                        data.unk18 = 0;
                        data.unk10 = 0;
                        data.unk14 = 0;
                        data.unk30 = 0;
                        data.unk00 = (s32)value->unkd8;
                        data.unk04 = 3;
                        data.unk08 = 4;
                        target6 = value->unk58;
                        vector = target6->position;
                        vector.y = func_003AD5A0(&vector) - 35.0f;
                        data.unk0c = (s32)&vector;
                        data.unk20 = value->unk54;
                        data.unk24 = target6;
                        Battle383700Object5* target2 = (Battle383700Object5*)func_003AC3F0((Battle3AC3F0Object5*)&data);

                        if (target2 != 0)
                        {
                            target2->unk298 = 3;
                            target2->unk29c = 5.0f;
                            func_003B3060((BattleClass170160*)target2, (void*)func_001F24C0((BattleIndexedData*)value->unkd8, (s32)0xB), 0);
                        }
                    }
                }

                break;
            case 2:
            {
                Battle383700Slot* slot = (Battle383700Slot*)&value->unke0;

                if (slot->unk00 != 0)
                {
                    if (slot->unk00->unk39d != 0)
                    {
                        func_002440D0((Battle2440D0Object3*)(D_1B6468->unk18->unkb4), slot->unk06, slot->unk04);
                        slot->unk00 = 0;
                        value->unk14 = 3;
                    }
                }
                else
                {
                    value->unk14 = 3;
                }

                break;
            }

            case 3:
                if (value->unkd6_bits.bit1 != 0)
                {
                    float scale = value->unk1c + D_1B6688;
                    value->unk1c = scale;

                    if (!(scale < 45.0f))
                    {
                        value->unkd6_bits.bit4 = 1;
                        value->unk50 = 0;
                        value->unkd6_bits.bit0 = 0;
                    }
                }

                break;
            default:
                value->unk14 = 3;
                break;
        }

        if (value->unkd6_bits.bit1 == 0 && value->unk14 >= 2)
        {
            float value18 = value->unk18;
            value18 += D_1B6688;
            float scale2 = value18;

            if (!(scale2 < 240.0f))
            {
                value->unkd6_bits.bit1 = 1;
            }

            value->unk18 = scale2;
        }
    }
}

struct Battle383C20Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

void func_00383C20(BattleClass16C200* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) || D_1B6468->unk68->unk01 >= 9)
    {
        return;
    }

    self->position = ((Battle383C20Object4*)self->unk334)->unk60;

    if (!func_002AEF10(&self->part_set))
    {
        func_003B2750((Battle3B2750Object11*)self);
    }
    else if (!func_003B5CC0((Battle3B5CC0Object7*)&self->unk290))
    {
        self->unk39d = 1;
    }

    self->unk368 += D_1B6688;
}

struct Battle383CE0Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[1];
};

s32 func_00383CE0(Battle383CE0Object* self, void* object, s32 value, s32 value2, s32 value3)
{
    FieldVec4A vector;

    if (!(func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) & 0xFF))
    {
        return 0;
    }

    func_003B5900((Battle3B5900Object2*)self->unk290, (Battle3B5900Object3*)&vector, 0);
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C200::~BattleClass16C200()
{
}

void func_00383DE0(BattleScript* self)
{
    for (s32 i = 0; i < self->unkcc; i++)
    {
        BattleModelObject* value58 = self->unk58[i];
        BattleClass16C200* effect = new (0) BattleClass16C200;

        if (effect != 0)
        {
            effect->unk334 = value58;
            effect->unk338 = (void*)self->unk54;
            static_cast<BattleEffectOwner&>(*effect).owner_slot2C();
            effect->unk358 = 0;
            effect->unk35c = 0x16;
            bool state = true;

            if (effect->func_slot30((void*)func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 1), 0, 0) & 0xFF)
            {
                s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, effect, 1, 2);

                if (result >= 0)
                {
                    self->unke0[i].slot = result;
                    state = false;
                    self->unke0[i].pool = 2;
                }
            }

            if (state)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->unke0[i].object = (BattleEffect*)effect;
        func_00298760((void*)self->unk54, value58, &value58->position, 0, 0x16, 0, 0x100, 0, 0);
    }

    self->unk48 = func_003ACF40((void*)self->unk54, (void*)func_001F24C0(&self->unkd8, 2));
}

void func_00383DE0(BattleScript* self);

void func_00383FD0(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                func_00383DE0(self);
                self->unk14 = 1;
                break;
            case 1:
                s32 state = 1;
                state &= 0xFF;

                for (s32 i = 0; i < self->unkcc; i++)
                {
                    BattleEffect* target = self->unke0[i].object;

                    if (target != 0)
                    {
                        if (target->unk39d != 0)
                        {
                            func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[i].pool, self->unke0[i].slot);
                            self->unke0[i].object = 0;
                        }
                        else
                        {
                            state = 0;
                        }
                    }
                }

                if (state != 0)
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

struct Battle384190Object11
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleActor* unk20;
    s32 unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle384190Layer
{
    FieldVec4A size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];
};

struct Battle384190Particles
{
    Battle384190Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

struct Battle384190Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x8C];
    s32 unk5b0;
    s32 unk5b4;
    u8 unk5b8[0xE0];
    float unk698;
    u8 unk69c[0x4E8];
    LibCharacterRecord* unkb84;

    /** @brief Get unk698. */
    float get_unk698() const
    {
        return unk698;
    }

    /** @brief Get unk520. */
    float get_unk520() const
    {
        return unk520;
    }
};

struct Battle384190Object7
{
    s32 unk00;
    u8 unk04[0xC];
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    u8 unk30[0x24];
    s8 unk54;
    u8 unk55[0xB];
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    u8 unk70[0x4];
    s8 unk74;
};

struct Battle39FAD0Object6;
struct Battle39FAD0Object7;

void* func_0039FAD0(Battle39FAD0Object6* self, s8 value, Battle39FAD0Object7* object);

struct Battle3ACB20Object2;

u8 func_003ACB20(Battle3ACB20Object2* self, BattleActor* value, float amount);

struct Battle265660Object3;
struct BattleData_18_6c_78;

u8 func_00265660(BattleData_18_6c_78* self, void* object, Battle265660Object3* object2);

struct Battle2928D0Object2;
struct Battle2928D0Object3;

void func_002928D0(Battle2928D0Object2* self, Battle2928D0Object3* object, s32 value, s32 value2);

struct Battle3B1520Object;

void* func_003B1520(Battle3B1520Object* self);

extern u8 D_16F450[];
struct Battle3B1590Object;
struct Battle3B1590Object2;

void func_003B1590(Battle3B1590Object2* self, Battle3B1590Object* object);

struct Battle3ACC50Object;
struct Battle3ACC50Object2;

u8 func_003ACC50(Battle3ACC50Object* self, Battle3ACC50Object2* value, float amount);

struct Battle384190Object7Init : Battle384190Object7
{
    Battle384190Object7Init()
    {
        func_003B1520((Battle3B1520Object*)this);
    }

    ~Battle384190Object7Init();
};

struct Battle384190Object7Made : Battle384190Object7Init
{
    Battle384190Object7Made()
    {
        unk00 = (s32)D_16F450;
        *(s32*)&unk60 = 0;
        *(s32*)&unk64 = 0;
        *(s32*)&unk68 = 0;
        unk74 = 0;
    }
};

/** @brief Absolute value. */
static inline s32 absolute(s32 value)
{
    if (value < 0)
    {
        value = -value;
    }

    return value;
}

/**
 * @brief Read a character's level when the encoded levels pass their checksum.
 * @param record Character record.
 * @return Level, or one for a failed checksum.
 */
static inline s32 read_level(const LibCharacterRecord* record)
{
    s32 checksum = record->level_checksum;

    if (checksum != level_checksum(record))
    {
        return 1;
    }

    return record->encoded_level ^ 0x7E93;
}

void func_00384190(BattleClass16C260* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) || D_1B6468->unk68->unk01 >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    float time = self->unk368;
    self->unk368 = time + D_1B6688;

    switch (self->unk36c)
    {
        case 0:
            if (func_002AEF10(&self->part_set))
            {
                self->unk36c = 1;
                self->unk368 = 0.0f;
            }

            break;
        case 1:
        {
            float seconds = 0.016666668f * time;
            float y = -500.0f + 1470.0f * seconds * seconds;
            FieldVec4A position = self->position;
            position.y = y;
            BattleData* scene = D_1B6468;
            bool landed = false;

            if (scene->unk60 <= position.y)
            {
                float floor = func_003AD5A0(&position);
                floor += 50.0f;

                if (!(position.y < floor))
                {
                    position.y = floor;
                    landed = true;
                }
            }

            self->position = position;

            if (landed)
            {
                if (D_1B6468->unk68->unk01 <= 5)
                {
                    self->unk36c = 2;
                    self->unk368 = 0.0f;
                    Battle384190Object11 data;
                    data.unk1c = 0;
                    data.unk18 = 0;
                    data.unk10 = 0;
                    data.unk14 = 0;
                    data.unk30 = 0;
                    data.unk00 = 0;
                    data.unk04 = self->unk460;
                    data.unk08 = self->unk464;
                    data.unk0c = (s32)&position;
                    data.unk20 = (BattleActor*)self->unk338;
                    data.unk24 = (s32)self->unk334;
                    (s32)func_003AC3F0((Battle3AC3F0Object5*)&data);
                    FieldVec4A size;
                    FieldVec4A end_size;
                    clear_vector((LibVector4*)&size);
                    clear_vector((LibVector4*)&end_size);
                    size.y = 1500.0f;
                    size.x = 1500.0f;
                    end_size.y = 2000.0f;
                    end_size.x = 2000.0f;
                    Battle384190Particles particles;
                    Battle384190Layer* layer = particles.layers;
                    layer->unk30 = -400.0f;
                    layer->unk34 = -250.0f;
                    layer->unk38 = 200.0f;
                    layer->unk3c = 0;
                    layer->color = 0x70FFFFFF;
                    layer->size = size;
                    layer->end_size = end_size;
                    layer++;
                    layer->unk30 = -400.0f;
                    layer->unk34 = -250.0f;
                    layer->unk38 = 0.0f;
                    layer->unk3c = 0;
                    layer->color = 0;
                    size.x = size.y = 500.0f;
                    end_size.x = end_size.y = 1000.0f;
                    layer->size = size;
                    layer->end_size = end_size;
                    particles.position = position;
                    particles.position.y = -15.0f;
                    particles.unkb0 = 0x24;
                    particles.unkb4 = -1;
                    particles.unkb8 = 0;
                    particles.unkbc = 0;
                    (s32)func_0039FAD0((Battle39FAD0Object6*)&particles, 1, 0);
                    u8 side = func_0028FDF0((BattleActor*)self->unk334, (BattleActor*)self->unk338);
                    s32 level = read_level(((BattleActor*)self->unk338)->record);
                    s32 skill = absolute(((BattleActor*)self->unk338)->func_slot68(0x1D));
                    skill *= 5;
                    s32 bonus = skill * 4;
                    BattleData_18_70* targets = D_1B6468->unk18->unk70;

                    for (s32 i = 0; i < 0xB; i++)
                    {
                        Battle384190Object5* target = (Battle384190Object5*)(&targets->unk78)[i];

                        if (target != 0 && side == func_0028FDF0((BattleActor*)target, (BattleActor*)self->unk338) && !func_00291010((BattleActor*)target) && !func_00290FD0((const BattleObjectB84*)target) && func_003ACB20((Battle3ACB20Object2*)&position, (BattleActor*)((s32)target), 400.0f))
                        {
                            FieldVec4A foot = target->unk60;

                            BattleData_18_6c_78* map = D_1B6468->unk18->unk6c->unk78;

                            if (D_1B6468->unk60 <= foot.y)
                            {
                                float height;
                                func_00265660(map, &foot, (Battle265660Object3*)&height);

                                if (!(foot.y < height - 30.0f))
                                {
                                    FieldVec4A point = foot;
                                    float push = 0.3f * target->get_unk698();
                                    point.y -= ee_min_tied(push, 35.0f);
                                    float x = position.x - point.x;
                                    float z = position.z - point.z;
                                    float inverse = ee_rsqrt(1.0f, x * x + z * z);
                                    x *= inverse;
                                    z *= inverse;
                                    float reach = 1.15f * target->get_unk520();
                                    point.x += x * reach;
                                    point.z += z * reach;
                                    func_00298760((BattleActor*)self->unk338, target, &point, self->unk358, self->unk35c, &position, (s32)(192.0f * self->unk394), 0, 0);
                                    s32 value5b0 = target->unk5b0;
                                    s32 value5b4 = target->unk5b4;
                                    bool down = false;

                                    if (side == 1)
                                    {
                                        if (!func_00291010((BattleActor*)target) && func_00290C30((BattleActor*)target) == 0 && (value5b0 > 0 || value5b4 > 0) && (!func_00290F90((const BattleObjectB84*)target) || (u32)((u8)func_0010CF80() & 0xFF) < 0x30) && target->unk520 < 100.0f)
                                        {
                                            u32 chance = bonus;
                                            s32 other = read_level(target->unkb84);

                                            if (other < level)
                                            {
                                                chance += 150;
                                            }
                                            else
                                            {
                                                chance -= (other - level) * 10;
                                            }

                                            if (((u8)func_0010CF80() & 0xFF) < chance)
                                            {
                                                down = true;
                                            }
                                        }
                                    }
                                    else if (!func_00291010((BattleActor*)target) && func_00290C30((BattleActor*)target) == 0 && (value5b0 > 0 || value5b4 > 0))
                                    {
                                        down = true;
                                    }

                                    if (down)
                                    {
                                        FieldVec4A impulse;
                                        clear_vector((LibVector4*)&impulse);
                                        impulse.w = 1.0f;
                                        impulse.y = -30.0f;
                                        func_002928D0((Battle2928D0Object2*)target, (Battle2928D0Object3*)&impulse, 1, 1);
                                    }
                                }
                            }
                        }
                    }

                    void* list = (void*)D_1B6468->unk18->unk6c->unk78->unk178;
                    Battle384190Object7* effect = new (0) Battle384190Object7Made;

                    if (effect != 0)
                    {
                        position.y -= 50.0f;
                        effect->unk10 = position;
                        effect->unk20 = 400.0f;
                        effect->unk24 = 200.0f;
                        effect->unk28 = 50.0f;
                        effect->unk2c = 80.0f;
                        effect->unk54 = 2;
                        effect->unk60 = 2.0f;
                        effect->unk64 = 28.0f;
                        effect->unk68 = 0.62831855f;
                        effect->unk6c = 30.0f;
                        func_003B1590((Battle3B1590Object2*)list, (Battle3B1590Object*)effect);
                    }
                }
                else
                {
                    self->unk36c = 2;
                    self->unk368 = 0.0f;
                }
            }
            else
            {
                u8 side = func_0028FDF0((BattleActor*)self->unk334, (BattleActor*)self->unk338);
                float* timer = (&self->unk308);
                BattleData_18_70* targets = D_1B6468->unk18->unk70;

                for (s32 i = 0; i < 0xB; timer++, i++)
                {
                    Battle384190Object5* target = (Battle384190Object5*)(&targets->unk78)[i];

                    if (target != 0 && side == func_0028FDF0((BattleActor*)target, (BattleActor*)self->unk338) && *timer <= 0.0f && !func_00291010((BattleActor*)target) && !func_00290FD0((const BattleObjectB84*)target) && func_003ACC50((Battle3ACC50Object*)&position, (Battle3ACC50Object2*)((s32)target), 140.0f))
                    {
                        const FieldVec4A& foot = target->unk60;
                        FieldVec4A point = foot;
                        float height = 0.8f * target->get_unk698();
                        point.y -= height;
                        float x = position.x - point.x;
                        float z = position.z - point.z;
                        float inverse = ee_rsqrt(1.0f, x * x + z * z);
                        x *= inverse;
                        z *= inverse;
                        float reach = 1.15f * target->get_unk520();
                        point.x += x * reach;
                        point.z += z * reach;
                        func_00298760((BattleActor*)self->unk338, target, &point, self->unk358, self->unk35c, &position, (s32)(256.0f * self->unk394), 0, 0);
                        *timer = 100000.0f;
                    }
                }
            }

            break;
        }
        case 2:
            if (!(time < 30.0f))
            {
                self->unk368 = 0.0f;
                self->unk36c = 3;
                func_00270480((Battle270480Object4*)self, (u8)2);
            }

            break;
        case 3:
        {
            float progress = 0.06666667f * time;

            if (!(progress < 1.0f))
            {
                progress = 1.0f;
                self->unk39d = 1;
            }

            FieldVec4A scale;
            scale.x = 1.0f - progress;
            scale.y = 1.0f + progress;
            scale.z = 1.0f - progress;
            self->unk70 = scale;
            FieldVec4A color(1.0f, 1.0f, 1.0f, 1.0f - progress);
            func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&color);
            break;
        }
    }
}

struct Battle384BA0Object2;

struct Battle384BA0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x2C4];
    Battle384BA0Object2* unk334;
};

struct Battle384BA0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

s32 func_00384BA0(Battle384BA0Object* self, void* object, s32 value, s32 value2, s32 value3)
{
    if (!(func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) & 0xFF))
    {
        return 0;
    }

    FieldVec4A vector = self->unk334->unk60;
    vector.y = -500.0f;
    self->unk60 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C260::~BattleClass16C260()
{
}

struct Battle384CA0Object
{
    FieldVec4A unk00;
};

void func_002AE780(void* object0, s32 value1, s32 value2, float value3);

float func_002AEF40(BattlePartSet* self);

void func_002AEF70(BattlePartSet* object, float value);

void func_00384CA0(BattleClass16C2C0* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;

    if (!!has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) || D_1B6468->unk68->unk01 >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    func_002AE780(self, 0, 0, 1.5f);
    void* state = self->part_set.parts;
    float result = func_002AEF40((BattlePartSet*)state);

    if (!(result < 74.0f))
    {
        func_002AEF70((BattlePartSet*)state, 0.0f);
        self->unk479 = 0;
        self->position = self->unk460;
    }
    else if (self->unk479 == 0 && !(result < 55.0f))
    {
        self->unk479 = 1;
        vu0_move_along_xyz(&vector, &self->position, (u8*)&self->unk2b0, 251.30603f);
        float result2 = func_003AD5A0(&vector);

        if (!(result2 <= vector.y))
        {
            self->unk478 = 1;
            self->unk470 = result2;
            float scale3 = 0.05263158f * (result2 - vector.y);
            scale3 = ee_max(scale3, 10.0f);
            self->unk474 = scale3;
        }
        else
        {
            vector.y = result2;
        }

        self->unk460 = vector;
    }

    if (self->unk478 != 0)
    {
        vector2 = self->position;
        vector2.y += self->unk474 * g_frame_ticks;

        if (!(vector2.y < self->unk470))
        {
            self->unk478 = 0;
            vector2.y = self->unk470;
        }

        self->position = vector2;
        self->unk460.y = vector2.y;
    }

    self->unk368 += g_frame_ticks;

    if (self->unk47a == 0)
    {
        if (!(self->unk368 < 148.0f))
        {
            self->unk47a = 1;
            self->unk368 = 0.0f;
            func_00270480((Battle270480Object4*)self, 2);
        }
    }
    else
    {
        float scale2 = 1.0f - 0.02027027f * self->unk368;
        scale2 = ee_max(scale2, 0.0f);
        Battle384CA0Object* target = (Battle384CA0Object*)&self->scale;
        vector3 = target->unk00;
        vector3.w = scale2;
        func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&vector3);

        if (scale2 <= 0.0f)
        {
            self->unk39d = 1;
        }
    }
}

s32 func_00384F70(BattleEffectBody* self, void* object, s32 value, s32 value2, s32 value3)
{
    FieldVec4A vector;

    if (func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) == 0)
    {
        return 0;
    }

    vector.x = 1.15f;
    vector.w = 1.0f;
    vector.y = 1.15f;
    vector.z = 1.15f;
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C2C0::~BattleClass16C2C0()
{
}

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
    s32 unk58;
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
    BattleClass15EF20* unk48;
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

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00385070(Battle385070Object4* self)
{
    Battle385070Object* target2 = (Battle385070Object*)new (0) BattleClass16C260;
    Battle385070Object* target3 = target2;

    if (target3 != 0)
    {
        target3->unk334 = self->unk58;
        target3->unk338 = self->unk54;
        ((Battle385070Object2*)target3->unk290)->func_slot2C();
        target3->unk358 = 0;
        target3->unk35c = 0x1D;
        bool state = 1;
        target3->unk458 = 0;

        if (target3->func_slot54(func_001F24C0((BattleIndexedData*)self->unkd8, 0), func_001F24C0((BattleIndexedData*)self->unkd8, 1), func_001F24C0((BattleIndexedData*)self->unkd8, 2), 0) & 0xFF)
        {
            s32 result2 = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target3, 1, 2);

            if (result2 >= 0)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    target3->unk394 = from_sixteenths(self->unk54->func_slotC8());
                }

                s32 result = func_001F24C0((BattleIndexedData*)self->unkd8, 4);
                target3->unk460 = func_001F24C0((BattleIndexedData*)self->unkd8, 3);
                target3->unk464 = result;
                target3->unk39a = 2;
                state = 0;
                self->unke4 = result2;
                self->unke6 = 2;
            }
        }

        if (state)
        {
            target3->func_slot10();
            target3 = 0;
            FlushCache(0);
        }
    }

    self->unke0 = target3;
    self->unk48 = func_003ACF40(self->unk54, (void*)func_001F24C0((BattleIndexedData*)self->unkd8, 7));
    BattleClass15EF20* target = self->unk48;

    if (target != 0 && target3 != 0)
    {
        target->unk0c = (LibTransform*)target3->unk58;
        target->unk1fc = 0;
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
    BattleScriptEffect unke0[3];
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

struct Battle385070Object4;

void func_00385070(Battle385070Object4* self);

extern u8 D_16C2C0[];
extern u8 D_16C2E4[];

void func_004CCC50(void* object0, void* object1, float value2);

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
        (s32)func_003B3430(this);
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
static inline void release_slot(BattleScriptEffect* slot)
{
    func_002440D0((Battle2440D0Object3*)(D_1B6468->unk18->unkb4), (s32)slot->pool, (u32)slot->slot);
    slot->object = 0;
}

void func_003852B0(Battle3852B0Object6* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.5f);
                func_00385070((Battle385070Object4*)self);
                self->unk14 = 1;
                break;
            case 1:
            {
                BattleScriptEffect* slot = &self->unke0[0];
                Battle3852B0Object4* first = (Battle3852B0Object4*)slot->object;

                if (first != 0)
                {
                    if (first->unk39d != 0)
                    {
                    release_slot(slot);

                    if (D_1B6468->unk68->unk01 <= 5)
                    {
                        self->unk14 = 2;
                        FieldVec4A vector = first->unk60;
                        vector.y -= 50.0f;
                        float heading = battle_random_below(3.1415927f);

                        for (s32 j = 0; j < 3; j++)
                        {
                            Battle3852B0Object4* target = (Battle3852B0Object4*)new (0) Battle3852B0Object4LayoutMade;

                            if (target != 0)
                            {
                                FieldVec4A vector2;
                                FieldVec4A vector3;
                                target->unk334 = self->unk54;
                                target->unk60 = vector;
                                func_004CC2D0((float)heading, (void*)&vector2);
                                heading += 2.0943952f + battle_random_below(0.37699112f);
                                clear_vector((LibVector4*)&vector3);
                                vector3.w = 1.0f;
                                vector3.x = vector2.w;
                                vector3.z = vector2.z;
                                func_004CCC50(target->unk90, &vector3, 0.0f);
                                target->unk2b0 = vector3;
                                target->unk3a2 = 0;
                                bool failed = true;

                                if (target->func_slot54(func_001F24C0((BattleIndexedData*)self->unkd8, (s32)5), func_001F24C0((BattleIndexedData*)self->unkd8, (s32)6), 0, 0) & 0xFF)
                                {
                                    s32 place = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), (void*)target, (s32)1, (s32)2);

                                    if (place >= 0)
                                    {
                                        target->unkeb = 0;
                                        self->unke0[j].slot = place;
                                        failed = false;
                                        self->unke0[j].pool = 2;
                                    }
                                }

                                if (failed)
                                {
                                    target->func_slot10();
                                    target = 0;
                                    func_00121FE0(0);
                                }
                            }

                            self->unke0[j].object = (BattleEffect*)target;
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
                bool done = true;

                for (s32 i = 0; i < 3; i++)
                {
                    BattleScriptEffect* slot = &self->unke0[i];

                    if (self->unke0[i].object != 0)
                    {
                        if (((Battle3852B0Object4*)self->unke0[i].object)->unk39d != 0)
                        {
                            release_slot(slot);
                        }
                        else
                        {
                            done = false;
                        }
                    }
                }

                if (done)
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
            float value18 = self->unk18;
            value18 += D_1B6688;
            float scale = value18;

            if (!(scale < 90.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = scale;
        }
    }
}

struct Battle3857B0Object6;

struct Battle3857B0Object7Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle3857B0Object7
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    u8 unk28[0x28];
    s32 unk50;
    BattleActor* unk54;
    s32 unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle3857B0Object7Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[1];
};

class Battle3857B0Object3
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x54];
    s32 unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[64];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    BattleActor* unk178;
    u8 unk17c[0x8];
    Battle3857B0Object6* unk184;
    u8 unk188[0x8];
    float unk190;
    u8 unk194[0x4];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0x2];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    FieldVec4A unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
    u8 unk2c4[0xC];
    s32 unk2d0;
};

class Battle3857B0Object4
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

struct Battle3857B0Object6
{
    s32 unk00;
};

struct Battle265540Object;

void func_00265540(Battle265540Object* self, s8 value);

void* func_00271160(void* object0);

struct Battle3B60D0Object2;

void* func_003B60D0(Battle3B60D0Object2* self);

void func_003C9DF0(void* object0);

extern u8 D_170260[];
extern u8 D_170280[];
extern u8 D_1702BC[];
extern u8 D_16C320[];
extern u8 D_16C340[];
extern u8 D_16C37C[];
struct Battle3C9A30Object;
struct Battle3C9A30Object2;

void func_003C9A30(Battle3C9A30Object* self, s32 value, Battle3C9A30Object2* object, float amount);

void func_004CEE30(void* object0, void* object1, float value2);

float func_004CE4C0(void* object0, void* object1);

struct Battle3B5AC0Object2;

s32 func_003B5AC0(Battle3B5AC0Object2* self, s32 value);

struct Battle3857B0Object3Layout
{
    s32 unk00;
    u8 unk04[0x54];
    s32 unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[64];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x4];
    LibVector4 unkf0;
    u8 unk100[0x74];
    s32 unk174;
    BattleActor* unk178;
    u8 unk17c[0x8];
    Battle3857B0Object6* unk184;
    u8 unk188[0x8];
    float unk190;
    u8 unk194[0x4];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0x2];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    LibVector4 unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
    u8 unk2c4[0xC];
    s32 unk2d0;
};

struct Battle3857B0Object3LayoutInit : Battle3857B0Object3Layout
{
    Battle3857B0Object3LayoutInit()
    {
        func_00271160(this);
    }

    ~Battle3857B0Object3LayoutInit();
};

struct Battle3857B0Object3LayoutBase : Battle3857B0Object3LayoutInit
{
    Battle3857B0Object3LayoutBase()
    {
        func_003B60D0((Battle3B60D0Object2*)&unkd0);
        unk00 = (s32)D_16F5E0;
        unke8 = (s32)D_16F600;
        func_003C9DF0(&unk220);
        unk00 = (s32)D_170260;
        unke8 = (s32)D_170280;
        unk2c0 = (s32)D_1702BC;
    }

    ~Battle3857B0Object3LayoutBase();
};

struct Battle3857B0Object3LayoutMade : Battle3857B0Object3LayoutBase
{
    Battle3857B0Object3LayoutMade()
    {
        unk00 = (s32)D_16C320;
        unke8 = (s32)D_16C340;
        unk2c0 = (s32)D_16C37C;
    }
};

static inline void set_running(Battle3857B0Object7* value, bool running)
{
    value->unkd6_bits.bit0 = running;
}

void func_003857B0(Battle3857B0Object7* value)
{
    BattleData_68* state = D_1B6468->unk68;

    if (state->unk02 != 0)
    {
        return;
    }

    switch (value->unk14)
    {
        case 0:
        {
            FieldVec4A direction;
            clear_vector((LibVector4*)&direction);
            direction.y = -1.0f;
            direction.w = 1.0f;
            func_00386250((Battle386250Object6*)value, (Battle386250Object7*)((s32)&direction), 3.0f);
            value->unk14 = 1;
            value->unk17 = value->unk54->func_slotC8();
            func_00265540((Battle265540Object*)D_1B6468->unk18->unk6c->unk78, 1);
            value->unk20 = 45.0f;
            s32 level = value->unk54->func_slot68(0x11);

            if (level < 0)
            {
                level = -level;
            }

            switch (level)
            {
                case 0:
                    value->unk16 = 0;
                    value->unk24 = 484.0f;
                    break;
                case 1:
                case 2:
                case 3:
                    value->unk16 = 12;
                    value->unk24 = 52.0f;
                    break;
                case 4:
                case 5:
                case 6:
                case 7:
                    value->unk16 = 16;
                    value->unk24 = 36.0f;
                    break;
                default:
                    value->unk16 = 20;
                    value->unk24 = 28.0f;
                    break;
            }

            break;
        }
        case 1:
        {
            float timer = value->unk20 - D_1B6688;

            if (timer <= 0.0f)
            {
                if (state->unk01 <= 4)
                {
                    Battle3857B0Object3* shot = (Battle3857B0Object3*)new (0) Battle3857B0Object3LayoutMade;

                    if (shot != 0)
                    {
                        shot->unk174 = value->unk58;
                        shot->unk178 = value->unk54;
                        ((Battle3857B0Object4*)&shot->unkd0)->func_slot2C();
                        shot->unk198 = 0;
                        shot->unk19c = 0x11;
                        func_003C9A30((Battle3C9A30Object*)&shot->unk220, 0, 0, 0.0f);
                        shot->unk2b5 = 1;
                        FieldVec4A size;
                        size.x = 130.0f;
                        size.y = 0.5f;
                        size.z = 160.0f;
                        size.w = 0.0f;
                        shot->unk220 = size;
                        FieldVec4A direction;
                        clear_vector((LibVector4*)&direction);
                        direction.y = 0.70710677f;
                        direction.z = -0.70710677f;
                        FieldVec4A rotation;
                        clear_vector((LibVector4*)&rotation);
                        func_004CEE30(&rotation, &direction, 0.0f);
                        func_004CE4C0(shot->unk90, &rotation);
                        shot->unkf0 = direction;
                        shot->unk1e2 = 0;
                        vu0_load_vf2(&direction);
                        BattleData_18_6c_78* area = D_1B6468->unk18->unk6c->unk78;
                        float left = area->unk1b4;
                        float right = area->unk1b8;
                        float top = area->unk1bc;
                        float bottom = area->unk1c0;
                        float width = 0.5f * (right - left);
                        float depth = 0.5f * (bottom - top);
                        FieldVec4A place;
                        clear_vector((LibVector4*)&place);
                        place.w = 1.0f;

                        switch (value->unk15 & 0xFF & 0xFF)
                        {
                            case 0:
                            case 5:
                            case 9:
                            case 12:
                            case 16:
                                place.x = left + width * func_0010C8E0();
                                place.z = top + depth * func_0010C8E0();
                                break;
                            case 1:
                            case 4:
                            case 10:
                            case 15:
                            case 17:
                                place.x = left + width + width * func_0010C8E0();
                                place.z = top + depth + depth * func_0010C8E0();
                                break;
                            case 2:
                            case 6:
                            case 8:
                            case 14:
                            case 18:
                                place.x = left + width * func_0010C8E0();
                                place.z = top + depth + depth * func_0010C8E0();
                                break;
                            case 3:
                            case 7:
                            case 11:
                            case 13:
                            case 19:
                                place.x = left + width + width * func_0010C8E0();
                                place.z = top + depth * func_0010C8E0();
                                break;
                        }

                        vu0_move_back_along_vf2(&place, 3000.0f, shot->unk60);
                        void* archive = value->unkd8;
                        shot->unk2d0 = (s32)archive;
                        s32 first = func_001F24C0((BattleIndexedData*)archive, 1);
                        s32 data = func_003AD0A0(first, func_001F24C0((BattleIndexedData*)archive, 2) - first);
                        bool failed = true;

                        if (data != 0 && shot->func_slot50(func_001F24C0((BattleIndexedData*)archive, 0), data, 1) & 0xFF)
                        {
                            s32 id = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, shot, 1, 2);

                            if (id >= 0)
                            {
                                if (value->unkd6_bits.bit6 != 0)
                                {
                                    shot->unk1d4 = from_sixteenths(value->unk17);
                                }

                                shot->unk190 = 20.0f;
                                shot->unk1da = 2;
                                failed = false;
                                shot->unkd0 = 2;
                                shot->unkd4 = id;

                                if (func_003B5AC0((Battle3B5AC0Object2*)&shot->unkd0, 1) != 0)
                                {
                                    s32 handle = shot->unk58;
                                    s32 sound = resident_sound_play_at(g_sound, 0x1DB, (ResidentSoundEmitter*)handle, 0, 0, 0x7F, 0);

                                    if (shot->unk184 != 0)
                                    {
                                        shot->unk184->unk00 = sound;
                                    }
                                }
                            }
                        }

                        if (failed)
                        {
                            if (shot != 0)
                            {
                                shot->func_slot08(1);
                            }

                            func_00121FE0(0);
                        }
                    }
                }
                else
                {
                    value->unk14 = 2;
                }

                value->unk15++;

                if (value->unk15 < value->unk16 - 4)
                {
                    timer = value->unk24;
                }
                else
                {
                    timer = 0.33333334f * value->unk24;
                }
            }

            value->unk20 = timer;

            if (value->unkd6_bits.bit1 != 0 && value->unk15 >= value->unk16)
            {
                value->unk14 = 2;
            }

            break;
        }
        case 2:
            value->unk1c += D_1B6688;

            if (value->unk1c >= 60.0f)
            {
                value->unk1c = 0.0f;
                func_00265540((Battle265540Object*)D_1B6468->unk18->unk6c->unk78, 0);
                value->unk14 = 3;
            }

            break;
        case 3:
            value->unk1c += D_1B6688;

            if (value->unk1c >= 180.0f)
            {
                value->unkd6_bits.bit4 = 1;
                value->unk50 = 0;
                set_running(value, false);
            }

            break;
        default:
            value->unk14 = 3;
            break;
    }

    if (value->unkd6_bits.bit1 == 0)
    {
        value->unk18 += D_1B6688;

        if (value->unk18 >= 180.0f || D_1B6468->unk68->unk01 >= 6)
        {
            value->unkd6_bits.bit1 = 1;
        }
    }
}

BattleClass16C320::~BattleClass16C320()
{
}

void func_00386060(void* object, s32 value, void* object2, void* object3)
{
    func_003B41F0((Battle3B41F0Object2*)((u8*)object + 0xD0), value, (s32)object2, (s32)object3);
    ((u8*)object)[0x1DD] = 0;
    ((u8*)object)[0x2BC] = 1;
}

struct Battle3860A0Object4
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
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle3860A0Object2
{
    s32 unk00;
};

void func_003C9480(Battle3C9480Object4* self);

struct Battle249480Object;

struct Battle249480Object2;

struct Battle249480Object3;

void func_00249480(Battle249480Object* self, Battle249480Object2* object, Battle249480Object3* object2, float amount, float amount2);

void func_003860A0(BattleClass16C320* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle3860A0Object4 data;

    if (!has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4))
    {
        func_003C9480((Battle3C9480Object4*)self);

        if (self->unk39d == 0)
        {
            vector = self->position;
            float result = func_003AD5A0(&vector);

            if (!(vector.y < result))
            {
                vector.y = result;
                self->unk39d = 1;
                vector2.x = 15.0f;
                vector2.w = 1.0f;
                vector2.y = 15.0f;
                vector2.z = 15.0f;
                func_00249480((Battle249480Object*)D_1B6468->unk18->unk78, (Battle249480Object2*)&vector2, (Battle249480Object3*)&vector, 90.0f, 0.0f);
                data.unk20 = 0;
                data.unk1c = 0;
                data.unk14 = 0;
                data.unk18 = 0;
                data.unk00 = (s32)self->unk2d0;
                data.unk04 = 2;
                data.unk08 = 4;
                data.unk0c = 3;
                data.unk10 = (s32)&vector;
                data.unk24 = (s32)self->unk338;
                data.unk28 = (s32)self->unk334;
                data.unk2c = self->unk358;
                data.unk30 = self->unk35c;
                data.unk34 = 20.0f;
                BattleClass170160* target2 = (BattleClass170160*)func_003AC5F0((Battle3AC5F0Object5*)&data);

                if (target2 != 0)
                {
                    target2->unk394 = self->unk394;
                    func_003C8390((Battle3C8390Object2*)target2, 4, 0.0f, 50.0f);

                    if (func_003B5AC0((Battle3B5AC0Object2*)&target2->unk290, 1) != 0)
                    {
                        s32 result2 = resident_sound_play_at(g_sound, 0x1BE, target2->sound_emitter, 0, 0, 0x7F, 0);
                        Battle3860A0Object2* target = (Battle3860A0Object2*)target2->unk344;

                        if (target != 0)
                        {
                            target->unk00 = result2;
                        }
                    }
                }
            }
        }
    }
}

struct Battle386250Object6
{
    u8 unk00[0x54];
    BattleActor* unk54;
};

struct Battle386250Object7
{
    FieldVec4A unk00;
};

class Battle386250Object2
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

class Battle386250Object3
{
public:
    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(void* value0);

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

    virtual void func_slot8C(s32 value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x4F2];
    FieldVec4A unk560;
    u8 unk570[0xD0];
    s32 unk640;
    u8 unk644[0x1DC];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    float unk82c;
    u8 unk830[0x8];
    s32 unk838;
    u8 unk83c[0xD4];
    FieldVec4A unk910;
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0x30];
    s8 unk96c;
    u8 unk96d[0x83];
    FieldVec4A unk9f0;
    u8 unka00[192];
    float unkac0;
    float unkac4;
    s8 unkac8;
};

float func_004CCBE0(void* object0, void* object1);

extern u8 D_16C9E0[];
extern u8 D_16CA94[];
extern u8 D_16CAD8[];
extern u8 D_16BB20[];
extern u8 D_16BBD4[];
extern u8 D_16BC18[];

struct Battle386250Object3Layout
{
    u8* unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x4F2];
    LibVector4 unk560;
    u8 unk570[0xD0];
    u8* unk640;
    u8 unk644[0x1F4];
    u8* unk838;
    u8 unk83c[0xFC];
    s32 unk938;
    u8 unk93c[0x30];
    s8 unk96c;
    u8 unk96d[0x153];
    float unkac0;
    float unkac4;
    s8 unkac8;
};

struct Battle386250Object3LayoutInit : Battle386250Object3Layout
{
    Battle386250Object3LayoutInit()
    {
        (s32)func_003977D0((Battle3977D0Object*)this);
    }

    ~Battle386250Object3LayoutInit();
};

struct Battle386250Object3LayoutBase : Battle386250Object3LayoutInit
{
    Battle386250Object3LayoutBase()
    {
        unk00 = D_16C9E0;
        unk640 = D_16CA94;
        unk838 = D_16CAD8;
        unk6c = 0x5001;
    }

    ~Battle386250Object3LayoutBase();
};

struct Battle386250Object3LayoutMade : Battle386250Object3LayoutBase
{
    Battle386250Object3LayoutMade()
    {
        unk00 = D_16BB20;
        unk640 = D_16BBD4;
        unk838 = D_16BC18;
        unk6c = 0x5002;
        unkac0 = 0.0f;
        unkac4 = 0.0f;
        unk96c = 20;
        unk938 = 2;
        FieldVec4A zero;
        clear_vector((LibVector4*)&zero);
        *(FieldVec4A*)&unk560 = zero;
        ((Battle386250Object3*)this)->func_slot8C(20);
        unkac8 = 1;
    }
};

void func_00386250(Battle386250Object6* self, Battle386250Object7* value, float amount)
{
    FieldVec4A centre;
    FieldVec4A position;
    BattleActor* owner = self->unk54;

    if (value == 0)
    {
        func_004CCBE0((void*)((s32)owner->sound_emitter + 0x30), &centre);
    }
    else
    {
        centre = value->unk00;
    }

    Battle386250Object2* bone = (Battle386250Object2*)owner->unk264;

    if (bone->unk61 == 0)
    {
        bone->func_slot60();
    }

    position.x = bone->unk9c;
    position.y = bone->unkac;
    position.z = bone->unkbc;
    position.w = 1.0f;
    u32 color = 0xB0808080;
    u8 kind;

    if (func_0028FDF0(owner, owner) == 0)
    {
        kind = 3;
    }
    else
    {
        kind = 1;
    }

    Battle386250Object3* target = (Battle386250Object3*)new (0) Battle386250Object3LayoutMade;

    if (target != 0)
    {
        func_0039B040((Battle39B040Object2*)target, 0x18, kind);
        target->func_slot24(&position);
        target->unk910 = centre;
        func_003AE210((Battle3AE210Object*)target, color, color, 70.0f, 40.0f, 0.0f);
        FieldVec4A angle;
        FieldVec4A speed;
        clear_vector((LibVector4*)&angle);
        clear_vector((LibVector4*)&speed);
        angle.z = 1.5707964f;
        target->unk9f0 = angle;
        vu0_scale_xyz(target->unka00, &speed, 0.5f);
        target->unkac0 = 0.055555556f;
        target->unkac4 = 0.083333336f;
        target->unk828 = 1;
        target->unk82c = amount;
        bool added = false;

        if (target->func_slot108() != 0)
        {
            s32 slot = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target, 0, 2);

            if (slot >= 0)
            {
                added = true;
                target->unk820 = 2;
                target->unk824 = slot;
            }
        }

        if (!added)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            func_00121FE0(0);
        }
    }

    Battle386250Object3* target2 = (Battle386250Object3*)new (0) Battle386250Object3LayoutMade;

    if (target2 != 0)
    {
        target2->unk96c = 0x20;
        func_0039B040((Battle39B040Object2*)target2, 0x18, kind);
        target2->func_slot24(&position);
        target2->unk910 = centre;
        func_003AE210((Battle3AE210Object*)target2, color, color, 120.0f, 90.0f, 0.0f);
        FieldVec4A angle2;
        FieldVec4A speed2;
        clear_vector((LibVector4*)&angle2);
        clear_vector((LibVector4*)&speed2);
        angle2.z = -1.5707964f;
        target2->unk9f0 = angle2;
        vu0_scale_xyz(target2->unka00, &speed2, 0.5f);
        target2->unkac0 = 0.055555556f;
        target2->unkac4 = 0.083333336f;
        target2->unk828 = 1;
        target2->unk82c = amount;
        bool added2 = false;

        if (target2->func_slot108() != 0)
        {
            s32 slot = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target2, 0, 2);

            if (slot >= 0)
            {
                added2 = true;
                target2->unk820 = 2;
                target2->unk824 = slot;
            }
        }

        if (!added2)
        {
            if (target2 != 0)
            {
                target2->func_slot08(1);
            }

            func_00121FE0(0);
        }
    }
}

struct Battle386730Object
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
};

struct Battle3976C0Object2;

void* func_003976C0(Battle3976C0Object2* self, s16 value);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00386730(Battle386730Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C9E0;
        self->unk640 = (s32)D_16CA94;
        self->unk838 = (s32)D_16CAD8;
        func_003976C0((Battle3976C0Object2*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the model. */
BattleClass16BB20::~BattleClass16BB20()
{
}

class Battle386850Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C();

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
    u8 unk26[0xA];
    FieldVec4A unk30;
    FieldVec4A unk40;
    BattleActor* unk50;
    BattleClass15F5C0* unk54;
    s32 unk58;
    s32 unk5c;
    float unk60;
    s32 unk64;
    s32 unk68;
    float unk6c;
    s8 unk70;
};

class Battle386850Object2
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

extern u8 D_16C3B0[];

struct Battle3AE190Object;

void func_003AE190(void* self, void* object, Battle3AE190Object* object2, float amount, float amount2);

void func_00386850(BattleScript* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    void* result = (void*)func_00100AC0(0x80, 0);
    Battle386850Object* target = (Battle386850Object*)result;

    if (result != 0)
    {
        *(s32*)((u8*)target) = (s32)D_15BE40;
        *(s32*)((u8*)target) = (s32)D_15BE50;
        target->unk04 = 0;
        target->unk08 = 0;
        *(s32*)((u8*)target) = (s32)D_15BE60;
        target->unk0e = 0;
        target->unk0f = 0;
        target->unk10 = 0;
        *(s32*)((u8*)target) = (s32)D_15ED70;
        target->unk14 = -1;
        target->unk18 = -1;
        target->unk1c = 0;
        target->unk20 = 0;
        target->unk25 = 0;
        *(s32*)((u8*)target) = (s32)D_16C3B0;
        target->unk5c = 0;
        target->unk60 = 6.0f;
        target->unk6c = 1.0f;
        target->unk70 = 0;
    }

    if (target != 0)
    {
        Battle386850Object2* target2 = (Battle386850Object2*)self->unk54->unk264;

        if (target2->unk61 == 0)
        {
            target2->func_slot60();
        }

        vector.x = target2->unk9c;
        vector.y = target2->unkac;
        vector.z = target2->unkbc;
        vector.w = 1.0f;
        BattleClass15F5C0* target3 = (BattleClass15F5C0*)self->unk58[0];
        vector2 = target3->position;
        vector2.y -= 0.5f * target3->unk698;
        func_004CCBE0(((u8*)&self->unk54->rotation), &vector3);
        func_003AE190(&vector, &vector2, (Battle3AE190Object*)&vector3, 0.5235988f, 0.7853982f);
        vector3.w = 0.0f;
        vector.x += 20.0f * vector3.x;
        vector.z += 20.0f * vector3.z;
        target->unk40 = vector3;
        target->unk30 = vector;
        target->unk54 = target3;
        target->unk50 = self->unk54;
        target->unk64 = 0;
        target->unk68 = 4;
        target->unk58 = func_001F24C0(&self->unkd8, (s32)0);
        bool state = 1;

        if (target->func_slot1C() != 0)
        {
            s32 result2 = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target, 1, 2);

            if (result2 >= 0)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    target->unk6c = from_sixteenths(self->unk54->func_slotC8());
                }

                self->unke0[0].slot = result2;
                state = 0;
                self->unke0[0].pool = 2;
            }
        }

        if (state)
        {
            target->func_slot10();
            target = 0;
            func_00121FE0(0);
        }
    }

    self->unke0[0].object = (BattleEffect*)target;
    self->unk48 = (BattleClass15EF20*)(int)func_003ACF40(self->unk54, (void*)func_001F24C0(&self->unkd8, (s32)1));
}

struct Battle386B50Object
{
    s16 unk00;
};

struct Battle386B50Object2
{
    u8 unk00[0x70];
    u8 unk70;
};

void func_00386850(BattleScript* self);

void func_00386B50(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                self->unk14 = 1;
                Battle386B50Object* target2 = (Battle386B50Object*)((s32)self->unk54->record + 0);
                s32 state = target2->unk00;

                if (self->unkd6_bits.bit3 == 0 || state != 2)
                {
                    func_00386250((Battle386250Object6*)self, 0, 0.75f);
                }

                if (self->unkd6_bits.bit3 != 0)
                {
                    self->unkd6_bits.bit1 = 1;
                }

                func_00386850(self);
                break;
            case 1:
                if (self->unk48 != 0)
                {
                    float scale = self->unk1c + g_frame_ticks;
                    self->unk1c = scale;

                    if (!(scale < 35.0f))
                    {
                        void* value48 = self->unk48;

                        if (value48 != 0)
                        {
                            func_002628E0(D_1B6468->unk18->unkb8, value48, 20);
                            self->unk48 = 0;
                        }
                    }
                }

                Battle386B50Object2* target = (Battle386B50Object2*)self->unke0[0].object;

                if (target != 0 && target->unk70 != 0)
                {
                    func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[0].pool, self->unke0[0].slot);
                    self->unke0[0].object = 0;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float scale2 = self->unk18 + g_frame_ticks;
            self->unk18 = scale2;

            if (!(scale2 < 45.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }
        }
    }
}

struct Battle386D60Length
{
    u8 unk00[0x5C];
    float unk5c;
};

class Battle386D60Line
{
public:
    s32 unk00;
    Battle386D60Length* unk04;
    s32 unk08;

    virtual ~Battle386D60Line();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();
};

struct Battle386D60Object
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    FieldVec4A unk40;
    BattleActor* unk50;
    BattleActor* unk54;
    s32 unk58;
    Battle386D60Line* unk5c;
    float unk60;
    s32 unk64;
    s32 unk68;
    float unk6c;
    u8 unk70;
};

extern float D_1B6568;
extern u8 D_1B6288;
extern u8 D_1B628C;

s32 func_0045BD20(void* object0, void* object1, void* object2);

s32 func_0045DCC0(void* object0);

s32 func_003AD4F0(void* value0, void* value1, s32 value2, void* object3);

void func_00386D60(Battle386D60Object* self)
{
    BattleData_68* state = D_1B6468->unk68;

    if (state->unk02 != 0 || state->unk01 >= 9)
    {
        return;
    }

    if (self->unk5c != 0)
    {
        if (self->unk5c->func_slot18() != 0)
        {
            if (D_1B6468->unk68->unk01 < 6)
            {
                self->unk60 += D_1B6688;

                if (!(self->unk60 < 6.0f))
                {
                    self->unk60 = 0.0f;
                    FieldVec4A start = self->unk30;
                    FieldVec4A end;
                    float length = self->unk5c->unk04->unk5c;
                    length = ee_max(length, 10.0f);
                    vu0_move_along_xyzw(&end, &start, &self->unk40, length);
                    D_1B6568 = 50.0f;
                    D_1B6288 = 1;
                    D_1B628C = 1;
                    BattleData_18_70* list = D_1B6468->unk18->unk70;
                    u8 side = func_0028FDF0(self->unk54, self->unk50);

                    for (s32 i = 0; i < 11; i++)
                    {
                        BattleActor* actor = (&list->unk78)[i];

                        if (actor != 0 && side == func_0028FDF0(actor, self->unk50) && !func_00291010(actor) && !func_00290FD0((const BattleObjectB84*)actor))
                        {
                            FieldVec4A hits[2];

                            if (func_0045BD20((u8*)actor + 0x294, &start, &end) != 0)
                            {
                                s32 index = func_003AD4F0(&start, hits, func_0045DCC0(hits), 0);
                                func_00298760(self->unk50, actor, &hits[index], self->unk64, self->unk68, &start, (s32)(256.0f * self->unk6c), 0, 0);
                            }
                        }
                    }

                    D_1B6568 = 0.0f;
                }
            }
        }
        else
        {
            self->unk70 = 1;
            delete self->unk5c;
            self->unk5c = 0;
            func_00121FE0(0);
        }
    }
}

class Battle386FF0Object3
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

struct Battle386FF0Object4
{
    FieldVec4A unk00;
    u8 unk10[0x10];
    FieldVec4A unk20;
    u8 unk30[0x10];
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    u8 unk60[0x4];
    float unk64;
    float unk68;
    float unk6c;
    u8 unk70[0x4];
    float unk74;
    float unk78;
    u8 unk7c[0x4];
    float unk80;
    u8 unk84[0x8];
    float unk8c;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    float unka0;
    s32 unka4;
    s32 unka8;
    u8 unkac[0x4];
};

class Battle386FF0Object
{
public:
    Battle386FF0Object3* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(Battle386FF0Object4* params);

    virtual void func_slot10(Battle386FF0Object4* params);
};

struct Battle386FF0Object2
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    FieldVec4A unk40;
    u8 unk50[0x8];
    s32 unk58;
    Battle386FF0Object* unk5c;
    u8 unk60[0x10];
    s8 unk70;
};

s32 func_00386FF0(Battle386FF0Object2* self)
{
    Battle386FF0Object* target = (Battle386FF0Object*)operator new(0x10, 0);

    if (target != 0)
    {
        target = (Battle386FF0Object*)(s32)func_00398230((FieldArgumentStore12*)target);
    }

    if (target != 0)
    {
        Battle386FF0Object4 params;
        target->func_slot10(&params);
        params.unk00 = self->unk30;
        params.unk20 = self->unk40;
        params.unk40 = 128.0f;
        params.unk44 = 255.0f;
        params.unk48 = 92.0f;
        params.unk4c = 128.0f;
        params.unk58 = 1;
        params.unk5c = 5.0f;
        params.unk64 = -15.0f;
        params.unk50 = self->unk58;
        params.unk54 = 1;
        params.unk68 = 1000.0f;
        params.unk6c = 5000.0f;
        params.unk74 = -100.0f;
        params.unk78 = -180.0f;
        params.unk80 = 70.0f;
        params.unk8c = 15.0f;
        params.unk90 = 5.0f;
        params.unk94 = 10.0f;
        params.unk98 = 25.0f;
        params.unk9c = 5.0f;
        params.unka0 = 4.0f;
        params.unka4 = 15;
        params.unka8 = 75;

        if (target->func_slot0C(&params) != 0)
        {
            self->unk5c = target;
            target->unk00->func_slotFC();
        }
        else
        {
            self->unk70 = 1;

            if (target != 0)
            {
                target->func_slot08(1);
            }

            FlushCache(0);
        }
    }
    else
    {
        self->unk70 = 1;
    }

    return 1;
}

struct Battle3871B0Object2;

struct Battle3871B0Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3871B0Object2* unk1c;
    s32 unk20;
};

struct Battle3871B0Object2
{
    s32 unk00[1];
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003871B0(Battle3871B0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C3B0;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 state = self->unk1c->unk00[i];

                    if (state >= 0 && resident_sound_is_active(g_sound, state) != 0)
                    {
                        resident_sound_stop(g_sound, state, 0);
                        self->unk1c->unk00[i] = -1;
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

struct Battle3B2F80Object;

void func_003B2F80(Battle3B2F80Object* self, s32 value, s32 value2, s32 value3);

void func_00387300(BattleScript* self)
{
    Battle387300Object3 data;
    data.unk20 = 0;
    data.unk1c = 0;
    data.unk14 = 0;
    data.unk18 = 0;
    data.unk00 = (s32)&self->unkd8;
    data.unk04 = 0;
    data.unk08 = 2;
    data.unk0c = 1;
    data.unk10 = (s32)&self->unk54->position;
    data.unk18 = (s32)&self->unk54->rotation;
    data.unk24 = self->unk54;
    data.unk28 = (s32)self->unk58[0];
    data.unk30 = 8;
    data.unk34 = 30.0f;
    data.unk2c = 0;
    BattleClass170160* target = (BattleClass170160*)func_003AC5F0((Battle3AC5F0Object5*)&data);

    if (target != 0)
    {
        if (self->unkd6_bits.bit6 != 0)
        {
            target->unk394 = from_sixteenths(self->unk54->func_slotC8());
        }

        func_003B2F80((Battle3B2F80Object*)target, 0, func_001F24C0(&self->unkd8, 3), func_001F24C0(&self->unkd8, 4));
        func_003C8390((Battle3C8390Object2*)target, 4, 30.0f, 210.0f);
        func_003C8390((Battle3C8390Object2*)target, 8, 32.0f, 212.0f);
        func_003C8390((Battle3C8390Object2*)target, 0x10, 39.0f, 51.0f);
        func_003C8390((Battle3C8390Object2*)target, 0x10, 130.0f, 165.0f);
    }

    if (self->unkd6_bits.bit3 == 0)
    {
        self->unk48 = func_003ACF40(self->unk54, (void*)func_001F24C0(&self->unkd8, 5));
    }
}

void func_00387300(BattleScript* self);

void func_003874F0(BattleScript* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                if (self->unkd6_bits.bit3 == 0)
                {
                    func_00386250((Battle386250Object6*)self, 0, 3.0f);
                }

                func_00387300(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 180.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_12;
                    }
                }
                else
                {
                block_12:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 420.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

/** Store 0x2 at receiver offset 0x1AC. */
void func_00387650(ConstantByteSetterOwnertext_003806E0* self)
{
    self->unk1ac = 0x2;
}

class Battle387660Object3;

struct Battle387660Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x68];
    s32 unkd8;
    u8 unkdc[0x4];
    float unke0;
    u8 unke4;
    u8 unke5[0xB];
    u8 unkf0[136];
    void* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x8];
    float unk1a8;
    u8 unk1ac;
    u8 unk1ad[0x23];
    s32 unk1d0;
    float unk1d4;
    u8 unk1d8[0x5];
    s8 unk1dd;
    u8 unk1de[0x42];
    FieldVec4A unk220;
    Battle387660Object3* unk230;
    s8 unk234;
};

struct Battle387660Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    s8 unk0d;
    s8 unk0e;
    s8 unk0f;
    u8 unk10[0x1];
    s8 unk11;
    u8 unk12[0xE];
};

class Battle387660Object3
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

    virtual float func_slot5C(s32 value0, s32 value1);
};

class Battle3B3710Object4;

struct Battle3B5210Object;

s32 func_003B5210(Battle3B5210Object* value, s32 value2);

void func_00387660(Battle387660Object2* value)
{
    void* state;
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle387660Object4 data;
    s32 result2;

    if (has_missing_bits(D_1B6468->unk68->unk02, value->unke4) || D_1B6468->unk68->unk01 >= 9)
    {
        return;
    }

    func_003B3710((Battle3B3710Object4*)value);
    u8 value1ac = value->unk1ac;
    float scale2 = value->unk1a8;

    switch (value1ac)
    {
        case 1:
        case 2:
            float scale = 1.0f - 0.05f * scale2;

            if (scale <= 0.0f)
            {
                scale = 0.0f;
                value->unk1dd = 1;
            }

            vector.x = scale;
            vector.y = scale;
            vector.z = scale;
            vector.w = scale;
            func_00270810((Battle270810Object6*)value, (const FieldVec4A*)&vector);
        case 0:
            const void* point = &value->unk60;
            const void* direction = value->unkf0;
            vu0_move_along_xyz_scale_first(&vector2, point, direction, 35.0f * D_1B6688);

            if (value->unk1ac != 2)
            {
                u8 one = 1;
                data.unk0c = one;
                data.unk0f = one;
                data.unk11 = 4;
                data.unk00 = (s32)&vector2;
                data.unk04 = (s32)&value->unk220;
                data.unk08 = (s32)&state;
                data.unk0d = 0;
                data.unk0e = 0;
                result2 = func_003B5210((Battle3B5210Object*)((u8*)value + 0xD0), (s32)&data);
            }
            else
            {
                result2 = -1;
            }

            if (result2 == 0)
            {
                func_00298760(value->unk178, state, &value->unk220, value->unk198, value->unk19c, &vector2, (s32)(value->unk1d4 * value->unk1d0), 0, 0);
                vector2.y = 10000.0f;
                value->unk234 = 1;
                value->unk1dd = 1;
            }
            else if (result2 == 3)
            {
                value->unk1dd = 1;
            }
            else if (!(scale2 < value->unke0))
            {
                if (value->unkd8 == 0)
                {
                    vector2.y = 10000.0f;
                    value->unk234 = 1;
                    value->unk1dd = 1;
                }
                else
                {
                    value->unk1ac = 1;
                    scale2 = 0.0f;
                    func_00270480((Battle270480Object4*)value, 2);
                }
            }
            else
            {
                float low;
                float high;
                float y;
                y = vector2.y;
                low = D_1B6468->unk60;
                high = D_1B6468->unk5c;

                if (low <= y && y <= high)
                {
                    float result = func_003AD5A0(&vector2);

                    if (!(vector2.y < result))
                    {
                        vector2.y = result;
                        value->unk220 = vector2;
                        vector2.y = 10000.0f;
                        value->unk234 = 1;
                        value->unk1dd = 1;
                    }
                }
            }

            value->unk60 = vector2;
            Battle387660Object3* target = value->unk230;

            if (target != 0 && value->unk1ac == 0)
            {
                target->func_slot5C((s32)&vector2, 1);
            }

            break;
        default:
            value->unk1dd = 1;
            break;
    }

    scale2 += D_1B6688;
    value->unk1a8 = scale2;
}

float func_003AD3C0(void* object0, void* object1, void* object2, s32 value3, void* object4, s32 value5, float value6, float value7);

s32 func_003879A0(BattleEffectBody* self, void* object, s32 value, s32 value2)
{
    if (!(func_003B3C00((Battle3B3C00Object2*)self, object, value, value2) & 0xFF))
    {
        return 0;
    }

    D_1B6568 = 5.0f;
    float result = func_003AD3C0(&self->position, &self->unked[3], &self->unk220, 0, 0, 1, 2000.0f, 100.0f);
    *(s32*)&D_1B6568 = 0;

    if (!(result < 0.0f))
    {
        self->unke0 = 0.028571429f * result;
        self->unkd8 = 0;
    }
    else
    {
        self->unke0 = 57.142857f;
        self->unkd8 = 1;
    }

    return 1;
}

/** @brief Destroy the object. */
BattleClass16C3E0::~BattleClass16C3E0()
{
}

class Battle387B00Object2;
class Battle387B00Object3;

struct Battle387B00Object9Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle387B00Object9
{
    Battle3852B0Object9 unk00[2];
    u8 unk10[0x5];
    u8 unk15;
    u8 unk16[0x3E];
    BattleActor* unk54;
    BattleClass15F5C0* unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle387B00Object9Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    BattleScriptEffect unke0[10];
    Battle387B00Object3* unk130;
    s16 unk134;
    s16 unk136;
    Battle387B00Object2* unk138;
    s16 unk13c;
    s16 unk13e;
    u8 unk140[0xA0];
    FieldVec4A unk1e0;
};

class Battle387B00Object2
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
};

class Battle387B00Object3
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
};

class Battle387B00Object4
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x88];
    BattleClass15F5C0* unk174;
    BattleActor* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0xC];
    s8 unk1ac;
    u8 unk1ad[0x27];
    float unk1d4;
    u8 unk1d8[0x58];
    Battle387B00Object2* unk230;
    s8 unk234;
};

class Battle387B00Object6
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

class Battle387B00Object7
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

struct Battle387B00Object10
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct Battle39DE90Object;

void* func_0039DE90(Battle39DE90Object* self);

void* func_00271160(void* object);

struct Battle3ADEB0Object;

struct Battle3ADEB0Object2;

float func_003ADEB0(Battle3ADEB0Object* self, Battle3ADEB0Object2* object, u8 value);

struct Battle3B3AB0Object3;

class BattleClass16C660;

void func_003B3AB0(BattleClass16C660* self, void* object, s32 value);

static inline void set_slot(BattleScriptEffect* slot, s32 value, s32 kind)
{
    slot->slot = value;
    slot->pool = kind;
}

void func_00387B00(Battle387B00Object9* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    Battle387B00Object10 data;
    FieldVec4A vector4;

    if (D_1B6468->unk68->unk01 <= 5)
    {
        u8 value15 = self->unk15;
        void* state5 = self->unkd8;

        if (value15 == 0)
        {
            Battle387B00Object2* target5 = (Battle387B00Object2*)func_00100AC0(0x240, 0);

            if (target5 != 0)
            {
                target5 = (Battle387B00Object2*)func_0039DE90((Battle39DE90Object*)target5);
            }

            Battle387B00Object2* target2 = target5;

            if (target2 != 0)
            {
                bool state2 = 1;

                if (target2->func_slot50(func_001F24C0((BattleIndexedData*)state5, 2), 0, 0) & 0xFF)
                {
                    s32 result5 = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target2, 1, 2);

                    if (result5 >= 0)
                    {
                        self->unk13c = result5;
                        state2 = 0;
                        self->unk13e = 2;
                    }
                }

                if (state2)
                {
                    target2->func_slot10();
                    target2 = 0;
                    func_00121FE0(0);
                }
            }

            self->unk138 = target2;
        }

        if (!(value15 & 0xFF))
        {
            Battle387B00Object3* target6 = (Battle387B00Object3*)func_00100AC0(0x240, 0);

            if (target6 != 0)
            {
                target6 = (Battle387B00Object3*)func_0039DE90((Battle39DE90Object*)target6);
            }

            Battle387B00Object3* target3 = target6;

            if (target3 != 0)
            {
                bool state3 = 1;

                if (target3->func_slot50(func_001F24C0((BattleIndexedData*)state5, 3), 0, 0) & 0xFF)
                {
                    s32 result6 = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target3, 1, 0);

                    if (result6 >= 0)
                    {
                        self->unk134 = result6;
                        state3 = 0;
                        self->unk136 = 0;
                    }
                }

                if (state3)
                {
                    target3->func_slot10();
                    target3 = 0;
                    func_00121FE0(0);
                }
            }

            self->unk130 = target3;
        }

        Battle387B00Object4* target = (Battle387B00Object4*)new (0) BattleClass16C3E0;
        Battle387B00Object4* target4 = target;

        if (target4 != 0)
        {
            BattleClass15F5C0* target8 = self->unk58;
            target4->unk174 = target8;
            target4->unk178 = self->unk54;
            ((Battle387B00Object6*)target4->unkd0)->func_slot2C();
            target4->unk198 = 0;
            target4->unk19c = 5;
            Battle387B00Object7* target7 = (Battle387B00Object7*)self->unk54->unk264;

            if (target7->unk61 == 0)
            {
                target7->func_slot60();
            }

            vector.x = target7->unk9c;
            vector.y = target7->unkac;
            vector.z = target7->unkbc;
            vector.w = 1.0f;
            clear_vector((LibVector4*)&vector2);

            if (value15 & 0xFF)
            {
                vector3 = self->unk1e0;
                float result = func_003ADEB0((Battle3ADEB0Object*)&vector2, (Battle3ADEB0Object2*)&vector3, 0);
                result += 0.017453292f * (15.0f - 30.0f * battle_random_fraction());
                func_004CC2D0(result, &data);
                vector3.x = data.unk08;
                vector3.z = data.unk0c;
                float result2 = func_003ADEB0((Battle3ADEB0Object*)&vector2, (Battle3ADEB0Object2*)&vector3, 1);
                result2 += 0.017453292f * (5.0f - 10.0f * battle_random_fraction());
                vector3.y = func_004CC690(result2);
                func_004CF5E0(&vector3);
            }
            else
            {
                func_004CCBE0(((u8*)&self->unk54->rotation), &vector3);
                vector4 = target8->position;
                float result8 = vector_distance(&vector, &vector4);
                vector4.x = vector.x + vector3.x * result8;
                float height = target8->unk698;
                vector4.y -= 0.75f * height;
                vector4.z = vector.z + vector3.z * result8;
                void* out = &vector3;
                vu0_subtract_xyz(out, &vector4, &vector);
                func_004CF5E0(&vector3);
                self->unk1e0 = vector3;
            }

            func_004CEE30(&vector2, &vector3, 0.0f);
            func_004CE4C0(target4->unk90, &vector2);
            vu0_move_along_xyz(&vector, &vector, &vector3, 20.0f);
            target4->unk60 = vector;
            s32 result3 = func_001F24C0((BattleIndexedData*)state5, 1);
            s32 result4 = func_003AD0A0(result3, func_001F24C0((BattleIndexedData*)state5, 2) - result3);
            bool state4 = 1;

            if (target4->func_slot50(func_001F24C0((BattleIndexedData*)state5, 0), result4, 1) & 0xFF)
            {
                s32 result7 = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target4, 1, 2);

                if (result7 >= 0)
                {
                    if (self->unkd6_bits.bit6 != 0)
                    {
                        u32 count = self->unk54->func_slotC8() & 0xFF;
                        target4->unk1d4 = 0.0625f * count;
                    }

                    target4->unk230 = self->unk138;
                    set_slot(&self->unke0[value15 & 0xFF], result7, 2);
                    state4 = 0;
                    func_003B3AB0((BattleClass16C660*)(Battle3B3AB0Object3*)target4, (void*)func_001F24C0((BattleIndexedData*)state5, 4), 1);
                }
            }

            if (state4)
            {
                target4->func_slot10();
                target4 = 0;
                func_00121FE0(0);
            }
        }

        self->unke0[value15 & 0xFF].object = (BattleEffect*)target4;
    }
}

class Battle388210Object2;

struct Battle388210Object4Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle388210Object4
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17[0x1];
    float unk18;
    float unk1c;
    float unk20;
    u8 unk24[0x24];
    s32 unk48;
    u8 unk4c[0x4];
    s32 unk50;
    BattleActor* unk54;
    u8 unk58[0x7E];
    union
    {
        u8 unkd6;
        Battle388210Object4Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    BattleScriptEffect unke0[10];
    Battle388210Object2* unk130;
    s16 unk134;
    s16 unk136;
    s32 unk138;
    s16 unk13c;
    s16 unk13e;
};

struct Battle388210Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x16D];
    u8 unk1dd;
    u8 unk1de[0x42];
    u8 unk220[20];
    u8 unk234;
};

class Battle388210Object2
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

    virtual void func_slot5C(void* value0, s32 value1);
};

class Battle388210Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);
};

void func_00387B00(Battle387B00Object9* self);

s32 func_004DAD90(void* object0);

class Battle3ACD10Object2;

BattleClass15EF20* func_003ACD10(Battle3ACD10Object2* self, void* object, s32 value);

void func_002628E0(void* object0, void* object1, s32 value2);

void func_00388210(Battle388210Object4* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                self->unk48 = 0;
                self->unk14 = 1;
                s32 state2 = self->unk54->func_slot68(5);

                if (state2 < 0)
                {
                    state2 = -state2;
                }

                switch (state2)
                {
                    case 0:
                        self->unk16 = 0;
                        break;
                    case 3:
                    case 2:
                    case 1:
                        self->unk16 = 5;
                        break;
                    case 7:
                    case 6:
                    case 5:
                    case 4:
                        self->unk16 = 7;
                        break;
                    default:
                        self->unk16 = 10;
                        break;
                }
            case 1:
                s32 value16 = self->unk16;

                if (self->unk15 < value16)
                {
                    float scale = self->unk1c - g_frame_ticks;
                    self->unk1c = scale;

                    if (scale <= 0.0f)
                    {
                        func_00387B00((Battle387B00Object9*)self);
                        self->unk15++;
                        self->unk1c = 5.0f;
                    }
                }

                bool state = 1;

                for (s32 i = 0; i < value16; i++)
                {
                    Battle388210Object* target3 = (Battle388210Object*)self->unke0[i].object;

                    if (target3 != 0)
                    {
                        if (target3->unk1dd != 0)
                        {
                            func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[i].pool, self->unke0[i].slot);
                            self->unke0[i].object = 0;

                            if (target3->unk234 != 0 && D_1B6468->unk68->unk01 < 6)
                            {
                                Battle388210Object2* target = self->unk130;

                                if (target != 0)
                                {
                                    target->func_slot5C(target3->unk220, 4);
                                }

                                Battle388210Object3* target2 = (Battle388210Object3*)operator new(0x210, 0);

                                if (target2 != 0)
                                {
                                    target2 = (Battle388210Object3*)func_004DAD90(target2);
                                }

                                if (target2 != 0)
                                {
                                    FieldVec4A vector = target3->unk60;
                                    target2->func_slot20(&vector);
                                    void* result = (void*)func_003ACD10((Battle3ACD10Object2*)target2, (void*)func_001F24C0((BattleIndexedData*)self->unkd8, 5), 1);

                                    if (result != 0)
                                    {
                                        func_002628E0(D_1B6468->unk18->unkb8, result, 20);
                                    }
                                }
                            }
                        }
                        else
                        {
                            state = 0;
                        }
                    }
                }

                if ((state && self->unk15 >= value16) || D_1B6468->unk68->unk01 >= 6)
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk20 < 120.0f))
                {
                    self->unk14 = 3;

                    if (self->unk130 != 0)
                    {
                        func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unk136, self->unk134);
                        self->unk130 = 0;
                    }

                    if (self->unk138 != 0)
                    {
                        func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unk13e, self->unk13c);
                        self->unk138 = 0;
                    }
                }

                self->unk20 += g_frame_ticks;
                break;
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
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

struct Battle388630Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

class Battle388630Object2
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x88];
    Battle388630Object* unk174;
    Battle388630Object* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x3F];
    s8 unk1df;
    u8 unk1e0[0x1];
    s8 unk1e1;
    u8 unk1e2[0x3];
    s8 unk1e5;
    s8 unk1e6;
    s8 unk1e7;
};

class Battle388630Object3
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

struct Battle388630Object5
{
    u8 unk00[0x270];
    FieldVec4A unk270;
    u8 unk280[0x60];
    FieldVec4A unk2e0;
};

void func_00388630(BattleScript* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    Battle388630Object* target3 = (Battle388630Object*)self->unk58[0];
    bool state;
    Battle388630Object5* target2;
    Battle388630Object2* target;
    vector = target3->unk60;
    func_00298760((void*)self->unk54, target3, &vector, 0, 0x12, 0, 0x100, 0, 0);
    void* made = (void*)func_00100AC0(0x220, 0);
    target = (Battle388630Object2*)made;

    if (made != 0)
    {
        func_00271160(target);
        func_003B60D0((Battle3B60D0Object2*)&target->unkd0);
        *(void**)target = D_16F5E0;
        target->unke8 = (s32)D_16F600;
    }

    if (target != 0)
    {
        target->unk174 = target3;
        target->unk178 = target3;
        ((Battle388630Object3*)&target->unkd0)->func_slot2C();
        target->unk198 = 0;
        target->unk19c = 20;
        target->unk60 = vector;
        state = 1;
        target->unk1e5 = 1;
        target->unk1e6 = 0;
        target->unk1e7 = 0;

        if (target->func_slot50(func_001F24C0(&self->unkd8, (s32)0), 0, 0) & 0xFF)
        {
            s32 result = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target, 1, 2);

            if (result >= 0)
            {
                target->unk1df = 1;
                target->unk1e1 = 1;
                state = 0;
                target->unkd8 = 1;
                target->unkdc = 1.0f;
                target->unkd0 = 2;
                target->unkd4 = result;
                target2 = (Battle388630Object5*)func_003B5C90((u8*)&target->unkd0, 0);

                if (target2 != 0)
                {
                    float scale2 = 0.028571429f * target3->unk520;
                    clear_vector((LibVector4*)&vector3);
                    vector2.x = 10.0f * scale2;
                    vector2.y = 5.0f * scale2;
                    vector2.z = vector2.x;
                    float scale = 60.0f * scale2;
                    vector3.x = scale;
                    vector3.z = scale;
                    vector4.x = 128.0f;
                    vector4.y = 128.0f;
                    vector4.z = 24.0f;
                    vector4.w = 64.0f;
                    func_0043AEA0(target2, &vector2, 0.0f);
                    target2->unk2e0 = vector3;
                    target2->unk270 = vector4;
                }
            }
        }

        if (state)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            func_00121FE0(0);
        }
    }

    self->unk48 = (BattleClass15EF20*)(int)func_003ACF40((void*)self->unk54, (void*)func_001F24C0(&self->unkd8, (s32)1));
}

void func_00388630(BattleScript* self);

void func_003888A0(BattleScript* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                func_00388630(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 60.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_10;
                    }
                }
                else
                {
                block_10:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 240.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

void func_003889F0(void* object)
{
    func_003B24E0((Battle3B24E0Object6*)object);

    if (((u8*)object)[0x39D] != 0) {
        ((u8*)object)[0xEB] = 0;
    }
}

struct Battle388A30Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

void func_00388A30(BattleClass16C440* self)
{
    u8 value2a4 = self->unk2a4;
    BattleData_68* target = D_1B6468->unk68;

    if (has_missing_bits(target->unk02, value2a4) || target->unk01 >= 9)
    {
        return;
    }

    self->position = ((Battle388A30Object2*)self->unk334)->unk60;
    func_003B2750((Battle3B2750Object11*)self);

    if (func_002AEF10(&self->part_set) && !func_003B5CC0((Battle3B5CC0Object7*)&self->unk290))
    {
        self->unk39d = 1;
    }
}

struct Battle388AD0Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[1];
};

s32 func_00388AD0(Battle388AD0Object* self, void* object, s32 value, s32 value2, s32 value3)
{
    FieldVec4A vector;

    if (!(func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) & 0xFF))
    {
        return 0;
    }

    func_003B5900((Battle3B5900Object2*)self->unk290, (Battle3B5900Object3*)&vector, 0);
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C440::~BattleClass16C440()
{
}

void func_00388BD0(BattleScript* self)
{
    for (s32 i = 0; i < self->unkcc; i++)
    {
        BattleModelObject* value58 = self->unk58[i];
        BattleClass16C440* effect = new (0) BattleClass16C440;

        if (effect != 0)
        {
            effect->unk334 = value58;
            effect->unk338 = (void*)self->unk54;
            static_cast<BattleEffectOwner&>(*effect).owner_slot2C();
            effect->unk358 = 0;
            effect->unk35c = 0x15;
            bool state = true;

            if (effect->func_slot30((void*)func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 1), 0, 0) & 0xFF)
            {
                s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, effect, 1, 2);

                if (result >= 0)
                {
                    self->unke0[i].slot = result;
                    state = false;
                    self->unke0[i].pool = 2;
                }
            }

            if (state)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->unke0[i].object = (BattleEffect*)effect;
        func_00298760((void*)self->unk54, value58, &value58->position, 0, 0x15, 0, 0x100, 0, 0);
    }

    self->unk48 = func_003ACF40((void*)self->unk54, (void*)func_001F24C0(&self->unkd8, 2));
}

void func_00388BD0(BattleScript* self);

void func_00388DC0(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                func_00388BD0(self);
                self->unk14 = 1;
                break;
            case 1:
                s32 state = 1;
                state &= 0xFF;

                for (s32 i = 0; i < self->unkcc; i++)
                {
                    BattleEffect* target = self->unke0[i].object;

                    if (target != 0)
                    {
                        if (target->unk39d != 0)
                        {
                            func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[i].pool, self->unke0[i].slot);
                            self->unke0[i].object = 0;
                        }
                        else
                        {
                            state = 0;
                        }
                    }
                }

                if (state != 0)
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

class BattleEffectBody;

void func_002AE3F0(BattleEffectBody* self);

extern u8 D_3E40A0[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E40A8[];

void func_00388F80(BattleClass16C4A0* self)
{
    func_002AE3F0(self);
    void* value50 = (void*)self->model;
    self->unk600 = (void*)func_00473940(value50, D_3E40A0);
    self->unk604 = func_00473940(value50, D_3E40A8);
}

struct Battle388FE0Object3;
struct Battle388FE0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[180];
    u8 unk2a4;
    u8 unk2a5[0x63];
    float unk308[11];
    void* unk334;
    void* unk338;
    u8 unk33c[0x30];
    u8 unk36c;
    u8 unk36d[0x293];
    Battle388FE0Object3* unk600[2];
    float unk608[4];
    s32 unk618;
    float unk61c;
};

struct Battle388FE0Object3
{
    u8 unk00[0x7D0];
    float unk7d0;
    float unk7d4;
};

struct Battle388FE0Object9
{
    float unk00;
    float unk04;
    s32 unk08;
    u8 unk0c[0x4];
};

struct Battle388FE0Object6
{
    s32 unk00;
    u8 unk04[0xC];
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    u8 unk30[0x24];
    s8 unk54;
    u8 unk55[0x1B];
};

struct Battle388FE0Object8
{
    s32 unk00;
    u8 unk04[0xC];
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    u8 unk30[0x24];
    s8 unk54;
    u8 unk55[0x1B];
};

struct Battle3C83D0Object6;

void func_003C83D0(Battle3C83D0Object6* self);

extern float D_3DDB40[];

extern u8 D_16F490[];

class Battle3B1590Object;

struct ObjAAAA0;

void func_002AAAA0(ObjAAAA0* object, float value);

u8 func_00290B90(BattleActor* self);

struct Battle2AA980Object;

void func_002AA980(Battle2AA980Object* self);

extern u8 D_16F470[];

struct Battle388FE0Object6Init : Battle388FE0Object6
{
    Battle388FE0Object6Init()
    {
        func_003B1520((Battle3B1520Object*)this);
    }

    ~Battle388FE0Object6Init();
};

struct Battle388FE0Object6Made : Battle388FE0Object6Init
{
    Battle388FE0Object6Made()
    {
        unk00 = (s32)D_16F490;
    }
};

struct Battle388FE0Object8Init2 : Battle388FE0Object8
{
    Battle388FE0Object8Init2()
    {
        func_003B1520((Battle3B1520Object*)this);
    }

    ~Battle388FE0Object8Init2();
};

struct Battle388FE0Object8Made2 : Battle388FE0Object8Init2
{
    Battle388FE0Object8Made2()
    {
        unk00 = (s32)D_16F470;
    }
};

void func_00388FE0(Battle388FE0Object2* self)
{
    Battle388FE0Object9 data;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;

    if (!has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4))
    {
        func_003C83D0((Battle3C83D0Object6*)self);

        for (s32 i = 0; i < 2; i++)
        {
            Battle388FE0Object3* target4 = self->unk600[i];

            if (target4 != 0)
            {
                s32 index = i * 2;

                for (s32 j = 0; j < 2; j++, index++)
                {
                    float scale = self->unk608[index] + D_1B6688 * D_3DDB40[index];

                    if (!(scale <= 1.0f))
                    {
                        scale -= 1.0f;
                    }
                    else if (scale < 0.0f)
                    {
                        scale += 1.0f;
                    }

                    self->unk608[index] = scale;

                    if (j == 0)
                    {
                        target4->unk7d0 = scale;
                    }
                    else
                    {
                        target4->unk7d4 = scale;
                    }
                }
            }
        }

        switch (self->unk36c)
        {
            case 0:
                if (!(func_002AEF40((BattlePartSet*)self->unk1f0) < 218.0f))
                {
                    data.unk08 = 0;
                    data.unk00 = 6.0f;
                    data.unk04 = 6.0f;
                    vector = self->unk60;
                    func_00249480((Battle249480Object*)(D_1B6468->unk18->unk78), (Battle249480Object2*)&data, (Battle249480Object3*)&vector, 416.0f, 0.1f);
                    void* value178 = (void*)D_1B6468->unk18->unk6c->unk78->unk178;
                    Battle388FE0Object6* target2 = new (0) Battle388FE0Object6Made;

                    if (target2 != 0)
                    {
                        target2->unk10 = vector;
                        target2->unk20 = 1000.0f;
                        target2->unk24 = 200.0f;
                        target2->unk28 = 50.0f;
                        target2->unk2c = 20.0f;
                        target2->unk54 = 2;
                        func_003B1590((Battle3B1590Object2*)value178, (Battle3B1590Object*)target2);
                    }

                    self->unk36c++;
                    return;
                }

                break;
            case 1:
                if (D_1B6468->unk68->unk01 <= 4)
                {
                    vector2 = self->unk60;
                    s32 state = func_0028FDF0((BattleActor*)self->unk334, self->unk338) & 0xFF;
                    s32 i;
                    BattleData_18_70* target8 = D_1B6468->unk18->unk70;

                    for (i = 0; i < 11; i++)
                    {
                        void* value78 = (void*)(&target8->unk78)[i];

                        if (value78 != 0 && state == (func_0028FDF0((BattleActor*)value78, self->unk338) & 0xFF) && !func_00291010((BattleActor*)value78) && !func_00290FD0((const BattleObjectB84*)value78) && func_003ACB20((Battle3ACB20Object2*)&vector2, (BattleActor*)value78, 1000.0f))
                        {
                            func_002AAAA0((ObjAAAA0*)value78, 10.0f);

                            if (self->unk308[i] <= 0.0f)
                            {
                                if (!(self->unk618 & func_0010CF80()))
                                {
                                    self->unk308[i] = self->unk61c;
                                }
                            }
                            else if (!func_00290B90((BattleActor*)value78))
                            {
                                func_002AA980((Battle2AA980Object*)value78);
                                self->unk308[i] -= D_1B6688;
                            }
                        }
                    }
                }

                if (!(func_002AEF40((BattlePartSet*)self->unk1f0) < 320.0f))
                {
                    void* value1782 = (void*)D_1B6468->unk18->unk6c->unk78->unk178;
                    Battle388FE0Object8* target3 = new (0) Battle388FE0Object8Made2;

                    if (target3 != 0)
                    {
                        target3->unk10 = vector3 = self->unk60;
                        target3->unk20 = 1000.0f;
                        target3->unk24 = 200.0f;
                        target3->unk28 = 50.0f;
                        target3->unk2c = 20.0f;
                        target3->unk54 = 2;
                        func_003B1590((Battle3B1590Object2*)value1782, (Battle3B1590Object*)target3);
                    }

                    self->unk36c++;
                }

                break;
        }
    }
}

class Battle389420Object2;

struct Battle389420Object
{
    u8 unk00[0x338];
    Battle389420Object2* unk338;
    u8 unk33c[0x2DC];
    s32 unk618;
    float unk61c;
};

class Battle389420Object2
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

    virtual s32 func_slot68(s32 value0);

};

struct Battle3C8640Object;

u8 func_003C8640(Battle3C8640Object* self, void* object, s32 value, s32 value2, s32 value3);

void func_002AE510(BattleActor* self, s32 value, s32 value2, s32 value3, s32 value4);

s32 func_00389420(Battle389420Object* self, void* object, s32 value, s32 value2, s32 value3)
{
    float scale;
    s32 state2;

    if (!(func_003C8640((Battle3C8640Object*)self, object, value, value2, value3) & 0xFF))
    {
        return 0;
    }

    s32 state = self->unk338->func_slot68(0x18);

    if (state < 0)
    {
        state = -state;
    }

    switch (state)
    {
        case 0:
            scale = 0.0f;
            state2 = -1;
            break;
        case 3:
        case 2:
        case 1:
            scale = 30.0f;
            state2 = 0x1FF;
            break;
        case 7:
        case 6:
        case 5:
        case 4:
            scale = 45.0f;
            state2 = 0xFF;
            break;
        default:
            state2 = 0x7F;
            scale = 60.0f;
            break;
    }

    self->unk618 = state2;
    self->unk61c = scale;
    func_002AE510((BattleActor*)self, 9, 1, 1, 0);
    return 1;
}

class Battle389510Object2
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
    u8 unk360[0x40];
    s8 unk3a0;
    u8 unk3a1[0x267];
    s32 unk608;
    s32 unk60c;
    float unk610;
    s32 unk614;
};

struct Battle389510Object3Base
{
    u8 unk00[0x18];
};

class Battle389510Object3 : public Battle389510Object3Base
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

struct Battle265660Object2;

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00389510(BattleScript* self)
{
    float scale;
    FieldVec4A vector;
    bool state;
    BattleModelObject* target2 = self->unk58[0];
    Battle389510Object2* target = (Battle389510Object2*)new (0) BattleClass16C4A0;

    if (target != 0)
    {
        target->unk334 = target2;
        target->unk338 = (s32)(void*)self->unk54;
        ((Battle389510Object3*)&target->unk290)->func_slot2C();
        target->unk358 = 0;
        target->unk35c = 0x18;
        target->unk3a0 = 1;
        vector = target2->position;
        func_00265660((BattleData_18_6c_78*)(Battle265660Object2*)D_1B6468->unk18->unk6c->unk78, &vector, (Battle265660Object3*)&scale);
        vector.y = scale - 20.0f;
        target->unk60 = vector;
        s32 result = func_001F24C0(&self->unkd8, 1);
        s32 result2 = func_003AD0A0(result, func_001F24C0(&self->unkd8, 2) - result);
        state++;

        if (result2 != 0)
        {
            if (target->func_slot54(func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 2), result2, 1) & 0xFF)
            {
                s32 result3 = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target, 1, 2);

                if (result3 >= 0)
                {
                    state = 0;
                    target->unk290 = 2;
                    target->unk294 = result3;
                }
            }
        }

        if (state)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            FlushCache(0);
        }
    }

    self->unk48 = (BattleClass15EF20*)(s32)func_003ACF40((void*)self->unk54, (void*)func_001F24C0(&self->unkd8, 3));
}

/** @brief Destroy the object. */
BattleClass16C4A0::~BattleClass16C4A0()
{
}

void func_00389510(BattleScript* self);

void func_003897E0(BattleScript* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 2.0f);
                func_00389510(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 120.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_10;
                    }
                }
                else
                {
                block_10:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 720.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

class Battle389930Object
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
    s32 unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0xC0];
    s8 unk458;
    u8 unk459[0x7];
    s32 unk460;
    s32 unk464;
    u8 unk468[0x4];
    s32 unk46c;
    float unk470;
};

class Battle389930Object3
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

void func_00389930(void* object)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    s32 state3;
    BattleScript* self = (BattleScript*)object;
    Battle389930Object* target2 = (Battle389930Object*)new (0) BattleClass16C600;

    if (target2 != 0)
    {
        s32 named11 = (s32)self->unk58[0];
        BattleActor* target = self->unk54;
        target2->unk334 = named11;
        target2->unk338 = target;
        ((Battle389930Object3*)&target2->unk290)->func_slot2C();
        target2->unk358 = 0;
        target2->unk35c = 7;
        target2->unk458 = 0;
        s32 state2 = self->unk54->func_slot68(7);

        if (state2 < 0)
        {
            state2 = -state2;
        }

        switch (state2)
        {
            case 0:
                state3 = 1;
                break;
            case 3:
            case 2:
            case 1:
                state3 = 6;
                break;
            case 7:
            case 6:
            case 5:
            case 4:
                state3 = 8;
                break;
            default:
                state3 = 10;
                break;
        }

        target2->unk46c = state3;
        target2->unk470 = 40.0f / state3;
        func_004CCBE0(((u8*)&target->rotation), &vector2);
        vu0_move_along_xyz_vf4(&vector, ((u8*)&target->position), &vector2, 100.0f + target->unk520);
        void* state4 = ((u8*)&self->unkd8);
        vector.y -= 200.0f;
        target2->unk60 = vector;
        target2->unk460 = (s32)state4;
        target2->unk464 = (s32)&self->unk15;
        self->unk15++;
        u8 state = 1;

        if (target2->func_slot54(func_001F24C0((BattleIndexedData*)state4, (s32)0), func_001F24C0((BattleIndexedData*)state4, (s32)1), 0, 0) & 0xFF)
        {
            s32 result = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target2, 1, 2);

            if (result >= 0)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    target2->unk394 = from_sixteenths(self->unk54->func_slotC8());
                }

                target2->unk290 = 2;
                state = 0;
                target2->unk294 = result;
            }
        }

        if (state)
        {
            target2->func_slot10();
            func_00121FE0(0);
        }
    }

    if (self->unkd6_bits.bit3 == 0)
    {
        self->unk48 = (BattleClass15EF20*)(int)func_003ACF40(self->unk54, (void*)func_001F24C0(&self->unkd8, (s32)0xC));
    }
}

void func_00389930(void* object0);

void func_00389C30(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                if (self->unkd6_bits.bit3 == 0)
                {
                    func_00386250((Battle386250Object6*)self, 0, 3.0f);
                }

                func_00389930(self);
                self->unk14 = 2;
                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0 && self->unk15 == 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 180.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

extern u8 D_3E4100[];
extern u8 D_3E4108[];

void func_00389D60(BattleEffect* self)
{
    void* value50 = (void*)self->model;

    if (value50 != 0)
    {
        self->unk230 = (s32)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E4100);
        self->unk28c = (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E4108);
        func_002AE3F0(self);
    }
}

struct Battle389DD0Object11;
struct Battle389DD0Object3;
class Battle389DD0Object4;
class Battle389DD0Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x3C];
    FieldVec4A unk40;
    u8 unk50[0x8];
    s32 unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[156];
    Battle389DD0Object4* unk28c;
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    void* unk338;
    u8 unk33c[0x8];
    Battle389DD0Object3* unk344;
    u8 unk348[0x10];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e;
    u8 unk36f[0x21];
    s32 unk390;
    float unk394;
    u8 unk398[0x5];
    u8 unk39d;
    u8 unk39e[0xC6];
    Battle389DD0Object11* unk464;
    float unk468;
    float unk46c;
    float unk470;
    float unk474;
    float unk478;
    float unk47c;
    float unk480;
    float unk484;
    float unk488;
    float unk48c;
    s32 unk490;
};

class Battle389DD0Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual float func_slot0C();
};

struct Battle389DD0Object11
{
    u8 unk00;
};

struct Battle389DD0Object3
{
    s32 unk00[1];
};

class Battle389DD0Object4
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

struct Battle389DD0Object7
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    s32 unk1c;
    float unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    s32 unk34;
    u8 unk38[0x4];
    float unk3c;
    float unk40;
    s32 unk44;
    u8 unk48[0x8];
    Battle389DD0Object4* unk50;
    u8 unk54[0x1C];
};

struct Battle3BCBE0Object2;

struct Battle3BCBE0Object3;

void func_003BCBE0(Battle3BCBE0Object2* self, Battle3BCBE0Object3* object, u8 value, float amount);

struct Battle3B5A00Object;

s32 func_003B5A00(Battle3B5A00Object* self);

void func_002AED60(BattlePartSet* object, u8 value);

s32 func_002AED30(BattlePartSet* object);

void func_002AED00(BattlePartSet* object);

float func_003AD460(void* object0, void* object1);

extern u8 D_16BB00[];
extern u8 D_16BAE0[];

struct Battle3BE670Object;

class Battle3BE670Object2;

s32 func_003BE670(Battle3BE670Object* value, Battle3BE670Object2* value2);

void func_003BD9A0(u8* object, u32 index);

struct Battle389DD0Object7Init : Battle389DD0Object7
{
    Battle389DD0Object7Init()
    {
    }

    ~Battle389DD0Object7Init();
};

struct Battle389DD0Object7Made : Battle389DD0Object7Init
{
    Battle389DD0Object7Made()
    {
        unk44 = (s32)D_16BB00;
        unk2c = 0;
        unk2d = 0;
        unk2e = 0;
        unk34 = 0;
        unk3c = 1.0f;
        unk40 = 1.0f;
        unk30 = 0;
        unk44 = (s32)D_16BAE0;
    }
};

void func_00389DD0(Battle389DD0Object8* value)
{
    float scale;
    float scale2;
    float scale3;
    float scale4;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    FieldVec4A vector5;
    FieldVec4A vector6;
    FieldVec4A vector7;
    FieldVec4A vector8;
    FieldVec4A vector9;
    FieldVec4A vector10;
    FieldVec4A vector11;

    if (!has_missing_bits(D_1B6468->unk68->unk02, value->unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)value);

        if (value->unk39d != 0)
        {
            ((Battle389DD0Object2*)value->unk290)->func_slot0C();
            value->unk464->unk00--;
            return;
        }

        u8 value36c = value->unk36c;
        float scale11 = value->unk368 + D_1B6688;

        switch (value36c)
        {
            case 0:
                scale11 += D_1B6688;
                float scale8 = 0.016666668f * scale11;
                float value474 = value->unk474;
                vector2 = value->unk2b0;
                vector = value->unk60;
                vector.x += vector2.x * value474;
                vector.y += 100.0f * scale8 * scale8;
                vector.z += vector2.z * value474;
                float value468 = value->unk468;

                if (!(vector.y < value468))
                {
                    vector.y = value468;
                    value->unk36c = 1;
                    func_003BCBE0((Battle3BCBE0Object2*)D_1B6468->unk18->unkf0, (Battle3BCBE0Object3*)&vector, 1, 3.0f);
                    s32 result = func_003B5A00((Battle3B5A00Object*)value->unk290);

                    if (result >= 0)
                    {
                        s32 result2 = resident_sound_play_at(g_sound, 0x235, (ResidentSoundEmitter*)value->unk58, 0, 0, 0x7F, 0);
                        Battle389DD0Object3* target2 = value->unk344;

                        if (target2 != 0)
                        {
                            target2->unk00[result] = result2;
                        }
                    }
                }

                value->unk60 = vector;
                break;
            case 1:
                Battle389DD0Object4* target8 = value->unk28c;

                if (target8->unk61 == 0)
                {
                    target8->func_slot60();
                }

                BattleData* battle = D_1B6468;
                vector3.x = target8->unk9c;
                vector3.y = target8->unkac;
                vector3.z = target8->unkbc;
                vector3.w = 1.0f;
                func_00265660(battle->unk18->unk6c->unk78, &vector3, (Battle265660Object3*)&scale);
                vector3.y = scale;
                value->unk60 = vector3;

                if (func_002AEF10((BattlePartSet*)value->unk1f0))
                {
                    value->func_slot20(1, 0.0f, 1, 0);
                    func_002AED60((BattlePartSet*)value->unk1f0, 1);
                    value->unk36c = 2;
                }

                break;
            case 2:
                if (func_002AED30((BattlePartSet*)value->unk1f0) != 0)
                {
                    s32 state2 = battle_random() & 0xFF;

                    if (state2 <= 0x54)
                    {
                        func_002AEF70((BattlePartSet*)value->unk1f0, 0.0f);
                    }
                    else if (state2 <= 0xA9)
                    {
                        func_002AEF70((BattlePartSet*)value->unk1f0, 120.0f);
                    }
                    else
                    {
                        func_002AEF70((BattlePartSet*)value->unk1f0, 210.0f);
                    }

                    func_002AED00((BattlePartSet*)value->unk1f0);
                }

                if (!(scale11 < value->unk470))
                {
                    value->func_slot20(2, 6.0f, 1, 1);
                    func_002AED60((BattlePartSet*)value->unk1f0, 0);
                    scale11 = 0.0f;
                    value->unk36c = 3;
                }

                break;
            case 3:
                BattleActor* target5 = value->unk334;

                if (func_00291010(target5) || func_00290FD0((const BattleObjectB84*)target5) || D_1B6468->unk68->unk01 >= 6)
                {
                    value->unk36c = 5;
                }
                else
                {
                    vector4 = value->unk60;
                    vector5 = value->unk334->position;
                    vector6 = value->unk2b0;
                    func_003AE190(&vector4, &vector5, (Battle3AE190Object*)&vector6, value->unk48c, 0.0f);
                    value->unk2b0 = vector6;
                    clear_vector((LibVector4*)&vector7);
                    func_004CEE30(&vector7, &vector6, 0.0f);
                    func_004CE4C0(value->unk90, &vector7);
                    float scale5 = value->unk47c + 0.2f * D_1B6688;
                    scale5 = ee_min(scale5, value->unk478);
                    value->unk47c = scale5;
                    vu0_move_along_xyz(&vector4, &vector4, &vector6, scale5);
                    func_00265660(D_1B6468->unk18->unk6c->unk78, &vector4, (Battle265660Object3*)&scale2);
                    vector4.y = scale2;
                    value->unk60 = vector4;

                    if (!(scale11 < 5.0f))
                    {
                        scale11 = 0.0f;
                        func_003BCBE0((Battle3BCBE0Object2*)D_1B6468->unk18->unkf0, (Battle3BCBE0Object3*)&vector4, 2, 3.0f);
                    }

                    value->unk488 += D_1B6688;
                    bool state3 = false;

                    if (!(value->unk488 < 300.0f))
                    {
                        state3 = 1;
                    }
                    else
                    {
                        vector5.y = vector4.y;

                        BattleActor* goal = value->unk334;
                        float radius = goal->unk520;

                        if (vector_distance(&vector4, &vector5) <= 200.0f + radius && func_003AD460(value, value->unk334) <= 0.34906584f)
                        {
                            state3 = 1;
                        }
                    }

                    if (state3)
                    {
                        value->unk36c = 4;
                        scale11 = 0.0f;
                        value->unk46c = vector4.y;
                        s32 result3 = func_003B5A00((Battle3B5A00Object*)value->unk290);

                        if (result3 >= 0)
                        {
                            s32 result4 = resident_sound_play_at(g_sound, 0x235, (ResidentSoundEmitter*)value->unk58, 0, 0, 0x7F, 0x1964);
                            Battle389DD0Object3* target3 = value->unk344;

                            if (target3 != 0)
                            {
                                target3->unk00[result3] = result4;
                            }
                        }

                        if (D_1B6468->unk68->unk01 < 6)
                        {
                            BattleData_18_c0* target = D_1B6468->unk18->unkc0;

                            if (target != 0)
                            {
                                Battle389DD0Object7* target7 = new (0) Battle389DD0Object7Made;

                                if (target7 != 0)
                                {
                                    target7->unk50 = value->unk28c;
                                    target7->unk00 = 64.0f;
                                    target7->unk04 = 64.0f;
                                    target7->unk08 = 64.0f;
                                    target7->unk0c = 96.0f;
                                    target7->unk10 = 64.0f;
                                    target7->unk14 = 64.0f;
                                    target7->unk18 = 64.0f;
                                    target7->unk1c = 0;
                                    target7->unk20 = 10.0f;
                                    target7->unk24 = 3.0f;
                                    target7->unk28 = 0x12;
                                    value->unk490 = func_003BE670((Battle3BE670Object*)target->unk00, (Battle3BE670Object2*)target7);
                                }
                            }
                        }
                    }
                }

                break;
            case 4:
                vu0_move_along_xyz(&vector8, &value->unk60, &value->unk2b0, 10.0f);
                float scale10 = 0.016666668f * scale11;
                vector8.y = value->unk46c - value->unk480 * scale10 + 490.0f * scale10 * scale10;
                func_00265660(D_1B6468->unk18->unk6c->unk78, &vector8, (Battle265660Object3*)&scale3);

                if (!(vector8.y < scale3))
                {
                    vector8.y = scale3;
                    func_003BCBE0((Battle3BCBE0Object2*)D_1B6468->unk18->unkf0, (Battle3BCBE0Object3*)&vector8, 1, 3.0f);
                    value->unk36c = 5;
                    s32 result5 = func_003B5A00((Battle3B5A00Object*)value->unk290);

                    if (result5 >= 0)
                    {
                        s32 result6 = resident_sound_play_at(g_sound, 0x235, (ResidentSoundEmitter*)value->unk58, 0, 0, 0x7F, 0);
                        Battle389DD0Object3* target4 = value->unk344;

                        if (target4 != 0)
                        {
                            target4->unk00[result5] = result6;
                        }
                    }

                    s32 value490 = value->unk490;

                    if (value490 >= 0)
                    {
                        BattleData_18_c0* target9 = D_1B6468->unk18->unkc0;

                        if (target9 != 0)
                        {
                            func_003BD9A0((u8*)target9->unk04, value490);
                        }

                        value->unk490 = -1;
                    }
                }
                else if (D_1B6468->unk68->unk01 <= 4 && value->unk36d == 0)
                {
                    BattleActor* target6 = value->unk334;

                    if (!func_00291010(target6) && !func_00290FD0((const BattleObjectB84*)target6) && func_003ACB20((Battle3ACB20Object2*)&vector8, target6, 20.0f))
                    {
                        vector9 = target6->position;
                        float height = target6->unk698;

                        if ((!(vector9.y < vector8.y) && vector9.y - height <= 20.0f + vector8.y) || (!(vector8.y <= vector9.y) && vector8.y - 20.0f <= vector9.y))
                        {
                            func_00298760(value->unk338, target6, &vector8, value->unk358, value->unk35c, &vector8, (s32)(value->unk394 * value->unk390), 0, 0);
                            value->unk36d++;
                        }
                    }
                }

                value->unk60 = vector8;
                break;
            case 6:
            case 5:
                vu0_move_along_xyz(&vector10, &value->unk60, &value->unk2b0, value->unk478);
                s32 state = func_00265660(D_1B6468->unk18->unk6c->unk78, &vector10, (Battle265660Object3*)&scale4) & 0xFF;
                vector10.y = scale4;
                value->unk60 = vector10;

                if (state != 0)
                {
                    float scale12 = value->unk484 + D_1B6688;

                    if (value->unk36e == 0)
                    {
                        if (!(scale12 < 45.0f))
                        {
                            func_00270480((Battle270480Object4*)value, 2);
                            scale12 = 0.0f;
                            value->unk36e++;
                        }
                    }
                    else
                    {
                        const FieldVec4A* colour = &value->unk40;
                            vector11 = *colour;
                        float scale7 = 1.0f - 0.022222223f * scale12;
                        scale7 = ee_max(scale7, 0.0f);
                        vector11.w = scale7;
                        func_00270810((Battle270810Object6*)value, (const FieldVec4A*)&vector11);

                        if (scale7 <= 0.0f)
                        {
                            ((Battle389DD0Object2*)value->unk290)->func_slot0C();
                            value->unk464->unk00--;
                        }
                    }

                    value->unk484 = scale12;
                }
                else
                {
                    ((Battle389DD0Object2*)value->unk290)->func_slot0C();
                    value->unk464->unk00--;
                }

                if (!(scale11 < 5.0f))
                {
                    scale11 = 0.0f;
                    func_003BCBE0((Battle3BCBE0Object2*)D_1B6468->unk18->unkf0, (Battle3BCBE0Object3*)&vector10, 2, 3.0f);
                }

                break;
        }

        value->unk368 = scale11;
    }
}

BattleClass16BB00::~BattleClass16BB00()
{
    s32 value30 = (s32)unk30;

    if (value30 != 0)
    {
        operator delete[]((void*)(value30 - 0x10));
    }

    unk30 = 0;
}

struct Battle38A980Object2;

class Battle38A980Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[91];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[32];
    u8 unk2b0[132];
    Battle38A980Object2* unk334;
    u8 unk338[0x58];
    s32 unk390;
    u8 unk394[0xE];
    u8 unk3a2;
    u8 unk3a3;
    u8 unk3a4[0xBC];
    s32 unk460;
    u8 unk464[0x4];
    u8 unk468[12];
    float unk474;
    float unk478;
    float unk47c;
    float unk480;
    u8 unk484[0x8];
    float unk48c;
};

struct Battle38A980Object2
{
    u8 unk00[0x698];
    float unk698;
};

struct Battle270F90Object2;

void func_00270F90(Battle270F90Object2* self, void* object, s32 value);

u8 func_00270B40(void* object0, void* object1, void* object2, void* object3, void* object4, void* object5, s32 value6, s32 value7, s32 value8);

struct Battle2AEAA0Object;

u8 func_002AEAA0(BattleEffectBody* self, s32 value);

u8 func_002AE820(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

struct Battle270410Object;

void func_00270410(BattleEffectBody* self, s32 value);

s32 func_0038A980(void* object, void* object2)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle38A980Object* self = (Battle38A980Object*)object;
    func_00270F90((Battle270F90Object2*)self, object2, 1);

    void* world = D_1B6468->unk18->unk14;

    if (func_00270B40(self, world, g_update_list, g_light_list, g_display_manager, g_renderer, 1, 2, 0) == 0)
    {
        return 0;
    }

    vector = self->unk60;
    vector.y += 138.849f;
    self->unk60 = vector;

    if (func_002AEAA0((BattleEffectBody*)(Battle2AEAA0Object*)self, 3) == 0)
    {
        return 0;
    }

    void* value460 = (void*)self->unk460;

    if (func_002AE820(self, func_001F24C0((BattleIndexedData*)value460, 10), 0, 0, 1) == 0 || func_002AE820(self, func_001F24C0((BattleIndexedData*)value460, 9), 1, 1, 1) == 0 || func_002AE820(self, func_001F24C0((BattleIndexedData*)value460, 0xB), 2, 2, 1) == 0)
    {
        return 0;
    }

    self->unkeb = 1;
    self->func_slot20(0, 0.0f, 0, 0);
    func_00270410((BattleEffectBody*)(Battle270410Object*)self, self->unk3a3);

    if (self->unk3a2 != 0)
    {
        func_004CCBE0(self->unk90, self->unk2b0);
    }

    vector2 = self->unk60;
    func_00265660((BattleData_18_6c_78*)(Battle265660Object2*)(D_1B6468->get_unk18()->unk6c->unk78), &vector2, (Battle265660Object3*)self->unk468);
    self->unk474 = 6.0f * battle_random_fraction();
    self->unk47c = 5.0f + 5.0f * battle_random_fraction();
    self->unk478 = 5.0f + self->unk47c;

    if (!(self->unk334->unk698 < 180.0f))
    {
        self->unk480 = 600.0f;
    }
    else
    {
        self->unk480 = ee_max(3.3333333f * self->unk334->unk698, 300.0f);
    }

    func_003B5AC0((Battle3B5AC0Object2*)self->unk290, 2);
    self->unk48c += 0.10471976f * resident_random_fraction();
    self->unk390 = 0x300;
    return 1;
}

struct Battle38ACD0Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    u8 unk460[48];
    s32 unk490;
    s32 unk494;
};

extern u8 D_16C510[];
extern u8 D_16C534[];
extern u8 D_16C570[];
extern u8 D_16C5F0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038ACD0(Battle38ACD0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C510;
        self->unk2a8 = (s32)D_16C534;
        self->unk494 = (s32)D_16C570;

        if (self->unk460 != 0)
        {
            self->unk494 = (s32)D_16C5F0;
            s32 value490 = self->unk490;

            if (value490 >= 0)
            {
                BattleData_18_c0* target = D_1B6468->unk18->unkc0;

                if (target != 0)
                {
                    func_003BD9A0((u8*)((void*)*(s32*)&target->unk04), value490);
                }

                self->unk490 = -1;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70((Battle3B5F70Object*)self->unk290, 0);
            func_002AEB40((Battle2AEB40Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void func_0038ADC0(BattleEffect* self)
{
    void* value50 = (void*)self->model;

    if (value50 != 0)
    {
        self->unk230 = (s32)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E4100);
        self->unk28c = (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E4108);
        func_002AE3F0(self);
    }
}

struct Battle38AE30Object12;
struct Battle38AE30Object3;
class Battle38AE30Object4;
class Battle38AE30Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x3C];
    FieldVec4A unk40;
    u8 unk50[0x8];
    s32 unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[156];
    Battle38AE30Object4* unk28c;
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    void* unk338;
    u8 unk33c[0x8];
    Battle38AE30Object3* unk344;
    u8 unk348[0x10];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e;
    u8 unk36f[0x21];
    s32 unk390;
    float unk394;
    u8 unk398[0x5];
    u8 unk39d;
    u8 unk39e[0xC6];
    Battle38AE30Object12* unk464;
    float unk468;
    float unk46c;
    float unk470;
    float unk474;
    float unk478;
    float unk47c;
    float unk480;
    float unk484;
    float unk488;
    float unk48c;
    s32 unk490;
    u8 unk494[0x4];
    float unk498;
    u8 unk49c;
    u8 unk49d;
};

class Battle38AE30Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual float func_slot0C();
};

struct Battle38AE30Object12
{
    u8 unk00;
};

struct Battle38AE30Object3
{
    s32 unk00[1];
};

class Battle38AE30Object4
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

struct Battle38AE30Object9
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct Battle38AE30Object7
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    s32 unk1c;
    float unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    s32 unk34;
    u8 unk38[0x4];
    float unk3c;
    float unk40;
    s32 unk44;
    u8 unk48[0x8];
    Battle38AE30Object4* unk50;
    u8 unk54[0x1C];
};

void func_002AEE70(BattlePartSet* object, u8 value);

struct Battle38AE30Object7Init : Battle38AE30Object7
{
    Battle38AE30Object7Init()
    {
    }

    ~Battle38AE30Object7Init();
};

struct Battle38AE30Object7Made : Battle38AE30Object7Init
{
    Battle38AE30Object7Made()
    {
        unk44 = (s32)D_16BB00;
        unk2c = 0;
        unk2d = 0;
        unk2e = 0;
        unk34 = 0;
        unk3c = 1.0f;
        unk40 = 1.0f;
        unk30 = 0;
        unk44 = (s32)D_16BAE0;
    }
};

void func_0038AE30(Battle38AE30Object8* value)
{
    float scale;
    float scale2;
    float scale3;
    float scale4;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    FieldVec4A vector5;
    FieldVec4A vector6;
    FieldVec4A vector7;
    Battle38AE30Object9 data;
    FieldVec4A vector8;
    FieldVec4A vector9;
    FieldVec4A vector10;
    FieldVec4A vector11;
    FieldVec4A vector12;
    FieldVec4A vector13;

    if (!has_missing_bits(D_1B6468->unk68->unk02, value->unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)value);

        if (value->unk39d != 0)
        {
            ((Battle38AE30Object2*)value->unk290)->func_slot0C();
            value->unk464->unk00--;
            return;
        }

        u8 value36c = value->unk36c;
        float scale9 = value->unk368 + D_1B6688;

        switch (value36c)
        {
            case 0:
                scale9 += D_1B6688;
                float scale6 = 0.016666668f * scale9;
                float value474 = value->unk474;
                vector2 = value->unk2b0;
                vector = value->unk60;
                vector.x += vector2.x * value474;
                vector.y += 80.0f * scale6 * scale6;
                vector.z += vector2.z * value474;
                float value468 = value->unk468;

                if (!(vector.y < value468))
                {
                    vector.y = value468;
                    func_002AEE70((BattlePartSet*)value->unk1f0, 0);
                    func_002AEF70((BattlePartSet*)value->unk1f0, 30.0f);
                    value->unk36c = 1;
                    func_003BCBE0((Battle3BCBE0Object2*)D_1B6468->unk18->unkf0, (Battle3BCBE0Object3*)&vector, 1, 3.0f);
                    s32 result3 = func_003B5A00((Battle3B5A00Object*)value->unk290);

                    if (result3 >= 0)
                    {
                        s32 result4 = resident_sound_play_at(g_sound, 0x235, (ResidentSoundEmitter*)value->unk58, 0, 0, 0x7F, 0);
                        Battle38AE30Object3* target2 = value->unk344;

                        if (target2 != 0)
                        {
                            target2->unk00[result3] = result4;
                        }
                    }
                }

                value->unk60 = vector;
                break;
            case 1:
                Battle38AE30Object4* target8 = value->unk28c;

                if (target8->unk61 == 0)
                {
                    target8->func_slot60();
                }

                BattleData* battle = D_1B6468;
                vector3.x = target8->unk9c;
                vector3.y = target8->unkac;
                vector3.z = target8->unkbc;
                vector3.w = 1.0f;
                func_00265660(battle->unk18->unk6c->unk78, &vector3, (Battle265660Object3*)&scale);
                vector3.y = scale;
                value->unk60 = vector3;

                if (func_002AEF10((BattlePartSet*)value->unk1f0))
                {
                    if (value->unk36d == 0)
                    {
                        value->func_slot20(1, 0.0f, 1, 0);
                        func_002AED60((BattlePartSet*)value->unk1f0, 1);
                        value->unk36c = 2;
                    }
                    else
                    {
                        value->func_slot20(2, 6.0f, 1, 1);
                        value->unk36c = 5;
                    }
                }

                break;
            case 2:
                if (func_002AED30((BattlePartSet*)value->unk1f0) != 0)
                {
                    if ((battle_random() & 0xFF) <= 0xBF)
                    {
                        func_002AEF70((BattlePartSet*)value->unk1f0, 0.0f);
                    }
                    else
                    {
                        func_002AEF70((BattlePartSet*)value->unk1f0, 36.0f);
                    }

                    func_002AED00((BattlePartSet*)value->unk1f0);
                }

                if (!(scale9 < value->unk470))
                {
                    value->func_slot20(2, 6.0f, 1, 1);
                    func_002AED60((BattlePartSet*)value->unk1f0, 0);
                    value->unk36c = 3;
                    scale9 = 0.0f;

                    if ((battle_random() & 0xFF) <= 0xBF)
                    {
                        value->unk49c = 0;
                    }
                    else
                    {
                        value->unk49c = 1;
                        value->unk498 = 6.2831855f * battle_random_fraction();
                    }
                }

                break;
            case 3:
                BattleActor* target5 = value->unk334;

                if (func_00291010(target5) || func_00290FD0((const BattleObjectB84*)target5) || D_1B6468->unk68->unk01 >= 6)
                {
                    value->unk36c = 5;
                }
                else
                {
                    vector4 = value->unk60;
                    vector5 = value->unk334->position;
                    vector6 = value->unk2b0;
                    func_003AE190(&vector4, &vector5, (Battle3AE190Object*)&vector6, value->unk48c, 0.0f);
                    value->unk2b0 = vector6;

                    if (value->unk49c == 1)
                    {
                        clear_vector((LibVector4*)&vector7);
                        float result9 = func_003ADEB0((Battle3ADEB0Object*)&vector7, (Battle3ADEB0Object2*)&vector6, 0);
                        result9 += 0.7853982f * func_004CC690(value->unk498);
                        func_004CC2D0(result9, &data);
                        vector6.x = data.unk08;
                        vector6.z = data.unk0c;
                        func_004CF5E0(&vector6);
                        value->unk498 += 0.10471976f * D_1B6688;
                    }

                    clear_vector((LibVector4*)&vector8);
                    func_004CEE30(&vector8, &vector6, 0.0f);
                    func_004CE4C0(value->unk90, &vector8);
                    float result = ee_min(value->unk47c + 0.2f * D_1B6688, value->unk478);
                    value->unk47c = result;
                    vu0_move_along_xyz(&vector4, &vector4, &vector6, result);
                    func_00265660(D_1B6468->unk18->unk6c->unk78, &vector4, (Battle265660Object3*)&scale2);
                    vector4.y = scale2;
                    value->unk60 = vector4;

                    if (!(scale9 < 5.0f))
                    {
                        scale9 = 0.0f;
                        func_003BCBE0((Battle3BCBE0Object2*)D_1B6468->unk18->unkf0, (Battle3BCBE0Object3*)&vector4, 2, 3.0f);
                    }

                    value->unk488 += D_1B6688;
                    bool state2 = false;

                    if (!(value->unk488 < 300.0f))
                    {
                        state2 = 1;
                    }
                    else
                    {
                        vector5.y = vector4.y;

                        BattleActor* goal = value->unk334;
                        float radius = goal->unk520;

                        if (vector_distance(&vector4, &vector5) <= 150.0f + radius && func_003AD460(value, value->unk334) <= 0.34906584f)
                        {
                            state2 = 1;
                        }
                    }

                    if (state2)
                    {
                        value->unk36c = 4;
                        scale9 = 0.0f;
                        value->unk46c = vector4.y;
                        s32 result5 = func_003B5A00((Battle3B5A00Object*)value->unk290);

                        if (result5 >= 0)
                        {
                            s32 result6 = resident_sound_play_at(g_sound, 0x235, (ResidentSoundEmitter*)value->unk58, 0, 0, 0x7F, 0x1964);
                            Battle38AE30Object3* target3 = value->unk344;

                            if (target3 != 0)
                            {
                                target3->unk00[result5] = result6;
                            }
                        }

                        if (D_1B6468->unk68->unk01 < 6)
                        {
                            BattleData_18_c0* target = D_1B6468->unk18->unkc0;

                            if (target != 0)
                            {
                                Battle38AE30Object7* target7 = new (0) Battle38AE30Object7Made;

                                if (target7 != 0)
                                {
                                    target7->unk50 = value->unk28c;
                                    target7->unk00 = 128.0f;
                                    target7->unk04 = 100.0f;
                                    target7->unk08 = 80.0f;
                                    target7->unk0c = 96.0f;
                                    target7->unk10 = 128.0f;
                                    target7->unk14 = 100.0f;
                                    target7->unk18 = 80.0f;
                                    target7->unk1c = 0;
                                    target7->unk20 = 6.0f;
                                    target7->unk24 = 2.0f;
                                    target7->unk28 = 0x10;
                                    value->unk490 = func_003BE670((Battle3BE670Object*)target->unk00, (Battle3BE670Object2*)target7);
                                }
                            }
                        }
                    }
                }

                break;
            case 4:
                vu0_move_along_xyz(&vector9, &value->unk60, &value->unk2b0, 8.0f);
                float scale8 = 0.016666668f * scale9;
                vector9.y = value->unk46c - value->unk480 * scale8 + 490.0f * scale8 * scale8;
                func_00265660(D_1B6468->unk18->unk6c->unk78, &vector9, (Battle265660Object3*)&scale3);

                if (!(vector9.y < scale3))
                {
                    vector9.y = scale3;
                    func_003BCBE0((Battle3BCBE0Object2*)D_1B6468->unk18->unkf0, (Battle3BCBE0Object3*)&vector9, 1, 3.0f);
                    value->unk36c = 5;
                    s32 result7 = func_003B5A00((Battle3B5A00Object*)value->unk290);

                    if (result7 >= 0)
                    {
                        s32 result8 = resident_sound_play_at(g_sound, 0x235, (ResidentSoundEmitter*)value->unk58, 0, 0, 0x7F, 0);
                        Battle38AE30Object3* target4 = value->unk344;

                        if (target4 != 0)
                        {
                            target4->unk00[result7] = result8;
                        }
                    }

                    s32 value490 = value->unk490;

                    if (value490 >= 0)
                    {
                        BattleData_18_c0* target9 = D_1B6468->unk18->unkc0;

                        if (target9 != 0)
                        {
                            func_003BD9A0((u8*)target9->unk04, value490);
                        }

                        value->unk490 = -1;
                    }
                }
                else if (D_1B6468->unk68->unk01 <= 4 && value->unk36d == 0)
                {
                    BattleActor* target6 = value->unk334;

                    if (!func_00291010(target6) && !func_00290FD0((const BattleObjectB84*)target6) && func_003ACB20((Battle3ACB20Object2*)&vector9, target6, 20.0f))
                    {
                        vector10 = target6->position;
                        float height = target6->unk698;

                        if ((!(vector10.y < vector9.y) && vector10.y - height <= 20.0f + vector9.y) || (!(vector9.y <= vector10.y) && vector9.y - 20.0f <= vector10.y))
                        {
                            func_00298760(value->unk338, target6, &vector9, value->unk358, value->unk35c, &vector9, (s32)(value->unk394 * value->unk390), 0, 0);
                            value->unk36d++;

                            if (value->unk49d != 0)
                            {
                                value->unk36c = 0;
                                value->func_slot20(0, 0.0f, 0, 0);
                                func_002AEE70((BattlePartSet*)value->unk1f0, 1);
                                value->unk468 = scale3;
                                s32 value4902 = value->unk490;

                                if (value4902 >= 0)
                                {
                                    BattleData_18_c0* target10 = D_1B6468->unk18->unkc0;

                                    if (target10 != 0)
                                    {
                                        func_003BD9A0((u8*)target10->unk04, value4902);
                                    }

                                    value->unk490 = -1;
                                }
                            }
                        }
                    }
                }

                value->unk60 = vector9;
                break;
            case 5:
                clear_vector((LibVector4*)&vector11);
                func_004CEE30(&vector11, &value->unk2b0, 0.0f);
                func_004CE4C0(value->unk90, &vector11);
                scale9 = 0.0f;
                value->unk36c = 6;
            case 6:
                vu0_move_along_xyz(&vector12, &value->unk60, &value->unk2b0, value->unk478);
                s32 state = func_00265660(D_1B6468->unk18->unk6c->unk78, &vector12, (Battle265660Object3*)&scale4) & 0xFF;
                vector12.y = scale4;
                value->unk60 = vector12;

                if (state != 0)
                {
                    float scale10 = value->unk484 + D_1B6688;

                    if (value->unk36e == 0)
                    {
                        if (!(scale10 < 45.0f))
                        {
                            func_00270480((Battle270480Object4*)value, 2);
                            scale10 = 0.0f;
                            value->unk36e++;
                        }
                    }
                    else
                    {
                        const FieldVec4A* colour = &value->unk40;
                            vector13 = *colour;
                        float result2 = 1.0f - 0.022222223f * scale10;
                            result2 = ee_max(result2, 0.0f);
                        vector13.w = result2;
                        func_00270810((Battle270810Object6*)value, (const FieldVec4A*)&vector13);

                        if (result2 <= 0.0f)
                        {
                            ((Battle38AE30Object2*)value->unk290)->func_slot0C();
                            value->unk464->unk00--;
                        }
                    }

                    value->unk484 = scale10;
                }
                else
                {
                    ((Battle38AE30Object2*)value->unk290)->func_slot0C();
                    value->unk464->unk00--;
                }

                if (!(scale9 < 5.0f))
                {
                    scale9 = 0.0f;
                    func_003BCBE0((Battle3BCBE0Object2*)D_1B6468->unk18->unkf0, (Battle3BCBE0Object3*)&vector12, 2, 3.0f);
                }

                break;
        }

        value->unk368 = scale9;
    }
}

struct Battle38BBC0Object2;

class Battle38BBC0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[91];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[160];
    u8 unk290[32];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    Battle38BBC0Object2* unk334;
    u8 unk338[0x6A];
    u8 unk3a2;
    u8 unk3a3;
    u8 unk3a4[0xBC];
    s32 unk460;
    u8 unk464[0x4];
    u8 unk468[12];
    float unk474;
    float unk478;
    float unk47c;
    float unk480;
    u8 unk484[0x8];
    float unk48c;
    u8 unk490[0xD];
    s8 unk49d;
};

struct Battle38BBC0Object2
{
    u8 unk00[0x698];
    float unk698;
};

s32 func_0038BBC0(Battle38BBC0Object* value, s32 value2)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    s32 state;
    func_00270F90((Battle270F90Object2*)value, (void*)value2, 1);

    void* world = D_1B6468->unk18->unk14;

    if (func_00270B40(value, world, g_update_list, g_light_list, g_display_manager, g_renderer, 1, 2, 0) == 0)
    {
        return 0;
    }

    if (func_002AEAA0((BattleEffectBody*)(Battle2AEAA0Object*)value, 3) == 0)
    {
        return 0;
    }

    if ((battle_random() & 0xFF) <= 0xBF)
    {
        value->unk49d = 0;
        state = 6;
        vector = value->unk60;
        vector.y += 50.0f;
        value->unk60 = vector;
    }
    else
    {
        state = 5;
        value->unk49d = 1;
        vector2 = value->unk60;
        vector3 = value->unk2b0;
        vector2.x -= 10.765f * vector3.x;
        vector2.z -= 10.765f * vector3.z;
        value->unk60 = vector2;
    }

    void* value460 = (void*)value->unk460;

    if (func_002AE820(value, func_001F24C0((BattleIndexedData*)value460, state), 0, 0, 1) == 0 || func_002AE820(value, func_001F24C0((BattleIndexedData*)value460, 4), 1, 1, 1) == 0 || func_002AE820(value, func_001F24C0((BattleIndexedData*)value460, 7), 2, 2, 1) == 0)
    {
        return 0;
    }

    value->unkeb = 1;
    value->func_slot20(0, 0.0f, 0, 0);
    func_002AEE70((BattlePartSet*)value->unk1f0, 1);
    func_00270410((BattleEffectBody*)(Battle270410Object*)value, value->unk3a3);

    if (value->unk3a2 != 0)
    {
        func_004CCBE0(value->unk90, &value->unk2b0);
    }

    vector4 = value->unk60;
    func_00265660((BattleData_18_6c_78*)(Battle265660Object2*)(D_1B6468->get_unk18()->unk6c->unk78), &vector4, (Battle265660Object3*)value->unk468);
    value->unk474 = 6.0f * battle_random_fraction();
    value->unk47c = 5.0f + 5.0f * battle_random_fraction();
    value->unk478 = 5.0f + value->unk47c;

    if (!(value->unk334->unk698 < 100.0f))
    {
        value->unk480 = 320.0f;
    }
    else
    {
        value->unk480 = ee_max(3.2f * value->unk334->unk698, 160.0f);
    }

    func_003B5AC0((Battle3B5AC0Object2*)value->unk290, 2);
    value->unk48c += 0.10471976f * resident_random_fraction();
    return 1;
}

struct Battle38BFD0Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    u8 unk460[48];
    s32 unk490;
    s32 unk494;
};

extern u8 D_16C580[];
extern u8 D_16C5A4[];
extern u8 D_16C5E0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038BFD0(Battle38BFD0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C580;
        self->unk2a8 = (s32)D_16C5A4;
        self->unk494 = (s32)D_16C5E0;

        if (self->unk460 != 0)
        {
            self->unk494 = (s32)D_16C5F0;
            s32 value490 = self->unk490;

            if (value490 >= 0)
            {
                BattleData_18_c0* target = D_1B6468->unk18->unkc0;

                if (target != 0)
                {
                    func_003BD9A0((u8*)((void*)*(s32*)&target->unk04), value490);
                }

                self->unk490 = -1;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70((Battle3B5F70Object*)self->unk290, 0);
            func_002AEB40((Battle2AEB40Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle38C0C0Object
{
    u8 unk00[0x30];
    s32 unk30;
    s32 unk34;
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038C0C0(Battle38C0C0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk34 = (s32)D_16C5F0;
        s32 value30 = self->unk30;

        if (value30 >= 0)
        {
            BattleData_18_c0* target = D_1B6468->unk18->unkc0;

            if (target != 0)
            {
                func_003BD9A0((u8*)((void*)*(s32*)&target->unk04), value30);
            }

            self->unk30 = -1;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle38C150Object9;
class Battle38C150Object2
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
    u8 unk90[512];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xA];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    s32 unk460;
    Battle38C150Object9* unk464;
    u8 unk468[0x8];
    float unk470;
    u8 unk474[0x10];
    s32 unk484;
    s32 unk488;
    s32 unk48c;
    s32 unk490;
    s32 unk494;
};

class Battle38C150Object3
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

struct Battle38C150Object9
{
    u8 unk00;
};

struct Battle38C150Object2Layout
{
    s32 unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[512];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xA];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    s32 unk460;
    Battle38C150Object9* unk464;
    u8 unk468[0x8];
    float unk470;
    u8 unk474[0x10];
    s32 unk484;
    s32 unk488;
    s32 unk48c;
    s32 unk490;
    s32 unk494;
};

struct Battle38C150Object2LayoutInit : Battle38C150Object2Layout
{
    Battle38C150Object2LayoutInit()
    {
        (s32)func_003B3430(this);
    }

    ~Battle38C150Object2LayoutInit();
};

struct Battle38C150Object2LayoutMade : Battle38C150Object2LayoutInit
{
    Battle38C150Object2LayoutMade()
    {
        unk494 = (s32)D_16C5F0;
        unk484 = 0;
        unk488 = 0;
        unk490 = -1;
        unk48c = 0x3D8EFA35;
        unk00 = (s32)D_16C580;
        unk2a8 = (s32)D_16C5A4;
        unk494 = (s32)D_16C5E0;
        unk36c = 0;
        unk490 = -1;
    }
};

struct Battle38C150Object2LayoutMade2 : Battle38C150Object2LayoutInit
{
    Battle38C150Object2LayoutMade2()
    {
        unk494 = (s32)D_16C5F0;
        unk484 = 0;
        unk488 = 0;
        unk490 = -1;
        unk48c = 0x3D8EFA35;
        unk00 = (s32)D_16C510;
        unk2a8 = (s32)D_16C534;
        unk494 = (s32)D_16C570;
        unk36c = 0;
    }
};

/**
 * @brief Set the two values that a debris piece hands on.
 * @param target Piece to change.
 * @param first First value.
 * @param second Second value.
 */
static inline void set_piece_values(Battle38C150Object2* target, s32 first, s32 second)
{
    target->unk358 = first;
    target->unk35c = second;
}

void func_0038C150(BattleClass16C600* self)
{
    void* value4602;
    bool state2;
    bool state3;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;

    if (D_1B6468->unk68->unk01 <= 5)
    {
        vector = self->position;
        clear_vector((LibVector4*)&vector3);
        vector3.w = 1.0f;
        vector3.x = 1.0f - 2.0f * battle_random_unit();
        vector3.z = 1.0f - 2.0f * battle_random_fraction();
        func_004CF5E0(&vector3);
        clear_vector((LibVector4*)&vector2);
        func_004CEE30(&vector2, &vector3, 0.0f);
        float scale = 215.0f - 5.0f * self->unk36d;
        self->unk36d++;

        if (self->unk36d < self->unk46c || (u8)func_0010CF80() < 0xE0U)
        {
            Battle38C150Object2* target2 = (Battle38C150Object2*)new (0) Battle38C150Object2LayoutMade;

            if (target2 != 0)
            {
                target2->unk334 = (s32)self->unk334;
                target2->unk338 = (s32)self->unk338;
                ((Battle38C150Object3*)&target2->unk290)->func_slot2C();
                set_piece_values(target2, self->unk358, self->unk35c);
                target2->unk60 = vector;
                func_004CE4C0(target2->unk90, &vector2);
                target2->unk2b0 = vector3;
                target2->unk3a2 = 0;
                target2->unk470 = scale;
                value4602 = (void*)self->unk460;
                target2->unk460 = (s32)value4602;
                target2->unk464 = (Battle38C150Object9*)self->unk464;
                ((Battle38C150Object9*)self->unk464)->unk00++;
                s32 kind = (u8)func_0010CF80() < 0x80U ? 2 : 3;
                state3 = 1;

                if (target2->func_slot54(func_001F24C0((BattleIndexedData*)value4602, (s32)kind), 0, 0, 0) & 0xFF)
                {
                    s32 result2 = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, (void*)target2, (s32)1, (s32)2);

                    if (result2 >= 0)
                    {
                        state3 = 0;
                        target2->unk394 = self->unk394;
                        target2->unk290 = 2;
                        target2->unk294 = result2;
                    }
                }

                if (state3)
                {
                    target2->func_slot10();
                    func_00121FE0(0);
                }
            }
        }
        else
        {
            Battle38C150Object2* target = (Battle38C150Object2*)new (0) Battle38C150Object2LayoutMade2;

            if (target != 0)
            {
                target->unk334 = (s32)self->unk334;
                target->unk338 = (s32)self->unk338;
                ((Battle38C150Object3*)&target->unk290)->func_slot2C();
                set_piece_values(target, self->unk358, self->unk35c);
                target->unk60 = vector;
                func_004CE4C0(target->unk90, &vector2);
                state2 = 1;
                target->unk2b0 = vector3;
                target->unk3a2 = 0;
                target->unk470 = scale;
                void* value460 = (void*)self->unk460;
                target->unk460 = (s32)value460;
                target->unk464 = (Battle38C150Object9*)self->unk464;
                ((Battle38C150Object9*)self->unk464)->unk00++;

                if (target->func_slot54(func_001F24C0((BattleIndexedData*)value460, (s32)8), 0, 0, 0) & 0xFF)
                {
                    s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, (void*)target, (s32)1, (s32)2);

                    if (result >= 0)
                    {
                        state2 = 0;
                        target->unk394 = self->unk394;
                        target->unk290 = 2;
                        target->unk294 = result;
                    }
                }

                if (state2)
                {
                    target->func_slot10();
                    func_00121FE0(0);
                }
            }
        }
    }
}

struct Battle38C660ObjectBase
{
    u8 unk00[0x18];
};

class Battle38C660Object : public Battle38C660ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

void func_0038C150(BattleClass16C600* self);

void func_0038C660(BattleClass16C600* self)
{
    if (!has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)self);

        switch (self->unk36c)
        {
            case 0:
                if (!(func_002AEF40(&self->part_set) < 10.0f))
                {
                    self->unk36c++;
                    return;
                }

                break;
            case 1:
                float value470 = self->unk368 - g_frame_ticks;

                if (value470 <= 0.0f)
                {
                    value470 = self->unk470;
                    func_0038C150(self);
                }

                self->unk368 = value470;

                if (!(func_002AEF40(&self->part_set) < 50.0f))
                {
                    self->unk36c++;
                    return;
                }

                break;
            default:
                if (func_002AEF10(&self->part_set))
                {
                    ((Battle38C660Object*)&self->unk290)->func_slot0C();
                    ((Battle38C150Object9*)self->unk464)->unk00--;
                }

                break;
        }
    }
}

/** @brief Destroy the object. */
BattleClass16C600::~BattleClass16C600()
{
}

struct Battle38C850Object
{
    u8 unk00[0x1A8];
    float unk1a8;
    u8 unk1ac;
};

void func_0038C850(Battle38C850Object* self)
{
    if (self->unk1ac == 2)
    {
        self->unk1a8 = 200.0f;
    }
}

class Battle38C870Object2;
class Battle38C870Object3;
class Battle38C870Object7;
struct Battle38C870Object9;

struct Battle38C870Object10
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0xB];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    BattleActor* unk174;
    void* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x8];
    float unk1a8;
    u8 unk1ac;
    u8 unk1ad[0x23];
    s32 unk1d0;
    float unk1d4;
    u8 unk1d8[0x5];
    s8 unk1dd;
    u8 unk1de[0x42];
    FieldVec4A unk220;
    Battle38C870Object2* unk230;
    Battle38C870Object3* unk234;
    Battle38C870Object9* unk238;
    Battle38C870Object7* unk23c;
    s32 unk240;
    void* unk244;
};

class Battle38C870Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);
};

class Battle38C870Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    u8 unk04[0x228];
    float unk22c;
    u8 unk230[0x38];
    float unk268;
    u8 unk26c[0x10];
    float unk27c;
    float unk280;
    u8 unk284[0x7];
    u8 unk28b;
};

struct Battle38C870Object11
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    s8 unk0d;
    s8 unk0e;
    s8 unk0f;
    u8 unk10[0x1];
    s8 unk11;
    u8 unk12[0xE];
};

struct Battle38C870Object4
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

struct Battle38C870Object5
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

struct Battle38C870Object6
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

class Battle38C870Object7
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0xF1];
    s8 unk1dd;
    u8 unk1de[0x42];
    s32 unk220;
};

struct Battle38C870Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    float unk20;
    s32 unk24;
    s32 unk28;
    float unk2c;
    s32 unk30;
    s32 unk34;
    float unk38;
    float unk3c;
    s32 unk40;
    u8 unk44[0x8];
    s8 unk4c;
};

struct Battle38C870Object9
{
    u8 unk00[0x97C];
    s32 unk97c;
};

static inline float to_radians(const float& degrees)
{
    return 0.017453292f * degrees;
}

static inline float lowered(float height, float size)
{
    return height - 0.75f * size;
}

static inline float lowered_ref(const float& height, float size)
{
    return height - 0.75f * size;
}

static inline void lower(FieldVec4A& place, float size)
{
    place.y -= 0.75f * size;
}

static inline float part(const float& size)
{
    return 0.75f * size;
}

static inline float part2(const float& size, float ratio)
{
    return ratio * size;
}

void func_003AA9B0(u8* object0, s32 value1, u8 value2);

extern u8 D_3E4150[];

s32 func_00473040(void* object0, void* object1);

extern u8 D_3E4160[];
extern u8 D_3E4170[];

extern u8 D_170350[];
extern u8 D_170370[];

struct Battle3CA360Object2;

void func_003CA360(Battle3CA360Object2* self, float amount, float amount2);

extern u8 D_15FA70[];
struct Battle3CA3C0Object;
struct Battle3CA3C0Object3;

void func_003CA3C0(Battle3CA3C0Object3* self, Battle3CA3C0Object* object);

struct BattleClass16C660;

struct Battle38C870Object7Layout
{
    s32 unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0xF1];
    s8 unk1dd;
    u8 unk1de[0x42];
    s32 unk220;
};

struct Battle38C870Object7LayoutInit : Battle38C870Object7Layout
{
    Battle38C870Object7LayoutInit()
    {
        func_00271160(this);
    }

    ~Battle38C870Object7LayoutInit();
};

struct Battle38C870Object7LayoutMade : Battle38C870Object7LayoutInit
{
    Battle38C870Object7LayoutMade()
    {
        func_003B60D0((Battle3B60D0Object2*)&unkd0);
        unk00 = (s32)D_16F5E0;
        unke8 = (s32)D_16F600;
        unk00 = (s32)D_170350;
        unke8 = (s32)D_170370;
        unk220 = 0;
    }
};

struct Battle38C870Object8Init2 : Battle38C870Object8
{
    Battle38C870Object8Init2()
    {
    }

    ~Battle38C870Object8Init2();
};

struct Battle38C870Object8Made2 : Battle38C870Object8Init2
{
    Battle38C870Object8Made2()
    {
        unk00 = (s32)D_15BE40;
        unk00 = (s32)D_15BE50;
        unk04 = 0;
        unk08 = 0;
        unk00 = (s32)D_15FA70;
        unk24 = 0;
        unk30 = 0;
        unk40 = 0;
        unk4c = 0;
    }
};

void func_0038C870(Battle38C870Object10* value)
{
    void* state;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    FieldVec4A vector5;
    Battle38C870Object11 data;
    FieldVec4A vector6;
    FieldVec4A vector7;
    FieldVec4A vector8;
    FieldVec4A vector9;

    if (has_missing_bits(D_1B6468->unk68->unk02, value->unke4) || D_1B6468->unk68->unk01 >= 9)
    {
        return;
    }

    func_003B3710((Battle3B3710Object4*)value);

    if (value->unk1ac <= 3)
    {
        Battle38C870Object2* target2 = value->unk230;

        if (target2 != 0)
        {
            target2->func_slot20((s32)&value->unk60);
        }

        Battle38C870Object3* target3 = value->unk234;

        if (target3 != 0)
        {
            target3->func_slot20((s32)&value->unk60);
        }
    }

    u8 value1ac = value->unk1ac;
    float scale2 = value->unk1a8;

    switch (value1ac)
    {
        case 1:
            if (!(scale2 < 60.0f))
            {
                value->unk1dd = 1;
            }

            break;
        case 0:
            float result = 0.083333336f * scale2;
            result = ee_min_tied(result, 1.0f);
            vector.x = result;
            vector.y = result;
            vector.z = result;
            vector.w = result;
            func_00270810((Battle270810Object6*)value, (const FieldVec4A*)&vector);

            if (value->unk230 != 0)
            {
                u8 alpha = (u8)(90.0f * result);
                func_003AA9B0((u8*)value->unk230, alpha << 24, 0x81);
            }

            Battle38C870Object3* target12 = value->unk234;

            if (target12 != 0)
            {
                target12->unk22c = result;
            }

            if (!(result < 1.0f))
            {
                value->unk1ac = 2;
                scale2 = 0.0f;
                func_00270480((Battle270480Object4*)value, (u8)0);
            }

            break;
        case 2:
            void* state3 = &value->unk60;
            vu0_load_vf1(state3);
            vector2 = value->unkf0;

            if (scale2 <= 100.0f)
            {
                vector3 = value->unk174->position;
                vector3.y = lowered(vector3.y, value->unk174->unk698);
                float scale = to_radians(0.1f * scale2 * D_1B6688);
                func_003AE190(state3, &vector3, (Battle3AE190Object*)&vector2, scale, 1.5f * scale);
                clear_vector((LibVector4*)&vector4);
                func_004CEE30(&vector4, &vector2, 0.0f);
                func_004CE4C0(value->unk90, &vector4);
                value->unkf0 = vector2;
            }

            vu0_advance_vf1(&vector2, 35.0f, D_1B6688);
            vu0_store_grid_frame_vector(&vector5);
            data.unk0c = 1;
            data.unk0d = 1;
            data.unk0e = 1;
            data.unk0f = 1;
            data.unk11 = 4;
            data.unk00 = (s32)&vector5;
            data.unk04 = (s32)&value->unk220;
            data.unk08 = (s32)&state;

            void* finder = value->unkd0;

            switch (func_003B5210((Battle3B5210Object*)finder, (s32)&data))
            {
                case 0:
                    value->unk1ac = 3;
                    func_00298760(value->unk178, state, &value->unk220, value->unk198, value->unk19c, &vector5, (s32)(value->unk1d4 * value->unk1d0), 0, 0);
                    break;
                case 1:
                case 2:
                    value->unk1ac = 3;

                    if (func_0028FDF0(value->unk174, value->unk178) == 0)
                    {
                        BattleTrophies* valuef0 = (BattleTrophies*)D_1B6468->unk68->unkf0;

                        if (valuef0 != 0)
                        {
                            func_00233AD0(valuef0, &vector5);
                        }
                    }

                    break;
                case 3:
                    vector5.y = 10000.0f;
                    Battle38C870Object3* target6 = value->unk234;

                    if (target6 != 0)
                    {
                        target6->unk22c = 0.0f;
                    }

                    value->unk1ac = 1;
                    scale2 = 0.0f;

                    if (func_0028FDF0(value->unk174, value->unk178) == 0)
                    {
                        BattleTrophies* valuef02 = (BattleTrophies*)D_1B6468->unk68->unkf0;

                        if (valuef02 != 0)
                        {
                            func_00233AD0(valuef02, &vector5);
                        }
                    }

                    break;
            }

            value->unk60 = vector5;
            break;
        case 3:
            func_00270480((Battle270480Object4*)value, (u8)2);
            clear_vector((LibVector4*)&vector6);
            func_00270810((Battle270810Object6*)value, (const FieldVec4A*)&vector6);
            Battle38C870Object4* target7 = (Battle38C870Object4*)func_00473040(value->unk50, D_3E4150);

            if (target7 != 0)
            {
                target7->unk3ec = 0;
            }

            Battle38C870Object5* target8 = (Battle38C870Object5*)func_00473040(value->unk50, D_3E4160);

            if (target8 != 0)
            {
                target8->unk3ec = 0;
            }

            Battle38C870Object6* target9 = (Battle38C870Object6*)func_00473040(value->unk50, D_3E4170);

            if (target9 != 0)
            {
                target9->unk3ec = 0;
            }

            Battle38C870Object7* target10 = (Battle38C870Object7*)new (0) Battle38C870Object7LayoutMade;

            Battle38C870Object7* target14 = target10;

            if (target14 != 0)
            {
                clear_vector((LibVector4*)&vector7);
                vector7.w = 1.0f;
                target14->unk60 = vector7;
                bool state2 = 1;

                if (target14->func_slot50(value->unk240, 0, 0) & 0xFF)
                {
                    s32 result3 = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target14, 1, 2);

                    if (result3 >= 0)
                    {
                        target14->unkd0 = 2;
                        target14->unkd4 = result3;
                        func_003CA360((Battle3CA360Object2*)target14, 4.0f, 2.0f);
                        Battle38C870Object8* target11 = new (0) Battle38C870Object8Made2;

                        if (target11 != 0)
                        {
                            target11->unk10 = value->unk220;
                            target11->unk20 = 8.0f;
                            target11->unk2c = 1.0f;
                            target11->unk28 = 1;
                            target11->unk34 = 1;
                            target11->unk38 = 30.0f;
                            target11->unk3c = 25.0f;
                            func_003CA3C0((Battle3CA3C0Object3*)target14, (Battle3CA3C0Object*)target11);
                            state2 = 0;
                        }
                    }
                }

                if (state2)
                {
                    target14->func_slot10();
                    target14 = 0;
                    func_00121FE0(0);
                }
            }

            value->unk23c = target14;
            func_003B3AB0((BattleClass16C660*)value, value->unk244, 1);
            Battle38C870Object3* target5 = value->unk234;

            if (target5 != 0)
            {
                target5->unk268 = 250.0f;

                switch (target5->unk28b)
                {
                    case 0:
                    case 1:
                        target5->unk280 = target5->unk268 / target5->unk27c;
                        break;
                    case 2:
                        float value268 = target5->unk268;
                        float value27c = target5->unk27c;
                        target5->unk280 = value268 * value268 / (value27c * value27c);
                        break;
                }

                Battle38C870Object9* target15 = value->unk238;

                if (target15 != 0)
                {
                    target15->unk97c = 0x3F99999A;
                }
            }

            Battle38C870Object2* target4 = value->unk230;

            if (target4 != 0)
            {
                func_003AA9B0((u8*)target4, 0x800040C0, 0xF1);
            }

            scale2 = 0.0f;
            value->unk1ac = 4;
            break;
        case 4:
            func_004CCBE0(value->unk90, &vector8);
            vu0_load_vf1_advanced(&vector8, &value->unk60, 35.0f, D_1B6688, 0.05f);
            vu0_store_grid_frame_vector(&vector9);
            value->unk60 = vector9;
            Battle38C870Object7* target = value->unk23c;

            if (target != 0 && !(scale2 <= 30.0f))
            {
                target->unk1dd = 1;
                value->unk23c = 0;
            }

            float result2 = 1.0f - 0.012f * scale2;
            result2 = ee_max_tied(result2, 0.0f);

            if (value->unk230 != 0)
            {
                u8 alpha = (u8)(90.0f * result2);
                func_003AA9B0((u8*)value->unk230, alpha << 24, 0x81);
            }

            Battle38C870Object3* target13 = value->unk234;

            if (target13 != 0)
            {
                target13->unk22c = result2;
            }

            if (!(scale2 < 100.0f))
            {
                value->unk1ac++;
                value->unk1dd = 1;
            }

            break;
        default:
            value->unk1dd = 1;
            break;
    }

    scale2 += D_1B6688;
    value->unk1a8 = scale2;
}

class Battle38D1B0Object2;

class Battle38D1B0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x110];
    s32 unk938;
    u8 unk93c[0x14];
    float unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
};

struct Battle38D1B0Object4
{
    u8 unk00[0x60];
    u8 unk60[464];
    Battle38D1B0Object* unk230;
    Battle38D1B0Object2* unk234;
};

class Battle38D1B0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x21C];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
};

class Battle38D1B0Object3
{
public:
    u8 unk00[0x10];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(void* value0, s32 value1);
};

s32 func_0038D1B0(Battle38D1B0Object4* self, void* object, s32 value, s32 value2)
{
    bool state;
    float scale;
    float scale2;
    float scale3;

    if (!(func_003B3C00((Battle3B3C00Object2*)self, object, value, value2) & 0xFF))
    {
        return 0;
    }

    func_00270480((Battle270480Object4*)self, 2);
    FieldVec4A vector;
    clear_vector((LibVector4*)&vector);
    func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&vector);
    Battle38D1B0Object* target2 = (Battle38D1B0Object*)operator new(0x960, 0);

    if (target2 != 0)
    {
        target2 = (Battle38D1B0Object*)func_003AAC80((Battle3AAC80Object2*)target2);
    }

    if (target2 != 0)
    {
        target2->func_slot20(self->unk60);
        target2->unk950 = 140.0f;
        target2->unk954 = 0x40A0;
        target2->unk958 = 0;
        target2->unk938 = 1;
        target2->unk95c = 0xC;
        state = 0;

        if (target2->func_slot108() != 0)
        {
            s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target2, 0, 2);

            if (result >= 0)
            {
                state = 1;
                target2->unk820 = 2;
                target2->unk824 = result;
                self->unk230 = target2;
            }
        }

        if (!state)
        {
            target2->func_slot10();
            FlushCache(0);
        }
    }

    Battle38D1B0Object2* target = (Battle38D1B0Object2*)new (0) LibLight;

    if (target != 0)
    {
        self->unk234 = target;
        target->func_slot20(self->unk60);
        target->unk294 = 5;
        target->unk28b = 2;

        switch (target->unk28b)
        {
            case 0:
            case 1:
                scale = target->unk268 / target->unk27c;
                target->unk280 = scale;
                break;
            case 2:
                float value27c = target->unk27c;
                float value268 = target->unk268;
                scale = value268 * value268 / (value27c * value27c);
                target->unk280 = scale;
                break;
        }

        target->unk220 = 0x3F4CCCCD;
        target->unk224 = 0x3ECCCCCD;
        target->unk228 = 0;
        target->unk22c = 0;
        target->unk268 = 200.0f;

        switch (target->unk28b)
        {
            case 0:
            case 1:
                scale2 = target->unk268 / target->unk27c;
                target->unk280 = scale2;
                break;
            case 2:
                float value27c2 = target->unk27c;
                float value2682 = target->unk268;
                scale2 = value2682 * value2682 / (value27c2 * value27c2);
                target->unk280 = scale2;
                break;
        }

        target->unk298 = 3;
        target->unk289 = 1;
        target->unk288 = 1;
        target->unk28e = 1;
        target->unk28d = 1;
        target->unk27c = 500.0f;

        switch (target->unk28b)
        {
            case 0:
            case 1:
                scale3 = target->unk268 / target->unk27c;
                target->unk280 = scale3;
                break;
            case 2:
                float value27c3 = target->unk27c;
                float value2683 = target->unk268;
                scale3 = value2683 * value2683 / (value27c3 * value27c3);
                target->unk280 = scale3;
                break;
        }

        ((Battle38D1B0Object3*)g_light_list)->func_slot24(target, -1);
    }

    return 1;
}

struct Battle38D570ObjectBase
{
    u8 unk00[0x18];
};

class Battle38D570Object : public Battle38D570ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle38D570Object2
{
    u8 unk00[0x820];
    u8 unk820[308];
    s32 unk954;
};

struct Battle38D570Object3Base
{
    u8 unk00[0x18];
};

class Battle38D570Object3 : public Battle38D570Object3Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle38D570Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

BattleClass16C660::~BattleClass16C660()
{
    s32 value230 = (s32)unk230;

    if (value230 != 0)
    {
        ((Battle38D570Object*)(value230 + 0x820))->func_slot0C();
        unk230 = 0;
    }

    Battle38D570Object2* target2 = (Battle38D570Object2*)unk238;

    if (target2 != 0)
    {
        target2->unk954 = 0;
        ((Battle38D570Object3*)((Battle38D570Object2*)unk238)->unk820)->func_slot0C();
        unk238 = 0;
    }

    Battle38D570Object4* target = (Battle38D570Object4*)unk234;

    if (target != 0)
    {
        target->func_slot10();
        unk234 = 0;
    }
}

struct Battle38D680Object2Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle38D680Object2
{
    s16 unk00;
    u8 unk02[0x12];
    s8 unk14;
    s8 unk15;
    u8 unk16[0x32];
    s32 unk48;
    u8 unk4c[0x8];
    BattleActor* unk54;
    void* unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle38D680Object2Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    BattleScriptEffect unke0[4];
};

class Battle38D680Object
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

struct Battle38D680Object7
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

struct BattleClass15EF20;

void func_0038D680(Battle38D680Object2* self)
{
    s32 result = func_001F24C0((BattleIndexedData*)self->unkd8, (s32)1);
    s32 size = func_001F24C0((BattleIndexedData*)self->unkd8, (s32)2) - result;
    Battle38D680Object* actor = (Battle38D680Object*)self->unk54->unk264;

    if (actor->unk61 == 0)
    {
        actor->func_slot60();
    }

    FieldVec4A vector;
    vector.x = actor->unk9c;
    vector.y = actor->unkac;
    vector.z = actor->unkbc;
    vector.w = 1.0f;
    u8 made_count = 0;
    s32 level = self->unk54->func_slot68(1);

    if (level < 0)
    {
        level = -level;
    }

    s32 count;

    switch (level)
    {
        case 0:
            count = 0;
            break;
        case 2:
        case 1:
            count = 1;
            break;
        case 5:
        case 4:
        case 3:
            count = 2;
            break;
        case 8:
        case 7:
        case 6:
            count = 3;
            break;
        default:
            count = 4;
            break;
    }

    self->unk15 = count;
    void* value58 = self->unk58;

    for (s32 i = 0; i < count; i++)
    {
        BattleClass16C660* target2 = new (0) BattleClass16C660;

        if (target2 != 0)
        {
            target2->unk334 = value58;
            target2->unk338 = self->unk54;
            static_cast<BattleEffectOwner&>(*target2).owner_slot2C();
            target2->unk358 = 0;
            target2->unk35c = 1;

            if (count == 1 || i == 3)
            {
                target2->rotation = ((Battle38D680Object7*)self->unk54->sound_emitter)->unk30;
            }
            else
            {
                FieldVec4A vector2;
                clear_vector((LibVector4*)&vector2);
                FieldVec4A vector3;
                func_004CCBE0(&((Battle38D680Object7*)self->unk54->sound_emitter)->unk30, &vector3);

                if (i <= 1)
                {
                    float angle = func_003ADEB0((Battle3ADEB0Object*)&vector2, (Battle3ADEB0Object2*)&vector3, (u8)0);

                    if (i == 0)
                    {
                        angle += 0.43633232f;
                    }
                    else
                    {
                        angle -= 0.43633232f;
                    }

                    FieldVec4A vector4;
                    func_004CC2D0(angle, &vector4);
                    vector3.x = vector4.z;
                    vector3.z = vector4.w;
                }
                else
                {
                    vector3.y -= func_004CC690(0.43633232f);
                }

                func_004CF5E0(&vector3);
                func_004CEE30(&vector2, &vector3, 0.0f);
                func_004CE4C0(&target2->rotation, &vector2);
            }

            FieldVec4A vector5 = vector;
            FieldVec4A vector6;
            func_004CCBE0(((u8*)&self->unk54->rotation), &vector6);
            vector5.x += 20.0f * vector6.x;
            vector5.z += 20.0f * vector6.z;
            target2->position = vector5;
            s32 result2 = func_003AD0A0(result, size);
            bool state4 = 1;

            if (target2->func_slot30((void*)func_001F24C0((BattleIndexedData*)self->unkd8, (s32)0), result2, 1) & 0xFF)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    target2->unk394 = from_sixteenths(self->unk54->func_slotC8());
                }

                s32 result3 = func_001F24C0((BattleIndexedData*)self->unkd8, (s32)4);
                target2->unk240 = func_001F24C0((BattleIndexedData*)self->unkd8, (s32)2);
                target2->unk244 = result3;
                s32 result4 = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, (void*)target2, (s32)1, (s32)2);

                if (result4 >= 0)
                {
                    self->unke0[i].slot = result4;
                    self->unke0[i].pool = 2;
                    state4 = 0;
                    made_count++;
                }
            }

            if (state4)
            {
                target2->destroy();
                target2 = 0;
                func_00121FE0(0);
            }
        }

        self->unke0[i].object = (BattleEffect*)target2;
    }

    if (!(made_count & 0xFF))
    {
        self->unk14 = 3;
    }

    self->unk48 = (s32)func_003ACF40(self->unk54, (void*)func_001F24C0((BattleIndexedData*)self->unkd8, (s32)3));
}

struct Battle38DB70Object8Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle38DB70Object8
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16[0x2];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    BattleActor* unk54;
    u8 unk58[0x7E];
    union
    {
        u8 unkd6;
        Battle38DB70Object8Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x9];
    BattleScriptEffect unke0[1];
};

struct Battle38DB70Object5
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    u8 unk38[0x8];
};
class Battle38DB70Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108(void* value0, void* value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0xE0];
    FieldVec4A unk910;
    u8 unk920[0x50];
    Battle38DB70Object5 unk970;
    Battle38DB70Object5 unk9b0;
};

class Battle38DB70Object4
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

struct Battle38DB70Object7
{
    u8 unk00[0x1DD];
    u8 unk1dd;
};

void func_0038D680(Battle38D680Object2* self);

static inline void set_shape(Battle38DB70Object5* shape, const FieldVec4A& size, const FieldVec4A& half_size)
{
    shape->unk00 = size;
    vu0_scale_xyz(&shape->unk10, &half_size, 0.5f);
    shape->unk30 = -500.0f;
    shape->unk34 = -300.0f;
    shape->unk34 *= 0.5f;
}

void func_0038DB70(Battle38DB70Object8* value)
{
    bool state3;
    s32 value15;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    BattleData_68* target3 = D_1B6468->unk68;

    if (target3->unk02 == 0)
    {
        switch (value->unk14)
        {
            case 0:
                value->unk14 = 1;
                func_00386250((Battle386250Object6*)value, 0, 1.0f);
                func_0038D680((Battle38D680Object2*)value);
                break;
            case 1:
                if (target3->unk01 >= 6)
                {
                    value->unk14 = 2;
                }
                else if (!(value->unk18 < 12.0f))
                {
                    void* made = (void*)func_00100AC0(0xAC0, 0);

                    if (made != 0)
                    {
                        made = func_003977D0((Battle3977D0Object*)made);
                    }

                    Battle38DB70Object3* target = (Battle38DB70Object3*)made;

                    if (target != 0)
                    {
                        func_0039B040((Battle39B040Object2*)target, 0x12, -1);
                        func_004CCBE0((void*)((s32)value->unk54->sound_emitter + 0x30), &vector);
                        target->unk910 = vector;
                        Battle38DB70Object4* target4 = (Battle38DB70Object4*)value->unk54->unk264;

                        if (target4->unk61 == 0)
                        {
                            target4->func_slot60();
                        }

                        vector2.x = target4->unk9c;
                        vector2.y = target4->unkac;
                        vector2.z = target4->unkbc;
                        vector2.w = 1.0f;
                        vector2.x += 20.0f * vector.x;
                        vector2.z += 20.0f * vector.z;
                        target->func_slot20(&vector2);
                        func_003AE210((Battle3AE210Object*)target, 0x804060FF, 0x804060FF, 80.0f, 40.0f, 0.0f);
                        target->unk828 = 0;
                        target->unk82c = 0;
                        clear_vector((LibVector4*)&vector3);
                        vector3.x = vector3.y = 500.0f;
                        clear_vector((LibVector4*)&vector4);
                        vector4.x = vector4.y = 200.0f;
                        Battle38DB70Object5* shape = &target->unk970;
                        set_shape(shape, vector3, vector4);
                        Battle38DB70Object5* shape2 = &target->unk9b0;
                        set_shape(shape2, vector3, vector4);
                        bool state = 0;

                        if (target->func_slot108(shape2, shape) != 0)
                        {
                            s32 result = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target, 0, 2);

                            if (result >= 0)
                            {
                                state = 1;
                                target->unk820 = 2;
                                target->unk824 = result;
                            }
                        }

                        if (!state)
                        {
                            target->func_slot10();
                            func_00121FE0(0);
                        }
                    }

                    value->unk14 = 2;
                }

                break;
            case 2:
                value15 = value->unk15;
                state3 = 1;
                s32 state2 = 0;

                while (state2 < value15)
                {
                    Battle38DB70Object7* target5 = (Battle38DB70Object7*)value->unke0[state2].object;

                    if (target5 != 0)
                    {
                        if (target5->unk1dd == 0)
                        {
                            state3 = 0;
                        }
                        else
                        {
                            s32 value4 = value->unke0[state2].slot;
                            func_002440D0((Battle2440D0Object3*)(D_1B6468->unk18->unkb4), value->unke0[state2].pool, value4);
                            value->unke0[state2].object = 0;
                        }
                    }

                    state2++;
                }

                if (state3)
                {
                    value->unk14 = 3;
                }

                break;
            case 3:
                if (value->unkd6_bits.bit1 != 0)
                {
                    value->unkd6_bits.bit4 = 1;
                    value->unk50 = 0;
                    value->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                value->unk14 = 3;
                break;
        }

        if (value->unkd6_bits.bit1 == 0)
        {
            float scale = value->unk18 + D_1B6688;
            value->unk18 = scale;

            if (!(scale < 60.0f))
            {
                value->unkd6_bits.bit1 = 1;
            }
        }
    }
}

struct Battle38DFF0Object
{
    u8 unk00[0x60];
    u8 unk60[724];
    void* unk334;
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x4];
    float unk364;
    u8 unk368[0x4];
    u8 unk36c;
    u8 unk36d[0x23];
    s32 unk390;
    float unk394;
    u8 unk398[0x10C];
    s32 unk4a4;
};

void func_0038DFF0(Battle38DFF0Object* self)
{
    if (self->unk364 == 0.0f)
    {
        if (self->unk36c < 2)
        {
            func_00298760(self->unk338, self->unk334, self->unk60, self->unk358, self->unk35c, 0, self->unk394 * self->unk390, 0, 0);
        }

        self->unk36c = 3;
        s32 value4a4 = self->unk4a4;

        if (value4a4 != 0)
        {
            func_003B5E00((void*)(value4a4 + 0xD0));
        }
    }

    self->unk364 += g_frame_ticks;
}

class Battle38E0A0Object2;
class Battle38E0A0Object13;
struct Battle38E0A0Object6;
class Battle38E0A0Object3;
class Battle38E0A0Object4;
class Battle38E0A0Object12;
struct Battle38E0A0Object5;
struct Battle38E0A0Object7
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[512];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x8F];
    Battle38E0A0Object6* unk334;
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e[0x22];
    s32 unk390;
    float unk394;
    u8 unk398[0x5];
    s8 unk39d;
    u8 unk39e[0xC2];
    FieldVec4A unk460;
    FieldVec4A unk470;
    FieldVec4A unk480;
    Battle38E0A0Object5* unk490;
    Battle38E0A0Object12* unk494;
    Battle38E0A0Object3* unk498;
    Battle38E0A0Object4* unk49c;
    u8 unk4a0[0x4];
    Battle38E0A0Object2* unk4a4;
    s32 unk4a8;
    float unk4ac;
    u8 unk4b0;
};

class Battle38E0A0Object2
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x54];
    Battle38E0A0Object13* unk58;
    u8 unk5c[0x14];
    FieldVec4A unk70;
    u8 unk80[0x50];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x88];
    Battle38E0A0Object6* unk174;
};

class Battle38E0A0Object13
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A* position);
};

struct Battle38E0A0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    /** @brief Get unk698. */
    float get_unk698() const
    {
        return unk698;
    }

    /** @brief Get unk520. */
    float get_unk520() const
    {
        return unk520;
    }
};

class Battle38E0A0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A* position);
};

class Battle38E0A0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A* position);

    u8 unk04[0x228];
    float unk22c;
};

class Battle38E0A0Object12
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A* position, float time, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent);
};

struct Battle38E0A0Object5
{
    u8 unk00[0x1FA];
    s8 unk1fa;
    s8 unk1fb;
};

struct BattleResetFields69020;

void func_00262460(BattleResetFields69020* self);

void func_004AF060(void* object0);

float func_004CDA40(void* object0, void* object1);

struct Battle38E0A0Object2Layout
{
    s32 unk00;
    u8 unk04[0x54];
    Battle38E0A0Object13* unk58;
    u8 unk5c[0x14];
    FieldVec4A unk70;
    u8 unk80[0x50];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x88];
    Battle38E0A0Object6* unk174;
    u8 unk178[0xA8];
};

struct Battle38E0A0Object2LayoutInit : Battle38E0A0Object2Layout
{
    Battle38E0A0Object2LayoutInit()
    {
        func_00271160(this);
    }

    ~Battle38E0A0Object2LayoutInit();
};

struct Battle38E0A0Object2LayoutMade : Battle38E0A0Object2LayoutInit
{
    Battle38E0A0Object2LayoutMade()
    {
        func_003B60D0((Battle3B60D0Object2*)unkd0);
        unk00 = (s32)D_16F5E0;
        unke8 = (s32)D_16F600;
    }
};

/**
 * @brief Wrap an angle that passed a full turn.
 * @param angle Angle in radians.
 * @return Wrapped angle.
 */
static inline float wrap_turn(float angle)
{
    if (!(angle < 6.2831855f))
    {
        angle -= 6.2831855f;
    }

    return angle;
}

/**
 * @brief Set the next middle point from the curve.
 * @param self Object.
 * @param t Place along the curve from 0 to 1.
 * @return New middle point.
 */
static inline FieldVec4A update_middle(Battle38E0A0Object7* self, float t)
{
    FieldVec4A point = ((LibVectorCurveTrack*)self->unk494)->sample_once(t);
    return self->unk460 = point;
}

/**
 * @brief Move an effect to one of its points.
 * @param effect Effect.
 * @param index Point index.
 */
static inline void place_at_part(Battle38E0A0Object2* effect, s32 index)
{
    FieldVec4A position;
    func_003B5900((Battle3B5900Object2*)effect->unkd0, (Battle3B5900Object3*)&position, index);
    effect->unk70 = position;
}

void func_0038E0A0(Battle38E0A0Object7* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) || D_1B6468->unk68->unk01 >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);

    if (self->unk4a4 != 0)
    {
        self->unk4a4->unk58->func_slot20(&self->unk334->unk60);
    }

    if (self->unk498 != 0)
    {
        self->unk498->func_slot20(&self->unk60);
    }

    if (self->unk49c != 0)
    {
        self->unk49c->func_slot20(&self->unk60);
    }

    if (self->unk4b0 != 0)
    {
        FieldVec4A color = self->unk40;
        float opacity = color.x;
        opacity += 0.05f;
        opacity = ee_min_tied(opacity, 1.0f);
        color.x = opacity;
        color.y = opacity;
        color.z = opacity;
        color.w = opacity;
        func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&color);

        if (self->unk498 != 0)
        {
            u8 alpha = (u8)(64.0f * opacity);
            func_003AA9B0((u8*)self->unk498, alpha << 24, 0x81);
        }

        if (self->unk49c != 0)
        {
            self->unk49c->unk22c = opacity;
        }

        if (opacity == 1.0f)
        {
            func_00270480((Battle270480Object4*)self, (u8)0);
            self->unk4b0 = 0;
        }
    }

    float time = self->unk368;

    switch (self->unk36c)
    {
        case 0:
        {
            float angle = func_003ADEB0((Battle3ADEB0Object*)&self->unk334->unk60, (Battle3ADEB0Object2*)&self->unk60, 0);
            angle += 1.5707964f;
            FieldVec4A turn;
            func_004CC2D0((float)(wrap_turn(angle)), (void*)&turn);
            float reach = 50.0f + self->unk334->get_unk520();
            FieldVec4A offset;
            offset.x = reach * turn.z;
            offset.y = -0.5f * self->unk334->get_unk698();
            offset.z = reach * turn.w;
            offset.w = 1.0f;
            self->unk470 = offset;
            self->unk36c = 1;
        }
        case 1:
        {
            vu0_load_sum_vf1(&self->unk334->unk60, &self->unk470);
            FieldVec4A middle;

            if (time != 0.0f)
            {
                middle = self->unk460;
            }
            else
            {
                vu0_load_vf2_and_scale(&self->unk60, 0.5f);
                vu0_store_scaled_sum_vf2(&middle);
            }

            FieldVec4A end;
            vu0_store_grid_frame_vector(&end);
            func_00262460((BattleResetFields69020*)self->unk494);
            FieldVec4A tangent;
            clear_vector((LibVector4*)&tangent);
            self->unk494->func_slot20(&self->unk60, 0.0f, &tangent, &tangent);
            self->unk494->func_slot20(&middle, 0.5f, &tangent, &tangent);
            self->unk494->func_slot20(&end, 1.0f, &tangent, &tangent);
            func_004AF060(self->unk494);
            float step = 1.0f / (60.0f - time);
            FieldVec4A place = ((LibVectorCurveTrack*)self->unk494)->sample_once(step);
            self->unk60 = place;
            update_middle(self, 0.5f + 0.5f * step);
            FieldVec4A ahead = ((LibVectorCurveTrack*)self->unk494)->sample_once(0.01f + step);
            func_004CEE30(&place, &ahead, 0.0f);
            func_004CE4C0(self->unk90, &place);

            if (!(time < 40.0f))
            {
                void* matrix = self->unk90;
                FieldVec4A rotation;
                func_004CDA40(&rotation, matrix);
                rotation.z = 0.5235988f;
                func_004CE4C0(matrix, &rotation);

                if (!(time + D_1B6688 < 60.0f))
                {
                    self->unk36c = 2;
                    time = 0.0f;
                    self->unk480 = end;
                    FieldVec4A center = self->unk334->unk60;
                    FieldVec4A position = self->unk60;
                    self->unk4ac = func_003ADEB0((Battle3ADEB0Object*)&center, (Battle3ADEB0Object2*)&position, 0);
                    Battle38E0A0Object2* effect = (Battle38E0A0Object2*)new (0) Battle38E0A0Object2LayoutMade;

                    if (effect != 0)
                    {
                        effect->unk174 = self->unk334;

                        if (effect->func_slot50(self->unk4a8, 0, 0) != 0)
                        {
                            effect->unk58->func_slot20(&self->unk334->unk60);
                            place_at_part(effect, 2);
                            self->unk4a4 = effect;
                        }
                        else if (effect != 0)
                        {
                            effect->func_slot10();
                        }
                    }

                    if (self->unk490 != 0)
                    {
                        self->unk490->unk1fb = 1;
                    }

                    func_00298760(self->unk338, self->unk334, &self->unk60, self->unk358, self->unk35c, 0, (s32)(self->unk394 * self->unk390), 0, 0);
                }
            }

            break;
        }
        case 2:
        {
            if (!(time < 120.0f))
            {
                time = 120.0f;
            }

            FieldVec4A place = self->unk480;
            self->unk60 = place;
            float angle = self->unk4ac;
            angle += 0.10471976f * D_1B6688;
            angle = wrap_turn(angle);
            FieldVec4A turn;
            func_004CC2D0((float)angle, (void*)&turn);
            self->unk4ac = angle;
            float reach = 50.0f + self->unk334->get_unk520();
            FieldVec4A point = self->unk334->unk60;
            point.x += reach * turn.z;
            point.y -= (0.5f + 0.0055555557f * time) * self->unk334->get_unk698();
            point.z += reach * turn.w;
            self->unk480 = point;
            func_004CEE30(&place, &point, 0.0f);

            if (!(time < 120.0f))
            {
                self->unk36c = 3;

                if (self->unk4a4 != 0)
                {
                    func_003B5E00(self->unk4a4->unkd0);
                }
            }
            else
            {
                place.z = 0.5235988f;
            }

            func_004CE4C0(self->unk90, &place);
            break;
        }
        case 3:
        {
            self->unk36c = 4;
            time = 0.0f;
            vu0_subtract_xyz(&self->unk480, &self->unk60, &self->unk334->unk60);
            FieldVec4A direction;
            func_004CCBE0(self->unk90, &direction);
            vu0_load_direction_scale_height(&direction, 2000.0f, 400.0f + 600.0f * battle_random_fraction());
            vu0_store_moved_back_xz_lowered_vf5(&self->unk470);

            if (self->unk490 != 0)
            {
                self->unk490->unk1fa = 1;
            }
        }
        case 4:
        {
            FieldVec4A position = self->unk60;
            FieldVec4A goal = self->unk470;
            FieldVec4A direction;
            func_004CCBE0(self->unk90, &direction);
            float turn = 0.08726646f * D_1B6688;
            func_003AE190(&position, &goal, (Battle3AE190Object*)&direction, turn, turn);
            FieldVec4A rotation;
            clear_vector((LibVector4*)&rotation);
            func_004CEE30(&rotation, &direction, 0.0f);
            func_004CE4C0(self->unk90, &rotation);
            vu0_move_along_xyz(&position, &position, &direction, D_1B6688 * (0.10471976f * (2.0f * time + (50.0f + self->unk334->get_unk520()))));
            self->unk60 = position;
            s32 state = self->unk36d;

            if (state > 0)
            {
                float opacity = 1.0f - 0.05f * (time - 60.0f);
                opacity = ee_max_tied(opacity, 0.0f);
                FieldVec4A color;
                color.x = opacity;
                color.y = opacity;
                color.z = opacity;
                color.w = opacity;
                func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&color);

                if (self->unk498 != 0)
                {
                    u8 alpha = (u8)(64.0f * opacity);
                    func_003AA9B0((u8*)self->unk498, alpha << 24, 0x81);
                }

                if (self->unk49c != 0)
                {
                    self->unk49c->unk22c = opacity;
                }

                if (opacity <= 0.0f)
                {
                    time = 0.0f;
                    self->unk36c++;
                }
            }
            else if (state == 0 && !(time <= 60.0f))
            {
                func_00270480((Battle270480Object4*)self, (u8)2);
                self->unk36d = 1;
                func_003B5E00(self->unk290);
            }

            break;
        }
        default:
            if (!(time < 60.0f))
            {
                self->unk39d = 1;

                if (self->unk490 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, self->unk490, 0);
                    self->unk490 = 0;
                }
            }

            break;
    }

    self->unk368 = time + D_1B6688;
}

class Battle38EBB0Object;
class Battle38EBB0Object3;

struct Battle38EBB0Object5
{
    u8 unk00[0x60];
    u8 unk60[1080];
    Battle38EBB0Object* unk498;
    Battle38EBB0Object3* unk49c;
    u8 unk4a0[0x10];
    s8 unk4b0;
};

class Battle38EBB0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x110];
    s32 unk938;
    u8 unk93c[0x14];
    float unk950;
    s32 unk954;
    s32 unk958;
};

class Battle38EBB0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x21C];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
};

s32 func_0038EBB0(Battle38EBB0Object5* self, void* object, s32 value, s32 value2, s32 value3)
{
    bool state;

    if (func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) == 0)
    {
        return 0;
    }

    func_00270480((Battle270480Object4*)self, 2);
    FieldVec4A vector;
    clear_vector((LibVector4*)&vector);
    func_00270810((Battle270810Object6*)self, (const FieldVec4A*)&vector);
    self->unk4b0 = 1;
    Battle38EBB0Object* target2 = (Battle38EBB0Object*)func_00100AC0(0x960, 0);

    if (target2 != 0)
    {
        target2 = (Battle38EBB0Object*)func_003AAC80((Battle3AAC80Object2*)target2);
    }

    if (target2 != 0 && target2 != 0)
    {
        target2->func_slot20(self->unk60);
        target2->unk950 = 150.0f;
        target2->unk954 = 0x60A0;
        target2->unk958 = 0;
        target2->unk938 = 1;
        state = 0;

        if (target2->func_slot108() != 0)
        {
            s32 result = func_00243E90((Battle243E90Object3*)(D_1B6468->unk18->unkb4), target2, 0, 2);

            if (result >= 0)
            {
                state = 1;
                target2->unk820 = 2;
                target2->unk824 = result;
                self->unk498 = target2;
            }
        }

        if (!state)
        {
            target2->func_slot10();
            func_00121FE0(0);
        }
    }

    Battle38EBB0Object3* target = (Battle38EBB0Object3*)new (0) LibLight;

    if (target != 0)
    {
        self->unk49c = target;
        target->func_slot20(self->unk60);
        target->unk294 = 5;
        target->unk28b = 2;

        switch (target->unk28b)
        {
            case 0:
            case 1:
                target->unk280 = target->unk268 / target->unk27c;
                break;
            case 2:
                float value27c = target->unk27c;
                float value268 = target->unk268;
                target->unk280 = value268 * value268 / (value27c * value27c);
                break;
        }

        target->unk220 = 0x3F59999A;
        target->unk224 = 0x3F19999A;
        target->unk228 = 0;
        target->unk22c = 0;
        target->unk268 = 200.0f;

        switch (target->unk28b)
        {
            case 0:
            case 1:
                target->unk280 = target->unk268 / target->unk27c;
                break;
            case 2:
                float value27c2 = target->unk27c;
                float value2682 = target->unk268;
                target->unk280 = value2682 * value2682 / (value27c2 * value27c2);
                break;
        }

        target->unk298 = 3;
        target->unk289 = 1;
        target->unk288 = 1;
        target->unk28e = 1;
        target->unk28d = 1;
        target->unk27c = 500.0f;

        switch (target->unk28b)
        {
            case 0:
            case 1:
                target->unk280 = target->unk268 / target->unk27c;
                break;
            case 2:
                float value27c3 = target->unk27c;
                float value2683 = target->unk268;
                target->unk280 = value2683 * value2683 / (value27c3 * value27c3);
                break;
        }

        g_light_list->append_node(target, -1);
    }

    return 1;
}

class Battle38EF70Object7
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
};

struct Battle38EF70ObjectBase
{
    u8 unk00[0x18];
};

class Battle38EF70Object : public Battle38EF70ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle38EF70Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle38EF70Object3
{
    u8 unk00[0x820];
    u8 unk820[308];
    s32 unk954;
};

struct Battle38EF70Object4Base
{
    u8 unk00[0x18];
};

class Battle38EF70Object4 : public Battle38EF70Object4Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle38EF70Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_16C6C0[];
extern u8 D_16C6E4[];

BattleClass16C6C0::~BattleClass16C6C0()
{
    ((Battle38EF70Object7*)unk494)->func_slot94();
    s32 value498 = (s32)unk498;

    if (value498 != 0)
    {
        ((Battle38EF70Object*)(value498 + 0x820))->func_slot0C();
        unk498 = 0;
    }

    Battle38EF70Object2* target = (Battle38EF70Object2*)unk4a4;

    if (target != 0)
    {
        if (target != 0)
        {
            target->func_slot10();
            unk4a4 = 0;
        }

        unk4a4 = 0;
    }

    Battle38EF70Object3* target3 = (Battle38EF70Object3*)unk4a0;

    if (target3 != 0)
    {
        target3->unk954 = 0;
        ((Battle38EF70Object4*)((Battle38EF70Object3*)unk4a0)->unk820)->func_slot0C();
        unk4a0 = 0;
    }

    Battle38EF70Object5* target2 = (Battle38EF70Object5*)unk49c;

    if (target2 != 0)
    {
        target2->func_slot10();
        unk49c = 0;
    }

    void* value490 = unk490;

    if (value490 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, value490, 0);
        unk490 = 0;
    }
}

class Battle38F0E0Object;

struct Battle38F0E0Object2
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
    u8 unk36d[0x103];
    FieldVec4A unk470;
    u8 unk480[0x10];
    s32 unk490;
    Battle38F0E0Object* unk494;
    s32 unk498;
    s32 unk49c;
    s32 unk4a0;
    s32 unk4a4;
    u8 unk4a8[0x8];
    s8 unk4b0;
};

class Battle38F0E0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

extern s32 D_1B6674;

s32 func_00262480(s32 value0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038F0E0(Battle38F0E0Object2* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_16C6C0;
    self->unk2a8 = (s32)D_16C6E4;
    self->unk36c = 0;
    self->unk490 = 0;
    self->unk498 = 0;
    self->unk49c = 0;
    self->unk4a0 = 0;
    self->unk4a4 = 0;
    clear_vector((LibVector4*)&self->unk470);
    self->unk494 = (Battle38F0E0Object*)func_00262480(D_1B6674);
    self->unk494->func_slot0C(3);
    func_00262460((BattleResetFields69020*)self->unk494);
    self->unk4b0 = 0;
    return self;
}

class Battle38F170Object2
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
    u8 unk290[164];
    BattleClass15F5C0* unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0xF8];
    s32 unk490;
    u8 unk494[0x14];
    s32 unk4a8;
};

class Battle38F170Object3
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

struct Battle38F170Object7
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

struct Battle38F0E0Object2;

void* func_0038F0E0(Battle38F0E0Object2* self);

struct BattleEnemyActor;

void* func_003ACE50(BattleEnemyActor* self, void* object);

/**
 * @brief Set the four parts of a vector.
 * @param out Vector to set.
 * @param x X part.
 * @param y Y part.
 * @param z Z part.
 * @param w W part.
 */
static inline void set_vector(FieldVec4A* out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

void func_0038F170(BattleScript* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;

    for (s32 i = 0; i < self->unkcc; i++)
    {
        BattleClass15F5C0* target2 = (BattleClass15F5C0*)self->unk58[i];
        Battle38F170Object2* target = (Battle38F170Object2*)operator new(0x4C0, 0);

        if (target != 0)
        {
            target = (Battle38F170Object2*)(s32)func_0038F0E0((Battle38F0E0Object2*)target);
        }

        if (target != 0)
        {
            target->unk334 = target2;
            target->unk338 = self->unk54;
            ((Battle38F170Object3*)target->unk290)->func_slot2C();
            target->unk358 = 0;
            target->unk35c = 3;
            vector = ((Battle38F170Object7*)target2->sound_emitter)->unk20;
            vector.y -= target2->unk698;
            set_vector(&vector2, 50.0f + 50.0f * battle_random_fraction(), -50.0f - 50.0f * battle_random_fraction(), 50.0f + 50.0f * battle_random_fraction(), 1.0f);

            if ((battle_random() & 0xFF) > 0x80)
            {
                vector2.x = -vector2.x;
            }

            if ((battle_random() & 0xFF) > 0x80)
            {
                vector2.z = -vector2.z;
            }

            func_004CF5E0(&vector2);
            vector3 = vector;
            float reach;
            vector3.x += 800.0f * vector2.x;

            if (!(vector3.x <= 0.0f))
            {
                reach = 120.0f;
                vector3.x += reach;
            }
            else
            {
                reach = 120.0f;
                vector3.x -= reach;
            }

            vector3.y += 800.0f * vector2.y;
            vector3.z += 800.0f * vector2.z;

            if (!(vector3.z <= 0.0f))
            {
                vector3.z += reach;
            }
            else
            {
                vector3.z -= reach;
            }

            vector3.w = 1.0f;
            target->unk60 = vector3;
            func_004CEE30(&vector3, &vector, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&vector4, (float*)&vector3);
            bool state = 1;
            target->unk90 = vector4;

            if (target->func_slot54(func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 1), 0, 0) & 0xFF)
            {
                target->unk4a8 = func_001F24C0(&self->unkd8, 2);
                s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target, 1, 2);

                if (result >= 0)
                {
                    if (self->unkd6_bits.bit6 != 0)
                    {
                        target->unk394 = from_sixteenths(self->unk54->func_slotC8());
                    }

                    self->unke0[i].slot = result;
                    self->unke0[i].pool = 2;
                    state = 0;
                    target->unk490 = (s32)func_003ACE50((BattleEnemyActor*)target, (void*)func_001F24C0(&self->unkd8, 3));
                }
            }

            if (state)
            {
                target->func_slot10();
                target = 0;
                FlushCache(0);
            }
        }

        self->unke0[i].object = (BattleEffect*)target;
    }
}

void func_0038F170(BattleScript* self);

void func_0038F710(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                func_0038F170(self);
                self->unk14 = 1;
                break;
            case 1:
                s32 state = 1;
                state &= 0xFF;

                for (s32 i = 0; i < self->unkcc; i++)
                {
                    BattleEffect* target = self->unke0[i].object;

                    if (target != 0)
                    {
                        if (target->unk39d != 0)
                        {
                            func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[i].pool, self->unke0[i].slot);
                            self->unke0[i].object = 0;
                        }
                        else
                        {
                            state = 0;
                        }
                    }
                }

                if (state != 0)
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float scale = self->unk18 + g_frame_ticks;
            self->unk18 = scale;

            if (!(scale < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }
        }
    }
}

struct Battle38F8C0Object;

struct Battle38F8C0Object3
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[212];
    float unk364;
    u8 unk368[0x4];
    u8 unk36c;
    u8 unk36d[0x127];
    Battle38F8C0Object* unk494;
    u8 unk498[0xE];
    s8 unk4a6;
};

struct Battle38F8C0Object
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

class Battle38F8C0Object2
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

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

void func_003B5E00(void* object0);

struct Battle3B4180Object3;

void func_003B4180(Battle3B4180Object3* self);

void func_0038F8C0(Battle38F8C0Object3* self)
{
    func_003B5E00(self->unk290);
    Battle38F8C0Object* target2 = self->unk494;

    if (target2 != 0)
    {
        target2->unk3ec = 0;
    }

    if (self->unk364 == 0.0f)
    {
        func_003B4180((Battle3B4180Object3*)self->unk290);
        func_00270480((Battle270480Object4*)self, 2);

        if (self->unk36c <= 5)
        {
            self->unk36c = 6;
        }
    }

    self->unk364 += g_frame_ticks;
    float scale2 = 1.0f - 0.035714287f * self->unk364;
    scale2 = ee_max(scale2, 0.0f);
    void* value50 = (void*)self->unk50;
    Battle38F8C0Object2* target = (Battle38F8C0Object2*)func_00473940(value50, 0);

    while (target != 0)
    {
        FieldVec4A vector2 = target->unk570;
        vector2.w *= scale2;
        target->unk570 = vector2;
        target->func_slot8C();
        target = (Battle38F8C0Object2*)lib_find_next_renderable_entry((LibEntryManager*)value50, target);
    }

    if (scale2 <= 0.0f)
    {
        self->unkeb = 0;
        self->unk36c = 7;
    }

    self->unk4a6 = 1;
}

void func_0038FA20(BattleClass16C720* self)
{
    self->unk494 = func_473040((u32)self->model, D_3E41A8);
}

struct Battle38FA60Object2;

struct Battle38FA60Object
{
    u8 unk00[0x338];
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0xC8];
    Battle38FA60Object2* unk460[16];
    s32 unk4a0;
    u8 unk4a4;
    u8 unk4a5;
};

struct Battle38FA60Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

void func_0038FA60(Battle38FA60Object* self, void* object, s32 value, Battle38FA60Object2* object2)
{
    s32 kind;

    if (self->unk4a5 != 0)
    {
        kind = 0x80;
    }
    else if (self->unk4a4 != 0)
    {
        kind = 0x100;
        self->unk460[self->unk4a0] = object2;
        self->unk4a0++;
    }
    else
    {
        s32 count = self->unk4a0;

        for (s32 i = 0; i < self->unk4a0; i++)
        {
            if (self->unk460[i] == object2)
            {
                return;
            }
        }

        kind = 0xC0;
    }

    s32 amount = (s32)(self->unk394 * kind);
    FieldVec4A vector = object2->unk60;
    vector.y -= 0.4f * object2->unk698;
    func_00298760(self->unk338, object2, &vector, self->unk358, self->unk35c, object, amount, 0, 0);
}

class Battle38FB60Object8;
class Battle38FB60Object9;

struct Battle38FB60Object15
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xAB];
    float unk350;
    u8 unk354[0x14];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x30];
    s8 unk39d;
    u8 unk39e[0xC2];
    s32 unk460[11];
    Battle38FB60Object8* unk48c;
    s16 unk490;
    s16 unk492;
    u8 unk494[0x4];
    Battle38FB60Object9* unk498;
    float unk49c;
    s32 unk4a0;
    s8 unk4a4;
    s8 unk4a5;
    u8 unk4a6;
};

struct Battle38FB60Motion
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
};

struct Battle38FB60Ring
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    u8 unk40[0x4];
    u32 unk44;
    u8 unk48[0x8];
};

class Battle38FB60Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x13C];
    s8 unk96c;
    u8 unk96d[0x3];
    Battle38FB60Motion unk970;
    Battle38FB60Motion unk9b0;
};

class Battle38FB60Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    float unk82c;
    u8 unk830[0x13C];
    s8 unk96c;
    u8 unk96d[0x3];
    Battle38FB60Motion unk970;
    Battle38FB60Motion unk9b0;
};

struct Battle38FB60Object8Bits126
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle38FB60Object8
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x122];
    union
    {
        u8 unk126;
        Battle38FB60Object8Bits126 unk126_bits;
    };
};

struct Battle38FB60Object16
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
    float unk14;
    float unk18;
    float unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

class Battle38FB60Object9
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x108];
    s32 unk938;
    u8 unk93c[0x118];
    s8 unka54;
    u8 unka55[0x1];
    s8 unka56;
};

struct Battle24FFF0Object;

void* func_0024FFF0(Battle24FFF0Object* self);

struct Battle24FE90Object;

s32 func_0024FE90(Battle24FE90Object* self, void* object, s32 value, u16 value2);

static inline void set_motion(Battle38FB60Motion* motion, const FieldVec4A* start, const FieldVec4A* force, float speed, float pull)
{
    motion->unk00 = *start;
    vu0_scale_xyz(&motion->unk10, force, 0.5f);
    motion->unk30 = speed;
    motion->unk34 = pull;
    motion->unk34 *= 0.5f;
}

static inline FieldVec4A* make_scale(FieldVec4A* out, float scale)
{
    out->x = scale;
    out->y = scale;
    out->z = scale;
    out->w = 1.0f;
    return out;
}

static inline void add_flash(void* flashes, const FieldVec4A* place, float scale, float value, float value2)
{
    FieldVec4A size;
    func_00249480((Battle249480Object*)flashes, (Battle249480Object2*)(make_scale(&size, scale)), (Battle249480Object3*)((void*)place), value, value2);
}

void func_0038FB60(Battle38FB60Object15* value)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, value->unk2a4))
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)value);
    float time = value->unk368;

    switch (value->unk36c)
    {
        case 0:
            if (time >= 34.0f)
            {
                value->unk4a5 = 1;
                value->unk36c = 1;
                value->unk350 = 40.0f;
                FieldVec4A place = value->unk60;
                add_flash(D_1B6468->unk18->unk78, &place, 3.5f, 255.0f, 0.0f);
            }

            break;
        case 1:
            if (value->unk4a6 == 0)
            {
                FieldVec4A place = value->unk60;
                func_003B5870((Battle3B5870Object*)value->unk290, &place, 0xF, 4);
            }

            if (time >= 271.0f)
            {
                value->unk4a5 = 0;
                value->unk36c = 2;
            }

            break;
        case 2:
            if (value->unk4a6 == 0)
            {
                    void* ring_memory = (void*)func_00100AC0(0xAC0, 0);

                    if (ring_memory != 0)
                    {
                        ring_memory = (void*)(s32)func_003977D0((Battle3977D0Object*)ring_memory);
                    }

                    Battle38FB60Object2* ring = (Battle38FB60Object2*)ring_memory;

                if (ring != 0)
                {
                    ring->unk96c = 0x24;
                    FieldVec4A place = value->unk60;
                    place.y -= 100.0f;
                    ring->func_slot20(&place);
                    func_003AE210((Battle3AE210Object*)ring, 0x70FFFFFF, 0, 1200.0f, 700.0f, 0.0f);
                    ring->unk828 = 0;
                    ring->unk82c = 0;
                    FieldVec4A speed;
                    clear_vector((LibVector4*)&speed);
                    speed.x = speed.y = -2800.0f;
                    FieldVec4A force;
                    clear_vector((LibVector4*)&force);
                    force.x = force.y = -3200.0f;
                    Battle38FB60Motion* first = &ring->unk970;
                    set_motion(first, &speed, &force, -500.0f, -300.0f);
                    bool started;
Battle38FB60Motion* second = &ring->unk9b0;
                    set_motion(second, &speed, &force, 0.0f, 0.0f);

                    started = false;

                    if (ring->func_slot108() != 0)
                    {
                        s32 id = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, ring, 0, 2);

                        if (id >= 0)
                        {
                            started = true;
                            ring->unk820 = 2;
                            ring->unk824 = id;
                        }
                    }

                    if (!started)
                    {
                        ring->func_slot10();
                        func_00121FE0(0);
                    }
                }
            }

            value->unk36c = 3;
            break;
        case 3:
            if (time >= 289.0f)
            {
                if (value->unk4a6 == 0)
                {
                    void* ring_memory = (void*)func_00100AC0(0xAC0, 0);

                    if (ring_memory != 0)
                    {
                        ring_memory = (void*)(s32)(s32)func_003977D0((Battle3977D0Object*)ring_memory);
                    }

                    Battle38FB60Object5* ring = (Battle38FB60Object5*)ring_memory;

                    if (ring != 0)
                    {
                        ring->unk96c = 0x24;
                        FieldVec4A place = value->unk60;
                        place.y -= 100.0f;
                        ring->func_slot20(&place);
                        func_003AE210((Battle3AE210Object*)ring, 0x70FFFFFF, 0, 200.0f, 0.0f, 0.0f);
                        ring->unk828 = 0;
                        ring->unk82c = 0.0f;
                        FieldVec4A speed;
                        FieldVec4A force;
                        clear_vector((LibVector4*)&force);
                        clear_vector((LibVector4*)&speed);
                        speed.x = speed.y = 5000.0f;
                        force.x = force.y = 8000.0f;
                        Battle38FB60Motion* first = &ring->unk970;
                        set_motion(first, &speed, &force, -335.0f, -235.0f);
                        FieldVec4A none;
                        clear_vector((LibVector4*)&none);
                        Battle38FB60Motion* second = &ring->unk9b0;
                        set_motion(second, &none, &none, 0.0f, 0.0f);

                    bool started = false;

                    if (ring->func_slot108() != 0)
                    {
                        s32 id = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, ring, 0, 2);

                        if (id >= 0)
                        {
                            started = true;
                            ring->unk820 = 2;
                            ring->unk824 = id;
                        }
                    }

                    if (!started)
                    {
                        ring->func_slot10();
                        func_00121FE0(0);
                    }
                    }

                    void* flash_memory = (void*)func_00100AC0(0x130, 0);

                    if (flash_memory != 0)
                    {
                        flash_memory = (void*)(s32)(s32)func_0024FFF0((Battle24FFF0Object*)flash_memory);
                    }

                    Battle38FB60Object8* flash = (Battle38FB60Object8*)flash_memory;

                    if (flash != 0)
                    {
                        Battle38FB60Object16 data;
                        data.unk00 = 2;
                        data.unk04 = 0;
                        data.unk08 = 0x68FFFFFF;
                        bool started = false;
                        data.unk10 = 0;
                        data.unk14 = 2.0f;
                        data.unk20 = 0;
                        data.unk18 = 60.0f;
                        data.unk0c = 0;
                        data.unk1c = 10.0f;

                        if (func_0024FE90((Battle24FE90Object*)flash, &data, 0xFFEE6B, 3) != 0)
                        {
                            BattleData_18_b4* tasks = D_1B6468->unk18->unkb4;
                            tasks->unk91 = 1;
                            s32 id = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, flash, 0, 2);

                            if (id >= 0)
                            {
                                value->unk490 = id;
                                started = true;
                                value->unk492 = 2;
                            }

                            D_1B6468->unk18->unkb4->unk91 = 0;
                        }

                        if (!started)
                        {
                            if (flash != 0)
                            {
                                flash->func_slot08(1);
                            }

                            flash = 0;
                            func_00121FE0(0);
                        }
                    }

                    value->unk48c = flash;
                }

                value->unk36c = 4;
                FieldVec4A place = value->unk60;
                BattleData* battle = D_1B6468;
add_flash(battle->unk18->unk78, &place, 15.0f, 202.0f, 0.92f);
            }

            break;
        case 4:
            if (308.0f <= time)
            {
                if (value->unk4a6 == 0)
                {
                    void* grid_memory = (void*)func_00100AC0(0xA60, 0);

                    if (grid_memory != 0)
                    {
                        grid_memory = (void*)(s32)func_003A1AD0((Battle3A1AD0Object*)grid_memory);
                    }

                    Battle38FB60Object9* grid = (Battle38FB60Object9*)grid_memory;

                    if (grid != 0)
                    {
                        grid->unka54 = 0x24;
                        bool started = false;

                        if (func_003A16D0((Battle3A16D0Object3*)grid, 4) != 0)
                        {
                            grid->unk938 = 1;
                            func_0039B040((Battle39B040Object2*)grid, 0x2C, 1);
                            FieldVec4A place = value->unk60;
                            place.y = -30.0f;
                            grid->func_slot20(&place);
                            grid->unk828 = 0;
                            grid->unk82c = 0;

                            if (grid->func_slot108() != 0)
                            {
                                s32 id = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, grid, 0, 2);

                                if (id >= 0)
                                {
                                    started = true;
                                    grid->unk820 = 2;
                                    grid->unk824 = id;
                                }
                            }
                        }

                        if (!started)
                        {
                            grid->func_slot10();
                            grid = 0;
                            func_00121FE0(0);
                        }
                    }

                    value->unk498 = grid;
                }

                value->unk36c = 5;
                value->unk49c = 15.0f;
                value->unk350 = 30.0f;
            }

            break;
        case 5:
            if (value->unk4a6 == 0)
            {
                value->unk4a0 = 0;

                for (s32 i = 0; i < 11; i++)
                {
                    value->unk460[i] = 0;
                }

                value->unk4a4 = 1;
                FieldVec4A place = value->unk60;
                func_003B5870((Battle3B5870Object*)value->unk290, &place, 0xF, 8);
                value->unk4a4 = 0;
                func_003B5870((Battle3B5870Object*)value->unk290, &place, 0xF, 0x10);
                value->unk49c += D_1B6688;

                if (value->unk49c >= 15.0f)
                {
                    value->unk49c -= 15.0f;
                    Battle38FB60Object9* grid = value->unk498;

                    if (grid != 0)
                    {
                        s32 index = func_0039FF00((Battle39FF00Object2*)grid);

                        if (index >= 0)
                        {
                            (s32)func_0039FE30((Battle39FE30Object2*)grid, index);
                            Battle38FB60Ring* inner = (Battle38FB60Ring*)(s32)func_0039FE80((Battle39FE80Object2*)grid, index);
                            Battle38FB60Ring* outer = inner;
outer++;
                            inner->unk30 = -500.0f;
                            inner->unk34 = -300.0f;
                            inner->unk38 = 1300.0f;
                            inner->unk44 = 0x60808080;
                            outer->unk30 = -500.0f;
                            outer->unk34 = -300.0f;
                            outer->unk38 = 700.0f;
                            outer->unk44 = 0x60808080;
                            FieldVec4A speed;
                            FieldVec4A force;
                            clear_vector((LibVector4*)&speed);
                            clear_vector((LibVector4*)&force);
                            speed.x = speed.y = 3000.0f;
                            force.x = force.y = 5000.0f;
                            inner->unk00 = speed;
                            inner->unk10 = force;
                            outer->unk00 = speed;
                            force.x = force.y = 2200.0f;
                            outer->unk10 = force;
                            func_0039FF50((Battle39FF50Object3*)grid, index);
                        }

                        index = func_0039FF00((Battle39FF00Object2*)grid);

                        if (index >= 0)
                        {
                            (s32)func_0039FE30((Battle39FE30Object2*)grid, index);
                            Battle38FB60Ring* inner = (Battle38FB60Ring*)(s32)func_0039FE80((Battle39FE80Object2*)grid, index);
                            Battle38FB60Ring* outer = inner;
outer++;
                            inner->unk30 = -500.0f;
                            inner->unk34 = -300.0f;
                            inner->unk38 = 1200.0f;
                            inner->unk3c = 400.0f;
                            inner->unk44 = 0x60808080;
                            outer->unk30 = -500.0f;
                            outer->unk34 = -300.0f;
                            outer->unk38 = 900.0f;
                            outer->unk3c = -200.0f;
                            FieldVec4A speed;
                            FieldVec4A force;
                            clear_vector((LibVector4*)&speed);
                                                        clear_vector((LibVector4*)&force);
                            speed.x = speed.y = 3000.0f;
speed.z = -2000.0f;
                            force.x = force.y = 5000.0f;
                            inner->unk00 = speed;
                            inner->unk10 = force;
                            speed.z = 0.0f;
                            outer->unk00 = speed;
                            force.x = force.y = 2200.0f;
                            outer->unk10 = force;
                            func_0039FF50((Battle39FF50Object3*)grid, index);
                        }
                    }
                }
            }

            if (450.0f <= time)
            {
                value->unk36c = 6;
            }

            break;
        case 6:
            if (func_002AEF10((BattlePartSet*)value->unk1f0))
            {
                Battle38FB60Object9* grid = value->unk498;

                if (grid != 0)
                {
                    grid->unka56 = 1;
                    value->unk498 = 0;
                }

                value->unk36c = 7;
            }

            break;
        case 7:
            if (!func_003B5CC0((Battle3B5CC0Object7*)value->unk290))
            {
                value->unk39d = 1;
            }

            break;
    }

    value->unk368 += D_1B6688;

    if (value->unk48c != 0 && value->unk48c->unk126_bits.bit2 != 0)
    {
        func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, value->unk492, value->unk490);
        value->unk48c = 0;
    }
}

// TODO: the listed objects made in this file only match with an inline depth of 6; I haven't worked out what the original did.
#pragma inline_depth(6)

void func_003940F0(void* object);

struct Battle393750Object2;

void func_00393750(Battle393750Object2* self);

struct Battle393170Object;

void func_00393170(Battle393170Object* self);

struct Battle391CC0Object2;

void* func_00391CC0(Battle391CC0Object2* self, s16 value);

struct Battle38DFF0Object;

void func_0038DFF0(Battle38DFF0Object* self);

struct Battle38C850Object;

void func_0038C850(Battle38C850Object* self);

struct Battle38BFD0Object;

void* func_0038BFD0(Battle38BFD0Object* self, s16 value);

struct Battle38ACD0Object;

void* func_0038ACD0(Battle38ACD0Object* self, s16 value);

struct Battle382D70Object;

void func_00382D70(Battle382D70Object* self);

struct Battle382A30Object;

void func_00382A30(Battle382A30Object* self);

struct Battle375600Object;

void* func_00375600(Battle375600Object* self, s16 value);

struct Battle375980Object;

void* func_00375980(Battle375980Object* self, s16 value);

struct Battle374BB0Object;

void* func_00374BB0(Battle374BB0Object* self, s16 value);

struct Battle26F900Object;

void* func_0026F900(Battle26F900Object* self, s16 value);

void func_003766F0(void* object, void* source);

void func_00375F30(Battle376050Object7* self, void* object);

void func_4A8E30(void* object, s32 flags);

extern u8 D_16BC50[];
extern u8 D_15D380[];
extern u8 D_16DFE0[];
extern u8 D_16BC70[];

struct Battle381180Object2;

void func_00381180(Battle381180Object2* self);

struct Battle37DC00Object;

void func_0037DC00(Battle37DC00Object* self);

struct WordNonzeroOwnertext_003906F0
{
    u8 unk00[0x14];
    u32 unk14;
};

struct FieldArgumentStore12
{
    u32 unk00;
    u32 unk04;
    u8 unk08;
    u8 pad09[3];
    void* unk0c;
};

struct AllocationOwner00394B70
{
    u8 unk00[0x30];
    void* allocation;
    u8 unk34[0x10];
    void* vtable;
};

struct Battle3906F0ObjectBase
{
    u8 unk00[0x18];
};

class Battle3906F0Object : public Battle3906F0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

extern u8 D_16C720[];
extern u8 D_16C744[];

BattleClass16C720::~BattleClass16C720()
{
    void* value498 = unk498;

    if (value498 != 0)
    {
        ((Battle3906F0Object*)((u8*)value498 + 0x820))->func_slot0C();
    }

    if (unk48c != 0)
    {
        func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, unk492, unk490);
        unk48c = 0;
    }
}

struct Battle3907D0Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
    u8 unk36d[0xF3];
    s32 unk460[11];
    s32 unk48c;
    u8 unk490[0x8];
    s32 unk498;
    s32 unk49c;
    s32 unk4a0;
    s8 unk4a4;
    u8 unk4a5[0x1];
    s8 unk4a6;
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003907D0(Battle3907D0Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_16C720;
    self->unk2a8 = (s32)D_16C744;
    self->unk36c = 0;
    self->unk48c = 0;
    self->unk498 = 0;
    self->unk49c = 0;
    self->unk4a0 = 0;

    for (s32 i = 0; i < 0xB; i++)
    {
        self->unk460[i] = 0;
    }

    self->unk4a4 = 0;
    self->unk4a6 = 0;
    return self;
}

void* func_003907D0(Battle3907D0Object* self);

void func_00390870(BattleScript* self)
{
    BattleClass170160* target2 = (BattleClass170160*)operator new(0x4B0, 0);

    if (target2 != 0)
    {
        target2 = (BattleClass170160*)func_003907D0((Battle3907D0Object*)target2);
    }

    if (target2 != 0)
    {
        BattleModelObject* target3 = self->unk58[0];
        target2->unk334 = target3;
        target2->unk338 = self->unk54;
        static_cast<BattleEffectOwner&>(*target2).owner_slot2C();
        target2->unk358 = 0;
        target2->unk35c = 0xC;
        target2->unk458[0] = 0;
        FieldVec4A vector = target3->position;
        vector.y = func_003AD5A0(&vector);
        target2->position = vector;
        s32 result = func_001F24C0(&self->unkd8, 0);
        s32 result2 = func_003AD0A0(result, func_001F24C0(&self->unkd8, 1) - result);
        bool state = 1;

        if (target2->func_slot30((void*)func_001F24C0(&self->unkd8, 1), func_001F24C0(&self->unkd8, 2), result2, 1) & 0xFF)
        {
            s32 result3 = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target2, 1, 2);

            if (result3 >= 0)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    target2->unk394 = from_sixteenths(self->unk54->func_slotC8());
                }

                target2->unk39a = 2;
                state = 0;
                self->unke0[0].slot = result3;
                self->unke0[0].pool = 2;
            }
        }

        if (state)
        {
            target2->destroy();
            target2 = 0;
            FlushCache(0);
        }
    }

    self->unke0[0].object = target2;
    self->unk48 = func_003ACF40(self->unk54, (void*)func_001F24C0(&self->unkd8, 3));
    BattleClass15EF20* target = self->unk48;

    if (target != 0 && target2 != 0)
    {
        target->unk0c = (LibTransform*)target2->sound_emitter;
        target->unk1fc = 0;
    }
}

struct Battle390AC0Object2
{
    s32 unk00;
    s16 unk04;
    s16 unk06;
};

void func_00390870(BattleScript* self);

void func_00390AC0(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                if (self->unkd6_bits.bit3 == 0)
                {
                    func_00386250((Battle386250Object6*)self, 0, 2.0f);
                }
                else
                {
                    self->unkd6_bits.bit1 = 1;
                }

                func_00390870(self);
                self->unk14 = 1;
                break;
            case 1:
                BattleEffect* target2 = self->unke0[0].object;
                Battle390AC0Object2* target3 = (Battle390AC0Object2*)&self->unke0[0].object;
                Battle390AC0Object2* target = target3;

                if (target2 != 0)
                {
                    if (self->unke0[0].object->unk39d != 0)
                    {
                        func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, target->unk06, target->unk04);
                        target3->unk00 = 0;
                        self->unk14 = 2;
                    }
                }
                else
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;
            float scale = value18;

            if (!(scale < 120.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = scale;
        }
    }
}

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

struct Battle390C70Object2
{
    u8 unk00[0x394];
    float unk394;
};

void func_00390C70(BattleScript* self)
{
    Battle390C70Object4 data;
    FieldVec4A vector;
    FieldVec4A vector2;
    data.unk20 = 0;
    data.unk00 = (s32)&self->unkd8;
    data.unk1c = 0;
    data.unk04 = 1;
    data.unk14 = 0;
    data.unk08 = 2;
    data.unk18 = 0;
    data.unk0c = 0;
    BattleActor* target2 = self->unk54;
    void* state = ((u8*)&target2->rotation);
    data.unk18 = (s32)state;
    func_004CCBE0(state, &vector);
    data.unk14 = (s32)&vector;
    vector2 = target2->position;
    vector2.y = 0.0f;
    vu0_move_along_xyzw(&vector2, &vector2, &vector, target2->unk520);
    data.unk10 = (s32)&vector2;
    data.unk24 = target2;
    data.unk28 = (s32)self->unk58[0];
    data.unk30 = 6;
    data.unk34 = 20.0f;
    data.unk2c = 0;
    Battle390C70Object2* target = (Battle390C70Object2*)func_003AC5F0((Battle3AC5F0Object5*)&data);

    if (target != 0)
    {
        if (self->unkd6_bits.bit6 != 0)
        {
            target->unk394 = from_sixteenths(self->unk54->func_slotC8());
        }

        func_003C8390((Battle3C8390Object2*)target, 4, 32.0f, 80.0f);
        func_003C8390((Battle3C8390Object2*)target, 8, 50.0f, 80.0f);
        func_003C8390((Battle3C8390Object2*)target, 0x10, 65.0f, 80.0f);
    }

    self->unk48 = (BattleClass15EF20*)(int)func_003ACF40(self->unk54, (void*)func_001F24C0(&self->unkd8, (s32)3));
}

void func_00390C70(BattleScript* self);

void func_00390E40(BattleScript* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.5f);
                func_00390C70(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 90.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_10;
                    }
                }
                else
                {
                block_10:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 420.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

struct Battle390F90Object5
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
    BattleModelObject* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    u8 unk3c[0x4];
};

void func_00390F90(BattleScript* self)
{
    Battle390F90Object5 data;
    FieldVec4A vector;
    data.unk20 = 0;
    data.unk00 = (s32)&self->unkd8;
    data.unk1c = 0;
    data.unk08 = 2;
    data.unk14 = 0;
    data.unk0c = 1;
    data.unk18 = 0;
    data.unk04 = 0;
    BattleModelObject* target3 = self->unk58[0];
    vector = target3->position;
    float result = func_003AD5A0(&vector);
    data.unk10 = (s32)&vector;
    vector.y = result;
    data.unk24 = self->unk54;
    data.unk30 = 9;
    data.unk34 = 45.0f;
    data.unk28 = target3;
    data.unk2c = 0;
    BattleClass170160* target2 = (BattleClass170160*)func_003AC5F0((Battle3AC5F0Object5*)&data);

    if (target2 != 0)
    {
        if (self->unkd6_bits.bit6 != 0)
        {
            target2->unk394 = from_sixteenths(self->unk54->func_slotC8());
        }

        target2->unk5f9 = 0;
        func_003C8390((Battle3C8390Object2*)target2, 4, 95.0f, 314.0f);
        self->unke0[0].slot = data.unk38;
        self->unke0[0].pool = data.unk3a;
    }

    self->unke0[0].object = target2;
    self->unk48 = func_003ACF40(self->unk54, (void*)func_001F24C0(&self->unkd8, 3));
    BattleClass15EF20* target = self->unk48;

    if (target != 0 && target2 != 0)
    {
        target->unk0c = (LibTransform*)target2->sound_emitter;
        target->unk1fc = 0;
    }
}

struct Battle391120Object2;

struct Battle391120Object
{
    Battle391120Object2* unk00;
    s16 unk04;
    s16 unk06;
};

struct Battle391120Object2
{
    u8 unk00[0x39D];
    u8 unk39d;
};

void func_00390F90(BattleScript* self);

void func_00391120(BattleScript* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 2.0f);
                func_00390F90(self);
                self->unk14 = 1;
                break;
            case 1:
                if (D_1B6468->unk68->unk01 <= 5)
                {
                    Battle391120Object* target4 = (Battle391120Object*)self->unke0;
                    Battle391120Object2* target3 = target4->unk00;
                    Battle391120Object* target2 = target4;

                    if (target3 != 0)
                    {
                        if (target3->unk39d != 0)
                        {
                            func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, target2->unk06, target2->unk04);
                            target4->unk00 = 0;
                            self->unk14 = 2;
                        }
                    }
                    else
                    {
                        self->unk14 = 2;
                    }
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 120.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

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
    BattleClass16C790Entry unk604[11];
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

extern u8 D_16C790[];
extern u8 D_16C7B4[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_003912B0(BattleScript* self)
{
    bool state;
    BattleModelObject* target2 = self->unk58[0];
    Battle3912B0Object2* target = (Battle3912B0Object2*)new (0) BattleClass16C790;

    if (target != 0)
    {
        target->unk334 = target2;
        target->unk338 = (s32)(void*)self->unk54;
        ((Battle3912B0Object3*)&target->unk290)->func_slot2C();
        target->unk358 = 0;
        target->unk35c = 0xE;
        target->unk399 = 8;
        target->unk600 = (s32)&self->unkd8;
        FieldVec4A vector = target2->position;
        vector.y = func_003AD5A0(&vector);
        state = 1;
        target->unk60 = vector;

        if (target->func_slot54(func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 2), 0, 0) & 0xFF)
        {
            s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target, 1, 2);

            if (result >= 0)
            {
                state = 0;
                target->unk290 = 2;
                target->unk294 = result;
            }
        }

        if (state)
        {
            target->func_slot10();
            FlushCache(0);
        }
    }

    self->unk48 = (BattleClass15EF20*)(s32)func_003ACF40((void*)self->unk54, (void*)func_001F24C0(&self->unkd8, 4));
}

void func_003912B0(BattleScript* self);

void func_00391480(BattleScript* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 2.0f);
                func_003912B0(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 120.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_10;
                    }
                }
                else
                {
                block_10:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 420.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

class Battle3915D0Object4;

class Battle3915D0Object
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    Battle3915D0Object4* unk174;
    s32 unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x42];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    FieldVec4A unk220;
    u8 unk230[0x10];
    FieldVec4A unk240;
    u8 unk250[0x54];
    s32 unk2a4;
    u8 unk2a8[0x9];
    s8 unk2b1;
    u8 unk2b2[0x3];
    s8 unk2b5;
    u8 unk2b6[0x2];
    s8 unk2b8;
    u8 unk2b9[0x7];
    s32 unk2c0;
};

class Battle3915D0Object2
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

class Battle3915D0Object3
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

class Battle3915D0Object4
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
    u8 unkb0[0x1DC];
    Battle3915D0Object4* unk28c;
};

extern u8 D_3E41E0[];

struct Battle243E00Object2;

s32 func_00243E00(Battle243E00Object2* self, s32 value, s32 value2);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_003915D0(BattleClass16C790* self, Battle3915D0Object4* value)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    FieldVec4A vector5;
    FieldVec4A vector6;
    Battle3915D0Object* target = (Battle3915D0Object*)new (0) BattleClass170260;

    if (target != 0)
    {
        target->unk174 = value;
        target->unk178 = (s32)self->unk338;
        ((Battle3915D0Object2*)&target->unkd0)->func_slot2C();
        s32 first;
        s32 second = self->unk35c;
        first = self->unk358;
        target->unk198 = first;
        target->unk19c = second;
        target->unk2b5 = 1;
        target->unkd8 = 3;
        target->unkdc = 50.0f;
        target->unk2a4 = 0x3D888889;
        Battle3915D0Object3* target2 = (Battle3915D0Object3*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E41E0);

        if (target2->unk61 == 0)
        {
            target2->func_slot60();
        }

        vector.x = target2->unk9c;
        vector.y = target2->unkac;
        vector.z = target2->unkbc;
        vector.w = 1.0f;
        target->unk2b1 = 1;
        target->unk240 = vector;
        value = value->unk28c;

        if (value->unk61 == 0)
        {
            value->func_slot60();
        }

        vector2.x = value->unk9c;
        vector2.y = value->unkac;
        vector2.z = *(float*)((u8*)value + 0xBC);
        vector2.w = 1.0f;
        target->unk60 = vector2;
        vector3 = self->position;
        clear_vector((LibVector4*)&vector4);
        vector4.x = vector2.x - vector3.x;
        vector4.z = vector2.z - vector3.z;

        if (vector4.x == 0.0f && vector4.z == 0.0f)
        {
            vector4.x = 1.0f - 2.0f * battle_random_fraction();
            vector4.z = 1.0f - 2.0f * battle_random_fraction();
        }

        func_004CF5E0(&vector4);
        target->unkf0 = vector4;
        target->unk1e2 = 0;
        vector3.y = 0.0f;

        if (vector_distance(&vector3, &vector2) <= 250.0f)
        {
            vector5.x = 0.0f;
            vector5.y = 0.008726646f;
            vector5.z = 0.31415927f;
            vector5.w = 0.0f;
            vector6.x = 8.0f;
            vector6.y = 1.0f;
            vector6.z = 25.0f;
            vector6.w = 0.0f;
        }
        else
        {
            vector5.x = 0.0f;
            vector5.y = 0.0034906585f;
            vector5.z = 0.27925268f;
            vector5.w = 0.0f;
            vector6.x = 5.0f;
            vector6.y = 0.75f;
            vector6.z = 30.0f;
            vector6.w = 0.0f;
        }

        func_003C9A30((Battle3C9A30Object*)&target->unk220, 2, (Battle3C9A30Object2*)&vector5, 1000.0f);
        target->unk220 = vector6;
        bool state = 1;

        if (target->func_slot50(func_001F24C0((BattleIndexedData*)self->unk600, 3), 0, 0) & 0xFF)
        {
            void* valueb4 = D_1B6468->unk18->unkb4;
            s32 result = func_00243E90((Battle243E90Object3*)valueb4, target, 1, 2);

            if (result >= 0)
            {
                target->unk2b8 = 0;
                target->unkd0 = 2;
                target->unkd4 = result;
                state = 0;
                self->unk604[self->unk688].unk00 = (void*)target;
                self->unk604[self->unk688].unk06 = 2;
                self->unk604[self->unk688].unk04 = result;
                self->unk604[self->unk688].unk08 = func_00243E00((Battle243E00Object2*)valueb4, 2, result);
                self->unk688++;
            }
        }

        if (state)
        {
            target->func_slot10();
            FlushCache(0);
        }
    }
}

struct Battle294F80Object3;

class Battle294F80Object4;

u8 func_00294F80(Battle294F80Object3* value, Battle294F80Object4* value2);

void func_003915D0(BattleClass16C790* self, Battle3915D0Object4* value);

void func_00391AE0(BattleClass16C790* self)
{
    if (!has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4))
    {
        func_003C83D0((Battle3C83D0Object6*)self);

        switch (self->unk36f)
        {
            case 0:
                if (!(func_002AEF40(&self->part_set) < 200.0f))
                {
                    self->unk36f++;
                    return;
                }

                break;
            case 1:
                FieldVec4A vector = self->position;
                void* value338 = self->unk338;
                s32 state = func_0028FDF0((BattleActor*)self->unk334, value338) & 0xFF;
                s32 state2 = 0;
                BattleData_18_70* target = D_1B6468->unk18->unk70;

                do
                {
                    void* value78 = target->unk78;

                    if (value78 != 0 && state == (func_0028FDF0((BattleActor*)value78, self->unk338) & 0xFF) && !func_00291010((BattleActor*)value78) && !func_00290FD0((const BattleObjectB84*)value78) && func_003ACB20((Battle3ACB20Object2*)&vector, (BattleActor*)value78, 1000.0f) && func_00294F80((Battle294F80Object3*)value78, (Battle294F80Object4*)value338) != 0)
                    {
                        func_003915D0(self, (Battle3915D0Object4*)value78);
                        func_00377A40((BattleScript*)D_1B6468->unk18->unk114, 0x164, (Battle377A40Object47*)value78, 0, 1, 0);
                    }

                    state2++;
                    target = (BattleData_18_70*)((u8*)target + 4);
                } while (state2 < 0xB);

                if (!(func_002AEF40(&self->part_set) < 340.0f))
                {
                    self->unk36f++;
                }

                break;
        }
    }
}

struct Battle391CC0Object2
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x358];
    BattleClass16C790Entry unk604[11];
    s32 unk688;
};

struct Battle391CC0Object
{
    u8 unk00[0x1A0];
    s32 unk1a0;
    u8 unk1a4[0x45];
    s8 unk1e9;
};

struct Battle243D50Object;

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

extern u8 D_170160[];
extern u8 D_170184[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00391CC0(Battle391CC0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C790;
        self->unk2a8 = (s32)D_16C7B4;

        for (s32 i = 0; i < self->unk688; i++)
        {
            Battle391CC0Object* target = (Battle391CC0Object*)self->unk604[i].unk00;

            if (target != 0)
            {
                bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk604[i].unk06, self->unk604[i].unk04, self->unk604[i].unk08);

                if (result != 0)
                {
                    target->unk1e9 = 1;
                    target->unk1a0 = 0x3D124925;
                }

                self->unk604[i].unk00 = 0;
                self->unk604[i].unk06 = -1;
                self->unk604[i].unk04 = -1;
                self->unk604[i].unk08 = -1;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_170160;
            self->unk2a8 = (s32)D_170184;

            if (self != 0)
            {
                self->unk00 = (s32)D_16F580;
                self->unk2a8 = (s32)D_16F5A4;
                func_003B5F70((Battle3B5F70Object*)self->unk290, 0);
                func_002AEB40((Battle2AEB40Object*)self, 0);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void func_00391E20(void* object)
{
    func_003B24E0((Battle3B24E0Object6*)object);

    if (((u8*)object)[0x39D] != 0) {
        ((u8*)object)[0xEB] = 0;
    }
}

struct Battle391E60Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

void func_00391E60(BattleClass16C800* self)
{
    u8 value2a4 = self->unk2a4;
    BattleData_68* target = D_1B6468->unk68;

    if (has_missing_bits(target->unk02, value2a4) || target->unk01 >= 9)
    {
        return;
    }

    self->position = ((Battle391E60Object2*)self->unk334)->unk60;

    if (!func_002AEF10((BattlePartSet*)self->part_set.parts))
    {
        func_003B2750((Battle3B2750Object11*)self);

        if (!!func_002AEF10((BattlePartSet*)self->part_set.parts))
        {
            func_003B5E00(&self->unk290);
        }
    }
    else if (!func_003B5CC0((Battle3B5CC0Object7*)&self->unk290))
    {
        self->unk39d = 1;
    }

    self->unk368 += g_frame_ticks;
}

struct Battle391F40Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[1];
};

s32 func_00391F40(Battle391F40Object* self, void* object, s32 value, s32 value2, s32 value3)
{
    FieldVec4A vector;

    if (!(func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) & 0xFF))
    {
        return 0;
    }

    func_003B5900((Battle3B5900Object2*)self->unk290, (Battle3B5900Object3*)&vector, 2);
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C800::~BattleClass16C800()
{
}

void func_00392040(BattleScript* self)
{
    for (s32 i = 0; i < self->unkcc; i++)
    {
        BattleModelObject* value58 = self->unk58[i];
        BattleClass16C800* effect = new (0) BattleClass16C800;

        if (effect != 0)
        {
            effect->unk334 = value58;
            effect->unk338 = (void*)self->unk54;
            static_cast<BattleEffectOwner&>(*effect).owner_slot2C();
            effect->unk358 = 0;
            effect->unk35c = 0x14;
            bool state = true;

            if (effect->func_slot30((void*)func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 1), 0, 0) & 0xFF)
            {
                s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, effect, 1, 2);

                if (result >= 0)
                {
                    self->unke0[i].slot = result;
                    state = false;
                    self->unke0[i].pool = 2;
                }
            }

            if (state)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->unke0[i].object = (BattleEffect*)effect;
        func_00298760((void*)self->unk54, value58, &value58->position, 0, 0x14, 0, 0x100, 0, 0);
    }

    self->unk48 = func_003ACF40((void*)self->unk54, (void*)func_001F24C0(&self->unkd8, 2));
}

void func_00392040(BattleScript* self);

void func_00392230(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                func_00392040(self);
                self->unk14 = 1;
                break;
            case 1:
                s32 state = 1;
                state &= 0xFF;

                for (s32 i = 0; i < self->unkcc; i++)
                {
                    BattleEffect* target = self->unke0[i].object;

                    if (target != 0)
                    {
                        if (target->unk39d != 0)
                        {
                            func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[i].pool, self->unke0[i].slot);
                            self->unke0[i].object = 0;
                        }
                        else
                        {
                            state = 0;
                        }
                    }
                }

                if (state != 0)
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

struct Battle3923F0Object5
{
    FieldVec4A unk00;
    u8 unk10[0x4];
    float unk14;
    u8 unk18[0x18];
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x14];
    float unk50;
    float unk54;
    float unk58;
    u8 unk5c[0x24];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    u8 unk90[0x4];
    s32 unk94;
    u8 unk98[0x4];
    s32 unk9c;
    s32 unka0;
    u8 unka4[0x10];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    u8 unkc4[0xC];
    s32 unkd0;
    float unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0xC];
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    s32 unk10c;
    float unk110;
    float unk114;
    s32 unk118;
    u8 unk11c;
    u8 unk11d;
    u8 unk11e;
    u8 unk11f[0x1];
    u8 unk120;
    u8 unk121[0x5];
    u8 unk126;
    u8 unk127[0x9];
};

class Battle3923F0Object
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(Battle3923F0Object5* params);

    virtual void func_slot10(Battle3923F0Object5* params);
};

struct Battle3923F0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x3F0];
    FieldVec4A unk460;
    Battle3923F0Object* unk470;
};

void func_003923F0(Battle3923F0Object3* self)
{
    Battle3923F0Object* target = (Battle3923F0Object*)func_00100AC0(0x10, 0);

    if (target != 0)
    {
        target = (Battle3923F0Object*)(s32)func_0039C290((FieldArgumentStore12*)target);
    }

    if (target != 0)
    {
        Battle3923F0Object5 params;
        target->func_slot10(&params);
        params.unk00 = self->unk60;
        params.unk00.y -= 200.0f;
        self->unk460 = params.unk00;
        params.unk14 = -0.5f;
        params.unk88 = 0x40;
        params.unk8c = 1.0f;
        params.unk94 = 3;
        params.unk9c = 0;
        params.unk80 = func_003AF360((void*)D_1B6468->unk18->unke4);
        params.unka0 = 0xB;
        params.unk30 = 10.0f;
        params.unk34 = 0.2f;
        params.unk38 = 30.0f;
        params.unk50 = 0.008726646f;
        params.unk54 = 0.0034906585f;
        params.unk58 = 0.43633232f;
        params.unkb4 = 50.0f;
        params.unkb8 = 200.0f;
        params.unkbc = 3.0f;
        params.unkc0 = 3.0f;
        params.unkd0 = 3;
        params.unkd4 = 1.0f;
        params.unkdc = 30;
        params.unke0 = 1;
        params.unkf0 = 128.0f;
        params.unkf4 = 128.0f;
        params.unkf8 = 64.0f;
        params.unkfc = 96.0f;
        params.unk100 = 128.0f;
        params.unk104 = 128.0f;
        params.unk108 = 64.0f;
        params.unk10c = 0;
        params.unk110 = 3.0f;
        params.unk114 = 2.0f;
        params.unk118 = 20;
        params.unk11c = 1;
        params.unk11d = 0;
        params.unk11e = 0;
        params.unk120 = 1;
        params.unk126 = 1;

        if (target->func_slot0C(&params) == 0)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            target = 0;
            func_00121FE0(0);
        }
    }

    self->unk470 = target;
}

class Battle3925E0Object4;
class Battle3925E0Object5;

struct Battle3925E0Object9
{
    BattleActor* unk00;
    float unk04;
};

struct Battle3925E0Object7
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[180];
    u8 unk2a4;
    u8 unk2a5[0x8F];
    s32 unk334;
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x23];
    s32 unk390;
    float unk394;
    u8 unk398[0xC8];
    u8 unk460[16];
    Battle3925E0Object4* unk470;
    Battle3925E0Object9 unk474[8];
    s32 unk4b4;
    s32 unk4b8;
    s32 unk4bc;
    s32 unk4c0;
    s32 unk4c4;
};

class Battle3925E0Object4
{
public:
    Battle3925E0Object5* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();
};

class Battle3925E0Object5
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

    virtual void func_slotFC(s32 value0);

    u8 unk04[0xB2C];
    FieldVec4A unkb30;
    u8 unkb40[0x40];
    FieldVec4A unkb80;
    s32 unkb90;
    u8 unkb94[0x1C];
    s32 unkbb0;
    s32 unkbb4;
    s32 unkbb8;
};

struct Battle3925E0Object8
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
    s32 unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle3925E0Object6
{
    u8 unk00[0x3A5];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
};

struct Battle29E4C0Object3;

void func_003923F0(Battle3923F0Object3* self);

struct BattleClass16C860;

void func_003B23C0(BattleClass16C860* self);

static inline float get_unit(float value, float length)
{
    return value * (1.0f / length);
}

static inline float get_height(const BattleActor* target)
{
    return target->unk698;
}

static inline s32 clamp_damage(s32 value)
{
    if (value < 0)
    {
        value = 0;
    }

    return value;
}

void func_003925E0(Battle3925E0Object7* value)
{
    float result;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    FieldVec4A vector5;
    Battle3925E0Object8 data;

    if (has_missing_bits(D_1B6468->unk68->unk02, value->unk2a4) || D_1B6468->unk68->unk01 >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)value);

    if (D_1B6468->unk68->unk01 >= 6 && value->unk36c != 3)
    {
        value->unk36c = 3;
        void* value338 = value->unk338;

        if (!func_00291010((BattleActor*)value338) && !func_00290FD0((const BattleObjectB84*)value338))
        {
            func_0029EAA0((Battle29EAA0Object2*)value338, -value->unk4c0, 1, 0, 0);
            func_0029E4C0((Battle29E4C0Object3*)value338, -value->unk4c4, 1, 0, 0);
        }
    }

    switch (value->unk36c)
    {
        case 0:
            if (!(func_002AEF40((BattlePartSet*)value->unk1f0) < 145.0f))
            {
                value->unk36c = 1;
                func_003923F0((Battle3923F0Object3*)value);
            }

            break;
        case 1:
            vector = value->unk60;
            Battle3925E0Object9* entry = value->unk474;
            s32 count = value->unk4b4;

            for (s32 i = 0; i < count; i++)
            {
                entry->unk04 -= D_1B6688;

                if (entry->unk04 <= 0.0f && (battle_random() & 0xFF) <= 0x13)
                {
                    entry->unk04 = 30.0f;
                    BattleActor* target = entry->unk00;

                    if (!func_00291010(target) && !func_00290FD0((const BattleObjectB84*)target))
                    {
                        vector2 = target->position;
                        vector2.x -= vector.x;
                        vector2.z -= vector.z;
                        result = vector2.x * vector2.x + vector2.z * vector2.z;
result = ee_sqrt(result);

                        if (result - target->unk520 <= 1000.0f)
                        {
                            const FieldVec4A* position = &target->position;
                            vector3 = *position;
                            vector3.y -= 0.5f * get_height(target);
                            vu0_subtract_xyz(&vector3, &vector3, value->unk460);
                            clear_vector((LibVector4*)&vector4);
                            vector4.w = 1.0f;
                            Battle3925E0Object4* effect = value->unk470;

                            if (effect != 0)
                            {
                                Battle3925E0Object5* target6 = effect->unk00;
                                target6->unkb30 = vector3;
                                target6->unkb90 = 0;
                                target6->unkb80 = vector4;
                                target6->unkbb0 = 0;
                                target6->unkbb4 = 0x989680;
                                target6->unkbb8 = 0x989680;
                                effect->unk00->func_slotFC((s32)target6);
                            }
vector5 = target->position;
vector5.y -= 0.5f * get_height(target);
float dx = vector.x - vector5.x;
float dz = vector.z - vector5.z;
float scale = 1.0f / result;
float radius = target->unk520;
dx *= scale;
dz *= scale;
vector5.x += dx * radius;
vector5.z += dz * radius;
                            func_00298760(value->unk338, target, &vector5, value->unk358, value->unk35c, &vector, (s32)(value->unk394 * value->unk390), 0, 0);
                            s32 damage = target->unk5b0;

                            if (damage < 0)
                            {
                                damage = 0;
                            }

                            value->unk4c0 += damage;
                            s32 damage2 = target->unk5b4;

                            if (damage2 < 0)
                            {
                                damage2 = 0;
                            }

                            value->unk4c4 += damage2;
                        }
                    }
                }

                entry++;
            }

            if (!(func_002AEF40((BattlePartSet*)value->unk1f0) < 240.0f))
            {
                value->unk36c = 2;
            }

            break;
        case 2:
            if (!(func_002AEF40((BattlePartSet*)value->unk1f0) < 340.0f))
            {
                value->unk36c = 3;
                void* value3382 = value->unk338;

                if (!func_00291010((BattleActor*)value3382) && !func_00290FD0((const BattleObjectB84*)value3382))
                {
                    func_0029EAA0((Battle29EAA0Object2*)value3382, -value->unk4c0, 1, 0, 0);
                    func_0029E4C0((Battle29E4C0Object3*)value3382, -value->unk4c4, 1, 0, 0);
                    void* position2 = &value->unk60;
 void* rotation = value->unk90;
data.unk1c = 0;
                    data.unk18 = 0;
                    data.unk10 = 0;
                    data.unk14 = 0;
                    data.unk30 = 0;
                    data.unk00 = 0;
                    data.unk04 = value->unk4b8;
                    data.unk08 = value->unk4bc;
                    data.unk0c = (s32)position2;
                    data.unk14 = (s32)rotation;
                    data.unk20 = (s32)value->unk338;
                    data.unk24 = value->unk334;
                    Battle3925E0Object6* target5 = (Battle3925E0Object6*)(s32)func_003AC3F0((Battle3AC3F0Object5*)&data);

                    if (target5 != 0)
                    {
                        target5->unk3a5 = 1;
                        target5->unk3a6 = 0;
                        target5->unk3a7 = 0;
                    }
                }
            }

            break;
        default:
            Battle3925E0Object4* target2 = value->unk470;
            bool done = false;

            if (target2 != 0)
            {
                if (target2->func_slot18() == 0)
                {
                    if (value->unk470 != 0)
                    {
                        value->unk470->func_slot08(1);
                    }

                    value->unk470 = 0;
                    done = true;
                }
            }
            else
            {
                done = 1;
            }

            if (func_002AEF10((BattlePartSet*)value->unk1f0) && done)
            {
                func_003B23C0((BattleClass16C860*)value);
            }

            break;
    }

    value->unk368 += D_1B6688;
}

struct Battle392BE0Object4
{
    u8 unk00[0x338];
    void* unk338;
    u8 unk33c[0x138];
    u8 unk474[64];
    s32 unk4b4;
};

struct Battle392BE0Object
{
    s32 unk00;
    s32 unk04;
};

static inline s32 collect_side(Battle392BE0Object4* self, bool state)
{
    Battle392BE0Object* entry = (Battle392BE0Object*)self->unk474;
    s32 count = 0;
    s32 i;
    BattleData_18_70* target2 = D_1B6468->unk18->unk70;

    for (i = 0; i < 11; i++)
    {
        void* actor = (void*)(&target2->unk78)[i];

        if (actor != 0 && state == (func_0028FDF0((BattleActor*)actor, self->unk338) & 0xFF))
        {
            entry->unk00 = (s32)actor;
            count++;
            entry->unk04 = 0;
            entry++;
        }
    }

    return count;
}

s32 func_00392BE0(Battle392BE0Object4* self, void* object, s32 value, s32 value2, s32 value3)
{
    if (!(func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) & 0xFF))
    {
        return 0;
    }

    self->unk4b4 = collect_side(self, (func_0028FDF0((BattleActor*)self->unk338, self->unk338) & 0xFF) == 0);
    return 1;
}

struct Battle392CD0ObjectBase
{
    u8 unk00[0xC];
};

class Battle392CD0Object : public Battle392CD0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

BattleClass16C860::~BattleClass16C860()
{
    Battle392CD0Object* target = (Battle392CD0Object*)unk470;

    if (target != 0)
    {
        target->func_slot08(1);
    }

    unk470 = 0;
}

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

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00392D90(BattleScript* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    bool state;
    s32 result2;
    Battle392D90Object* target = (Battle392D90Object*)new (0) BattleClass16C860;

    if (target != 0)
    {
        target->unk334 = (s32)self->unk58[0];
        target->unk338 = self->unk54;
        ((Battle392D90Object2*)&target->unk290)->func_slot2C();
        target->unk358 = 0;
        target->unk35c = 0xF;
        state++;
        target->unk60 = vector = self->unk54->position;
        target->unk90 = vector2 = self->unk54->rotation;
        target->unk458 = 0;

        if (target->func_slot54(func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 1), 0, 0) & 0xFF)
        {
            result2 = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target, 1, 2);

            if (result2 >= 0)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    target->unk394 = from_sixteenths(self->unk54->func_slotC8());
                }

                func_003B2F80((Battle3B2F80Object*)target, 0, func_001F24C0(&self->unkd8, 2), func_001F24C0(&self->unkd8, 3));
                s32 result = func_001F24C0(&self->unkd8, 5);
                target->unk4b8 = func_001F24C0(&self->unkd8, 4);
                target->unk4bc = result;
                target->unk290 = 2;
                target->unk294 = result2;
                target->unk298 = 3;
                target->unk29c = 0;
                state = 0;
            }
        }

        if (state)
        {
            target->func_slot10();
            FlushCache(0);
        }
    }

    if (self->unkd6_bits.bit3 == 0)
    {
        self->unk48 = (BattleClass15EF20*)(s32)func_003ACF40(self->unk54, (void*)func_001F24C0(&self->unkd8, 6));
    }
}

void func_00392D90(BattleScript* self);

void func_00393010(BattleScript* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                if (self->unkd6_bits.bit3 == 0)
                {
                    func_00386250((Battle386250Object6*)self, 0, 6.0f);
                }

                func_00392D90(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 360.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_12;
                    }
                }
                else
                {
                block_12:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 570.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

struct Battle393170Object
{
    u8 unk00[0x290];
    u8 unk290[212];
    float unk364;
};

void func_00393170(Battle393170Object* self)
{
    if (self->unk364 == 0.0f)
    {
        func_003B5E00(self->unk290);
        func_003B4180((Battle3B4180Object3*)self->unk290);
    }

    self->unk364 += g_frame_ticks;
}

struct Battle3931C0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

void func_003931C0(BattleClass16C8C0* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (has_missing_bits(target->unk02, self->unk2a4) || target->unk01 >= 9)
    {
        return;
    }

    self->position = ((Battle3931C0Object4*)self->unk334)->unk60;

    if (!func_002AEF10(&self->part_set))
    {
        func_003B2750((Battle3B2750Object11*)self);

        if (!!func_002AEF10(&self->part_set))
        {
            func_003B5E00(((u8*)&self->unk290));
        }
    }
    else if (!func_003B5CC0((Battle3B5CC0Object7*)&self->unk290))
    {
        self->unk39d = 1;
    }

    self->unk368 += D_1B6688;
}

struct Battle3932A0Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[1];
};

s32 func_003932A0(Battle3932A0Object* self, void* object, s32 value, s32 value2, s32 value3)
{
    FieldVec4A vector;

    if (!(func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) & 0xFF))
    {
        return 0;
    }

    func_003B5900((Battle3B5900Object2*)self->unk290, (Battle3B5900Object3*)&vector, 2);
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C8C0::~BattleClass16C8C0()
{
}

void func_003933A0(BattleScript* self)
{
    for (s32 i = 0; i < self->unkcc; i++)
    {
        BattleModelObject* value58 = self->unk58[i];
        BattleClass16C8C0* effect = new (0) BattleClass16C8C0;

        if (effect != 0)
        {
            effect->unk334 = value58;
            effect->unk338 = (void*)self->unk54;
            static_cast<BattleEffectOwner&>(*effect).owner_slot2C();
            effect->unk358 = 0;
            effect->unk35c = 0x13;
            bool state = true;

            if (effect->func_slot30((void*)func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 1), 0, 0) & 0xFF)
            {
                s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, effect, 1, 2);

                if (result >= 0)
                {
                    self->unke0[i].slot = result;
                    state = false;
                    self->unke0[i].pool = 2;
                }
            }

            if (state)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->unke0[i].object = (BattleEffect*)effect;
        func_00298760((void*)self->unk54, value58, &value58->position, 0, 0x13, 0, 0x100, 0, 0);
    }

    self->unk48 = func_003ACF40((void*)self->unk54, (void*)func_001F24C0(&self->unkd8, 2));
}

void func_003933A0(BattleScript* self);

void func_00393590(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                func_003933A0(self);
                self->unk14 = 1;
                break;
            case 1:
                s32 state = 1;
                state &= 0xFF;

                for (s32 i = 0; i < self->unkcc; i++)
                {
                    BattleEffect* target = self->unke0[i].object;

                    if (target != 0)
                    {
                        if (target->unk39d != 0)
                        {
                            func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[i].pool, self->unke0[i].slot);
                            self->unke0[i].object = 0;
                        }
                        else
                        {
                            state = 0;
                        }
                    }
                }

                if (state != 0)
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

struct Battle393750Object;

struct Battle393750Object2
{
    u8 unk00[0x290];
    u8 unk290[212];
    float unk364;
    u8 unk368[0xF8];
    Battle393750Object* unk460;
};

struct Battle393750Object
{
    u8 unk00[0xA56];
    s8 unka56;
};

void func_00393750(Battle393750Object2* self)
{
    func_003B5E00(self->unk290);

    if (self->unk364 == 0.0f)
    {
        func_003B4180((Battle3B4180Object3*)self->unk290);
        Battle393750Object* target = self->unk460;

        if (target != 0)
        {
            target->unka56 = 1;
            self->unk460 = 0;
        }
    }

    self->unk364 += g_frame_ticks;
}

struct Battle3937C0Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x8];
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    u8 unk70[0x10];
    float unk80;
    float unk84;
    float unk88;
    u8 unk8c[0x8];
    s32 unk94;
};

struct Battle3937C0Object3
{
    u8 unk00[0x520];
    float unk520;
};

void func_003937C0(BattleClass16C920* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    void* value460 = self->unk460;

    if (value460 != 0)
    {
        s32 result = func_0039FF00((Battle39FF00Object2*)value460);

        if (result >= 0)
        {
            func_0039FE30((Battle39FE30Object2*)value460, result);
            func_0039FE30((Battle39FE30Object2*)value460, result);
            Battle3937C0Object* target = (Battle3937C0Object*)func_0039FE80((Battle39FE80Object2*)value460, result);
            Battle3937C0Object* second = target;
            second = (Battle3937C0Object*)((u8*)second + 0x50);
            float scale = ((Battle3937C0Object3*)self->unk334)->unk520 - 50.0f;
            scale = ee_max(scale, 1.0f);
            target->unk30 = -100.0f;
            target->unk34 = -30.0f;
            target->unk38 = 30.0f + scale;
            target->unk44 = 0x20808080;
            second->unk30 = -100.0f;
            second->unk34 = -30.0f;
            second->unk38 = scale;
            second->unk44 = 0x20808080;
            clear_vector((LibVector4*)&vector);
            float scale2 = 500.0f;
            vector.y = scale2;
            clear_vector((LibVector4*)&vector2);
            vector.x = scale2;
            vector2.x = vector2.y = 200.0f;
            target->unk00 = vector;
            target->unk10 = vector2;
            second->unk00 = vector;
            second->unk10 = vector2;
            func_0039FF50((Battle39FF50Object3*)value460, result);
        }
    }
}

struct Battle393910Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle393910Object
{
    u8 unk00[0x24];
    float unk24;
};

struct Battle393910Object2
{
    u8 unk00[0xA56];
    s8 unka56;
};

void func_002AE780(void* object, s32 value, s32 value2, float amount);

void func_003937C0(BattleClass16C920* self);

void func_00393910(BattleClass16C920* self)
{
    u8 value2a4 = self->unk2a4;
    BattleData_68* target3 = D_1B6468->unk68;

    if (has_missing_bits(target3->unk02, value2a4) || target3->unk01 >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    u8 value36c = self->unk36c;

    switch (value36c)
    {
        case 0:
            if (D_1B6468->unk68->unk01 >= 6)
            {
                self->unk36c = value36c + 1;
            }
            else
            {
                func_002AE780((void*)self, 0, 0, 1.0f);

                if (!(self->unk368 < 8.0f))
                {
                    func_003937C0(self);
                    self->unk368 = 0.0f;
                }

                if (!func_002AEF10(&self->part_set))
                {
                    FieldVec4A vector = ((Battle393910Object4*)self->unk334)->unk60;
                    Battle393910Object* target = (Battle393910Object*)func_003B5C90((u8*)&self->unk290, 0);

                    if (target != 0)
                    {
                        vector.y += target->unk24;
                    }

                    self->position = vector;
                }
                else
                {
                    func_003B5E00(&self->unk290);
                    self->unk36c++;
                    Battle393910Object2* target2 = (Battle393910Object2*)self->unk460;

                    if (target2 != 0)
                    {
                        target2->unka56 = 1;
                        self->unk460 = 0;
                    }
                }
            }

            break;
        case 1:
            if (!func_003B5CC0((Battle3B5CC0Object7*)&self->unk290))
            {
                self->unk39d = 1;
            }

            break;
    }

    self->unk368 += g_frame_ticks;
}

class Battle393AA0Object;
struct Battle393AA0Object5;

struct Battle393AA0Object2
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x6B];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[164];
    Battle393AA0Object5* unk334;
    u8 unk338[0x128];
    Battle393AA0Object* unk460;
};

class Battle393AA0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x119];
    s8 unk949;
};

struct Battle393AA0Object6
{
    u8 unk00[0x1E0];
    s32 unk1e0;
    s32 unk1e4;
};

struct Battle393AA0Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle39B100Object;

void func_0039B100(Battle39B100Object* self, s32 value, s32 value2, s32 value3, s8 value4);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
s32 func_00393AA0(Battle393AA0Object2* self, void* object, s32 value, s32 value2, s32 value3)
{
    BattleIndexedData data;
    LibChunkData data2;
    FieldVec4A vector;
    FieldVec4A vector2;
    bool state;
    s32 result;

    if (func_003B31B0((Battle3B31B0Object2*)self, object, value, value2, value3) == 0)
    {
        return 0;
    }

    self->unkeb = 0;
    func_003B5900((Battle3B5900Object2*)self->unk290, (Battle3B5900Object3*)&vector2, 2);
    self->unk70 = vector2;
    Battle393AA0Object* target = (Battle393AA0Object*)operator new(0xA60, 0);

    if (target != 0)
    {
        target = (Battle393AA0Object*)func_003A1AD0((Battle3A1AD0Object*)target);
    }

    if (target != 0)
    {
        state = 0;

        if (func_003A16D0((Battle3A16D0Object3*)target, 3) != 0)
        {
            result = func_003AF360(D_1B6468->unk18->unke4);
            func_001F2520((CachedDescriptorF2520*)&data, (DescriptorF2520*)D_1B6468->unk68->unk84);
            (&data2)->func_00456D60((LibResourceChunkHeader*)func_001F24C0(&data, 3));
            func_0039B100((Battle39B100Object*)target, result, ((Battle393AA0Object6*)data2.data)->unk1e0, ((Battle393AA0Object6*)data2.data)->unk1e4, 4);
            vector = self->unk334->unk60;
            vector.y -= 0.5f * self->unk334->unk698;
            target->func_slot20(&vector);
            target->unk949 = 1;
            target->unk828 = 0;
            target->unk82c = 0;

            if (target->func_slot108() != 0)
            {
                s32 result2 = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target, 0, 2);

                if (result2 >= 0)
                {
                    state = 1;
                    target->unk820 = 2;
                    target->unk824 = result2;
                    self->unk460 = target;
                }
            }
        }

        if (!state)
        {
            target->func_slot10();
            FlushCache(0);
        }
    }

    return 1;
}
#pragma pop

/** @brief Destroy the object. */
BattleClass16C920::~BattleClass16C920()
{
}

struct Battle393D20Object7
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

void func_00393D20(BattleScript* self)
{
    for (s32 i = 0; i < self->unkcc; i++)
    {
        BattleModelObject* value58 = self->unk58[i];
        FieldVec4A position = ((Battle393D20Object7*)value58->sound_emitter)->unk20;
        BattleClass16C920* effect = new (0) BattleClass16C920;

        if (effect != 0)
        {
            effect->unk334 = value58;
            effect->unk338 = (void*)self->unk54;
            static_cast<BattleEffectOwner&>(*effect).owner_slot2C();
            effect->unk358 = 0;
            effect->unk35c = 0x17;
            bool state = true;
            effect->position = position;
            effect->unk458[0] = 0;

            if (effect->func_slot30((void*)func_001F24C0(&self->unkd8, 0), func_001F24C0(&self->unkd8, 1), 0, 0) & 0xFF)
            {
                s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, effect, 1, 2);

                if (result >= 0)
                {
                    self->unke0[i].slot = result;
                    state = false;
                    self->unke0[i].pool = 2;
                }
            }

            if (state)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->unke0[i].object = (BattleEffect*)effect;
        func_00298760((void*)self->unk54, value58, &position, 0, 0x17, 0, 0x100, 0, 0);
    }

    self->unk48 = func_003ACF40((void*)self->unk54, (void*)func_001F24C0(&self->unkd8, 2));
}

void func_00393D20(BattleScript* self);

void func_00393F30(BattleScript* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                func_00393D20(self);
                self->unk14 = 1;
                break;
            case 1:
                s32 state = 1;
                state &= 0xFF;

                for (s32 i = 0; i < self->unkcc; i++)
                {
                    BattleEffect* target = self->unke0[i].object;

                    if (target != 0)
                    {
                        if (target->unk39d != 0)
                        {
                            func_002440D0((Battle2440D0Object3*)D_1B6468->unk18->unkb4, self->unke0[i].pool, self->unke0[i].slot);
                            self->unke0[i].object = 0;
                        }
                        else
                        {
                            state = 0;
                        }
                    }
                }

                if (state != 0)
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float scale = self->unk18 + g_frame_ticks;
            self->unk18 = scale;

            if (!(scale < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }
        }
    }
}

void func_003940F0(void* object)
{
    func_003B5E00((u8*)object + 0xD0);
    ((u8*)object)[0x1AC] = 2;
}

struct Battle394120Object8;
class Battle394120Object7;

struct Battle394120Object4
{
    u8 unk00[0x60];
    u8 unk60[112];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0x8F];
    BattleActor* unk174;
    void* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x8];
    float unk1a8;
    u8 unk1ac;
    u8 unk1ad[0x30];
    s8 unk1dd;
    u8 unk1de[0x42];
    BattleActor* unk220[11];
    s32 unk24c;
    Battle394120Object7* unk250;
    u8 unk254[0x4];
    Battle394120Object8* unk258;
    float unk25c;
};

struct Battle394120Object8
{
    u8 unk00[0x22C];
    float unk22c;
};

struct Battle394120Object2
{
    u8 unk00[0x78];
    BattleActor* unk78[1];
};

class Battle394120Object7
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

    virtual void func_slot5C(s32 value0, s32 value1);
};

static inline float height_of(const BattleActor* target)
{
    return target->unk698;
}

void func_00394120(Battle394120Object4* value)
{
    if (!has_missing_bits(D_1B6468->unk68->unk02, value->unke4))
    {
        func_003B3710((Battle3B3710Object4*)value);
        u8 value1ac = value->unk1ac;
        float scale2 = value->unk1a8;

        switch (value1ac)
        {
            case 0:
                float value25c = value->unk25c;
                float scale4 = 0.033333335f * (value25c * scale2);
                scale4 = ee_max(scale4, value25c);
                Battle394120Object8* target = value->unk258;
                target->unk22c = scale4;

                if (!(scale2 < 30.0f))
                {
                    value->unk1ac = 1;
                }

                break;
            case 1:
                s32 value24c = value->unk24c;
                s32 state = value->unk250 != 0;
                s32 state2 = func_0028FDF0(value->unk174, value->unk178) & 0xFF;
            Battle394120Object2* target2 = (Battle394120Object2*)value->unk174->owner;

                if (target2 != 0)
                {
                    float result = 1.0f - 2.0f * battle_random_fraction();
                    float result2 = 1.0f - 2.0f * battle_random_fraction();

                    for (s32 state4 = 0; state4 < 0xB; state4++)
                    {
                        bool state5 = 1;
                        BattleActor* target = target2->unk78[state4];
                        s32 state3 = 0;

                        while (state3 < value24c)
                        {
                            if (value->unk220[state3] == target)
                            {
                                state5 = 0;
                                break;
                            }

                            state3++;
                        }

                        if (target != 0 && !func_00291010(target) && !func_00290FD0((const BattleObjectB84*)target) && (state2 & 0xFF) == (func_0028FDF0(target, value->unk178) & 0xFF))
                        {
                            FieldVec4A* position = &target->position;
                            vu0_load_bounds_vf1_vf2(position, value->unk60);
                            vu0_sub_xyz_vf24_vf1_vf2_mul_xyz_vf24_vf24_vf24();
                            vu0_link_ones_vf25();
                            vu0_link_sum_start_vf24();
                            vu0_link_sum_finish_vf24();
                            vu0_link_sqrt_vf24();
                            vu0_link_wait_q();
                            vu0_addq_x_vf24_vf0_q();

                            if (vu0_read_vf24_x() <= 750.0f && state != 0)
                            {
                                if ((battle_random() & 0xFF) <= 0x55)
                                {
                                    FieldVec4A vector = *position;
                                    float scale = 1.5f * (float)target->unk520;
                                    vector.x += result * scale;
                                    vector.z += result2 * scale;
                                    vector.y -= 0.75f * height_of(target);
                                    value->unk250->func_slot5C((s32)&vector, 1);

                                    if (state5)
                                    {
                                        func_00298760(value->unk178, target, &vector, value->unk198, value->unk19c, 0, 0x100, 0, 0);
                                        value->unk220[value24c] = target;
                                        value->unk24c++;
                                    }
                                }
                            }
                        }
                    }
                }

                if (!(scale2 < 150.0f))
                {
                    scale2 = 0.0f;
                    value->unk1ac = 2;
                    func_003B5E00(value->unkd0);
                }

                break;
            case 2:
                float scale3 = value->unk25c * (1.0f - 0.008333334f * scale2);
                float scale5 = scale3;
                scale5 = ee_min(scale5, 0.0f);
                value->unk258->unk22c = scale5;

                if (!(scale2 < 120.0f))
                {
                    value->unk1dd = 1;
                    value->unk1ac++;
                }

                break;
            default:
                value->unk1dd = 1;
                break;
        }

        scale2 += D_1B6688;
        value->unk1a8 = scale2;
    }
}

struct Battle394640Object4;
struct Battle394640Object2;

class Battle394640Object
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

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
};

struct Battle394640Object3
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x104];
    Battle394640Object4* unk174;
    u8 unk178[0xD8];
    Battle394640Object* unk250;
    s32 unk254;
    Battle394640Object2* unk258;
    float unk25c;
};

struct Battle394640Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle394640Object2
{
    u8 unk00[0x22C];
    float unk22c;
};

extern u8 D_3E41F0[];

s32 func_004737E0(s32 value0, void* object1);

s32 func_00394640(void* object, void* object2, s32 value, s32 value2)
{
    Battle394640Object* target;
    Battle394640Object3* self = (Battle394640Object3*)object;

    if (func_003B3C00((Battle3B3C00Object2*)self, object2, value, value2) == 0)
    {
        return 0;
    }

    target = (Battle394640Object*)operator new(0x240, 0);

    if (target != 0)
    {
        target = (Battle394640Object*)func_0039DE90((Battle39DE90Object*)target);
    }

    if (target != 0)
    {
        bool state = true;

        if (target->func_slot50(self->unk254, 0, 0) & 0xFF)
        {
            s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target, 1, 0);

            if (result >= 0)
            {
                self->unk250 = target;
                state = 0;
                target->unkd0 = 0;
                target->unkd4 = result;
            }
        }

        if (state)
        {
            target->func_slot10();
            FlushCache(0);
        }
    }

    FieldVec4A vector = self->unk174->unk60;
    vector.y = func_003AD5A0(&vector);
    self->unk60 = vector;
    self->unk258 = (Battle394640Object2*)func_004737E0(self->unk50, D_3E41F0);
    self->unk25c = self->unk258->unk22c;
    self->unk258->unk22c = 0.0f;
    return 1;
}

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

BattleClass16C980::~BattleClass16C980()
{
    s32 value250 = (s32)unk250;

    if (value250 != 0)
    {
        ((Battle394790Object*)(value250 + 0xD0))->func_slot0C();
        unk250 = 0;
    }
}

class Battle394850Object;
struct Battle394850Object4
{
    u8 unk00[0x48];
    BattleClass15EF20* unk48;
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
    s32 unk58;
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

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00394850(Battle394850Object4* self)
{
    s32 value58 = self->unk58;
    Battle394850Object* target2 = (Battle394850Object*)new (0) BattleClass16C980;
    Battle394850Object* target3 = target2;

    if (target3 != 0)
    {
        target3->unk174 = value58;
        target3->unk178 = (s32)self->unk54;
        ((Battle394850Object2*)target3->unkd0)->func_slot2C();
        target3->unk198 = 0;
        target3->unk19c = 0x1C;
        bool state = 1;
        target3->unk254 = func_001F24C0((BattleIndexedData*)self->unkd8, 1);

        if (target3->func_slot50(func_001F24C0((BattleIndexedData*)self->unkd8, 0), 0, 0) & 0xFF)
        {
            s32 result = func_00243E90((Battle243E90Object3*)D_1B6468->unk18->unkb4, target3, 1, 2);

            if (result >= 0)
            {
                self->unke4 = result;
                self->unke6 = 2;
                state = 0;
            }
        }

        if (state)
        {
            target3->func_slot10();
            target3 = 0;
            FlushCache(0);
        }
    }

    self->unke0 = target3;
    self->unk48 = func_003ACF40(self->unk54, (void*)func_001F24C0((BattleIndexedData*)self->unkd8, 2));
    BattleClass15EF20* target = self->unk48;

    if (target != 0 && target3 != 0)
    {
        target->unk0c = (LibTransform*)target3->unk58;
        target->unk1fc = 0;
    }
}

struct Battle394A00Object2;
struct Battle394A00Object3Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle394A00Object3
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x3];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    u8 unk54[0x82];
    union
    {
        u8 unkd6;
        Battle394A00Object3Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x9];
    Battle394A00Object2* unke0;
    s16 unke4;
    s16 unke6;
};

struct Battle394A00Object2
{
    u8 unk00[0x1DD];
    u8 unk1dd;
};

struct Battle394850Object4;

void func_00394850(Battle394850Object4* self);

static inline u8 is_finished(const Battle394A00Object2* object)
{
    if (object != 0)
    {
        return object->unk1dd;
    }

    return 1;
}

void func_00394A00(Battle394A00Object3* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {

        switch (self->unk14)
        {
            case 0:
                func_00386250((Battle386250Object6*)self, 0, 1.0f);
                func_00394850((Battle394850Object4*)self);
                self->unk14 = 1;
                break;
            case 1:
                if (is_finished(self->unke0))
                {
                    self->unk14 = 2;

                    if (self->unke0 != 0)
                    {
                        func_002440D0((Battle2440D0Object3*)(D_1B6468->unk18->unkb4), self->unke6, self->unke4);
                        self->unke0 = 0;
                    }
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float scale = self->unk18;
            scale += D_1B6688;

            if (!(scale < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = scale;
        }
    }
}

void* func_00394B70(void* object, s16 count)
{
    AllocationOwner00394B70* receiver = (AllocationOwner00394B70*)object;

    if (receiver != 0) {
        receiver->vtable = D_16BAE0;

        if (receiver != 0) {
            receiver->vtable = D_16BB00;

            if (receiver->allocation != 0) {
                operator delete[]((u8*)receiver->allocation - 0x10);
            }

            receiver->allocation = 0;
        }

        if (count > 0) {
            operator delete(object);
        }
    }

    return object;
}

void* func_00394C00(BattleClass16BAE0* self)
{
    LibTransform* target = (LibTransform*)self->unk50;

    if (!target->matrix_ready)
    {
        target->update_transform_matrix();
    }

    BattleModelObject* target2 = (BattleModelObject*)self->unk50;
    self->unk60.x = target2->rotation.w;
    self->unk60.y = target2->unka0.w;
    self->unk60.z = target2->unkb0.w;
    self->unk60.w = 1.0f;
    return &self->unk60.x;
}

float func_00394C70(void* object)
{
    return 1.0f;
}

struct Battle394C80Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x34];
};

struct Battle394C80Object2
{
    u8 unk00[0x920];
    Battle394C80Object* unk920;
};

struct Battle396210Object;

void* func_00396210(Battle396210Object* self, void* object);

struct Battle394C80ObjectInit : Battle394C80Object
{
    Battle394C80ObjectInit(Battle394C80Object2* self)
    {
        func_00396210((Battle396210Object*)this, self);
    }

    ~Battle394C80ObjectInit();
};

struct Battle394C80ObjectMade : Battle394C80ObjectInit
{
    Battle394C80ObjectMade(Battle394C80Object2* self) : Battle394C80ObjectInit(self)
    {
        unk00 = (s32)D_16BC70;
        unk0f = 130;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00394C80(Battle394C80Object2* self)
{
    Battle394C80Object* target = new (0) Battle394C80ObjectMade(self);

    self->unk920 = target;
}

void* func_00394CE0(void* object, s16 count)
{
    if (object != 0) {
        *(void**)object = D_16DFE0;

        if (object != 0) {
            *(void**)object = D_16BC50;

            if (object != 0) {
                *(void**)object = D_15D380;
                func_4A8E30(object, 0);
            }
        }

        if (count > 0) {
            operator delete(object);
        }
    }

    return object;
}

s32 func_00394D60(void* object)
{
    return 0;
}

void* func_00394D90(void* object, s16 count)
{
    if (object != 0) {
        *(void**)object = D_16BC50;

        if (object != 0) {
            *(void**)object = D_15D380;
            func_4A8E30(object, 0);
        }

        if (count > 0) {
            operator delete(object);
        }
    }

    return object;
}

void* func_00394E00(void* object, s16 count)
{
    if (object != 0) {
        *(void**)object = D_16BC70;

        if (object != 0) {
            *(void**)object = D_16DFE0;

            if (object != 0) {
                *(void**)object = D_16BC50;

                if (object != 0) {
                    *(void**)object = D_15D380;
                    func_4A8E30(object, 0);
                }
            }
        }

        if (count > 0) {
            operator delete(object);
        }
    }

    return object;
}

void func_00394E90(void* object)
{
}

s32 func_00394EA0(void* object)
{
    return 1;
}

s32 func_00394EB0(void* object)
{
    return 5;
}

s32 func_00394EC0(void* object)
{
    return 1;
}

// TODO: These look like compiler this-adjusting thunks written out by hand. With C++ exceptions on they get a
// stack frame instead of the original tail jump, so they only match with exceptions off.
#pragma exceptions off

/** Return func_00391CC0's result for the adjusted object and count. */
void* func_00394F60(void* object, s16 count)
{
    return func_00391CC0((Battle391CC0Object2*)((u8*)object - 0x290), count);
}

/** Return func_0038BFD0's result for the adjusted object and count. */
void* func_00394FF0(void* object, s16 count)
{
    return func_0038BFD0((Battle38BFD0Object*)((u8*)object - 0x290), count);
}

/** Return func_0038BFD0's result for the adjusted object and count. */
void* func_00395000(void* object, s16 count)
{
    return func_0038BFD0((Battle38BFD0Object*)((u8*)object - 0x460), count);
}

/** Return func_0038ACD0's result for the adjusted object and count. */
void* func_00395010(void* object, s16 count)
{
    return func_0038ACD0((Battle38ACD0Object*)((u8*)object - 0x290), count);
}

/** Return func_0038ACD0's result for the adjusted object and count. */
void* func_00395020(void* object, s16 count)
{
    return func_0038ACD0((Battle38ACD0Object*)((u8*)object - 0x460), count);
}

/** Return func_0026F900's result for the adjusted object and count. */
void* func_003951A0(void* object, s16 count)
{
    return func_0026F900((Battle26F900Object*)((u8*)object - 0x290), count);
}

/** Return func_00375600's result for the adjusted object and count. */
void* func_003951D0(void* object, s16 count)
{
    return func_00375600((Battle375600Object*)((u8*)object - 0x290), count);
}

/** Return func_00375980's result for the adjusted object and count. */
void* func_003951E0(void* object, s16 count)
{
    return func_00375980((Battle375980Object*)((u8*)object - 0x290), count);
}

/** Call func_003766F0 with the adjusted object and source object. */
void func_003951F0(void* object, void* source)
{
    func_003766F0((u8*)object - 0x480, source);
}

/** Return func_00374BB0's result for the adjusted object and count. */
void* func_00395210(void* object, s16 count)
{
    return func_00374BB0((Battle374BB0Object*)((u8*)object - 0x290), count);
}

/** Call func_00375F30 with the adjusted object and source object. */
void func_00395220(void* object, void* source)
{
    func_00375F30((Battle376050Object7*)((u8*)object - 0x480), source);
}
