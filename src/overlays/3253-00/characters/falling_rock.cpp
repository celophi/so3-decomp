#include "overlays/3253-00/characters/falling_rock.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/item_ball.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/magic/item_effects_sub.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Play the sound of an item ball that hits a falling rock.
 * @param self Falling rock.
 * @param where Position of the rock.
 * @param ball_kind Kind of the other ball: 1 for a rock, 2 for an item ball.
 */
void on_rock_hit_ball(BattleFallingRock* self, s32 where, s32 ball_kind)
{
    if (ball_kind == 2)
    {
        resident_sound_play_at(g_sound, 0x21B, (ResidentSoundEmitter*)(s32)self->sound_emitter, 0, 0, 0x7F, 0);
    }
}

struct Battle2662B0Object
{
    u8 unk00[0x5C];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x410];
    float unk480;
    u8 unk484[0x40];
    float unk4c4;
    u8 unk4c8[0x2C];
    float unk4f4;
    u8 unk4f8;
};

/**
 * @brief Play the impact of a falling rock, raise dust, and shake the camera for the largest size.
 * @param self Falling rock.
 * @param position Position of the rock.
 */
void on_rock_hit_ground(Battle2662B0Object* self, FieldVec4A* position)
{
    if (self->unk4c4 <= -150.0f)
    {
        self->unk4f4 = 60.0f * D_3DDBC0[self->unk4f8];
        resident_sound_play_at(g_sound, D_1B60E0[self->unk4f8], self->unk58, 0, 0, 0x7F, 0);
    }

    if (self->unk4c4 <= -200.0f)
    {
        FieldVec4A shake;
        FieldVec4A start = *position;
        position->y += self->unk480;
        func_003B7F70((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&start, 0, self->unk480);

        if (self->unk4f8 == 0)
        {
            void* view = g_battle->app->camera;
            shake.x = 4.0f;
            shake.y = 10.0f;
            shake.z = 4.0f;
            shake.w = 1.0f;
            start_battle_camera_shake_at(view, &shake, 0, 16.0f, 0.7f);
        }
    }
}

struct Battle266400Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0xB14];
    LibCharacterRecord* unkb84;
};

struct Battle266400Object
{
    u8 unk00[0x5C];
    ResidentSoundEmitter* unk58;
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x3F4];
    u8 unk460[0x70];
    float unk4e0;
    u8 unk4e4[0x14];
    u8 unk4f8;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Damage and push an actor that a falling rock hits.
 *
 * The damage is a share of the actor's maximum HP that grows with the size and the speed of the rock.
 *
 * @param self Falling rock.
 * @param actor Actor that was hit.
 * @return Always 1.
 */
s32 on_rock_hit_actor(Battle266400Object* self, Battle266400Object2* actor)
{
    FieldVec4A direction;
    FieldVec4A direction_copy;
    FieldVec4A push_copy;
    FieldVec4A offset_copy;
    direction = actor->unk60;
    direction.x -= self->unk60;
    direction.y -= self->unk64;
    direction.z -= self->unk68;
    direction_copy = offset_copy = direction;
    func_004EA000(&direction);
    float speed = self->unk4e0;
    direction.x *= speed;
    direction.y *= speed;
    direction.z *= speed;
    direction.w *= speed;
    push_copy = direction;
    s32 max_hp = character_max_hp(actor->unkb84);
    s32 percentage = 0.5f + self->unk4e0 * (float)(u32)D_1B60D8[self->unk4f8];
    s32 damage = (max_hp / 16 - 1) * percentage / 100 + 1;
    apply_item_change((s32)self->unk460, (BattleActor*)actor, damage, 0, &direction, 2, 0);

    if (is_actor_invincible((BattleActor*)actor) == 0)
    {
        resident_sound_play_at(g_sound, 0x157, self->unk58, 0, 0, 0x7F, 0);
    }

    return 1;
}
#pragma pop

struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle26C8D0Object2;
struct Battle26CB40Object2;

struct Battle266650ObjectBits490
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle266650ObjectBits4f0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle266650Object
{
    u8 unk00[0x2A4];
    u8 unk2a4;
    u8 unk2a5[0xC3];
    float unk368;
    u8 unk36c[0x114];
    union
    {
        u8 unk490;
        Battle266650ObjectBits490 unk490_bits;
    };
    u8 unk491[0x5F];
    union
    {
        u8 unk4f0;
        Battle266650ObjectBits4f0 unk4f0_bits;
    };
    u8 unk4f1[0x3];
    float unk4f4;
};

/** @brief Move the rock. It ignores obstacles, ground and other balls until it has fallen for a while. */
void BattleFallingRock::update()
{
    Battle266650Object* self = (Battle266650Object*)this;
    u8 pause_mask = self->unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    if (self->unk368 < 120.0f)
    {
        if (self->unk4f0 & 1)
        {
            self->unk4f0_bits.bit0 = 0;
            self->unk4f0_bits.bit1 = self->unk490_bits.bit1;
            self->unk490_bits.bit2 = 0;
            self->unk490_bits.bit3 = 0;
            self->unk490_bits.bit1 = 0;
        }
    }
    else
    {
        self->unk490_bits.bit3 = 1;
        self->unk490_bits.bit2 = 1;
        self->unk490_bits.bit1 = self->unk4f0_bits.bit1;
    }

    self->unk4f4 -= g_frame_ticks;
    ((BattleAttackBall*)((Battle26C8D0Object2*)self))->BattleAttackBall::update();
}

struct Battle2667D0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x410];
    FieldVec4A unk4c0;
    FieldVec4A unk4d0;
};

