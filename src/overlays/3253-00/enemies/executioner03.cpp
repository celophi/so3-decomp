#include "overlays/3253-00/enemies/executioner03.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle319840Object13;
class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;
class BattleExecutioner03Actor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle265660Object2;
struct Battle265660Object3;
struct Battle27C2A0Object4;
struct Battle27C2A0Object5;
struct Battle27C2A0Object6;
struct Battle27C2A0Object7;
struct Battle317E20Object5;
struct Battle317E20Object6;
struct Battle317E20Object7;
struct Battle3180E0Object17;
struct Battle3180E0Object18;
struct Battle3180E0Object7;
struct Battle3185A0Object3;
class Battle318A70Object3;
struct Battle319280Object;
struct Battle319280Object3;

extern u8 D_3DE100[];
extern s8 D_3DE10D[];
extern u8 D_3E6B10[];
extern u8 D_3E6B20[];
extern u8 D_3E6B40[];
extern u8 D_3E6B50[];
extern u8 D_3E6B70[];
extern u8 D_3E6B80[];
extern u8 D_3E6B90[];
extern u8 D_3E6BA0[];
extern u8 D_3E6BB0[];
extern float D_3E6BC0[];
extern u8 D_3E7238[];
extern u8 D_3E7248[];
extern u8 D_3E7258[];

float func_004E7600(void* object0, void* object1);

class Battle317E20Object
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
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    BattleExecutioner03Actor* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x36];
    s8 unk1e2;
    u8 unk1e3[0x71];
    float unk248;
    float unk24c;
    float unk250;
    float unk254;
    float unk258;
    u8 unk25c[0x4];
    s32 unk260;
    u8 unk264[0x2];
    s8 unk266;
    u8 unk267[0x9];
    BattleExecutioner03Actor* unk270;
    u8 unk274[0xC];
};

class Battle317E20Object2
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

struct Battle317E20Object5
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct Battle317E20Object6
{
    FieldVec4A unk00;
};

struct Battle317E20Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle317E20Object* unk0c;
};

s32 func_00100E70(u32 size, s32 line, const char* file);

/**
 * @brief Shoot a laser.
 * @param self Enemy that acts.
 * @param model_entry File entry of the laser.
 * @param laser_settings Speed and lengths of the laser.
 * @param position Place the laser starts at.
 * @param rotation Rotation the direction is taken from.
 * @param hit_flash Kind of the flash on a hit.
 * @param ref Receives the handle of the laser. May be null.
 * @return The laser, or 0 when it could not be created.
 */
s32 shoot_enforcer_laser(BattleExecutioner03Actor* self, s32 model_entry, Battle317E20Object5* laser_settings, void* position, Battle317E20Object6* rotation,
                         u8 hit_flash, Battle317E20Object7* ref)
{
    FieldVec4A direction;
    FieldVec4A position2;
    Battle317E20Object* laser = (Battle317E20Object*)new (574, D_3E7220) BattleExecutioner03Laser;

    Battle317E20Object* laser2 = laser;
    s32 slot = -1;
    s32 serial = -1;

    if (laser2 != 0)
    {
        laser2->unk174 = (s32)self->target;
        laser2->unk178 = self;
        ((Battle317E20Object2*)&laser2->unkd0)->func_slot2C();
        s32 action = self->action;
        laser2->unk198 = 1;
        laser2->unk19c = action;
        set_hit_flash((Battle3B4160Object*)&laser2->unkd0, hit_flash, 0);
        laser2->unk248 = laser_settings->unk00;
        laser2->unk260 = (s32)laser_settings->unk04;
        float max_length = laser_settings->unk08;
        laser2->unk266 = 1;
        laser2->unk254 = max_length;
        laser2->unk258 = 1.0f / max_length;
        float range = laser_settings->unk0c;
        laser2->unk24c = range;
        laser2->unk250 = 0.2f * range;
        func_004E7600(rotation, &direction);
        laser2->unkf0 = direction;
        laser2->unk1e2 = 0;
        laser2->unk90 = rotation->unk00;
        vu0_move_along_xyz(&position2, position, &direction, 80.0f);
        bool has_failed = 1;
        laser2->unk60 = position2;

        if (laser2->func_slot50(battle_get_indexed_entry(&self->effect_records, model_entry), 0, 0) & 0xFF)
        {
            void* effects = (void*)(s32)g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, laser2, 1, 2);

            if (slot >= 0)
            {
                laser2->unkd0 = 2;
                laser2->unkd4 = slot;
                laser2->unk270 = self;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            laser2->func_slot10();
            laser2 = 0;
            func_0013DAA0(0);
        }
    }

    if (ref != 0)
    {
        ref->unk00 = slot;
        ref->unk04 = serial;
        ref->unk08 = 2;
        ref->unk0c = laser2;
    }

    return (s32)laser2;
}

