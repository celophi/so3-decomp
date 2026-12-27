#include "overlays/3253-00/enemies/enemy_albel.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/dash_effect.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/skills/kuhazan.h"
#include "overlays/3253-00/system/battle_setup.h"

extern const char g_enemy_albel_charge_effect_text[];
extern const char g_kuhazan_smoke_text_2[];
extern const char g_enemy_albel_attack_low_long_text[];

class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class BattleEnemyActor;
struct BattleIndexedDataBlock;
struct BattleMotionPlayer;

class BattleActor;

#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/elastic_line_object.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector.h"

struct Battle290590Object3;

/**
 * @brief Remember that an attack hit, and whether it hit the target.
 * @param hit_actor Actor that was hit.
 */
void BattleEnemyAlbelActor::record_damage_dealt(void* hit_actor, s32, s32, s32, s32, u8)
{
    has_hit = 1;

    if ((BattleActor*)hit_actor == target)
    {
        has_hit_target = 1;
    }
}

struct Battle36DCC0Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

/**
 * @brief Create the effect that surrounds Albel during his dash skill.
 */
void BattleEnemyAlbelActor::create_enemy_albel_dash_effect()
{
    BattleIndexedData resource;
    FieldVec4A position;
    FieldVec4A distance;
    FieldVec4A direction;
    Battle36DCC0Object5 color;
    BattleDashEffect* effect = new (967, g_enemy_albel_cpp_name) BattleDashEffect;

    if (effect != 0)
    {
        effect->set_actors(this, this);
        s32 action = this->action;
        effect->set_attack(1, action);
        effect->rotation = rotation;
        float center_offset = -0.5f * height;
        position = this->position;
        position.y += center_offset;
        distance.x = 30.0f;
        distance.y = 0.0f;
        distance.z = 30.0f;
        distance.w = 0.0f;
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
        effect->direction = direction;
        effect->takes_rotation_direction = 0;
        *(FieldVec4A*)&effect->offset_x = distance;
        effect->has_offset = 1;
        position.x += direction.x * distance.x;
        position.y += distance.y;
        position.z += direction.z * distance.z;
        effect->position = position;
        set_indexed_data(&resource, (BattleIndexedDataBlock*)g_battle->status->common_file);
        bool has_failed = 1;

        if (effect->load((void*)battle_get_indexed_entry(&resource, 0xB), battle_get_indexed_entry(&resource, 0xC), 0,
                         0) &
            0xFF)
        {
            s32 slot;
            BattleEffectManager* effects = g_battle->app->effects;
            slot = effects->add(effect, 1, 2);

            if (slot >= 0)
            {
                color.unk00 = 0x3EB33333;
                color.unk04 = 0x3DE147AE;
                color.unk08 = 0x3F147AE1;
                color.unk0c = 1.0f;
                battle_effect_body_set_color((Battle270810Object6*)effect, (const FieldVec4A*)&color);
                effect->ends_itself = 1;
                effect->waits_for_particles = 1;
                effect->set_range(1, 2.0f);
                effect->pool = 2;
                effect->slot = slot;
                effect->hit_interval = 60.0f;
                has_failed = 0;
                dash_effect.pool = 2;
                dash_effect.slot = slot;
                dash_effect.serial = effects->get_serial(2, slot);
            }
        }

        if (has_failed)
        {
            effect->destroy();
            effect = 0;
            FlushCache(0);
        }
    }

    dash_effect.object = effect;
}

/**
 * @brief Let the effect around the dash fade, if it still exists, and forget it.
 * @param self Albel who dashes.
 */
static inline void stop_dash_effect(BattleEnemyAlbelActor* self)
{
    BattleDashEffect* effect = self->dash_effect.object;

    if (effect != 0)
    {
        bool is_registered = self->dash_effect.is_registered();

        if (is_registered)
        {
            effect->is_fading = 1;
            effect->fade_rate = 0.035714287f;
            effect->is_stopped = 1;
        }

        self->dash_effect.clear();
    }
}

