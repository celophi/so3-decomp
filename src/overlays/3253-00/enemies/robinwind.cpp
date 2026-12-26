#include "overlays/3253-00/enemies/robinwind.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle323900Object6;
struct Battle323C80Object6;
class Battle323C80Object8;
struct Battle323F00Object6;
class Battle323F00Object8;

extern u8 D_3E58B0[];
extern u8 D_3E6708[];
extern u8 D_3E6710[];
extern FieldVec4A D_3E67A0[];
extern u8 D_3E67B0[];
extern u8 D_3E67C0[];

class Battle323900Object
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

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70(void* object0);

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
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    Battle323900Object6* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x2E];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x39];
    FieldVec4A unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
};

struct Battle323900Object6
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x516];
    u8 unk561;
    u8 unk562[0x61D];
    s32 unkb88;
    u8 unkb8c[0x144];
    u8 unkcc0[8912];
    s32 unk2f90;
    u8 unk2f94[0x2C];
    FieldVec4A unk2fc0;
};

class Battle323900Object2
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

class Battle323900Object3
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

struct Battle323900Object7
{
    s32 unk00;
    s32 unk04;
};

struct Battle323900Size
{
    float unk00;
    float unk04;
    float unk08;
};

struct Battle323900Object5
{
    Battle323900Size unk00;
    u8 unk0c[0xC];
};

extern Battle323900Object5 D_3E6720[];

struct Battle323900Object8
{
    Battle323900Size unk00;
    float unk0c;
    Battle323900Size unk10;
    s32 unk1c;
    float unk20;
    float unk24;
    s32 unk28;
    s32 unk2c;
    u8 unk30[0x10];
};

s32 func_00100E70(u32 size, s32 line, const char* file);

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Subtract one position from another.
 * @param position Position to change.
 * @param other Position to subtract.
 */
static inline void subtract_position(FieldVec4A* position, const FieldVec4A* other)
{
    position->x -= other->x;
    position->y -= other->y;
    position->z -= other->z;
}

/**
 * @brief Set three components of a vector.
 * @param out Vector to fill.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
static inline void set_size(Battle323900Size* out, float x, float y, float z)
{
    out->unk00 = x;
    out->unk04 = y;
    out->unk08 = z;
}

/**
 * @brief Shoot at the aimed place, with a trail.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape.
 * @param unused Unused.
 * @param duration Life time in ticks.
 */
void shoot_robinwind_flight(Battle323900Object6* self, Battle323900Object7* files, float unused, float duration)
{
    Battle323900Object3* muzzle_node;
    void* effect_records;
    Battle323900Object* flight;
    FieldVec4A joint_position;
    FieldVec4A aim_position;
    FieldVec4A rotation;
    Battle323900Object8 trail_settings;
    FieldVec4A aim_position2;
    flight = (Battle323900Object*)new (384, D_3E73F8) BattleGeneralFlightModel;

    if (flight != 0)
    {
        flight->unk174 = self->unkb88;
        flight->unk178 = self;
        ((Battle323900Object2*)&flight->unkd0)->func_slot2C();
        u8 named15 = self->unk561;
        flight->unk198 = 1;
        flight->unk19c = named15;
        set_flight_homing((Battle3C9A30Object*)&flight->unk220, 0, 0, 0.0f);
        flight->unkd8 = 1;
        flight->unkdc = duration;
        flight->unk2b5 = 1;
        flight->unk220 = D_3E67A0[0];
        set_hit_flash((Battle3B4160Object*)&flight->unkd0, 2, 0);
        muzzle_node = (Battle323900Object3*)func_004A0B70(self->unk50, D_3E58B0);

        if (muzzle_node->unk61 == 0)
        {
            muzzle_node->func_slot60();
        }

        joint_position.x = muzzle_node->unk9c;
        joint_position.y = muzzle_node->unkac;
        joint_position.z = muzzle_node->unkbc;
        joint_position.w = 1.0f;
        flight->unk60 = joint_position;
        aim_position = self->unk2fc0;
        subtract_position(&aim_position, &joint_position);
        aim_position2 = aim_position;
        func_004EA000(&aim_position);
        flight->unkf0 = aim_position;
        flight->unk1e2 = 0;
        func_004E8EE0(&rotation, &aim_position);
        effect_records = self->unkcc0;
        flight->unk90 = rotation;
        s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)effect_records, files->unk04);
        s32 record_entry2 = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)effect_records, files->unk04 + 1) - record_entry);
        bool has_failed = 1;

        if (record_entry2 != 0 && flight->func_slot50(battle_get_indexed_entry((BattleIndexedData*)effect_records, files->unk00), record_entry2, 1) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), flight, 1, 2);

            if (slot >= 0)
            {
                flight->unkd0 = 2;
                flight->unkd4 = slot;
                flight->unk1da = 1;
                Battle323900Object5* row = &D_3E6720[self->unk2f90];
                set_size(&trail_settings.unk00, row->unk00.unk00, row->unk00.unk04, row->unk00.unk08);
                trail_settings.unk0c = 96.0f;
                set_size(&trail_settings.unk10, row->unk00.unk00, row->unk00.unk04, row->unk00.unk08);
                trail_settings.unk1c = 0;
                trail_settings.unk20 = 6.0f;
                trail_settings.unk24 = 2.0f;
                trail_settings.unk28 = 6;
                trail_settings.unk2c = 1;
                flight->func_slot70(&trail_settings);
                resident_sound_play_at(g_sound, 0x16B, (ResidentSoundEmitter*)muzzle_node, 0, 0, 0x7F, 0);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            flight->func_slot10();
            func_0013DAA0(0);
        }
    }
}

