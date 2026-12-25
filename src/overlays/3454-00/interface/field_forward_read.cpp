#include "overlays/3454-00/interface/field_forward_read.h"
#include "overlays/3454-00/interface/data_read_manager.h"
#include "overlays/3454-00/system/battle_app.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"

struct Battle1DF2F0Object;
struct Battle251590Object4;
struct Battle2584D0Object3;

struct Battle251450Object2
{
    s32 unk00;
    s32 unk04;
    u8 unk08;
    s8 unk09;
    u8 unk0a[0x2];
};

struct Battle251450Object5
{
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03[0x9];
    s32 unk0c;
    s32 unk10;
    void* unk14;
};

struct Battle251450Object3
{
    u8 unk00[0x14];
    Battle251450Object5 unk14[8];
    u8 unkd4[0x4];
    s32 unkd8;
};

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

/**
 * @brief List the field files that were read in time, so that the field can use them when the battle ends.
 * Files in heaps that are about to go away are copied first.
 * @param self Reader of the field's files.
 */
void hand_over_field_files(Battle251450Object3* self)
{
    Battle251450Object2* file = (Battle251450Object2*)g_battle->app->field_files;
    s32 file_count = 0;

    for (s32 index = 0; index < self->unkd8; index++)
    {
        if (self->unk14[index].unk00 >= 0xFF && self->unk14[index].unk14 != 0)
        {
            s32 size = self->unk14[index].unk0c;

            if (self->unk14[index].unk02 != 0)
            {
                s32 block = allocate_low_block((Battle1DF530Object*)(g_battle->app), size, 0x80);

                if (block != 0)
                {
                    memcpy_guess(block, self->unk14[index].unk10, size);
                }

                func_00100B40(self->unk14[index].unk14);
                self->unk14[index].unk14 = (void*)block;
                self->unk14[index].unk10 = block;
            }

            s32 data = self->unk14[index].unk10;

            if (data != 0)
            {
                file->unk00 = data;
                file_count++;
                file->unk04 = size;
                file->unk08 = self->unk14[index].unk01;
                file->unk09 = 1;
                file++;
            }
        }
    }

    g_battle->app->field_file_count = file_count;
}

struct Battle251590Object3
{
    u8 unk00[0x14];
    s8 unk14;
    u8 unk15[0x3];
    s16 unk18;
    u8 unk1a[0xBE];
    s32 unkd8;
    u8 unkdc[0x8];
    Battle251590Object4* unke4;
};

struct Battle251590Object5
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
};

struct Battle251590Object4
{
    u8 unk00[0x7E0];
    Battle251590Object5 unk7e0[1];
    u8 unk7f0[0xFF0];
    u8 unk17e0;
};

struct Battle251590Object2
{
    s8 unk00;
    u8 unk01;
    u8 unk02[0x2];
    s16 unk04;
    u8 unk06[0x6];
    s32 unk0c;
    u8 unk10[0x8];
};

/**
 * @brief List the files the field needs next: its overlay and the files the field has asked for.
 * @param self Reader of the field's files.
 */
void list_field_files(Battle251590Object3* self)
{
    Battle251590Object2* entry = (Battle251590Object2*)&self->unk14;
    entry->unk00 = 1;
    entry->unk04 = 0x42B;
    entry->unk0c = resident_get_resource_size(g_resource_archive, 0x42B);
    self->unkd8++;
    s32 count = self->unke4->unk17e0;
    entry++;

    for (s32 i = 0; i < count; i++)
    {
        entry->unk00 = 1;
        entry->unk01 = self->unke4->unk7e0[i].unk08;
        entry->unk04 = self->unke4->unk7e0[i].unk00;
        entry->unk0c = self->unke4->unk7e0[i].unk04;
        self->unkd8++;
        entry++;
    }
}

struct Battle251B40Request
{
    u8 unk00_0 : 1;
    u8 unk00_1 : 1;
    u8 unk00_2 : 3;
    u8 unk00_5 : 1;
    u8 unk01[0x1];
    s16 unk02;
    u8 unk04[0x8];
    s32 unk0c;
    u8 unk10[0xC];
};

