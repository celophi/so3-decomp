#include "overlays/3454-00/enemies/stag_beetle.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/multi_wave_object.h"

/** @brief Run skill 4: come down to the ground, then wait 30 seconds before taking off again. */
void BattleStagBeetleActor::update_skill_4()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    clear_vector((LibVector4*)&velocity);
    velocity.w = 1.0f;

    switch (action_step)
    {
    case 0:
        set_motion(0xE9, 0.0f, 0, 0);
        action_step++;
        return;
    case 1:
        if (battle_get_part_frame(&part_set) < 20.0f)
        {
            return;
        }

        action_step++;
        vertical_speed = 0.1f * (((BattleStage*)g_battle->app->stage_holder->stage)->sample_height((LibVector4*)((s32)&position), 0) - position.y);
        return;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 30.0f))
        {
            action_step++;
            return;
        }

        velocity.y = vertical_speed;
        return;
    case 3:
        velocity.y = ((BattleStage*)g_battle->app->stage_holder->stage)->sample_height((LibVector4*)((s32)&position), 0) - position.y;

        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            start_landing();
            flight_change_delay = 1800.0f;
        }

        break;
    }
}

/** @brief Run skill 3: rise to the flight height, then wait 10 seconds before landing again. */
void BattleStagBeetleActor::update_skill_3()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        set_motion(0xE8, 0.0f, 0, 0);
        action_step++;
        return;
    case 1:
        if (battle_get_part_frame(&part_set) < 15.0f)
        {
            return;
        }

        action_step++;
        vertical_speed = -0.06666667f * default_flight_height;
        return;
    default:
        if (!(battle_get_part_frame(&part_set) < 30.0f))
        {
            vertical_speed = 0.0f;
        }

        if (!battle_part_is_finished(&part_set))
        {
            clear_vector((LibVector4*)&velocity);
            velocity.w = 1.0f;
            velocity.y = vertical_speed;
            is_on_ground = 0;
            is_falling = 0;
            return;
        }

        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        start_flying();
        flight_change_delay = 600.0f;
        break;
    }
}

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class BattleEnemyActor;
struct BattlePartSet;
class BattleStagBeetleActor;

struct Battle349F70Object5;
struct Battle34A1A0Object6;
class Battle34A3D0Object;
struct Battle34AAB0Object4;
struct Battle34AC70Object10;
struct Battle34AC70Object3;
class Battle34AC70Object4;
struct Battle34AC70Object6;

extern u8 D_3E1D00[];
extern u8 D_3E1D10[];
extern s32 D_3E1D20[];
extern s32 D_3E1D24[];
extern s32 D_3E1D28[];
extern u8 D_3E1D40[];
extern FieldVec4A D_3E1DB0[];
extern u8 D_3E1DD8[];
extern u8 D_3E1DE8[];
extern u8 D_3E3E40[];
extern u8 D_3E3E48[];

float func_004CCBE0(void* object0, void* object1);