/**
 * @brief Multiply all four components of a copy of a vector.
 * @param vector Vector to copy.
 * @param scale Factor.
 * @return The scaled copy.
 */
static inline FieldVec4A scale_copy(const FieldVec4A& source, float scale)
{
    FieldVec4A vector = source;
    vector.x *= scale;
    vector.y *= scale;
    vector.z *= scale;
    vector.w *= scale;

    return vector;
}

/**
 * @brief Add the first three components of a vector in place.
 * @param vector Vector to change; keeps its w.
 * @param other Vector to add.
 * @return Copy of the changed vector.
 */
static inline FieldVec4A add_in_place(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x += other.x;
    vector.y += other.y;
    vector.z += other.z;

    return vector;
}

/**
 * @brief Move a position; its w stays.
 * @param position Position to change.
 * @param offset Offset to add.
 * @return Copy of the changed position.
 */
static inline FieldVec4A move_position(FieldVec4A& position, const FieldVec4A& offset)
{
    add_in_place(position, offset);

    return position;
}

struct Battle323C80Matrix
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
};

struct Battle323C80Object6
{
    u8 unk00[0x90];
    Battle323C80Matrix unk90;
};

class Battle323C80Object8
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

/** @brief Run skill 2: attack from the ground at the place of the enemy. */
void BattleRobinwindActor::update_skill_2()
{
    Battle323C80Matrix emitter_rotation;
    FieldVec4A forward;
    FieldVec4A position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, ground_attack.pool, ground_attack.slot, ground_attack.serial) == 0)
        {
            ground_attack.slot = -1;
            ground_attack.serial = -1;
            ground_attack.pool = -1;
            ground_attack.object = 0;
        }

        BattleGeneralAttack* target = ground_attack.object;

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            ground_attack.object = 0;
        }
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        emitter_rotation = ((Battle323C80Object6*)sound_emitter)->unk90;
        clear_vector((LibVector4*)&forward);
        forward.z = 1.0f;
        vu0_dot_matrix_rows(&emitter_rotation, &forward, &forward);
        func_004EA000(&forward);
        BattleState* battle = g_battle;
        position = this->position;
        move_position(position, scale_copy(forward, 400.0f));
        position.y = ((Battle323C80Object8*)battle->app->stage_holder->stage)->func_slot38((s32)&position, 0);
        ground_attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E67C0, 4, (Battle27BF90Object7*)get_position(),
                                                                                (Battle27BF90Object8*)get_rotation(), (s32)model,
                                                                                (Battle27BF90Object9*)&ground_attack.slot, 20.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, ground_attack.pool, ground_attack.slot, ground_attack.serial) == 0)
        {
            ground_attack.slot = -1;
            ground_attack.serial = -1;
            ground_attack.pool = -1;
            ground_attack.object = 0;
        }

        BattleGeneralAttack* attack = ground_attack.object;

        if (is_other_object(attack, 0) != 0)
        {
            start_effect_sequencer(attack, (void*)battle_get_indexed_entry(&effect_records, 30), 0);
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle323F00Matrix
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
};

struct Battle323F00Object6
{
    u8 unk00[0x90];
    Battle323F00Matrix unk90;
};

class Battle323F00Object8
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

