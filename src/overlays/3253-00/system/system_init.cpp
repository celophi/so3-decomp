#include "overlays/3253-00/system/system_init.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/system/battle_app.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/system/debug_memory.h"
#include "overlays/3253-00/system/disc_error.h"
#include "main/heap.h"
#include "overlays/lib/camera_packet.h"

struct Battle1DF930Object;
struct Battle1DF930Object18;
struct Battle1DFDF0Object2;
struct Battle1E0050Object3;
struct Battle1E0050Object4;
struct Battle1E0520Object13;
struct Battle1E0520Object14;
class Battle1E0520Object7;
class Battle1E0520Object9;
struct Battle1E0CD0Object2;
struct Battle1E0CD0Object5;
struct Battle1E0CD0Object3;
struct Battle1E0E20Object2;
struct Battle1F3440Object;

extern u8 D_1B6054[8];
extern s8 D_1B644C[8];
extern s32 D_1B6650;
extern Battle1DDA10Object* D_1B667C;
extern Battle1E0520Object7* D_1B6680;
extern u8 D_3D8440[];
extern s32 D_3D9D40[];
extern u8 D_3D9D50[8][4];
extern const char D_3DF990[];
extern const char D_3DF9C0[];
extern const char D_3DF9E0[];
extern const char D_3DFA10[];
extern s32 D_1B65EC;

s32 func_0010D570(s32 value0);

s32 func_00114E30(void* object0);

void func_003F4BF0(void* object0);

void func_00472CC0();

// TODO: This is lib_container_init; my guess is that the original declared it with another argument order.
void func_00496B00(float x, float y, float z, void* container, s32 code, s32 first, s32 second);

s32 func_004F4050(ResidentDmaQueue* queue);

struct Battle1DF930Object13
{
    u8 unk00[0x2C];
    Battle1DF930Object* unk2c;
    u8 unk30[0x8];
    ResidentHeap* unk38;
    u8 unk3c[0x3];
    u8 unk3f;
};

struct Battle1DF930Object
{
    u8 unk00[0xAC];
    ResidentHeap* unkac;
    u8 unkb0[0x2C];
    ResidentHeap* unkdc;
};

struct Battle1DF930Object18
{
    u8 unk00[0x80];
    s32 unk80;
    u8 unk84[0x4C];
    s32 unkd0[4];
};

/**
 * @brief Get the address of the 0x20 bytes in front of the aligned data that follows a header.
 * @param address Address of the header.
 * @return The address.
 */
