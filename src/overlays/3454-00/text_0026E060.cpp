#include "include_asm.h"
#include "overlays/3454-00/text_0026E060.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/character.h"
#include "overlays/3454-00/battle_data.h"
#include "ee.h"
#include "overlays/lib/vector.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/object.h"
#include "main/main.h"
#include "overlays/lib/shape.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/3454-00/battle_objects.h"
#include "main/utility.h"
#include "overlays/lib/quaternion.h"

void func_002AE610(void* object);

s32 func_002AB490(void* object);

s32 func_00291A40(void* object);

u8 func_0029F6A0(void* object0);

float func_002A0720(void* object0, s32 value1);

struct ByteGetterOwnertext_0026E060
{
    u8 unk00[0xCD2];
    u8 unkcd2;
    u8 unkcd3;
    u8 unkcd4[0x2];
    u8 unkcd6;
};

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0026E060);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0026E1D0);

struct Battle26E380Object;
struct Battle26E380Object3;

struct Battle26E380Object2
{
    Battle26E380Object3* unk00;
    Battle26E380Object* unk04;
    s32 unk08;
};

struct Battle26E380Object
{
    s32 unk00[1];
};

struct Battle26E380Object3
{
    u8 unk00[0x50];
    s32 unk50;
};

void* operator new[](u32 size, s32 value);

s32 func_0026E380(Battle26E380Object2* self)
{
    self->unk04 = (Battle26E380Object*)operator new[](0x30, 0);

    if (self->unk04 == 0)
    {
        return 0;
    }

    self->unk08 = 0;
    void* value50 = (void*)self->unk00->unk50;
    void* result = ((LibScene*)value50)->func_00473040(0);
    s32 state = 0;

    if (result != 0)
    {
    loop_4:
        state++;

        if (state < 0xD)
        {
            self->unk04->unk00[self->unk08] = (s32)result;
            self->unk08++;
            result = ((LibScene*)value50)->func_00472DA0(result);

            if (result != 0)
            {
                goto loop_4;
            }
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0026E450);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0026E5D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0026E960);

struct Battle26EBB0Object
{
    s32 unk00;
    u8 unk04[0x8C];
    s32 unk90;
    u8 unk94[0x18];
    s32 unkac;
};

extern u8 D_15F3E0[];
extern u8 D_15F454[];
extern u8 D_15F464[];

struct Battle26DD20Object2;

void* func_0026DD20(Battle26DD20Object2* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0026EBB0(Battle26EBB0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F3E0;
        self->unk90 = (s32)D_15F454;
        self->unkac = (s32)D_15F464;
        func_0026DD20((Battle26DD20Object2*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle26EC30Object2;

struct Battle26EC30Object
{
    u8 unk00[0x520];
    float unk520;
    u8 unk524[0x660];
    Battle26EC30Object2* unkb84;
};

struct Battle26EC30Object2
{
    s16 unk00;
};

s32 func_0026EC30(Battle26EC30Object* self)
{
    s32 state;
    float value520;
    s32 state2;
    state = self->unkb84->unk00;
    value520 = self->unk520;

    switch (state)
    {
        case 0x205:
            return 4;
        case 0x17:
        case 210:
        case 0xD3:
        case 0xD4:
        case 0xD5:
        case 0x23:
        case 0x10A:
        case 0x10B:
        case 0x10C:
        case 0x10D:
            return 3;
        case 0x53:
        case 470:
        case 0x1D7:
        case 0x1D8:
        case 0x1D9:
        case 0x56:
        case 0x1E2:
        case 0x1E3:
        case 0x1E4:
        case 0x1E5:
        case 0x1A:
        case 0xDE:
        case 0xDF:
        case 0xE0:
        case 0xE1:
            return 1;
        default:
            if (!(value520 <= 210.0f))
            {
                return 0;
            }

            if (!(value520 <= 140.0f))
            {
                return 1;
            }

            if (value520 > 66.0f)
            {
                state2 = 2;
            }
            else
            {
                state2 = 3;
            }

            return state2;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0026EDD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0026F0F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0026F220);

struct Battle26F900Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x1BC];
    u8 unk290[24];
    s32 unk2a8;
};

extern u8 D_16BE80[];
extern u8 D_16BEA4[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void* func_003B5F70(void* object, s16 value);

extern u8 D_15F9B0[];
struct Battle2B0020Object2;

void* func_002B0020(Battle2B0020Object2* self, s16 value);

void func_00142C10(s32 value0, void* object1);

extern u8 D_15F5F0[];

class BattleModelObject;

void func_00271050(BattleModelObject* self);

extern u8 D_15EEF0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0026F900(Battle26F900Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BE80;
        self->unk2a8 = (s32)D_16BEA4;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0026FA20);

void func_0026FB30(void* object)
{
    func_002AE610(object);
}

void func_0026FB50(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0026FB60);

class Battle26FE50Object;

struct Battle26FE50Object3
{
    u8 unk00[0x80];
};

struct Battle26FE50Object2
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x234];
    Battle26FE50Object* unk290;
    u8 unk294[0x60];
    s32 unk2f4;
    u8 unk2f8[0xAC];
    s32 unk3a4;
    u8 unk3a8[0x78];
    Battle26FE50Object3 unk420[2];
    u8 unk520[0x8];
    void* unk528;
};

struct Battle26FE50ObjectBase
{
    s32 unk00;
    s32 unk04;
    s8 unk08;
    u8 unk09[0x3];
};

class Battle26FE50Object : public Battle26FE50ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

void operator delete(void* object);

extern u8 D_15EF10[];

void func_0026FF90(s32 value0, void* object1, void* object2);

void func_00250050(void* object0, void* object1, s32 value2);

void func_0026FB60(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_0026FE50(Battle26FE50Object2* self, void* object, s32 value)
{
    if (object != 0)
    {
        if (object != 0)
        {
            if (self->unk290 != 0)
            {
                operator delete(self->unk528);
                self->unk528 = 0;
                Battle26FE50Object* target = self->unk290;

                if (target != 0)
                {
                    target->func_slot08(1);
                }

                self->unk290 = 0;
            }

            Battle26FE50Object* target2 = (Battle26FE50Object*)operator new(0x10, 0);

            if (target2 != 0)
            {
                *(s32*)((u8*)target2 + 0xC) = (s32)D_15EF10;
                target2->unk08 = 0;
                target2->unk04 = 0;
                target2->unk00 = 0;
            }

            self->unk290 = target2;
            bind_shape_resource((FieldShapeResource*)self->unk290, object);
            bind_shape_transforms((FieldShapeResource*)self->unk290, (LibScene*)self->unk50);

            if (value != 0)
            {
                self->unk528 = (void*)value;
            }

            self->unk2f4 = self->unk58;
            self->unk3a4 = self->unk58;
        }

        s32 state = self->unk290->unk00;

        for (s32 i = 0; i < 2; i++)
        {
            func_0026FF90((s32)&self->unk420[i], (void*)(state + 0x10), (void*)(state + 0x20));
            func_00250050(&self->unk420[i], self, i);
        }

        func_0026FB60(self);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0026FF90);

class Battle2700B0Object;

struct Battle2700B0Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x1BC];
    Battle2700B0Object* unk290;
    u8 unk294[4];
    void* unk298;
    u8 unk29c;
    u8 unk29d[0x3];
    s32 unk2a0;
    u8 unk2a4[4];
    void* unk2a8;
    u8 unk2ac;
    u8 unk2ad[0x3];
    s32 unk2b0;
    u8 unk2b4[0x274];
    void* unk528;
};

struct Battle2700B0ObjectBase
{
    u8 unk00[0xC];
};

class Battle2700B0Object : public Battle2700B0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_15F5C0[];

void operator delete(void* object);

extern u8 D_15EF10[];
extern u8 D_15F9B0[];

void* func_002B0020(Battle2B0020Object2* self, s16 value);

void func_00142C10(s32 value0, void* object1);

extern u8 D_15F5F0[];

void func_00271050(BattleModelObject* self);

extern u8 D_15EEF0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002700B0(Battle2700B0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F5C0;
        operator delete(self->unk528);
        self->unk528 = 0;
        Battle2700B0Object* target = self->unk290;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        self->unk290 = 0;

        if (self->unk2a4 != 0)
        {
            self->unk2b0 = (s32)D_15EF10;

            if (self->unk2ac == 0)
            {
                operator delete(self->unk2a8);
            }
        }

        if (self->unk294 != 0)
        {
            self->unk2a0 = (s32)D_15EF10;

            if (self->unk29c == 0)
            {
                operator delete(self->unk298);
            }
        }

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00270220);

class Battle2703A0Object;

class Battle2703A0Object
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

    virtual void func_slot34(s32 value0);

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44(s32 value0);

};

void func_002703A0(BattleModelObject* self)
{
    if (self->model != 0)
    {
        Battle2703A0Object* target = (Battle2703A0Object*)self->sound_emitter;

        if (target != 0)
        {
            target->func_slot34((s32)&self->rotation);
            ((Battle2703A0Object*)self->sound_emitter)->func_slot44((s32)&self->unk70);
            ((Battle2703A0Object*)self->sound_emitter)->func_slot20((s32)&self->position);
        }
    }
}

struct Battle270410Object
{
    u8 unk00[0x50];
    s32 unk50;
};

void func_00270410(Battle270410Object* self, s32 value)
{
    void* value50 = (void*)self->unk50;

    if (value50 != 0)
    {
        lib_scene_set_fog((LibEntryManager*)value50, value != 0, 0);
    }
}

void func_00270440(BattleEffectBody* self, u32 value)
{
    if (self->model != 0)
    {
        self->unk55 = value;
        lib_scene_set_hidden((LibEntryManager*)self->model, (value & 0xFF) != 1 != 0);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00270480);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_002705C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00270810);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_002709E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00270B40);

void func_00270F80(void* object)
{
}

struct Battle270F90Object;

struct Battle270F90Object2
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x34];
    Battle270F90Object* unk50;
};

