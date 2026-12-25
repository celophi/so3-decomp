#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/general_laser_object.h"
#include "overlays/3454-00/effects/root_particle_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

class BattleEnemyActor;

class Battle27B490Object4;
struct Battle27B490Object5;
class Battle27B870Object4;
struct Battle27B870Object5;
struct Battle27BD10Object7;
struct Battle27BF90Object10;
struct Battle27C2A0Object8;
struct Battle39DE90Object;
struct Battle3B4160Object;
struct Battle3B4160Object2;
struct Battle3C7DA0Object;
struct Battle3C8390Object2;
struct Battle3C9A30Object;
struct IndexedRecordTableOwnertext_003C1A40;

float func_004CCBE0(void* object0, void* object1);

class Battle27B1F0Object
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x18];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    BattleEnemyActor* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x42];
    s8 unk1e2;
    u8 unk1e3[0x75];
    float unk258;
    float unk25c;
    float unk260;
    float unk264;
    float unk268;
    u8 unk26c[0x4];
    s32 unk270;
    u8 unk274[0x2];
    s8 unk276;
};

class Battle27B1F0Object2
{
public:
    u8 unk00[0x18];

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
};

struct Battle27B1F0Object3
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct Battle27B1F0Object4
{
    FieldVec4A unk00;
};

struct Battle27B1F0Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle27B1F0Object* unk0c;
};

/**
 * @brief Shoot a projectile from an enemy.
 * @param self Enemy that shoots.
 * @param record Effect record of the projectile.
 * @param settings Settings of the projectile.
 * @param position Place to start from.
 * @param rotation Direction to fly in.
 * @param hit_kind Kind of the hit.
 * @param handle Receives the effect slot and the projectile, or null.
 * @return Projectile, or 0 if it could not be created.
 */
s32 shoot_enemy_projectile(BattleEnemyActor* self, s32 record, Battle27B1F0Object3* settings, void* position, Battle27B1F0Object4* rotation, u8 hit_kind,
                           Battle27B1F0Object5* handle)
{
    s32 result2;
    FieldVec4A vector;
    FieldVec4A vector2;
    float scale;
    Battle27B1F0Object* target2 = (Battle27B1F0Object*)operator new(640, 0);

    if (target2 != 0)
    {
        target2 = (Battle27B1F0Object*)func_003C7DA0((Battle3C7DA0Object*)target2);
    }

    Battle27B1F0Object* target = target2;
    s32 result = -1;
    result2 = -1;

    if (target != 0)
    {
        target->unk174 = (s32)self->target;
        target->unk178 = self;
        ((Battle27B1F0Object2*)&target->unkd0)->func_slot2C();
        s32 value561 = self->action;
        target->unk198 = 1;
        target->unk19c = value561;
        set_hit_flash((Battle3B4160Object*)&target->unkd0, hit_kind, 0);
        target->unk258 = settings->unk00;
        s32 named26 = settings->unk04;
        target->unk270 = named26;
        float value8 = settings->unk08;
        target->unk276 = 1;
        target->unk264 = value8;

        if (value8 != 0.0f)
        {
            scale = 1.0f / value8;
        }
        else
        {
            scale = 1.0f;
        }

        target->unk268 = scale;
        float valuec = settings->unk0c;
        target->unk25c = valuec;
        target->unk260 = 0.2f * valuec;
        func_004CCBE0(rotation, &vector);
        target->unkf0 = vector;
        target->unk1e2 = 0;
        target->unk90 = rotation->unk00;
        vu0_move_along_xyz(&vector2, position, &vector, 80.0f);
        s32 one = 1;
        s32 state2 = one & 0xFF;
        target->unk60 = vector2;

        if (target->func_slot50(battle_get_indexed_entry((BattleIndexedData*)((void*)((s32)self + 0xCC0)), record), 0, 0) & 0xFF)
        {
            void* valueb4 = g_battle->app->effects;
            result = battle_add_effect((Battle243E90Object3*)valueb4, target, 1, 2);

            if (result >= 0)
            {
                target->unkd0 = 2;
                target->unkd4 = result;
                result2 = battle_get_effect_serial((Battle243E00Object2*)valueb4, 2, result);
                state2 = 0;
            }
        }

        if (state2 != 0)
        {
            target->func_slot10();
            target = 0;
            FlushCache(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = result;
        handle->unk04 = result2;
        handle->unk08 = 2;
        handle->unk0c = target;
    }

    return (s32)target;
}

class Battle27B490Object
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

    virtual s32 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle27B490Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0xBE];
    s8 unk459;
    u8 unk45a[0x6];
    FieldVec4A unk460;
    u8 unk470[0x58];
    Battle27B490Object4* unk4c8;
    s32 unk4cc;
    float unk4d0;
    u8 unk4d4[0x21];
    s8 unk4f5;
    u8 unk4f6[0x2];
    s8 unk4f8;
    u8 unk4f9[0x7];
    s32 unk500;
};

