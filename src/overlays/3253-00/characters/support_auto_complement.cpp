#include "overlays/3253-00/characters/support_auto_complement.h"
#include "overlays/3454-00/battle_body_parts.h"

class Battle2AF710Object2;
struct Battle2AF710Object5;
struct Battle2AF710Object6;

extern u8 D_15B028[];
extern s32 D_1B6698;

s32 func_002B6450(s32 value0);

void func_0048D9C0(u32 value0, s32 value1, u32 value2, s32 value3, s32 value4, s32 value5);

s32 func_0048DA20(s32 value0, void* object1, s32 value2);

struct Battle2AF710Object4
{
    Battle2AF710Object5* unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

struct Battle2AF710Object
{
    s32 unk00;
    s16 unk04;
    u8 unk06;
    u8 unk07;
    Battle2AF710Object2* unk08;
};

struct Battle2AF710Object5
{
    u8 unk00[0x38];
    s32 unk38;
    u8 unk3c[0x14];
    Battle2AF710Object6* unk50;

    Battle2AF710Object6* get_unk50() const
    {
        return unk50;
    }
};

class Battle2AF710Object2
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

    virtual void func_slot50(s32 value0, float value1);

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual s32 func_slot64();
};

struct Battle2AF710Object6
{
    s16 unk00;
    u8 unk02;
    u8 unk03;
};

class Battle2AF710Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);
};

struct Battle2AF710Object7
{
    u8 unk00[0x10];
};

/**
 * @brief Construct the blend from one motion to the next.
 *
 * Every rotation channel gets a new track that starts at the present pose. The old entries are kept to put them back
 * later.
 *
 * @param blend Blend to construct.
 * @param animation Animation to change.
 * @param duration Frames to blend over; not used here.
 * @param resource Motion to blend to; not used here.
 * @return The blend.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
// ASIDE s32 construct_motion_blend(void* blend, void* animation, float duration, void* resource)
s32 construct_motion_blend(void* blend, void* animation, float duration, void* resource);
/**
 * @brief Return a section of a motion.
 * @param self Motion to read.
 * @param index Section number.
 * @return Section, or 0 if there is none.
 */
s32 get_motion_section(BattleBodyPart* self, s32 index)
{
    if (index >= self->section_count || index < 0)
    {
        return 0;
    }

    return self->sections + index * 8;
}