struct Battle270F90Object
{
    s32 unk00;
    u8 unk04[0xAC];
    s8 unkb0;
    s8 unkb1;
    s8 unkb2;
};

void func_004793A0(void* object0);

extern u8 D_15E450[];

struct Battle270F90ObjectInit : Battle270F90Object
{
    Battle270F90ObjectInit()
    {
        func_004793A0(this);
    }

    ~Battle270F90ObjectInit();
};

struct Battle270F90ObjectMade : Battle270F90ObjectInit
{
    Battle270F90ObjectMade()
    {
        unk00 = (s32)D_15E450;
        unkb0 = 0;
        unkb1 = 0;
        unkb2 = 0;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00270F90(Battle270F90Object2* self, void* object, s32 value)
{
    if (self->unk50 == 0)
    {
        Battle270F90Object* target = new (0) Battle270F90ObjectMade;

        self->unk50 = target;
    }

    if (value == 0)
    {
        lib_scene_load_data((LibEntryManager*)self->unk50, (struct ResidentResourceHeader*)object);
        self->unk18 = 0;
        return;
    }

    lib_scene_use_data((LibEntryManager*)self->unk50, (u8*)object);
    self->unk18 = (s32)object;
}

class Battle271050Object;

class Battle271050Object
{
public:
    virtual void func_slot08(s32 value0);
};

void func_00271050(BattleModelObject* self)
{
    if (self->model_registered != 0)
    {
        self->model_registered = 0;
        ((LibScene*)self->model)->lib_update_renderable_entries();
    }

    Battle271050Object* target = (Battle271050Object*)self->model;

    if (target != 0)
    {
        target->func_slot08(1);
    }

    self->model = 0;
}

struct Battle2710B0Object
{
    s32 unk00;
};

extern u8 D_15F5F0[];

void func_00271050(BattleModelObject* self);

extern u8 D_15EEF0[];

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002710B0(void* object, s16 value)
{
    Battle2710B0Object* self = (Battle2710B0Object*)object;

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

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle271160Object;

struct Battle271160Object2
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
    u8 unk1c[0x4];
    FieldVec4A unk20;
    FieldVec4A unk30;
    FieldVec4A unk40;
    Battle271160Object* unk50;
    s8 unk54;
    s8 unk55;
    s8 unk56;
    u8 unk57[0x1];
    s32 unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    FieldVec4A unkb0;
    s8 unkc0;
    s8 unkc1;
};

struct Battle271160Object
{
    s32 unk00;
    u8 unk04[0xAC];
    s8 unkb0;
    s8 unkb1;
    s8 unkb2;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15EEF0[];
extern u8 D_15F5F0[];

void func_004793A0(void* object0);

extern u8 D_15E450[];

struct Battle271160ObjectInit : Battle271160Object
{
    Battle271160ObjectInit()
    {
        func_004793A0(this);
    }

    ~Battle271160ObjectInit();
};

struct Battle271160ObjectMade : Battle271160ObjectInit
{
    Battle271160ObjectMade()
    {
        unk00 = (s32)D_15E450;
        unkb0 = 0;
        unkb1 = 0;
        unkb2 = 0;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00271160(void* object)
{
    Battle271160Object2* self = (Battle271160Object2*)object;
    FieldVec4A vector;
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15EEF0;
    self->unk14 = 0;
    self->unk00 = (s32)D_15F5F0;
    vector.x = 1.0f;
    vector.y = 1.0f;
    vector.z = 1.0f;
    vector.w = 1.0f;
    clear_vector((LibVector4*)&self->unk60);
    self->unk60.w = 1.0f;
    self->unk70 = vector;
    clear_vector((LibVector4*)&self->unk80);
    self->unk80.w = 1.0f;
    clear_vector((LibVector4*)&self->unk90);
    self->unk90.w = 1.0f;
    clear_vector((LibVector4*)&self->unka0);
    self->unka0.w = 1.0f;
    clear_vector((LibVector4*)&self->unkb0);
    self->unkb0.w = 1.0f;
    self->unk50 = 0;
    self->unk58 = 0;
    self->unk18 = 0;
    self->unk56 = 0;
    self->unk40 = vector;
    self->unk20 = vector;
    self->unk30 = vector;
    self->unk54 = 0;
    self->unk55 = 1;
    self->unkc0 = 0;
    self->unkc1 = 0;
    Battle271160Object* target = new (0) Battle271160ObjectMade;

    self->unk50 = target;
    return self;
}

struct Battle2712A0Object
{
    s32 unk00;
};

extern u8 D_15EEF0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002712A0(Battle2712A0Object* self, s16 value)
{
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

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00271330);

struct Battle2715C0Object2
{
    u8 unk00[0x18];
    void* unk18;
    u8 unk1c[0x4];
    s32 unk20;
};

struct Battle2715C0Object
{
    u8 unk00[0x294];
    u8 unk294[1];
};

class BattleActor;

u8 func_00291010(BattleActor* self);

extern u8 D_50CAF0[];

s32 func_002715C0(Battle2715C0Object2* self, void* object)
{
    g_shape_test_mask = 0xFF;
    s32 state = 0;
    g_second_shape_test_mask = 0xFF;
    BattleData_18_70* target = D_1B6468->unk18->unk70;

    do
    {
        void* value78 = target->unk78;

        if (value78 != 0 && !func_00291010((BattleActor*)value78) && (s32)value78 != self->unk20 && collision_hits_sphere(((Battle2715C0Object*)value78)->unk294, (LibVector4*)object, D_50CAF0, 1.0f) != 0)
        {
            return 1;
        }

        state++;
        target = (BattleData_18_70*)((u8*)target + 4);
    } while (state < 0xB);

    g_shape_test_mask = 0x12;
    g_second_shape_test_mask = 0xFF;
    return collision_hits_sphere(self->unk18, (LibVector4*)object, D_50CAF0, 1.0f);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_002716B0);

void func_002716B0(void* object0);

void func_00271FA0(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_002716B0(self);
    ee_restore_stack(stack);
}

struct Battle271FE0Object
{
    u8 unk00[0x24];
    s32 unk24;
    float unk28;
    float unk2c;
    s32 unk30;
};

void func_00271FA0(void* object0);

void func_002716B0(void* object0);

s32 func_00271FE0(Battle271FE0Object* self, void* object, float amount, float amount2)
{
    self->unk28 = amount;
    self->unk2c = amount2;
    self->unk30 = (s32)object;

    if (D_1B6468->unk2c_bits.bit3 == 0)
    {
        D_1B6468->unk2c_bits.bit3 = 1;
        func_00271FA0(self);
        D_1B6468->unk2c_bits.bit3 = 0;
    }
    else
    {
        func_002716B0(self);
    }

    return self->unk24;
}

struct Battle272070Object
{
    u8 unk00[0x70];
    s32 unk70;
};

extern u8 D_15F628[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00272070(Battle272070Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk70 = (s32)D_15F628;

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2720C0Object
{
    u8 unk00[0x14];
    s32 unk14;
};

struct Battle272160Object;

void func_00272160(Battle272160Object* value);

void func_002720C0(Battle2720C0Object* self)
{
    if (D_1B6468->unk68->unk01 == 4)
    {
        func_00272160((Battle272160Object*)self->unk14);
    }
}

struct Battle272100Object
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
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15F640[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00272100(Battle272100Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15F640;
    self->unk18 = 5;
    return self;
}

struct Battle272160Object2;
class Battle272160Object3;

struct Battle272160Object
{
    u8 unk00[0x78];
    Battle272160Object2* unk78[1];
};

struct Battle272160Object2
{
    u8 unk00[0x58];
    Battle272160Object3* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x30];
    FieldVec4A unka0;
};

class Battle272160Object3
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

struct BattleObjectB84;

u8 func_00290FD0(const BattleObjectB84* object);

struct Battle265660Object2;

struct Battle265660Object3;

u8 func_00265660(Battle265660Object2* self, void* object, Battle265660Object3* object2);

void func_00272160(Battle272160Object* value)
{
    float scale;
    FieldVec4A vector;
    FieldVec4A vector2;
    BattleData_18_6c* target2 = D_1B6468->unk18->unk6c;

    if (target2 != 0 && !(D_1B6468->unk68->unk02 & 0x3B))
    {
        BattleData_18_6c_78* target3 = target2->unk78;
        Battle272160Object* target4 = value;

        if (target3 != 0)
        {
            for (s32 i = 0; i < 0xB; i++)
            {
                Battle272160Object2* target = target4->unk78[i];

                if (target != 0 && !func_00290FD0((const BattleObjectB84*)target))
                {
                    vector = target->unk60;
                    float value1b4 = target3->unk1b4;

                    if (vector.x <= value1b4)
                    {
                        vector.x = 10.0f + value1b4;
                    }
                    else
                    {
                        float value1b8 = target3->unk1b8;

                        if (!(vector.x < value1b8))
                        {
                            vector.x = value1b8 - 10.0f;
                        }
                    }

                    float value1bc = target3->unk1bc;
                    float scale2 = vector.z;

                    if (scale2 <= value1bc)
                    {
                        vector.z = 10.0f + value1bc;
                    }
                    else
                    {
                        float value1c0 = target3->unk1c0;

                        if (!(scale2 < value1c0))
                        {
                            vector.z = value1c0 - 10.0f;
                        }
                    }

                    target->unk60 = vector;
                    scale = D_1B6468->unk60;
                    float scale3 = vector.y;

                    if (!(scale3 < 200.0f + D_1B6468->unk5c) || scale3 <= -4200.0f)
                    {
                        scale = 0.0f;
                        func_00265660((Battle265660Object2*)target3, &vector, (Battle265660Object3*)&scale);
                        vector.y = scale;
                        target->unk60 = vector;
                        clear_vector((LibVector4*)&vector2);
                        vector2.w = 1.0f;
                        target->unka0 = vector2;
                    }

                    target->unk58->func_slot20((s32)&target->unk60);
                }
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00272360);

void func_00272360(s32 value0);

void func_002725A0(s32 value)
{
    u32 stack = ee_use_scratchpad_stack();
    func_00272360(value);
    ee_restore_stack(stack);
}

struct Battle2725E0Object
{
    u8 unk00[0xFC];
    s32 unkfc;
    s32 unk100;
    u8 unk104[0x8];
    s32 unk10c;
    u8 unk110[0x8];
    s32 unk118;
    s32 unk11c;
    s32 unk120;
    u8 unk124[0x4];
    s8 unk128;
    u8 unk129[0x1];
    s8 unk12a;
    u8 unk12b;
};

void func_002725A0(s32 value0);

void func_00272360(s32 value0);

s32 func_002725E0(Battle2725E0Object* value, s32 value2, s32 value3, s32 value4, s8 value5, s8 value6, s32 value7, s32 value8, u8 value9, u8 value10)
{
    u8 state;
    value->unkfc = value2;
    value->unk120 = value3;
    value->unk100 = value4;
    value->unk128 = value5;
    value->unk12a = value6;
    value->unk118 = value7;
    value->unk11c = value8;
    value->unk12b = value9;

    if (value10 != 0 && (state = D_1B6468->unk2c , D_1B6468->unk2c_bits.bit3 == 0))
    {
        D_1B6468->unk2c_bits.bit3 = 1;
        func_002725A0((s32)value);
        D_1B6468->unk2c_bits.bit3 = 0;
    }
    else
    {
        func_00272360((s32)value);
    }

    return value->unk10c;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00272690);

void func_00272690(void* object0);

void func_002729D0(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_00272690(self);
    ee_restore_stack(stack);
}

struct Battle272A10Object
{
    u8 unk00[0xFC];
    s32 unkfc;
    u8 unk100[0x4];
    s32 unk104;
    u8 unk108[0x4];
    s32 unk10c;
    u8 unk110[0x8];
    s32 unk118;
    s32 unk11c;
    s32 unk120;
    s32 unk124;
    s8 unk128;
    s8 unk129;
    s8 unk12a;
    u8 unk12b;
};

void func_002729D0(void* object0);

void func_00272690(void* object0);

s32 func_00272A10(Battle272A10Object* value, s32 value2, s32 value3, s32 value4, s8 value5, s8 value6, s8 value7, s32 value8, s32 value9, s32 value10, u8 value11, u8 value12)
{
    u8 state;
    value->unkfc = value2;
    value->unk120 = value3;
    value->unk104 = value4;
    value->unk128 = value5;
    value->unk129 = value6;
    value->unk12a = value7;
    value->unk118 = value8;
    value->unk124 = value9;
    value->unk11c = value10;
    value->unk12b = value11;

    if (value12 != 0 && (state = D_1B6468->unk2c , D_1B6468->unk2c_bits.bit3 == 0))
    {
        D_1B6468->unk2c_bits.bit3 = 1;
        func_002729D0(value);
        D_1B6468->unk2c_bits.bit3 = 0;
    }
    else
    {
        func_00272690(value);
    }

    return value->unk10c;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00272AD0);

void func_00272AD0(void* object0);

void func_00272C50(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_00272AD0(self);
    ee_restore_stack(stack);
}

struct Battle272C90Object
{
    u8 unk00[0xFC];
    s32 unkfc;
    u8 unk100[0x4];
    s32 unk104;
    u8 unk108[0x8];
    s32 unk110;
    s32 unk114;
    s32 unk118;
    u8 unk11c[0xF];
    s8 unk12b;
    u8 unk12c;
};

void func_00272C50(void* object0);

void func_00272AD0(void* object0);

u8 func_00272C90(Battle272C90Object* value, s32 value2, s32 value3, s32 value4, s32 value5, s8 value6, s32 value7, s32 value8)
{
    u8 state;
    value->unkfc = value2;
    value->unk114 = value3;
    value->unk118 = value4;
    value->unk104 = value5;
    value->unk12b = value6;
    value->unk110 = value8;

    if (value7 != 0 && (state = D_1B6468->unk2c , D_1B6468->unk2c_bits.bit3 == 0))
    {
        D_1B6468->unk2c_bits.bit3 = 1;
        func_00272C50(value);
        D_1B6468->unk2c_bits.bit3 = 0;
    }
    else
    {
        func_00272AD0(value);
    }

    return value->unk12c;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00272D30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00272EA0);

void func_00272EA0(void* object0);

void func_00273030(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_00272EA0(self);
    ee_restore_stack(stack);
}

struct Battle273070Object
{
    u8 unk00[0xFC];
    s32 unkfc;
    u8 unk100[0x4];
    s32 unk104;
    s32 unk108;
    s32 unk10c;
};

void func_00273030(void* object0);

void func_00272EA0(void* object0);

u32 func_00273070(Battle273070Object* value, s32 value2, s32 value3, s32 value4, s32 value5)
{
    u8 state;
    value->unkfc = value2;
    value->unk104 = value3;
    value->unk108 = value4;

    if (value5 != 0 && (state = D_1B6468->unk2c , D_1B6468->unk2c_bits.bit3 == 0))
    {
        D_1B6468->unk2c_bits.bit3 = 1;
        func_00273030(value);
        D_1B6468->unk2c_bits.bit3 = 0;
    }
    else
    {
        func_00272EA0(value);
    }

    return value->unk10c;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00273110);

struct Battle273310Object
{
    u8 unk00[0x78];
    u8 unk78[1];
};

struct Battle273310Object2
{
    s32 unk00;
};

s32 func_00273310(Battle273310Object* self, s32 value)
{
    Battle273310Object2* target = (Battle273310Object2*)((Battle273310Object*)self)->unk78;
    s32 state = 0;

    do
    {
        if (target->unk00 == value)
        {
            return state;
        }

        state++;
        target++;
    } while (state < 0xB);

    return -1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00273350);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00273450);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00273500);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_002735B0);

FieldDoor::~FieldDoor()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00273B70);

s32 func_00273E10(BattlePlayerActor* self)
{
    s32 state = (self->unkce6 ^ 50) - 0x71;

    if ((self->unkcde ^ 0xC7) - 0x2D == state)
    {
        return state;
    }

    return 0x10;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00273E50);

/** Return the unsigned byte at receiver offset 0xCD3. */
u8 func_00274150(const void* object)
{
    const ByteGetterOwnertext_0026E060* receiver = (const ByteGetterOwnertext_0026E060*)object;
    return receiver->unkcd3;
}

/** Return the unsigned byte at receiver offset 0xCD2. */
u8 func_00274160(const void* object)
{
    const ByteGetterOwnertext_0026E060* receiver = (const ByteGetterOwnertext_0026E060*)object;
    return receiver->unkcd2;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00274170);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00274290);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_002743D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00274730);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00274900);

struct Battle274A00Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
};

extern u8 D_15F370[];
extern u8 D_15F394[];
extern u8 D_16BE80[];
extern u8 D_16BEA4[];

struct Battle267EE0Object;

void* func_00267EE0(Battle267EE0Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00274A00(Battle274A00Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F370;
        self->unk2a8 = (s32)D_15F394;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BE80;
            self->unk2a8 = (s32)D_16BEA4;
            func_00267EE0((Battle267EE0Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00274A90);

s32 func_00274F20(BattlePlayerActor* self)
{
    s32 value5f0 = self->unk5f0;

    if (value5f0 & 0x400000)
    {
        return 0x292;
    }

    return !(value5f0 & 0x200000) ? 0 : 0x1AC;
}

struct Battle274F60Object
{
    s32 unk00;
    u8 unk04[0x4];
};

struct Battle274F60Object2
{
    s32 unk00;
    u8 unk04[0x4];
};

extern u8 D_3DD1E0[];
extern u8 D_3DD1E4[];

s32 func_00274F60(BattlePlayerActor* self)
{
    s32 value5f4 = self->unk5f4;

    for (u32 i = 0; i < 0xD; i++)
    {
        if ((u16)resident_next_random_word() <= 0x3FFF && value5f4 & ((Battle274F60Object*)D_3DD1E0)[i].unk00)
        {
            return ((Battle274F60Object2*)D_3DD1E4)[i].unk00;
        }
    }

    return 0;
}

struct Battle275000Object;

struct Battle275000Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
    u8 unk3aa[0xCC];
    s8 unk476;
};

struct Battle243D50Object;

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_00275000(BattlePlayerActor* self)
{
    Battle275000Object* target = (Battle275000Object*)self->unkde0;

    if (target != 0)
    {
        bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unkde6, self->unkde4, self->unkde8);

        if (result != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0x3D124925;
            target->unk476 = 1;
        }

        self->unkde0 = 0;
        self->unkde6 = -1;
        self->unkde4 = -1;
        self->unkde8 = -1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00275090);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00275350);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00275790);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00275B50);

void func_00275C70(BattlePlayerActor* self, s32 value)
{
    func_0040A520((LibCharacterEquipment*)self->equipment, self->record->character_id, value, 1, 0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00275CA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00276030);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_002763F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00276750);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00276AF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00276C80);