struct Battle27B490Object5
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x626];
    s32 unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[1];
};

class Battle27B490Object2
{
public:
    u8 unk00[0x18];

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
};

struct Battle27B490Object7
{
    FieldVec4A unk00;
};

struct Battle27B490Object8
{
    FieldVec4A unk00;
};

class Battle27B490Object4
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

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C(s32 value0, s32 value1);

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x105];
    s8 unk1dd;
    u8 unk1de[0x4E];
    s32 unk22c;
};

struct Battle27B490Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
};

struct Battle27B490Object9
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle27B490Object* unk0c;
};

void* func_00100AC0(s32 value0, s32 value1);

/**
 * @brief Create an effect from a record and register it with the scene.
 * @param records Record table.
 * @param index Record index.
 * @return New effect, or zero.
 */
static inline Battle27B490Object4* create_registered_effect(void* records, s32 index)
{
    Battle27B490Object4* effect = (Battle27B490Object4*)func_00100AC0(0x240, 0);

    if (effect != 0)
    {
        effect = (Battle27B490Object4*)(s32)func_0039DE90((Battle39DE90Object*)effect);
    }

    if (effect != 0)
    {
        bool failed = true;

        if (effect->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, index), 0, 0) & 0xFF)
        {
            s32 handle = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), effect, 1, 2);

            if (handle >= 0)
            {
                failed = false;
                effect->unkd0 = 2;
                effect->unkd4 = handle;
            }
        }

        if (failed)
        {
            effect->func_slot10();
            effect = 0;
            func_00121FE0(0);
        }
    }

    return effect;
}

/**
 * @brief Shoot a projectile with a model at the target of an enemy.
 * @param self Enemy that shoots.
 * @param files Indices of the model, motion, data and effect in the records of the enemy.
 * @param hit_value Value stored in the hit data of the projectile.
 * @param position Place it starts from.
 * @param rotation Rotation, or null.
 * @param velocity Velocity.
 * @param handle Receives the slot, serial number, list and address of the projectile, or null.
 * @return Projectile, or null if it could not be created.
 * TODO: My guess is that hit_value is the time the projectile lives.
 */
