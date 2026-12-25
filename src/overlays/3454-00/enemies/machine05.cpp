#include "overlays/3454-00/enemies/machine05.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle270480Object4;
class Battle3318B0Object4;
class Battle331CD0Object3;
class Battle332200Object3;
class Battle3325D0Object10;
class Battle332A10Object5;
struct Battle333280Object2;
struct Battle333280Object3;
struct Battle333280Object6;
struct Battle3334A0Object5;
struct Battle333C10Object2;
class Battle333C10Object3;
class Battle333C10Object4;
struct Battle334570Object2;
struct Battle334570Object3;
struct Battle334570Object6;
struct Battle334790Object6;
class Battle335A80Object3;
struct Battle336000Object3;
struct Battle336000Object4;
struct Battle3368F0Object;
struct Battle39FAD0Object7;
struct Battle3B41F0Object2;

extern u8 D_3E24F0[];
extern u8 D_3E2500[];
extern u8 D_3E2510[];
extern u8 D_3E2520[];
extern u8 D_3E2530[];
extern u8 D_3E2540[];
extern u8 D_3E2550[];
extern u8 D_3E2560[];
extern u8 D_3E2580[];
extern u8 D_3E2590[];
extern u8 D_3E25A0[];
extern u8 D_3E25B0[];
extern u8 D_3E25C0[];
extern u8 D_3E3DA0[];

float func_004CCBE0(void* object0, void* object1);

class Battle3318B0Object4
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
};

float func_004CE4C0(void* object0, const void* object1);

/** @brief Run skill 3: rise, fire four shots and land. */
void BattleMachine05Actor::update_skill_3()
{
    float marker;
    FieldVec4A next_position;
    FieldVec4A muzzle_position;
    FieldVec4A rotation;
    FieldVec4A next_position2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    s32 step = action_step;

    switch (step)
    {
    case 0:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            action_step++;
            this->move_time = 0.0f;
            move_end = move_start = this->position;
            move_end.y -= 400.0f;
        }

        break;
    case 1:
        float move_time = this->move_time;
        float rise_progress = 0.04f * move_time;

        if (!(rise_progress < 1.0f))
        {
            action_step = step + 1;
            clear_vector((LibVector4*)&velocity);
            velocity.w = 1.0f;
        }
        else
        {
            this->move_time = move_time + D_1B6688;
            void* operand1065_0 = &next_position;
            vu0_blend_xyzw(operand1065_0, &move_start, &move_end, rise_progress);
            const FieldVec4A* origin = &this->position;
            subtract_xyz(&velocity, &next_position, origin);
        }

        break;
    case 2:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            action_step++;
            this->move_time = 0.0f;
            Battle3318B0Object4* joint = (Battle3318B0Object4*)control_joint3;

            if (joint->unk61 == 0)
            {
                joint->func_slot60();
            }

            muzzle_position = func_004DA6F0(joint);
            s32 i = 0;

            while (i < 4)
            {
                func_004CE4C0(&rotation, &FieldVec4A(-0.9599311f, -1.0471976f + 0.6981317f * i, 0.0f, 1.0f));
                vu0_quaternion_multiply_assign((FieldVec4B*)&rotation, (FieldVec4B*)&this->rotation);
                battle_enemy_create_flight((Battle27B490Object5*)this, (Battle27B490Object6*)D_3E2560, 700.0f, (Battle27B490Object7*)&muzzle_position,
                                           (Battle27B490Object8*)&rotation, (const FieldVec4A*)D_3E2580, 0);
                i++;
            }

            resident_sound_play_at(g_sound, 0x1A9, (ResidentSoundEmitter*)joint, 0, 0, 90, -0x7D0);
        }

        break;
    case 3:
        float move_time2 = this->move_time;
        float fall_progress = 0.028571429f * move_time2;

        if (!(fall_progress < 1.0f))
        {
            action_step = step + 1;
            clear_vector((LibVector4*)&velocity);
            velocity.w = 1.0f;
        }
        else
        {
            this->move_time = move_time2 + D_1B6688;
            void* operand3156_0 = &next_position2;
            vu0_blend_xyzw(operand3156_0, &move_end, &move_start, fall_progress);
            const FieldVec4A* origin = &this->position;
            subtract_xyz(&velocity, &next_position2, origin);
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle331CD0Object3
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
    u8 unk62[0x2E];
    u8 unk90[1];

    u8* get_unk90()
    {
    return unk90;
    }
};