void func_00277390(BattlePlayerActor* self)
{
    self->unkcde = 250;
    self->unkce6 = 0xB3;
    self->unkce7 = 0;
}

struct Battle2773B0Object4;
struct Battle2773B0Object;

class Battle2773B0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, s32 value1, s32 value2, float value3);

    u8 unk04[0x5C];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x24];
    FieldVec4A unk90;
    u8 unka0[0x34];
    s32 unkd4;
    u8 unkd8[0x118];
    Battle2773B0Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x35C];
    u8 unk570;
    u8 unk571[0x117];
    s32 unk688;
    s32 unk68c;
    u8 unk690[0x38];
    float unk6c8;
    u8 unk6cc[0x4C];
    float unk718;
    u8 unk71c[0x2E4];
    u8 unka00[16];
    FieldVec4A unka10;
    u8 unka20[0x2B2];
    u8 unkcd2;
};

struct Battle2773B0Object3
{
    Battle2773B0Object4* unk00;
    u8 unk04[0x2C];
};

struct Battle2773B0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle2773B0Object
{
    u8 unk00[0x203];
    u8 unk203;
};

void func_00273110(void* object0, void* object1, void* object2, s32 value3);

float func_004CF5E0(void* object0);

void func_004CEE30(void* object0, void* object1, float value2);