static inline s32 get_header(s32 address)
{
    return (((s32)((u8*)address + 0x20) + 0xF) & ~0xF) - 0x20;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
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
            s32 megabytes = D_3D9D50[layout][slot2];

            if (megabytes == 0)
            {
                break;
            }

            sizes[slot2] = megabytes << 20;

            if (slot2 == 0)
            {
                sizes[slot2] += 0xC0000;

                if (self->unk3f != 0)
                {
                    sizes[slot2] += 0x180000;
                }
            }

            s32 allocation = allocate_low_block((Battle1DF530Object*)app, sizes[slot2] + 0x8B0, 0x80);

            if (allocation != 0)
            {
                allocations[slot2] = allocation;
                headers[slot2] = allocation;
                printf(D_3DF990, layout, slot2, headers[slot2]);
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
                        self->unk38->set_range((void*)get_header(headers[slot3]), sizes[slot3]);
                        is_first = false;
                    }
                    else
                    {
                        resident_heap_add_child_range(self->unk38, (void*)get_header(headers[slot3]), sizes[slot3]);
                    }

                    ((Battle1DF930Object18*)g_battle->status)->unkd0[slot3] = allocations[slot3];
                }
            }

            func_00100CA0((s32)self->unk38);
            g_payload_heap = (s32)self->unk38;
            is_created = true;
            g_override_packet_heap = (s32)self->unk38;
            app->unkdc = self->unk38;
            break;
        }

        for (s32 slot4 = 0; slot4 < 4; slot4++)
        {
            if (allocations[slot4] != 0)
            {
                free_battle_block(allocations[slot4], 783, D_3DF978);
                allocations[slot4] = 0;
            }
        }
    }

    if (!is_created)
    {
        delete self->unk38;
        self->unk38 = 0;
        g_payload_heap = 0;
        g_override_packet_heap = 0;
    }

    app->unkac = *(ResidentHeap**)(func_00101720(func_00101570(func_0010E3B0()), 5) + 0x8B4);
    ResidentHeap* field_heap = app->unkac;
    u32 size = self->unk3f != 0 ? 0xC0000 : 0x1A0000;
    s32 allocation = allocate_low_block((Battle1DF530Object*)app, size + 0x8B0, 0x80);

    if (allocation != 0)
    {
        resident_heap_add_child_range(field_heap, (void*)get_header(allocation), size);
        g_field_allocation_heap = field_heap;
        printf(D_3DF9C0, allocation);
    }
    else
    {
        if (self->unk38 != 0)
        {
            g_field_allocation_heap = self->unk38;
            printf(D_3DF9E0);
        }
        else
        {
            g_field_allocation_heap = 0;
        }

        app->unkac = 0;
    }

    ((Battle1DF930Object18*)g_battle->status)->unk80 = allocation;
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
    ResidentHeap* unk38;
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
    battle_setup = (void*)(func_00101720(func_00101570(func_0010E3B0()), 6) + 4);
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
                            file_size = func_0011F340(D_1B6610, file_key);
                        }

                        if (app->unk0c + file_size > 0x540000)
                        {
                            is_done = 1;
                        }
                        else
                        {
                            copied_bytes += file_size;

                            if (!is_first)
                            {
                                if (copied_bytes <= 0x140000)
                                {
                                    goto block_21;
                                }

                                goto block_25;
                            }

                        block_21:
                            block = (s32)self->unk38->allocate_top(file_size + 0x80, 0);
                            func_0013DAA0(0);

                            if (block != 0)
                            {
                                memcpy((void*)((block + 0x7F) & ~0x7F), source, file_size);
                                func_0040AC70(battle_setup, file_index, block, 1);
                                func_00100D60(source);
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
        } while (copied_bytes <= 0x140000);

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
    battle_setup = (Battle1E0050Object*)(func_00101720(func_00101570(func_0010E3B0()), 6) + 4);
    is_done = 0;
    probe_largest_free_block();
    step = self->unk18;

    switch (step)
    {
    case 0:
        func_003F4BF0(battle_setup);

        if (func_0011F340(D_1B6610, ((LibBattleSetup*)battle_setup)->get_file_key(2)) >= 0x149970)
        {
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
                        file_size = func_0011F340(D_1B6610, file_key);
                    }

                    copied_bytes += file_size;

                    if (is_first || copied_bytes <= 0x140000)
                    {
                        probe_largest_free_block();
                        low_block = allocate_low_block((Battle1DF530Object*)app, file_size, 0x80);
                        memcpy((void*)low_block, source, file_size);
                        func_0040AC70(battle_setup, file_index, low_block, 1);
                        func_00100D60(source);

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
        } while (copied_bytes <= 0x140000);

        break;
    case 2:
        self->unk18 = step + 1;
    case 3:
        if (self->unk3d != 0)
        {
            self->unk30 = allocate_high_block((Battle1DF2F0Object*)app, func_0011F340(D_1B6610, self->unk24), 0x80);
        }

        if (self->unk3e != 0)
        {
            self->unk34 = allocate_high_block((Battle1DF2F0Object*)app, func_0011F340(D_1B6610, self->unk28), 0x80);
        }

        for (buffer_index = 0; buffer_index < 2; buffer_index++)
        {
            app->unk54[buffer_index] = allocate_high_block((Battle1DF2F0Object*)app, 0x20000, 0x80);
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
                        file_size2 = func_0011F340(D_1B6610, file_key);
                    }

                    copied_bytes2 += file_size2;

                    if (is_first2 || copied_bytes2 <= 0x140000)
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
                        func_0040AC70(battle_setup, file_index2, high_block, 1);
                        free_battle_block(source2, 519, D_3DF978);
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
        } while (copied_bytes2 <= 0x140000);

        break;
    }

    probe_largest_free_block();
    return is_done;
}

