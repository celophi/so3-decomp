#include "overlays/3454-00/enemies/ram_guardian.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle3250E0Object2;
struct Battle3250E0Object3;
struct Battle3250E0Object6;
struct Battle325660Object7;
class Battle3258E0Object2;
struct Battle326250Object2;
struct Battle326250Object3;
class Battle326250Object4;
class Battle326A40Object2;
class Battle326ED0Object2;
class Battle326ED0Object3;
struct Battle326ED0Object6;
struct Battle39AFD0Object;
struct ObjAAAA0;

extern u8 D_3E2990[];
extern u8 D_3E29A0[];
extern u8 D_3E29B0[];
extern u8 D_3E2BA0[];
extern u8 D_3E2BB0[];
extern u8 D_3E2BC0[];
extern FieldVec4A D_3E2BD0[];
extern u8 D_3E2BE0[];
extern u8 D_3E3CE0[];

float func_004CCBE0(void* object0, void* object1);

struct Battle3250E0Object5
{
    FieldVec4A unk00;
};

struct Battle3250E0Object4
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x696];
    Battle3250E0Object6* unkbf8[2280];
    float unk2f98[1];
};

struct Battle3250E0Object6
{
    u8 unk00[0x50];
    u16 unk50;
};

struct Battle3250E0Object2
{
    u8 unk00[0x78];
    Battle3250E0Object3* unk78[1];
};

struct Battle3250E0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every opponent near a point.
 *
 * Each one can be hit again only after a delay.
 *
 * @param self Enemy.
 * @param center Center of the blast.
 * @param radius Radius of the blast.
 */
void hit_actors_in_ram_guardian_blast(Battle3250E0Object4* self, Battle3250E0Object5* center, float radius)
{
    FieldVec4A center_position;
    FieldVec4A direction;
    FieldVec4A other_position;
    center_position = center->unk00;
    float hit_delay = (float)(s32)self->unkbf8[self->unk561]->unk50;

    if (hit_delay == 0.0f)
    {
        hit_delay = 3.4028235e38f;
    }

    Battle3250E0Object2* characters = (Battle3250E0Object2*)g_battle->app->characters;
    s32 i = 0;

    while (i < 0xB)
    {
        Battle3250E0Object3* member = characters->unk78[i];

        if (member != 0 && battle_get_side((BattleActor*)member, 0) == 0 && !battle_actor_is_down((BattleActor*)member) &&
            !is_out_of_battle((const BattleObjectB84*)member))
        {
            float hit_delay2 = self->unk2f98[i];

            if (hit_delay2 <= 0.0f)
            {
                if (battle_point_near_actor((Battle3ACC50Object*)&center_position, (Battle3ACC50Object2*)member, radius))
                {
                    other_position = member->unk60;
                    other_position.y -= 0.5f * member->get_unk698();
                    direction = other_position;
                    direction.x = center_position.x - direction.x;
                    direction.y = center_position.y - direction.y;
                    direction.z = center_position.z - direction.z;
                    direction.w = center_position.w;
                    func_004CF5E0(&direction);
                    vu0_scale_and_add_xyz(&direction, &direction, &other_position, member->unk520);
                    battle_apply_attack_hit(self, member, &direction, 1, self->unk561, 0, 0x100, 0, 0);
                    self->unk2f98[i] = hit_delay;
                }
            }
            else
            {
                self->unk2f98[i] = hit_delay2 - D_1B6688;
            }
        }

        i++;
    }
}

class Battle325300Object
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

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
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    BattleRamGuardianActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x85];
    s8 unk4f5;
    u8 unk4f6[0xA];
    s32 unk500;
};

class Battle325300Object2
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

struct Battle325300Object4
{
    FieldVec4A unk00;
};

struct Battle325300Object6
{
    FieldVec4A unk00;
};

struct Battle325300Object5
{
    FieldVec4A unk00;
};

struct Battle325300Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

/**
 * @brief Shoot a flying attack.
 * @param actor Enemy that shoots.
 * @param file_data Record numbers of the model and the shape.
 * @param position_data Start of the flight.
 * @param direction_data Direction of the flight.
 * @param rotation_data Rotation.
 * @param duration Life time in ticks.
 */
