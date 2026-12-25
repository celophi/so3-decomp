#include "overlays/3454-00/system/system_init.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/system/battle_app.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/system/disc_error.h"

struct Battle1DF7C0Object;
struct Battle1DF7C0Object3;
struct Battle1DF930Object;
class Battle1DF930Object11;
struct Battle1DF930Object18;
struct Battle1DFDF0Object2;
struct Battle1E0050Object3;
struct Battle1E0050Object4;
struct Battle1E0520Object;
struct Battle1E0520Object10;
struct Battle1E0520Object12;
struct Battle1E0520Object13;
struct Battle1E0520Object14;
struct Battle1E0520Object3;
class Battle1E0520Object7;
class Battle1E0520Object9;
struct Battle1E0CD0Object2;
struct Battle1E0CD0Object3;
struct Battle1E0E20Object2;
struct Battle1EE070Object8;
struct Battle1F3440Object;

extern u8 D_174610[];
extern u8 D_174684[];
extern u8 D_1B6090[8];
extern s8 D_1B646C[8];
extern s32 D_1B6624;
extern Battle1DDA10Object* D_1B6650;
extern Battle1E0520Object7* D_1B6654;
extern u8 D_3DC300[];
extern s32 D_3DC480[];
extern u8 D_3DC490[8][4];

s32 func_00100B00(u32 value0, s32 value1);

s32 func_0010CAA0(s32 value0);

void func_001138B0(Battle1DF930Object11* heap, s32 value1, u32 size);

void func_00113AB0(Battle1DF930Object11* heap, s32 value1, u32 size);

s32 func_00113E40(void* object0);

s32 func_002591A0(void* object0, void* value1);

void func_003F4BF0(void* object0);

void func_0045F5E0();

s32 func_004654A0(void* object0, void* object1);

void func_004C6510(float value0, float value1, float value2, void* object3, s32 value4, s32 value5, s32 value6);

struct Battle1DF7C0Object5
{
    u8 unk00[0x2C];
    Battle1DF7C0Object* unk2c;
};

struct Battle1DF7C0Object
{
    u8 unk0[0xBC];
    s32 unkbc;
    u8 unkc0[0x18];
    s32 unkd8;
};

struct Battle1DF7C0Object3
{
    u8 unk00[0x98];
    s32 unk98;
    u8 unk9c[0x64];
    s32 unk100;
};

/**
 * @brief Load the system messages, then create the disc error panel and the object that sets the battle up.
 * @param self System setup.
 */
void start_battle_setup(Battle1DF7C0Object5* self)
{
    s32 random_bits;
    Battle1DF7C0Object* app = self->unk2c;
    void* spare_block = 0;

    if (*(s32*)0x10000000 & 1)
    {
        spare_block = (void*)func_00100B00(30, 0);
    }
    else if (func_0011DF70(D_1B65F0) & 1)
    {
        spare_block = (void*)func_00100B00(0xC3, 0);
    }
    else if (random_bits & 1)
    {
        spare_block = (void*)func_00100B00(0x76, 0);
    }

    Battle1DF7C0Object3* status = (Battle1DF7C0Object3*)g_battle->status;
    status->unk100 = func_004654A0(g_field_runtime, D_3DC300);
    void* disc_error = (void*)func_00100AC0(0x40, 0);

    if (disc_error != 0)
    {
        disc_error = construct_disc_error((Battle1F3440Object*)disc_error);
    }

    app->unkd8 = (s32)disc_error;
    g_update_list->append_node((void*)app->unkd8, -1);
    Battle1DF7C0Object3* status2 = (Battle1DF7C0Object3*)g_battle->status;
    s32 seconds = func_0011DF70(D_1B65F0);
    status2->unk98 = func_00100B00(((seconds + resident_next_random_word()) & 0x7F) << 5, 0);
    void* setup = (void*)func_00100AC0(0x4E0, 0);

    if (setup != 0)
    {
        setup = construct_battle_setup((Battle1EE070Object8*)setup, app);
    }

    g_update_list->append_node(setup, -1);
    func_00100B40(spare_block);
}

struct Battle1DF930Object13
{
    u8 unk00[0x2C];
    Battle1DF930Object* unk2c;
    u8 unk30[0x8];
    Battle1DF930Object11* unk38;
    u8 unk3c[0x3];
    u8 unk3f;
    u8 unk40;
};

