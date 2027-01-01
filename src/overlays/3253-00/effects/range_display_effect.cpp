#include "overlays/3454-00/effects/range_display_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/system/Init.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_effect_body.h"

class Battle39F5E0Object3;
struct Battle39F2E0Object3;
struct Battle39F2E0Object5;
struct Battle39F2E0Object6;
struct Battle39F2E0Object7;
struct Battle39F5E0Object11;
struct BattleIndexedData;
struct BattleIndexedDataBlock;

struct Battle39F2E0Object4
{
    u8 unk00[0x40];
    Battle39F2E0Object6* unk40;
    Battle39F2E0Object5* unk44;
    float unk48;
    float unk4c;
    float unk50;
    s32 unk54;
    float wave_width;
    float unk5c;
    u8 unk60[0x2];
    u8 unk62;
    u8 unk63;
};

struct Battle39F2E0Object6
{
    u8 unk00[0x973];
    u8 unk973;
};

struct Battle39F2E0Object5
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    u8 unk30[0xA08];
    Battle39F2E0Object3* unka3c;
    Battle39F2E0Object7* unka40;
    u8 unka44[0xC];
    s32 unka50;
    u8 pada50[0x10];
};

struct Battle39F2E0Object7
{
    FieldVec4A unk0;
    s32 unk10;
    u8 unk14;
    s8 unk15;
    u8 unk16[0xA];
};

struct Battle39F2E0Object3
{
    u8 unk00[0x40];
    float unk40;
    u32 unk44;
    u8 unk48[0x8];
};

/**
 * @brief Find an entry that is not in use.
 * @param object Object that owns the entries.
 * @return Its index, or -1 when all are in use.
 */
static inline s32 find_free_entry(Battle39F2E0Object5* object)
{
    s32 i = 0;
    Battle39F2E0Object7* entries = object->unka40;

    for (; i < object->unka50; i++, entries++)
    {
        if (entries->unk14 == 0)
        {
            return i;
        }
    }

    printf(g_multi_wave_does_not_have_text);
    return -1;
}

/**
 * @brief Set an entry back to its defaults.
 * @param object Object that owns the entries.
 * @param index Index of the entry.
 * @return The entry, or null.
 */
static inline Battle39F2E0Object7* reset_entry(Battle39F2E0Object5* object, s32 index)
{
    Battle39F2E0Object7* entry = &object->unka40[index];

    if (entry != 0)
    {
        clear_vector((LibVector4*)&entry->unk0);
        entry->unk0.w = 1.0f;
        entry->unk10 = 0;
        entry->unk14 = 0;
        entry->unk15 = 1;
        return entry;
    }

    return 0;
}

/**
 * @brief Mark an entry as used and take the alpha of its two parts from their colors.
 * @param object Object that owns the entries.
 * @param value Index of the entry.
 */
static inline void show_entry(Battle39F2E0Object5* object, s32 value)
{
    object->unka40[value].unk14 = 1;
    s32 index = value * 2;
    Battle39F2E0Object3* target = &object->unka3c[index];
    target->unk40 = (float)(target->unk44 >> 24);
    (target + 1)->unk40 = (float)((target + 1)->unk44 >> 24);
}

/**
 * @brief Start a new wave each time the pulse of the range display comes round.
 * @param self Range display to update.
 */
