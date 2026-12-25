#include "overlays/3454-00/characters/support_auto_complement.h"
#include "overlays/3454-00/battle_body_parts.h"

class Battle2AF710Object2;
struct Battle2AF710Object5;
struct Battle2AF710Object6;

extern u8 D_15F9D8[];
extern s32 D_1B666C;

s32 func_002B11F0(s32 value0);

void func_004BD9D0(u32 value0, s32 value1, u32 value2, s32 value3, s32 value4, s32 value5);

s32 func_004BDA30(s32 value0, void* object1, s32 value2);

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
s32 construct_motion_blend(void* blend, void* animation, float duration, void* resource)
{
    Battle2AF710Object4* self = (Battle2AF710Object4*)blend;
    Battle2AF710Object5* animation_data = (Battle2AF710Object5*)animation;
    s32 i;
    Battle2AF710Object* entry;
    s32 saved_count;
    Battle2AF710Object2* channel;
    Battle2AF710Object3* new_track;
    s32 heap;
    s32 size;
    Battle2AF710Object6* channel_entry;
    Battle2AF710Object7 rotation;
    Battle2AF710Object* entries;
    self->unk0c = (s32)D_15F9D8;
    self->unk00 = animation_data;
    self->unk04 = 0;
    entries = (Battle2AF710Object*)operator new[](0x3000, 0);
    saved_count = 0;
    s32 channel_count = animation_data->unk38;
    entry = entries;

    for (i = 0; i < channel_count; i++)
    {
        channel = (Battle2AF710Object2*)func_004BDA30((s32)animation_data, (void*)i, 0);
        channel_entry = animation_data->get_unk50();

        if (channel_entry != 0 && channel_entry->unk00 == 6 &&
            !(entry->unk00 = i, entry->unk04 = channel_entry->unk00, entry->unk06 = channel_entry->unk02, entry->unk07 = channel_entry->unk03,
              entry->unk08 = channel, new_track = (Battle2AF710Object3*)func_002B11F0(D_1B666C), new_track->func_slot0C((s16)channel->func_slot64() + 1),
              channel->func_slot50((s32)&rotation, 0.0f), new_track->func_slot20((s32)&rotation, 0.0f, 0, 0),
              func_004BD9D0((s32)animation_data, i, (s32)new_track, 1, 4, channel_entry->unk03), saved_count++, entry++, saved_count <= 0x3FF))
        {
            break;
        }
    }

    self->unk08 = saved_count;

    if (saved_count > 0)
    {
        heap = (s32)resident_exchange_allocation_heap(0);
        size = saved_count * 0xC;
        self->unk04 = (s32) operator new[](size, 0);
        resident_exchange_allocation_heap((void*)heap);
        s32 saved = self->unk04;

        if (saved != 0)
        {
            memcpy((void*)saved, (void*)entries, size);
        }
    }

    operator delete(entries);
    return (s32)self;
}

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