void func_002904F0(BattleActor* self, float amount);

class BattlePlayerActor;

void func_002AD1C0(BattlePlayerActor* self);

void func_002492C0(void* object0, s32 value1, s32 value2);

float func_002A0720(void* object0, s32 value1);

void func_002773B0(Battle2773B0Object2* self)
{
    Battle2773B0Object3 data;
    FieldVec4A vector;
    FieldVec4A vector2;
    s32 state;

    if (self->unk570 == 0)
    {
        if (self->unk718 <= 900.0f)
        {
            self->unk718 = 900.0f;
        }

        func_00273110(D_1B6468->unk18->unk70, self, &data, 2);

        if (data.unk00 != 0 && data.unk00 != 0 && (void*)data.unk00 != (void*)self)
        {
            vector = data.unk00->unk60;
            vector.x = self->unk60 - vector.x;
            vector.y = self->unk64 - vector.y;
            vector.z = self->unk68 - vector.z;
            func_004CF5E0(&vector);
            vector.x = -vector.x;
            vector.y = 0.0f;
            vector.z = -vector.z;
            vector.w = 1.0f;
            clear_vector((LibVector4*)&vector2);
            func_004CEE30(&vector2, &vector, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)self->unka00, (float*)&vector2);
            self->unka10 = self->unk90;
            self->unk688 = 0x3E99999A;
            self->unk68c = 0;
        }

        if (self->unk6c8 <= 60.0f)
        {
            self->unk6c8 = 60.0f;
        }

        func_002904F0((BattleActor*)self, 1.0f);
        func_002AD1C0((BattlePlayerActor*)self);
        self->unkd4 = -1;
        self->func_slot20(0x16, 0, 0, 0.0f);

        if (self->unkcd2 != 0 && D_1B6468->unk2c_bits.bit7 == 0)
        {
            func_002492C0(D_1B6468->unk18->unk78, 0xD, 0);
        }

        self->unk570++;
        return;
    }

    Battle2773B0Object* target = self->unk1f0[self->unk213];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if (state != 0)
    {
        func_002A0720(self, 0);
    }
}