struct Battle251B40Buffer
{
    u8 unk00_0 : 1;
    u8 unk01[0x7];
    s32 unk08;
    u8 unk0c[0x20];
};

struct Battle251B40Buffers
{
    u8 unk00[0x14];
    Battle251B40Buffer unk14[48];
};

struct Battle251B40Queue
{
    u8 unk00[0x18];
    Battle251B40Request unk18[56];
    Battle251B40Buffers* unk638;
};

struct Battle251B40Entry
{
    u8 unk00;
    u8 unk01[0x1];
    s8 unk02;
    u8 unk03[0x1];
    u16 unk04;
    u8 unk06[0x2];
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
};

struct Battle251B40Object
{
    u8 unk00[0x14];
    Battle251B40Entry unk14[8];
    u8 unkd4[0x4];
    s32 unkd8;
    s32 unkdc;
    Battle251B40Queue* unke0;
    u8 unke4[0x4];
    u8 unke8_0 : 1;
    u8 unke8_1 : 1;
};

/**
 * @brief Return the state of a queued request.
 * @param queue Request queue.
 * @param index Request number.
 * @return 0 if ready, 1 for a bad number, 2 if unused, 3 if not finished, 4 if its flag bit 5 is set.
 */
static inline s32 get_request_state(Battle251B40Queue* queue, s32 index)
{
    if (index > 0x37 || index < 0)
    {
        return 1;
    }

    Battle251B40Request* request = &queue->unk18[index];
    s32 used = request->unk00_0;

    if (!used)
    {
        return 2;
    }

    if (!used || !request->unk00_1)
    {
        return 3;
    }

    if (request->unk00_5)
    {
        return 4;
    }

    return 0;
}

/**
 * @brief Take the data out of a buffer and mark the buffer as unused.
 * @param buffers Buffer list.
 * @param index Buffer number.
 * @return Data, or 0 for a bad number.
 */
static inline s32 take_buffer(Battle251B40Buffers* buffers, s32 index)
{
    if (index > 0x2F || index < 0)
    {
        return 0;
    }

    Battle251B40Buffer* buffer = &buffers->unk14[index];
    buffer->unk00_0 = 0;
    s32 result = buffer->unk08;
    buffer->unk08 = 0;
    return result;
}

/**
 * @brief Take the data out of a request and mark the request as unused.
 * @param queue Request queue.
 * @param index Request number.
 * @return Data of the request or of its buffer, or 0 for a bad number.
 */
static inline s32 take_request(Battle251B40Queue* queue, s32 index)
{
    s32 result;

    if (index > 0x37 || index < 0)
    {
        return 0;
    }

    Battle251B40Request* request = &queue->unk18[index];
    request->unk00_0 = 0;
    s32 buffer = request->unk02;

    if (buffer == -1)
    {
        result = request->unk0c;
        request->unk0c = 0;
    }
    else
    {
        result = take_buffer(queue->unk638, buffer);
        request->unk02 = -1;
    }

    return result;
}

/**
 * @brief Find memory for the field's files and read them, without taking memory the battle still needs.
 * @param self Reader of the field's files.
 * @return True once every file is read or given up.
 */
