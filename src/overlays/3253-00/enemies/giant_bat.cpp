#include "overlays/3253-00/enemies/giant_bat.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/flight_inlines.h"

struct Battle340ED0Object2
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x64];
    u8 unke4;
    u8 unke5[0x1DB];
    float unk2d0;
    float unk2d4;
    u8 unk2d8[0x8];
    u8 unk2e0[16];
    u8 unk2f0[0x10];
};

/** @brief Move the wave and let its size pulse between two sizes. */
void BattleSoundWave::update()
{
    Battle340ED0Object2* self = (Battle340ED0Object2*)this;
    FieldVec4A blended_scale;

    if (!!has_missing_bits(g_battle->status->pause_flags, self->unke4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003C4A60((Battle3C9480Object4*)self);
    float pulse_timer = self->unk2d4;

    if (!(pulse_timer <= 0.0f))
    {
        float ticks = pulse_timer - g_frame_ticks;
        float progress = 1.0f / self->unk2d0 * ticks;

        if (!(progress <= 1.0f))
        {
            progress -= 1.0f;
            ticks = progress * self->unk2d0;
        }

        self->unk2d4 = ticks;
        vu0_blend_xyzw_fixed(&blended_scale, self->unk2f0, self->unk2e0, progress);
        self->unk70 = blended_scale;
    }
}

class BattleActor;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

struct Battle340FF0Object5;

extern u8 D_3E5A50[];
extern float D_3E5A60[];
extern float D_3E5A64[];
extern float D_3E5A68[];
extern float D_3E5A6C[];
extern float D_3E5A70[];
extern float D_3E5A74[];
extern const float D_3E5A78;
extern FieldVec4A D_3E5AA0[];
extern u8 D_3E5AB0[];
extern u8 D_3E5AD0[];
extern u8 D_3E5AF0[];

float func_004E7600(void* object0, void* object1);

class Battle340FF0Object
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

    u8 unk04[0x58];
    ResidentSoundEmitter* unk58;
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x50];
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
    Battle340FF0Object5* unk178;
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
    u8 unk2c4[0xC];
    float unk2d0;
    float unk2d4;
    u8 unk2d8[0x8];
    FieldVec4A unk2e0;
    FieldVec4A unk2f0;
};

struct Battle340FF0Object5
{
    u8 unk00[0x56A];
    u8 unk561;
    u8 unk562[0x61D];
    s32 unkb88;
    u8 unkb8c[0x144];
    u8 unkcc0[0x4];
};

class Battle340FF0Object2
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

struct Battle340FF0Object7
{
    FieldVec4A unk00;
};

struct Battle340FF0Object8
{
    FieldVec4A unk00;
};

struct Battle340FF0Object6
{
    s32 unk00;
    s32 unk04;
};

/**
 * @brief Send out a sound wave.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape.
 * @param position Start of the wave.
 * @param direction Direction of the wave.
 * @param duration Life time in ticks.
 */
void shoot_giant_bat_sound_wave(Battle340FF0Object5* self, Battle340FF0Object6* files, Battle340FF0Object7* position, Battle340FF0Object8* direction,
                                float duration)
{

    FieldVec4A start_scale;
    FieldVec4A end_scale;
    Battle340FF0Object* wave = (Battle340FF0Object*)new (367, D_3E7758) BattleSoundWave;
    Battle340FF0Object* wave2 = wave;

    if (wave2 != 0)
    {
        wave2->unk174 = self->unkb88;
        wave2->unk178 = self;
        ((Battle340FF0Object2*)&wave2->unkd0)->func_slot2C();
        s32 action = self->unk561;
        wave2->unk198 = 1;
        wave2->unk19c = action;
        wave2->unk2b5 = 1;
        wave2->unk1da = 1;

        wave2->unkd8 = 1;
        wave2->unkdc = duration;
        init_flight_homing((FlightHoming*)&wave2->unk220, 0, 0, 0.0f);
        wave2->unk60 = position->unk00;
        void* records = self->unkcc0;
        wave2->unkf0 = direction->unk00;
        wave2->unk1e2 = 0;
        wave2->unk220 = D_3E5AA0[0];
        start_scale.x = D_3E5A60[0];
        start_scale.y = D_3E5A64[0];
        start_scale.z = D_3E5A68[0];
        end_scale.x = D_3E5A6C[0];
        end_scale.y = D_3E5A70[0];
        end_scale.z = D_3E5A74[0];
        float pulse_time = D_3E5A78;
        wave2->unk2e0 = start_scale;
        wave2->unk2f0 = end_scale;
        wave2->unk2d0 = pulse_time;
        wave2->unk2d4 = pulse_time;
        wave2->unk70 = wave2->unk2e0;
        s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, files->unk04);
        s32 record_entry2 = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, files->unk04 + 1) - record_entry);
        bool has_failed = 1;

        if (record_entry2 != 0 && wave2->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00), record_entry2, 1) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave2, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                wave2->unkd0 = 2;
                wave2->unkd4 = slot;
            }
        }

        if (has_failed)
        {
            wave2->func_slot10();
            wave2 = 0;
            func_0013DAA0(0);
        }

        if (wave2 == 0)
        {
            battle_show_debug_text(new (411, D_3E7758) BattleDebugText, D_3E7770);
        }
    }

    if (wave2 != 0)
    {
        resident_sound_play_at(g_sound, 0x1E7, wave2->unk58, 0, 0, 0x7F, 0);
    }
}