/** @brief Run skill 2: fly to where the target stood, then return to the start. */
void BattleStagBeetleActor::update_skill_2()
{
    float marker;
    FieldVec4A goal;
    FieldVec4A goal2;

    if (g_battle->status->phase >= 5)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->grab_effect.pool, this->grab_effect.slot, this->grab_effect.serial) == 0)
        {
            this->grab_effect.slot = -1;
            this->grab_effect.serial = -1;
            this->grab_effect.pool = -1;
            this->grab_effect.object = 0;
        }

        BattleEffect* target = this->grab_effect.object;

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.33333334f;
            this->grab_effect.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        LibTransform* start_node = sound_emitter;
        start_position.x = start_node->transform.m[0][3];
        start_position.y = start_node->transform.m[1][3];
        start_position.z = start_node->transform.m[2][3];
        start_position.w = 1.0f;
        action_step++;
    case 1:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            LibTransform* own_node = sound_emitter;
            move_start.x = own_node->transform.m[0][3];
            move_start.y = own_node->transform.m[1][3];
            move_start.z = own_node->transform.m[2][3];
            move_start.w = 1.0f;
            LibTransform* target_node = this->target->sound_emitter;
            move_end.x = target_node->transform.m[0][3];
            move_end.y = target_node->transform.m[1][3];
            move_end.z = target_node->transform.m[2][3];
            move_end.w = 1.0f;
            float distance = vector_distance(&move_end, &move_start.x);
            move_duration = 60.0f - battle_get_part_frame((BattlePartSet*)part_set.parts);
            move_progress = 0.0f;
            this->grab_effect.object =
                (BattleEffect*)create_enemy_model_effect((Battle27BD10Object3*)D_3E1DE8, 0, 0, 0, (Battle27BD10Object6*)&this->grab_effect.slot, -1.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->grab_effect.pool, this->grab_effect.slot, this->grab_effect.serial) == 0)
            {
                this->grab_effect.slot = -1;
                this->grab_effect.serial = -1;
                this->grab_effect.pool = -1;
                this->grab_effect.object = 0;
            }

            BattleEffect* target3 = this->grab_effect.object;

            if (is_other_object(target3, 0) != 0)
            {
                LibTransform* effect_node = target3->sound_emitter;
                effect_node->parent_transform = sound_emitter;
                play_emitter_sound(sound_emitter, 0x209, 0x7F, 0x5DC);
            }

            action_step++;
        }

        must_face_target = 1;
        break;
    case 2:
        float progress = move_progress;
        void* output = &goal;
        vu0_blend_xyzw(output, &move_start.x, &move_end, progress);
        float next_progress = progress;
        next_progress += 1.0f / move_duration * D_1B6688;

        if (!(next_progress < 1.0f))
        {
            action_step++;
            move_duration = 90.0f;
            move_progress = 0.0f;
            move_end = func_004DA6F0(sound_emitter);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->grab_effect.pool, this->grab_effect.slot, this->grab_effect.serial) == 0)
            {
                this->grab_effect.slot = -1;
                this->grab_effect.serial = -1;
                this->grab_effect.pool = -1;
                this->grab_effect.object = 0;
            }

            BattleEffect* grab_effect = this->grab_effect.object;

            if (is_other_object(grab_effect, 0) != 0)
            {
                grab_effect->is_fading = 1;
                grab_effect->fade_rate = 0.035714287f;
                this->grab_effect.object = 0;
            }
        }
        else
        {
            const FieldVec4A* position = (const FieldVec4A*)&this->position.x;
            subtract_vector(goal, *position);
            goal.w = 1.0f;
            velocity = goal;
            move_progress = next_progress;
        }

        break;
    case 3:
        float progress2 = move_progress;
        void* output2 = &goal2;
        vu0_blend_xyzw(output2, &move_end, &start_position.x, progress2);
        progress2 += 1.0f / move_duration * D_1B6688;
        float next_progress2 = progress2;

        if (!(next_progress2 < 1.0f))
        {
            action_step++;
        }
        else
        {
            const FieldVec4A* position = (const FieldVec4A*)&this->position.x;
            subtract_vector(goal2, *position);
            goal2.w = 1.0f;
            velocity = goal2;
            move_progress = next_progress2;
        }

        break;
    }

    battle_enemy_update_action();
}

struct Battle349360Object7
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[1248];
    u8 unk570;
    u8 unk571[0x8F];
    s32 unk600[30];
    float unk678;
    u8 unk67c[0x2954];
    u8 unk2fd0[12];
    s32 unk2fdc;
    BattleActor* unk2fe0;
};

/**
 * @brief Run skill 1: hold one actor that the attack touched in the air in front of the enemy and pull it along, with dust rings on the ground below.
 */