/** @brief Run skill 2: dash forward inside an effect until something blocks the way or 25 ticks are over. */
void BattleEnemyAlbelActor::update_skill_2()
{
    FieldVec4A velocity;
    FieldVec4A end_velocity;
    FieldVec4A dash_velocity;

    switch (action_step)
    {
    case 0:
        motion_player.set_hold(1);
        action_step++;
        break;
    case 1:
        if (motion_player.is_held() != 0)
        {
            action_step++;
            action_timer = 0.0f;
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&velocity);
            velocity.x *= 50.0f;
            velocity.y = 0.0f;
            velocity.z *= 50.0f;
            velocity.w = 1.0f;
            knock_back_actor((BattleActor*)this, &velocity, 0, 1);
            create_enemy_albel_dash_effect();

            if (dash_effect.object == 0)
            {
                battle_show_debug_text(new (903, g_enemy_albel_cpp_name) BattleDebugText, g_enemy_albel_charge_effect_text);
            }
        }

        break;
    case 2:
        func_003B7F70((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&position, 2, radius);
        action_timer += g_frame_ticks;
        float speed_x = ee_abs(this->velocity.x);
        float speed_z = ee_abs(this->velocity.z);

        if ((speed_x < 20.0f && speed_z < 20.0f && is_on_ground != 0) || is_blocked != 0 || !(action_timer < 25.0f))
        {
            motion_player.skip_movement();
            motion_player.set_frame(23.0f);
            motion_player.set_hold(0);
            motion_player.resume();
            stop_dash_effect(this);
            action_step++;

            if (!(action_timer < 25.0f))
            {
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&end_velocity);
                end_velocity.x *= 25.0f;
                end_velocity.y = 0.0f;
                end_velocity.z *= 25.0f;
                end_velocity.w = 1.0f;
                knock_back_actor((BattleActor*)this, &end_velocity, 0, 1);
            }
        }
        else
        {
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&dash_velocity);
            dash_velocity.x *= 50.0f;
            dash_velocity.y = 0.0f;
            dash_velocity.z *= 50.0f;
            dash_velocity.w = 1.0f;
            knock_back_actor((BattleActor*)this, &dash_velocity, 0, 1);
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

/** @brief Run skill 1: turn to the target and fire a shot from the hand with an effect. */
void BattleEnemyAlbelActor::update_skill_1()
{
    float marker;
    FieldVec4A start;
    FieldVec4A rotation;
    FieldVec4A direction;
    FieldVec4A angles;

    switch (action_step)
    {
    case 0:
        action_step++;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, 0x1D));

        if (this->sequencer == 0)
        {
            battle_show_debug_text(new (746, g_enemy_albel_cpp_name) BattleDebugText, g_kuhazan_sequencer_text_2);
        }

        break;
    case 1:
        if (!(motion_player.get_frame() < 40.0f))
        {
            turn_to_actor(this->target, 0.1f);
            action_step++;
        }

        break;
    case 2:
        motion_player.get_marker(&marker);

        if (!(marker < 1.0f))
        {
            LibTransform* node = (LibTransform*)control_joint2;

            if (node == 0)
            {
                debug_report_error(770, g_enemy_albel_cpp_name, 0x18A88, 0, 0, 0, 0);
            }

            if (!node->matrix_ready)
            {
                node->update_transform_matrix();
            }

            BattleIndexedData* records = &effect_records;
            start.x = node->transform.m[0][3];
            start.y = node->transform.m[1][3];
            start.z = node->transform.m[2][3];
            start.w = 1.0f;
            rotation = this->rotation;
            BattleEffect* smoke = new (784, g_enemy_albel_cpp_name) BattleEffect;

            if (smoke != 0)
            {
                smoke->position = start;
                smoke->rotation = rotation;
                smoke->unk458[0] = 0;

                if (smoke->load((void*)battle_get_indexed_entry(records, 0x1B), battle_get_indexed_entry(records, 0x1C), 0, 0) & 0xFF)
                {
                    s32 slot = g_battle->app->effects->add(smoke, 1, 2);

                    if (slot >= 0)
                    {
                        ((BattleGeneralAttack*)smoke)->start_effect_sequencer((void*)battle_get_indexed_entry(records, 0x1E), 0);
                        smoke->ends_itself = 1;
                        smoke->set_range(3, 0.0f);
                        smoke->pool = 2;
                        smoke->slot = slot;
                        smoke->waits_for_particles = 1;
                    }
                    else
                    {
                        delete smoke;
                        smoke = 0;
                        FlushCache(0);
                    }
                }
                else
                {
                    delete smoke;
                    smoke = 0;
                    FlushCache(0);
                }
            }

            if (smoke == 0)
            {
                battle_show_debug_text(new (811, g_enemy_albel_cpp_name) BattleDebugText, g_kuhazan_smoke_text_2);
            }

            BattleKuhazanEffect* shot = new (814, g_enemy_albel_cpp_name) BattleKuhazanEffect;

            if (shot != 0)
            {
                shot->set_actors(this->target, this);
                s32 action = this->action;
                shot->set_attack(1, action);
                shot->position = start;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
                turn_direction_by_yaw_pitch(&start, &this->target->position, (FieldVec4A*)&direction, 0.05235988f, 0.0f);
                shot->direction = direction;
                shot->takes_rotation_direction = 0;
                clear_vector((LibVector4*)&angles);
                lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)&shot->rotation, (const float*)&angles);
                s32 data_start = battle_get_indexed_entry(records, 0x1A);
                s32 data = battle_copy_aligned(data_start, battle_get_indexed_entry(records, 0x1B) - data_start);
                bool has_failed = 1;

                if (data != 0 && shot->load((void*)battle_get_indexed_entry(records, 0x19), data, 1) & 0xFF)
                {
                    s32 slot = g_battle->app->effects->add(shot, 1, 2);

                    if (slot >= 0)
                    {
                        ((BattleFireBoltEffect*)shot)->start_model_effect_sequencer((void*)battle_get_indexed_entry(records, 0x1F), 0);
                        has_failed = 0;
                        shot->pool = 2;
                        shot->slot = slot;
                    }
                }

                if (has_failed)
                {
                    shot->destroy();
                    shot = 0;
                    FlushCache(0);
                }
            }

            if (shot == 0)
            {
                battle_show_debug_text(new (855, g_enemy_albel_cpp_name) BattleDebugText, g_kuhazan_object_text_2);
            }

            action_step++;
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* sequencer = this->sequencer;

            release_sequencer(3);
        }

        break;
    }
}