struct Battle1DF930Object
{
    u8 unk00[0xB0];
    Battle1DF930Object11* unkb0;
    u8 unkb4[0x2C];
    Battle1DF930Object11* unke0;
};

class Battle1DF930Object11
{
public:
    u8 unk00[0x54];

    virtual void func_slot08(s32 value0);
};

struct Battle1DF930Object18
{
    u8 unk00[0x88];
    s32 unk88;
    u8 unk8c[0x54];
    s32 unke0[4];
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Get how much memory a heap needs, with its header and the space to align it.
 * @param offset Extra bytes in front of it.
 * @param size Size of the heap.
 * @return The number of bytes.
 */
static inline s32 get_block_size(s32 offset, s32 size)
{
    return (s32)((u8*)(size + 0x830 + offset) + 0x80);
}

/**
 * @brief Get the address of the 0x20 bytes in front of the aligned data that follows a header.
 * @param address Address of the header.
 * @return The address.
 */
static inline s32 get_header(s32 address)
{
    return (((s32)((u8*)address + 0x20) + 0xF) & ~0xF) - 0x20;
}

/**
 * @brief Give the packet heap its memory, trying up to eight layouts of one to four blocks, and give the field's
 *        heap a block of its own. When no layout fits, the battle runs without a packet heap.
 * @param self System setup.
 */
void create_packet_heap(Battle1DF930Object13* self)
{
    Battle1DF930Object* app = self->unk2c;
    probe_largest_free_block();
    probe_block(0x6000);
    bool is_created = false;

    for (u32 layout = 0; layout < 8; layout++)
    {
        s32 allocations[4];
        s32 headers[4];
        s32 sizes[4];

        for (s32 slot = 3; slot >= 0; slot--)
        {
            allocations[slot] = 0;
            headers[slot] = 0;
        }

        bool has_failed = false;

        for (s32 slot2 = 0; slot2 < 4; slot2++)
        {
            s32 megabytes = D_3DC490[layout][slot2];

            if (megabytes == 0)
            {
                break;
            }

            sizes[slot2] = megabytes << 20;

            if (slot2 == 0)
            {
                sizes[slot2] += 0x140000;

                if (self->unk3f != 0)
                {
                    sizes[slot2] += 0x120000;
                }
            }

            s32 size;

            if (func_0010CAA0(2) != 0)
            {
                size = get_block_size(((func_0011DF70(D_1B65F0) + resident_next_random_word()) & 0x7F) << 6, sizes[slot2]);
            }
            else
            {
                size = get_block_size(((*(s32*)0x10000000 + battle_random()) & 0x7F) << 6, sizes[slot2]);
            }

            s32 allocation = allocate_low_block((Battle1DF530Object*)app, size, 0x80);

            if (allocation != 0)
            {
                allocations[slot2] = allocation;
                headers[slot2] = allocation + (func_0010CAA0(0x40) << 5);
            }
            else
            {
                has_failed = true;
                break;
            }
        }

        if (!has_failed)
        {
            bool is_first = true;

            for (s32 slot3 = 3; slot3 >= 0; slot3--)
            {
                if (allocations[slot3] != 0)
                {
                    if (is_first)
                    {
                        func_001138B0(self->unk38, get_header(headers[slot3]), sizes[slot3]);
                        is_first = false;
                    }
                    else
                    {
                        func_00113AB0(self->unk38, get_header(headers[slot3]), sizes[slot3]);
                    }

                    ((Battle1DF930Object18*)g_battle->status)->unke0[slot3] = allocations[slot3];
                }
            }

            func_00100C80((s32)self->unk38);
            (*(Battle1DF930Object11**)&g_payload_heap) = self->unk38;
            is_created = true;
            (*(Battle1DF930Object11**)&g_override_packet_heap) = self->unk38;
            app->unke0 = self->unk38;
            break;
        }

        for (s32 slot4 = 0; slot4 < 4; slot4++)
        {
            if (allocations[slot4] != 0)
            {
                func_00139928(allocations[slot4]);
                allocations[slot4] = 0;
            }
        }
    }

    if (!is_created)
    {
        if (self->unk38 != 0)
        {
            self->unk38->func_slot08(1);
        }

        self->unk38 = 0;
        (*(Battle1DF930Object11**)&g_payload_heap) = 0;
        (*(Battle1DF930Object11**)&g_override_packet_heap) = 0;
    }

    app->unkb0 = *(Battle1DF930Object11**)(func_00101440(func_00101290(func_0010D8E0()), 5) + 0x8B4);
    Battle1DF930Object11* field_heap = app->unkb0;
    s32 size;

    if (self->unk40 != 0)
    {
        size = 0x60000;
    }
    else if (self->unk3f != 0)
    {
        size = 0xA8000;
    }
    else
    {
        size = 0x180000;
    }

    s32 allocation = allocate_low_block((Battle1DF530Object*)app, get_block_size((func_0010CAA0(0x80)) << 6, size + 0x50000), 0x80);

    if (allocation != 0)
    {
        func_00113AB0(field_heap, get_header(allocation + (func_0010CAA0(0x40) << 5)), size + 0x50000);
        (*(Battle1DF930Object11**)&D_1B6684) = field_heap;
    }
    else
    {
        if (self->unk38 != 0)
        {
            (*(Battle1DF930Object11**)&D_1B6684) = self->unk38;
        }
        else
        {
            (*(Battle1DF930Object11**)&D_1B6684) = 0;
        }

        app->unkb0 = 0;
    }

    ((Battle1DF930Object18*)g_battle->status)->unk88 = allocation;
    probe_largest_free_block();
}
#pragma pop

struct Battle1DFDF0Object
{
    u8 unk00[0x18];
    s32 unk18;
    s32 unk1c;
    u8 unk20[0xC];
    Battle1DFDF0Object2* unk2c;
    u8 unk30[0x8];
    s32 unk38;
    u8 unk3c;
};

struct Battle1DFDF0Object2
{
    u8 unk00[0xC];
    u32 unk0c;
};

/**
 * @brief Copy the battle files that are already loaded into the packet heap, about one megabyte per call.
 * @param self System setup.
 * @return Whether all files are copied or the heap has taken as much as it may.
 */
u8 move_files_to_packet_heap(Battle1DFDF0Object* self)
{
    bool is_done;
    Battle1DFDF0Object2* app;
    void* battle_setup;
    u32 copied_bytes;
    bool is_first;
    s32 file_index;
    void* source;
    s32 file_size;
    s32 block;

    if (self->unk38 == 0 || self->unk3c != 0)
    {
        self->unk18 = 0;
        self->unk1c = 0;
        return 1;
    }

    app = self->unk2c;
    battle_setup = (void*)(func_00101440(func_00101290(func_0010D8E0()), 6) + 4);
    is_done = 0;
    probe_largest_free_block();

    switch (self->unk18)
    {
    case 0:
        self->unk1c = 1;
        self->unk18++;
    case 1:
        copied_bytes = 0;
        is_first = 1;

        do
        {
            file_index = self->unk1c;

            if (file_index < 0x1A)
            {
                while (1)
                {
                    source = (void*)(s32)((LibBattleSetup*)battle_setup)->get_file_buffer(file_index);

                    if (source != 0)
                    {
                        if (file_index == 0x19)
                        {
                            file_size = 0x9C000;
                        }
                        else
                        {
                            s32 file_key = ((LibBattleSetup*)battle_setup)->get_file_key(file_index);
                            file_size = func_0011C8C0(D_1B65E4, file_key);
                        }

                        if (app->unk0c + file_size > 0x6C0000)
                        {
                            is_done = 1;
                        }
                        else
                        {
                            copied_bytes += file_size;

                            if (!is_first)
                            {
                                if (copied_bytes <= 0x100000)
                                {
                                    goto block_21;
                                }

                                goto block_25;
                            }

                        block_21:
                            block = func_001135B0(self->unk38, file_size + 0x80);
                            func_00121FE0(0);

                            if (block != 0)
                            {
                                memcpy((void*)((block + 0x7F) & ~0x7F), source, file_size);
                                func_003F4BC0(battle_setup, file_index, block, 1);
                                func_00100B40(source);
                                is_first = 0;
                                app->unk0c += file_size;
                            }

                            self->unk1c = file_index + 1;
                            goto block_24;
                        }

                        break;
                    }

                block_24:
                    file_index++;

                    if (file_index >= 0x1A)
                    {
                        goto block_25;
                    }
                }

                break;
            }

        block_25:

            if (file_index >= 0x1A)
            {
                is_done = 1;
                break;
            }
        } while (copied_bytes <= 0x100000);

        break;
    }

    if (is_done)
    {
        self->unk3c = 1;
        self->unk18 = 0;
        self->unk1c = 0;
    }

    probe_largest_free_block();
    return is_done;
}

struct Battle1E0050Object2
{
    u8 unk00[0x18];
    s32 unk18;
    s32 unk1c;
    u8 unk20[0x4];
    s32 unk24;
    s32 unk28;
    Battle1E0050Object3* unk2c;
    s32 unk30;
    s32 unk34;
    u8 unk38[0x5];
    u8 unk3d;
    u8 unk3e;
    s8 unk3f;
    s8 unk40;
};

struct Battle1E0050Object
{
    u8 unk00[0x790];
    Battle1E0050Object4* unk790;
};

struct Battle1E0050Object4
{
    u8 unk00[0xD0];
    s32 unkd0;
};

struct Battle1E0050Object3
{
    u8 unk00[0x54];
    s32 unk54[1];
};

/**
 * @brief Move the battle files that are already loaded out of the way: first all to low memory, then all to high
 *        memory, about one megabyte per call. This leaves the free memory in one piece.
 * @param self System setup.
 * @return Whether all files have been moved.
 */
bool compact_loaded_files(Battle1E0050Object2* self)
{
    Battle1E0050Object3* app;
    Battle1E0050Object* battle_setup;
    bool is_done;
    s32 step;
    s32 battle_id;
    u32 copied_bytes;
    bool is_first;
    s32 file_index;
    void* source;
    u32 file_size;
    s32 low_block;
    s32 buffer_index;
    u32 copied_bytes2;
    bool is_first2;
    s32 file_index2;
    s32 source2;
    u32 file_size2;
    s32 file_key;
    s32 high_block;
    app = self->unk2c;
    battle_setup = (Battle1E0050Object*)(func_00101440(func_00101290(func_0010D8E0()), 6) + 4);
    is_done = 0;
    probe_largest_free_block();
    step = self->unk18;

    switch (step)
    {
    case 0:
        func_003F4BF0(battle_setup);
        battle_id = battle_setup->unk790->unkd0;

        if (func_0011C8C0(D_1B65E4, ((LibBattleSetup*)battle_setup)->get_file_key(2)) >= 0x139000 || battle_id == 0x56)
        {
            if (battle_id == 0x162)
            {
                self->unk40 = 1;
            }

            self->unk3f = 1;
        }

        self->unk18++;
    case 1:
        copied_bytes = 0;
        is_first = 1;

        do
        {
            for (file_index = self->unk1c; file_index < 0x1A; file_index++)
            {
                source = (void*)(s32)((LibBattleSetup*)battle_setup)->get_file_buffer(file_index);

                if (source != 0)
                {
                    if (file_index == 0x19)
                    {
                        file_size = 0x9C000;
                    }
                    else
                    {
                        file_key = ((LibBattleSetup*)battle_setup)->get_file_key(file_index);
                        file_size = func_0011C8C0(D_1B65E4, file_key);
                    }

                    copied_bytes += file_size;

                    if (is_first || copied_bytes <= 0x100000)
                    {
                        probe_largest_free_block();
                        low_block = allocate_low_block((Battle1DF530Object*)app, file_size, 0x80);
                        memcpy((void*)low_block, source, file_size);
                        func_003F4BC0(battle_setup, file_index, low_block, 1);
                        func_00100B40(source);

                        if (file_index == 0)
                        {
                            self->unk3d = 1;
                            self->unk24 = ((LibBattleSetup*)battle_setup)->get_file_key(file_index);
                        }
                        else if (file_index == 0x18)
                        {
                            self->unk3e = 1;
                            self->unk28 = ((LibBattleSetup*)battle_setup)->get_file_key(file_index);
                        }

                        is_first = 0;
                        self->unk1c = file_index + 1;
                        goto block_28;
                    }

                    break;
                }

            block_28:;
            }

            if (file_index >= 0x1A)
            {
                self->unk18++;
                break;
            }
        } while (copied_bytes <= 0x100000);

        break;
    case 2:
        self->unk18 = step + 1;
    case 3:
        if (self->unk3d != 0)
        {
            self->unk30 = allocate_high_block((Battle1DF2F0Object*)app, func_0011C8C0(D_1B65E4, self->unk24), 0x80);
        }

        if (self->unk3e != 0)
        {
            self->unk34 = allocate_high_block((Battle1DF2F0Object*)app, func_0011C8C0(D_1B65E4, self->unk28), 0x80);
        }

        for (buffer_index = 0; buffer_index < 2; buffer_index++)
        {
            app->unk54[buffer_index] = allocate_high_block((Battle1DF2F0Object*)app, 0x21000, 0x80);
        }

        self->unk1c = 0x19;
        self->unk18++;
        break;
    case 4:
        copied_bytes2 = 0;
        is_first2 = 1;

        do
        {
            for (file_index2 = self->unk1c; file_index2 >= 0; file_index2--)
            {
                source2 = (s32)((LibBattleSetup*)battle_setup)->get_file_buffer(file_index2);

                if (source2 != 0)
                {
                    if (file_index2 == 0x19)
                    {
                        file_size2 = 0x9C000;
                    }
                    else
                    {
                        file_key = ((LibBattleSetup*)battle_setup)->get_file_key(file_index2);
                        file_size2 = func_0011C8C0(D_1B65E4, file_key);
                    }

                    copied_bytes2 += file_size2;

                    if (is_first2 || copied_bytes2 <= 0x100000)
                    {
                        if (self->unk3d != 0 && file_index2 == 0)
                        {
                            high_block = self->unk30;
                        }
                        else if (self->unk3e != 0 && file_index2 == 0x18)
                        {
                            high_block = self->unk34;
                        }
                        else
                        {
                            high_block = allocate_high_block((Battle1DF2F0Object*)app, file_size2, 0x80);
                        }

                        memcpy((void*)high_block, (void*)source2, file_size2);
                        func_003F4BC0(battle_setup, file_index2, high_block, 1);
                        func_00139928(source2);
                        is_first2 = 0;
                        self->unk1c = file_index2 - 1;
                        goto block_64;
                    }

                    break;
                }

            block_64:;
            }

            if (file_index2 <= -1)
            {
                self->unk18 = 0;
                is_done = 1;
                self->unk1c = 0;
                break;
            }
        } while (copied_bytes2 <= 0x100000);

        break;
    }

    probe_largest_free_block();
    return is_done;
}

struct Battle1E0520Object16
{
    u8 unk00[0x2C];
    Battle1E0520Object* unk2c;
    u8 unk30[0x8];
    s32 unk38;
};

struct Battle1E0520Object
{
    u8 unk00[0x60];
    Battle1E0520Object12* unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6c;
    Battle1E0520Object9* unk70;
    Battle1E0520Object10* unk74;
    u8 unk78[0x4];
    Battle1E0520Object14* unk7c;
    u8 unk80[0x34];
    s32 unkb4;
    s32 unkb8;
    u8 unkbc[0xC];
    LibContainer* unkc8[19];
    Battle1E0520Object13* unk114;
};

struct Battle1E0520Object3
{
    u8 unk00[0x56];
    s16 unk56;
    s16 unk58;
    u16 unk5a;
    s16 unk5c;
    s16 unk5e;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 unk66[0x26];
    s32 unk8c;
    s32 unk90;
    s32 unk94;
};

struct Battle1E0520Object17
{
    s32 unk00;
    s32 unk04;
    float unk08;
    float unk0c;
};

class Battle1E0520Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    u8 unk04[0x274];
    float unk278;
    u8 unk27c[0x14];
    float unk290;
    float unk294;
    float unk298;
    float unk29c;
    float unk2a0;
    float unk2a4;
    float unk2a8;
    float unk2ac;
    u8 unk2b0[0x118];
    s32 unk3c8;
    s32 unk3cc;
    u8 unk3d0[0x1];
    s8 unk3d1;
};