void shoot_ram_guardian_flight(void* actor, void* file_data, void* position_data, void* direction_data, void* rotation_data, float duration)
{
    Battle325300Object* flight;
    BattleRamGuardianActor* self = (BattleRamGuardianActor*)actor;
    Battle325300Object3* files = (Battle325300Object3*)file_data;
    Battle325300Object4* position = (Battle325300Object4*)position_data;
    Battle325300Object5* direction = (Battle325300Object5*)direction_data;
    Battle325300Object6* rotation = (Battle325300Object6*)rotation_data;
    flight = (Battle325300Object*)new (0) BattleGeneralFlight;

    if (flight != 0)
    {
        flight->unk334 = (s32)self->target;
        flight->unk338 = self;
        ((Battle325300Object2*)&flight->unk290)->func_slot2C();
        s32 action = self->action;
        flight->unk358 = 1;
        flight->unk35c = action;
        set_flight_homing((Battle3C9A30Object*)&flight->unk460, 0, 0, 0.0f);
        flight->unk298 = 1;
        flight->unk29c = duration;
        flight->unk4f5 = 1;
        set_hit_flash((Battle3B4160Object*)&flight->unk290, 0x12, 0);
        void* records = (void*)((s32)self + 0xCC0);
        flight->unk460 = D_3E2BD0[0];
        flight->unk60 = position->unk00;
        flight->unk90 = rotation->unk00;
        flight->unk2b0 = direction->unk00;
        flight->unk3a2 = 0;
        s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, files->unk08);
        s32 record_entry2 = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, files->unk08 + 1) - record_entry);
        bool has_failed = 1;

        if (record_entry2 != 0)
        {
            if (flight->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00),
                                    battle_get_indexed_entry((BattleIndexedData*)records, files->unk04), record_entry2, 1) &
                0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, flight, 1, 2);

                if (slot >= 0)
                {
                    flight->unk39a = 1;
                    flight->unk290 = 2;
                    has_failed = 0;
                    flight->unk294 = slot;
                }
            }
        }

        if (has_failed)
        {
            flight->func_slot10();
            FlushCache(0);
        }
    }
}

class Battle325520Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, s32 value1);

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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x110];
    s32 unk938;
    u8 unk93c[0x14];
    float unk950;
    float unk954;
    float unk958;
    s32 unk95c;
    s8 unk960;
    s8 unk961;
    s8 unk962;
    s8 unk963;
};

/**
 * @brief Create a sphere that grows and fades.
 * @param self Enemy.
 * @param color Color of the sphere.
 * @param position Center of the sphere.
 * @param grow_time Time to grow in ticks.
 * @param fade_rate Fade per tick.
 * @param end_radius Radius at the end.
 * TODO: My guess is that fade_rate is how fast the sphere fades.
 */
void create_ram_guardian_sphere(void* self, s32 color, void* position, float grow_time, float fade_rate, float end_radius)
{
    Battle325520Object* target = (Battle325520Object*)operator new(0x970, 0);

    if (target != 0)
    {
        target = (Battle325520Object*)func_0039AFD0((Battle39AFD0Object*)target);
    }

    if (target != 0)
    {
        target->unk938 = 1;
        target->unk958 = end_radius;
        target->unk95c = color;
        target->unk960 = 0x18;
        target->unk961 = 10;
        target->unk962 = 10;
        target->unk963 = 1;
        target->func_slot20((s32)position, 1);
        bool has_failed = 0;

        if (target->func_slot108() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, target, 0, 2);

            if (slot >= 0)
            {
                target->unk820 = 2;
                target->unk824 = slot;
                target->unk950 = 1.0f / grow_time;
                has_failed = 1;
                target->unk954 = fade_rate;
            }
        }

        if (!has_failed)
        {
            target->func_slot10();
            FlushCache(0);
        }
    }
}

class Battle325660Object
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
    Battle325660Object7* unk50;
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
    BattleRamGuardianActor* unk338;
    u8 unk33c[0x5D];
    s8 unk399;
    u8 unk39a[0x5];
    s8 unk39f;
    s8 unk3a0;
    s8 unk3a1;
    u8 unk3a2[0xB6];
    s8 unk458;
};

