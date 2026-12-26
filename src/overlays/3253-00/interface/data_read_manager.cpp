#include "overlays/3253-00/interface/data_read_manager.h"
#include "overlays/3253-00/system/battle_app.h"
#include "overlays/3253-00/interface/background_decompress.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/battle_debug.h"
#include "overlays/3253-00/system/debug_memory.h"

struct Battle2587E0Object2;
struct Battle258890Object3;
struct Battle258A30Object5;
struct Battle258B80Object4;
struct Battle258DB0Object4;
struct Battle258F80Object3;
struct Battle259260Object2;
struct Battle259260Object4;
struct Battle2705C0Object6;

extern u8 D_15A060[];

s32 func_00103AF0(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

u8 func_00103F90(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7);

u8 func_00104320(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8);

struct Battle257FD0Request
{
    u8 unk00_0 : 1;
    u8 unk00_1 : 1;
    u8 unk00_2 : 1;
    u8 unk00_3 : 1;
    u8 unk00_4 : 1;
    u8 unk00_5 : 3;
    u8 unk01_0 : 2;
    u8 unk01_2 : 3;
    s16 unk02;
    u16 unk04;
    u8 unk06[0x6];
    s32 unk0c;
    s32 unk10;
    u8 unk14[0x8];
};

struct Battle257FD0Buffer
{
    u8 unk00_0 : 1;
    u8 unk00_1 : 1;
    u8 unk00_2 : 1;
    u8 unk00_3 : 1;
    u8 unk01[0x7];
    s32 unk08;
    u8 unk0c[0x20];
};

struct Battle257FD0Buffers
{
    u8 unk00[0x14];
    Battle257FD0Buffer unk14[48];
    s32 unk854;
};

struct Battle257FD0Object
{
    u8 unk00[0x18];
    Battle257FD0Request unk18[56];
    Battle257FD0Buffers* unk638;
    u8 unk63c[0x4];
    s32 unk640;
    s32 unk644;
    u8 unk648;
    u8 unk649;
    u8 unk64a;
    u8 unk64b;
    u8 unk64c;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Return a list entry.
 * @param list List to read.
 * @param index Entry number.
 * @return Entry.
 */
static inline Battle257FD0Buffer* get_buffer(Battle257FD0Buffers* list, s32 index)
{
    return (Battle257FD0Buffer*)(void*)&list->unk14[index];
}

/**
 * @brief Release the data of a buffer and mark the buffer as unused.
 * @param buffers Buffer list.
 * @param index Buffer number.
 */
static inline void release_buffer(Battle257FD0Buffers* buffers, s32 index)
{
    if (index > 0x2F || index < 0)
    {
        return;
    }

    if (!get_buffer(buffers, index)->unk00_0)
    {
        return;
    }

    if (get_buffer(buffers, index)->unk00_2 && get_buffer(buffers, index)->unk08 != 0)
    {
        free_debug_block((s32)get_buffer(buffers, index)->unk08, D_3E11A0, 65);
        func_0013DAA0(0);
        get_buffer(buffers, index)->unk08 = 0;
        get_buffer(buffers, index)->unk00_2 = 0;
        get_buffer(buffers, index)->unk00_3 = 0;
    }

    get_buffer(buffers, index)->unk00_0 = 0;

    if (buffers->unk854 == index)
    {
        buffers->unk854 = -1;
    }
}

/**
 * @brief Release the data of a request and its buffer.
 * @param self Request queue.
 * @param index Request number.
 */
static inline void release_request(Battle257FD0Object* self, s32 index)
{
    Battle257FD0Request* request = &self->unk18[index];

    if (request->unk00_3 && request->unk0c != 0)
    {
        free_debug_block((s32)request->unk0c, D_3E1200, 65);
        request->unk0c = 0;

        if (request->unk00_4 && request->unk02 != -1)
        {
            release_buffer(self->unk638, request->unk02);
        }

        request->unk00_3 = 0;
    }
}

/**
 * @brief Return the state of a buffer.
 * @param buffers Buffer list.
 * @param index Buffer number.
 * @return 0 if ready, 1 for a bad number, 2 if unused, 3 if not finished, 4 if its data is missing.
 */
static inline s32 get_buffer_state(Battle257FD0Buffers* buffers, s32 index)
{
    if (index > 0x2F || index < 0)
    {
        return 1;
    }

    Battle257FD0Buffer* buffer = &buffers->unk14[index];

    if (!buffer->unk00_0)
    {
        return 2;
    }

    if (!buffer->unk00_1)
    {
        return 3;
    }

    if (buffer->unk00_2 && buffer->unk08 == 0)
    {
        return 4;
    }

    return 0;
}

/** @brief Move the read requests on: start one file at a time, then unpack those that ask for it. */
void BattleDataReadManager::update()
{
    Battle257FD0Object* self = (Battle257FD0Object*)this;

    if (self->unk649 != 0)
    {
        return;
    }

    if (self->unk644 == -1)
    {
        choose_next_file_read((BattleDataReadManager*)self);
    }

    self->unk64c = 0;

    for (s32 i = 0; i < 0x38; i++)
    {
        Battle257FD0Request* request = &self->unk18[i];

        switch (request->unk01_2)
        {
        case 0:
            if (i == self->unk644 && !func_00102D90(D_1B6614))
            {
                if (g_battle->app->shows_debug_texts != 0)
                {
                    func_004D9590(D_1B6644, D_3E11F0);
                }

                if (start_file_read((Battle258890Object3*)self))
                {
                    request->unk01_2++;
                }
            }

            break;

        case 1:
            if (self->unk64a != 0 && !func_00103AF0(D_1B6614, request->unk04, request->unk0c, self->unk640, request->unk10, self->unk648))
            {
                self->unk64a = 0;
            }

            if (self->unk64a == 0)
            {
                if (!request->unk00_0)
                {
                    release_request(self, i);
                    request->unk01_2 = 4;
                }
                else
                {
                    self->unk644 = -1;
                    request->unk00_2 = 1;

                    if (request->unk00_4)
                    {
                        request->unk01_2 = 2;
                    }
                    else
                    {
                        request->unk01_2 = 4;
                        request->unk00_1 = 1;
                    }
                }
            }
            else if (g_battle->app->shows_debug_texts != 0)
            {
                func_004D9590(D_1B6644, D_3E1220);
            }

            break;

        case 2:
            request->unk02 = queue_decompression((Battle257BE0Object3*)self->unk638, request->unk0c, 0, 1, 1);

            if (request->unk02 != -1)
            {
                request->unk01_2++;
            }

            break;

        case 3:
            if (get_buffer_state(self->unk638, request->unk02) == 0)
            {
                if (request->unk00_3 && request->unk0c != 0)
                {
                    free_debug_block((s32)request->unk0c, D_3E1200, 573);
                    request->unk0c = 0;
                }

                request->unk00_1 = 1;
                request->unk01_2 = 4;
            }

            break;
        }
    }

    if (g_battle->app->shows_debug_texts != 0 && self->unk64c != 0)
    {
        battle_place_debug_print(48.0f, 410.0f);
        func_004D9590(D_1B6644, D_3E1248);
    }
}

#pragma pop

struct Battle2584D0Object4
{
    u8 unk00[0x1C];
};

struct Battle2584D0Object3
{
    Battle2584D0Object4 unk00[1];
    u8 unk1c[0x620];
    u32 unk63c;
    u8 unk640[0xB];
    u8 unk64b;
};

struct Battle2584D0ObjectBits1
{
    u8 bit0 : 2;
    u8 bit2 : 3;
    u8 bit5 : 3;
};

struct Battle2584D0Object
{
    u8 unk00;
    union
    {
        u8 unk01;
        Battle2584D0ObjectBits1 unk01_bits;
    };
    u8 unk02[0x1A];
};

struct Battle2584D0Object2Bits0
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

struct Battle2584D0Object2Bits1
{
    u8 bit0 : 2;
    u8 bit2 : 3;
    u8 bit5 : 3;
};

struct Battle2584D0Object2
{
    union
    {
        u8 unk00;
        Battle2584D0Object2Bits0 unk00_bits;
    };
    union
    {
        u8 unk01;
        Battle2584D0Object2Bits1 unk01_bits;
    };
    s16 unk02;
    s16 unk04;
    u8 unk06[0x2];
    u32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
};

/**
 * @brief Find the first request that is neither used nor in progress.
 * @param value Request queue.
 * @return Request number, or -1 if there is none.
 */
static inline s32 find_free(Battle2584D0Object3* value)
{
    Battle2584D0Object* target = (Battle2584D0Object*)((s32)value + 0x18);

    for (s32 i = 0; i < 0x38; i++, target++)
    {
        if (!(target->unk00 & 1))
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Queue a file to be read in the background.
 * @return Request number, or -1 if all are used.
 */
s32 queue_file_read(Battle2584D0Object3* value, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9)
{
    Battle2584D0Object2* target;
    s32 state = find_free(value);

    if (state == -1)
    {
        return -1;
    }

    target = (Battle2584D0Object2*)((s32)&value->unk00[state] + 0x18);
    target->unk00_bits.bit0 = 1;
    target->unk00_bits.bit1 = 0;
    target->unk00_bits.bit2 = 0;
    target->unk00_bits.bit3 = 0;
    target->unk00_bits.bit4 = value5;
    target->unk01_bits.bit0 = value9;
    target->unk01_bits.bit2 = 0;
    target->unk00_bits.bit5 = 0;
    target->unk00_bits.bit6 = value4;
    target->unk02 = -1;
    target->unk04 = value2;
    value->unk63c++;
    Battle2584D0Object2* target2 = target;

    if (!((s64)value->unk63c < 0x7FFFFF6B))
    {
        renumber_file_reads((Battle2587E0Object2*)value);
    }

    target2->unk08 = value->unk63c;
    target2->unk0c = value3;

    if (value6 == 0)
    {
        target2->unk10 = func_0011F340(D_1B6610, value2);
    }
    else
    {
        target2->unk10 = value6;
    }

    target2->unk14 = value8;
    target2->unk18 = value7;
    value->unk64b++;
    return state;
}

struct Battle258730ObjectBits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle258730Object
{
    union
    {
        u8 unk00;
        Battle258730ObjectBits0 unk00_bits;
    };
    u8 unk01;
    u8 unk02[0x6];
    u32 unk08;
    u8 unk0c[0x10];
};

/**
 * @brief Choose the file to read next: lowest priority number first, then the oldest.
 * @param self File reader.
 */
void choose_next_file_read(BattleDataReadManager* self)
{
    for (s32 i = 0; i < 3; i++)
    {
        Battle258730Object* request = (Battle258730Object*)self->requests;
        s32 index = 0;
        s32 best_index = -1;
        u32 lowest_serial = 0x7FFFFF6C;

        do
        {
            if ((request->unk01 & 3) == i)
            {
                if (request->unk00 & 1 && request->unk00_bits.bit1 == 0 && request->unk00_bits.bit2 == 0)
                {
                    u32 serial = request->unk08;

                    if (serial < lowest_serial)
                    {
                        lowest_serial = serial;
                        best_index = index;
                    }
                }
            }

            index++;
            request++;
        } while (index < 0x38);

        if (best_index >= 0)
        {
            self->current_request = best_index;
            return;
        }
    }

    self->current_request = -1;
}

struct Battle2587E0Object2
{
    u8 unk00[0x18];
    u8 unk18[1572];
    u32 unk63c;
};

struct Battle2587E0Object
{
    u8 unk00;
    u8 unk01[0x7];
    u32 unk08;
    u8 unk0c[0x10];
};

/**
 * @brief Number the requests from 0 again in their old order, before the serial numbers run out.
 * @param self File reader.
 */
void renumber_file_reads(Battle2587E0Object2* self)
{
    self->unk63c = 0;
    u32 last_serial = 0;

    for (s32 i = 0; i < 0x38; i++)
    {
        Battle2587E0Object* oldest = 0;
        Battle2587E0Object* request = (Battle2587E0Object*)self->unk18;
        u32 lowest_serial = 0x38;
        s32 index = 0;

        do
        {
            if (request->unk00 & 1)
            {
                u32 serial = request->unk08;

                if (serial <= lowest_serial && last_serial < serial)
                {
                    lowest_serial = serial;
                    oldest = request;
                }
            }

            index++;
            request++;
        } while (index < 0x38);

        if (oldest != 0)
        {
            u32 new_serial = self->unk63c;
            last_serial = oldest->unk08;
            self->unk63c = new_serial + 1;
            oldest->unk08 = new_serial;
        }
    }
}

/**
 * @brief Note that the resource queue has finished the current file.
 * @param argument Notification value; unused.
 */
void BattleDataReadManager::on_packet_complete(u32 argument)
{
    is_reading = 0;
}

struct Battle258890Object4
{
    u8 unk00[0x1C];
};

struct Battle258890Object3
{
    u8 unk00[0x18];
    Battle258890Object4 unk18[56];
    u8 unk638[0x8];
    s32 unk640;
    s32 unk644;
    s8 unk648;
    u8 unk649[0x1];
    s8 unk64a;
    u8 unk64b;
    s8 unk64c;
};

struct Battle258890ObjectBits0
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

struct Battle258890ObjectBits1
{
    u8 bit0 : 2;
    u8 bit2 : 3;
    u8 bit5 : 3;
};

struct Battle258890Object
{
    union
    {
        u8 unk00;
        Battle258890ObjectBits0 unk00_bits;
    };
    union
    {
        u8 unk01;
        Battle258890ObjectBits1 unk01_bits;
    };
    u8 unk02[0x2];
    u16 unk04;
    u8 unk06[0x6];
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
};

/**
 * @brief Allocate the buffer of the current request if needed and pass the request to the resource queue.
 * @param self File reader.
 * @return 1 if the read has started, otherwise 0.
 */
s32 start_file_read(Battle258890Object3* self)
{
    s32 is_queued;
    Battle258890Object* entry = (Battle258890Object*)&self->unk18[self->unk644];
    Battle258890Object* request = entry;

    if (entry->unk0c == 0)
    {
        request->unk0c = allocate_low_block((Battle1DF530Object*)(g_battle->app), request->unk10, 0x80);
        func_0013DAA0(0);

        if (request->unk0c == 0)
        {
            if (entry->unk00_bits.bit6 == 0)
            {
                entry->unk00_bits.bit5 = 1;
                entry->unk00_bits.bit1 = 1;
                request->unk01_bits.bit2 = 4;
                self->unk644 = -1;
            }

            self->unk64c = 1;
            return 0;
        }

        entry->unk00_bits.bit3 = 1;
    }

    self->unk640 = self->unk644 + 0x80000100;
    s32 sector = request->unk18;

    if (sector == 0)
    {
        is_queued = func_00104320(D_1B6614, request->unk04, request->unk0c, self->unk640, request->unk14, 0, request->unk10, 0, 1) & 0xFF;
        self->unk648 = 1;
    }
    else
    {
        is_queued = func_00103F90(D_1B6614, request->unk04, request->unk0c, sector, request->unk10, self->unk640, request->unk14, 0) & 0xFF;
        self->unk648 = 3;
    }

    if (is_queued == 0)
    {
        self->unk64a = 0;
        return 0;
    }

    self->unk64a = 1;
    return 1;
}

struct Battle258A30Object4
{
    u8 unk00[0x1C];
};

struct Battle258A30Object3
{
    u8 unk00[0x18];
    Battle258A30Object4 unk18[56];
    Battle258A30Object5* unk638;
    u8 unk63c[0xF];
    u8 unk64b;
};

struct Battle258A30ObjectBits0
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle258A30Object
{
    union
    {
        u8 unk00;
        Battle258A30ObjectBits0 unk00_bits;
    };
    u8 unk01[0x1];
    s16 unk02;
    u8 unk04[0x8];
    s32 unk0c;
};

struct Battle258A30Object2Bits0
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle258A30Object2
{
    union
    {
        u8 unk00;
        Battle258A30Object2Bits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
    u8 unk0c[0x20];
};

struct Battle258A30Object5
{
    u8 unk00[0x14];
    Battle258A30Object2 unk14[48];
    u8 unk854[0xC];
    u8 unk860;
};

/**
 * @brief Take the data out of a list entry and mark the entry as unused.
 * @param list List to change.
 * @param index Entry number.
 * @return Data, or 0 for a bad number.
 */
static inline s32 take_data(Battle258A30Object5* list, s32 index)
{
    if (index > 0x2F || index < 0)
    {
        return 0;
    }

    Battle258A30Object2* target = &list->unk14[index];
    target->unk00_bits.bit0 = 0;
    list->unk860--;
    s32 result = target->unk08;
    target->unk08 = 0;
    return result;
}

/**
 * @brief Take the data out of a finished read request and mark the request as unused.
 * @param self File reader.
 * @param index Request number.
 * @return Data, or 0 for a bad number.
 */
s32 take_file_read_data(Battle258A30Object3* self, s32 index)
{
    if (index > 0x37 || index < 0)
    {
        return 0;
    }

    Battle258A30Object* target = (Battle258A30Object*)&self->unk18[index];
    target->unk00_bits.bit0 = 0;
    self->unk64b--;
    s32 value2 = target->unk02;

    if (value2 == -1)
    {
        s32 result = target->unk0c;
        target->unk0c = 0;
        return result;
    }

    s32 result = take_data(self->unk638, value2);
    target->unk02 = -1;
    return result;
}

struct Battle258B00Object3
{
    u8 unk00[0x1C];
};

struct Battle258B00Object2
{
    u8 unk00[0x18];
    Battle258B00Object3 unk18[1];
};

struct Battle258B00ObjectBits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 3;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle258B00Object
{
    union
    {
        u8 unk00;
        Battle258B00ObjectBits0 unk00_bits;
    };
};

/**
 * @brief Return the state of a read request.
 * @param self File reader.
 * @return 0 if ready, 1 for a bad number, 2 if unused, 3 if not finished, 4 if there was no memory for it.
 */
s32 get_file_read_state(Battle258B00Object2* self, s32 value)
{
    if (value > 0x37 || value < 0)
    {
        return 1;
    }

    Battle258B00Object* target = (Battle258B00Object*)&self->unk18[value];
    s32 state = target->unk00 & 1;

    if (state == 0)
    {
        return 2;
    }

    if (state == 0 || target->unk00_bits.bit1 == 0)
    {
        return 3;
    }

    return target->unk00_bits.bit5 != 0 ? 4 : 0;
}

struct Battle258B80Object5
{
    u8 unk00[0x1C];
};

struct Battle258B80Object3
{
    u8 unk00[0x18];
    Battle258B80Object5 unk18[56];
    Battle258B80Object4* unk638;
    u8 unk63c[0x4];
    s32 unk640;
    s32 unk644;
    u8 unk648;
    u8 unk649[0x1];
    u8 unk64a;
};

struct Battle258B80ObjectBits0
{
    u8 bit0 : 1;
    u8 bit1 : 2;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle258B80ObjectBits1
{
    u8 bit0 : 2;
    u8 bit2 : 3;
    u8 bit5 : 3;
};

struct Battle258B80Object
{
    union
    {
        u8 unk00;
        Battle258B80ObjectBits0 unk00_bits;
    };
    union
    {
        u8 unk01;
        Battle258B80ObjectBits1 unk01_bits;
    };
    s16 unk02;
    u16 unk04;
    u8 unk06[0x6];
    s32 unk0c;
    s32 unk10;
};

struct Battle258B80Object6
{
    u8 unk00[0x2C];
};

struct Battle258B80Object4
{
    u8 unk00[0x14];
    Battle258B80Object6 unk14[48];
    s32 unk854;
};

struct Battle258B80Object2Bits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle258B80Object2
{
    union
    {
        u8 unk00;
        Battle258B80Object2Bits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
};

/**
 * @brief Cancel a read request and free its data. A file that is being read is freed later by the update.
 * @param self File reader.
 * @param index Request number.
 */
void cancel_file_read(Battle258B80Object3* self, s32 index)
{
    if (index >= 0x38 || index < 0)
    {
        return;
    }

    bool can_release;
    Battle258B80Object4* decompressor;
    s32 decompression;
    Battle258B80Object* request;
    Battle258B80Object2* entry;
    request = (Battle258B80Object*)&self->unk18[index];

    if (request->unk00 & 1)
    {
        can_release = true;
        request->unk00_bits.bit0 = 0;

        if (self->unk644 == index)
        {
            self->unk644 = -1;

            if (self->unk64a == 1)
            {
                func_00103FD0(D_1B6614, request->unk04, request->unk0c, self->unk640, request->unk10, self->unk648);
                self->unk64a = 0;
                can_release = false;
            }
        }

        if (can_release)
        {
            if (request->unk00_bits.bit3 != 0 && request->unk0c != 0)
            {
                free_debug_block((s32)request->unk0c, D_3E1200, 65);
                request->unk0c = 0;

                if (request->unk00_bits.bit4 != 0)
                {
                    decompression = request->unk02;

                    if (decompression != -1)
                    {
                        decompressor = self->unk638;

                        if (decompression < 0x30 && decompression >= 0)
                        {
                            entry = (Battle258B80Object2*)&decompressor->unk14[decompression];

                            if (entry->unk00_bits.bit0 != 0)
                            {
                                if (entry->unk00_bits.bit2 != 0 && entry->unk08 != 0)
                                {
                                    free_debug_block((s32)entry->unk08, D_3E11A0, 65);
                                    func_0013DAA0(0);
                                    entry->unk08 = 0;
                                    entry->unk00_bits.bit2 = 0;
                                    entry->unk00_bits.bit3 = 0;
                                }

                                entry->unk00_bits.bit0 = 0;

                                if (decompressor->unk854 == decompression)
                                {
                                    decompressor->unk854 = -1;
                                }
                            }
                        }
                    }
                }

                request->unk00_bits.bit3 = 0;
            }

            request->unk01_bits.bit2 = 4;
        }
    }
}

struct Battle258DB0Object5
{
    u8 unk00[0x1C];
};

struct Battle258DB0Object
{
    u8 unk00[0x18];
    Battle258DB0Object5 unk18[56];
    Battle258DB0Object4* unk638;
    s32 unk63c;
    u8 unk640[0x4];
    s32 unk644;
    u8 unk648[0x1];
    s8 unk649;
    s8 unk64a;
    s8 unk64b;
};

struct Battle258DB0Object2Bits0
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle258DB0Object2
{
    union
    {
        u8 unk00;
        Battle258DB0Object2Bits0 unk00_bits;
    };
    u8 unk01[0x1];
    s16 unk02;
    u8 unk04[0x8];
    s32 unk0c;
};

struct Battle258DB0Object3Bits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle258DB0Object3
{
    union
    {
        u8 unk00;
        Battle258DB0Object3Bits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
    u8 unk0c[0x20];
};

struct Battle258DB0Object4
{
    u8 unk00[0x14];
    Battle258DB0Object3 unk14[48];
    s32 unk854;
};

s32 memset_guess(void* value0, s32 value1, s32 value2);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Return a list entry.
 * @param list List to read.
 * @param index Entry number.
 * @return Entry.
 */
static inline Battle258DB0Object3* get_entry(Battle258DB0Object4* list, s32 index)
{
    return (Battle258DB0Object3*)(void*)&list->unk14[index];
}

/**
 * @brief Release the data of a list entry and mark the entry as unused.
 * @param list List to change.
 * @param index Entry number.
 */
static inline void clear_entry(Battle258DB0Object4* list, s32 index)
{
    if (index < 0x30 && index >= 0)
    {
        if (get_entry(list, index)->unk00_bits.bit0 != 0)
        {
            if (get_entry(list, index)->unk00_bits.bit2 != 0 && get_entry(list, index)->unk08 != 0)
            {
                free_debug_block((s32)get_entry(list, index)->unk08, D_3E11A0, 65);
                func_0013DAA0(0);
                get_entry(list, index)->unk08 = 0;
                get_entry(list, index)->unk00_bits.bit2 = 0;
                get_entry(list, index)->unk00_bits.bit3 = 0;
            }

            get_entry(list, index)->unk00_bits.bit0 = 0;

            if (list->unk854 == index)
            {
                list->unk854 = -1;
            }
        }
    }
}

/**
 * @brief Free the data of all requests and start again with an empty list.
 * @param self File reader.
 */
void reset_file_reader(Battle258DB0Object* self)
{
    for (s32 index = 0; index < 0x38; index++)
    {
        Battle258DB0Object2* request = (Battle258DB0Object2*)&self->unk18[index];

        if (request->unk00_bits.bit3 != 0 && request->unk0c != 0)
        {
            free_debug_block((s32)request->unk0c, D_3E1200, 65);
            request->unk0c = 0;

            if (request->unk00_bits.bit4 != 0)
            {
                if (request->unk02 != -1)
                {
                    clear_entry(self->unk638, request->unk02);
                }
            }

            request->unk00_bits.bit3 = 0;
        }
    }

    memset_guess(self->unk18, 0, 0x620);
    self->unk644 = -1;
    self->unk63c = 0;
    self->unk64a = 0;
    self->unk649 = 0;
    self->unk64b = 0;
}
#pragma pop

struct Battle258F80Object5Bits0
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle258F80Object5
{
    union
    {
        u8 unk00;
        Battle258F80Object5Bits0 unk00_bits;
    };
    u8 unk1[0x1];
    s16 unk2;
    u8 unk4[0x8];
    s32 unkc;
    u8 unk10[0xC];
};

struct Battle258F80Object
{
    s32 unk00;
    u8 unk04[0x10];
    s32 unk14;
    Battle258F80Object5 unk18[56];
    Battle258F80Object3* unk638;
};

struct Battle258F80Object6
{
    u8 unk00[0x2C];
};

struct Battle258F80Object3
{
    u8 unk00[0x14];
    Battle258F80Object6 unk14[48];
    s32 unk854;
};

struct Battle258F80Object4Bits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle258F80Object4
{
    union
    {
        u8 unk00;
        Battle258F80Object4Bits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Return a list entry.
 * @param list List to read.
 * @param index Entry number.
 * @return Entry.
 */
static inline Battle258F80Object4* get_entry(Battle258F80Object3* list, s32 index)
{
    return (Battle258F80Object4*)(void*)&list->unk14[index];
}

/**
 * @brief Release the data of a list entry and mark the entry as unused.
 * @param list List to change.
 * @param index Entry number.
 */
static inline void clear_entry(Battle258F80Object3* list, s32 index)
{
    if (index < 0x30 && index >= 0)
    {
        if (get_entry(list, index)->unk00_bits.bit0 != 0)
        {
            if (get_entry(list, index)->unk00_bits.bit2 != 0 && get_entry(list, index)->unk08 != 0)
            {
                free_debug_block((s32)get_entry(list, index)->unk08, D_3E11A0, 65);
                func_0013DAA0(0);
                get_entry(list, index)->unk08 = 0;
                get_entry(list, index)->unk00_bits.bit2 = 0;
                get_entry(list, index)->unk00_bits.bit3 = 0;
            }

            get_entry(list, index)->unk00_bits.bit0 = 0;

            if (list->unk854 == index)
            {
                list->unk854 = -1;
            }
        }
    }
}

/** @brief Free the data of all requests. */
BattleDataReadManager::~BattleDataReadManager()
{
    Battle258F80Object* self = (Battle258F80Object*)this;

    for (s32 i = 0; i < 0x38; i++)
    {
        Battle258F80Object5* request = &self->unk18[i];

        if (request->unk00_bits.bit3 != 0 && request->unkc != 0)
        {
            free_debug_block((s32)request->unkc, D_3E1200, 65);
            request->unkc = 0;

            if (request->unk00_bits.bit4 != 0)
            {
                if (request->unk2 != -1)
                {
                    clear_entry((Battle258F80Object3*)decompressor, request->unk2);
                }
            }

            request->unk00_bits.bit3 = 0;
        }
    }
}
#pragma pop

/**
 * @brief Create the file reader without requests.
 * @param decompressor Decompressor used for files that have to be unpacked.
 */
BattleDataReadManager::BattleDataReadManager(BattleDecompressor* decompressor)
{
    memset(requests, 0, sizeof(requests));
    current_request = -1;
    next_serial = 0;
    is_reading = 0;
    is_paused = 0;
    request_count = 0;
    this->decompressor = decompressor;
}

struct Battle259260Object2
{
    u8 unk00[0x78];
    Battle259260Object4* unk78[1];
};

struct Battle259260Object5
{
    u8 unk00[0x20];
    u8 unk20[12];
    float unk2c;
};

struct Battle259260Object4Bits542
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle259260Object4
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0x10];
    FieldVec4A unk20;
    u8 unk30[0x264];
    u8 unk294[686];
    union
    {
        u8 unk542;
        Battle259260Object4Bits542 unk542_bits;
    };
    u8 unk543[0xB];
    u8 unk54e;
    u8 unk54f[0x11];
};

struct Battle259260Object6
{
    u8 unk00[0x40];
};

struct Battle259260Object7
{
    u8 unk00[0x40];
};

void set_model_color_factor(Battle2705C0Object6* self, const FieldVec4A* color, s32 index);

/**
 * @brief Return the scene of the battle.
 * @param battle Battle root.
 * @return Scene.
 */
static inline BattleData_18* get_scene(const BattleState* battle)
{
    return battle->app;
}

/**
 * @brief Return the ticks of the current frame.
 * @param battle Battle root.
 * @return Ticks of the frame.
 */
static inline float get_unk58(const BattleState* battle)
{
    return battle->frame_ticks;
}

/** @brief Fade out actors that come too close to the camera and fade them in again when they are gone. */
void FieldLinkFastForwardRequest::update()
{
    Battle259260Object5* self = (Battle259260Object5*)this;
    Battle259260Object6 projection;
    Battle259260Object7 view;
    FieldVec4A faded_color;
    FieldVec4A restored_color;
    s32 index;
    BattleState* battle = g_battle;
    s32 phase = battle->status->phase;

    if (phase <= 0 || phase >= 9)
    {
        return;
    }

    Battle259260Object2* characters = (Battle259260Object2*)battle->app->characters;
    BattleCamera* camera = get_scene(battle)->camera;

    if (camera == 0 || characters == 0)
    {
        return;
    }

    if (g_hidden_actor_count > 0)
    {
        if (camera->occlusion_step == 0)
        {
            camera->occlusion_step = 1;
        }
    }
    else if (camera->occlusion_step == 2)
    {
        camera->occlusion_step = 3;
    }

    float radius = 78.0f * camera->distance_scale;
    self->unk2c = radius;

    if (!(radius <= 170.0f))
    {
        self->unk2c = 170.0f;
    }
    else if (radius < 60.0f)
    {
        self->unk2c = 60.0f;
    }

    float transform_scale = func_004711A0(camera->camera, &projection, &view);
    g_shape_test_mask = 0xFF;
    g_second_shape_test_mask = 0xFF;
    index = 0;
    float alpha_step = 0.125f * get_unk58(g_battle);

    do
    {
        Battle259260Object4* actor = characters->unk78[index];

        if (actor != 0 && actor->unk0f == 0 && actor->unk542_bits.bit5 == 0 && actor->unk54e != 0)
        {
            if (func_00470C70(actor->unk294, self->unk20, &projection, transform_scale) != 0)
            {
                faded_color = actor->unk20;
                float lower_alpha = faded_color.w - alpha_step;
                faded_color.w = lower_alpha;

                if (lower_alpha < 0.0f)
                {
                    faded_color.w = 0.0f;
                }

                set_model_color_factor((Battle2705C0Object6*)actor, (const FieldVec4A*)&faded_color, 0);
            }
            else
            {
                restored_color = actor->unk20;
                float higher_alpha = restored_color.w + alpha_step;
                restored_color.w = higher_alpha;

                if (!(higher_alpha <= 1.0f))
                {
                    restored_color.w = 1.0f;
                }

                set_model_color_factor((Battle2705C0Object6*)actor, (const FieldVec4A*)&restored_color, 0);
            }
        }

        index++;
    } while (index < 0xB);
}

struct Battle2594B0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[0xC];
    FieldVec4A unk20;
};

/**
 * @brief Create the object that fades actors close to the camera.
 * @param self Near actor fader.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_near_actor_fade(Battle2594B0Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15A060;
    clear_vector((LibVector4*)&self->unk20);
    return self;
}
