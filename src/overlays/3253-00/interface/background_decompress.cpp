#include "overlays/3253-00/interface/background_decompress.h"
#include "overlays/3253-00/battle_debug.h"
#include "overlays/3253-00/system/battle_app.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/system/debug_memory.h"

struct Battle257730Object2;
struct Battle257A30Object2;
struct Battle257D70Object2;

extern u8 D_15A010[];

s32 func_00101580(s32 value0);

s32 func_00105B40(s32 value0, void* value1, s32 value2);

s32 func_00105C30(s32 value0, void* value1, void* value2, s32 value3, s32 value4);

struct Battle257730Object5
{
    u8 unk00[0x2C];
};

struct Battle257730Object4
{
    s32 unk00;
    u8 unk04[0x10];
    Battle257730Object5 unk14[48];
    s32 unk854;
    s32 unk858;
    u8 unk85c[0x4];
    u8 unk860;
};

struct Battle257730ObjectBits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 2;
    u8 bit6 : 2;
};

struct Battle257730Object
{
    union
    {
        u8 unk00;
        Battle257730ObjectBits0 unk00_bits;
    };
    u8 unk01[0x3];
    Battle257730Object2* unk04;
    s32 unk08;
    u8 unk0c[0x4];
    u8 unk10[1];
};

struct Battle257730Object2
{
    u8 unk00[0x8];
    s32 unk08;
};

/**
 * @brief Decode queued files in the time left of the current field. The time is extended when little has been done for ten frames.
 * @param self Decompressor.
 */
void update_decompressor(Battle257730Object4* self)
{
    u32 limit;
    s32 missing_size = 0;
    bool is_out_of_memory = false;

    if (*((u8*)func_0010E3B0() + 0x14C04) != 0)
    {
        limit = (TIMER0_COUNT / 0x20D + 1) * 0x20D - 0x28;
    }
    else
    {
        limit = (TIMER0_COUNT / 0x106 + 1) * 0x106 - 0x14;
    }

    TIMER0_COUNT;
    s32 decoded_size = 0;

    if (self->unk858 >= 10)
    {
        limit *= 2;
    }

    if (self->unk854 == -1)
    {
        choose_next_decompression((Battle257A30Object2*)self);
    }

    while (true)
    {
        if (TIMER0_COUNT >= limit || self->unk854 == -1)
        {
            break;
        }

        s32 decoder = func_00101580(func_0010E3B0());
        Battle257730Object* request = (Battle257730Object*)&self->unk14[self->unk854];

        if (request->unk00_bits.bit6 == 0)
        {
            Battle257730Object2* source = request->unk04;

            if (request->unk08 == 0)
            {
                request->unk08 = allocate_low_block((Battle1DF530Object*)(g_battle->app), source->unk08, 0x80);
                func_0013DAA0(0);
                request->unk00_bits.bit2 = 1;

                if (request->unk08 == 0)
                {
                    if (request->unk00_bits.bit3 == 0)
                    {
                        request->unk00_bits.bit1 = 1;
                        self->unk854 = -1;
                    }

                    missing_size = source->unk08;
                    is_out_of_memory = true;
                    continue;
                }
            }

            if (func_00105C30(decoder, request->unk10, source, request->unk08, 0) == 0)
            {
                func_115C20(420, D_3E11A0, 0x186B1, source->unk08, 0, 0, 0);
                func_001158F0(g_display);
            }

            request->unk00_bits.bit6++;
        }

        s32 size = (limit - TIMER0_COUNT - 1) * 0xC00;

        if (size <= 0)
        {
            size = 0xC00;
        }

        if (func_00105B40(decoder, request->unk10, size) != 0)
        {
            request->unk00_bits.bit1 = 1;
            choose_next_decompression((Battle257A30Object2*)self);
        }

        decoded_size += size;
    }

    if (self->unk854 != -1 && decoded_size <= 0x6000)
    {
        self->unk858++;
    }
    else
    {
        self->unk858 = 0;
    }

    if (g_battle->app->shows_debug_texts == 0)
    {
        return;
    }

    if (decoded_size > 0)
    {
        char message[0x80];
        battle_place_debug_print(100.0f, 428.0f);
        sprintf(message, D_3E11C0, self->unk860, decoded_size);
        func_004D9590(D_1B6644, message);
    }

    if (is_out_of_memory)
    {
        char message[0x80];
        battle_place_debug_print(200.0f, 410.0f);
        sprintf(message, D_3E11D0, missing_size);
        func_004D9590(D_1B6644, message);
    }
}