struct Battle325660Object2Base
{
    u8 unk00[0x18];
};

class Battle325660Object2 : public Battle325660Object2Base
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

struct Battle325660Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle325660Object7
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle325660Object4
{
    FieldVec4A unk00;
};

struct Battle325660Object5
{
    FieldVec4A unk00;
};

struct Battle325660Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle325660Object* unk0c;
};

/**
 * @brief Create an effect from the enemy's records.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape, and flags.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model to follow, or zero.
 * @param handle Receives slot and serial of the effect, or null.
 * @param duration Life time in ticks. Zero and negative values select other end rules.
 * @return The effect, or null if it could not be made.
 */
void* create_ram_guardian_effect(BattleRamGuardianActor* self, Battle325660Object3* files, Battle325660Object4* position, Battle325660Object5* rotation,
                                 s32 parent, Battle325660Object6* handle, float duration)
{
    s32 serial;
    bool has_failed;
    Battle325660Object* effect;
    s32 slot;
    s32 pool;
    bool owns_shape_data;
    s32 shape_index;
    void* records;
    s32 shape_data;
    void* effects;
    effect = (Battle325660Object*)operator new(0x460, 0);

    if (effect != 0)
    {
        effect = (Battle325660Object*)func_003B3430(effect);
    }

    slot = -1;
    serial = -1;
    pool = -1;

    if (effect != 0)
    {
        has_failed = 1;
        effect->unk334 = (s32)self->target;
        effect->unk338 = self;
        ((Battle325660Object2*)&effect->unk290)->func_slot2C();
        effect->unk399 = files->unk08;

        if (parent == 0)
        {
            pool = 2;
        }
        else
        {
            pool = 4;
            effect->unk50->unk7c = parent;
        }

        if (duration < 0.0f)
        {
            owns_shape_data = 1;
        }
        else if (duration == 0.0f)
        {
            owns_shape_data = 0;
            effect->unk298 = 3;
            effect->unk29c = 0.0f;
        }
        else
        {
            effect->unk298 = 1;
            owns_shape_data = 1;
            effect->unk29c = duration;
        }

        effect->unk458 = owns_shape_data;
        effect->unk39f = 1;
        effect->unk3a1 = 1;
        effect->unk3a0 = 1;

        if (position != 0)
        {
            effect->unk60 = position->unk00;
        }

        if (rotation != 0)
        {
            effect->unk90 = rotation->unk00;
        }

        shape_index = files->unk04;
        records = &self->effect_records;
        shape_data = shape_index >= 0 ? battle_get_indexed_entry((BattleIndexedData*)records, shape_index) : 0;

        if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00), shape_data, 0, 0) & 0xFF)
        {
            effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, pool);

            if (slot >= 0)
            {
                effect->unk290 = pool;
                effect->unk294 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, pool, slot);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            if (effect != 0)
            {
                effect->func_slot08(1);
            }

            effect = 0;
            FlushCache(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = slot;
        handle->unk04 = serial;
        handle->unk08 = pool;
        handle->unk0c = effect;
    }

    return effect;
}

class Battle3258E0Object2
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