/**
 * @brief Multiply two quaternions.
 * @param first First quaternion.
 * @param second Second quaternion.
 * @return Product.
 */
static inline FieldVec4A multiply_quaternions(const FieldVec4A& first, const FieldVec4A& second)
{
    FieldVec4A result;
    result.x = first.y * second.z + (first.w * second.x + second.w * first.x) - first.z * second.y;
    result.y = first.z * second.x + (first.w * second.y + second.w * first.y) - first.x * second.z;
    result.z = first.x * second.y + (first.w * second.z + second.w * first.z) - first.y * second.x;
    result.w = first.w * second.w - first.x * second.x - first.y * second.y - first.z * second.z;
    return result;
}

/**
 * @brief Build the quaternion of a turn around an axis.
 * @param turn Receives the quaternion.
 * @param axis Axis, with the angle per tick in w.
 * @param ticks Number of ticks.
 */
static inline void make_turn(FieldVec4A& turn, const FieldVec4A& axis, float ticks)
{
    float trig[4] __attribute__((aligned(16)));
    func_004E6BC0(trig, axis.w / 2.0f * ticks);
    turn.x = axis.x * trig[3];
    turn.y = axis.y * trig[3];
    turn.z = axis.z * trig[3];
    turn.w = trig[2];
}

/**
 * @brief Return a random number from -limit to limit.
 * @param limit Largest distance from 0.
 * @return Random number.
 */
static inline float get_spread(float limit)
{
    float width = ee_abs(limit - -limit);

    return limit == -limit ? -limit : -limit + width * func_0010D3B0();
}

/**
 * @brief Launch a falling rock with a random turn and spin.
 * @param self Falling rock.
 * @param position Start position.
 * @param velocity Start velocity.
 */
void launch_falling_rock(Battle2667D0Object* self, const FieldVec4A* position, const FieldVec4A* velocity)
{
    FieldVec4A rotation;
    FieldVec4A turn;
    FieldVec4A axis;
    FieldVec4A forward;
    FieldVec4A up;
    FieldVec4A rotation_copy;
    self->unk60 = *position;
    rotation = self->unk90;
    func_004E6BC0(&axis, 6.2831855f * func_0010D3B0());
    float cosine = axis.w;
    float sine = axis.z;
    axis.x = cosine;
    axis.y = 0.0f;
    axis.z = sine;
    axis.w = 6.2831855f * func_0010D3B0();
    make_turn(turn, axis, 1.0f);
    rotation = multiply_quaternions(turn, rotation);
    rotation_copy = rotation;
    self->unk90 = rotation;
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    up.w = 1.0f;
    forward = *velocity;
    float spread = 0.5f * vector_length(&forward);
    forward.x += get_spread(spread);
    forward.y += get_spread(spread);
    forward.z += get_spread(spread);
    vu0_cross_xyz_unit_w(&self->unk4d0, &forward, &up);
    func_004EA000(&self->unk4d0);
    self->unk4d0.w = 3.1415927f * (2.0f * (1.0f + func_0010D3B0()));
    self->unk4c0 = *velocity;
}

struct Battle266AE0Object2
{
    u8 unk00[0x470];
    float unk480;
    u8 unk484[0x10];
    float unk494;
    u8 unk498[0x5];
    s8 unk49d;
    u8 unk49e[0x6];
    float unk4a4;
    u8 unk4a8[0x40];
    s32 unk4e8;
    u8 unk4ec[0xC];
    s8 unk4f8;
};

struct Battle266AE0Object
{
    u8 unk00[0x7F];
    u8 unk7f[1];
};

/**
 * @brief Give a falling rock the model and the shape of its size, and set its mass.
 * @param self Falling rock.
 * @param file Rock file of the stage.
 * @param size Size from 0 to 2; 0 is the largest.
 * @return 1 on success, otherwise 0.
 * TODO: My guess is that size 0 is the largest, as only that one shakes the camera.
 */
s32 set_up_falling_rock(Battle266AE0Object2* self, void* file, u32 size)
{
    s32 shape_end;
    s32 motion;
    void* model;
    s32 shape;
    self->unk4f8 = size;
    Battle266AE0Object* archive = (Battle266AE0Object*)operator new(8, 46, D_3E1470);

    if (archive != 0)
    {
        set_indexed_data((CachedDescriptorF2520*)archive, (BattleIndexedDataBlock*)file);
    }

    if (archive == 0)
    {
        return 0;
    }

    motion = battle_get_indexed_entry((BattleIndexedData*)archive, 6);
    model = (void*)battle_get_indexed_entry((BattleIndexedData*)archive, (s32)size * 2);
    shape = battle_get_indexed_entry((BattleIndexedData*)archive, size * 2 + 1);
    shape_end = battle_get_indexed_entry((BattleIndexedData*)archive, size * 2 + 2);
    operator delete(archive);
    archive = (Battle266AE0Object*)(shape_end - shape);
    self->unk4e8 = (s32) operator new[]((u32)archive->unk7f, 58, D_3E1470);
    s32 buffer = self->unk4e8;

    if (buffer == 0)
    {
        return 0;
    }

    memcpy((void*)((buffer + 0x7F) & ~0x7F), (void*)shape, (s32)archive);

    if (set_up_attack_ball((Battle26CB40Object2*)self, model, motion, (self->unk4e8 + 0x7F) & ~0x7F, 0) == 0)
    {
        return 0;
    }

    float radius = self->unk480;
    self->unk4a4 = 2.85f * (radius * (12.566371f * radius * radius) / 3.0f) / 1000.0f;
    self->unk494 = 720.0f;
    self->unk49d = 1;
    return 1;
}