void BattleStagBeetleActor::update_skill_1()
{
    Battle349360Object7* self = (Battle349360Object7*)this;
    FieldVec4A pull;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        void* rotation = self->unk90;
        void* position = self->unk60;
        self->unk2fdc = (s32)((BattleEnemyActor*)self)->create_enemy_model_effect((Battle27BD10Object3*)D_3E1DD8, (FieldVec4A*)position,
                                                       (FieldVec4A*)rotation, self->unk50, (Battle27BD10Object6*)self->unk2fd0, 0.0f);
        self->unk570++;
        break;
    case 1:
        BattleCharacterManager* characters = (BattleCharacterManager*)g_battle->app->characters;
        s32 i = 0;

        while (i < 0xB)
        {
            BattleActor* actor = (BattleActor*)characters->actors[i];

            if (actor != 0 && actor->battle_get_side(0) == 0 && self->unk600[i] != 0 && !actor->get_actor_disable_flags())
            {
                self->unk2fe0 = actor;
                actor->func_002AA980();
                self->unk570++;
                break;
            }

            i++;
        }

        break;
    case 2:
        if (self->unk2fe0->battle_actor_is_down() || is_out_of_battle((const BattleObjectB84*)self->unk2fe0))
        {
            self->unk2fe0 = 0;
            self->unk570++;
        }

        BattleActor* held_actor = self->unk2fe0;

        if (held_actor != 0)
        {
            held_actor->func_002AA980();
            ((BattleActor*)self)->battle_actor_turn_to_actor((BattleActor*)self->unk2fe0, 0.5f);
            clear_vector((LibVector4*)&pull);
            pull.z = 120.0f;
            vu0_dot_matrix_rows((void*)(self->unk58 + 0x90), &pull, &pull);
            vu0_shape_load_plane(&pull, self->unk60, &self->unk2fe0->position);
            vu0_store_offset_vf1_vf2_vf3(&pull);

            if (!(vector_length(&pull) <= 5.0f))
            {
                func_004CF5E0(&pull);
                scale_vector(pull, 5.0f);
            }

            pull.y = 0.0f;
            self->unk2fe0->velocity = pull;
            float ring_timer = self->unk678;

            if (ring_timer <= 0.0f)
            {
                FieldVec4A size;
                clear_vector((LibVector4*)&size);
                FieldVec4A end_size;
                clear_vector((LibVector4*)&end_size);
                BattleMultiWaveSettings particles;
                BattleWaveRing* layer = particles.rings;
                layer->alpha_speed = -200.0f;
                layer->alpha_acceleration = -120.0f;
                layer->radius = 50.0f;
                layer->height = 0;
                layer->color = 0x40FFFFFF;
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 2000.0f;
                layer->velocity = size;
                layer->acceleration = end_size;
                layer++;
                layer->alpha_speed = -200.0f;
                layer->alpha_acceleration = -120.0f;
                layer->radius = 0.0f;
                layer->height = 0;
                layer->color = 0x10FFFFFF;
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 1500.0f;
                layer->velocity = size;
                layer->acceleration = end_size;
                particles.position = self->unk2fe0->position;
                particles.position.y = -15.0f;
                particles.segment_count = 0x24;
                particles.texture_region = -1;
                particles.end_mode = 0;
                particles.end_limit = 0;
                BattleMultiWaveModel* wave = battle_create_multi_wave(&particles, 1, 0);

                if (wave != 0)
                {
                    wave->blend_mode = 1;
                }

                ring_timer = 20.0f;
            }

            ring_timer -= D_1B6688;
            self->unk678 = ring_timer;
        }

        break;
    }

    ((BattleEnemyActor*)self)->battle_enemy_update_action();
}

/** @brief Run a normal attack. Attack 6 carries the enemy to the place where the target stood. */
void BattleStagBeetleActor::update_attack()
{
    BattleStagBeetleActor* self = (BattleStagBeetleActor*)this;
    float marker;
    FieldVec4A goal;
    FieldVec4A unused_copy;

    if (g_battle->status->phase >= 5)
    {
        self->action_step = 100;
    }

    if (self->action == 6)
    {
        switch (self->action_step)
        {
        case 0:
            get_motion_marker((BattlePartSet*)&self->part_set, &marker);

            if (!(marker < 1.0f))
            {
                set_motion_repeat((BattlePartSet*)&self->part_set, 1);
                self->action_step++;
                LibTransform* own_node = self->sound_emitter;
                self->move_start.x = own_node->transform.m[0][3];
                self->move_start.y = own_node->transform.m[1][3];
                self->move_start.z = own_node->transform.m[2][3];
                self->move_start.w = 1.0f;
                LibTransform* target_node = self->get_target()->sound_emitter;
                self->move_end.x = target_node->transform.m[0][3];
                self->move_end.y = target_node->transform.m[1][3];
                self->move_end.z = target_node->transform.m[2][3];
                self->move_end.w = 1.0f;
                self->move_progress = 0.0f;
                self->move_duration = (float)(u32)((BattleActionData*)self->action_data[self->action])->timings[1].start_frame;
            }

            self->must_face_target = 1;
            break;
        case 1:
            float progress = self->move_progress;
            void* output = &goal;
            vu0_blend_xyzw(output, &self->move_start.x, &self->move_end.x, progress);
            progress += 1.0f / self->move_duration * g_frame_ticks;
            float next_progress = progress;

            if (!(next_progress < 1.0f))
            {
                set_motion_repeat((BattlePartSet*)&self->part_set, 0);
                self->action_step++;
            }
            else
            {
                float* position = &self->position.x;
                goal.x -= position[0];
                goal.y -= position[1];
                goal.z -= position[2];
                unused_copy = goal;
                goal.w = 1.0f;
                self->velocity = goal;
                self->move_progress = next_progress;
            }

            break;
        }
    }

    self->battle_enemy_update_action();
}