bool read_field_files(Battle251B40Object* self)
{
    s32 finished = 0;
    s32 loaded = 0;

    for (s32 i = self->unkdc; i < self->unkd8; i++)
    {
        if (i != 0 && self->unk14[i].unk00 != 0xFF && self->unk14[i].unk00 != 0)
        {
            self->unkdc = i;
            break;
        }
    }

    for (s32 i = 0; i < self->unkd8; i++)
    {
        switch (self->unk14[i].unk00)
        {
        case 0:
            break;

        case 1:
        {
            s32 memory = self->unk14[i].unk14;
            s32 size = self->unk14[i].unk0c;

            if ((i == self->unkdc || i == 0) && memory == 0)
            {
                if (D_1B6684 != 0 && D_1B6684 != g_battle->app->packet_heap)
                {
                    memory = func_00113710(D_1B6684, size + 0x80);

                    if (memory != 0)
                    {
                        s32 spare = func_00113710(D_1B6684, 0x6000);

                        if (spare != 0)
                        {
                            func_001134C0(spare);
                        }
                        else
                        {
                            func_001134C0(memory);
                            memory = 0;
                        }
                    }
                }

                if (memory != 0)
                {
                    func_00121FE0(0);
                    self->unk14[i].unk02 = 1;
                    self->unk14[i].unk10 = (memory + 0x7F) & ~0x7F;
                }
                else
                {
                    s32 heap = g_battle->app->packet_heap;

                    if (heap != 0)
                    {
                        memory = func_001135B0(heap, size + 0x80);
                        func_00121FE0(0);

                        if (memory != 0)
                        {
                            s32 spare = func_00113710(heap, 0x30000);

                            if (spare != 0)
                            {
                                func_001134C0(spare);
                                self->unk14[i].unk02 = 1;
                                self->unk14[i].unk10 = (memory + 0x7F) & ~0x7F;
                            }
                            else
                            {
                                func_001134C0(memory);
                                memory = 0;
                            }
                        }
                    }

                    if (memory == 0)
                    {
                        memory = allocate_high_block((Battle1DF2F0Object*)g_battle->app, size, 0x80);

                        if (memory != 0)
                        {
                            if (g_battle->app->packet_heap != 0)
                            {
                                self->unk14[i].unk10 = memory;
                            }
                            else
                            {
                                s32 spare = malloc_guess(0x28000);

                                if (spare != 0)
                                {
                                    func_00139928(spare);
                                    self->unk14[i].unk10 = memory;
                                }
                                else
                                {
                                    func_00139928(memory);
                                    memory = 0;
                                }
                            }
                        }
                    }
                }

                self->unk14[i].unk14 = memory;
            }

            if (memory != 0)
            {
                s32 request = queue_file_read((Battle2584D0Object3*)self->unke0, self->unk14[i].unk04, self->unk14[i].unk10, 0, 0, size, 0, 0x34BC0, 1);

                if (request != -1)
                {
                    self->unk14[i].unk08 = request;
                    self->unk14[i].unk00++;
                    break;
                }
            }

            if (i != 0 && g_battle->status->phase >= 9)
            {
                if (memory != 0)
                {
                    func_00139928(memory);
                    self->unk14[i].unk14 = 0;
                    self->unk14[i].unk10 = 0;
                }

                self->unk14[i].unk00 = 0xFF;
            }

            break;
        }

        case 2:
            if (get_request_state(self->unke0, self->unk14[i].unk08) == 0)
            {
                take_request(self->unke0, self->unk14[i].unk08);
                self->unk14[i].unk00 = 0xFF;
            }

            break;

        default:
            finished++;
            break;
        }

        if (self->unk14[i].unk10 != 0)
        {
            loaded++;
        }
    }

    self->unkdc++;

    if (self->unkdc >= self->unkd8)
    {
        self->unkdc = 0;
    }

    if (loaded >= self->unkd8)
    {
        self->unke8_1 = 1;
    }

    if (finished >= self->unkd8)
    {
        return true;
    }

    return false;
}

struct Battle255530Entry
{
    u8 unk00[0x18];
};

/** List object that loads eight files, with vtable D_15E9A0 in main data. */
class BattleEndFileLoader : public LibListObject
{
public:
    BattleEndFileLoader()
    {
    step = 0;
    file_count = 0;
    next_file = 0;
    file_reader = (s32)g_battle->app->file_reader;
    requested_files = (void*)resident_find_entry(resident_get_entry_table(resident_get_system()), 6);
    is_finished = 0;
    has_all_memory = 0;
    memset_guess(files, 0, sizeof(files));
    }

    virtual ~BattleEndFileLoader();

    /** @brief Queue the requests, then wait until they have loaded. */
    virtual void update();

    Battle255530Entry files[8];
    s32 step;
    s32 file_count;
    s32 next_file;
    s32 file_reader;
    void* requested_files;
    u8 is_finished : 1;
    u8 has_all_memory : 1;
};

/** @brief List the field's files, then read them until all are done. */
void BattleEndFileLoader::update()
{
    switch (step)
    {
    case 0:
        list_field_files((Battle251590Object3*)this);
        step++;
        break;
    case 1:
        if (read_field_files((Battle251B40Object*)this))
        {
            is_finished = 1;
            step++;
        }

        break;
    }
}