/** @brief Run skill 2: a blast around a node of the model. */
void BattleRamGuardianActor::update_skill_2()
{
    FieldVec4A angles;
    Battle325660Object5 rotation;
    FieldVec4A position;
    FieldVec4A joint_position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            clear_vector((LibVector4*)&angles);
            angles.z = 1.0f;
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&angles);
            LibTransform* target = (LibTransform*)this->blast_node;

            if (target != 0)
            {
                if (!target->matrix_ready)
                {
                    target->update_transform_matrix();
                }

                Battle3258E0Object2* blast_node2 = (Battle3258E0Object2*)this->blast_node;
                position.x = blast_node2->unk9c;
                position.y = blast_node2->unkac;
                position.z = blast_node2->unkbc;
                position.w = 1.0f;
            }
            else
            {
                position = this->position;
            }

            void* effect = create_ram_guardian_effect(this, (Battle325660Object3*)D_3E2BE0, (Battle325660Object4*)&position, &rotation, (s32)model, 0, 0.0f);

            if (effect != 0)
            {
                start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry(&effect_records, 0x1D), 1);
            }

            create_ram_guardian_sphere(this, 0x28706080, &position, 20.0f, 0.25f, 100.0f);
            memset(hit_delays, 0, 0x2C);
            action_step++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 130.0f))
        {
            action_step++;
        }

        LibTransform* blast_node3 = (LibTransform*)this->blast_node;

        if (blast_node3 != 0)
        {
            if (!blast_node3->matrix_ready)
            {
                blast_node3->update_transform_matrix();
            }

            Battle3258E0Object2* blast_node = (Battle3258E0Object2*)this->blast_node;
            joint_position.x = blast_node->unk9c;
            joint_position.y = blast_node->unkac;
            joint_position.z = blast_node->unkbc;
            joint_position.w = 1.0f;
            hit_actors_in_ram_guardian_blast((Battle3250E0Object4*)this, (Battle3250E0Object5*)&joint_position, 300.0f);
        }

        break;
    case 2:
        BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame))
        {
            action_step++;
            extend_attack_boost((ObjAAAA0*)this, 0x180, 1200.0f);
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle325BD0Object4
{
    u8 unk00[0x10];
};

struct Battle325BD0Object5
{
    u8 unk00[0x10];
};

/** @brief Run skill 1: play an effect, then shoot. */
void BattleRamGuardianActor::update_skill_1()
{
    FieldVec4A position;
    Battle325BD0Object4 forward;
    Battle325BD0Object5 rotation;
    u8 next_step;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;

        BattleEffect* effect = skill_effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->is_fading = 1;
            effect->fade_rate = 0.035714287f;
            skill_effect.object = 0;
        }
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        skill_effect.object =
            ((BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E2BB0, (Battle27BD10Object4*)&this->position,
                                                      (Battle27BD10Object5*)&this->rotation, (s32)model, (Battle27BD10Object6*)&skill_effect.slot, 0.0f));
        next_step = action_step + 1;
        action_step = next_step;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 75.0f))
        {
            resident_sound_play_at(g_sound, 0x214, sound_emitter, 0, 0, 0x7F, 0);
            next_step = action_step + 1;
            action_step = next_step;
            break;
        }

        break;
    case 2:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame < hit_frame))
        {
            lib_matrix_to_quaternion((FieldVec4B*)&rotation, (LibMatrix44Value*)(((s32)sound_emitter + 0x90)));
            func_004CCBE0(&rotation, &forward);
            position = this->position;
            position.y -= 50.0f;
            shoot_ram_guardian_flight(this, D_3E2BC0, &position, &forward, &this->rotation, 700.0f);
            resident_sound_play_at(g_sound, 0x20D, sound_emitter, 0, 0, 0x7F, 0);
            next_step = action_step + 1;
            action_step = next_step;
            break;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack. Only the motion plays. */
void BattleRamGuardianActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the attacks. */
void BattleRamGuardianActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2BA0, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->shape_follows_node = 1;
                attack->shape_node = lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3860);
            }

            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &action_data[action]->timings[1];
            float frame = battle_get_part_frame(&part_set);
            u16 start_frame = timing->start_frame;

            if (!(frame < (float)(u32)start_frame))
            {
                extend_defense_boost((ObjAAAA0*)this, timing->end_frame - (start_frame & 0xFFFF));
                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the effect and the attack.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleRamGuardianActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleEffect* target = skill_effect.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        skill_effect.object = 0;
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number and find the node of the blast. */
void BattleRamGuardianActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x40:
        variant = 0;
        break;
    case 0x18A:
        variant = 1;
        break;
    case 0x18B:
        variant = 2;
        break;
    case 0x18C:
        variant = 3;
        break;
    case 0x18D:
        variant = 4;
        break;
    case 0x25B:
    case 0x277:
        variant = 5;
        break;
    }

    blast_node = lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3CE0);
    find_model_joints((Battle2A1390Object4*)this);
}