struct Battle257A30Object2
{
    u8 unk00[0x14];
    u8 unk14[2112];
    s32 unk854;
};

struct Battle257A30ObjectBits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 2;
    u8 bit6 : 2;
};

struct Battle257A30Object
{
    union
    {
        u8 unk00;
        Battle257A30ObjectBits0 unk00_bits;
    };
    u8 unk01[0xB];
    u32 unk0c;
    u8 unk10[0x1C];
};

/**
 * @brief Choose the unfinished request to decode next: lowest priority number first, then the oldest.
 * @param self Decompressor.
 */
void choose_next_decompression(Battle257A30Object2* self)
{
    s32 priority = 0;

    do
    {
        Battle257A30Object* request = (Battle257A30Object*)self->unk14;
        s32 index = 0;
        s32 best_index = -1;
        u32 lowest_serial = 0x7FFFFF6C;

        do
        {
            s32 flags = request->unk00;

            if (request->unk00_bits.bit4 == priority && flags & 1 && request->unk00_bits.bit1 == 0)
            {
                u32 serial = request->unk0c;

                if (serial < lowest_serial)
                {
                    lowest_serial = serial;
                    best_index = index;
                }
            }

            index++;
            request++;
        } while (index < 0x30);

        if (best_index >= 0)
        {
            self->unk854 = best_index;
            return;
        }

        priority++;
    } while (priority < 3);

    self->unk854 = -1;
}

