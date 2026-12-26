#include "overlays/3253-00/enemies/enemy_albel.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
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
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/skills/kuhazan.h"
#include "overlays/3253-00/system/battle_setup.h"

extern const char D_3E8070[];
extern const char D_3E80B0[];
extern const char D_3E80E0[];

class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattleIndexedDataBlock;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

class BattleActor;

#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/elastic_line_object.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"

float func_004E8EE0(void* object0, const void* object1);

struct Battle290590Object3;

float func_004E7600(void* object0, void* object1);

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

struct Battle36DCC0Object4
{
    u8 unk00[0x8];
};

/**
 * @brief Create the effect that surrounds Albel during his dash skill.
 * @param self Albel who dashes.
 */
void create_enemy_albel_dash_effect(BattleEnemyAlbelActor* self)
{
    Battle36DCC0Object4 resource;
    FieldVec4A position;
    FieldVec4A distance;
    FieldVec4A direction;
    Battle36DCC0Object5 color;
    BattleDashEffect* effect = new (967, D_3E8058) BattleDashEffect;

    if (effect != 0)
    {
        effect->target = self;
        effect->unk338 = self;
        static_cast<BattleEffectOwner&>(*effect).link_owner();
        s32 action = self->action;
        effect->attack_kind = 1;
        effect->attack_index = action;
        effect->rotation = self->rotation;
        float center_offset = -0.5f * self->height;
        position = self->position;
        position.y += center_offset;
        distance.x = 30.0f;
        distance.y = 0.0f;
        distance.z = 30.0f;
        distance.w = 0.0f;
        func_004E7600(&self->rotation, &direction);
        effect->direction = direction;
        effect->takes_rotation_direction = 0;
        *(FieldVec4A*)&effect->offset_x = distance;
        effect->has_offset = 1;
        position.x += direction.x * distance.x;
        position.y += distance.y;
        position.z += direction.z * distance.z;
        effect->position = position;
        set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)g_battle->status->common_file);
        bool has_failed = 1;

        if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)&resource, 0xB), battle_get_indexed_entry((BattleIndexedData*)&resource, 0xC), 0,
                         0) &
            0xFF)
        {
            s32 slot;
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, 2);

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
                effect->unk290 = 2;
                effect->unk294 = slot;
                effect->hit_interval = 60.0f;
                has_failed = 0;
                self->dash_effect.pool = 2;
                self->dash_effect.slot = slot;
                self->dash_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
            }
        }

        if (has_failed)
        {
            effect->destroy();
            effect = 0;
            func_0013DAA0(0);
        }
    }

    self->dash_effect.object = effect;
}