struct Battle1E0520Object8
{
    u8 unk00[0x382];
    s8 unk382;
};

class Battle1E0520Object9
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

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30(s32 value0);
};

struct Battle1E0520Object10
{
    u8 unk00[0x14];
    Battle1E0520Object9* unk14;
};

struct Battle1E0520Object12
{
    u8 unk00[0xF];
    u8 unk0f;
};

struct Battle1E0520Object14
{
    u8 unk00[0xF];
    u8 unk0f;
};

void set_up_camera_filter(void* object0, void* object1, void* value2);

s32 construct_actor_limits(void* object0);

s32 construct_decompressor(void* object0);

s32 construct_effect_manager(void* object0);

s32 construct_sequencer_manager(void* object0);

s32 construct_magic_manager(void* object0, s32 value1);

s32 construct_near_actor_fade(void* object0);

// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
struct Battle1E0520Object13
{
    s32 unk00;
    s32 unk04;
    s32 unk08;

    Battle1E0520Object13()
    {
    unk00 = 0;
    unk08 = 0;
    unk04 = 0;
    }

    ~Battle1E0520Object13();
};

/**
 * @brief Set an object's two bounding corners.
 * @param object Object.
 * @param left Smallest X.
 * @param top Smallest Y.
 * @param near Smallest Z.
 * @param right Largest X.
 * @param bottom Largest Y.
 * @param far Largest Z.
 */
