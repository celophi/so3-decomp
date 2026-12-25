#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/effects/inline_methods.h"
#include "overlays/3454-00/effects/spark_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_object.h"

class BattleActor;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

class Battle3BADF0Object;
struct Battle3BADF0Object2;
struct Battle3BBBB0Object4;
struct Battle3BBBB0Object5;
class Battle3BBDC0Object5;
struct Battle3BBF90Object2;
struct Battle3BBF90Object3;
struct Battle3BBF90Object5;
class Battle3BC1D0Object10;
class Battle3BC1D0Object5;
struct Battle3BC1D0Object6;
struct Battle3BC3C0Object2;
struct Battle3BC3C0Object3;
struct Battle3BC3C0Object5;
struct Battle3BC3C0Object7;
struct Battle3BC5C0Object;
struct Battle3BC5C0Object2;
struct Battle3BC5C0Object3;
class Battle3BC680Object;
struct Battle3BC680Object3;
class Battle3BC680Object4;
class Battle3BCA60Object;
struct Battle3BCA60Object3;
struct Battle3BCE80Object2;
class Battle3BCE80Object4;
struct Battle3BD070Object;
struct Battle3CD880Object;
struct Battle3CF6A0Object;

extern u8 D_16CD18[];

u8 func_0045BD20(void* map, void* start, void* end);

struct Battle3BADF0Object3
{
    u8 unk00[0x60];
    Battle3BADF0Object* unk60;
    u8 unk64[0x4];
    float unk68;
    u8 unk6c[0x8];
    s32 unk74;
    s8 unk78;
    s8 unk79;
};

class Battle3BADF0Object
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x134];
    s32 unk220;
    Battle3BADF0Object2* unk224;
    s32 unk228;
    s32 unk22c;
    s32 unk230;
};

struct Battle3BADF0Object2
{
    u8 unk00[0x270];
    FieldVec4A unk270;
    u8 unk280[0x100];
    float unk380;
    float unk384;
    u8 unk388[0x8];
    float unk390;
    float unk394;
};

struct Battle3BADF0Object4
{
    u8 unk00[0x8];
};

struct Battle3BADF0ObjectLayout
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    s32 unk230;
    u8 unk234[0xC];
};

struct Battle3BADF0ObjectLayoutInit : Battle3BADF0ObjectLayout
{
    Battle3BADF0ObjectLayoutInit()
    {
    construct_battle_model_object(this);
    }
};

struct Battle3BADF0ObjectLayoutBase : Battle3BADF0ObjectLayoutInit
{
    Battle3BADF0ObjectLayoutBase()
    {
    func_003B60D0((Battle3B60D0Object2*)unkd0);
    unk00 = (s32)D_16F5E0;
    unke8 = (s32)D_16F600;
    }

    ~Battle3BADF0ObjectLayoutBase();
};

struct Battle3BADF0ObjectLayoutMade : Battle3BADF0ObjectLayoutBase
{
    Battle3BADF0ObjectLayoutMade()
    {
    unk00 = (s32)D_16E720;
    unke8 = (s32)D_16E740;
    unk224 = 0;
    unk220 = 0;
    unk228 = 0;
    unk22c = 0;
    unk230 = 0;
    }
};

/**
 * @brief Stop the growing ice and start the pieces that fly off when it breaks.
 *
 * Without memory for the pieces the ice only fades.
 *
 * @param self Freeze effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void shatter_freeze_effect(Battle3BADF0Object3* self)
{
    Battle3BADF0Object4 resources;
    FieldVec4A color;
    self->unk78 = 1;
    Battle3BADF0Object* shards = (Battle3BADF0Object*)new (0) Battle3BADF0ObjectLayoutMade;

    if (shards != 0)
    {
        set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);
        bool failed = 1;

        if (shards->func_slot50(battle_get_indexed_entry((BattleIndexedData*)&resources, (s32)0x34), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shards, 1, 2);

            if (slot >= 0)
            {
                shards->unkd0 = 2;
                shards->unkd4 = slot;
                Battle3BADF0Object2* emitter = shards->unk224;
                failed = 0;

                if (emitter != 0)
                {
                    float size_scale = self->unk68;
                    float size = 5.0f * size_scale;
                    emitter->unk380 = size;
                    float size_change = 3.0f * size_scale;
                    emitter->unk384 = size;
                    emitter->unk390 = size_change;
                    emitter->unk394 = size_change;
                    color.x = 64.0f;
                    color.y = 96.0f;
                    color.z = 128.0f;
                    color.w = 96.0f;
                    emitter->unk270 = color;
                    self->unk74 = 0;
                    self->unk79 = 1;
                }
            }
        }

        if (failed)
        {
            shards->func_slot10();
            shards = 0;
            FlushCache(0);
        }
    }

    self->unk60 = shards;
}

struct Battle3BAFB0Actor
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x220];
    void* unk290;
    u8 unk294[0x28C];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    /**
     * @brief Return the position.
     * @return The vector itself.
     */
    FieldVec4A& get_position()
    {
    return unk60;
    }
};

struct Battle3BAFB0Runtime
{
    u8 unk00[0x2C];
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
    u8 unk2d[0x3B];
    BattleStatus* unk68;

    /**
     * @brief Set bit 3.
     * @param value New value.
     */
    void set_bit3(u8 value)
    {
    bit3 = value;
    }
};