struct Battle331CD0Object7
{
    u8 unk00[0x10];
};

/** @brief Run skill 2: rise, fire along a sweep and land. */
void BattleMachine05Actor::update_skill_2()
{
    float marker;
    FieldVec4A next_position;
    FieldVec4A muzzle_position;
    FieldVec4A rotation;
    Battle331CD0Object7 shot_rotation;
    FieldVec4A shot_position;
    FieldVec4A next_position2;
    FieldVec4A unused;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    s32 step = action_step;

    switch (step)
    {
    case 0:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            action_step++;
            this->move_time = 0.0f;
            move_end = move_start = this->position;
            move_end.y -= 400.0f;
        }

        break;
    case 1:
        float move_time = this->move_time;
        float rise_progress = 0.04f * move_time;

        if (!(rise_progress < 1.0f))
        {
            action_step = step + 1;
            clear_vector((LibVector4*)&velocity);
            velocity.w = 1.0f;
        }
        else
        {
            this->move_time = move_time + D_1B6688;
            void* operand1110_0 = &next_position;
            vu0_blend_xyzw(operand1110_0, &move_start, &move_end, rise_progress);
            const FieldVec4A* origin = &this->position;
            velocity.x = next_position.x - origin->x;
            velocity.y = next_position.y - origin->y;
            velocity.z = next_position.z - origin->z;
            velocity.w = next_position.w;
        }

        break;
    case 2:
        Battle331CD0Object3* joint = (Battle331CD0Object3*)control_joint3;

        if (joint->unk61 == 0)
        {
            joint->func_slot60();
        }

        muzzle_position = func_004DA6F0(joint);
        func_004CBAC0(&rotation, joint->get_unk90());
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        float frame = battle_get_part_frame((BattlePartSet*)part_set.parts);

        if (!(frame < (float)(u32)timing->start_frame))
        {
            float last_shot_frame = this->last_shot_frame;
            s32 i = 0;
            float end_frame = (float)(u32)timing->end_frame;
            end_frame = ee_min(frame, end_frame);

            while (last_shot_frame < end_frame)
            {
                if (!(last_shot_frame <= (float)(u32)timing->start_frame - 1.0f))
                {
                    float blend = (frame - last_shot_frame) / (frame - this->last_shot_frame);
                    func_004CD3A0(&shot_rotation, &rotation, &last_muzzle_rotation, blend);
                    vu0_begin_weighted_sum_xyz(&last_muzzle_position, &muzzle_position, blend, 1.0f - blend);
                    vu0_end_weighted_sum_xyz(&shot_position);
                    shoot_enemy_projectile(this, 0x1C, (Battle27B1F0Object3*)D_3E25C0, &shot_position, (Battle27B1F0Object4*)&shot_rotation, 0x12, 0);
                    last_shot_frame += 0.25f;
                }
                else
                {
                    last_shot_frame += 1.0f;
                }

                i++;

                if (i > 0x10)
                {
                    break;
                }
            }

            this->last_shot_frame = last_shot_frame;
            resident_sound_play_at(g_sound, 0x1A7, (ResidentSoundEmitter*)joint, 0, 0, 0x7F, -0xDAC);
        }
        else
        {
            this->last_shot_frame = frame;
        }

        last_muzzle_rotation = rotation;
        last_muzzle_position = muzzle_position;

        if (!(frame < (float)(u32)timing->end_frame))
        {
            action_step++;
            this->move_time = 0.0f;
        }

        break;
    case 3:
        float move_time2 = this->move_time;
        float fall_progress = 0.028571429f * move_time2;

        if (!(fall_progress < 1.0f))
        {
            action_step = step + 1;
            clear_vector((LibVector4*)&velocity);
            velocity.w = 1.0f;
        }
        else
        {
            this->move_time = move_time2 + D_1B6688;
            void* operand4271_0 = &next_position2;
            vu0_blend_xyzw(operand4271_0, &move_end, &move_start, fall_progress);
            const FieldVec4A* origin = &this->position;
            velocity.x = next_position2.x - origin->x;
            velocity.y = next_position2.y - origin->y;
            velocity.z = next_position2.z - origin->z;
            velocity.w = next_position2.w;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle332200Object3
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
    u8 unk62[0x2E];
    u8 unk90[1];
};

struct Battle332200Object5
{
    u8 unk00[0x10];
};

/** @brief Run skill 1: dash at the target until something is in the way. */
void BattleMachine05Actor::update_skill_1()
{
    float marker;
    FieldVec4A position;
    Battle332200Object5 rotation;
    FieldVec4A charge_direction;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        this->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E25A0, 4, (Battle27BF90Object7*)&this->position,
                                                                               (Battle27BF90Object8*)&this->rotation, (s32)model,
                                                                               (Battle27BF90Object9*)&this->attack.slot, 10.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        BattleGeneralAttack* attack = this->attack.object;

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E3860);
        }

        break;
    case 1:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            set_motion_repeat((BattlePartSet*)part_set.parts, 1);
            action_step++;
            move_start = this->position;
            move_end = this->target->position;
            this->charge_direction.x = move_end.x - move_start.x;
            this->charge_direction.y = move_end.y - move_start.y;
            this->charge_direction.z = move_end.z - move_start.z;
            this->charge_direction.w = move_end.w;
            func_004CF5E0(&this->charge_direction);
            float hit_distance = cast_battle_ray(&move_start, &this->charge_direction, &move_end, 0, 0, 1, 400.0f, 100.0f);

            if (!(hit_distance < 0.0f))
            {
                charge_time = 0.02f * hit_distance;
            }
            else
            {
                charge_time = 8.0f;
            }

            this->move_time = 0.0f;
        }

        faces_target = 1;
        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 30.0f))
        {
            action_step++;
            Battle332200Object3* body_joint = (Battle332200Object3*)this->body_joint;

            if (body_joint->unk61 == 0)
            {
                body_joint->func_slot60();
            }

            position = func_004DA6F0(body_joint);
            func_004CBAC0(&rotation, body_joint->unk90);
            create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E25B0, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation, (s32)model, 0,
                                      0.0f);
            resident_sound_play_at(g_sound, 0x211, (ResidentSoundEmitter*)body_joint, 0, 0, 100, 0x3E8);
        }
    case 3:
        float move_time = this->move_time;

        if (!(move_time < charge_time))
        {
            action_step++;
            set_motion_repeat((BattlePartSet*)part_set.parts, 0);
            clear_vector((LibVector4*)&velocity);
            velocity.w = 1.0f;
        }
        else
        {
            charge_direction = this->charge_direction;
            scale_vector(charge_direction, 50.0f);
            charge_direction.w = 1.0f;
            velocity = charge_direction;
        }

        this->move_time = move_time + D_1B6688;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            this->attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle3325D0Object10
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

    virtual float func_slot38(s32 value0, s32 value1);
};

