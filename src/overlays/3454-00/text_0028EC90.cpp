#include "include_asm.h"
#include "overlays/3454-00/text_0028EC90.h"
#include "main/object.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/lib/vector.h"
#include "ee.h"

struct ConstantByteSetterOwnertext_0028EC90
{
    u8 unk00[0x2E];
    u8 unk2e;
};

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_0028EC90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_0028F080);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_0028F1D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_0028F3A0);

struct Battle28FC10Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
};

extern u8 D_15EDC0[];
extern u8 D_15EDE0[];
extern u8 D_16F5E0[];
extern u8 D_16F600[];

void* func_003B5F70(void* object, s16 value);

extern u8 D_15F5F0[];

class BattleModelObject;

void func_00271050(BattleModelObject* self);

extern u8 D_15EEF0[];

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0028FC10(Battle28FC10Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EDC0;
        self->unke8 = (s32)D_15EDE0;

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
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_0028FD00);

u8 func_0028FDF0(BattleActor* self, void* object)
{
    if (D_1B6468->unk2c_bits.bit7 == 0 || object == 0)
    {
        return self->unk559;
    }

    if ((void*)object == (void*)self)
    {
        return self->unk559;
    }

    if (self->unk559 == 0)
    {
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_0028FE40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_002901D0);

class Battle290440Object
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

    virtual s32 func_slotA0();

    u8 unk04[0xB80];
    s32 unkb84;
};

u32 func_00290620(void* object0, void* object1, float value2, float value3);

s32 func_00290440(Battle290440Object* self, s32 value, void* object)
{
    s32 state;
    void* valueb84 = (void*)self->unkb84;

    if (!!func_004095C0(value, (LibCharacterRecord*)valueb84, (void*)self->func_slotA0(), 0, 0, 0, (s32*)&state, 0, 0, 0, 0))
    {
        return func_00290620(self, object, state, 1.0f);
    }

    return 1;
}

void func_002904F0(BattleActor* self, float amount)
{
    if (!(amount <= 0.0f))
    {
        LibCharacterRecord* target = self->record;
        float scale2 = 0.0625f * target->scaled_fury - amount;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00290590);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00290620);

s32 func_002907A0(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_002907B0);

struct Battle290B90Object
{
    u8 unk00[0x5CC];
    s32 unk5cc;
};

u8 func_00290B90(Battle290B90Object* self)
{
    return (self->unk5cc & 0x1F) != 0;
}

struct Battle290BA0Object
{
    u8 unk00[0x6BC];
    float unk6bc;
};

u8 func_00290BA0(Battle290BA0Object* self)
{
    return !(self->unk6bc <= 0.0f);
}

struct BattleObject6C4
{
    u8 pad[0x6C4];
    float value;
};

bool func_00290BD0(const BattleObject6C4* object);

bool func_00290BD0(const BattleObject6C4* object)
{
    return !(object->value <= 0.0f);
}

bool func_00290C00(BattlePlayerActor* self)
{
    return self->unk730 > 0.0f;
}

s32 func_00290C30(BattleActor* self)
{
    if (!(self->unk6b4 <= 0.0f) || !(self->unk6dc <= 0.0f) || !(self->unk6b8 <= 0.0f))
    {
        return 1;
    }

    if (!(self->unk730 <= 0.0f) || !(self->unk72c <= 0.0f))
    {
        return 1;
    }

    return (self->unk5f8 & 0x7000) != 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00290CB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00290E00);

struct BattleObjectB84
{
    u8 pad[0x540];
    u8 unk540_0 : 5;
    u8 unk540_5 : 1;
    u8 unk540_6 : 1;
    u8 unk540_7 : 1;
    u8 pad541[0xB84 - 0x541];
    void* unkB84;
};

u8 func_00290F90(const BattleObjectB84* object);

u8 func_00290F90(const BattleObjectB84* object)
{
    if (!object || !object->unkB84)
    {
        return 1;
    }

    return object->unk540_6;
}

u8 func_00290FD0(const BattleObjectB84* object)
{
    if (!object || !object->unkB84)
    {
        return 1;
    }

    return object->unk540_5;
}