class Battle3BAFB0Effect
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

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C(FieldVec4A* position, s32 count);

    u8 unk04[0x1D9];
    s8 unk1dd;
};

class Battle3BAFB0Stream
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

    u8 unk04[0xB3C];
    FieldVec4A unkb40;
    FieldVec4A unkb50;
};

class Battle3BAFB0Emitter
{
public:
    Battle3BAFB0Stream* unk00;
    u8 unk04[0x8];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();
};

class Battle3BAFB0Object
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

    u8 unk04[0x1C];
    float unk20;
    float unk24;
    u8 unk28[0x4];
    u8 unk2c;
    u8 unk2d[0x3];
    Battle3BAFB0Emitter unk30;
    u8 unk40[0x20];
    Battle3BAFB0Effect* unk60;
    Battle3BAFB0Actor* unk64;
    float unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    bool unk78;
    bool unk79;
};

/**
 * @brief Normalise the horizontal part of a direction and point it down.
 * @param direction Direction to change.
 */
static inline void point_down(FieldVec4A* direction)
{
    float inverse = ee_rsqrt_separate(1.0f, direction->x * direction->x + direction->z * direction->z);
    direction->x *= inverse;
    direction->z *= inverse;
    direction->y = -1.0f;

    // TODO: Never true. The original has an unused vector here, and this is the only shape I found that keeps it.
    if (direction != direction)
    {
        FieldVec4A copy;
        copy.x = 0.0f;
    }
}

/**
 * @brief Copy a vector through one 128-bit value.
 * @param out Destination.
 * @param in Vector to copy.
 */
static inline void copy_vector(FieldVec4A* out, const FieldVec4A* in)
{
    unsigned __int128 value = *(const unsigned __int128*)in;
    *(unsigned __int128*)out = value;
}

/**
 * @brief Cover the frozen actor in ice, or throw pieces off its surface once the ice breaks.
 *
 * The places are found by casting short lines through the actor's hit shape in random directions.
 *
 */
void BattleFreezeEffect::update()
{
    Battle3BAFB0Object* self = (Battle3BAFB0Object*)this;

    if (has_missing_bits(((Battle3BAFB0Runtime*)g_battle)->unk68->pause_flags, self->unk2c))
    {
        return;
    }

    ((Battle3BAFB0Runtime*)g_battle)->set_bit3(1);

    if (!self->unk78)
    {
        self->unk20 += D_1B6688;

        if (!(self->unk20 < self->unk24))
        {
            self->unk20 -= self->unk24;
            Battle3BAFB0Actor* actor = self->unk64;
            g_shape_test_mask = 1;
            g_second_shape_test_mask = 1;

            for (s32 i = 0; i < self->unk6c; i++)
            {
                float size = actor->unk520;
                float radius = 2.0f * size;
                float spread = 2.0f * radius;
                float height = actor->unk698;
                FieldVec4A start = actor->get_position();
                start.x += radius * (0.1f - 0.2f * battle_random_fraction());
                start.y -= height * (0.4f + 0.2f * battle_random_fraction());
                start.z += radius * (0.1f - 0.2f * battle_random_fraction());
                FieldVec4A end;
                copy_vector(&end, &start);
                end.x += radius - spread * battle_random_fraction();
                end.y += 2.0f * height - 4.0f * height * battle_random_fraction();
                end.z += radius - spread * battle_random_fraction();
                FieldVec4A direction;
                vu0_link_load_segment(&start, &end);
                float step = 0.2f * vector_distance(&start, &end);
                vu0_store_vf2_minus_vf1(&direction);
                func_004CF5E0(&direction);

                for (s32 j = 0; j < 5; j++)
                {
                    FieldVec4A from;
                    FieldVec4A to;
                    vu0_load_vf1_direction_and_scale(&direction, step);
                    vu0_store_step_back_vf2(&from, &to);

                    if (func_0045BD20(actor->unk290, &from, &to))
                    {
                        FieldVec4A contacts[2];
                        s32 nearest = find_nearest_point(&from, contacts, func_0045DCC0(contacts), 0);
                        point_down(&direction);
                        func_004CF5E0(&direction);
                        self->unk30.unk00->unkb40 = contacts[nearest];
                        self->unk30.unk00->unkb50 = direction;
                        break;
                    }

                    vu0_load_vf2(&to);
                }

                self->unk30.unk00->func_slotFC();
            }
        }
    }
    else if (!self->unk79)
    {
        if (self->unk30.func_slot18() == 0)
        {
            self->func_slot24();
        }
    }
    else
    {
        Battle3BAFB0Effect* effect = self->unk60;

        if (effect != 0)
        {
            self->unk74++;

            if (self->unk74 >= self->unk70)
            {
                self->unk79 = 0;
                effect->unk1dd = 1;
            }

            Battle3BAFB0Actor* actor = self->unk64;
            g_shape_test_mask = 1;
            g_second_shape_test_mask = 1;

            for (s32 i = 0; i < 4; i++)
            {
                float size = actor->unk520;
                float radius = 3.5f * size;
                float spread = 2.0f * radius;
                float height = actor->unk698;
                FieldVec4A start = actor->get_position();
                start.x += radius * (0.1f - 0.2f * battle_random_fraction());
                start.y -= height * (0.4f + 0.2f * battle_random_fraction());
                start.z += radius * (0.1f - 0.2f * battle_random_fraction());
                FieldVec4A end;
                copy_vector(&end, &start);
                end.x += radius - spread * battle_random_fraction();
                end.y += 2.5f * height - 5.0f * height * battle_random_fraction();
                end.z += radius - spread * battle_random_fraction();
                FieldVec4A direction;
                vu0_link_load_segment(&start, &end);
                float step = 0.2f * vector_distance(&start, &end);
                vu0_store_vf2_minus_vf1(&direction);
                func_004CF5E0(&direction);

                for (s32 j = 0; j < 5; j++)
                {
                    FieldVec4A from;
                    FieldVec4A to;
                    vu0_load_vf1_direction_and_scale(&direction, step);
                    vu0_store_step_back_vf2(&from, &to);

                    if (func_0045BD20(actor->unk290, &from, &to))
                    {
                        FieldVec4A contacts[2];
                        s32 nearest = find_nearest_point(&from, contacts, func_0045DCC0(contacts), 0);
                        FieldVec4A position;
                        vu0_move_along_xyz(&position, &contacts[nearest], &direction, 20.0f);
                        effect->func_slot5C(&position, 2);
                        break;
                    }

                    vu0_load_vf2(&to);
                }
            }
        }
    }

    ((Battle3BAFB0Runtime*)g_battle)->set_bit3(0);
}