s32 func_002775D0(void* object)
{
    return func_002AB490(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_002775F0);

struct Battle2777D0Object2
{
    s32 unk00;
};

s32 func_002777D0(BattlePlayerActor* self, s32 value)
{
    if (value > 0 && value <= 0x9A)
    {
        Battle2777D0Object2* target = (Battle2777D0Object2*)&self->unkd8c;
        s32 state = 0;

        do
        {
            if (target->unk00 == value)
            {
                return state;
            }

            state++;
            target++;
        } while (state < 6);
    }

    return -1;
}

s32 func_00277820(BattlePlayerActor* self, s32 value)
{
    s32 state;
    s32 state3;
    s16 state2 = self->record->character_id;
    s32 result = func_0040AF10(state2, value);

    if (result <= -1)
    {
        return 0;
    }

    s32 result2 = ((LibCharacterEquipment*)self->equipment)->get_skill_mastery(state2, result, 0, 0, (s32*)&state, 0, 0);

    if (result2 == 0)
    {
        return 0;
    }

    if (result2 == -1)
    {
        state3 = -state;
    }
    else
    {
        state3 = state;
    }

    return state3;
}

s32 func_002777D0(BattlePlayerActor* self, s32 value);

s32 func_002778D0(BattlePlayerActor* self, s32 value)
{
    s32 state;
    s32 state2;
    s32 result = func_0040AE00(self->record->character_id, value);

    if (result <= -1)
    {
        return 0;
    }

    s32 result2 = lib_resolve_detail_entry(self->equipment, self->record->character_id, result, 0, 0, (s32*)&state, 0);

    if (result2 == 0)
    {
        return 0;
    }

    if (func_002777D0(self, value) <= -1)
    {
        return 0;
    }

    if (result2 == -1)
    {
        state2 = -state;
    }
    else
    {
        state2 = state;
    }

    return state2;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_002779A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00277AB0);

void func_00277C10(void* object)
{
    if (func_00291A40(object))
    {
        func_002A0720(object, 0);
    }
}

struct Battle277C50Object
{
    u8 unk00[0x563];
    s8 unk563;
    u8 unk564[0x1CC];
    float unk730;
    u8 unk734[0x2FC];
    FieldVec4A unka30;
    u8 unka40[0x148];
    s32 unkb88;
};

float func_002A0720(void* object0, s32 value1);

void func_00277C50(Battle277C50Object* self, s32 value, s8 value2)
{
    if (self->unk730 <= 0.0f)
    {
        clear_vector((LibVector4*)&self->unka30);
        self->unkb88 = value;
        self->unk563 = value2;
        func_002A0720(self, 0xB);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00277C90);

void func_00278200(void* object)
{
}

void func_00278210(void* object)
{
    if (func_0029F6A0(object))
    {
        func_002A0720(object, 0);
    }
}

u8 func_0029F6A0(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_00278250(BattlePlayerActor* self)
{
    u8 result;

    if (self->unk56c == 1)
    {
        result = self->func_slot58();
    }
    else
    {
        result = func_0029F6A0(self);
    }

    if (result & 0xFF)
    {
        func_002A0720(self, 0);
    }
}

struct Battle2782B0Object;

class Battle2782B0Object2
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

    u8 unk04[0x1EC];
    Battle2782B0Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
};

struct Battle2782B0Object
{
    u8 unk00[0x203];
    u8 unk203;
};

s32 func_002916B0(void* object0);

s32 func_002782B0(Battle2782B0Object2* value)
{
    u8 state;
    Battle2782B0Object* target = value->unk1f0[value->unk213];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        value->func_slot28();
        return 0;
    }

    func_002916B0(value);
    return 1;
}

s32 func_002916B0(void* object0);

void func_00278330(BattlePlayerActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_002783A0);

/** Return the unsigned byte at receiver offset 0xCD6. */
u8 func_002785A0(const void* object)
{
    const ByteGetterOwnertext_0026E060* receiver = (const ByteGetterOwnertext_0026E060*)object;
    return receiver->unkcd6;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_002785B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00278710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00278C40);

s32 func_00278C40();

void func_00278EF0(BattlePlayerActor* self)
{
    if (func_00278C40() != 0)
    {
        self->func_slot28();
    }
}

s32 func_00278C40();

void func_00278F30(BattlePlayerActor* self)
{
    if (func_00278C40() != 0)
    {
        self->func_slot28();
    }
}

struct Battle278F70Object2
{
    FieldVec4A unk00;
};

float func_002A0720(void* object0, s32 value1);

s32 func_00278F70(BattlePlayerActor* self, s32 value2, Battle278F70Object2* value3)
{
    float scale2;
    float scale3;

    if (value3 == 0)
    {
        return 0;
    }

    s32 state = 3;

    if (value2 == 0xC)
    {
        state = 2;
    }

    FieldVec4A vector = value3->unk00;

    if (self->record->character_id == 4)
    {
        scale2 = 0.73f;
        scale3 = 0.55f;
    }
    else
    {
        scale2 = 0.98f;
        scale3 = 0.62f;
    }

    float value674 = self->unk674;

    if (value674 <= scale2)
    {
        float scale4 = value674;
        scale4 -= 0.1f;

        if (scale4 <= scale3)
        {
            scale4 = scale3;
        }

        float scale = 1.24f * scale4;

        if (!(scale < 0.92f))
        {
            scale4 = 0.92f;
        }

        vector.x *= scale4;
        vector.y *= scale;
        vector.z *= scale4;
    }

    self->unka90 = vector;
    func_002A0720(self, state & 0xFF);
    self->unkce5 = value2;
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_002790C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00279410);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_00279C30);