/** @brief Run the special attack: rise high, attack the ground below and land. */
void BattleMachine05Actor::update_special_attack_1()
{
    float marker;
    FieldVec4A next_position;
    FieldVec4A position;
    FieldVec4A next_position2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            action_step++;
            move_end = move_start = this->position;
            move_end.y = ((Battle3325D0Object10*)g_battle->app->stage_holder->stage)->func_slot38((s32)&move_end, 0) - 1000.0f;
            this->move_time = 0.0f;
        }

        break;
    case 1:
        float move_time = this->move_time;
        float rise_progress = 0.04f * move_time;

        if (!(rise_progress < 1.0f))
        {
            action_step = step + 1;
            clear_vector((LibVector4*)&velocity);
            velocity.w = 1.0f;
        }
        else
        {
            this->move_time = move_time + D_1B6688;
            void* operand1077_0 = &next_position;
            vu0_blend_xyzw(operand1077_0, &move_start, &move_end, rise_progress);
            FieldVec4A* origin = &this->position;
            velocity.x = next_position.x - origin->x;
            velocity.y = next_position.y - origin->y;
            velocity.z = next_position.z - origin->z;
            velocity.w = next_position.w;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 59.0f))
        {
            action_step++;
            this->move_time = 0.0f;
            BattleState* battle = g_battle;
            position = this->position;
            battle_sample_ground_height((BattleStage*)(Battle3325D0Object10*)battle->app->stage_holder->stage, &position, (Battle265660Object3*)&position.y);
            attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2590, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)get_rotation(), (s32)model, (Battle27BF90Object9*)&attack.slot, 10.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, attack.pool, attack.slot, attack.serial) == 0)
            {
                attack.slot = -1;
                attack.serial = -1;
                attack.pool = -1;
                attack.object = 0;
            }

            void* created = attack.object;

            if (is_other_object(created, 0) != 0)
            {
                BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);
                add_attack_window((Battle3C8390Object2*)created, 8, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
                void* effect = attack.object;
                start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry(&effect_records, 0x1F), 0);
            }
        }

        break;
    case 3:
        float move_time2 = this->move_time;
        float fall_progress = 0.033333335f * move_time2;

        if (!(fall_progress < 1.0f))
        {
            action_step = step + 1;
            clear_vector((LibVector4*)&velocity);
            velocity.w = 1.0f;
        }
        else
        {
            this->move_time = move_time2 + D_1B6688;
            void* operand3351_0 = &next_position2;
            vu0_blend_xyzw(operand3351_0, &move_end, &move_start, fall_progress);
            FieldVec4A* origin = &this->position;
            velocity.x = next_position2.x - origin->x;
            velocity.y = next_position2.y - origin->y;
            velocity.z = next_position2.z - origin->z;
            velocity.w = next_position2.w;
            move_start.x = origin->x;
            move_start.z = origin->z;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle332A10Object5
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
};