class Battle3BBBB0Object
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

    virtual s32 func_slot48(void* value0);

    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x4];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x10];
    s8 unk2c;
    u8 unk2d[0x3];
    Battle3BBBB0Object4* unk30;
    u8 unk34[0x30];
    BattleActor* unk64;
    float unk68;
    s32 unk6c;
    s32 unk70;
};

struct Battle3BBBB0Object3
{
    u8 unk00[0xA0];
    float unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x4];
    float unkb0;
    u8 unkb4[0x4];
    s32 unkb8;
    u8 unkbc[0x10];
    float unkcc;
    u8 unkd0[0x28];
    float unkf8;
    u8 unkfc[0x14];
    s32 unk110;
    u8 unk114[0x10];
    BattleActor* unk124;
    u8 unk128[0x40];
};

struct Battle3BBBB0Object4
{
    u8 unk00[0xA80];
    Battle3BBBB0Object5* unka80;
};

struct Battle3BBBB0Object5
{
    u8 unk00[0x3C];
    s8 unk3c;
};

struct Battle3BBBB0Object2
{
    u8 unk00[0x8];
};

/**
 * @brief Start the ice that grows on a frozen actor.
 *
 * The amount and the size of the ice depend on the size of the actor.
 *
 * @param self Freeze effect.
 * @param actor Frozen actor.
 * @return Whether the effect was started.
 */
bool start_freeze_effect(Battle3BBBB0Object* self, BattleActor* actor)
{
    Battle3BBBB0Object2 resources;
    Battle3BBBB0Object3 settings;
    float size_scale;
    float growth_scale;
    s32 pieces_per_step;
    s32 duration;
    s32 shatter_steps;
    self->unk64 = actor;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);
    memcpy(&settings, (void*)(battle_get_indexed_entry((BattleIndexedData*)&resources, 60)), 0x160);
    settings.unkb8 = (s32)g_battle->app->clut_changer->unk00->unk220;
    settings.unk124 = actor;
    float radius = ee_min(actor->radius, 200.0f);

    if (radius <= 25.0f)
    {
        growth_scale = 3.0f;
        size_scale = 0.4f;
        pieces_per_step = 1;
        duration = 30;
        shatter_steps = 4;
    }
    else if (radius <= 50.0f)
    {
        growth_scale = 2.0f;
        size_scale = 0.5f;
        pieces_per_step = 1;
        duration = 40;
        shatter_steps = 6;
    }
    else if (radius <= 100.0f)
    {
        growth_scale = 1.0f;
        size_scale = 0.75f;
        pieces_per_step = 1;
        duration = 60;
        shatter_steps = 8;
    }
    else
    {
        growth_scale = 1.0f;
        size_scale = 1.0f;
        pieces_per_step = 1;
        duration = 60;
        shatter_steps = 10;
    }

    self->unk6c = pieces_per_step;
    self->unk70 = shatter_steps;
    settings.unkcc = growth_scale;
    settings.unk110 = duration;
    settings.unka0 *= size_scale;
    settings.unka8 *= size_scale;
    settings.unkb0 *= size_scale;
    settings.unkf8 *= size_scale;
    self->unk68 = size_scale;
    bool is_started = 0;

    if (self->func_slot48(&settings) != 0)
    {
        self->unk30->unka80->unk3c = 2;
        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, self, 1, 2);

        if (slot >= 0)
        {
            is_started = 1;
            self->unk14 = 2;
            self->unk18 = slot;
        }
    }

    self->unk2c = 2;
    self->unk0f |= 4;
    return is_started;
}

struct Battle3BBDC0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle3BBDC0Object8
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

class Battle3BBDC0Object5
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

    virtual void func_slot90(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);

    u8 unk04[0x37C];
    float unk380;
    float unk384;
};

class Battle3BBDC0Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Follow the poisoned actor and emit bubbles over it, or end after the last one.
 *
 * The bubbles are drawn larger when the camera is far away.
 *
 */