/** The object that sets the battle's systems up, one step a frame. */
struct Battle1E0520Object16
{
    u8 unk00[0x2C];
    BattleData_18* app;
    u8 unk30[0x8];
    void* packet_heap;
};

struct Battle1E0520Object18
{
    u8 unk00[0x14C04];
    u8 unk14c04;
};

/** Ground light that the scene is drawn with. */
class Battle1E0520Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4B* translation);

    u8 unk04[0x270];
    float aspect_ratio;
    u8 unk278[0x18];
    float left;
    float top;
    float near;
    float unk29c;
    float right;
    float bottom;
    float far;
    float unk2ac;
    u8 unk2b0[0x118];
    s32 first_color;
    s32 second_color;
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

    virtual void func_slot30(BattleStageHolder* stage_holder);
};

struct Battle272100Object
{
    u8 unk00[0x14];
    BattleCharacterManager* characters;
};

/** Update list entry whose bit 2 keeps it running while the battle is paused. */
struct Battle1E0520Object14
{
    u8 unk00[0xF];
    u8 flags;
};

struct Battle1E0520Object13
{
    s32 count;
    s32 unk04;
    s32 unk08;

    Battle1E0520Object13()
    {
        count = 0;
    }
};

struct Battle2446A0Object2;
struct Battle2446A0Object3;
struct Battle244460Object;
struct Battle257F40Object;
struct Battle2594B0Object;
struct Battle262A60Object3;
struct Battle264F40Object3;

void set_up_camera_filter(Battle2446A0Object2* camera, Battle2446A0Object3* renderer, s32 display);

void* construct_actor_limits(Battle272100Object* self);

void* construct_decompressor(Battle257F40Object* self);

void* construct_effect_manager(Battle244460Object* self);

s32 construct_sequencer_manager(Battle262A60Object3* self);

s32 construct_magic_manager(Battle264F40Object3* self, s32 file_reader);

void* construct_near_actor_fade(Battle2594B0Object* self);

/**
 * @brief Set the box around everything that the light shines on.
 * @param light Light.
 * @param left Smallest X.
 * @param top Smallest Y.
 * @param near Smallest Z.
 * @param right Largest X.
 * @param bottom Largest Y.
 * @param far Largest Z.
 */
static inline void set_bounds(Battle1E0520Object7* light, float left, float top, float near, float right, float bottom, float far)
{
    light->left = left;
    light->top = top;
    light->near = near;
    light->unk29c = 1.0f;
    light->right = right;
    light->bottom = bottom;
    light->far = far;
    light->unk2ac = 1.0f;
}

/**
 * @brief Set the two colours of the light.
 * @param light Light.
 * @param first First colour.
 * @param second Second colour.
 */
static inline void set_colors(Battle1E0520Object7* light, s32 first, s32 second)
{
    light->first_color = first;
    light->second_color = second;
}

/** @brief Destroy the transform. */
inline LibCallbackTransform::~LibCallbackTransform()
{
}

/**
 * @brief Set up the renderer and the scene camera, then create the managers that the battle app holds and the three
 *        layers of the HUD.
 * @param self System setup.
 */
