#include "overlays/3454-00/enemies/stag_beetle.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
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

class Battle348B80Object2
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
        vertical_speed = 0.1f * (((Battle348B80Object2*)g_battle->app->stage_holder->stage)->func_slot38((s32)&position, 0) - position.y);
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
        velocity.y = ((Battle348B80Object2*)g_battle->app->stage_holder->stage)->func_slot38((s32)&position, 0) - position.y;

        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            start_landing(this);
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
        start_flying(this);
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

struct Battle348E90Object3;
struct Battle348E90Object4;
struct Battle348E90Object9;
struct Battle349360Object2;
struct Battle349360Object3;
struct Battle3497A0Object;
struct Battle3497A0Object2;
struct Battle3497A0Object5;
struct Battle349CB0Object;
struct Battle349CB0Object2;
struct Battle349F70Object5;
struct Battle34A1A0Object2;
struct Battle34A1A0Object3;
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

s32 func_0013A678(void* object0, s32 value1, s32 value2);

float func_004CCBE0(void* object0, void* object1);

struct Battle348E90Object3
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle348E90Object4
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle348E90Object9
{
    u8 unk00[0x208];
    Battle348E90Object3* unk208;
};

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
        Battle348E90Object3* start_node = (Battle348E90Object3*)sound_emitter;
        start_position.x = start_node->unk9c;
        start_position.y = start_node->unkac;
        start_position.z = start_node->unkbc;
        start_position.w = 1.0f;
        action_step++;
    case 1:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            Battle348E90Object3* own_node = (Battle348E90Object3*)sound_emitter;
            move_start.x = own_node->unk9c;
            move_start.y = own_node->unkac;
            move_start.z = own_node->unkbc;
            move_start.w = 1.0f;
            Battle348E90Object4* target_node = (Battle348E90Object4*)this->target->sound_emitter;
            move_end.x = target_node->unk9c;
            move_end.y = target_node->unkac;
            move_end.z = target_node->unkbc;
            move_end.w = 1.0f;
            float distance = vector_distance(&move_end, &move_start.x);
            move_duration = 60.0f - battle_get_part_frame((BattlePartSet*)part_set.parts);
            move_progress = 0.0f;
            this->grab_effect.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E1DE8, 0, 0, 0, (Battle27BD10Object6*)&this->grab_effect.slot, -1.0f);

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
                Battle348E90Object9* effect_node = (Battle348E90Object9*)target3->sound_emitter;
                effect_node->unk208 = (Battle348E90Object3*)sound_emitter;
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

    battle_enemy_update_action(this);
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
    Battle349360Object3* unk2fe0;
};

struct Battle349360Object2
{
    u8 unk00[0x78];
    Battle349360Object3* unk78[1];
};

struct Battle349360Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x30];
    FieldVec4A unka0;
};

struct Battle349360Layer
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

    Battle349360Layer()
    {
    }
};

struct Battle349360Particles
{
    Battle349360Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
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
        self->unk2fdc = (s32)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E1DD8, (FieldVec4A*)position,
                                                       (FieldVec4A*)rotation, self->unk50, (Battle27BD10Object6*)self->unk2fd0, 0.0f);
        self->unk570++;
        break;
    case 1:
        Battle349360Object2* characters = (Battle349360Object2*)g_battle->app->characters;
        s32 i = 0;

        while (i < 0xB)
        {
            Battle349360Object3* actor = characters->unk78[i];

            if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0 && self->unk600[i] != 0 && !get_actor_disable_flags((BattleActor*)actor))
            {
                self->unk2fe0 = actor;
                func_002AA980((BattleActor*)actor);
                self->unk570++;
                break;
            }

            i++;
        }

        break;
    case 2:
        if (battle_actor_is_down((BattleActor*)self->unk2fe0) || is_out_of_battle((const BattleObjectB84*)self->unk2fe0))
        {
            self->unk2fe0 = 0;
            self->unk570++;
        }

        Battle349360Object3* held_actor = self->unk2fe0;

        if (held_actor != 0)
        {
            func_002AA980((BattleActor*)held_actor);
            battle_actor_turn_to_actor((BattleActor*)self, (BattleActor*)self->unk2fe0, 0.5f);
            clear_vector((LibVector4*)&pull);
            pull.z = 120.0f;
            vu0_dot_matrix_rows((void*)(self->unk58 + 0x90), &pull, &pull);
            vu0_shape_load_plane(&pull, self->unk60, &self->unk2fe0->unk60);
            vu0_store_offset_vf1_vf2_vf3(&pull);

            if (!(vector_length(&pull) <= 5.0f))
            {
                func_004CF5E0(&pull);
                scale_vector(pull, 5.0f);
            }

            pull.y = 0.0f;
            self->unk2fe0->unka0 = pull;
            float ring_timer = self->unk678;

            if (ring_timer <= 0.0f)
            {
                FieldVec4A size;
                clear_vector((LibVector4*)&size);
                FieldVec4A end_size;
                clear_vector((LibVector4*)&end_size);
                Battle349360Particles particles;
                Battle349360Layer* layer = particles.layers;
                layer->unk30 = -200.0f;
                layer->unk34 = -120.0f;
                layer->unk38 = 50.0f;
                layer->unk3c = 0;
                layer->color = 0x40FFFFFF;
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 2000.0f;
                layer->size = size;
                layer->end_size = end_size;
                layer++;
                layer->unk30 = -200.0f;
                layer->unk34 = -120.0f;
                layer->unk38 = 0.0f;
                layer->unk3c = 0;
                layer->color = 0x10FFFFFF;
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 1500.0f;
                layer->size = size;
                layer->end_size = end_size;
                particles.position = self->unk2fe0->unk60;
                particles.position.y = -15.0f;
                particles.unkb0 = 0x24;
                particles.unkb4 = -1;
                particles.unkb8 = 0;
                particles.unkbc = 0;
                Battle32F3B0Object5* wave = (Battle32F3B0Object5*)(s32)battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);

                if (wave != 0)
                {
                    wave->unk938 = 1;
                }

                ring_timer = 20.0f;
            }

            ring_timer -= D_1B6688;
            self->unk678 = ring_timer;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