static inline void set_bounds(Battle1E0520Object7* object, float left, float top, float near, float right, float bottom, float far)
{
    object->unk290 = left;
    object->unk294 = top;
    object->unk298 = near;
    object->unk29c = 1.0f;
    object->unk2a0 = right;
    object->unk2a4 = bottom;
    object->unk2a8 = far;
    object->unk2ac = 1.0f;
}

/**
 * @brief Set an object's two colours.
 * @param object Object.
 * @param first First colour.
 * @param second Second colour.
 */
static inline void set_colors(Battle1E0520Object7* object, s32 first, s32 second)
{
    object->unk3c8 = first;
    object->unk3cc = second;
}

/**
 * @brief Set up the renderer and the scene camera, then create the managers that the battle app holds and the three
 *        layers of the HUD.
 * @param self System setup.
 */
void create_battle_managers(Battle1E0520Object16* self)
{
    Battle1E0520Object17 translation;
    Battle1E0520Object* app = self->unk2c;
    Battle1E0520Object3* status = (Battle1E0520Object3*)g_battle->status;
    probe_largest_free_block();
    probe_block(0x6000);
    set_up_camera_filter(g_battle->app->camera, ((LibRenderer*)g_renderer), D_1B6650);
    status->unk56 = 0xC00;
    status->unk58 = 0x3FF0;
    status->unk5e = 0x1000;
    status->unk60 = 0x3FEC;
    status->unk62 = 0x1400;
    status->unk64 = 0x3FEC;

    if (*((u8*)func_0010D8E0() + 0x15C84) != 0)
    {
        status->unk5a = g_field_runtime->unk5fc;
    }
    else
    {
        status->unk5a = ((D_1B6650->unk12e0 & 0x1FF) << 0xB) / 64;
    }

    status->unk5c = 0x3FDC;
    s32 half_width = D_1B6650->unk3c6c / 2;
    s32 half_height = D_1B6650->unk3c6e / 2;
    translation.unk08 = -320.0f;
    translation.unk00 = 0;
    translation.unk0c = 1.0f;
    translation.unk04 = 0;
    D_1B6654->func_slot20((s32)&translation);
    set_bounds(D_1B6654, 0x800 - half_width, 0x800 - half_height, 100.0f, half_width + 0x800, half_height + 0x800, 1800.0f);
    set_colors(D_1B6654, 0xFFEE6B, 0xFFFFFF);
    D_1B6654->unk278 = 1.3333334f * (1.0714285f * D_1B6650->unk3c6e) / D_1B6650->unk3c6c;
    D_1B6654->unk3d1 = 1;
    g_single_payload_lists = 0;
    ((LibRenderer*)g_renderer)->unk40ce = 0;
    ((LibRenderer*)g_renderer)->unk40cc = 1;
    ((LibRenderer*)g_renderer)->unk40d2 = 2;
    (*(Battle1E0520Object8**)&D_1B6624)->unk382 = 0;
    func_0045F5E0();
    probe_block(0x6000);
    Battle1E0520Object9* characters = (Battle1E0520Object9*)func_00100AC0(0x13C, 0);

    if (characters != 0)
    {
        characters = (Battle1E0520Object9*)construct_character_manager(characters);
    }

    app->unk70 = characters;
    Battle1E0520Object10* actor_limiter = (Battle1E0520Object10*)func_00100AC0(0x1C, 0);

    if (actor_limiter != 0)
    {
        actor_limiter = (Battle1E0520Object10*)construct_actor_limits(actor_limiter);
    }

    app->unk74 = actor_limiter;
    void* stage_holder = (void*)func_00100AC0(0x7C, 0);

    if (stage_holder != 0)
    {
        stage_holder = construct_stage_holder(stage_holder);
    }

    app->unk6c = (s32)stage_holder;
    func_00121FE0(0);
    ((LibRenderer*)g_renderer)->set_next_list(app->unk70);
    app->unk70->func_slot30(app->unk6c);
    app->unk74->unk14 = app->unk70;
    g_update_list->append_node(app->unk74, -1);
    Battle1E0520Object12* decompressor = (Battle1E0520Object12*)func_00100AC0(0x860, 0);

    if (decompressor != 0)
    {
        decompressor = (Battle1E0520Object12*)construct_decompressor(decompressor);
    }

    app->unk60 = decompressor;
    g_update_list->append_node(app->unk60, -1);
    Battle1E0520Object12* stored_decompressor = app->unk60;
    stored_decompressor->unk0f |= 4;
    void* file_reader = (void*)func_00100AC0(0x64C, 0);

    if (file_reader != 0)
    {
        file_reader = (void*)func_002591A0(file_reader, app->unk60);
    }

    app->unk64 = (s32)file_reader;
    g_update_list->append_node((void*)app->unk64, -1);
    status->unk8c = func_00100AC0(8, 0);
    status->unk90 = func_00100AC0(8, 0);
    status->unk94 = func_00100AC0(8, 0);
    void* effects = (void*)func_00100AC0(0x94, 0);

    if (effects != 0)
    {
        effects = (void*)construct_effect_manager(effects);
    }

    app->unkb4 = (s32)effects;
    void* sequencers = (void*)func_00100AC0(0x134, 0);

    if (sequencers != 0)
    {
        sequencers = (void*)construct_sequencer_manager(sequencers);
    }

    app->unkb8 = (s32)sequencers;
    g_update_list->append_node((void*)app->unkb8, -1);
    void* magic = (void*)func_00100AC0(0xF4, 0);

    if (magic != 0)
    {
        magic = (void*)construct_magic_manager(magic, app->unk64);
    }

    app->unk68 = (s32)magic;
    g_update_list->append_node((void*)app->unk68, -1);
    Battle1E0520Object13* item_effects = new (0) Battle1E0520Object13;

    app->unk114 = item_effects;
    Battle1E0520Object14* occlusion_fader = (Battle1E0520Object14*)func_00100AC0(0x30, 0);

    if (occlusion_fader != 0)
    {
        occlusion_fader = (Battle1E0520Object14*)construct_near_actor_fade(occlusion_fader);
    }

    app->unk7c = occlusion_fader;
    g_update_list->append_node(app->unk7c, -1);
    Battle1E0520Object14* stored_occlusion_fader = app->unk7c;
    stored_occlusion_fader->unk0f |= 4;
    void* packet_heap = (void*)func_00100AC0(0x58, 0);

    if (packet_heap != 0)
    {
        packet_heap = (void*)func_00113E40(packet_heap);
    }

    self->unk38 = (s32)packet_heap;
    func_00121FE0(0);

    for (s32 layer = 0; layer < 3; layer++)
    {
        LibContainer* container = new (0) LibContainer;

        func_00121FE0(0);
        s32 draw_order = D_3DC480[layer];
        func_004C6510(320.0f, 224.0f, (float)(u32)draw_order, container, D_1B646C[layer], D_1B6090[layer], draw_order);
        lib_queue_display_object(g_field_runtime, container);
        app->unkc8[layer] = container;
    }

    probe_largest_free_block();
}
#pragma pop