s32 battle_enemy_create_flight(Battle27B490Object5* self, Battle27B490Object6* files, float hit_value, Battle27B490Object7* position,
                               Battle27B490Object8* rotation, const FieldVec4A* velocity, Battle27B490Object9* handle)
{
    s32 data;
    Battle27B490Object* flight = (Battle27B490Object*)new (0) BattleGeneralFlight;
    s32 slot = -1;
    s32 serial = -1;

    if (flight != 0)
    {
        flight->unk334 = self->unkb88;
        flight->unk338 = self;
        ((Battle27B490Object2*)&flight->unk290)->func_slot2C();
        s32 action = self->unk561;
        flight->unk358 = 1;
        flight->unk35c = action;
        flight->unk4f5 = 1;
        flight->unk39a = 1;
        set_flight_homing((Battle3C9A30Object*)&flight->unk460, 0, 0, 0.0f);
        flight->unk60 = position->unk00;

        if (rotation != 0)
        {
            flight->unk90 = rotation->unk00;
        }

        flight->unk460 = *velocity;
        flight->unk298 = 1;
        flight->unk29c = hit_value;
        set_hit_flash((Battle3B4160Object*)&flight->unk290, 2, 0);
        s32 data_index = files->unk08;
        void* records = self->unkcc0;

        if (data_index >= 0)
        {
            s32 data_start = battle_get_indexed_entry((BattleIndexedData*)records, data_index);
            data = battle_copy_aligned(data_start, battle_get_indexed_entry((BattleIndexedData*)records, files->unk08 + 1) - data_start);
        }
        else
        {
            flight->unk4f8 = 0;
            data = 0;
        }

        flight->unk459 = 1;
        bool has_failed = 1;

        if (flight->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00),
                                battle_get_indexed_entry((BattleIndexedData*)records, files->unk04), data, 1) != 0)
        {
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, flight, 1, 2);

            if (slot >= 0)
            {
                flight->unk290 = 2;
                flight->unk294 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                s32 effect_index = files->unk0c;
                has_failed = 0;

                if (effect_index >= 0)
                {
                    void* effect_records = self->unkcc0;
                    Battle27B490Object4* effect = create_registered_effect(effect_records, effect_index);

                    if (effect != 0)
                    {
                        s32 effect_node = files->unk10;
                        flight->unk4c8 = effect;
                        flight->unk4cc = effect_node;
                        flight->unk4d0 = 1.0f;
                        effect->unk22c++;
                        effect->func_slot5C((s32)position, files->unk10);
                        effect->unk1dd = 1;
                    }
                }
            }
        }

        if (has_failed)
        {
            flight->func_slot10();
            flight = 0;
            func_00121FE0(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = slot;
        handle->unk04 = serial;
        handle->unk08 = 2;
        handle->unk0c = flight;
    }

    return (s32)flight;
}

class Battle27B870Object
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x88];
    s32 unk174;
    Battle27B870Object5* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x3A];
    s8 unk1da;
    u8 unk1db[0x45];
    FieldVec4A unk220;
    u8 unk230[0x58];
    Battle27B870Object4* unk288;
    Battle27B870Object4* unk28c;
    float unk290;
    u8 unk294[0x21];
    s8 unk2b5;
    u8 unk2b6[0x2];
    s8 unk2b8;
    u8 unk2b9[0x7];
    s32 unk2c0;
};

struct Battle27B870Object5
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x626];
    s32 unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[1];
};

class Battle27B870Object2
{
public:
    u8 unk00[0x18];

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
};

struct Battle27B870Object7
{
    FieldVec4A unk00;
};

struct Battle27B870Object8
{
    FieldVec4A unk00;
};

struct Battle27B870Object9
{
    FieldVec4A unk00;
};

struct Battle27B870Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle27B870Object4* unk0c;
};

class Battle27B870Object4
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

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C(s32 value0, s32 value1);

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x105];
    s8 unk1dd;
    u8 unk1de[0x4E];
    s32 unk22c;
};

struct Battle27B870Object10
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle27B870Object* unk0c;
};

void* func_00100AC0(s32 value0, s32 value1);

/**
 * @brief Create an effect from a record and register it with the scene.
 * @param records Record table.
 * @param index Record index.
 * @return New effect, or zero.
 */
static inline Battle27B870Object4* create_effect(void* records, s32 index)
{
    Battle27B870Object4* effect = (Battle27B870Object4*)func_00100AC0(0x240, 0);

    if (effect != 0)
    {
        effect = (Battle27B870Object4*)func_0039DE90((Battle39DE90Object*)effect);
    }

    if (effect != 0)
    {
        bool failed = true;

        if (effect->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, index), 0, 0) & 0xFF)
        {
            s32 handle = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), effect, 1, 2);

            if (handle >= 0)
            {
                failed = false;
                effect->unkd0 = 2;
                effect->unkd4 = handle;
            }
        }

        if (failed)
        {
            effect->func_slot10();
            effect = 0;
            func_00121FE0(0);
        }
    }

    return effect;
}