void BattlePoisonEffect::update()
{
    Battle3BBDC0Object5* emitter;
    FieldVec4A center = (actor)->unk60;
    FieldVec4A camera_position;
    float height = (actor)->unk698;
    center.y -= 0.9f * height;
    position = center;
    func_003B3710((Battle3B3710Object4*)this);

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4) && (emitter = (Battle3BBDC0Object5*)this->emitter, emitter != 0))
    {
        if (is_ending == 0)
        {
            float time = emission_time + D_1B6688;
            emission_time = time;
            float interval = emission_interval;

            if (!(time < interval))
            {
                emission_time = time - interval;
                camera_position = ((Battle3BBDC0Object8*)g_display_manager->current_display)->unk20;
                float distance = vector_distance(&center, &camera_position);
                float size_scale = 0.00086956524f * distance;
                size_scale = ee_max(size_scale, 1.0f);
                size_scale = ee_min(size_scale, 3.0f);
                size_scale *= particle_scale;
                emitter->unk380 = size_scale;
                emitter->unk384 = size_scale;
                emitter->func_slot90(1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
        else if (has_emitter_particles((Battle3AD010Object4*)emitter) == 0)
        {
            ((Battle3BBDC0Object3*)&unk290)->func_slot0C();
        }
    }
}

struct Battle3BBF90Object4
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0x40];
    BattleScene* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0xC];
    s8 unke4;
    u8 unke5[0x13F];
    Battle3BBF90Object2* unk224;
    u8 unk228[0x18];
    Battle3BBF90Object5* unk240;
    float unk244;
    u8 unk248[0x4];
    float unk24c;
};

struct Battle3BBF90Object2
{
    u8 unk00[0x3E4];
    Battle3BBF90Object3* unk3e4;
    u8 unk3e8[0xB8];
    s8 unk4a0;
};

struct Battle3BBF90Object3
{
    u8 unk00[0xAF0];
    s8 unkaf0;
};

struct Battle3BBF90Object5
{
    u8 unk00[0x520];
    float unk520;

    float get_unk520() const
    {
    return unk520;
    }

    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }
};

struct Battle3BBF90Object6
{
    u8 unk00[0x8];
};

/**
 * @brief Start the bubbles on a poisoned actor, scaled to the size of the actor.
 * @param self Poison effect.
 * @param actor Poisoned actor.
 * @return One if the effect was started.
 */
s32 start_poison_effect(Battle3BBF90Object4* self, Battle3BBF90Object5* actor)
{
    Battle3BBF90Object6 resources;
    FieldVec4A extent;
    FieldVec4A origin;
    bool is_loaded;
    float interval;
    float size_scale;
    self->unk240 = actor;
    BattleScene* model = self->unk50;
    model->unkb0 = 1;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x3E), 0, 0) == 0)
    {
        is_loaded = 0;
    }
    else
    {
        clear_vector((LibVector4*)&origin);
        origin.w = 1.0f;
        self->unk60 = origin;
        self->unk224 = (Battle3BBF90Object2*)func_00473040(self->unk50, D_3E4B60);
        is_loaded = 1;
    }

    if (is_loaded & 0xFF)
    {
        s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), self, 1, 2);

        if (slot >= 0)
        {
            self->unkd0 = 2;
            self->unkd4 = slot;
            Battle3BBF90Object2* emitter = self->unk224;

            if (emitter != 0)
            {
                emitter->unk4a0 = 2;
                Battle3BBF90Object3* particles = emitter->unk3e4;

                if (particles != 0)
                {
                    particles->unkaf0 = 2;
                }

                extent.x = 0.85f * actor->get_unk520();
                extent.y = 0.1f * actor->get_unk698();
                extent.z = extent.x;
                func_0043AEE0(emitter, &extent, 0.0f);
                float radius = ee_min(actor->get_unk520(), 200.0f);

                if (radius <= 25.0f)
                {
                    interval = 16.0f;
                    size_scale = 0.7f;
                }
                else if (radius <= 50.0f)
                {
                    interval = 12.0f;
                    size_scale = 0.8f;
                }
                else if (radius <= 100.0f)
                {
                    interval = 8.0f;
                    size_scale = 0.9f;
                }
                else
                {
                    interval = 4.0f;
                    size_scale = 1.0f;
                }

                self->unk244 = interval;
                self->unk24c = size_scale;
            }

            goto block_19;
        }

        return 0;
    }

block_19:
    self->unke4 = 2;
    self->unk0f |= 4;
    return 1;
}

struct Battle3BC1D0Object7
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle3BC1D0Object9
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

class Battle3BC1D0Object5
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

    virtual void func_slot90(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);

    u8 unk04[0x3E0];
    Battle3BC1D0Object6* unk3e4;
};

struct Battle3BC1D0Object6
{
    u8 unk00[0xA80];
    Battle3BC1D0Object10* unka80;
};

class Battle3BC1D0Object10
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

    virtual void func_slot4C(s32 value0, float value1);
};

class Battle3BC1D0Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Follow the paralyzed actor and emit sparks on it, or end after the last one.
 *
 * The sparks are drawn larger when the camera is far away.
 *
 */