void battle_set_part_frame(BattlePartSet* object, float value);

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
        set_motion_hold(&part_set, 1);
        action_step++;
        break;
    case 1:
        if (is_motion_held(&part_set) != 0)
        {
            action_step++;
            action_timer = 0.0f;
            func_004E7600(&rotation, &velocity);
            velocity.x *= 50.0f;
            velocity.y = 0.0f;
            velocity.z *= 50.0f;
            velocity.w = 1.0f;
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, 0, 1);
            create_enemy_albel_dash_effect(this);

            if (dash_effect.object == 0)
            {
                battle_show_debug_text(new (903, D_3E8058) BattleDebugText, D_3E8070);
            }
        }

        break;
    case 2:
        func_003B7F70((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&position, 2, radius);
        action_timer += g_frame_ticks;
        float speed_x = ee_abs(this->velocity.x);
        float speed_z = ee_abs(this->velocity.z);

        if ((speed_x < 20.0f && speed_z < 20.0f && is_on_ground != 0) || is_blocked != 0 || !(action_timer < 25.0f))
        {
            skip_motion_movement(&part_set);
            battle_set_part_frame(&part_set, 23.0f);
            set_motion_hold(&part_set, 0);
            resume_motion(&part_set);
            stop_dash_effect(this);
            action_step++;

            if (!(action_timer < 25.0f))
            {
                func_004E7600(&rotation, &end_velocity);
                end_velocity.x *= 25.0f;
                end_velocity.y = 0.0f;
                end_velocity.z *= 25.0f;
                end_velocity.w = 1.0f;
                knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&end_velocity, 0, 1);
            }
        }
        else
        {
            func_004E7600(&rotation, &dash_velocity);
            dash_velocity.x *= 50.0f;
            dash_velocity.y = 0.0f;
            dash_velocity.z *= 50.0f;
            dash_velocity.w = 1.0f;
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&dash_velocity, 0, 1);
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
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
            battle_show_debug_text(new (746, D_3E8058) BattleDebugText, D_3E8090);
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 40.0f))
        {
            battle_actor_turn_to_actor(this, this->target, 0.1f);
            action_step++;
        }

        break;
    case 2:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 1.0f))
        {
            LibTransform* node = (LibTransform*)control_joint2;

            if (node == 0)
            {
                func_115C20(770, D_3E8058, 0x18A88, 0, 0, 0, 0);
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
            BattleEffect* smoke = new (784, D_3E8058) BattleEffect;

            if (smoke != 0)
            {
                smoke->position = start;
                smoke->rotation = rotation;
                smoke->unk458[0] = 0;

                if (smoke->load((void*)battle_get_indexed_entry(records, 0x1B), battle_get_indexed_entry(records, 0x1C), 0, 0) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, smoke, 1, 2);

                    if (slot >= 0)
                    {
                        start_effect_sequencer((BattleGeneralAttack*)smoke, (void*)battle_get_indexed_entry(records, 0x1E), 0);
                        smoke->ends_itself = 1;
                        smoke->set_range(3, 0.0f);
                        smoke->unk290 = 2;
                        smoke->unk294 = slot;
                        smoke->waits_for_particles = 1;
                    }
                    else
                    {
                        delete smoke;
                        smoke = 0;
                        func_0013DAA0(0);
                    }
                }
                else
                {
                    delete smoke;
                    smoke = 0;
                    func_0013DAA0(0);
                }
            }

            if (smoke == 0)
            {
                battle_show_debug_text(new (811, D_3E8058) BattleDebugText, D_3E80B0);
            }

            BattleKuhazanEffect* shot = new (814, D_3E8058) BattleKuhazanEffect;

            if (shot != 0)
            {
                shot->target = this->target;
                shot->unk338 = this;
                static_cast<BattleEffectOwner&>(*shot).link_owner();
                s32 action = this->action;
                shot->attack_kind = 1;
                shot->attack_index = action;
                shot->position = start;
                func_004E7600(&rotation, &direction);
                turn_direction_by_yaw_pitch(&start, &this->target->position, (Battle3AE190Object*)&direction, 0.05235988f, 0.0f);
                shot->direction = direction;
                shot->takes_rotation_direction = 0;
                clear_vector((LibVector4*)&angles);
                func_004E9850(&angles, &direction, 0.0f);
                func_004E8EE0(&shot->rotation, &angles);
                s32 data_start = battle_get_indexed_entry(records, 0x1A);
                s32 data = battle_copy_aligned(data_start, battle_get_indexed_entry(records, 0x1B) - data_start);
                bool has_failed = 1;

                if (data != 0 && shot->load((void*)battle_get_indexed_entry(records, 0x19), data, 1) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shot, 1, 2);

                    if (slot >= 0)
                    {
                        start_model_effect_sequencer((BattleFireBoltEffect*)shot, (void*)battle_get_indexed_entry(records, 0x1F), 0);
                        has_failed = 0;
                        shot->unk290 = 2;
                        shot->unk294 = slot;
                    }
                }

                if (has_failed)
                {
                    shot->destroy();
                    shot = 0;
                    func_0013DAA0(0);
                }
            }

            if (shot == 0)
            {
                battle_show_debug_text(new (855, D_3E8058) BattleDebugText, D_3E80C0);
            }

            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

/**
 * @brief Run the side step that starts attack 6. Albel cannot be hit while it lasts.
 * @param self Albel who steps.
 * @return One when it is over, otherwise zero.
 */