u8 func_00291010(BattleActor* self)
{
    if (self == 0)
    {
        return 1;
    }

    LibCharacterRecord* target = self->record;

    if (target == 0)
    {
        return 1;
    }

    if (target->stat_limit_type == 0)
    {
        if (character_flags(target) & 5)
        {
            return 1;
        }
    }
    else if (character_flags(target) & 1)
    {
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_002910F0);

struct Battle291330Object2
{
    s32 unk00;
    float unk04;
    s32 unk08;
    float unk0c;
};

float func_002928D0(void* object0, void* object1, s32 value2, s32 value3);

float func_002A0720(void* object0, s32 value1);

void func_00291330(BattleActor* self)
{
    Battle291330Object2 data;

    if (self->unk559 == 0)
    {
        if (character_flags(self->record) & 1)
        {
            self->unk524 = 0;
            data.unk04 = -0.5f;
            data.unk0c = 1.0f;
            data.unk00 = 0;
            data.unk08 = 0;
            func_002928D0(self, &data, 1, 1);
            func_002A0720(self, 6);
            self->unk55f = 8;
            self->unk541_bits.bit1 = 1;
        }
    }

    self->unk540_bits.bit2 = 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00291410);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_002916B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_002919A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00291A40);

s32 func_00292830(void* object)
{
    return 0;
}

void func_00292840(void* object)
{
}

s32 func_00292850(void* object)
{
    return 0;
}

void func_00292860(BattleActor* self)
{
    float scale = self->unka0.y;
    s32 state = 1;

    if (scale < 0.0f)
    {
    loop_2:
        state++;
        scale += 0.98f;

        if (state < 300)
        {
            if (scale < 0.0f)
            {
                goto loop_2;
            }
        }
    }

    self->unk668 = 10.0f / state;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_002928D0);

struct Battle292CD0Object;

struct Battle292CD0Object
{
    u8 unk00[0x250];
    s8 unk250;
};

u8 func_00290FD0(const BattleObjectB84* object);

void func_00280310(void* object0, s32 value1, float value2);