/**
 * @brief Run the side step that starts attack 6. Albel cannot be hit while it lasts.
 * @return One when it is over, otherwise zero.
 */
s32 BattleEnemyAlbelActor::update_enemy_albel_side_step()
{
    float marker;

    switch (action_step)
    {
    case 0:
        part_index = -1;
        set_motion(side_step_motion, 0.0f, 0, 0);

        if (brief_invincibility_timer < 15.0f)
        {
            brief_invincibility_timer = 15.0f;
        }

        if (!(0.0625f * record->scaled_fury < 100.0f))
        {
            use_fury(1.0f);
        }

        s32 emitter = (s32)sound_emitter;
        resident_sound_play_at(g_sound, 0x11C, (LibTransform*)emitter, 0, 0, 0x68, 0x5DC);
        action_step++;
    case 1:
        motion_player.get_marker(&marker);

        if (!(marker < 1.0f))
        {
            knock_back_actor((BattleActor*)this, &dodge_velocity, 0, 1);
            set_fall_motion_speed();
            motion_speed = reaction_motion_speed;
            action_step++;
        }

        break;
    case 2:
        float speed_x = ee_abs(velocity.x);
        float speed_z = ee_abs(velocity.z);

        if (speed_x <= 1.0f && speed_z <= 1.0f && (is_on_ground != 0 || is_blocked != 0))
        {
            motion_speed = 1.0f;
            action_step++;
        }

        break;
    case 3:
        return 1;
    }

    return 0;
}

/**
 * @brief Find out on which side of an actor there is more room.
 * @param actor Actor in the middle.
 * @param side_direction Receives the direction of the chosen side, or null.
 * @param angle Angle between the actor's facing and each side.
 * @return One or zero for the chosen side.
 */