s32 update_enemy_albel_side_step(BattleEnemyAlbelActor* self)
{
    float marker;

    switch (self->action_step)
    {
    case 0:
        self->part_index = -1;
        self->set_motion(self->side_step_motion, 0.0f, 0, 0);

        if (self->brief_invincibility_timer < 15.0f)
        {
            self->brief_invincibility_timer = 15.0f;
        }

        if (!(0.0625f * self->record->scaled_fury < 100.0f))
        {
            battle_actor_use_fury(self, 1.0f);
        }

        s32 emitter = (s32)self->sound_emitter;
        resident_sound_play_at(g_sound, 0x11C, (ResidentSoundEmitter*)emitter, 0, 0, 0x68, 0x5DC);
        self->action_step++;
    case 1:
        get_motion_marker(&self->part_set, &marker);

        if (!(marker < 1.0f))
        {
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&self->dodge_velocity, 0, 1);
            set_fall_motion_speed(self);
            self->motion_speed = self->reaction_motion_speed;
            self->action_step++;
        }

        break;
    case 2:
        float speed_x = ee_abs(self->velocity.x);
        float speed_z = ee_abs(self->velocity.z);

        if (speed_x <= 1.0f && speed_z <= 1.0f && (self->is_on_ground != 0 || self->is_blocked != 0))
        {
            self->motion_speed = 1.0f;
            self->action_step++;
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
    func_004E7600(&self->rotation, &facing);
    clear_vector((LibVector4*)&reference);
    float facing_angle = battle_get_angle_between(&reference, &facing, 0);
    func_004E6CF0(facing_angle - angle, &sine_cosine);
    clear_vector((LibVector4*)&right);
    right.x = sine_cosine.z;
    right.z = sine_cosine.w;
    func_004EA000(&right);
    func_004E6CF0(facing_angle + angle, &sine_cosine);
    clear_vector((LibVector4*)&left);
    left.x = sine_cosine.z;
    left.z = sine_cosine.w;
    func_004EA000(&left);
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

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run attack 7: rush at the target in up to eight zigzag moves until it is hit.
 * @param self Albel who attacks.
 * @return One when it is over, otherwise zero.
 */
u8 update_enemy_albel_zigzag_attack(BattleEnemyAlbelActor* self)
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

    switch (self->action_step)
    {
    case 0:
        self->action_counter2 = 0;

        if (choose_open_side(self, 0, 0.7853982f) == 0)
        {
            battle_set_part_frame(&self->part_set, 0.0f);
            self->action_step = 1;
        }
        else
        {
            battle_set_part_frame(&self->part_set, 24.0f);
            self->action_step = 2;
        }

        self->has_hit_target = 0;
        set_motion_hold(&self->part_set, 1);
        break;
    case 1:
        if (is_motion_held(&self->part_set) != 0)
        {
            old_position = self->position;
            float distance = vector_distance(&old_position, &self->last_position);
            u32 one = 1;
            s32 stops = one & 0xFF;
            skip_motion_movement(&self->part_set);
            resume_motion(&self->part_set);

            if (self->has_hit_target == 0 && !(distance <= 170.0f) && self->action_counter2 <= 7 &&
                battle_get_angle_to((Battle3AD460Object*)self, (Battle3AD460Object2*)self->target) <= 1.5707964f)
            {
                stops = 0;
                battle_set_part_frame(&self->part_set, 72.0f);
                self->action_step = 2;
                self->action_counter2++;
                vu0_subtract_xyz(&to_target, &self->target->position, &self->position);
                clear_vector((LibVector4*)&forward);
                float angle = battle_get_angle_between(&forward, &to_target, 0);
                angle += 0.43633232f;
                func_004E6CF0(angle, &turned_direction);
                clear_vector((LibVector4*)&direction);
                direction.x = turned_direction.unk08;
                direction.z = turned_direction.unk0c;
                func_004EA000(&direction);
                clear_vector((LibVector4*)&angles);
                func_004E9850(&angles, &direction, 0.0f);
                battle_actor_turn_to(self, &direction, 0.1f);
            }

            if (stops != 0)
            {
                set_motion_hold(&self->part_set, 0);
                battle_set_part_frame(&self->part_set, 147.0f);
                self->action_step = 100;
            }

            self->last_position = self->position;
        }

        break;
    case 2:
        if (is_motion_held(&self->part_set) != 0)
        {
            const FieldVec4A* own_position = &self->position;
            old_position2 = *own_position;
            float distance2 = vector_distance(&old_position2, &self->last_position);
            u32 one = 1;
            s32 stops2 = one & 0xFF;
            skip_motion_movement(&self->part_set);
            resume_motion(&self->part_set);

            if (self->has_hit_target == 0 && !(distance2 <= 200.0f) && self->action_counter2 <= 7 &&
                battle_get_angle_to((Battle3AD460Object*)self, (Battle3AD460Object2*)self->target) <= 1.4835298f)
            {
                stops2 = 0;
                battle_set_part_frame(&self->part_set, 46.0f);
                self->action_step = 1;
                self->action_counter2++;
                vu0_subtract_xyz(&to_target2, &self->target->position, &self->position);
                clear_vector((LibVector4*)&forward2);
                float angle2 = battle_get_angle_between(&forward2, &to_target2, 0);
                angle2 -= 0.5235988f;
                func_004E6CF0(angle2, &turned_direction2);
                clear_vector((LibVector4*)&direction2);
                direction2.x = turned_direction2.unk08;
                direction2.z = turned_direction2.unk0c;
                func_004EA000(&direction2);
                clear_vector((LibVector4*)&angles2);
                func_004E9850(&angles2, &direction2, 0.0f);
                battle_actor_turn_to(self, &direction2, 0.1f);
            }

            if (stops2 != 0)
            {
                battle_set_part_frame(&self->part_set, 98.0f);
                self->action_step = 3;
            }

            self->last_position = self->position;
        }

        break;
    case 3:
        if (is_motion_held(&self->part_set) != 0)
        {
            self->start_next_state();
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
 * @param self Albel who attacks.
 * @return One while the side step runs, otherwise zero.
 */
u8 update_enemy_albel_counter_attack(BattleEnemyAlbelActor* self)
{
    FieldVec4A step;

    switch (self->action_counter4)
    {
    case 0:
        u8 target_state = self->target->state;

        if ((target_state == 5 || target_state == 12) &&
            battle_get_angle_to((Battle3AD460Object*)self->target, (Battle3AD460Object2*)self) <= 0.43633232f)
        {
            if (choose_open_side(self, &step, 0.7853982f) == 0)
            {
                self->side_step_motion = 0xD;
                self->action_counter4 = 100;
            }
            else
            {
                self->side_step_motion = 0xE;
                self->action_counter4 = 100;
            }

            float speed = 0.6f * get_radius(self->target);
            speed = ee_max(speed, 20.0f);
            speed = ee_min(speed, 30.0f);
            step.x *= speed;
            step.y = -8.5f;
            step.z *= speed;
            self->dodge_velocity = step;

            if (self->brief_invincibility_timer < 60.0f)
            {
                self->brief_invincibility_timer = 60.0f;
            }

            func_00278300(self, 0, 0);
            return 1;
        }

        self->action_counter4++;
        break;
    case 100:
        if (update_enemy_albel_side_step(self) != 0)
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            self->action = 0;
            self->part_index = -1;
            self->set_motion(40, 0.0f, 0, 0);
            battle_actor_turn_to_actor(self, self->target, 0.1f);
            self->action_step = 0;
            self->action_counter2 = 0;
            self->action_counter3 = 0;
            self->action_counter4 = 0;
        }

        return 1;
    }

    return 0;
}

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run attack 1: strike, and strike again if the first one hit and the fury is enough.
 * @param self Albel who attacks.
 * @return One when it is over, otherwise zero.
 */
u8 update_enemy_albel_double_attack(BattleEnemyAlbelActor* self)
{
    float cost;
    FieldVec4A velocity;

    switch (self->action_step)
    {
    case 0:
        BattleGeneralAttack* new_attack = (BattleGeneralAttack*)operator new(0x5D0, 217, D_3E8058);

        if (new_attack != 0)
        {
            new_attack = (BattleGeneralAttack*)func_003C3BC0(new_attack);
        }

        if (new_attack != 0)
        {
            new_attack->target = self->target;
            new_attack->unk338 = self;
            static_cast<BattleEffectOwner&>(*new_attack).link_owner();
            s32 action = self->action;
            new_attack->attack_kind = 1;
            new_attack->attack_index = action;
            new_attack->position = self->position;
            new_attack->rotation = self->rotation;
            BattleIndexedData* records = &self->effect_records;
            s32 data_start = battle_get_indexed_entry(records, 0x17);
            s32 data = battle_copy_aligned(data_start, battle_get_indexed_entry(records, 0x18) - data_start);
            bool has_failed = 1;

            if (data != 0 && new_attack->load((void*)battle_get_indexed_entry(records, 0x16), battle_get_indexed_entry(records, 0x18), data, 1) & 0xFF)
            {
                s32 slot;
                void* effects = g_battle->app->effects;
                slot = battle_add_effect((Battle243E90Object3*)effects, new_attack, 1, 2);

                if (slot >= 0)
                {
                    new_attack->unk290 = 2;
                    new_attack->unk294 = slot;
                    new_attack->hit_interval = 30.0f;
                    has_failed = 0;
                    s32 window = add_attack_window((Battle3C8390Object2*)new_attack, 4, 24.0f, 48.0f);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)new_attack, 0, 0x14D);
                    make_hit_window_silent((IndexedRecordTableOwnertext_003C1A40*)new_attack, window);
                    self->attack.pool = 2;
                    self->attack.slot = slot;
                    self->attack.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                }
            }

            if (has_failed)
            {
                new_attack->destroy();
                new_attack = 0;
                func_0013DAA0(0);
            }
        }

        self->attack.object = new_attack;

        if (new_attack == 0)
        {
            battle_show_debug_text(new (261, D_3E8058) BattleDebugText, D_3E80E0);
        }

        set_motion_hold(&self->part_set, 1);
        self->action_step++;
        break;
    case 1:
        if (is_motion_held(&self->part_set) != 0)
        {
            BattleGeneralAttack* attack = self->attack.object;
            self->attack.object = 0;

            if (attack != 0 && attack->has_hit != 0 && can_pay_attack_fury((Battle290590Object3*)self, 1, 1, &cost, 1.0f) != 0)
            {
                battle_actor_use_fury(self, cost);
                set_motion_hold(&self->part_set, 0);
                resume_motion(&self->part_set);
                skip_motion_movement(&self->part_set);
                battle_set_part_frame(&self->part_set, 63.0f);
                self->action_step++;
                func_004E7600(&self->rotation, &velocity);
                velocity.x *= 10.0f;
                velocity.y = -5.0f;
                velocity.z *= 10.0f;
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
                return 1;
            }

            self->start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run attack 0: go on with one strike after another as long as they hit, five times at most.
 * @param self Albel who attacks.
 * @return One when it is over, otherwise zero.
 */
u8 update_enemy_albel_repeat_attack(BattleEnemyAlbelActor* self)
{
    float marker;
    float cost;

    switch (self->action_step)
    {
    case 0:
        if (get_motion_marker(&self->part_set, &marker))
        {
            self->has_hit = 0;
            set_motion_hold(&self->part_set, 1);
            self->repeat_count = 0;
            self->action_step++;
        }

        break;
    case 1:
    case 2:
        if (is_motion_held(&self->part_set) != 0)
        {
            resume_motion(&self->part_set);
            skip_motion_movement(&self->part_set);
            bool stops = 1;

            if (self->has_hit != 0)
            {
                self->repeat_count++;

                if (self->repeat_count < 6 && can_pay_attack_fury((Battle290590Object3*)self, 0, 1, &cost, 1.0f) != 0)
                {
                    battle_actor_use_fury(self, cost);
                    self->has_hit = 0;
                    battle_actor_turn_to_actor(self, self->target, 0.1f);

                    if (self->action_step == 1)
                    {
                        battle_set_part_frame(&self->part_set, 34.0f);
                        self->action_step = 2;
                    }
                    else
                    {
                        battle_set_part_frame(&self->part_set, 9.0f);
                        self->action_step = 1;
                    }

                    for (s32 i = 0; i < 11; i++)
                    {
                        (&self->hit_timers)[i] = 0.0f;
                    }

                    stops = 0;
                }
            }

            if (stops)
            {
                if (self->action_step == 1)
                {
                    battle_set_part_frame(&self->part_set, 106.0f);
                    self->action_step = 4;
                }
                else
                {
                    battle_set_part_frame(&self->part_set, 61.0f);
                    self->action_step = 3;
                }
            }
        }

        break;
    case 3:
        if (is_motion_held(&self->part_set) != 0)
        {
            self->start_next_state();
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
        if (update_enemy_albel_repeat_attack(this) != 0)
        {
            return;
        }

        break;
    case 1:
        if (update_enemy_albel_double_attack(this) != 0)
        {
            return;
        }

        break;
    case 6:
        if (update_enemy_albel_counter_attack(this) != 0)
        {
            return;
        }

        break;
    case 7:
        if (update_enemy_albel_zigzag_attack(this) != 0)
        {
            return;
        }

        break;
    case 8:
        switch (action_step)
        {
        case 0:
            if (get_motion_marker(&part_set, (float*)&marker))
            {
                action_step++;
                func_004E7600(&rotation, &velocity);
                velocity.x *= 16.0f;
                velocity.y = -22.0f;
                velocity.z *= 16.0f;
                velocity.w = 1.0f;
                knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, 0, 1);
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
    void* sequencer = this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    stop_dash_effect(this);

    if (previous_state == 5)
    {
        attack.release(0.035714287f);
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