void update_range_display(Battle39F2E0Object4* self)
{
    if (self->unk62 != 0)
    {
        u8 is_wave_due;

        if (self->unk40 != 0)
        {
            is_wave_due = self->unk40->unk973;
        }
        else if (!(self->unk48 < self->unk5c))
        {
            self->unk48 = 0.0f;
            is_wave_due = true;
        }
        else
        {
            is_wave_due = false;
            self->unk48 += g_frame_ticks;
        }

        if (is_wave_due)
        {
            Battle39F2E0Object5* waves = self->unk44;

            if (waves != 0 && self->unk63 != 0)
            {
                s32 wave_index = find_free_entry(waves);

                if (wave_index >= 0)
                {
                    Battle39F2E0Object7* wave = reset_entry(waves, wave_index);
                    wave->unk0 = waves->unk20;
                    wave->unk15 = 0;
                    BattleWaveRing* ring = ((BattleMultiWaveModel*)waves)->reset_wave_ring(wave_index);
                    float radius = self->unk4c;
                    float width;

                    if (self->wave_width > 0.0f)
                    {
                        width = 0.4f * self->wave_width;
                    }
                    else
                    {
                        width = 0.3f * radius;
                    }

                    float speed = self->unk50;
                    s32 color = (self->unk54 & 0xFFFFFF) | 0x60000000;
                    ring->alpha_speed = -300.0f * speed;
                    ring->alpha_acceleration = -100.0f * speed;
                    ring->radius = radius;
                    ring->height = 25.0f + width;
                    ring->color = color;
                    ring[1].alpha_speed = ring->alpha_speed;
                    ring[1].alpha_acceleration = ring->alpha_acceleration;
                    ring[1].radius = radius;
                    ring[1].height = 25.0f + -1.0f * width;
                    ring[1].color = color;
                    float size = width * speed;
                    FieldVec4A velocity;
                    clear_vector((LibVector4*)&velocity);
                    velocity.z = 10.0f * size;
                    FieldVec4A acceleration;
                    clear_vector((LibVector4*)&acceleration);
                    acceleration.z = -5.5f * size;
                    ring->velocity = velocity;
                    ring->acceleration = acceleration;
                    ring[1].velocity = velocity;
                    ring[1].acceleration = acceleration;
                    show_entry(waves, wave_index);
                }
            }
        }

        self->unk63 = 1;
    }
}

class Battle39F5E0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual s32 func_slot108(s32 value0);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xC];
    s8 unk834;
    u8 unk835[0x112];
    s8 unk947;
    u8 unk948[0x14];
    float unk95c;
    float unk960;
    u8 unk964[0x4];
    s32 unk968;
    float unk96c;
    u8 unk970;
    u8 unk971;
    s8 unk972;
};

struct Battle39F5E0Object4
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    Battle39F5E0Object* unk40;
    Battle39F5E0Object3* unk44;
    u8 unk48[0x4];
    float unk4c;
    u8 unk50[0x4];
    s32 unk54;
    u8 unk58[0x8];
    u8 unk60;
    u8 unk61;
};

class Battle39F5E0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0, s32 value1);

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

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x4];
    s8 unk834;
    u8 unk835[0xEF];
    s32 unk924;
    u8 unk928[0x14];
    s32 unk93c;
    s32 unk940;
    u8 unk944[0x2];
    s8 unk946;
    s8 unk947;
    u8 unk948[0x108];
    u8 unka54;
};

struct Battle39F5E0Object6
{
    u8 unk00[0x4];
    Battle39F5E0Object11* unk04;
};

struct Battle39F5E0Object11
{
    u8 unk00[0x1C0];
    s32 unk1c0;
    s32 unk1c4;
};

/**
 * @brief Create the ground circle and the rising waves of the range display.
 * @param display Range display that keeps both models.
 * @return Always one.
 */