struct Battle3497A0Object3
{
    u8 unk00[0x58];
    Battle3497A0Object* unk58;
    u8 unk5c[0x4];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x34];
    FieldVec4A unka0;
    u8 unkb0[0x140];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;

    BattleActor* get_unkb88() const
    {
    return unkb88;
    }

    u8 unkb8c[0x6C];
    Battle3497A0Object5* unkbf8[2279];
    float unk2f94;
    float unk2f98;
    u8 unk2f9c[0x14];
    float unk2fb0;
    float unk2fb4;
    float unk2fb8;
    float unk2fbc;
    float unk2fc0;
    float unk2fc4;
    float unk2fc8;
    float unk2fcc;
    u8 unk2fd0[0x14];
    s8 unk2fe4;
};

struct Battle3497A0Object
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle3497A0Object2
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle3497A0Object5
{
    u8 unk00[0x2A];
    u16 unk2a;
};

/** @brief Run a normal attack. Attack 6 carries the enemy to the place where the target stood. */
void BattleStagBeetleActor::update_attack()
{
    Battle3497A0Object3* self = (Battle3497A0Object3*)this;
    float marker;
    FieldVec4A goal;
    FieldVec4A unused_copy;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    if (self->unk561 == 6)
    {
        switch (self->unk570)
        {
        case 0:
            get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

            if (!(marker < 1.0f))
            {
                set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
                self->unk570++;
                Battle3497A0Object* own_node = self->unk58;
                self->unk2fb0 = own_node->unk9c;
                self->unk2fb4 = own_node->unkac;
                self->unk2fb8 = own_node->unkbc;
                self->unk2fbc = 1.0f;
                Battle3497A0Object2* target_node = (Battle3497A0Object2*)self->get_unkb88()->sound_emitter;
                self->unk2fc0 = target_node->unk9c;
                self->unk2fc4 = target_node->unkac;
                self->unk2fc8 = target_node->unkbc;
                self->unk2fcc = 1.0f;
                self->unk2f94 = 0.0f;
                self->unk2f98 = (float)(u32)self->unkbf8[self->unk561]->unk2a;
            }

            self->unk2fe4 = 1;
            break;
        case 1:
            float progress = self->unk2f94;
            void* output = &goal;
            vu0_blend_xyzw(output, &self->unk2fb0, &self->unk2fc0, progress);
            progress += 1.0f / self->unk2f98 * g_frame_ticks;
            float next_progress = progress;

            if (!(next_progress < 1.0f))
            {
                set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
                self->unk570++;
            }
            else
            {
                float* position = &self->unk60;
                goal.x -= position[0];
                goal.y -= position[1];
                goal.z -= position[2];
                unused_copy = goal;
                goal.w = 1.0f;
                self->unka0 = goal;
                self->unk2f94 = next_progress;
            }

            break;
        }
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/**
 * @brief Play a motion. In the air the defeated motion is replaced by the falling one.
 * @param self Enemy to animate.
 * @param motion Motion number.
 * @param blend_frames Frames to blend from the old motion.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to go on at the same point of the motion.
 */
void set_stag_beetle_motion(BattleStagBeetleActor* self, s32 motion, float blend_frames, bool is_looping, s32 keeps_time)
{
    s32 new_motion = motion;

    if (self->flight_height != 0.0f)
    {
        switch (new_motion)
        {
        case 8:
            new_motion = 0xEA;
            break;
        }
    }

    set_actor_motion(self, new_motion, blend_frames, is_looping, keeps_time);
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

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}
#pragma pop

struct Battle349CB0Object
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0x1C];
    float unkbc;
};

struct Battle349CB0Object2
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0x1C];
    float unkbc;
};

/**
 * @brief Update the enemy, turn it to its target when an attack asked for it, and start the planned landing or takeoff.
 */
void BattleStagBeetleActor::update()
{
    FieldVec4A new_angles;
    FieldVec4A rotation;
    FieldVec4A angles;

    if (unk544_bits.is_countered != 0)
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
                        Battle349CB0Object* own_node = (Battle349CB0Object*)sound_emitter;
                        Battle349CB0Object2* target_node = (Battle349CB0Object2*)this->target->sound_emitter;
                        float delta_x = target_node->unk9c - own_node->unk9c;
                        float delta_z = target_node->unkbc - own_node->unkbc;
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

                    if (wants_flight_change != 0 && state == 0 && unk545_bits.slows_in_air == 0)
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