/**
 * @brief Play a motion. In the air the defeated motion is replaced by the falling one.
 * @param motion Motion number.
 * @param blend_frames Frames to blend from the old motion.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to go on at the same point of the motion.
 */
void BattleStagBeetleActor::set_stag_beetle_motion(s32 motion, float blend_frames, bool is_looping, s32 keeps_time)
{
    s32 new_motion = motion;

    if (flight_height != 0.0f)
    {
        switch (new_motion)
        {
        case 8:
            new_motion = 0xEA;
            break;
        }
    }

    set_actor_motion(new_motion, blend_frames, is_looping, keeps_time);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Handle a state change: let the effect fade, and plan a landing or a takeoff when HP is below 20 percent.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleStagBeetleActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->grab_effect.pool, this->grab_effect.slot, this->grab_effect.serial) == 0)
    {
        this->grab_effect.slot = -1;
        this->grab_effect.serial = -1;
        this->grab_effect.pool = -1;
        this->grab_effect.object = 0;
    }

    BattleEffect* grab_effect = this->grab_effect.object;

    if (is_other_object(grab_effect, 0) != 0)
    {
        grab_effect->is_fading = 1;
        grab_effect->fade_rate = 0.035714287f;
        this->grab_effect.object = 0;
    }

    if (g_battle->status->phase == 4)
    {
        s32 hp = character_hp(record);
        s32 max_hp = character_max_hp(record);

        if ((float)hp / (float)max_hp < 0.2f && flight_change_delay <= 0.0f && wants_flight_change == 0)
        {
            float chance = flight_height != 0.0f ? 0.5f : 0.2f;

            if (resident_random_fraction() < chance)
            {
                wants_flight_change = 1;
            }
        }
    }

    reset_enemy_plan_on_state_change(new_state, previous_state);
}
#pragma pop

/**
 * @brief Update the enemy, turn it to its target when an attack asked for it, and start the planned landing or takeoff.
 */
void BattleStagBeetleActor::update()
{
    FieldVec4A new_angles;
    FieldVec4A rotation;
    FieldVec4A angles;

    if (is_ready != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            u8 phase = status->phase;

            if (phase <= 8)
            {
                if (phase == 4)
                {
                    if (must_face_target != 0)
                    {
                        LibTransform* own_node = (LibTransform*)sound_emitter;
                        LibTransform* target_node = (LibTransform*)this->target->sound_emitter;
                        float delta_x = target_node->transform.m[0][3] - own_node->transform.m[0][3];
                        float delta_z = target_node->transform.m[2][3] - own_node->transform.m[2][3];
                        ((LibVector4*)&angles)->func_004CDA40((LibVector4*)&this->rotation);
                        new_angles = angles;
                        new_angles.y = 1.5707964f - atan2f(delta_z, delta_x);
                        new_angles.w = 1.0f;
                        float yaw = new_angles.y;

                        if (!(yaw < 3.1415927f))
                        {
                            new_angles.y = yaw - 6.2831855f;
                        }

                        lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&new_angles);
                        this->rotation = rotation;
                        must_face_target = 0;
                    }

                    if (wants_flight_change != 0 && state == 0 && is_landing == 0)
                    {
                        wants_flight_change = 0;

                        if (is_flying == 0)
                        {
                            flight_change_delay = 1800.0f;
                            battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                            set_action(20);
                        }
                        else if (!(flight_height < 0.5f * default_flight_height))
                        {
                            flight_change_delay = 600.0f;
                            battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                            set_action(0x15);
                        }
                    }
                }

                float time_left = flight_change_delay;

                if (!(time_left <= 0.0f))
                {
                    flight_change_delay = time_left - g_frame_ticks;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleStagBeetleActor::on_model_created()
{
    switch (record->character_id)
    {
    case 8:
        variant = 0;
        break;
    case 130:
        variant = 1;
        break;
    case 0x83:
        variant = 2;
        break;
    case 0x84:
        variant = 3;
        break;
    case 0x85:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
