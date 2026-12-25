#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/effect_manager.h"

class BattleActor;

struct Battle3976C0Object2;

extern u8 D_16BB20[];
extern u8 D_16BBD4[];
extern u8 D_16BC18[];
extern u8 D_16C9E0[];
extern u8 D_16CA94[];
extern u8 D_16CAD8[];

void* func_003976C0(Battle3976C0Object2* self, s16 value);

float func_004CCBE0(void* object0, void* object1);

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
    (s32) func_003977D0((Battle3977D0Object*)this);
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

/**
 * @brief Show the spinning rings of a spell that starts. Their color depends on the side of the caster.
 * @param self Script of the spell.
 * @param direction Direction the rings face, or null for the direction of the caster.
 * @param delay Time before the rings appear.
 */
void create_magic_start_rings(BattleMagicScript* self, Battle386250Object7* direction, float delay)
{
    FieldVec4A facing;
    FieldVec4A position;
    BattleActor* owner = self->caster;

    if (direction == 0)
    {
        func_004CCBE0((void*)((s32)owner->sound_emitter + 0x30), &facing);
    }
    else
    {
        facing = direction->unk00;
    }

    Battle386250Object2* bone = (Battle386250Object2*)owner->control_joint2;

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

    if (battle_get_side(owner, owner) == 0)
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
        set_shared_texture((Battle39B040Object2*)target, 0x18, kind);
        target->func_slot24(&position);
        target->unk910 = facing;
        set_ring_shape((Battle3AE210Object*)target, color, color, 70.0f, 40.0f, 0.0f);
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
        target->unk82c = delay;
        bool added = false;

        if (target->func_slot108() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), target, 0, 2);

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
        set_shared_texture((Battle39B040Object2*)target2, 0x18, kind);
        target2->func_slot24(&position);
        target2->unk910 = facing;
        set_ring_shape((Battle3AE210Object*)target2, color, color, 120.0f, 90.0f, 0.0f);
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
        target2->unk82c = delay;
        bool added2 = false;

        if (target2->func_slot108() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), target2, 0, 2);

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

/**
 * @brief Destroy the magic ring model.
 * @param self Model to destroy.
 * @param flags Above zero to free the memory too.
 * @return The model.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00386730(Battle386730Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C9E0;
        self->unk640 = (s32)D_16CA94;
        self->unk838 = (s32)D_16CAD8;
        func_003976C0((Battle3976C0Object2*)self, 0);

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the object. */
BattleMagicStartRing::~BattleMagicStartRing()
{
}