void BattleParalysisEffect::update()
{
    FieldVec4A actor_position;
    FieldVec4A camera_position;
    Battle3BC1D0Object5* emitter;
    float new_sparks;
    float spark_count;
    s32 whole_count;
    float camera_distance;
    float size_scale;
    Battle3BC1D0Object6* particles;
    actor_position = (actor)->unk60;
    position = actor_position;
    func_003B3710((Battle3B3710Object4*)this);

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4) && (emitter = (Battle3BC1D0Object5*)this->emitter, emitter != 0))
    {
        if (is_ending == 0)
        {
            new_sparks = emission_rate * D_1B6688;
            spark_count = emission_count + new_sparks;
            whole_count = spark_count;
            emission_count = spark_count;

            if (whole_count > 0)
            {
                emission_count = spark_count - whole_count;
                camera_position = ((Battle3BC1D0Object9*)g_display_manager->current_display)->unk20;
                camera_distance = vector_distance(&actor_position, &camera_position);
                size_scale = 0.00086956524f * camera_distance;
                size_scale = ee_max(size_scale, 0.75f);
                camera_distance = size_scale;
                camera_distance = ee_min(camera_distance, 2.5f);
                particles = emitter->unk3e4;

                if (particles != 0)
                {
                    particles->unka80->func_slot4C((s32)&actor_position, 16.0f * camera_distance);
                }

                emitter->func_slot90(whole_count, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
        }
        else if (has_emitter_particles((Battle3AD010Object4*)emitter) == 0)
        {
            ((Battle3BC1D0Object3*)&unk290)->func_slot0C();
        }
    }
}

struct Battle3BC3C0Object4
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0x40];
    Battle3BC3C0Object7* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0xC];
    s8 unke4;
    u8 unke5[0x13F];
    Battle3BC3C0Object2* unk224;
    u8 unk228[0x18];
    Battle3BC3C0Object5* unk240;
    float unk244;
    s32 unk248;
};

struct Battle3BC3C0Object7
{
    u8 unk00[0xB0];
    s8 unkb0;
};

struct Battle3BC3C0Object2
{
    u8 unk00[0x3E4];
    Battle3BC3C0Object3* unk3e4;
    u8 unk3e8[0xB8];
    s8 unk4a0;
};

struct Battle3BC3C0Object3
{
    u8 unk00[0xAF0];
    s8 unkaf0;
};

struct Battle3BC3C0Object5
{
    u8 unk00[0x520];
    float unk520;
    u8 unk524[0x174];
    float unk698;
};

struct Battle3BC3C0Object6
{
    u8 unk00[0x8];
};

/**
 * @brief Start the sparks on a paralyzed actor, scaled to the size of the actor.
 * @param effect Paralysis effect.
 * @param actor Paralyzed actor.
 * @return One if the effect was started.
 */
s32 start_paralysis_effect(void* effect, void* actor)
{
    Battle3BC3C0Object6 resources;
    FieldVec4A extent;
    FieldVec4A origin;
    bool is_loaded;
    float emission_rate;
    Battle3BC3C0Object4* self = (Battle3BC3C0Object4*)effect;
    Battle3BC3C0Object5* target_actor = (Battle3BC3C0Object5*)actor;
    self->unk240 = target_actor;
    Battle3BC3C0Object7* model = self->unk50;
    model->unkb0 = 1;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)(g_battle->status->common_file));

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x2F), 0, 0) == 0)
    {
        is_loaded = 0;
    }
    else
    {
        clear_vector((LibVector4*)&origin);
        origin.w = 1.0f;
        self->unk60 = origin;
        self->unk224 = (Battle3BC3C0Object2*)func_00473040(self->unk50, D_3E4B60);
        is_loaded = 1;
    }

    if (is_loaded & 0xFF)
    {
        s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), self, 1, 2);

        if (slot >= 0)
        {
            self->unkd0 = 2;
            self->unkd4 = slot;
            Battle3BC3C0Object2* emitter = self->unk224;

            if (emitter != 0)
            {
                emitter->unk4a0 = 2;
                Battle3BC3C0Object3* particles = emitter->unk3e4;

                if (particles != 0)
                {
                    particles->unkaf0 = 2;
                }

                float actor_radius = target_actor->unk520;
                extent.x = 1.25f * actor_radius;
                extent.y = target_actor->unk698;
                extent.z = extent.x;
                func_0043AEC0(emitter, &extent, 0.0f);
                float radius = ee_min(target_actor->unk520, 200.0f);

                if (radius <= 25.0f)
                {
                    emission_rate = 0.35f;
                }
                else if (radius <= 50.0f)
                {
                    emission_rate = 0.75f;
                }
                else if (radius <= 100.0f)
                {
                    emission_rate = 1.2f;
                }
                else
                {
                    emission_rate = 2.5f;
                }

                self->unk244 = emission_rate;
                self->unk248 = 0;
            }

            goto block_19;
        }

        return 0;
    }

block_19:
    self->unke4 = 2;
    self->unk0f |= 4;
    return 1;
}

struct Battle3BC5C0Object4
{
    u8 unk00[0x2C];
    Battle3BC5C0Object* unk2c;
    s8 unk30;
};

struct Battle3BC5C0Object
{
    Battle3BC5C0Object2* unk00;
};

struct Battle3BC5C0Object2
{
    u8 unk00[0xA80];
    Battle3BC5C0Object3* unka80;
    u8 unka84[0x88];
    s32 unkb0c;
};

struct Battle3BC5C0Object5
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
};

struct Battle3BC5C0Object3
{
    u8 unk00[0x80];
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
};