float func_002A0720(void* object0, s32 value1);

void func_0027A580(BattlePlayerActor* self)
{
    u32 value55f = self->unk55f;

    switch (value55f)
    {
        case 5:
            func_002A0720(self, 5);
            self->func_slot100();
            return;
        case 8:
            func_002A0720(self, 8);
            self->unk65c = 0;
            return;
        case 10:
            func_002A0720(self, 10);
            self->func_slot104();
            return;
        default:
            func_002A0720(self, value55f);
            return;
    }
}

void func_0027A630(BattlePlayerActor* self)
{
    FieldVec4A vector = self->unka40;
    float scale = ee_max(ee_abs(vector.x), ee_abs(vector.z));

    if (scale < 0.6f)
    {
        scale = 0.6f;
    }

    if (!(scale <= 0.95f))
    {
        scale = 1.0f;
    }

    self->unk660 = scale;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027A6A0);

void func_0027AD00(void* object)
{
}

struct Battle27AD10Object3
{
    s32 unk00;
};

struct Battle27AD10Object2
{
    Battle27AD10Object3 unk00[853];
    void* unkd54;
    u8 unkd58[0x4];
    s32 unkd5c[6];
    s32 unkd74[1];
};

struct Battle27AD10Object
{
    u8 unk00[0xD5C];
    s32 unkd5c;
    u8 unkd60[0x14];
    s32 unkd74;
};

extern u8 D_15F660[];

void operator delete(void* object);

struct Battle2A8300Object2;

void* func_002A8300(Battle2A8300Object2* self, s16 value);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0027AD10(Battle27AD10Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00[0].unk00 = (s32)D_15F660;

        for (s32 i = 0; i < 6; i++)
        {
            void* valued74 = (void*)self->unkd74[i];

            if (valued74 != 0)
            {
                operator delete(valued74);
                s32 state = i + 1;
                self->unkd74[i] = 0;
                self->unkd5c[i] = 0;

                if (state < 6)
                {
                    Battle27AD10Object* target = (Battle27AD10Object*)((s32)self + state * 4);

                    do
                    {
                        if (target->unkd74 == (s32)valued74)
                        {
                            target->unkd74 = 0;
                            target->unkd5c = 0;
                        }

                        state++;
                        target = (Battle27AD10Object*)((u8*)target + 4);
                    } while (state < 6);
                }
            }
        }

        operator delete(self->unkd54);
        self->unkd54 = 0;
        func_002A8300((Battle2A8300Object2*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle27AE10Object2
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

    virtual void func_slotD0(s32 value0);

    u8 unk04[0x555];
    s8 unk559;
    u8 unk55a[0xA];
    u8 unk564;
    u8 unk565[0x137];
    float unk69c;
    float unk6a0;
    u8 unk6a4[0xC4];
    s32 unk768;
    u8 unk76c[0x558];
    s32 unkcc4;
    s32 unkcc8;
    s32 unkccc;
    u8 unkcd0[0x1];
    s8 unkcd1;
    s8 unkcd2;
    u8 unkcd3[0x2];
    s8 unkcd5;
    s8 unkcd6;
    s8 unkcd7;
    u8 unkcd8[0x2];
    s8 unkcda;
    s8 unkcdb;
    u8 unkcdc[0x6];
    s8 unkce2;
    s8 unkce3;
    s8 unkce4;
    u8 unkce5[0x3];
    s8 unkce8;
    s8 unkce9;
    s8 unkcea;
    s8 unkceb;
    u8 unkcec[0x1];
    s8 unkced;
    s8 unkcee;
    u8 unkcef[0x15];
    s32 unkd04[13];
    s32 unkd38;
    u8 unkd3c[0x14];
    s32 unkd50;
    s32 unkd54;
    s32 unkd58;
    s32 unkd5c;
    s32 unkd60;
    s32 unkd64;
    s32 unkd68;
    s32 unkd6c;
    s32 unkd70;
    s32 unkd74;
    s32 unkd78;
    s32 unkd7c;
    s32 unkd80;
    s32 unkd84;
    s32 unkd88;
    s32 unkd8c;
    s32 unkd90;
    s32 unkd94;
    s32 unkd98;
    s32 unkd9c;
    s32 unkda0;
    u8 unkda4[48];
    u8 unkdd4[12];
    s32 unkde0;
    u8 unkde4[0x28];
    s32 unke0c;
    s32 unke10;
    s32 unke14;
    u8 unke18[0x2003];
    s8 unk2e1b;
};

struct Battle27AE10Object
{
    s32 unk00;
    s32 unk04;
};

struct Battle2A83F0Object2;

void* func_002A83F0(Battle2A83F0Object2* self);

extern u8 D_15F660[];

void func_0028AA20(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0027AE10(Battle27AE10Object2* self)
{
    func_002A83F0((Battle2A83F0Object2*)self);
    Battle27AE10Object* target = (Battle27AE10Object*)self->unkda4;
    *(s32*)((u8*)self) = (s32)D_15F660;

    do
    {
        target->unk00 = 0;
        target->unk04 = 0;
        target++;
    } while ((void*)target != (void*)self->unkdd4);

    self->unke0c = 0;
    self->unke10 = 0;
    self->unke14 = 0;
    self->unk6a0 = 10.0f;
    self->unk69c = 10.0f;
    self->unkcc8 = 0;
    self->unkcc4 = 0;
    self->unkccc = 0;
    self->unk768 = 0x3FA66666;
    self->unkcd1 = 0;
    self->unkcd2 = 0;
    self->unkcd5 = 0;
    self->unkcd6 = 0;
    self->unkcd7 = 0;
    self->unkcdb = 0;
    self->unkce2 = 0;
    self->unkce3 = 0;
    self->unkce4 = 0;
    self->unkce8 = -1;
    self->unkce9 = -1;
    self->unkd38 = 0;
    self->unk564 = 0x80;
    self->unk559 = 0;
    self->func_slotD0(0x3FA66666);
    self->unkcea = 0;
    self->unkceb = 8;
    self->unkced = 0;
    self->unkcee = 0;
    self->unkd5c = 0;
    self->unkd74 = 0;
    self->unkd8c = 0;
    self->unkd60 = 0;
    self->unkd78 = 0;
    self->unkd90 = 0;
    self->unkd64 = 0;
    self->unkd7c = 0;
    self->unkd94 = 0;
    self->unkd68 = 0;
    self->unkd80 = 0;
    self->unkd98 = 0;
    self->unkd6c = 0;
    self->unkd84 = 0;
    self->unkd9c = 0;
    self->unkd70 = 0;
    self->unkd88 = 0;
    self->unkda0 = 0;

    for (s32 i = 0; i < 0xB; i++)
    {
        self->unkd04[i] = 0;
    }

    self->unkd50 = 0;
    self->unkd58 = 0;
    self->unkd54 = 0;
    func_0028AA20(self);
    self->unk2e1b = 0;
    self->unkcda = 0;
    self->unkde0 = 0;
    self->unke0c = 0;
    self->unke10 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027AFB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027B1F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027B490);

struct Battle27B820Object
{
    u8 unk00[0xA0];
    s32 unka0;
};

extern u8 D_15EE20[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0027B820(Battle27B820Object* self, s16 value)
{
    if (self != 0)
    {
        self->unka0 = (s32)D_15EE20;

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027B870);

struct Battle27BC40Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
};

extern u8 D_16F5E0[];
extern u8 D_16F600[];

void* func_003B5F70(void* object, s16 value);

extern u8 D_15F5F0[];

void func_00271050(BattleModelObject* self);

extern u8 D_15EEF0[];

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0027BC40(Battle27BC40Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F5E0;
        self->unke8 = (s32)D_16F600;
        func_003B5F70(self->unkd0, 0);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027BD10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027BF90);

struct Battle27C2A0Object8;
class Battle27C2A0Object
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

    u8 unk04[0x4C];
    Battle27C2A0Object8* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x88];
    s32 unk174;
    BattleEnemyActor* unk178;
    u8 unk17c[0x63];
    s8 unk1df;
};

struct Battle27C2A0Object4
{
    FieldVec4A unk00;
};

struct Battle27C2A0Object5
{
    FieldVec4A unk00;
};

struct Battle27C2A0Object6
{
    FieldVec4A unk00;
};

struct Battle27C2A0Object2Base
{
    u8 unk00[0x18];
};

class Battle27C2A0Object2 : public Battle27C2A0Object2Base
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

struct Battle27C2A0Object8
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle27C2A0Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle27C2A0Object* unk0c;
};

void* func_00271160(void* object);

void func_003B60D0(void* object0);

extern u8 D_16F5E0[];
extern u8 D_16F600[];

struct BattleIndexedData;

s32 func_001F24C0(BattleIndexedData* self, s32 index);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

s32 func_00243E00(void* object0, s32 value1, s32 value2);

struct Battle27C2A0ObjectLayout
{
    s32 unk00;
    u8 unk04[0x4C];
    Battle27C2A0Object8* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x88];
    s32 unk174;
    BattleEnemyActor* unk178;
    u8 unk17c[0x63];
    s8 unk1df;
    u8 unk1e0[0x40];
};