/**
 * @brief Shoot a projectile made of a model effect at the target of an enemy.
 *
 * The effect index can carry a flag, and then the effect already exists and is only attached.
 *
 * @param self Enemy that shoots.
 * @param files Indices of the model, data and effect in the records of the enemy.
 * @param hit_value Value stored in the hit data of the projectile.
 * @param position Place it starts from.
 * @param rotation Rotation, or null.
 * @param velocity Velocity.
 * @param handle Receives the slot, serial number, list and address of the projectile, or null.
 * @return Projectile, or null if it could not be created.
 * TODO: My guess is that hit_value is the time the projectile lives.
 */
s32 battle_enemy_create_flight_model(Battle27B870Object5* self, Battle27B870Object6* files, float hit_value, Battle27B870Object7* position,
                                     Battle27B870Object8* rotation, Battle27B870Object9* velocity, Battle27B870Object10* handle)
{
    s32 data;
    Battle27B870Object* flight = (Battle27B870Object*)new (0) BattleGeneralFlightModel;
    s32 slot = -1;
    s32 serial = -1;

    if (flight != 0)
    {
        flight->unk174 = self->unkb88;
        flight->unk178 = self;
        ((Battle27B870Object2*)&flight->unkd0)->func_slot2C();
        s32 action = self->unk561;
        flight->unk198 = 1;
        flight->unk19c = action;
        flight->unk2b5 = 1;
        flight->unk1da = 1;
        set_flight_homing((Battle3C9A30Object*)&flight->unk220, 0, 0, 0.0f);
        flight->unk60 = position->unk00;

        if (rotation != 0)
        {
            flight->unk90 = rotation->unk00;
        }

        flight->unk220 = velocity->unk00;
        flight->unkd8 = 1;
        flight->unkdc = hit_value;
        set_hit_flash((Battle3B4160Object*)&flight->unkd0, (s8)2, (Battle3B4160Object2*)0);
        s32 data_index = files->unk04;
        void* records = self->unkcc0;

        if (data_index >= 0)
        {
            s32 data_start = battle_get_indexed_entry((BattleIndexedData*)records, data_index);
            data = battle_copy_aligned(data_start, battle_get_indexed_entry((BattleIndexedData*)records, (files->unk04 + 1)) - data_start);
        }
        else
        {
            flight->unk2b8 = 0;
            data = 0;
        }

        bool has_failed = 1;

        if (flight->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00), data, 1) != 0)
        {
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, flight, 1, 2);

            if (slot >= 0)
            {
                flight->unkd0 = 2;
                flight->unkd4 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, slot);
                s32 effect_index = files->unk08;
                has_failed = 0;

                if (effect_index >= 0)
                {
                    Battle27B870Object4* effect_source = files->unk0c;

                    if (effect_index & 0x40000000)
                    {
                        flight->unk288 = effect_source;
                        flight->unk28c = (Battle27B870Object4*)(effect_index & 0xFFFF);
                        flight->unk290 = 1.0f;
                        effect_source->unk22c++;
                    }
                    else
                    {
                        void* effect_records = self->unkcc0;
                        Battle27B870Object4* created_effect = create_effect(effect_records, effect_index & 0xFFFF);

                        if (created_effect != 0)
                        {
                            flight->unk288 = created_effect;
                            flight->unk28c = effect_source;
                            flight->unk290 = 1.0f;
                            created_effect->unk22c++;

                            if (!(effect_index & 0x20000000))
                            {
                                created_effect->func_slot5C((s32)position, (s32)effect_source);
                                created_effect->unk1dd = 1;
                            }
                        }
                    }
                }
            }
        }

        if (has_failed)
        {
            flight->func_slot10();
            flight = 0;
            func_00121FE0(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = slot;
        handle->unk04 = serial;
        handle->unk08 = 2;
        handle->unk0c = flight;
    }

    return (s32)flight;
}

class Battle27BD10Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x4C];
    Battle27BD10Object7* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x94];
    s32 unk334;
    BattleEnemyActor* unk338;
    u8 unk33c[0x5D];
    s8 unk399;
    u8 unk39a[0x5];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0xB6];
    s8 unk458;
};