s32 choose_open_side(void* actor, void* side_direction, float angle)
{
    FieldVec4A start;
    FieldVec4A facing;
    FieldVec4A right;
    FieldVec4A left;
    FieldVec4A reference;
    FieldVec4A sine_cosine;
    FieldVec4A hit_point;
    s32 side;
    BattleActor* self = (BattleActor*)actor;
    FieldVec4A* chosen = (FieldVec4A*)side_direction;
    start = self->position;
    start.y -= 0.25f * self->height;
    ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&facing);
    clear_vector((LibVector4*)&reference);
    float facing_angle = battle_get_angle_between(&reference, &facing, 0);
    lib_compute_sine_cosine_pair_degree9(facing_angle - angle, (LibVector4*)&sine_cosine);
    clear_vector((LibVector4*)&right);
    right.x = sine_cosine.z;
    right.z = sine_cosine.w;
    lib_normalize_vector3((float*)&right);
    lib_compute_sine_cosine_pair_degree9(facing_angle + angle, (LibVector4*)&sine_cosine);
    clear_vector((LibVector4*)&left);
    left.x = sine_cosine.z;
    left.z = sine_cosine.w;
    lib_normalize_vector3((float*)&left);
    g_ground_test_radius = 5.0f;
    float right_distance = cast_battle_ray(&start, &right, &hit_point, 1, self, 1, 500.0f, 100.0f);
    float left_distance = cast_battle_ray(&start, &left, &hit_point, 1, self, 1, 500.0f, 100.0f);
    g_ground_test_radius = 0.0f;

    if (right_distance == -1.0f && left_distance == -1.0f)
    {
        if ((resident_next_random_word() & 0xFF) < 0x80)
        {
            side = 1;
        }
        else
        {
            side = 0;
        }
    }
    else if (right_distance == -1.0f)
    {
        side = 1;
    }
    else if (left_distance == -1.0f)
    {
        side = 0;
    }
    else if (right_distance >= left_distance)
    {
        side = 1;
    }
    else
    {
        side = 0;
    }

    if (chosen != 0)
    {
        if (side == 0)
        {
            *chosen = left;
        }
        else
        {
            *chosen = right;
        }
    }

    return side;
}

struct Battle36E800Object2
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct Battle36E800Object3
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

/**
 * @brief Run attack 7: rush at the target in up to eight zigzag moves until it is hit.
 * @return One when it is over, otherwise zero.
 */