/** @brief Run skill 1: attack from the ground 400 units ahead, with a lasting sound. */
void BattleRobinwindActor::update_skill_1()
{
    Battle323F00Matrix emitter_rotation;
    FieldVec4A forward;
    FieldVec4A position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, forward_attack.pool, forward_attack.slot, forward_attack.serial) == 0)
        {
            forward_attack.slot = -1;
            forward_attack.serial = -1;
            forward_attack.pool = -1;
            forward_attack.object = 0;
        }

        BattleGeneralAttack* target = forward_attack.object;

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            forward_attack.object = 0;
        }
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        is_forward_attack_running = 1;
        s32 sound_handle = this->sound_handle;

        if (sound_handle >= 0)
        {
            func_001114E0(D_1B6624, sound_handle, 60);
            this->sound_handle = -1;
        }

        emitter_rotation = ((Battle323F00Object6*)sound_emitter)->unk90;
        clear_vector((LibVector4*)&forward);
        forward.z = 1.0f;
        vu0_dot_matrix_rows(&emitter_rotation, &forward, &forward);
        func_004EA000(&forward);
        BattleState* battle = g_battle;
        position = this->position;
        move_position(position, scale_copy(forward, 400.0f));
        position.y = ((Battle323F00Object8*)battle->app->stage_holder->stage)->func_slot38((s32)&position, 0);
        forward_attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E67B0, 4, (Battle27BF90Object7*)&position,
                                                                                 (Battle27BF90Object8*)get_rotation(), (s32)model,
                                                                                 (Battle27BF90Object9*)&forward_attack.slot, 15.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, forward_attack.pool, forward_attack.slot, forward_attack.serial) == 0)
        {
            forward_attack.slot = -1;
            forward_attack.serial = -1;
            forward_attack.pool = -1;
            forward_attack.object = 0;
        }

        BattleGeneralAttack* attack = forward_attack.object;

        if (is_other_object(attack, 0) != 0)
        {
            start_effect_sequencer(attack, (void*)battle_get_indexed_entry(&effect_records, 0x1D), 0);
            this->sound_handle = resident_sound_play_at(g_sound, 0x1C2, forward_attack.object->sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            is_forward_attack_running = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the attacks: aim at the middle of the target and shoot. */
void BattleRobinwindActor::update_attack()
{
    u8 next_step;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        u8 value570 = action_step;

        switch (value570)
        {
        case 0:
            aim_position = this->target->position;
            aim_position.y -= 0.5f * this->target->height;
            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 12.0f))
            {
                resident_sound_play_at(g_sound, 362, (ResidentSoundEmitter*)left_finger_joint, 0, 0, 0x7F, 0);
                action_step++;
            }

            break;
        case 2:
            BattleActionTiming* target = &action_data[action]->timings[0];
            float result = battle_get_part_frame(&part_set);
            u16 value2 = target->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale) && this->target != 0)
            {
                shoot_robinwind_flight((Battle323900Object6*)this, (Battle323900Object7*)D_3E6708, 0.0f, 700.0f);
                action_step++;
            }

            break;
        }
    }

    u8 action2 = this->action;

    if (action2 == 6)
    {
        u8 step = action_step;

        switch (step)
        {
        case 0:
            aim_position = this->target->position;
            aim_position.y -= 0.5f * this->target->height;
            next_step = action_step + 1;
            action_step = next_step;
            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 60.0f))
            {
                resident_sound_play_at(g_sound, 362, (ResidentSoundEmitter*)left_finger_joint, 0, 0, 0x7F, 0);
                next_step = action_step + 1;
                action_step = next_step;
                break;
            }

            break;
        case 2:
            BattleActionTiming* timing = &action_data[action2]->timings[0];
            float frame = battle_get_part_frame(&part_set);
            u16 start_frame = timing->start_frame;
            float hit_frame = (float)(u32)start_frame;

            if (!(frame < hit_frame))
            {
                shoot_robinwind_flight((Battle323900Object6*)this, (Battle323900Object7*)D_3E6710, 0.0f, 700.0f);
                next_step = action_step + 1;
                action_step = next_step;
                break;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the attack of a skill.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleRobinwindActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xC)
    {
        BattleGeneralAttack* target = ground_attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            ground_attack.object = 0;
        }

        if (is_forward_attack_running != 0)
        {
            BattleGeneralAttack* attack = forward_attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->is_fading = 1;
                attack->fade_rate = 0.035714287f;
                forward_attack.object = 0;
            }
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Update the enemy and stop the sound of skill 1 when its attack is gone. */
void BattleRobinwindActor::update()
{
    if (flag546 != 0)
    {
        if (g_battle->status->pause_flags == 0 && g_battle->status->phase < 9 && sound_handle >= 0)
        {
            if (is_equal((s32)forward_attack.get(), 0))
            {
                resident_sound_stop(g_sound, sound_handle, 30);
                sound_handle = -1;
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Pick the variant from the character number and clear the attacks. */
void BattleRobinwindActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x38:
        variant = 0;
        break;
    case 0x16A:
        variant = 1;
        break;
    case 0x16B:
        variant = 2;
        break;
    case 0x16C:
        variant = 3;
        break;
    case 0x16D:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