class Battle27BD10Object2
{
public:
    u8 unk00[0x18];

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
};

struct Battle27BD10Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle27BD10Object7
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle27BD10Object4
{
    FieldVec4A unk00;
};

struct Battle27BD10Object5
{
    FieldVec4A unk00;
};

struct Battle27BD10Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle27BD10Object* unk0c;
};

/**
 * @brief Create a model effect for an enemy and place it.
 * @param self Enemy that owns the effect.
 * @param records Records of the effect.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the effect slot and the effect, or null.
 * @param duration Time it lasts; zero and less pick other modes.
 * @return Effect, or null if it could not be created.
 */
void* create_enemy_model_effect(BattleEnemyActor* self, Battle27BD10Object3* records, Battle27BD10Object4* position, Battle27BD10Object5* rotation, s32 parent,
                                Battle27BD10Object6* handle, float duration)
{
    s32 result;
    bool state;
    Battle27BD10Object* target;
    s32 result2;
    s32 state2;
    bool state3;
    s32 value4;
    void* state4;
    s32 result3;
    void* valueb4;
    target = (Battle27BD10Object*)operator new(0x460, 0);

    if (target != 0)
    {
        target = (Battle27BD10Object*)func_003B3430(target);
    }

    result2 = -1;
    result = -1;
    state2 = -1;

    if (target != 0)
    {
        state = 1;
        target->unk334 = (s32)self->target;
        target->unk338 = self;
        ((Battle27BD10Object2*)&target->unk290)->func_slot2C();
        target->unk399 = records->unk08;

        if (parent == 0)
        {
            state2 = 2;
        }
        else
        {
            state2 = 4;
            target->unk50->unk7c = parent;
        }

        if (duration < 0.0f)
        {
            state3 = 1;
        }
        else if (duration == 0.0f)
        {
            state3 = 0;
            target->unk298 = 3;
            target->unk29c = 0.0f;
        }
        else
        {
            target->unk298 = 1;
            state3 = 1;
            target->unk29c = duration;
        }

        target->unk458 = state3;
        target->unk39f = 1;
        target->unk3a1 = 1;

        if (position != 0)
        {
            target->unk60 = position->unk00;
        }

        if (rotation != 0)
        {
            target->unk90 = rotation->unk00;
        }

        value4 = records->unk04;
        state4 = &self->effect_records;

        if (value4 >= 0)
        {
            result3 = battle_get_indexed_entry((BattleIndexedData*)state4, value4);
        }
        else
        {
            result3 = 0;
        }

        if (target->func_slot54(battle_get_indexed_entry((BattleIndexedData*)state4, records->unk00), result3, 0, 0) & 0xFF)
        {
            valueb4 = g_battle->app->effects;
            result2 = battle_add_effect((Battle243E90Object3*)valueb4, target, 1, state2);

            if (result2 >= 0)
            {
                target->unk290 = state2;
                target->unk294 = result2;
                result = battle_get_effect_serial((Battle243E00Object2*)valueb4, state2, result2);
                state = 0;
            }
        }

        if (state)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            target = 0;
            FlushCache(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = result2;
        handle->unk04 = result;
        handle->unk08 = state2;
        handle->unk0c = target;
    }

    return target;
}

struct Battle27BF90Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

struct Battle27BF90Object7
{
    FieldVec4A unk00;
};

struct Battle27BF90Object8
{
    FieldVec4A unk00;
};

struct Battle27BF90Object10
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle27BF90Object9
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    BattleGeneralAttack* unk0c;
};

/**
 * @brief Create a model effect for an enemy that hits its target.
 *
 * The hit window takes its frames, interval and sound from the current action of the enemy.
 *
 * @param self Enemy that attacks.
 * @param files Indices of the model, motion and data in the records of the enemy.
 * @param hit_kind Kind of the hit window, or 0 for none.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the slot, serial number, list and address of the effect, or null.
 * @param unused Unused.
 * @return Effect, or null if it could not be created.
 */
