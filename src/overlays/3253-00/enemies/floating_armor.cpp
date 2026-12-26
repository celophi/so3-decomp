#include "overlays/3253-00/enemies/floating_armor.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/interface/camera_motion.h"

class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;

extern const char D_3E76C0[];
extern u8 D_3E5CB0[];
extern u8 D_3E5CD0[];

struct Battle33CFB0Object2
{
    FieldVec4A unk00;
};

class Battle33CFB0Object4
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

struct Battle33CFB0Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x3C];
    u8 unk90[1];
};

struct Battle33CFB0Object3
{
    float unk00;
    float unk04;
    s32 unk08;
    float unk0c;
};

struct Battle33CFB0Layer
{
    FieldVec4A size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];
};

struct Battle33CFB0Particles
{
    Battle33CFB0Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Raise dust and shake the camera where something hits the ground.
 * @param self Enemy.
 * @param position Place of the hit.
 * @param makes_waves Nonzero to add ring waves.
 * @param dust_size Size of the dust.
 */
void create_ground_slam(Battle33CFB0Object* self, Battle33CFB0Object2* position, s32 makes_waves, float dust_size)
{
    FieldVec4A ground_position;
    FieldVec4A size;
    FieldVec4A end_size;
    Battle33CFB0Particles particles;
    Battle33CFB0Object3 shake_range;
    ground_position = position->unk00;
    ground_position.y = ((Battle33CFB0Object4*)g_battle->app->stage_holder->stage)->func_slot38((s32)&ground_position, 0);
    func_003B7F70((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&ground_position, 0, dust_size);

    if (makes_waves != 0)
    {
        clear_vector((LibVector4*)&size);
        clear_vector((LibVector4*)&end_size);
        particles.layers[0].color = 0xA0FFFFFF;
        particles.layers[0].unk30 = -200.0f;
        particles.layers[0].unk34 = -120.0f;
        particles.layers[0].unk38 = 20.0f;
        particles.layers[0].unk3c = 0;
        size.x = size.y = 400.0f;
        end_size.x = end_size.y = 800.0f;
        particles.layers[1].unk30 = -200.0f;
        particles.layers[1].unk34 = -120.0f;
        particles.layers[1].unk38 = 0.0f;
        particles.layers[1].unk3c = 0;
        particles.layers[1].color = 0x10FFFFFF;
        particles.layers[0].size = size;
        particles.layers[0].end_size = end_size;
        size.x = size.y = 400.0f;
        end_size.x = end_size.y = 400.0f;
        particles.layers[1].size = size;
        particles.layers[1].end_size = end_size;
        particles.position = ground_position;
        particles.unkb0 = 0x24;
        particles.unkb4 = -1;
        particles.unkb8 = 0;
        particles.unkbc = 0;
        (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
    }
    else
    {
        (s32) battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E5CD0, 4, (Battle27BF90Object7*)&ground_position,
                                         (Battle27BF90Object8*)self->unk90, self->unk50, 0, 60.0f);
    }

    shake_range.unk0c = 1.0f;
    shake_range.unk08 = 0;
    shake_range.unk00 = 20.0f;
    shake_range.unk04 = 20.0f;
    start_battle_camera_shake_at(g_battle->app->camera, &shake_range, 0, 15.0f, 0.0f);
}

struct Battle33D180Object5
{
    s32 unk00;
    float unk04;
    float unk08;
    s32 unk0c;
};

struct Battle33D180Object6
{
    u8 unk00[0x10];
};

/** @brief Run skill 1: hit the ground and send out a wave. */
void BattleFloatingArmorActor::update_skill_1()
{
    FieldVec4A joint_position;
    Battle33D180Object5 wave_settings;
    Battle33D180Object6 rotation;
    FieldVec4A angles;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            resident_sound_play_at(g_sound, 0x168, body_joint, 0, 0, 0x7F, -0x2000);
            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
        {
            action_step++;
            LibTransform* joint = (LibTransform*)control_joint3;

            if (joint == 0)
            {
                func_115C20(0xE3, D_3E76C0, 0x18A9A, 0, 0, 0, 0);
            }

            if (!joint->matrix_ready)
            {
                joint->update_transform_matrix();
            }

            joint_position.x = joint->transform.m[0][3];
            joint_position.y = joint->transform.m[1][3];
            joint_position.z = joint->transform.m[2][3];
            joint_position.w = 1.0f;
            set_vector((LibVector4*)&angles, 1.5707964f, 0.0f, 0.0f, 1.0f);
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&angles);
            wave_settings.unk04 = 2.0f;
            wave_settings.unk08 = 15.0f;
            wave_settings.unk00 = 0;
            wave_settings.unk0c = 0;
            battle_enemy_create_flight((Battle27B490Object5*)this, (Battle27B490Object6*)D_3E5CB0, 8.0f, (Battle27B490Object7*)&joint_position,
                                       (Battle27B490Object8*)&rotation, (const FieldVec4A*)&wave_settings, 0);
            create_ground_slam((Battle33CFB0Object*)this, (Battle33CFB0Object2*)&joint_position, 0, 80.0f);
            resident_sound_play_at(g_sound, 0x1D2, (ResidentSoundEmitter*)joint, 0, 0, 0x7F, 0);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack and repeat its sound while it can hit. */
void BattleFloatingArmorActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        action_step++;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            action_step++;
            action_counter2 = 0;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame)
        {
            if (action_counter2 == 0)
            {
                resident_sound_play_at(g_sound, 0x168, body_joint, 0, 0, 0x7F, -0x2000);
            }

            action_counter2 += (s32)g_frame_ticks & 0xFF;
            action_counter2 &= 0xF;
        }
        else
        {
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the attacks: hit the ground. */
void BattleFloatingArmorActor::update_attack()
{
    FieldVec4A joint_position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame < hit_frame))
        {
            resident_sound_play_at(g_sound, 0x168, body_joint, 0, 0, 0x7F, -0x2710);
            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float last_hit_frame = (float)(u32)end_frame;

        if (!(frame2 < last_hit_frame))
        {
            LibTransform* joint = (LibTransform*)control_joint3;

            if (joint == 0)
            {
                func_115C20(0x7C, D_3E76C0, 0x18A9A, 0, 0, 0, 0);
            }

            if (!joint->matrix_ready)
            {
                joint->update_transform_matrix();
            }

            joint_position.x = joint->transform.m[0][3];
            joint_position.y = joint->transform.m[1][3];
            joint_position.z = joint->transform.m[2][3];
            joint_position.w = 1.0f;
            create_ground_slam((Battle33CFB0Object*)this, (Battle33CFB0Object2*)&joint_position, 1, 40.0f);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: when a special attack ends, set the two flags that end an attack, then clear the plan.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleFloatingArmorActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xD)
    {
        flag54b = 1;
        flag54c = 1;
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleFloatingArmorActor::on_model_created()
{
    switch (record->character_id)
    {
    case 100:
        variant = 0;
        break;
    case 0x14E:
        variant = 1;
        break;
    case 0x14F:
        variant = 2;
        break;
    case 0x150:
        variant = 3;
        break;
    case 0x151:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
