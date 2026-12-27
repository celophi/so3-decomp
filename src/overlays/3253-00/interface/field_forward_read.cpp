#include "overlays/3253-00/interface/field_forward_read.h"
#include "overlays/3454-00/battle_data_read_manager.h"
#include "overlays/3253-00/system/debug_memory.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"

struct Battle251590Object4;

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
    u8 unk03;
    u16 unk04;
    u8 unk06[0x6];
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

extern const char g_slz_text_2[];
extern const char g_field_forward_read_cpp_name[];
extern const char D_3E1070[];
extern const char g_field_overlay_load_set_format[];
extern const char g_field_overlay_load_completed_format[];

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
        if (self->unk14[index].unk04 == 0x361 && memcmp((const void*)self->unk14[index].unk10, g_slz_text_2, 3) != 0)
        {
            debug_report_error(349, g_field_forward_read_cpp_name, 100054, 1, self->unk14[index].unk04, self->unk14[index].unk0c, 0);
            debug_show_errors(g_display);
        }

        if (self->unk14[index].unk00 >= 0xFF && self->unk14[index].unk14 != 0)
        {
            s32 size = self->unk14[index].unk0c;

            if (self->unk14[index].unk02 != 0)
            {
                s32 block = g_battle->app->allocate_low_block(size, 0x80);

                if (block != 0)
                {
                    memcpy_guess(block, self->unk14[index].unk10, size);
                }
                else
                {
                    printf(D_3E1070);
                }

                operator delete(self->unk14[index].unk14);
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

struct Battle251590Object5
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
};

struct Battle251590Object4
{
    u8 unk00[0x7D0];
    Battle251590Object5 unk7e0[1];
    u8 unk7f0[0xFF0];
    u8 unk17e0;
};

/**
 * @brief List the files the field needs next: its overlay and the files the field has asked for.
 * @param self Reader of the field's files.
 */
void list_field_files(BattleEndFileLoader* self)
{
    BattleFieldFileEntry* entry = (BattleFieldFileEntry*)&self->files[0].unk0;
    entry->unk0 = 1;
    entry->unk4 = 0x361;
    entry->unkc = resident_get_resource_size(g_resource_archive, 0x361);
    self->file_count++;
    s32 count = ((Battle251590Object4*)self->requested_files)->unk17e0;
    entry++;

    for (s32 i = 0; i < count; i++)
    {
        entry->unk0 = 1;
        entry->unk1 = ((Battle251590Object4*)self->requested_files)->unk7e0[i].unk08;
        entry->unk4 = ((Battle251590Object4*)self->requested_files)->unk7e0[i].unk00;
        entry->unkc = ((Battle251590Object4*)self->requested_files)->unk7e0[i].unk04;
        self->file_count++;
        entry++;
    }
}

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
    BattleDataReadManager* file_reader;
    u8 unke4[0x4];
    u8 unke8_0 : 1;
    u8 unke8_1 : 1;
};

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
                if (g_field_allocation_heap != 0 && g_field_allocation_heap != g_battle->app->packet_heap)
                {
                    memory = (s32)static_cast<ResidentHeap*>(g_field_allocation_heap)->allocate(size + 0x80, 0);

                    if (memory != 0)
                    {
                        void* spare = static_cast<ResidentHeap*>(g_field_allocation_heap)->allocate(0x6000, 0);

                        if (spare != 0)
                        {
                            static_cast<ResidentHeap*>(g_field_allocation_heap)->release(spare);
                        }
                        else
                        {
                            static_cast<ResidentHeap*>(g_field_allocation_heap)->release((void*)memory);
                            memory = 0;
                        }
                    }
                }

                if (memory != 0)
                {
                    FlushCache(0);
                    self->unk14[i].unk02 = 1;
                    self->unk14[i].unk10 = (memory + 0x7F) & ~0x7F;
                }
                else
                {
                    ResidentHeap* heap = g_battle->app->packet_heap;

                    if (heap != 0)
                    {
                        memory = (s32)heap->allocate_top(size + 0x80, 0);
                        FlushCache(0);

                        if (memory != 0)
                        {
                            void* spare = heap->allocate(0x30000, 0);

                            if (spare != 0)
                            {
                                heap->release(spare);
                                self->unk14[i].unk02 = 1;
                                self->unk14[i].unk10 = (memory + 0x7F) & ~0x7F;
                            }
                            else
                            {
                                heap->release((void*)memory);
                                memory = 0;
                            }
                        }
                    }

                    if (memory == 0)
                    {
                        memory = g_battle->app->allocate_high_block(size, 0x80);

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
                                    free((void*)spare);
                                    self->unk14[i].unk10 = memory;
                                }
                                else
                                {
                                    free((void*)memory);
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
                s32 request = self->file_reader->queue_request(self->unk14[i].unk04, self->unk14[i].unk10, 0, 0, size, 0, 0x34BC0, 1);

                if (request != -1)
                {
                    if (i == 0)
                    {
                        printf(g_field_overlay_load_set_format, self->unk14[i].unk10);
                    }

                    self->unk14[i].unk08 = request;
                    self->unk14[i].unk00++;
                    break;
                }
            }

            if (i != 0 && g_battle->status->phase >= 9)
            {
                if (memory != 0)
                {
                    free_debug_block(memory, g_field_forward_read_cpp_name, 213);
                    self->unk14[i].unk14 = 0;
                    self->unk14[i].unk10 = 0;
                }

                self->unk14[i].unk00 = 0xFF;
            }

            break;
        }

        case 2:
            if (self->file_reader->find_request_state(self->unk14[i].unk08) == 0)
            {
                self->file_reader->remove_data(self->unk14[i].unk08);
                self->unk14[i].unk00 = 0xFF;

                if (i == 0 && memcmp((const void*)self->unk14[i].unk10, g_slz_text_2, 3) != 0)
                {
                    debug_report_error(232, g_field_forward_read_cpp_name, 100054, 0, self->unk14[i].unk04, self->unk14[i].unk0c, 0);
                    debug_show_errors(g_display);
                }

                if (i == 0)
                {
                    printf(g_field_overlay_load_completed_format, self->unk14[i].unk10);
                }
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

/** @brief List the field's files, then read them until all are done. */
void BattleEndFileLoader::update()
{
    switch (step)
    {
    case 0:
        list_field_files((BattleEndFileLoader*)this);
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