struct Battle257AD0ObjectBits0
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle257AD0Object
{
    union
    {
        u8 unk00;
        Battle257AD0ObjectBits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
};

struct Battle257AD0Owner
{
    u8 unk00[0x860];
    u8 unk860;
};

/**
 * @brief Take the data out of a finished request and mark the request as unused.
 * @return Data, or 0 for a bad number.
 */
s32 take_decompressed_data(s32 value, s32 value2)
{
    if (value2 > 0x2F || value2 < 0)
    {
        return 0;
    }

    Battle257AD0Object* target = (Battle257AD0Object*)(value + value2 * 0x2C + 20);
    target->unk00_bits.bit0 = 0;
    ((Battle257AD0Owner*)value)->unk860--;
    s32 value8 = target->unk08;
    target->unk08 = 0;
    return value8;
}

struct Battle257B30ObjectBits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle257B30Object
{
    union
    {
        u8 unk00;
        Battle257B30ObjectBits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
};

/**
 * @brief Return the state of a decompression request.
 * @return 0 if ready, 1 for a bad number, 2 if unused, 3 if not finished, 4 if its data is missing.
 */
s32 get_decompression_state(s32 value, s32 value2)
{
    if (value2 >= 0x30 || value2 < 0)
    {
        return 1;
    }

    s32 state = value + value2 * 0x2C;
    Battle257B30Object* target = (Battle257B30Object*)(state + 20);

    if (!(target->unk00 & 1))
    {
        return 2;
    }

    if (target->unk00_bits.bit1 == 0)
    {
        return 3;
    }

    if (target->unk00_bits.bit2 != 0 && target->unk08 == 0)
    {
        return 4;
    }

    return 0;
}

struct Battle257BE0Object4
{
    u8 unk00[0x2C];
};

struct Battle257BE0Object3
{
    Battle257BE0Object4 unk00[1];
    u8 unk2c[0x830];
    u32 unk85c;
    u8 unk860;
};

struct Battle257BE0Object
{
    u8 unk00;
    u8 unk01[0x2B];
};

struct Battle257BE0Object2Bits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 2;
    u8 bit6 : 2;
};

struct Battle257BE0Object2
{
    union
    {
        u8 unk00;
        Battle257BE0Object2Bits0 unk00_bits;
    };
    u8 unk01[0x3];
    s32 unk04;
    s32 unk08;
    u32 unk0c;
};

/**
 * @brief Find the first unused entry.
 * @param self Owner of the entries.
 * @return Entry number, or -1 if all are used.
 */
static inline s32 find_free_entry(Battle257BE0Object3* self)
{
    Battle257BE0Object* entry = (Battle257BE0Object*)((s32)self + 20);

    for (s32 i = 0; i < 0x30; i++)
    {
        if (!(entry->unk00 & 1))
        {
            return i;
        }

        entry++;
    }

    return -1;
}

/**
 * @brief Queue data to be decoded in the background.
 * @param self Decompressor.
 * @return Request number, or -1 if all are used.
 */
s32 queue_decompression(Battle257BE0Object3* self, s32 value, s32 value2, s32 value3, s32 value4)
{
    Battle257BE0Object2* target2;
    s32 state = find_free_entry(self);

    if (state == -1)
    {
        return -1;
    }

    target2 = (Battle257BE0Object2*)((s32)&self->unk00[state] + 20);
    target2->unk00_bits.bit0 = 1;
    target2->unk00_bits.bit1 = 0;
    target2->unk00_bits.bit2 = 0;
    target2->unk00_bits.bit3 = value3;
    target2->unk00_bits.bit4 = value4;
    target2->unk00_bits.bit6 = 0;
    target2->unk04 = value;
    target2->unk08 = value2;
    self->unk85c++;

    if (!((s64)self->unk85c < 0x7FFFFF6B))
    {
        renumber_decompressions((Battle257D70Object2*)self);
    }

    target2->unk0c = self->unk85c;
    self->unk860++;
    return state;
}

struct Battle257D70Object2
{
    u8 unk00[0x14];
    u8 unk14[2120];
    u32 unk85c;
};

struct Battle257D70Object
{
    u8 unk00;
    u8 unk01[0xB];
    u32 unk0c;
    u8 unk10[0x1C];
};

/**
 * @brief Number the requests from 0 again in their old order, before the serial numbers run out.
 * @param self Decompressor.
 */
void renumber_decompressions(Battle257D70Object2* self)
{
    self->unk85c = 0;
    u32 last_serial = 0;

    for (s32 i = 0; i < 0x30; i++)
    {
        Battle257D70Object* oldest = 0;
        Battle257D70Object* request = (Battle257D70Object*)self->unk14;
        u32 lowest_serial = 0x30;
        s32 index = 0;

        do
        {
            if (request->unk00 & 1)
            {
                u32 serial = request->unk0c;

                if (serial <= lowest_serial && last_serial < serial)
                {
                    lowest_serial = serial;
                    oldest = request;
                }
            }

            index++;
            request++;
        } while (index < 0x30);

        if (oldest != 0)
        {
            u32 new_serial = self->unk85c;
            last_serial = oldest->unk0c;
            self->unk85c = new_serial + 1;
            oldest->unk0c = new_serial;
        }
    }
}

struct Battle257E10Object3
{
    u8 unk00[0x2C];
};

struct Battle257E10Object2
{
    s32 unk00;
    u8 unk04[0x10];
    Battle257E10Object3 unk14[1];
};

struct Battle257E10ObjectBits0
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle257E10Object
{
    union
    {
        u8 unk00;
        Battle257E10ObjectBits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
};

/**
 * @brief Free the buffers the decompressor has allocated and take it off its list.
 * @param self Decompressor.
 * @param delete_flag Above zero to free the memory too.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_decompressor(Battle257E10Object2* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15A010;

        for (s32 i = 0; i < 0x30; i++)
        {
            Battle257E10Object* entry = (Battle257E10Object*)&self->unk14[i];
            Battle257E10Object* request = entry;

            if (entry->unk00_bits.bit2 != 0)
            {
                s32 data = request->unk08;

                if (data != 0)
                {
                    free_debug_block((s32)data, D_3E11A0, 65);
                    FlushCache(0);
                    request->unk08 = 0;
                    entry->unk00_bits.bit2 = 0;
                    entry->unk00_bits.bit3 = 0;
                }
            }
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

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle257F40Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[2112];
    s32 unk854;
    s32 unk858;
    s32 unk85c;
    u8 unk860;
};

/**
 * @brief Create the decompressor without requests.
 * @param self Decompressor.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_decompressor(Battle257F40Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15A010;
    memset(self->unk14, 0, 0x840);
    self->unk854 = -1;
    self->unk85c = 0;
    self->unk858 = 0;
    self->unk860 = 0;
    return self;
}