struct Battle3180E0Object17
{
    u8 unk00[0x78];
    Battle3180E0Object7* unk78[1];
};

struct Battle3180E0Object7
{
    u8 unk00[0xB84];
    Battle3180E0Object18* unkb84;
};

struct Battle3180E0Object18
{
    u8 unk00[0x2];
    s16 unk02;
};

struct Battle3180E0Object13
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle3180E0Object11
{
    s32 unk00[12];
};

struct Battle3180E0Object14
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle3180E0Object12
{
    u8 unk00[0x10];
};

/**
 * @brief Run Disaster: shoot six homing flights from each of two nodes and share them out between the opponents.
 */
void BattleExecutioner03Actor::update_skill_2()
{
    Battle3180E0Object11 targets;
    FieldVec4A node_position;
    FieldVec4A node_position2;
    FieldVec4A quaternion;
    FieldVec4A direction;
    Battle3180E0Object12 facing;
    Battle3180E0Object13 homing;
    Battle3180E0Object14 homing2;

    if (g_battle->status->phase >= 5)
    {
        this->effect.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->effect.object = (BattleEffect*)(s32)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6B80, (Battle27BD10Object4*)&position,
                                                                            (Battle27BD10Object5*)&rotation, 0, (Battle27BD10Object6*)&this->effect.slot, 0.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->effect.pool, this->effect.slot, this->effect.serial) == 0)
        {
            this->effect.slot = -1;
            this->effect.serial = -1;
            this->effect.pool = -1;
            this->effect.object = 0;
        }

        BattleEffect* effect2 = this->effect.object;

        if (is_other_object(effect2, 0) != 0)
        {
            this->dummy_nodes[0] = (LibTransform*)func_004A0B70(effect2->model, D_3E7238);
            this->dummy_nodes[1] = (LibTransform*)func_004A0B70(this->effect.object->model, D_3E7248);
            BattleEffect* effect = this->effect.object;
            start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry(&effect_records, 0x2A), 0);
        }

        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing->start_frame))
        {
            Battle3180E0Object17* world = (Battle3180E0Object17*)g_battle->app->characters;
            s32 target_count = 0;
            s32 target_index = 0;

            for (s32 j = 0; j < 0xB; j++)
            {
                Battle3180E0Object7* actor = world->unk78[j];

                if (actor != 0 && actor->unkb84->unk02 == 0 && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    targets.unk00[target_count] = (s32)actor;
                    target_count++;
                }
            }

            if (target_count > 0)
            {
                LibTransform* first_node = dummy_nodes[0];

                if (!first_node->matrix_ready)
                {
                    first_node->update_transform_matrix();
                }

                LibTransform* placed_first_node = dummy_nodes[0];
                node_position.x = placed_first_node->transform.m[0][3];
                node_position.y = placed_first_node->transform.m[1][3];
                node_position.z = placed_first_node->transform.m[2][3];
                node_position.w = 1.0f;
                LibTransform* second_node = dummy_nodes[1];

                if (!second_node->matrix_ready)
                {
                    second_node->update_transform_matrix();
                }

                LibTransform* placed_second_node = dummy_nodes[1];
                node_position2.x = placed_second_node->transform.m[0][3];
                node_position2.y = placed_second_node->transform.m[1][3];
                node_position2.z = placed_second_node->transform.m[2][3];
                node_position2.w = 1.0f;

                Battle3146E0Object4* flight;
                Battle3146E0Object4* flight2;
                s32 i;
                float angle = 0.0f;

                for (i = 0; i < 6; i++)
                {
                    func_004E6CF0(angle, &quaternion);
                    direction.x = -(-1.0f * quaternion.w);
                    direction.y = -(-1.0f * quaternion.z);
                    direction.z = 0.0f;
                    func_004E7670(&facing, &direction, 0.0f);
                    flight = (Battle3146E0Object4*)battle_enemy_create_flight_model((Battle27B870Object5*)this, (Battle27B870Object6*)D_3E6B90, 1800.0f,
                                                                                    (Battle27B870Object7*)&node_position, (Battle27B870Object8*)&facing,
                                                                                    (Battle27B870Object9*)D_3E6BA0, 0);
                    flight2 = (Battle3146E0Object4*)battle_enemy_create_flight_model((Battle27B870Object5*)this, (Battle27B870Object6*)D_3E6B90, 1800.0f,
                                                                                     (Battle27B870Object7*)&node_position2, (Battle27B870Object8*)&facing,
                                                                                     (Battle27B870Object9*)D_3E6BA0, 0);
                    angle += 1.0471976f;

                    if (flight != 0)
                    {
                        homing.unk00 = 0x3DB2B8C2;
                        homing.unk04 = 0xBA64C388;
                        homing.unk08 = 0;
                        homing.unk0c = 1.0f;
                        set_flight_homing_speeds((Battle3C9A30Object*)flight->unk210, 2, (const FieldVec4A*)&homing, 60.0f);
                        flight->unk174 = targets.unk00[target_index];
                        target_index++;
                        target_index %= target_count;
                    }

                    if (flight2 != 0)
                    {
                        homing2.unk00 = 0x3DB2B8C2;
                        homing2.unk04 = 0xBA64C388;
                        homing2.unk08 = 0;
                        homing2.unk0c = 1.0f;
                        set_flight_homing_speeds((Battle3C9A30Object*)flight2->unk210, 2, (const FieldVec4A*)&homing2, 60.0f);
                        flight2->unk174 = targets.unk00[target_index];
                        target_index++;
                        target_index %= target_count;
                    }
                }
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle3185A0Object3
{
    u8 unk00[0x290];
    u8 unk290[0x256];
    s8 unk4f6;
};

/** @brief Run Destruction: shoot one large flight and let an effect on the ground follow it. */
void BattleExecutioner03Actor::update_skill_1()
{
    FieldVec4A node_position;
    FieldVec4A scale;

    if (g_battle->status->phase >= 5)
    {
        this->effect.object = 0;
        this->destruction_flight.object = 0;
        ground_effect = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6B40, (Battle27BD10Object4*)&position,
                                                                       (Battle27BD10Object5*)&rotation, 0, (Battle27BD10Object6*)&this->effect.slot, 0.0f);

        void* effect = this->effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)effect, (void*)battle_get_indexed_entry(&effect_records, 0x29), 0);
        }

        dummy_nodes[0] = 0;
        dummy_nodes[1] = 0;
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) <= (float)(u32)timing->start_frame))
        {
            LibTransform* joint = (LibTransform*)control_joint3;

            if (!joint->matrix_ready)
            {
                joint->update_transform_matrix();
            }

            node_position.x = joint->transform.m[0][3];
            node_position.y = joint->transform.m[1][3];
            node_position.z = joint->transform.m[2][3];
            node_position.w = 1.0f;
            this->destruction_flight.object = (BattleEffect*)battle_enemy_create_flight(
                (Battle27B490Object5*)this, (Battle27B490Object6*)D_3E6B50, 1200.0f, (Battle27B490Object7*)&node_position, (Battle27B490Object8*)&rotation,
                (const FieldVec4A*)D_3E6B70, (Battle27B490Object9*)&this->destruction_flight.slot);
            scale.x = 1.0f;
            scale.y = 1.0f;
            scale.z = 1.0f;
            scale.w = 1.0f;
            ground_effect = (BattleEffect*)create_enemy_effect(this, 0x21, (Battle27C2A0Object4*)&node_position, (Battle27C2A0Object5*)&rotation,
                                                               (Battle27C2A0Object6*)&scale, 0, (Battle27C2A0Object7*)&ground_effect_slot);

            Battle3185A0Object3* destruction_flight = (Battle3185A0Object3*)this->destruction_flight.get();

            if (is_other_object(destruction_flight, 0) != 0)
            {
                set_hit_flash((Battle3B4160Object*)destruction_flight->unk290, 0x11, 0);
                ((Battle3185A0Object3*)this->destruction_flight.object)->unk4f6 = 0;
            }

            update_enforcer_ground_effect((Battle319280Object3*)this);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Run a special attack: create the attack with one hit window and start its sequence.
 * @param self Enemy that acts.
 */
void update_enforcer_special_attack(BattleExecutioner03Actor* self)
{
    if (g_battle->status->phase >= 5)
    {
        self->attack.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
        BattleActionTiming* timing = &self->action_data[self->action]->timings[2];
        float frame = battle_get_part_frame(&self->part_set);
        s32 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame <= start_time))
        {
            self->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(self, (Battle27BF90Object6*)D_3E6B20, 4,
                                                                                   (Battle27BF90Object7*)&self->position, (Battle27BF90Object8*)&self->rotation,
                                                                                   (s32)self->model, (Battle27BF90Object9*)&self->attack.slot, 0.0f);

            void* attack = self->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                BattleActionData* action_data = self->action_data[self->action];
                BattleActionTiming* timing2 = &action_data->timings[1];
                s32 start_frame2 = timing2->start_frame;
                float start_time2 = (float)(u32)start_frame2;
                s32 end_frame = timing2->end_frame;
                float end_time = (float)(u32)end_frame;
                add_attack_window((Battle3C8390Object2*)attack, 8, start_time2, end_time);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, 1, action_data->unk54);
                void* attack2 = self->attack.object;
                start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack2, (void*)battle_get_indexed_entry(&self->effect_records, 40), 0);
            }

            self->action_step++;
        }

        break;
    }

    battle_enemy_update_action(self);
}