/**
 * @brief Let the stars of a stun fly apart and fade.
 * @param self Stun effect.
 */
void end_stun_effect(Battle3BC5C0Object4* self)
{
    Battle3BC5C0Object5 speed;
    FieldVec4A center;
    FieldVec4A bend;
    self->unk30 = 1;
    Battle3BC5C0Object* emitter = self->unk2c;

    if (emitter != 0)
    {
        Battle3BC5C0Object2* spark_model = emitter->unk00;
        speed.unk00 = 100.0f;
        speed.unk08 = 100.0f;
        speed.unk04 = 250.0f;
        clear_vector((LibVector4*)&center);
        set_spark_velocity((Battle39C3A0Object*)spark_model, (FieldVec4A*)&speed, &center, 1);
        clear_vector((LibVector4*)&bend);
        bend.y = -1.5f;

        if (spark_model->unkb0c != 0)
        {
            bend_tiled_sparks((Battle3CD880Object*)spark_model->unka80, &bend);
        }
        else
        {
            bend_sparks((Battle3CF6A0Object*)spark_model->unka80, &bend);
        }

        Battle3BC5C0Object3* sparks = spark_model->unka80;
        sparks->unk80 = -150.0f;
        sparks->unk84 = -125.0f;
        sparks->unk88 = -1.0f;
        sparks->unk8c = 490.0f;
    }
}

class Battle3BC680Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    u8 unk04[0x24];
    Battle3BC680Object3* unk28;
    Battle3BC680Object* unk2c;
    u8 unk30;
};

struct Battle3BC680Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle3BC680ObjectBase
{
    Battle3BC680Object4* unk00;
    u8 unk04[0x8];
};

class Battle3BC680Object : public Battle3BC680ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();
};

class Battle3BC680Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* object0);
};

/**
 * @brief Keep the stars over the head of the stunned actor, and release the effect after they are gone.
 * @param self Stun effect.
 */
void update_stun_effect(Battle3BC680Object2* self)
{
    if (self->unk30 == 0)
    {
        if (self->unk2c != 0)
        {
            FieldVec4A head_position = self->unk28->unk60;
            head_position.y -= 25.0f + self->unk28->unk698;
            self->unk2c->unk00->func_slot20(&head_position);
        }
    }
    else
    {
        Battle3BC680Object* emitter = self->unk2c;

        if (emitter != 0)
        {
            if (emitter->func_slot18() == 0)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:
            self->func_slot20();
        }
    }
}

struct Battle3BC740Params
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x4];
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[0x4];
    float unk50;
    float unk54;
    float unk58;
    u8 unk5c[0x4];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x4];
    float unk70;
    float unk74;
    float unk78;
    float unk7c;
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    u8 unk98[0x4];
    float unk9c;
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    float unkac;
    u8 unkb0[0x4];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    float unkc4;
    float unkc8;
    u8 unkcc[0x4];
    s32 unkd0;
    float unkd4;
    float unkd8;
    s32 unkdc;
    s32 unke0;
    float unke4;
    u8 unke8[0x8];
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    float unk10c;
    float unk110;
    float unk114;
    s32 unk118;
    u8 unk11c;
    u8 unk11d;
    u8 unk11e;
    u8 unk11f;
    u8 unk120;
    u8 unk121;
    u8 unk122;
    u8 unk123;
    u8 unk124;
    u8 unk125;
    u8 unk126;
    u8 unk127;
    u8 unk128[0x8];
};

class Battle3BC740Effect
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
};

class Battle3BC740Emitter
{
public:
    Battle3BC740Effect* unk00;
    s32 unk04;
    s8 unk08;

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(Battle3BC740Params* params);

    virtual void func_slot10(Battle3BC740Params* params);
};

struct Battle3BC740Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;
};

struct Battle3BC740Object3
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0xC];
    Battle3BC740Object4* unk28;
    Battle3BC740Emitter* unk2c;
};

/**
 * @brief Start the stars that circle over the head of a stunned actor.
 *
 * The number and the size of the stars depend on the size of the actor.
 *
 * @param self Stun effect, which already knows its actor.
 * @return One if the effect was added.
 */