void* battle_enemy_create_attack(BattleEnemyActor* self, Battle27BF90Object6* files, s32 hit_kind, Battle27BF90Object7* position, Battle27BF90Object8* rotation,
                                 s32 parent, Battle27BF90Object9* handle, float unused)
{
    s32 motion;
    s32 window_kind = hit_kind;
    BattleGeneralAttack* attack = (BattleGeneralAttack*)operator new(0x600, 0);

    if (attack != 0)
    {
        attack = (BattleGeneralAttack*)func_003C8680(attack);
    }

    s32 slot = -1;
    s32 serial = -1;
    s32 list = -1;

    if (attack != 0)
    {
        attack->target = self->target;
        attack->unk338 = self;
        static_cast<BattleEffectOwner&>(*attack).link_owner();
        s32 action = self->action;
        attack->attack_kind = 1;
        attack->attack_index = action;
        attack->emitter_count = files->unk0c;

        if (position != 0)
        {
            attack->position = position->unk00;
        }

        if (rotation != 0)
        {
            attack->rotation = rotation->unk00;
        }

        if (parent == 0)
        {
            list = 2;
        }
        else
        {
            list = 4;
            ((Battle27BF90Object10*)attack->model)->unk7c = parent;
        }

        s32 motion_index = files->unk04;
        BattleIndexedData* records = &self->effect_records;

        if (motion_index >= 0)
        {
            motion = battle_get_indexed_entry(records, motion_index);
        }
        else
        {
            motion = 0;
        }

        s32 data_start = battle_get_indexed_entry(records, files->unk08);
        s32 data = battle_copy_aligned(data_start, battle_get_indexed_entry(records, files->unk08 + 1) - data_start);
        attack->unk458[1] = 1;
        bool has_failed = 1;

        if (attack->load((void*)battle_get_indexed_entry(records, files->unk00), motion, data, 1) & 0xFF)
        {
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, attack, 1, list);

            if (slot >= 0)
            {
                attack->unk290 = list;
                attack->unk294 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, list, slot);
                has_failed = 0;

                if (window_kind != 0)
                {
                    BattleActionData* action_data = self->action_data[self->action];
                    s32 duration = action_data->hit_interval;
                    BattleActionTiming* timing = action_data->timings;

                    if (duration == 0)
                    {
                        duration = 0xFFFF;
                    }

                    attack->hit_interval = duration;
                    add_attack_window((Battle3C8390Object2*)attack, (u8)window_kind, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, 0, action_data->hit_sound);
                }
            }
        }

        if (has_failed)
        {
            attack->destroy();
            attack = 0;
            FlushCache(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = slot;
        handle->unk04 = serial;
        handle->unk08 = list;
        handle->unk0c = attack;
    }

    return attack;
}

class Battle27C2A0Object
{
public:
    virtual void func_slot08(s32 value0);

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

    u8 unk04[0x4C];
    Battle27C2A0Object8* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x88];
    s32 unk174;
    BattleEnemyActor* unk178;
    u8 unk17c[0x63];
    s8 unk1df;
};

struct Battle27C2A0Object4
{
    FieldVec4A unk00;
};

struct Battle27C2A0Object5
{
    FieldVec4A unk00;
};

struct Battle27C2A0Object6
{
    FieldVec4A unk00;
};

struct Battle27C2A0Object2Base
{
    u8 unk00[0x18];
};

class Battle27C2A0Object2 : public Battle27C2A0Object2Base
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
};

struct Battle27C2A0Object8
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle27C2A0Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle27C2A0Object* unk0c;
};

