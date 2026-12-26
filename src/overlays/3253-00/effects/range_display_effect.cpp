#include "overlays/3253-00/effects/range_display_effect.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"

class Battle39F5E0Object3;
struct Battle39F2E0Object3;
struct Battle39F2E0Object5;
struct Battle39F2E0Object6;
struct Battle39F2E0Object7;
struct Battle39F5E0Object11;
struct Battle39F8A0Object2;
struct Battle39FE80Object2;
struct Battle3A16D0Object3;
struct BattleIndexedData;
struct BattleIndexedDataBlock;

extern u8 D_168650[];

struct Battle39F2E0Object4
{
    u8 unk00[0x40];
    Battle39F2E0Object6* unk40;
    Battle39F2E0Object5* unk44;
    float unk48;
    float unk4c;
    float unk50;
    s32 unk54;
    float unk58;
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

struct Battle39F2E0Object2
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    u8 unk40[0x4];
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    u8 unk70[0x10];
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
    u8 unk90[0x4];
    s32 unk94;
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

    printf(D_3E9E10);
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
                    Battle39F2E0Object2* ring = (Battle39F2E0Object2*)reset_wave_ring((Battle39FE80Object2*)waves, wave_index);
                    float radius = self->unk4c;
                    float width;

                    if (self->unk58 > 0.0f)
                    {
                        width = 0.4f * self->unk58;
                    }
                    else
                    {
                        width = 0.3f * radius;
                    }

                    float speed = self->unk50;
                    s32 color = (self->unk54 & 0xFFFFFF) | 0x60000000;
                    ring->unk30 = -300.0f * speed;
                    ring->unk34 = -100.0f * speed;
                    ring->unk38 = radius;
                    ring->unk3c = 25.0f + width;
                    ring->unk44 = color;
                    ring->unk80 = ring->unk30;
                    ring->unk84 = ring->unk34;
                    ring->unk88 = radius;
                    ring->unk8c = 25.0f + -1.0f * width;
                    ring->unk94 = color;
                    float size = width * speed;
                    FieldVec4A velocity;
                    clear_vector((LibVector4*)&velocity);
                    velocity.z = 10.0f * size;
                    FieldVec4A acceleration;
                    clear_vector((LibVector4*)&acceleration);
                    acceleration.z = -5.5f * size;
                    ring->unk00 = velocity;
                    ring->unk10 = acceleration;
                    ring->unk50 = velocity;
                    ring->unk60 = acceleration;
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

struct Battle39F5E0Object5
{
    u8 unk00[0x8];
};

/**
 * @brief Create the ground circle and the rising waves of the range display.
 * @param display Range display that keeps both models.
 * @return Always one.
 */
s32 create_range_display_models(void* display)
{
    Battle39F5E0Object5 file_list;
    Battle39F5E0Object6 layout;
    FieldVec4A position;
    Battle39F5E0Object4* self = (Battle39F5E0Object4*)display;
    void* circle_memory = (void*)func_00100E70(0x980, 106, D_3E9E40);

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
            s32 circle_slot = battle_add_effect_entry(g_battle->app->effects, circle, 0, 2);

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
            func_0013DAA0(0);
        }
    }

    if (circle == 0)
    {
        battle_show_debug_text(new (139, D_3E9E40) BattleDebugText, D_3E9E60);
    }

    void* waves_memory = (void*)func_00100E70(0xA60, 145, D_3E9E40);

    if (waves_memory != 0)
    {
        waves_memory = func_0039B6A0((BattleEffectBody*)waves_memory);
    }

    Battle39F5E0Object3* waves = (Battle39F5E0Object3*)waves_memory;

    if (waves != 0)
    {
        bool are_waves_added = 0;
        waves->unka54 = self->unk60;

        if (allocate_waves((Battle3A16D0Object3*)waves, 2) != 0)
        {
            s32 texture = (s32)g_battle->app->clut_changer->unk00->unk220;
            set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)(g_battle->status->common_file));
            func_00456D60(&layout, (void*)battle_get_indexed_entry((BattleIndexedData*)&file_list, 3));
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
                s32 waves_slot = battle_add_effect_entry(g_battle->app->effects, waves, 0, 2);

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
            func_0013DAA0(0);
        }
    }

    if (waves == 0)
    {
        battle_show_debug_text(new (182, D_3E9E40) BattleDebugText, D_3E9E80);
    }

    return 1;
}

struct Battle39F8A0Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle39F8A0Object2* unk1c;
    s32 unk20;
};

struct Battle39F8A0Object2
{
    s32 unk00[1];
};

/**
 * @brief Destroy the range display and stop its sounds.
 * @param self Range display to destroy.
 * @param flags Positive to also free the memory.
 * @return The range display.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00399390(Battle39F8A0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_168650;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 index = 0; index < self->unk20; index++)
                {
                    s32 sound = self->unk1c->unk00[index];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[index] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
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
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle39F9F0Object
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
    u8 unk24[0x1];
    s8 unk25;
    u8 unk26[0xA];
    FieldVec4A unk30;
    s32 unk40;
    s32 unk44;
    float unk48;
    float unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    s8 unk60;
    s8 unk61;
    s8 unk62;
    s8 unk63;
    s8 unk64;
};

/**
 * @brief Construct a range display with a radius of 500, 24 sides and 10 rings.
 * @param self Range display to construct.
 * @return The range display.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003994E0(Battle39F9F0Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk00 = (s32)D_168650;
    clear_vector((LibVector4*)&self->unk30);
    self->unk30.w = 1.0f;
    self->unk40 = 0;
    self->unk44 = 0;
    self->unk48 = 12.0f;
    self->unk4c = 500.0f;
    self->unk50 = 0x3ECCCCCD;
    self->unk54 = 0x804060FF;
    self->unk58 = 0;
    self->unk5c = 30.0f;
    self->unk60 = 0x18;
    self->unk61 = 10;
    self->unk62 = 0;
    self->unk63 = 1;
    self->unk64 = 0;
    return self;
}