s32 start_stun_effect(Battle3BC740Object3* self)
{
    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, self, 1, 2);

    if (slot < 0)
    {
        return 0;
    }

    self->unk14 = 2;
    self->unk18 = slot;
    Battle3BC740Emitter* emitter = (Battle3BC740Emitter*)new (0) BattleSparkEmitter;

    if (emitter != 0)
    {
        Battle3BC740Params params;
        float radius;
        float limit;
        float height;
        float y;
        emitter->func_slot10(&params);
        params.unk00 = self->unk28->unk60;
        y = params.unk00.y;
        height = self->unk28->unk698;
        params.unk00.y = y - (25.0f + height);
        params.unk20.z = 24.0f;
        params.unk88 = 0x80;
        radius = self->unk28->unk520;
        limit = 200.0f;
        radius = ee_min(radius, limit);
        float scale;
        s32 count;

        if (radius <= 25.0f)
        {
            count = 2;
            scale = 1.0f;
        }
        else if (radius <= 50.0f)
        {
            count = 3;
            scale = 1.0f;
        }
        else if (radius <= 100.0f)
        {
            count = 4;
            scale = 1.25f;
        }
        else
        {
            count = 5;
            scale = 1.5f;
        }

        params.unk8c = count;
        params.unk94 = 3;
        params.unk9c = 0.5f * radius;
        BattleState* battle = g_battle;
        params.unk80 = (int)battle->app->clut_changer->unk00->unk220;
        params.unka0 = 0x28;
        float size = 5.714286f * radius;
        params.unk30 = size;
        params.unk34 = size;
        params.unk38 = size;
        params.unk54 = 3.1415927f;
        params.unkbc = scale;
        params.unkc0 = scale;
        params.unkd8 = 0.75f * radius;
        params.unkd0 = 3;
        params.unkd4 = 1.0f;
        params.unkdc = count;
        params.unke0 = 1;
        params.unkf0 = 128.0f;
        params.unkf4 = 128.0f;
        params.unkf8 = 64.0f;
        params.unkfc = 96.0f;
        params.unk100 = 128.0f;
        params.unk104 = 128.0f;
        params.unk108 = 64.0f;
        params.unk10c = 0;
        params.unk110 = 2.2f;
        params.unk114 = 1.4f;
        params.unk118 = 20;
        params.unk11d = 1;
        params.unk11e = 2;
        params.unk120 = 1;
        params.unk124 = 1;
        params.unk125 = 1;
        params.unk127 = 2;

        if (emitter->func_slot0C(&params) != 0)
        {
            emitter->unk00->func_slotFC();
        }
        else
        {
            if (emitter != 0)
            {
                emitter->func_slot08(1);
            }

            emitter = 0;
            func_00121FE0(0);
        }
    }

    self->unk2c = emitter;
    return 1;
}

struct Battle3BCA60Object2
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3BCA60Object3* unk1c;
    s32 unk20;
    u8 unk24[0x8];
    Battle3BCA60Object* unk2c;
};

struct Battle3BCA60ObjectBase
{
    u8 unk00[0xC];
};

class Battle3BCA60Object : public Battle3BCA60ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle3BCA60Object3
{
    s32 unk00[1];
};

/**
 * @brief Free the stars and the sounds of a stun effect.
 * @param self Stun effect.
 * @param delete_flag Positive to free the memory too.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BCA60(Battle3BCA60Object2* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16FAD0;
        Battle3BCA60Object* emitter = self->unk2c;

        if (emitter != 0)
        {
            emitter->func_slot08(1);
        }

        self->unk2c = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 sound = self->unk1c->unk00[i];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[i] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
            }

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

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3BCBE0Object
{
    s32 unk00;
    Battle3BCBE0Object* unk04;
    Battle3BCBE0Object* unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    u8 unk2c[0x4];
    s32 unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    s32 unk40;
};

struct Battle3BCBE0Object3
{
    FieldVec4A unk00;
};

struct Battle3BCBE0Object2
{
    u8 unk00[0x240];
    Battle3BCBE0Object* unk240;
};

struct Battle3BCBE0ObjectInit : Battle3BCBE0Object
{
    Battle3BCBE0ObjectInit()
    {
    }

    ~Battle3BCBE0ObjectInit();
};

struct Battle3BCBE0ObjectMade : Battle3BCBE0ObjectInit
{
    Battle3BCBE0ObjectMade()
    {
    unk00 = (s32)D_15BE40;
    unk00 = (s32)D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_16CD18;
    }
};

/**
 * @brief Queue a burst of dust around a position.
 * @param self Object that keeps the list.
 * @param position Center of the burst.
 * @param size Zero for a large burst, one for a medium one, two for a small one.
 * @param radius Radius of the burst.
 * TODO: My guess is that this is dust, because many callers pass the position and the radius of a character.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_003BCBE0(Battle3BCBE0Object2* self, Battle3BCBE0Object3* position, u8 size, float radius)
{
    Battle3BCBE0Object* request = new (0) Battle3BCBE0ObjectMade;

    if (request != 0)
    {
        float scale = 0.028571429f * radius;
        request->unk10 = position->unk00;
        request->unk10.y -= 10.0f;
        request->unk40 = 0;

        switch (size)
        {
        case 0:
            request->unk20 = 62.0f * scale;
            float height = 5.0f * scale;
            request->unk24 = height;
            request->unk28 = request->unk20;
            float scale3 = height;
            scale3 = ee_max(scale3, 3.0f);
            float scale4 = scale3;
            scale4 = ee_min(scale4, 20.0f);
            request->unk30 = scale4;
            float scale5 = 2.5f * scale;
            scale5 = ee_min(scale5, 6.0f);
            request->unk34 = scale5;
            request->unk3c = 5;
            request->unk38 = 150.0f;
            break;
        case 1:
            request->unk20 = radius;
            request->unk24 = 2.0f;
            request->unk28 = radius;
            float scale6 = 4.0f * scale;
            scale6 = ee_max(scale6, 2.0f);
            float scale7 = scale6;
            scale7 = ee_min(scale7, 15.0f);
            request->unk30 = scale7;
            float scale8 = 1.2f * scale;
            scale8 = ee_min(scale8, 4.0f);
            request->unk34 = scale8;
            request->unk3c = 2;
            request->unk38 = 100.0f;
            break;
        default:
            request->unk20 = radius;
            request->unk24 = 2.0f;
            request->unk28 = radius;
            float scale9 = 3.0f * scale;
            scale9 = ee_max(scale9, 1.0f);
            float scale10 = scale9;
            scale10 = ee_min(scale10, 10.0f);
            request->unk30 = scale10;
            float scale11 = 0.65f * scale;
            scale11 = ee_min(scale11, 3.0f);
            request->unk34 = scale11;
            request->unk3c = 2;
            request->unk38 = 80.0f;
            break;
        }

        Battle3BCBE0Object* first = self->unk240;

        if (first != 0)
        {
            first->unk04 = request;
        }

        request->unk08 = self->unk240;
        self->unk240 = request;
    }
}

class Battle3BCE80Object5
{
public:
    virtual void func_slot08(s32 value0);

    Battle3BCE80Object2* unk04;
    Battle3BCE80Object5* unk08;
    u8 unk0c[0x4];
    u8 unk10[16];
    u8 unk20[16];
    s32 unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    s32 unk40;
};

class Battle3BCE80Object4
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

    virtual void func_slot90(s32 value0, void* value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9,
                         s32 value10);

    u8 unk04[0x22C];
    float unk230;
    u8 unk234[0x16C];
    float unk3a0;
    float unk3a4;
};

struct Battle3BCE80Object2
{
    u8 unk00[0x8];
    Battle3BCE80Object5* unk08;
};

/** @brief Emit the dust of every waiting burst and drop the bursts that are done. */
void BattleGroundDust::update()
{
    BattleGroundDust* self = (BattleGroundDust*)this;
    Battle3BCE80Object4* emitter;
    bool has_deleted;
    Battle3BCE80Object5* burst;
    Battle3BCE80Object5* next_burst;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        emitter = (Battle3BCE80Object4*)self->emitter;

        if (emitter != 0)
        {
            burst = self->bursts;
            has_deleted = 0;

            if (burst != 0)
            {
                do
                {
                    func_0043AEE0(emitter, burst->unk20, 0.0f);
                    float size = burst->unk34;
                    emitter->unk3a0 = size;
                    emitter->unk3a4 = size;
                    emitter->unk230 = burst->unk38;
                    emitter->func_slot90(burst->unk30, burst->unk10, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                    next_burst = burst->unk08;
                    burst->unk40++;

                    if (burst->unk40 >= burst->unk3c)
                    {
                        Battle3BCE80Object2* previous_burst = burst->unk04;

                        if (previous_burst != 0)
                        {
                            previous_burst->unk08 = next_burst;
                        }
                        else
                        {
                            self->bursts = next_burst;
                        }

                        if (next_burst != 0)
                        {
                            next_burst->unk04 = previous_burst;
                        }

                        if (burst != 0)
                        {
                            burst->func_slot08(1);
                        }

                        has_deleted = 1;
                    }

                    burst = next_burst;
                } while (next_burst != 0);
            }

            if (has_deleted)
            {
                func_00121FE0(0);
            }
        }
    }
}