struct Battle1E0B30Object
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
    s32 unk90;
};

/**
 * @brief Destroy a transform and take its layers out of the active layer mask.
 * @param self Object, or null.
 * @param should_free Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_callback_transform(Battle1E0B30Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_174610;
        self->unk90 = (s32)D_174684;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BD30;

            if (self != 0)
            {
                self->unk00 = (s32)D_178A90;
                s32 layer_mask = self->unk8c;
                s32 kept_layers = ~layer_mask;
                s32 previous_mask = g_active_layer_mask;
                self->unk8c = layer_mask & kept_layers;
                g_active_layer_mask &= kept_layers;

                if (previous_mask != g_active_layer_mask)
                {
                    g_layer_mask_changed = 1;
                }

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BCE0;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BCB0;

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

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the list receiver. */
LibListReceiver::~LibListReceiver()
{
}

/**
 * @brief Set a transform's translation and mark it as changed.
 * @param object Transform.
 * @param translation New translation.
 */
void copy_transform_translation(void* object, const unsigned __int128* translation)
{
    QuadwordSetterOwnertext_001DD3C0* transform = (QuadwordSetterOwnertext_001DD3C0*)object;
    transform->ready = 1;
    transform->slots[0] = *translation;
}

class Battle1E0CD0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
};

struct Battle1E0CD0Object
{
    u8 unk00[0x798];
    Battle1E0CD0Object2* unk798;
};