s32 create_range_display_models(void* display)
{
    BattleIndexedData file_list;
    Battle39F5E0Object6 layout;
    FieldVec4A position;
    Battle39F5E0Object4* self = (Battle39F5E0Object4*)display;
    void* circle_memory = operator new(0x980, 106, g_range_display_effect_cpp_name);

    if (circle_memory != 0)
    {
        circle_memory = func_003987E0((Battle39EEB0Object*)circle_memory);
    }

    Battle39F5E0Object* circle = (Battle39F5E0Object*)circle_memory;

    if (circle != 0)
    {
        position = self->unk30;
        position.y = 0.0f;
        float radius = self->unk4c;
        float height = 0.15f * radius;
        height = ee_min(height, 25.0f);
        circle->unk947 = 5;
        circle->func_slot20(&position);
        circle->unk972 = 1;
        circle->unk960 = radius;
        circle->unk972 = 1;
        circle->unk95c = height;
        circle->unk968 = self->unk54;
        s32 ring_count = self->unk61;
        circle->unk970 = self->unk60;
        circle->unk971 = ring_count;
        circle->unk96c = circle->unk971 - 1;
        circle->unk834 = 2;
        bool is_circle_added = 0;

        if (circle->func_slot108(ring_count) != 0)
        {
            s32 circle_slot = g_battle->app->effects->add_without_leak_check(circle, 0, 2);

            if (circle_slot >= 0)
            {
                is_circle_added = 1;
                circle->unk820 = 2;
                circle->unk824 = circle_slot;
                self->unk40 = circle;
            }
        }

        if (!is_circle_added)
        {
            circle->func_slot10();
            circle = 0;
            FlushCache(0);
        }
    }

    if (circle == 0)
    {
        battle_show_debug_text(new (139, g_range_display_effect_cpp_name) BattleDebugText, g_range_display_effect_circle_text);
    }

    void* waves_memory = operator new(0xA60, 145, g_range_display_effect_cpp_name);

    if (waves_memory != 0)
    {
        waves_memory = func_0039B6A0((BattleEffectBody*)waves_memory);
    }

    Battle39F5E0Object3* waves = (Battle39F5E0Object3*)waves_memory;

    if (waves != 0)
    {
        bool are_waves_added = 0;
        waves->unka54 = self->unk60;

        if (((BattleMultiWaveModel*)waves)->allocate_waves(2) != 0)
        {
            s32 texture = g_battle->app->effect_textures->model->texture;
            set_indexed_data(&file_list, (BattleIndexedDataBlock*)(g_battle->status->common_file));
            func_00456D60(&layout, (void*)battle_get_indexed_entry(&file_list, 3));
            s32 uv_end = layout.unk04->unk1c4;
            s32 uv_start = layout.unk04->unk1c0;
            waves->unk924 = texture;
            waves->unk93c = uv_start;
            waves->unk940 = uv_end;
            waves->unk946 = 0;
            waves->unk947 = 5;
            waves->func_slot20(&self->unk30, uv_end);
            waves->unk828 = 0;
            waves->unk82c = 0;
            waves->unk834 = 2;

            if (waves->func_slot108() != 0)
            {
                s32 waves_slot = g_battle->app->effects->add_without_leak_check(waves, 0, 2);

                if (waves_slot >= 0)
                {
                    are_waves_added = 1;
                    waves->unk820 = 2;
                    waves->unk824 = waves_slot;
                    self->unk44 = waves;
                }
            }
        }

        if (!are_waves_added)
        {
            waves->func_slot10();
            waves = 0;
            FlushCache(0);
        }
    }

    if (waves == 0)
    {
        battle_show_debug_text(new (182, g_range_display_effect_cpp_name) BattleDebugText, g_range_display_effect_ring_text);
    }

    return 1;
}

/** @brief Destroy the range display and stop its sounds. */
BattleRangeDisplay::~BattleRangeDisplay()
{
}

/** @brief Construct a range display with a radius of 500, 24 sides and 10 rings. */
BattleRangeDisplay::BattleRangeDisplay()
{
    clear_vector((LibVector4*)&unk30);
    unk30.w = 1.0f;
    unk40 = 0;
    unk44 = 0;
    unk48 = 12.0f;
    radius = 500.0f;
    unk50 = 0.4f;
    color = 0x804060FF;
    wave_width = 0.0f;
    unk5c = 30.0f;
    side_count = 0x18;
    ring_count = 10;
    unk62 = 0;
    unk63 = 1;
    unk64 = 0;
}