void func_00292CD0(BattleActor* self, s32 value)
{
    float scale;

    if (value == 0)
    {
        if (character_flags(self->record) & 5 || func_00290FD0((const BattleObjectB84*)self))
        {
            return;
        }
    }

    LibCharacterRecord* target2 = self->record;

    if (character_flags(target2) & 8)
    {
        if (value != 0)
        {
            scale = 0.0f;
        }
        else
        {
            scale = 30.0f;
            resident_sound_play_at((ResidentSound*)g_sound, 0x1B5, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
        }

        remove_character_flags(target2, 8);

        if (self->unk544_bits.bit2 != 0)
        {
            func_00280310(self, 5, scale);
            self->unk544_bits.bit2 = 0;
        }
    }

    Battle292CD0Object* target = (Battle292CD0Object*)self->unkbb0;

    if (target != 0)
    {
        target->unk250 = 1;
        self->unkbb0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00292EA0);

u8 func_00290FD0(const BattleObjectB84* object);

void func_00293150(BattleActor* self)
{
    s32 state;
    s32 state2;
    LibCharacterRecord* target2 = self->record;
    s32 valuea82 = target2->checksum_salt;
    u32 value8 = target2->encoded_flags;

    if (target2->flags_experience_checksum != (valuea82 ^ (target2->encoded_experience ^ (value8 + valuea82))))
    {
        state = 5;
    }
    else
    {
        state = value8 ^ 0x7DE3F7E3;
    }

    if (state & 5 || func_00290FD0((const BattleObjectB84*)self))
    {
        return;
    }

    LibCharacterRecord* target = self->record;
    s32 valuea83 = target->checksum_salt;
    u32 valuea8 = target->encoded_flags;

    if (target->flags_experience_checksum != (valuea83 ^ (target->encoded_experience ^ (valuea8 + valuea83))))
    {
        state2 = 5;
    }
    else
    {
        state2 = valuea8 ^ 0x7DE3F7E3;
    }

    if (state2 & 0x40)
    {
        resident_sound_play_at((ResidentSound*)g_sound, 0x1B5, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
    }

    self->unk6d8 = 0.0f;
    s32 valuea84 = target->checksum_salt;
    value8 = target->encoded_flags;

    if (target->flags_experience_checksum == (valuea84 ^ (target->encoded_experience ^ (value8 + valuea84))))
    {
        target->encoded_flags = (value8 ^ 0x7DE3F7E3) & ~0x40 ^ 0x7DE3F7E3;
        valuea8 = target->checksum_salt;
        target->flags_experience_checksum = valuea8 ^ (target->encoded_experience ^ (target->encoded_flags + valuea8));
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_002932A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00293470);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00293600);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00293880);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00293B60);

struct Battle293EA0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[0x8];
    float unk1c;
    s32 unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    s32 unk34;
    s8 unk38;
    u8 unk39[0x3];
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4c[0x11];
    s8 unk5d;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15EE90[];
extern u8 D_15EDA0[];
extern u8 D_16F680[];
extern u8 D_16F6AC[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00293EA0(Battle293EA0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15EE90;
    self->unk1c = -1.0f;
    self->unk20 = 0;
    self->unk24 = 1.0f;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk2e = 0;
    self->unk2d = 0;
    self->unk3c = (s32)D_15EDA0;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk00 = (s32)D_16F680;
    self->unk3c = (s32)D_16F6AC;
    self->unk44 = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    self->unk2e = 0;
    self->unk5d = 0;
    return self;
}

struct Battle293F60Object
{
    u8 unk00[0xC];
    s32 unk0c;
};

extern u8 D_15EDA0[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00293F60(Battle293F60Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_15EDA0;

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle293FB0Object;

class Battle293FB0Object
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
};

u8 func_00290FD0(const BattleObjectB84* object);

void func_00293FB0(BattleActor* self, s32 value)
{
    LibCharacterRecord* target2 = self->record;

    if (value == 0)
    {
        if (character_flags(target2) & 0x10 && D_1B6468->unk68->unk01 <= 6)
        {
            resident_sound_play_at((ResidentSound*)g_sound, 0x1B5, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);

            if (character_flags(self->record) & 5 || func_00290FD0((const BattleObjectB84*)self))
            {
                return;
            }
        }
    }

    Battle293FB0Object* target = (Battle293FB0Object*)self->unkbac;

    if (target != 0 && D_1B6468->unk68->unk01 <= 4)
    {
        target->func_slot28();
        self->unkbac = 0;
    }

    self->unk6d0 = 0.0f;
    remove_character_flags(target2, 0x10);
}

/** Store 0x1 at receiver offset 0x2E. */
void func_00294150(ConstantByteSetterOwnertext_0028EC90* self)
{
    self->unk2e = 0x1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00294160);

struct Battle294430Object
{
    s32 unk00;
    u8 unk04[0x2C];
    u8 unk30[12];
    s32 unk3c;
};

extern u8 D_15EE40[];
extern u8 D_15EE6C[];

struct Battle39C0E0Object3;

void* func_0039C0E0(Battle39C0E0Object3* self, s16 value);

extern u8 D_15EE90[];

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00294430(Battle294430Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EE40;
        self->unk3c = (s32)D_15EE6C;
        func_0039C0E0((Battle39C0E0Object3*)self->unk30, 0);

        if (self != 0)
        {
            self->unk00 = (s32)D_15EE90;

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

struct Battle2944F0Object
{
    u8 unk00[0x24C];
    s8 unk24c;
};

u8 func_00290FD0(const BattleObjectB84* object);

void func_002944F0(BattleActor* self, s32 value)
{
    LibCharacterRecord* target2;
    Battle2944F0Object* target;

    if ((value == 0 && character_flags(self->record) & 5) || func_00290FD0((const BattleObjectB84*)self))
    {
        return;
    }

    target2 = self->record;

    if (value == 0)
    {
        if (character_flags(target2) & 2)
        {
            resident_sound_play_at((ResidentSound*)g_sound, 0x1B5, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
        }
    }

    target = (Battle2944F0Object*)self->unkba8;

    if (target != 0)
    {
        target->unk24c = 1;
        self->unkba8 = 0;
    }

    *(s32*)&self->unk6cc = 0;
    remove_character_flags(target2, 2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00294670);

u8 func_00290FD0(const BattleObjectB84* object);

struct Battle3BC5C0Object4;

void func_003BC5C0(Battle3BC5C0Object4* self);

void func_002949A0(BattleActor* self, s32 value)
{
    s32 state;

    if (value == 0 && self->unk5cc & 1 && D_1B6468->unk68->unk01 < 7)
    {
        LibCharacterRecord* target = self->record;
        u32 valuea8 = target->checksum_salt;
        s32 value8 = target->encoded_flags;

        if (target->flags_experience_checksum != (valuea8 ^ (target->encoded_experience ^ (value8 + valuea8))))
        {
            state = 5;
        }
        else
        {
            state = value8 ^ 0x7DE3F7E3;
        }

        if (state & 5 || !!func_00290FD0((const BattleObjectB84*)self))
        {
            return;
        }

        resident_sound_play_at((ResidentSound*)g_sound, 0x1B5, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
    }

    void* valueba4 = (void*)(s32)self->unkba4;

    if (valueba4 != 0)
    {
        func_003BC5C0((Battle3BC5C0Object4*)valueba4);
        self->unkba4 = 0;
    }

    self->unk6b0 = 0.0f;
    self->unk5cc &= ~1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00294AA0);

struct Battle294E40Object2;

struct Battle294E40Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle294E40Object2* unk1c;
    s32 unk20;
};

struct Battle294E40Object2
{
    s32 unk00[1];
};

extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00294E40(Battle294E40Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15ED70;

        if (self->unk1c != 0)
        {
            for (s32 i = 0; i < self->unk20; i++)
            {
                s32 state = self->unk1c->unk00[i];

                if (state >= 0 && resident_sound_is_active((ResidentSound*)g_sound, state) != 0)
                {
                    resident_sound_stop((ResidentSound*)g_sound, state, 0);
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

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00294F80);

s32 func_002952D0(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_002952E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_002955F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00295C00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00296390);

void func_00298730(void* object)
{
}

void func_00298740(void* object)
{
}

s32 func_00298750(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_00298760);

void func_0029D440(void* object)
{
}

struct Battle29D450Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
};

extern u8 D_16FDC0[];
extern u8 D_16FDE0[];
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
void* func_0029D450(Battle29D450Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16FDC0;
        self->unke8 = (s32)D_16FDE0;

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
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

s32 func_0029D540(void* object)
{
    return 0;
}

s32 func_0029D550(void* object)
{
    return 0;
}

s32 func_0029D560(void* object)
{
    return 0;
}

s32 func_0029D570(void* object)
{
    return 0;
}

void func_0029D580(void* object)
{
}

s32 func_0029D590(void* object)
{
    return 16;
}

void func_0029D5A0(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_0029D5B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_0029DC00);

struct Battle29E210Object2
{
    FieldVec4A unk00;
};

struct Battle29E210Object
{
    float unk00;
    u8 unk04[0x4];
    float unk08;
};

void func_003A5F90(void* object0, void* object1, s32 value2);

void func_0029EAA0(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

float func_0029E4C0(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

class BattleActor;

s32 func_00290C30(BattleActor* self);

float func_002A0720(void* object0, s32 value1);

float func_002928D0(void* object0, void* object1, s32 value2, s32 value3);

void func_0029E210(BattleActor* self, s32 value, s32 value2, s32 value3, Battle29E210Object* object, s32 value4, Battle29E210Object2* object2, s32 value5, u8 value6)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    BattleData_18_108* target = D_1B6468->unk18->unk108;

    if (target != 0 && target->unk16 == 7)
    {
        target->unk16 = 0;
    }

    if (value3 & 1)
    {
        if (value5 != 0)
        {
            if (object2 != 0)
            {
                vector = object2->unk00;
            }
            else
            {
                vector = self->position;
                vector.y -= 0.5f * self->unk698;
            }

            func_003A5F90(D_1B6468->unk18->unke8, &vector, 0);
        }

        if (value6 != 0)
        {
            func_0029EAA0(self, value, 1, 0, 0);
        }
    }

    if (value3 & 2)
    {
        if (value5 != 0)
        {
            if (object2 != 0)
            {
                vector2 = object2->unk00;
            }
            else
            {
                vector2 = self->position;
                vector2.y -= 0.5f * self->unk698;
            }

            func_003A5F90(D_1B6468->unk18->unke8, &vector2, 1);
        }

        if (value6 != 0)
        {
            func_0029E4C0(self, value2, 1, 0, 0);
        }
    }

    if (func_00290C30(self) == 0)
    {
        if (self->unk559 != 1)
        {
            if (!(character_flags(self->record) & 4))
            {
                goto block_26;
            }
        }
        else
        {
        block_26:

            if (value4 == 3)
            {
                func_002A0720(self, 7);
            }
            else if (value4 != 0)
            {
                func_002A0720(self, 6);
            }
        }

        if (object != 0)
        {
            if (D_1B6468->unk2c_bits.bit7 != 0)
            {
                object->unk00 *= 1.1f;
                object->unk08 *= 1.1f;
            }

            func_002928D0(self, object, value4, 1);
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_0029E4C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0028EC90", func_0029EAA0);