struct Battle1E0CD0Object2
{
    u8 unk00[0xA4];
    Battle1E0CD0Object3* unka4;
    u8 unka8[0x40];
    float unke8;
};

struct Battle1E0CD0Object3
{
    u8 unk00[0x2B8];
    float unk2b8;
};

/**
 * @brief Run the next step of the system setup and keep the screen transition moving. The last step starts the
 *        battle setup and deletes this object.
 * @param self System setup.
 */
void update_system_setup(Battle1E0CD0Object4* self)
{
    if (self->unk14 > 0)
    {
        Battle1E0CD0Object* battle_setup = (Battle1E0CD0Object*)resident_find_entry((resident_get_entry_table(resident_get_system())), 6);

        if (g_battle->status->pause_flags & 8)
        {
            Battle1E0CD0Object2* screen_warp = battle_setup->unk798;
            screen_warp->unke8 = 0.0f;
            Battle1E0CD0Object3* held_object = screen_warp->unka4;

            if (held_object != 0)
            {
                held_object->unk2b8 = 0.0f;
            }

            return;
        }

        Battle1E0CD0Object2* screen_warp2 = battle_setup->unk798;
        float frame_ticks = g_battle->frame_ticks;
        screen_warp2->unke8 = frame_ticks;
        Battle1E0CD0Object3* held_object2 = screen_warp2->unka4;

        if (held_object2 != 0)
        {
            held_object2->unk2b8 = frame_ticks;
        }
    }

    switch (self->unk14)
    {
    case 0:
        create_battle_managers((Battle1E0520Object16*)self);
        self->unk14++;
        break;
    case 1:
        if (compact_loaded_files((Battle1E0050Object2*)self))
        {
            self->unk14++;
        }

        break;
    case 2:
        create_packet_heap((Battle1DF930Object13*)self);
        move_files_to_packet_heap((Battle1DFDF0Object*)self);
        self->unk14++;
        break;
    default:
        if (move_files_to_packet_heap((Battle1DFDF0Object*)self))
        {
            start_battle_setup((Battle1DF7C0Object5*)self);
            lib_object_detach_owner(self);
            self->func_slot10();
        }

        break;
    }
}