struct Battle3BD000Object
{
    s32 unk00;
};

/**
 * @brief Destroy a dust burst.
 * @param self Burst.
 * @param delete_flag Positive to free the memory too.
 * @return The burst.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD000(Battle3BD000Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CD18;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE50;

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE40;
            }
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3BD070Object2
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0x40];
    LibScene* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x14C];
    Battle3BD070Object* unk224;
};

struct Battle3BD070Object
{
    u8 unk00[0x270];
    FieldVec4A unk270;
};

struct Battle3BD070Object3
{
    FieldVec4A unk00;
};

struct Battle3BD070Object4
{
    u8 unk00[0x8];
};

/**
 * @brief Load the dust that is raised from the ground and set its color.
 * @param self Ground dust.
 * @param color Color of the dust.
 * @return Always one.
 */
s32 start_ground_dust(Battle3BD070Object2* self, Battle3BD070Object3* color)
{
    Battle3BD070Object4 resources;
    bool is_loaded;
    set_indexed_data((CachedDescriptorF2520*)&resources, (BattleIndexedDataBlock*)g_battle->status->common_file);

    if (load_model_effect((Battle3B3C00Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&resources, 0x2E), 0, 0) == 0)
    {
        is_loaded = 0;
    }
    else
    {
        FieldVec4A origin;
        clear_vector((LibVector4*)&origin);
        origin.w = 1.0f;
        self->unk60 = origin;
        self->unk224 = (Battle3BD070Object*)(self->unk50)->func_00473040((char*)D_3E4B60);
        is_loaded = 1;
    }

    if (is_loaded)
    {
        s32 slot = battle_add_effect_entry(g_battle->app->effects, self, 1, 2);

        if (slot >= 0)
        {
            self->unkd0 = 2;
            self->unkd4 = slot;
            Battle3BD070Object* emitter = self->unk224;

            if (emitter != 0)
            {
                emitter->unk270 = color->unk00;
            }
        }
    }

    self->unk0f |= 4;
    return 1;
}

/** @brief Free the bursts that are still waiting. */
BattleGroundDust::~BattleGroundDust()
{
    Battle3BCE80Object5* burst;
    s32 count;
    Battle3BCE80Object5* next_burst;

    burst = bursts;
    count = 0;

    if (burst != 0)
    {
        do
        {
            next_burst = burst->unk08;

            if (burst != 0)
            {
                burst->func_slot08(1);
            }

            burst = next_burst;
            count++;
        } while (next_burst != 0);
    }

    if (count > 0)
    {
        FlushCache(0);
    }
}