class Battle318A70Object3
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

struct Battle318A70Object4
{
    u8 unk00[0x190];
    float unk190;
    u8 unk194[0xC8];
    float unk25c;
    u8 unk260[0x8];
    s8 unk268;
};

class Battle318A70Object8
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

struct Battle318A70Object9
{
    u8 unk00[0x190];
    float unk190;
    u8 unk194[0xC8];
    float unk25c;
    u8 unk260[0x8];
    s8 unk268;
};

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Run the current attack. The light one shoots ten projectiles in a fan, the heavy one shoots ten lasers from
 *        the nodes of its effect.
 */
void BattleExecutioner03Actor::update_attack()
{
    FieldVec4A node_position;
    FieldVec4A turn;
    FieldVec4A node_position2;
    FieldVec4A turn2;
    FieldVec4A unused_first;
    FieldVec4A unused_second;

    if (g_battle->status->phase >= 5)
    {
        this->effect.object = 0;
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = action_data[action]->timings;

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing->start_frame))
            {
                action_timer = 0.0f;
                action_step++;
                action_counter2 = 0;
            }

            break;
        case 1:
            float time = action_timer - D_1B66B4;
            action_timer = time;

            if (time < 0.0f)
            {
                Battle318A70Object3* joint = (Battle318A70Object3*)control_joint3;

                if (joint->unk61 == 0)
                {
                    joint->func_slot60();
                }

                node_position.x = joint->unk9c;
                node_position.y = joint->unkac;
                node_position.z = joint->unkbc;
                node_position.w = 1.0f;
                u8 counter = action_counter2;
                float x = -0.6981317f + -0.5235988f * (counter & 1);
                float y = 0.017453292f * (-60.0f + 12.0f * (float)(u32)counter);
                func_004E8EE0(&turn, &FieldVec4A(x, y, 0.0f, 1.0f));
                vu0_quaternion_multiply_assign((FieldVec4B*)&turn, (FieldVec4B*)&rotation);
                func_004E82C0(&turn);
                Battle318A70Object4* projectile = (Battle318A70Object4*)shoot_enemy_projectile(this, 0x13, (Battle27B1F0Object3*)D_3E6BB0, &node_position,
                                                                                               (Battle27B1F0Object4*)&turn, 0x11, 0);

                if (projectile != 0)
                {
                    projectile->unk190 = (float)(s32)action_data[this->action]->hit_interval;
                    projectile->unk268 = 1;
                    projectile->unk25c = 25.0f;
                    resident_sound_play_at(g_sound, 0x16D, (ResidentSoundEmitter*)joint, 0, 0, 90, 0);
                }

                action_timer = 3.0f;
                action_counter2++;

                if (action_counter2 >= 10)
                {
                    action_step++;
                }
            }

            break;
        }
    }
    else if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            this->effect.object =
                (BattleEffect*)(s32)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6B10, (Battle27BD10Object4*)get_position(),
                                                              (Battle27BD10Object5*)get_rotation(), (s32)model, (Battle27BD10Object6*)&this->effect.slot, 0.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->effect.pool, this->effect.slot, this->effect.serial) == 0)
            {
                this->effect.slot = -1;
                this->effect.serial = -1;
                this->effect.pool = -1;
                this->effect.object = 0;
            }

            BattleEffect* effect = this->effect.object;

            if (is_other_object(effect, 0) != 0)
            {
                dummy_nodes[0] = (LibTransform*)func_004A0B70(effect->model, D_3E7258);
                dummy_nodes[1] = 0;
                action_step++;
            }
            else
            {
                action_step = 100;
            }

            break;
        case 1:
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->effect.pool, this->effect.slot, this->effect.serial) == 0)
            {
                this->effect.slot = -1;
                this->effect.serial = -1;
                this->effect.pool = -1;
                this->effect.object = 0;
            }

            BattleEffect* effect2 = this->effect.object;

            if (is_other_object(effect2, 0) != 0)
            {
                BattleActionTiming* timing2 = (BattleActionTiming*)&action_data[this->action]->timings[1].shape_mask;

                if (!(battle_get_part_frame((BattlePartSet*)effect2->part_set.parts) <= (float)(u32)timing2->start_frame - 60.0f))
                {
                    s32 sound = (s32)body_joint;
                    resident_sound_play_at(g_sound, 0x1A2, (ResidentSoundEmitter*)sound, 0, 0, 0x7F, 0);
                    action_step++;
                }
            }
            else
            {
                action_step = 100;
            }

            break;
        case 2:
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->effect.pool, this->effect.slot, this->effect.serial) == 0)
            {
                this->effect.slot = -1;
                this->effect.serial = -1;
                this->effect.pool = -1;
                this->effect.object = 0;
            }

            BattleEffect* effect3 = this->effect.object;

            if (is_other_object(effect3, 0) != 0)
            {
                BattleActionTiming* timing3 = (BattleActionTiming*)&action_data[this->action]->timings[1].shape_mask;

                if (!(battle_get_part_frame((BattlePartSet*)effect3->part_set.parts) <= (float)(u32)timing3->start_frame))
                {
                    action_timer = 0.0f;
                    action_step++;
                    action_counter2 = 0;
                }
            }
            else
            {
                action_step = 100;
            }

            break;
        case 3:
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->effect.pool, this->effect.slot, this->effect.serial) == 0)
            {
                this->effect.slot = -1;
                this->effect.serial = -1;
                this->effect.pool = -1;
                this->effect.object = 0;
            }

            if (is_other_object(this->effect.object, 0) != 0)
            {
                float time2 = action_timer - D_1B66B4;
                action_timer = time2;

                if (time2 < 0.0f)
                {
                    D_3DE10D[0] = action_counter2 + 0x30;
                    Battle318A70Object8* node = (Battle318A70Object8*)func_004A0B70(this->effect.object->model, D_3DE100);

                    if (node->unk61 == 0)
                    {
                        node->func_slot60();
                    }

                    node_position2.x = node->unk9c;
                    node_position2.y = node->unkac;
                    node_position2.z = node->unkbc;
                    node_position2.w = 1.0f;

                    func_004E8EE0(&turn2, &FieldVec4A(-0.6981317f, D_3E6BC0[action_counter2], 0.0f, 1.0f));
                    vu0_quaternion_multiply_assign((FieldVec4B*)&turn2, (FieldVec4B*)&rotation);
                    func_004E82C0(&turn2);
                    Battle318A70Object9* laser = (Battle318A70Object9*)shoot_enforcer_laser(this, 0x13, (Battle317E20Object5*)D_3E6BB0, &node_position2,
                                                                                            (Battle317E20Object6*)&turn2, 0x11, 0);

                    if (laser != 0)
                    {
                        laser->unk190 = (float)(s32)action_data[this->action]->hit_interval;
                        laser->unk268 = 1;
                        laser->unk25c = 20.0f;
                        resident_sound_play_at(g_sound, 0x16D, (ResidentSoundEmitter*)node, 0, 0, 90, 0);
                    }

                    action_timer = 3.0f;
                    action_counter2++;

                    if (action_counter2 >= 10)
                    {
                        action_step++;
                    }
                }
            }
            else
            {
                action_step = 100;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

struct Battle319280Object3 : public BattleEnemyActor
{
    u8 unk2f90[0x24];
    s32 unk2fb4;
    s32 unk2fb8;
    s32 unk2fbc;
    Battle319280Object* unk2fc0;
    s32 unk2fc4;
    s32 unk2fc8;
    s32 unk2fcc;
    BattleEffect* unk2fd0;
};

struct Battle319280Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x2F1];
    u8 unk39d;
};