void create_battle_managers(Battle1E0520Object16* self)
{
    BattleData_18* app = self->app;
    BattleStatus* status = g_battle->status;
    probe_largest_free_block();
    probe_block(0x6000);
    set_up_camera_filter((Battle2446A0Object2*)g_battle->app->camera, (Battle2446A0Object3*)g_renderer, *(s32*)&D_1B667C);
    printf(D_3DFA10, (u32)(func_004F4050(D_001B660C) * 4) >> 10);
    status->image_address = 0xC00;
    status->palette_address = 0x3FF0;
    status->banner_image_address = 0x1000;
    status->banner_palette_address = 0x3FEC;

    if (((Battle1E0520Object18*)func_0010E3B0())->unk14c04 != 0)
    {
        status->face_image_address = g_field_runtime->unk5fc;
    }
    else
    {
        status->face_image_address = ((D_1B667C->unk12e0 & 0x1FF) << 11) / 64;
    }

    status->face_palette_address = 0x3FDC;
    s32 half_width = D_1B667C->unk3c6c / 2;
    s32 half_height = D_1B667C->unk3c6e / 2;
    FieldVec4B position(0.0f, 0.0f, -320.0f, 1.0f);
    D_1B6680->func_slot20(&position);
    set_bounds(D_1B6680, 0x800 - half_width, 0x800 - half_height, 100.0f, half_width + 0x800, half_height + 0x800, 1800.0f);
    set_colors(D_1B6680, 0xFFEE6B, 0xFFFFFF);
    D_1B6680->aspect_ratio = 1.3333334f * (1.0714285f * D_1B667C->unk3c6e) / D_1B667C->unk3c6c;
    D_1B6680->unk3d1 = 1;
    g_single_payload_lists = 0;
    ((LibRenderer*)g_renderer)->unk40ce = 0;
    ((LibRenderer*)g_renderer)->unk40cc = 1;
    ((LibRenderer*)g_renderer)->unk40d2 = 2;
    (*(Battle1E0520Object8**)&D_1B6650)->unk382 = 0;
    func_00472CC0();
    app->shows_debug_texts = 1;
    app->unk1f4 = 1;
    app->draw_scanlines = 0;
    app->freeze_phase = 0;
    app->is_step_button_held = 0;
    app->shows_sound_info = 0;
    app->is_invincible = 0;
    app->has_reshuffled_characters = 0;
    D_1B65EC = 1;
    probe_block(0x6000);
    void* characters = operator new(0x13C, 296, D_3DF978);

    if (characters != 0)
    {
        characters = construct_character_manager(characters);
    }

    app->characters = (BattleCharacterManager*)characters;
    void* actor_limiter = operator new(0x1C, 297, D_3DF978);

    if (actor_limiter != 0)
    {
        actor_limiter = construct_actor_limits((Battle272100Object*)actor_limiter);
    }

    *(Battle272100Object**)app->actor_limiter = (Battle272100Object*)actor_limiter;
    void* stage_holder = operator new(0x7C, 298, D_3DF978);

    if (stage_holder != 0)
    {
        stage_holder = construct_stage_holder(stage_holder);
    }

    app->stage_holder = (BattleStageHolder*)stage_holder;
    func_0013DAA0(0);
    ((LibRenderer*)g_renderer)->set_next_list(app->characters);
    ((Battle1E0520Object9*)app->characters)->func_slot30(app->stage_holder);
    (*(Battle272100Object**)app->actor_limiter)->characters = app->characters;
    g_update_list->append_node(*(Battle272100Object**)app->actor_limiter, -1);
    void* decompressor = operator new(0x864, 310, D_3DF978);

    if (decompressor != 0)
    {
        decompressor = construct_decompressor((Battle257F40Object*)decompressor);
    }

    app->decompressor = decompressor;
    g_update_list->append_node(app->decompressor, -1);
    ((Battle1E0520Object14*)app->decompressor)->flags |= 4;
    app->file_reader = new (315, D_3DF978) BattleDataReadManager((BattleDecompressor*)app->decompressor);
    g_update_list->append_node(app->file_reader, -1);
    status->image_table = (BattleData_68_8c*)operator new(8, 319, D_3DF978);
    status->face_image_table = (BattleData_68_90*)operator new(8, 320, D_3DF978);
    void* effects = operator new(0xAC, 323, D_3DF978);

    if (effects != 0)
    {
        effects = construct_effect_manager((Battle244460Object*)effects);
    }

    app->effects = (BattleEffectManager*)effects;
    void* sequencers = operator new(0x134, 326, D_3DF978);

    if (sequencers != 0)
    {
        sequencers = (void*)construct_sequencer_manager((Battle262A60Object3*)sequencers);
    }

    app->sequencers = sequencers;
    g_update_list->append_node(app->sequencers, -1);
    void* magic = operator new(0x108, 330, D_3DF978);

    if (magic != 0)
    {
        magic = (void*)construct_magic_manager((Battle264F40Object3*)magic, (s32)app->file_reader);
    }

    app->magic = (BattleMagicManager*)magic;
    g_update_list->append_node(app->magic, -1);
    app->item_effects = (BattleMagicScript*)new (334, D_3DF978) Battle1E0520Object13;
    void* occlusion_fader = operator new(0x30, 337, D_3DF978);

    if (occlusion_fader != 0)
    {
        occlusion_fader = construct_near_actor_fade((Battle2594B0Object*)occlusion_fader);
    }

    *(Battle1E0520Object14**)app->unk7c = (Battle1E0520Object14*)occlusion_fader;
    g_update_list->append_node(*(Battle1E0520Object14**)app->unk7c, -1);
    (*(Battle1E0520Object14**)app->unk7c)->flags |= 4;
    void* packet_heap = operator new(0x58, 342, D_3DF978);

    if (packet_heap != 0)
    {
        packet_heap = (void*)func_00114E30(packet_heap);
    }

    self->packet_heap = packet_heap;
    func_0013DAA0(0);

    for (s32 layer = 0; layer < 3; layer++)
    {
        LibContainer* container = new (351, D_3DF978) LibContainer;
        func_0013DAA0(0);
        u32 draw_order = D_3D9D40[layer];
        func_00496B00(320.0f, 224.0f, draw_order, container, D_1B644C[layer], D_1B6054[layer], draw_order);
        lib_queue_display_object(g_field_runtime, container);
        (&app->back_layer)[layer] = container;
    }

    probe_largest_free_block();
}