struct Battle3412C0Object6
{
    u8 unk00[0x10];
};

/** @brief Run skill 1: send out sound waves at even intervals. */
void BattleGiantBatActor::update_skill_1()
{
    FieldVec4A joint_position;
    Battle340FF0Object8 forward;
    Battle3412C0Object6 rotation;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    s32 step = action_step;
    BattleActionData* timing = action_data[action];
    BattleActionTiming* timing2 = &timing->timings[0];
    s32 wave_count = timing->hit_limit;

    switch (step)
    {
    case 0:
        wave_interval = (float)(timing2->end_frame - timing2->start_frame) / (float)wave_count;
        action_step++;
        break;
    case 1:
        float frame = battle_get_part_frame(&part_set);
        s32 action_counter2 = this->action_counter2;
        float action_counter22 = (float)(u32)action_counter2;
        s32 start_frame = timing2->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame < hit_frame + wave_interval * action_counter22))
        {
            this->action_counter2++;

            if (wave_count < this->action_counter2)
            {
                action_step++;
            }

            LibTransform* body_joint = (LibTransform*)this->body_joint;

            if (!body_joint->matrix_ready)
            {
                body_joint->update_transform_matrix();
            }

            joint_position.x = body_joint->transform.m[0][3];
            joint_position.y = body_joint->transform.m[1][3];
            joint_position.z = body_joint->transform.m[2][3];
            joint_position.w = 1.0f;
            lib_matrix_to_quaternion((FieldVec4B*)&rotation, (LibMatrix44Value*)((s32)sound_emitter + 0x90));
            func_004E7600(&rotation, &forward);
            shoot_giant_bat_sound_wave((Battle340FF0Object5*)this, (Battle340FF0Object6*)D_3E5A50, (Battle340FF0Object7*)&joint_position, &forward, 500.0f);
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle3414C0Object5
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

struct Battle3414C0Object4
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
};

/**
 * @brief Keep a number at or below a limit.
 * @param number Number to change.
 * @param limit Highest value.
 */
static inline void limit_above(float* number, float limit)
{
    if (*number > limit)
    {
        *number = limit;
    }
}

/**
 * @brief Divide a number.
 * @param number Number to change.
 * @param divisor Divisor.
 */
static inline void divide(float* number, float divisor)
{
    *number /= divisor;
}

/**
 * @brief Dive at the target.
 * @param self Enemy.
 * @param settings Times and height of the dive.
 * @param faces_away Nonzero to dive with the back to the target.
 * TODO: My guess is that faces_away turns the bat around.
 */