/**
 * @brief Keep the effect on the ground under the flight of Destruction, and let it fade when the flight is over.
 * @param self Enemy that acts.
 */
void update_enforcer_ground_effect(Battle319280Object3* self)
{
    float ground_height;
    FieldVec4A ground_position;

    if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fcc, self->unk2fc4, self->unk2fc8) & 0xFF))
    {
        self->unk2fc4 = -1;
        self->unk2fc8 = -1;
        self->unk2fcc = -1;
        self->unk2fd0 = 0;
    }

    if (is_other_object(self->unk2fd0, 0) != 0)
    {
        if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fbc, self->unk2fb4, self->unk2fb8) & 0xFF))
        {
            self->unk2fb4 = -1;
            self->unk2fb8 = -1;
            self->unk2fbc = -1;
            self->unk2fc0 = 0;
        }

        Battle319280Object* flight = self->unk2fc0;

        if (is_other_object(flight, 0) != 0)
        {
            if (flight->unk39d == 0)
            {
                void* map = g_battle->app->stage_holder->stage;
                ground_position = flight->unk60;
                battle_sample_ground_height((BattleStage*)(Battle265660Object2*)map, &ground_position, (Battle265660Object3*)&ground_height);
                ground_position.y = ground_height;
                self->unk2fd0->position = ground_position;
                self->unk2fd0->rotation = self->unk2fc0->unk90;
                return;
            }

            BattleEffect* ground_effect = self->unk2fd0;
            ground_effect->unk1e9 = 1;
            ground_effect->unk1a0 = 0x3D124925;
            self->unk2fd0 = 0;
            return;
        }

        BattleEffect* ground_effect2 = self->unk2fd0;
        ground_effect2->unk1e9 = 1;
        ground_effect2->unk1a0 = 0x3D124925;
        self->unk2fd0 = 0;
    }
}