struct Battle27C2A0ObjectLayoutInit : Battle27C2A0ObjectLayout
{
    Battle27C2A0ObjectLayoutInit()
    {
        func_00271160(this);
    }

    ~Battle27C2A0ObjectLayoutInit();
};

struct Battle27C2A0ObjectLayoutMade : Battle27C2A0ObjectLayoutInit
{
    Battle27C2A0ObjectLayoutMade()
    {
        func_003B60D0(&unkd0);
        unk00 = (s32)D_16F5E0;
        unke8 = (s32)D_16F600;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0027C2A0(BattleEnemyActor* self, s32 value, Battle27C2A0Object4* object, Battle27C2A0Object5* object2, Battle27C2A0Object6* object3, s32 value2, Battle27C2A0Object7* object4)
{
    s32 state;
    s32 result;
    state = value;
    Battle27C2A0Object* target = (Battle27C2A0Object*)new (0) Battle27C2A0ObjectLayoutMade;
    Battle27C2A0Object* target2 = target;

    s32 result2 = -1;
    result = -1;
    s32 state2 = -1;

    if (target2 != 0)
    {
        if (object != 0)
        {
            target2->unk60 = object->unk00;
        }

        if (object2 != 0)
        {
            target2->unk90 = object2->unk00;
        }

        if (object3 != 0)
        {
            target2->unk70 = object3->unk00;
        }

        target2->unk174 = 0;
        target2->unk178 = self;
        ((Battle27C2A0Object2*)&target2->unkd0)->func_slot2C();
        target2->unk1df = 1;

        if (value2 == 0)
        {
            state2 = 2;
        }
        else
        {
            state2 = 4;
            target2->unk50->unk7c = value2;
        }

        bool state3 = 1;

        if (target2->func_slot50(func_001F24C0(&self->unkcc0, state), 0, 0) & 0xFF)
        {
            void* valueb4 = D_1B6468->unk18->unkb4;
            result2 = func_00243E90(valueb4, target2, 1, state2);

            if (result2 >= 0)
            {
                target2->unkd0 = state2;
                target2->unkd4 = result2;
                result = func_00243E00(valueb4, state2, result2);
                state3 = 0;
            }
        }

        if (state3)
        {
            if (target2 != 0)
            {
                target2->func_slot08(1);
            }

            target2 = 0;
            FlushCache(0);
        }
    }

    if (object4 != 0)
    {
        object4->unk00 = result2;
        object4->unk04 = result;
        object4->unk08 = state2;
        object4->unk0c = target2;
    }

    return target2;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027C4C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027C5C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027C680);

struct Battle27C900Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x1BC];
    u8 unk290[24];
    s32 unk2a8;
};

extern u8 D_16FE20[];
extern u8 D_16FE44[];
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
void* func_0027C900(Battle27C900Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16FE20;
        self->unk2a8 = (s32)D_16FE44;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027CA20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027CAD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027CEE0);

u8 func_0027D110(BattleEnemyActor* self, s32 value)
{
    u8 valuef0d = 0;

    if (value == 5)
    {
        valuef0d = self->unkf0d;
    }

    return valuef0d;
}

s32 func_002916B0(void* object0);