/** @brief Destroy the list receiver. */
LibListReceiver::~LibListReceiver()
{
}

struct QuadwordSetterOwnertext_001DD3C0
{
    u8 unk00[0x20];
    unsigned __int128 slots[3];
    u8 ready;
};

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
    u8 unk18[0x14];
    Battle1E0CD0Object5* unk2c;
};

struct Battle1E0CD0Object5
{
    u8 unk00[0xD4];
    void* unkd4;
    u8 unkd8[0x110];
    LibPacketList* unk1e8;
};

struct Battle1E0CD0Object
{
    u8 unk00[0x788];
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
            Battle1E0CD0Object5* app = self->unk2c;
            app->unk1e8 = new (892, D_3DF978) LibPacketList(0xC000);
            ((LibUpdateList*)g_renderer)->append_node(app->unk1e8, -1);
            BattleStatus* status = g_battle->status;
            status->system_messages = (s32)lib_load_resource_slot(g_field_runtime, D_3D8440);
            void* disc_error = operator new(0x40, 900, D_3DF978);

            if (disc_error != 0)
            {
                disc_error = construct_disc_error((Battle1F3440Object*)disc_error);
            }

            app->unkd4 = disc_error;
            g_update_list->append_node(app->unkd4, -1);
            BattleSetup* setup = new (909, D_3DF978) BattleSetup((BattleData_18*)app);

            g_update_list->append_node(setup, -1);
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
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_157650;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk3d = 0;
    self->unk3e = 0;
    self->unk3f = 0;
    self->unk2c = app;
    self->unk38 = 0;
    self->unk3c = 0;
    Battle1E0E20Object* screen_warp = (Battle1E0E20Object*)*(s32*)((u8*)resident_find_entry((resident_get_entry_table(resident_get_system())), 6) + 0x788);
    screen_warp->unke0 = 0x3E8;
    Battle1E0E20Object2* held_object = screen_warp->unka4;

    if (held_object != 0)
    {
        held_object->unk2bc = 0x3E8;
    }

    return self;
}