void update_giant_bat_dive(BattleGiantBatActor* self, Battle3414C0Object4* settings, s32 faces_away)
{
    float marker;
    float marker2;
    float marker3;
    float marker4;
    FieldVec4A direction;
    FieldVec4A unused;

    if (self->target != 0)
    {
        s32 step = self->action_step;

        switch (step)
        {
        case 0:
            clear_vector((LibVector4*)&self->dive_movement);
            self->dive_movement.w = 1.0f;
            self->action_step++;
            break;
        case 1:
            get_motion_marker(&self->part_set, &marker);

            if (!(marker < 1.0f))
            {
                FieldVec4A* origin = (FieldVec4A*)&self->position.x;
                self->action_step++;
                clear_vector((LibVector4*)&self->dive_movement);
                self->dive_movement.w = 1.0f;
                float ground_height = ((Battle3414C0Object5*)g_battle->app->stage_holder->stage)->func_slot38((s32)origin, 0);
                ground_height -= settings->unk04;
                ground_height -= origin->y;
                self->dive_movement.y = ground_height;
                divide(&self->dive_movement.y, settings->unk00);
                limit_above(&self->dive_movement.y, 0.0f);
            }

            break;
        case 2:
            get_motion_marker(&self->part_set, &marker2);

            if (!(marker2 < 2.0f))
            {
                self->action_step++;
            }

            BattleActor* opponent = self->target;
            float status = atan2f(opponent->position.x - self->position.x, opponent->position.z - self->position.z);

            if (faces_away != 0)
            {
                status += 3.1415927f;
            }

            turn_actor_to_angle(self, status, 0.25f);
            break;
        case 3:
            get_motion_marker(&self->part_set, &marker3);

            if (!(marker3 < 3.0f))
            {
                self->action_step++;
                BattleActor* opponent2 = self->target;
                direction.x = opponent2->position.x - self->position.x;
                direction.y = opponent2->position.y - self->position.y;
                direction.z = opponent2->position.z - self->position.z;
                direction.w = opponent2->position.w;
                float height = self->target->height;
                direction.y -= 0.4f * height;
                float distance = vector_length(&direction);
                func_004EA000(&direction);
                scale_vector(direction, settings->unk08);
                direction.w = 1.0f;
                self->dive_movement = direction;
                distance /= settings->unk08;
                float dive_time = distance;
                self->action_timer = dive_time - 2.0f;
                loop_motion_section(self, (s32)(dive_time / settings->unk0c) + 1, 3, 3, 0);
            }

            break;
        case 4:
            float time_left = self->action_timer;
            time_left -= g_frame_ticks;
            float new_time_left = time_left;

            if (new_time_left <= 0.0f)
            {
                self->action_step = step + 1;
            }

            self->action_timer = new_time_left;
            break;
        case 5:
            s32 i = 0;

            while (i < (s32)g_frame_ticks)
            {
                i++;
                self->dive_movement.x *= 0.85f;
                self->dive_movement.y *= 0.75f;
                self->dive_movement.z *= 0.85f;
            }

            get_motion_marker(&self->part_set, &marker4);

            if (!(marker4 < 4.0f))
            {
                self->action_step++;
                float speed = ((Battle3414C0Object5*)g_battle->app->stage_holder->stage)->func_slot38((s32)&self->position.x, 0);
                speed -= self->default_flight_height;
                speed -= self->position.y;
                speed /= settings->unk10;
                clear_vector((LibVector4*)&self->dive_movement);
                self->dive_movement.w = 1.0f;
                self->dive_movement.y = speed;
            }

            break;
        case 6:
            break;
        }

        self->velocity = self->dive_movement;
        float ground_height2 =
            ((Battle3414C0Object5*)g_battle->app->stage_holder->stage)->func_slot38((s32)&self->position.x, 0) - (self->velocity.y + self->position.y);

        if (ground_height2 < 0.0f)
        {
            self->velocity.y += ground_height2;
        }
    }
}

/** @brief Run the special attack: dive and take over the direction of the model. */
void BattleGiantBatActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_counter2 = 100;
    }

    if (action_counter2 == 0)
    {
        store_model_direction(this);
        action_counter2++;
    }

    update_giant_bat_dive(this, (Battle3414C0Object4*)D_3E5AF0, 1);
    battle_enemy_update_action(this);
}

/** @brief Run the attacks: dive at the target. */
void BattleGiantBatActor::update_attack()
{
    u8 action = this->action;

    if (action == 0)
    {
        update_giant_bat_dive(this, (Battle3414C0Object4*)D_3E5AB0, 0);
    }
    else if (action == 6)
    {
        update_giant_bat_dive(this, (Battle3414C0Object4*)D_3E5AD0, 0);
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Start a motion. The idle motion is sometimes replaced with a variation.
 * @param self Enemy.
 * @param motion Motion number.
 * @param blend_frames Frames to blend from the last motion.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to keep the time of the last motion.
 */
void set_giant_bat_motion(BattleGiantBatActor* self, s32 motion, float blend_frames, bool is_looping, s32 keeps_time)
{
    motion = motion;

    if (motion == 0x1A && resident_random_fraction() <= 0.2f)
    {
        motion = 0x12;
    }

    set_actor_motion(self, motion, blend_frames, is_looping, keeps_time);
}

/**
 * @brief Handle a state change: when a special attack ends, set the two flags that end an attack, then clear the plan.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleGiantBatActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xD)
    {
        flag54b = 1;
        flag54c = 1;
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleGiantBatActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x24:
        variant = 0;
        break;
    case 270:
        variant = 1;
        break;
    case 0x10F:
        variant = 2;
        break;
    case 0x110:
        variant = 3;
        break;
    case 0x111:
        variant = 4;
        break;
    case 0x232:
        variant = 5;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