void func_0027D130(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

s32 func_002916B0(void* object0);

void func_0027D1A0(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

s32 func_002916B0(void* object0);

void func_0027D210(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

s32 func_002916B0(void* object0);

void func_0027D280(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

s32 func_002916B0(void* object0);

void func_0027D2F0(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

s32 func_002916B0(void* object0);

void func_0027D360(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

s32 func_002916B0(void* object0);

void func_0027D3D0(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

s32 func_002916B0(void* object0);

void func_0027D440(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

void func_0027D4B0(BattleEnemyActor* self)
{
    switch (self->action)
    {
        case 0x12:
            self->func_slotFC();
            return;
        case 0x13:
            self->func_slot100();
            return;
        case 20:
            self->func_slot104();
            return;
        case 0x15:
            self->func_slot108();
            return;
        case 0x16:
            self->func_slot10C();
            return;
        case 0x17:
            self->func_slot110();
            return;
        case 0x18:
            self->func_slot114();
            return;
        case 0x19:
            self->func_slot118();
        default:
            return;
    }
}

s32 func_002916B0(void* object0);

void func_0027D5B0(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

s32 func_002916B0(void* object0);

void func_0027D620(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

s32 func_002916B0(void* object0);

void func_0027D690(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

void func_0027D700(BattleEnemyActor* self)
{
    switch (self->action)
    {
        case 0xF:
            self->func_slot11C();
            break;
        case 0x10:
            self->func_slot120();
            break;
        case 0x11:
            self->func_slot124();
            break;
    }
}

u8 func_00290F90(const BattleObjectB84* object);

void func_0027CAD0(void* object0);

void func_0027CEE0(void* object0);

void func_0027D790(BattleEnemyActor* self)
{
    if (func_00290F90((const BattleObjectB84*)self) && self->unkf17 == 0)
    {
        func_0027CAD0(self);
        return;
    }

    func_0027CEE0(self);
}

void func_0027D7E0(void* object)
{
    if (func_0029F6A0(object))
    {
        func_002A0720(object, 0);
    }
}

u8 func_0029F6A0(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_0027D820(BattleEnemyActor* self)
{
    u8 result;

    if (self->unk56c == 1)
    {
        result = self->func_slot58();
    }
    else
    {
        result = func_0029F6A0(self);
    }

    if (result & 0xFF)
    {
        func_002A0720(self, 0);
    }
}

s32 func_0027D880(void* object)
{
    return func_002AB490(object);
}

s32 func_002916B0(void* object0);

s32 func_0027D8A0(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return 0;
    }

    func_002916B0(self);
    return 1;
}

s32 func_002916B0(void* object0);

void func_0027D920(BattleEnemyActor* self)
{
    u8 state;
    BattleBodyPart* target = self->part_set.parts[self->part_set.index];

    if (target == 0)
    {
        state = 1;
    }
    else
    {
        state = target->unk203;
    }

    if ((state & 0xFF) == 1)
    {
        self->func_slot28();
        return;
    }

    func_002916B0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0026E060", func_0027D990);

struct Battle27DCE0Object;

class Battle27DCE0Object2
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

    u8 unk04[0x55B];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0x696];
    Battle27DCE0Object* unkbf8[1];
};

struct Battle27DCE0Object
{
    u8 unk00[0x6A];
    u8 unk6a;
};

s32 func_00290590(void* object0, s32 value1, s32 value2, void* object3, float value4);

float func_002A0720(void* object0, s32 value1);

void func_002904F0(BattleActor* self, float amount);

float func_002709E0(void* object0, s32 value1, s32 value2);

void func_002AE230(BattleActor* self, s32 value);

void func_0027DCE0(Battle27DCE0Object2* value)
{
    float scale;

    if (func_00290590(value, value->unk561, 0, 0, 1.0f) == 0)
    {
        func_002A0720(value, 0);
        return;
    }

    value->func_slot5C();
    value->func_slot20((value->unk561 - 0xF) * 8 + 160, 0, 0, 0.0f);
    value->unk55f = 0;
    func_00290590(value, value->unk561, 0, &scale, 1.0f);
    func_002904F0((BattleActor*)value, scale);
    Battle27DCE0Object* target = value->unkbf8[value->unk561];

    if (target != 0 && target->unk6a != 0)
    {
        func_002709E0(value, 1, 0);
        func_002AE230((BattleActor*)value, 1);
        return;
    }

    func_002AE230((BattleActor*)value, 0);
}

struct Battle27DDF0Object;
struct Battle27DDF0Object2;

class Battle27DDF0Object3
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

    u8 unk04[0x5C];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x24];
    FieldVec4A unk90;
    u8 unka0[0x4BF];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0x126];
    s32 unk688;
    u8 unk68c[0x374];
    FieldVec4A unka00;
    u8 unka10[0x178];
    Battle27DDF0Object2* unkb88;
    u8 unkb8c[0x6C];
    Battle27DDF0Object* unkbf8[1];
};

struct Battle27DDF0Object
{
    u8 unk00[0x64];
    u16 unk64;
    u8 unk66[0x4];
    u8 unk6a;
};

struct Battle27DDF0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

s32 func_00290590(void* object0, s32 value1, s32 value2, void* object3, float value4);

float func_002A0720(void* object0, s32 value1);

struct Battle2603B0Object;

void func_002603B0(Battle2603B0Object* self, void* object, s32 value, s32 value2);

float func_004CF5E0(void* object0);

void func_004CEE30(void* object0, void* object1, float value2);

void func_002904F0(BattleActor* self, float amount);

float func_002709E0(void* object0, s32 value1, s32 value2);

void func_0027DDF0(Battle27DDF0Object3* value, s32 value2)
{
    float scale;
    FieldVec4A vector;
    FieldVec4A vector2;

    if (func_00290590(value, value->unk561, 0, 0, 1.0f) == 0)
    {
        func_002A0720(value, 0);
        return;
    }

    value->func_slot5C();
    Battle27DDF0Object* target = value->unkbf8[value->unk561];

    if (target != 0)
    {
        s32 value64 = target->unk64;

        if (value64 != 0 && value2 != 0)
        {
            func_002603B0((Battle2603B0Object*)D_1B6468->unk18->unka4, value, value64, 1);
        }

        if (value64 == 0xCA || value64 == 180 || value64 == 170)
        {
            BattleData_18_78* target3 = D_1B6468->unk18->unk78;

            switch (value64)
            {
                case 0xCA:
                    target3->unk1d8 = 0x44888000;
                    break;
                case 180:
                    *(float*)&target3->unk1d8 = 900.0f;
                    break;
                case 170:
                    *(float*)&target3->unk1d8 = 480.0f;
                    break;
            }
        }
    }

    Battle27DDF0Object2* target2 = value->unkb88;

    if (target2 != 0 && (void*)target2 != (void*)value)
    {
        vector = target2->unk60;
        vector.x = value->unk60 - vector.x;
        vector.y = value->unk64 - vector.y;
        vector.z = value->unk68 - vector.z;
        func_004CF5E0(&vector);
        vector.x = -vector.x;
        vector.y = 0.0f;
        vector.z = -vector.z;
        vector.w = 1.0f;
        clear_vector((LibVector4*)&vector2);
        func_004CEE30(&vector2, &vector, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&value->unka00, (float*)&vector2);
        value->unk688 = 0;
        value->unk90 = value->unka00;
    }

    value->func_slot20((value->unk561 - 0x12) * 6 + 0xB8, 0, 0, 0.0f);
    value->unk55f = 0;
    func_00290590(value, value->unk561, 0, &scale, 1.0f);
    func_002904F0((BattleActor*)value, scale);

    if (target != 0 && target->unk6a != 0)
    {
        func_002709E0(value, 1, 0);
    }
}