/**
 * @brief Update it once per frame: turn the dummy nodes of its effect to the camera and move the effect under the
 *        flight.
 * TODO: My guess is that the nodes are turned to the camera, because their names start with bill as in billboard.
 */
void BattleExecutioner03Actor::update()
{
    if (flag546 != 0)
    {
        // TODO: My guess is that these flags were for something that was removed; nothing reads them.
        u8 unused_flags = g_battle->status->pause_flags;

        if (unused_flags == 0)
        {
            unused_flags = 1;
        }

        if (is_other_object(this->effect.get(), 0) != 0)
        {
            for (s32 i = 0; i < 2; i++)
            {
                if (dummy_nodes[i] != 0)
                {
                    if (!dummy_nodes[i]->matrix_ready)
                    {
                        dummy_nodes[i]->update_transform_matrix();
                    }

                    LibMatrix44Value matrix;
                    vu0_start_microprogram_2d0_vf1_vf4(lib_get_parent_matrix(dummy_nodes[i]));
                    vu0_wait_microprogram();
                    vu0_store_vf1_vf4(&matrix);
                    FieldVec4A node_rotation;
                    func_004E64E0(&node_rotation, &matrix);
                    dummy_nodes[i]->copy_orientation((const LibVector4*)&node_rotation);
                    dummy_nodes[i]->update_transform_matrix();
                }
            }
        }

        update_enforcer_ground_effect((Battle319280Object3*)this);
        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/**
 * @brief Fade the effect and the attack out when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleExecutioner03Actor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
        dummy_nodes[0] = 0;
        dummy_nodes[1] = 0;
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

/** @brief Store which kind of this enemy it is and find the joints in the new model. */
void BattleExecutioner03Actor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x51:
        variant = 0;
        break;
    case 0x1CE:
        variant = 1;
        break;
    case 0x1CF:
        variant = 2;
        break;
    case 0x1D0:
        variant = 3;
        break;
    case 0x1D1:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