u8 BattleEnemyAlbelActor::update_enemy_albel_zigzag_attack()
{
    FieldVec4A old_position;
    FieldVec4A to_target;
    FieldVec4A forward;
    Battle36E800Object2 turned_direction;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A old_position2;
    FieldVec4A to_target2;
    FieldVec4A forward2;
    Battle36E800Object3 turned_direction2;
    FieldVec4A direction2;
    FieldVec4A angles2;

    switch (action_step)
    {
    case 0:
        action_counter2 = 0;

        if (choose_open_side(this, 0, 0.7853982f) == 0)
        {
            motion_player.set_frame(0.0f);
            action_step = 1;
        }
        else
        {
            motion_player.set_frame(24.0f);
            action_step = 2;
        }

        has_hit_target = 0;
        motion_player.set_hold(1);
        break;
    case 1:
        if (motion_player.is_held() != 0)
        {
            old_position = position;
            float distance = vector_distance(&old_position, &last_position);
            u32 one = 1;
            s32 stops = one & 0xFF;
            motion_player.skip_movement();
            motion_player.resume();

            if (has_hit_target == 0 && !(distance <= 170.0f) && action_counter2 <= 7 &&
                battle_get_angle_to((BattleEffectBody*)this, (BattleActor*)target) <= 1.5707964f)
            {
                stops = 0;
                motion_player.set_frame(72.0f);
                action_step = 2;
                action_counter2++;
                vu0_subtract_xyz(&to_target, &target->position, &position);
                clear_vector((LibVector4*)&forward);
                float angle = battle_get_angle_between(&forward, &to_target, 0);
                angle += 0.43633232f;
                lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&turned_direction);
                clear_vector((LibVector4*)&direction);
                direction.x = turned_direction.unk08;
                direction.z = turned_direction.unk0c;
                lib_normalize_vector3((float*)&direction);
                clear_vector((LibVector4*)&angles);
                lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                turn_to(&direction, 0.1f);
            }

            if (stops != 0)
            {
                motion_player.set_hold(0);
                motion_player.set_frame(147.0f);
                action_step = 100;
            }

            last_position = position;
        }

        break;
    case 2:
        if (motion_player.is_held() != 0)
        {
            const FieldVec4A* own_position = &position;
            old_position2 = *own_position;
            float distance2 = vector_distance(&old_position2, &last_position);
            u32 one = 1;
            s32 stops2 = one & 0xFF;
            motion_player.skip_movement();
            motion_player.resume();

            if (has_hit_target == 0 && !(distance2 <= 200.0f) && action_counter2 <= 7 &&
                battle_get_angle_to((BattleEffectBody*)this, (BattleActor*)target) <= 1.4835298f)
            {
                stops2 = 0;
                motion_player.set_frame(46.0f);
                action_step = 1;
                action_counter2++;
                vu0_subtract_xyz(&to_target2, &target->position, &position);
                clear_vector((LibVector4*)&forward2);
                float angle2 = battle_get_angle_between(&forward2, &to_target2, 0);
                angle2 -= 0.5235988f;
                lib_compute_sine_cosine_pair_degree9(angle2, (LibVector4*)&turned_direction2);
                clear_vector((LibVector4*)&direction2);
                direction2.x = turned_direction2.unk08;
                direction2.z = turned_direction2.unk0c;
                lib_normalize_vector3((float*)&direction2);
                clear_vector((LibVector4*)&angles2);
                lib_direction_angles_xz((LibVector4*)&angles2, (const LibVector4*)&direction2, 0.0f);
                turn_to(&direction2, 0.1f);
            }

            if (stops2 != 0)
            {
                motion_player.set_frame(98.0f);
                action_step = 3;
            }

            last_position = position;
        }

        break;
    case 3:
        if (motion_player.is_held() != 0)
        {
            start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

/**
 * @brief Get the radius of an actor.
 * @param actor Actor to read.
 * @return Its radius.
 */
static inline float get_radius(const BattleActor* actor)
{
    return actor->radius;
}

/**
 * @brief Run attack 6: if the target attacks him, Albel steps to its side and strikes at once.
 * @return One while the side step runs, otherwise zero.
 */
u8 BattleEnemyAlbelActor::update_enemy_albel_counter_attack()
{
    FieldVec4A step;

    switch (action_counter4)
    {
    case 0:
        u8 target_state = target->state;

        if ((target_state == 5 || target_state == 12) &&
            battle_get_angle_to((BattleEffectBody*)target, (BattleActor*)this) <= 0.43633232f)
        {
            if (choose_open_side(this, &step, 0.7853982f) == 0)
            {
                side_step_motion = 0xD;
                action_counter4 = 100;
            }
            else
            {
                side_step_motion = 0xE;
                action_counter4 = 100;
            }

            float speed = 0.6f * ::get_radius(target);
            speed = ee_max(speed, 20.0f);
            speed = ee_min(speed, 30.0f);
            step.x *= speed;
            step.y = -8.5f;
            step.z *= speed;
            dodge_velocity = step;

            if (brief_invincibility_timer < 60.0f)
            {
                brief_invincibility_timer = 60.0f;
            }

            func_00278300(0, 0);
            return 1;
        }

        action_counter4++;
        break;
    case 100:
        if (update_enemy_albel_side_step() != 0)
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 5);
            action = 0;
            part_index = -1;
            set_motion(40, 0.0f, 0, 0);
            turn_to_actor(target, 0.1f);
            action_step = 0;
            action_counter2 = 0;
            action_counter3 = 0;
            action_counter4 = 0;
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Run attack 1: strike, and strike again if the first one hit and the fury is enough.
 * @return One when it is over, otherwise zero.
 */
u8 BattleEnemyAlbelActor::update_enemy_albel_double_attack()
{
    float cost;
    FieldVec4A velocity;

    switch (action_step)
    {
    case 0:
        BattleGeneralAttack* new_attack = new (217, g_enemy_albel_cpp_name) BattleGeneralAttack;

        if (new_attack != 0)
        {
            new_attack->set_actors(target, this);
            s32 action = this->action;
            new_attack->set_attack(1, action);
            new_attack->position = position;
            new_attack->rotation = rotation;
            BattleIndexedData* records = &effect_records;
            s32 data_start = battle_get_indexed_entry(records, 0x17);
            s32 data = battle_copy_aligned(data_start, battle_get_indexed_entry(records, 0x18) - data_start);
            bool has_failed = 1;

            if (data != 0 && new_attack->load((void*)battle_get_indexed_entry(records, 0x16), battle_get_indexed_entry(records, 0x18), data, 1) & 0xFF)
            {
                s32 slot;
                BattleEffectManager* effects = g_battle->app->effects;
                slot = effects->add(new_attack, 1, 2);

                if (slot >= 0)
                {
                    new_attack->pool = 2;
                    new_attack->slot = slot;
                    new_attack->hit_interval = 30.0f;
                    has_failed = 0;
                    s32 window = new_attack->add_window(4, 24.0f, 48.0f);
                    new_attack->set_window_sound(0, 0x14D);
                    new_attack->silence_window(window);
                    this->attack.pool = 2;
                    this->attack.slot = slot;
                    this->attack.serial = effects->get_serial(2, slot);
                }
            }

            if (has_failed)
            {
                new_attack->destroy();
                new_attack = 0;
                FlushCache(0);
            }
        }

        this->attack.object = new_attack;

        if (new_attack == 0)
        {
            battle_show_debug_text(new (261, g_enemy_albel_cpp_name) BattleDebugText, g_enemy_albel_attack_low_long_text);
        }

        motion_player.set_hold(1);
        action_step++;
        break;
    case 1:
        if (motion_player.is_held() != 0)
        {
            BattleGeneralAttack* attack = this->attack.object;
            this->attack.object = 0;

            if (attack != 0 && attack->has_hit != 0 && can_pay_attack_fury((Battle290590Object3*)this, 1, 1, &cost, 1.0f) != 0)
            {
                use_fury(cost);
                motion_player.set_hold(0);
                motion_player.resume();
                motion_player.skip_movement();
                motion_player.set_frame(63.0f);
                action_step++;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&velocity);
                velocity.x *= 10.0f;
                velocity.y = -5.0f;
                velocity.z *= 10.0f;
                knock_back_actor((BattleActor*)this, (FieldVec4A*)&velocity, 0, 1);
                return 1;
            }

            start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

/**
 * @brief Run attack 0: go on with one strike after another as long as they hit, five times at most.
 * @return One when it is over, otherwise zero.
 */
u8 BattleEnemyAlbelActor::update_enemy_albel_repeat_attack()
{
    float marker;
    float cost;

    switch (action_step)
    {
    case 0:
        if (motion_player.get_marker(&marker))
        {
            has_hit = 0;
            motion_player.set_hold(1);
            repeat_count = 0;
            action_step++;
        }

        break;
    case 1:
    case 2:
        if (motion_player.is_held() != 0)
        {
            motion_player.resume();
            motion_player.skip_movement();
            bool stops = 1;

            if (has_hit != 0)
            {
                repeat_count++;

                if (repeat_count < 6 && can_pay_attack_fury((Battle290590Object3*)this, 0, 1, &cost, 1.0f) != 0)
                {
                    use_fury(cost);
                    has_hit = 0;
                    turn_to_actor(target, 0.1f);

                    if (action_step == 1)
                    {
                        motion_player.set_frame(34.0f);
                        action_step = 2;
                    }
                    else
                    {
                        motion_player.set_frame(9.0f);
                        action_step = 1;
                    }

                    for (s32 i = 0; i < 11; i++)
                    {
                        hit_timers[i] = 0.0f;
                    }

                    stops = 0;
                }
            }

            if (stops)
            {
                if (action_step == 1)
                {
                    motion_player.set_frame(106.0f);
                    action_step = 4;
                }
                else
                {
                    motion_player.set_frame(61.0f);
                    action_step = 3;
                }
            }
        }

        break;
    case 3:
        if (motion_player.is_held() != 0)
        {
            start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

/** @brief Run a normal attack. Each of the five actions has steps of its own. */
void BattleEnemyAlbelActor::update_attack()
{
    s32 marker;
    FieldVec4A velocity;

    switch (action)
    {
    case 0:
        if (update_enemy_albel_repeat_attack() != 0)
        {
            return;
        }

        break;
    case 1:
        if (update_enemy_albel_double_attack() != 0)
        {
            return;
        }

        break;
    case 6:
        if (update_enemy_albel_counter_attack() != 0)
        {
            return;
        }

        break;
    case 7:
        if (update_enemy_albel_zigzag_attack() != 0)
        {
            return;
        }

        break;
    case 8:
        switch (action_step)
        {
        case 0:
            if (motion_player.get_marker((float*)&marker))
            {
                action_step++;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&velocity);
                velocity.x *= 16.0f;
                velocity.y = -22.0f;
                velocity.z *= 16.0f;
                velocity.w = 1.0f;
                knock_back_actor((BattleActor*)this, (FieldVec4A*)&velocity, 0, 1);
            }

            break;
        }

        break;
    }

    this->BattleEnemyActor::update_attack();
}

/**
 * @brief Handle a state change: end the sequence, the dash effect and the attack.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleEnemyAlbelActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleSequencer* sequencer = this->sequencer;

    release_sequencer(3);

    stop_dash_effect(this);

    if (previous_state == 5)
    {
        attack.release(0.035714287f);
    }

    reset_enemy_plan_on_state_change(new_state, previous_state);
}