struct Battle332A10Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

float func_004CE4C0(void* object0, const void* object1);

/** @brief Run the attacks: a dash, or one shot from above. */
void BattleMachine05Actor::update_attack()
{
    float marker;
    float marker2;
    FieldVec4A charge_velocity;
    FieldVec4A next_position;
    FieldVec4A muzzle_position;
    FieldVec4A rotation;
    FieldVec4A next_position2;
    FieldVec4A unused;
    FieldVec4A unused2;
    Battle332A10Object8 unused3;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    if (this->action == 0)
    {
        switch (action_step)
        {
        case 0:
            get_motion_marker((BattlePartSet*)part_set.parts, &marker);

            if (!(marker < 1.0f))
            {
                set_motion_repeat((BattlePartSet*)part_set.parts, 1);
                action_step++;
                move_start = this->position;
                move_end = this->target->position;
                charge_direction.x = move_end.x - move_start.x;
                charge_direction.y = move_end.y - move_start.y;
                charge_direction.z = move_end.z - move_start.z;
                charge_direction.w = move_end.w;
                func_004CF5E0(&charge_direction.x);
                float hit_distance = cast_battle_ray(&move_start, &charge_direction.x, &move_end, 0, 0, 1, 400.0f, 100.0f);

                if (!(hit_distance < 0.0f))
                {
                    charge_time = 0.02f * hit_distance;
                }
                else
                {
                    charge_time = 8.0f;
                }

                this->move_time = 0.0f;
            }

            faces_target = 1;
            break;
        case 1:
            float value2fd0 = this->move_time;

            if (!(value2fd0 < charge_time))
            {
                action_step = 100;
                set_motion_repeat((BattlePartSet*)part_set.parts, 0);
                clear_vector((LibVector4*)&velocity);
                velocity.w = 1.0f;
            }
            else
            {
                charge_velocity = *(FieldVec4A*)&charge_direction.x;
                scale_vector(charge_velocity, 50.0f);
                charge_velocity.w = 1.0f;
                velocity = charge_velocity;
            }

            this->move_time = value2fd0 + D_1B6688;
            break;
        }
    }

    s32 action = this->action;

    if (action == 6)
    {
        s32 step = action_step;

        switch (step)
        {
        case 0:
            get_motion_marker((BattlePartSet*)part_set.parts, &marker2);

            if (!(marker2 < 1.0f))
            {
                action_step++;
                this->move_time = 0.0f;
                move_end = move_start = this->position;
                move_end.y -= 400.0f;
            }

            break;
        case 1:
            float move_time = this->move_time;
            float rise_progress = 0.04f * move_time;

            if (!(rise_progress < 1.0f))
            {
                action_step = step + 1;
                clear_vector((LibVector4*)&velocity);
                velocity.w = 1.0f;
            }
            else
            {
                this->move_time = move_time + D_1B6688;
                void* operand3476_0 = &next_position;
                vu0_blend_xyzw(operand3476_0, &move_start, &move_end, rise_progress);
                FieldVec4A* origin = &this->position;
                velocity.x = next_position.x - origin->x;
                velocity.y = next_position.y - origin->y;
                velocity.z = next_position.z - origin->z;
                velocity.w = next_position.w;
            }

            break;
        case 2:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                action_step++;
                this->move_time = 0.0f;
                Battle332A10Object5* joint = (Battle332A10Object5*)control_joint3;

                if (joint->unk61 == 0)
                {
                    joint->func_slot60();
                }

                muzzle_position = func_004DA6F0(joint);
                func_004CE4C0(&rotation, &FieldVec4A(-0.9599311f, 0.0f, 0.0f, 1.0f));

                vu0_quaternion_multiply_assign((FieldVec4B*)&rotation, (FieldVec4B*)&this->rotation);
                battle_enemy_create_flight((Battle27B490Object5*)this, (Battle27B490Object6*)D_3E2560, 700.0f, (Battle27B490Object7*)&muzzle_position,
                                           (Battle27B490Object8*)&rotation, (const FieldVec4A*)D_3E2580, 0);
                resident_sound_play_at(g_sound, 0x1A9, (ResidentSoundEmitter*)joint, 0, 0, 80, -0x7D0);
            }

            break;
        case 3:
            float move_time2 = this->move_time;
            float fall_progress = 0.028571429f * move_time2;

            if (!(fall_progress < 1.0f))
            {
                action_step = step + 1;
                clear_vector((LibVector4*)&velocity);
                velocity.w = 1.0f;
            }
            else
            {
                this->move_time = move_time2 + D_1B6688;
                void* operand5658_0 = &next_position2;
                vu0_blend_xyzw(operand5658_0, &move_end, &move_start, fall_progress);
                FieldVec4A* origin = &this->position;
                velocity.x = next_position2.x - origin->x;
                velocity.y = next_position2.y - origin->y;
                velocity.z = next_position2.z - origin->z;
                velocity.w = next_position2.w;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the attack.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleMachine05Actor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* target = attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

float func_004CE4C0(void* object0, const void* object1);

/** @brief Turn the machine to its target once when asked to. */
void BattleMachine05Actor::update()
{

    if (unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8 && faces_target != 0)
        {
            FieldVec4A position = this->position;
            FieldVec4A target_position = this->target->position;
            float x = target_position.x - position.x;
            float z = target_position.z - position.z;
            FieldVec4A rotation;
            FieldVec4A rotation2;
            FieldVec4A angles;
            func_004CDA40(&angles, &this->rotation);
            rotation = angles;
            rotation.y = 1.5707964f - func_00142148(z, x);
            rotation.w = 1.0f;

            if (!(rotation.y < 3.1415927f))
            {
                rotation.y -= 6.2831855f;
            }

            func_004CE4C0(&rotation2, (const void*)&rotation);
            this->rotation = rotation2;
            faces_target = 0;
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Pick the variant from the character number. */
void BattleMachine05Actor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x49:
        variant = 0;
        break;
    case 430:
        variant = 1;
        break;
    case 0x1AF:
        variant = 2;
        break;
    case 0x1B0:
        variant = 3;
        break;
    case 0x1B1:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