/**
 * @brief Create an effect for an enemy and place it.
 * @param self Enemy that owns the effect.
 * @param record Effect record.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param scale Scale, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the effect slot and the effect, or null.
 * @return Effect, or null if it could not be created.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* create_enemy_effect(BattleEnemyActor* self, s32 record, Battle27C2A0Object4* position, Battle27C2A0Object5* rotation, Battle27C2A0Object6* scale,
                          s32 parent, Battle27C2A0Object7* handle)
{
    s32 state;
    s32 result;
    state = record;
    Battle27C2A0Object* target = (Battle27C2A0Object*)new (0) BattleModelEffect;
    Battle27C2A0Object* target2 = target;

    s32 result2 = -1;
    result = -1;
    s32 state2 = -1;

    if (target2 != 0)
    {
        if (position != 0)
        {
            target2->unk60 = position->unk00;
        }

        if (rotation != 0)
        {
            target2->unk90 = rotation->unk00;
        }

        if (scale != 0)
        {
            target2->unk70 = scale->unk00;
        }

        target2->unk174 = 0;
        target2->unk178 = self;
        ((Battle27C2A0Object2*)&target2->unkd0)->func_slot2C();
        target2->unk1df = 1;

        if (parent == 0)
        {
            state2 = 2;
        }
        else
        {
            state2 = 4;
            target2->unk50->unk7c = parent;
        }

        bool state3 = 1;

        if (target2->func_slot50(battle_get_indexed_entry(&self->effect_records, state), 0, 0) & 0xFF)
        {
            void* valueb4 = g_battle->app->effects;
            result2 = battle_add_effect((Battle243E90Object3*)valueb4, target2, 1, state2);

            if (result2 >= 0)
            {
                target2->unkd0 = state2;
                target2->unkd4 = result2;
                result = battle_get_effect_serial((Battle243E00Object2*)valueb4, state2, result2);
                state3 = 0;
            }
        }

        if (state3)
        {
            if (target2 != 0)
            {
                target2->func_slot08(1);
            }

            target2 = 0;
            FlushCache(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = result2;
        handle->unk04 = result;
        handle->unk08 = state2;
        handle->unk0c = target2;
    }

    return target2;
}

struct Battle27C4C0Object
{
    u8 unk00[0xCC0];
    u8 unkcc0[1];
};

class Battle27C4C0Object2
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
};

/**
 * @brief Create an effect from a record of an enemy without placing it.
 * @param enemy Enemy that owns the record.
 * @param record Effect record.
 * @return Effect, or null if it could not be created.
 */
void* create_unplaced_enemy_effect(void* enemy, s32 record)
{
    Battle27C4C0Object* self = (Battle27C4C0Object*)enemy;
    void* state2 = self->unkcc0;
    Battle27C4C0Object2* target = (Battle27C4C0Object2*)operator new(0x240, 0);

    if (target != 0)
    {
        target = (Battle27C4C0Object2*)func_0039DE90((Battle39DE90Object*)target);
    }

    if (target != 0)
    {
        bool state = 1;

        if (target->func_slot50(battle_get_indexed_entry((BattleIndexedData*)state2, record), 0, 0) & 0xFF)
        {
            s32 result = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, target, 1, 2);

            if (result >= 0)
            {
                state = 0;
                target->unkd0 = 2;
                target->unkd4 = result;
            }
        }

        if (state)
        {
            target->func_slot10();
            target = 0;
            FlushCache(0);
        }
    }

    return target;
}

class Battle27C5C0Object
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

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

class Battle27C5C0Object2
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

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/**
 * @brief Get the direction from one model node to another.
 * @param self Unused.
 * @param from First node.
 * @param to Second node.
 * @param direction Receives the direction.
 * @return Always 0.
 */
s32 get_direction_between_nodes(void* self, Battle27C5C0Object* from, Battle27C5C0Object2* to, FieldVec4A* direction)
{
    if (from->unk61 == 0)
    {
        from->func_slot60();
    }

    if (to->unk61 == 0)
    {
        to->func_slot60();
    }

    float from_x = from->unk9c;
    float to_x = to->unk9c;
    float from_y = from->unkac;
    float to_y = to->unkac;
    float from_z = from->unkbc;
    float to_z = to->unkbc;
    direction->x = to_x - from_x;
    direction->y = to_y - from_y;
    direction->z = to_z - from_z;
    direction->w = 1.0f;
    func_004CF5E0(direction);
    return 0;
}