struct Battle1E0E20Object3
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
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x8];
    s32 unk2c;
    u8 unk30[0x8];
    s32 unk38;
    s8 unk3c;
    s8 unk3d;
    s8 unk3e;
    s8 unk3f;
    s8 unk40;
};

struct Battle1E0E20Object
{
    u8 unk00[0xA4];
    Battle1E0E20Object2* unka4;
    u8 unka8[0x38];
    s32 unke0;
};

struct Battle1E0E20Object2
{
    u8 unk00[0x2BC];
    s32 unk2bc;
};

/**
 * @brief Construct the object that sets the battle's systems up.
 * @param self Storage.
 * @param app Battle app, kept for the setup steps.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_system_setup(Battle1E0E20Object3* self, s32 app)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15BE90;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk3d = 0;
    self->unk3e = 0;
    self->unk3f = 0;
    self->unk40 = 0;
    self->unk2c = app;
    self->unk38 = 0;
    self->unk3c = 0;
    Battle1E0E20Object* screen_warp = (Battle1E0E20Object*)*(s32*)((u8*)resident_find_entry((resident_get_entry_table(resident_get_system())), 6) + 0x798);
    screen_warp->unke0 = 0x3E8;
    Battle1E0E20Object2* held_object = screen_warp->unka4;

    if (held_object != 0)
    {
        held_object->unk2bc = 0x3E8;
    }

    return self;
}
