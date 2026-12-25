#include "overlays/3454-00/characters/item_ball.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/rock_emitter.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/item_effects_sub.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle26A770Object
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x494];
    float unk4f0;
    u8 unk4f4[0x4];
    s32 unk4f8;
};

/**
 * @brief Play the sound of an item ball that hits another ball, and award a trophy after five hits on falling rocks.
 * @param self Item ball.
 * @param where Position of the item ball.
 * @param ball_kind Kind of the other ball: 1 for a rock, 2 for an item ball.
 */
void on_item_ball_hit_ball(Battle26A770Object* self, void* where, s32 ball_kind)
{
    if (ball_kind == 1)
    {
        self->unk4f8++;

        if (self->unk4f8 >= 5)
        {
            BattleTrophies* trophies = g_battle->status->trophies;

            if (trophies != 0)
            {
                award_battle_sphere_trophy(trophies, (FieldVec4A*)where);
            }
        }
    }

    if (self->unk4f0 <= 0.0f)
    {
        resident_sound_play_at(g_sound, 0x255, self->unk58, 0, 0, 0x7F, 0);
        self->unk4f0 = 6.0f;
    }
}

struct Battle26A810Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x464];
    u8 unk4c0[52];
    float unk4f4;
};

/**
 * @brief Play the bounce sound of an item ball that hits the stage fast enough.
 * @param self Item ball.
 */
void on_item_ball_hit_obstacle(Battle26A810Object* self)
{
    FieldVec4A speed;
    vu0_length_xyz(&speed, self->unk4c0);

    if (!(speed.x <= 200.0f) && self->unk4f4 < 0.0f)
    {
        s32 emitter = self->unk58;
        resident_sound_play_at(g_sound, 0x256, (ResidentSoundEmitter*)emitter, 0, 0, 0x7F, 0);
        self->unk4f4 = 6.0f;
    }
}

struct Battle26A8C0Object
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x468];
    float unk4c4;
    u8 unk4c8[0x2C];
    float unk4f4;
};

/**
 * @brief Play the bounce sound of an item ball that lands hard enough.
 * @param self Item ball.
 */
void on_item_ball_hit_ground(Battle26A8C0Object* self)
{
    if (self->unk4c4 <= -200.0f && self->unk4f4 < 0.0f)
    {
        resident_sound_play_at(g_sound, 0x256, self->unk58, 0, 0, 0x7F, 0);
        self->unk4f4 = 6.0f;
    }
}

struct Battle26A940Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x3F0];
    u8 unk460[32];
    float unk480;
    u8 unk484[0x3C];
    FieldVec4A unk4c0;
    u8 unk4d0[0x10];
    float unk4e0;
    s32 unk4e4;
    u8 unk4e8[0x8];
    float unk4f0;
    u8 unk4f4[0x8];
    void* unk4fc;
};

struct Battle26A940Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;
};

/**
 * @brief Play a sound of an emitter at full volume.
 * @param sound Sound number.
 * @param owner Emitter.
 */
static inline void play_sound(s32 sound, s32 owner)
{
    play_emitter_sound((ResidentSoundEmitter*)owner, sound, 0x7F, 0);
}

/**
 * @brief Subtract x, y and z of a vector from another one.
 * @param vector Vector to change; w is kept.
 * @param other Vector to subtract.
 */
static inline void subtract_in_place(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x -= other.x;
    vector.y -= other.y;
    vector.z -= other.z;
    FieldVec4A copy;
    copy = vector;
}

/**
 * @brief Add x, y and z of a vector to another one.
 * @param vector Vector to change; w is kept.
 * @param other Vector to add.
 */
static inline void add_in_place(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x += other.x;
    vector.y += other.y;
    vector.z += other.z;
    FieldVec4A copy;
    copy = vector;
}

/**
 * @brief Let an item ball hit an actor: it bounces off a party member, an enemy takes damage and is pushed.
 * @param self Item ball.
 * @param target Actor the ball touches.
 * @return 1 if the hit counts, 0 for a party member.
 */
s32 on_item_ball_hit_actor(Battle26A940Object* self, Battle26A940Object2* target)
{
    FieldVec4A offset;
    FieldVec4A direction;
    FieldVec4A motion;
    FieldVec4A offset_copy;
    FieldVec4A push_copy;
    FieldVec4A total_copy;
    FieldVec4A direction_copy;
    FieldVec4A motion_copy;
    FieldVec4A sum_copy;
    FieldVec4A throw_copy;

    if (battle_get_side((BattleActor*)target, 0) == 0)
    {
        float distance;
        float push = 0.0f;
        offset = self->unk60;
        float x = offset.x;
        offset.x = x - target->unk60.x;
        offset.y -= target->unk60.y;
        offset.z -= target->unk60.z;
        FieldVec4A other;
        other = offset;
        offset_copy = offset;
        offset.y = 0.0f;
        distance = vector_length(&offset);
        float width = target->unk520;
        float reach = self->unk480 + width;

        push = reach > distance ? reach - distance : push;

        push *= 0.5f / D_1B6690;
        push = ee_min(push, 1500.0f);
        offset.x *= push / distance;
        offset.y *= push / distance;
        offset.z *= push / distance;
        offset.w *= push / distance;
        push_copy = offset;
        offset.y = 0.0f;
        add_in_place(self->unk4c0, offset);
        total_copy = self->unk4c0;

        if (self->unk4f0 <= 0.0f)
        {
            if (is_actor_invincible((BattleActor*)target) == 0)
            {
                play_sound(0x255, self->unk58);
            }

            self->unk4f0 = 6.0f;
        }

        return 0;
    }

    direction = target->unk60;
    subtract_in_place(direction, self->unk60);
    direction_copy = direction;
    func_004CF5E0(&direction);

    if ((func_0010CF80() & 0xFFFF) < 0xB6D0u)
    {
        direction.x *= self->unk4e0 / 2.0f;
        direction.y = -0.15f * (float)target->unk698;
        direction.z *= self->unk4e0 / 2.0f;

        if (!(direction.y <= -32.0f))
        {
            direction.y = -32.0f;
        }

        if (direction.y < -72.0f)
        {
            direction.y = -72.0f;
        }
    }
    else
    {
        float speed = 0.15f * (float)target->unk698;

        if (speed < 32.0f)
        {
            speed = 32.0f;
        }

        if (!(speed <= 72.0f))
        {
            speed = 72.0f;
        }

        motion = self->unk4c0;
        func_004CF5E0(&motion);
        motion.x *= 2.0f;
        motion.y *= 2.0f;
        motion.z *= 2.0f;
        motion.w *= 2.0f;
        motion_copy = motion;
        add_in_place(direction, motion);
        sum_copy = direction;
        func_004CF5E0(&direction);
        direction.x *= speed;
        direction.y *= speed;
        direction.z *= speed;
        direction.w *= speed;
        throw_copy = direction;

        if (!(direction.y <= -16.0f))
        {
            direction.y = -16.0f;
        }
    }

    s32 damage = (self->unk4e4 - 1) * (s32)(0.5f + self->unk4e0) / 50 + 1;
    apply_item_change((s32)self->unk460, (BattleActor*)target, (s32)damage, (s32)0, (void*)&direction, (s32)1, (void*)self->unk4fc);

    if (is_actor_invincible((BattleActor*)target) == 0)
    {
        play_sound(360, self->unk58);
    }

    return 1;
}

/** @brief Move an item ball and count down the pauses between its sounds. */
void BattleItemBall::update()
{
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    unk4f0 -= g_frame_ticks;
    bounce_sound_delay -= g_frame_ticks;
    this->BattleAttackBall::update();
}

/**
 * @brief Launch an item ball with a random turn.
 * @param self Item ball.
 * @param position Start position.
 * @param velocity Start velocity.
 * @param speed Speed of the spin in radians per second.
 */
void launch_item_ball(BattleItemBall* self, const FieldVec4A* position, const FieldVec4A* velocity, float speed)
{
    FieldVec4A rotation;
    FieldVec4A turn;
    FieldVec4A axis;
    FieldVec4A forward;
    FieldVec4A up;
    FieldVec4A rotation_copy;
    self->position = *position;
    rotation = self->rotation;
    func_004CC1A0(&axis, 6.2831855f * resident_random_fraction());
    float cosine = axis.w;
    float sine = axis.z;
    axis.x = cosine;
    axis.y = 0.0f;
    axis.z = sine;
    axis.w = 6.2831855f * resident_random_fraction();
    make_turn(turn, axis, 1.0f);
    rotation = multiply_quaternions(turn, rotation);
    rotation_copy = rotation;
    self->rotation = rotation;
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    up.w = 1.0f;
    forward = *velocity;
    vu0_cross_xyz_unit_w(&self->spin, &forward, &up);
    func_004CF5E0(&self->spin);
    self->spin.w = speed;
    self->unk4c0 = *velocity;
}

struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle26CB40Object3;
struct Battle26CB40Object5;
struct Battle26CDF0Object2;

extern s8 D_1B6494;
extern u8 D_3DD350[];
extern u8 D_3DD370[];
extern u8 D_3E6704[];
extern u8 g_ground_normal[];

u32 func_0010CAA0(s32 value0);

FieldVec4A func_004CF830(const FieldVec4B& value0, const void* value1);

struct Battle26B080Object
{
    u8 unk00[0x350];
    float unk350;
    u8 unk354[0x12C];
    float unk480;
    u8 unk484[0x10];
    float unk494;
    u8 unk498[0x5];
    s8 unk49d;
    u8 unk49e[0x6];
    float unk4a4;
    u8 unk4a8[0x4];
    s32 unk4ac;
    s32 unk4b0;
    s32 unk4b4;
    float unk4b8;
    u8 unk4bc[0x2C];
    s32 unk4e8;
    u8 unk4ec[0x10];
    s32 unk4fc;
};

/**
 * @brief Give an item ball its model and shape, and set how heavy and bouncy it is.
 * @param self Item ball.
 * @param unused Unused.
 * @param thrower Actor that threw the ball.
 * @return 1 on success, otherwise 0.
 */
s32 set_up_item_ball(Battle26B080Object* self, s32 unused, s32 thrower)
{
    self->unk4fc = thrower;
    s32 motion;
    void* model;
    s32 shape;
    void* archive = operator new(8, 0);

    if (archive != 0)
    {
        set_indexed_data((CachedDescriptorF2520*)archive, (BattleIndexedDataBlock*)((void*)battle_get_indexed_entry(g_battle->app->item_effects->unk00, 0x3B)));
    }

    if (archive == 0)
    {
        return 0;
    }

    motion = battle_get_indexed_entry((BattleIndexedData*)archive, 2);
    model = (void*)battle_get_indexed_entry((BattleIndexedData*)archive, 0);
    shape = battle_get_indexed_entry((BattleIndexedData*)archive, 1);
    s32 shape_end = battle_get_indexed_entry((BattleIndexedData*)archive, 2);
    operator delete(archive);
    s32 shape_size = shape_end - shape;
    self->unk4e8 = (s32) operator new[](shape_size + 0x7F, 0);
    s32 buffer = self->unk4e8;

    if (buffer == 0)
    {
        return 0;
    }

    memcpy((void*)((buffer + 0x7F) & ~0x7F), (void*)shape, shape_size);

    if (set_up_attack_ball((Battle26CB40Object2*)self, model, motion, (self->unk4e8 + 0x7F) & ~0x7F, 0) == 0)
    {
        return 0;
    }

    float radius = self->unk480;
    self->unk4a4 = 7.86f * (radius * (12.566371f * radius * radius) / 3.0f) / 1000.0f;
    self->unk494 = 3600.0f;
    self->unk4ac = 0x3E99999A;
    self->unk4b0 = 0x3E99999A;
    self->unk4b4 = 0x3C75C28F;
    self->unk4b8 = 10.0f;
    self->unk49d = 2;
    self->unk350 = 120.0f;
    return 1;
}

struct Battle26B270Bits490
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle26B270Object2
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78(FieldVec4A* value0, u8 value1);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x410];
    float unk480;
    u8 unk484[0xC];
    Battle26B270Bits490 unk490_bits;
    u8 unk491[0xC];
    u8 unk49d;
    u8 unk49e[0x6];
    float unk4a4;
    u8 unk4a8[0x18];
    FieldVec4A unk4c0;
    u8 unk4d0[0x1C];
    Battle26B270Object2* unk4ec;
};

/**
 * @brief Subtract x, y and z of a vector from another one.
 * @param vector Vector to change; w is kept.
 * @param other Vector to subtract.
 * @return Copy of the changed vector.
 */
static inline FieldVec4A subtract_and_copy(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x -= other.x;
    vector.y -= other.y;
    vector.z -= other.z;
    FieldVec4A copy = vector;
    return copy;
}

/**
 * @brief Return a square root.
 * @param value Value.
 * @return Square root.
 */
static inline float square_root(float value)
{
    return __sqrt(value, value);
}

/**
 * @brief Return the dot product of x, y and z.
 * @param first First vector.
 * @param second Second vector.
 * @return Dot product.
 */
static inline float dot(const FieldVec4A& first, const FieldVec4A& second)
{
    return first.x * second.x + first.y * second.y + first.z * second.z;
}

/**
 * @brief Return the squared length of x, y and z.
 * @param vector Vector.
 * @return Squared length.
 */
static inline float length_squared(const FieldVec4A& vector)
{
    float squared[4] __attribute__((aligned(16)));
    vu0_length_squared_xyz(&vector, squared);
    return squared[0];
}

/**
 * @brief Let a ball bounce off the first other ball it touches.
 *
 * Both balls get new speeds along the line between them, according to their masses.
 *
 * @param self Ball that moves.
 * @param where Position the ball moves to.
 */
void bounce_off_other_ball(Battle26B270Object2* self, FieldVec4A* where)
{
    FieldVec4A position;
    FieldVec4A normal;
    Battle26B270Object2** entry = ((Battle26B270Object2**)g_balls);
    s32 left = g_ball_count;
    position = *where;

    while (left > 0)
    {

        if (*entry != 0)
        {
            left--;

            if (*entry != self && *entry != self->unk4ec && (*entry)->unk490_bits.bit2 != 0)
            {
                normal = (*entry)->unk60;
                subtract_and_copy(normal, position);
                float squared = length_squared(normal);
                float reach = self->unk480 + (*entry)->unk480;

                if (!(reach * reach < squared))
                {
                    squared = __sqrt(squared, squared);
                    squared = 1.0f / squared;
                    scale_vector(normal, squared);
                    float mass = 1.0f;

                    float speed = normal.x * self->unk4c0.x + normal.y * self->unk4c0.y + normal.z * self->unk4c0.z;
                    float other_speed = normal.x * (*entry)->unk4c0.x + normal.y * (*entry)->unk4c0.y + normal.z * (*entry)->unk4c0.z;
                    float other_mass = (*entry)->unk4a4 / self->unk4a4;
                    float momentum = mass * speed + other_mass * other_speed;
                    float energy = speed * (speed * (mass - other_mass)) + other_speed * (2.0f * mass * speed);
                    float total = mass + other_mass;
                    float product = total * energy;
                    float new_speed = (momentum - square_root(momentum * momentum - product)) / total;
                    float new_other_speed = (momentum - mass * new_speed) / other_mass;
                    add_vector(self->unk4c0, multiply_vector(normal, new_speed - speed));
                    add_vector((*entry)->unk4c0, multiply_vector(normal, new_other_speed - other_speed));
                    (*entry)->unk4ec = self;
                    self->func_slot78(where, (*entry)->unk49d);
                    break;
                }
            }
        }

        entry++;
    }

    self->unk4ec = 0;
}

/**
 * @brief Called when the ball hits another ball; nothing to do here.
 * @param self Ball.
 */
void func_0026B5A0(void* self)
{
}

/**
 * @brief Compute the slope of the ground around a position.
 * @param unused Unused.
 * @param position Position on the ground.
 * @return Normal of the ground, in a shared buffer.
 */
void* get_ground_normal(void* unused, void* position)
{
    FieldVec4A left_point;
    FieldVec4A right_point;
    FieldVec4A front_point;
    FieldVec4A left_edge;
    FieldVec4A right_edge;
    front_point.x = 0.0f;
    front_point.y = 0.0f;
    front_point.z = 80.0f;
    right_point.x = 80.0f;
    right_point.y = 0.0f;
    right_point.z = -80.0f;
    left_point.x = -80.0f;
    left_point.y = 0.0f;
    left_point.z = -80.0f;
    set_points_on_ground(position, (LibVector4*)&front_point, 3, 0);
    left_edge = subtract_vector(left_point, front_point);
    right_edge = subtract_vector(right_point, front_point);

    if (D_1B6494 == 0)
    {
        D_1B6494 = 1;
    }

    vu0_cross_xyz_unit_w(g_ground_normal, &left_point, &right_point);
    lib_normalize4((float*)g_ground_normal);
    return g_ground_normal;
}

struct Battle26B710Object
{
    u8 unk00[0x4A0];
    float unk4a0;
    u8 unk4a4[0x1C];
    FieldVec4B unk4c0;
    FieldVec4B unk4d0;
};

/**
 * @brief Multiply x, y and z of two vectors.
 * @param left First vector; its w is kept.
 * @param right Second vector.
 * @return Product.
 */
static inline FieldVec4B operator*(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    result.x *= right.x;
    result.y *= right.y;
    result.z *= right.z;
    return result;
}

/**
 * @brief Return the dot product of x, y and z.
 * @param first First vector.
 * @param second Second vector.
 * @return Dot product.
 */
static inline float dot(const FieldVec4B& first, const FieldVec4B& second)
{
    return first.x * second.x + first.y * second.y + first.z * second.z;
}

/**
 * @brief Let a ball bounce off a surface.
 * @param self Ball.
 * @param normal Direction the surface faces.
 * @param bounce Share of the speed into the surface that is given back.
 * @param friction Share of that speed that is lost along the surface.
 */
void bounce_ball(Battle26B710Object* self, const FieldVec4B& normal, float bounce, float friction)
{
    FieldVec4B push;
    FieldVec4B slide;
    FieldVec4B contact;
    FieldVec4B rest;
    FieldVec4B spin;
    float speed = -1.0f * dot(normal, self->unk4c0);
    float blend = 0.5f;
    push = FieldVec4B(speed, speed, speed, speed) * normal;
    slide = self->unk4c0 + push;
    vu0_cross_xyz_unit_w(&spin, &normal, &self->unk4d0);
    func_004CF5E0(&spin);
    spin *= self->unk4a0 * self->unk4d0.w / 6.2831855f;
    float spin_length = vector_length(&spin);
    contact = spin * (1.0f - blend) + slide * blend;
    rest = slide * (1.0f - blend) + spin * blend;
    vu0_cross_xyz_unit_w(&self->unk4d0, &contact, &normal);
    float squared = self->unk4d0.z * self->unk4d0.z + (self->unk4d0.x * self->unk4d0.x + self->unk4d0.y * self->unk4d0.y);

    if (squared < 0.00001f)
    {
        self->unk4d0.x = 1.0f;
        self->unk4d0.y = 0.0f;
        self->unk4d0.z = 0.0f;
        self->unk4d0.w = 0.0f;
    }
    else
    {
        float scale = ee_rsqrt(1.0f, squared);
        self->unk4d0.x *= scale;
        self->unk4d0.y *= scale;
        self->unk4d0.z *= scale;
        self->unk4d0.w = 3.1415927f * (2.0f * (vector_length(&contact) / self->unk4a0));
    }

    float loss = friction * vector_length(&push);
    float length = vector_length(&rest);
    loss = ee_min(length, loss);
    self->unk4c0 = FieldVec4B(bounce, bounce, bounce, bounce) * push + rest * ((length - loss) / length);
}

class Battle26BD50Listener
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(FieldVec4B* value0);
};

struct Battle26BD50Shape
{
    u8 unk00[0x50];
    s8 unk50;
    s8 unk51;
    u8 unk52[0xF];
    s8 unk61;
};

struct Battle26BD50Entry
{
    u8 unk00;
    u8 unk01[0x7];
    Battle26BD50Shape* unk08;
    u8 unk0c[0x4];
};

struct Battle26BD50Counts
{
    u8 unk00[0x4];
    s32 unk04;
};

struct Battle26BD50Shapes
{
    u8 unk00[0x18];
    Battle26BD50Entry* unk18;
    u8 unk1c[0x4];
    Battle26BD50Counts* unk20;
};

class Battle26BD50Object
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70(FieldVec4B* value0);

    virtual void func_slot74(FieldVec4B* value0);

    u8 unk04[0x4C];
    Battle26BD50Shapes* unk50;
    u8 unk54[0x4];
    Battle26BD50Listener* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x260];
    u8 unk2d0[432];
    float unk480;
    u8 unk484[0xC];
    u8 unk490_0 : 1;
    u8 unk490_1 : 1;
    u8 unk490_2 : 1;
    u8 unk490_3 : 1;
    u8 unk490_4 : 1;
    u8 unk491[0x7];
    float unk498;
    u8 unk49c[0x10];
    float unk4ac;
    float unk4b0;
    float unk4b4;
    float unk4b8;
    s32 unk4bc;
    FieldVec4B unk4c0;
    u8 unk4d0[0x10];
    float unk4e0;
};

struct Battle26BD50Extent
{
    float x;
    float y;
    float z;
    s32 kind;
} __attribute__((aligned(16)));

struct Battle26BD50Record
{
    FieldVec4A unk00;
    FieldVec4A unk10;
};

struct Battle26BD50Transform
{
    u8 unk00[0x150];
    FieldVec4A unk150[4];
};

struct Battle26BD50Contact
{
    u8 unk00[0xC];
    Battle26BD50Record* unk0c;
    u8 unk10[0x4];
    Battle26BD50Transform* unk14;
};

extern Battle26BD50Contact D_50CB30;

/**
 * @brief Let an effect fade out.
 * @param self Effect to stop.
 * @param time Fade time; ignored if the effect fades out already.
 */
static inline void stop(Battle26BD50Object* self, float time)
{
    self->unk490_0 = 0;

    if (!self->unk490_4)
    {
        self->unk498 = time;
    }

    self->unk490_4 = 1;
}

/**
 * @brief Reset the state of all shapes.
 * @param shapes Shapes to change.
 */
static inline void reset_shapes(Battle26BD50Shapes* shapes)
{
    s32 count = shapes->unk20->unk04;

    for (s32 i = 0; i < count; i++)
    {
        Battle26BD50Entry* entry = &shapes->unk18[i];

        if (entry->unk00 == 0)
        {
            Battle26BD50Shape* shape = entry->unk08;
            shape->unk50 = 1;
            shape->unk61 = 0;
            shape->unk51 = 0;
        }
    }
}

/**
 * @brief Move a ball for one frame, with gravity and with bounces off obstacles, the ground and other balls.
 *
 * A ball that rests or stays stuck starts to fade out.
 *
 * @param self Ball.
 */
void move_ball(Battle26BD50Object* self)
{
    float ground;
    FieldVec4B position;
    FieldVec4B step;
    FieldVec4B next;
    FieldVec4B normal;
    FieldVec4B point;
    FieldVec4A extent;
    s32 hit = 0;
    position.set(self->unk60);
    float radius = self->unk480;
    BattleState* game = g_battle;
    float floor = game->ground_y;
    float speed = vector_length(&self->unk4c0);

    if (speed < self->unk4b8)
    {
        if (!(position.y + radius < floor))
        {
            stop(self, 120.0f);
        }

        if (self->unk4bc > 30)
        {
            stop(self, 120.0f);
        }
    }

    self->unk4e0 = speed / 30.0f;
    self->unk4e0 = ee_max(self->unk4e0, 10.0f);
    self->unk4e0 = ee_min(self->unk4e0, 50.0f);
    self->unk4c0.y += 980.0f * D_1B6690;
    float ticks = D_1B6690;
    step = FieldVec4B(ticks, ticks, ticks, ticks) * self->unk4c0;
    next = position + step;

    if (self->unk490_1)
    {
        BattleStage* map = g_battle->app->stage_holder->stage;
        g_shape_test_mask = 3;
        g_second_shape_test_mask = 1;
        self->unk58->func_slot20(&next);
        reset_shapes(self->unk50);

        if (func_0045F5A0(map->ground, self->unk2d0) != 0)
        {
            hit = 1;
            Battle26BD50Record* record = D_50CB30.unk0c;
            extent = record->unk00;
            point.set(record->unk10);
            Battle26BD50Transform* transform = D_50CB30.unk14;
            point.w = 1.0f;
            point = func_004CF830(point, transform->unk150);
            float top = point.y - extent.y;

            do
            {
                if ((*(s32*)&extent.w & 0xF) == 0)
                {
                    if (!(top <= position.y + radius))
                    {
                        clear_vector((LibVector4*)&normal);
                        normal.y = -1.0f;
                    }
                    else
                    {
                        normal.set(self->unk4c0);
                        normal.x *= -1.0f;
                        normal.y = 0.0f;
                        normal.z *= -1.0f;
                        float squared = normal.x * normal.x + normal.z * normal.z;

                        if (squared < 0.01f)
                        {
                            self->unk4c0.x *= -1.0f;
                            self->unk4c0.z *= -1.0f;
                            break;
                        }

                        squared = ee_rsqrt(1.0f, squared);
                        normal.x *= squared;
                        normal.z *= squared;

                        if (!(top <= next.y) && top < next.y + radius)
                        {
                            normal.y = -3.0f;
                            func_004CF5E0(&normal);
                        }
                    }
                }
                else
                {
                    normal.set(next);
                    normal -= point;
                    func_004CF5E0(&normal);
                }

                float blend = 0.5f;
                next = position + FieldVec4B(blend, blend, blend, blend) * step;

                if (dot(normal, self->unk4c0) <= 0.0f)
                {
                    bounce_ball((Battle26B710Object*)self, normal, self->unk4ac, blend * self->unk4b4);
                    self->func_slot74(&next);
                }

                next += self->unk4c0 * (1.0f - blend) * D_1B6690;
            } while (0); // TODO: only there for the break; the original was probably a helper of its own.
        }
    }

    if (g_battle->ground_y <= next.y + radius)
    {
        if (!battle_sample_ground_height(g_battle->app->stage_holder->stage, &next, (Battle265660Object3*)&ground))
        {
            if (self->unk490_3)
            {
                stop(self, 30.0f);
            }
        }

        float depth = next.y + radius - ground;

        if (!(depth <= 0.0f) && !(self->unk4c0.y < 0.0f))
        {
            float ratio = (step.y - depth) / step.y;
            ratio = ee_max(ratio, 1e-45f);
            next = position + FieldVec4B(ratio, ratio, ratio, ratio) * step;
            bounce_ball((Battle26B710Object*)self, *(FieldVec4B*)get_ground_normal(self, &next), self->unk4b0, self->unk4b4);
            next += self->unk4c0 * (1.0f - ratio) * D_1B6690;
            self->func_slot70(&next);
        }

        if (!(next.y + radius < ground))
        {
            next.y = ground - radius;
        }
    }

    if (self->unk490_2)
    {
        bounce_off_other_ball((Battle26B270Object2*)self, (FieldVec4A*)&next);
    }

    if (hit != 0)
    {
        self->unk4bc++;
    }
    else
    {
        self->unk4bc = 0;
    }

    self->unk60 = *(FieldVec4A*)&next;
    reset_shapes(self->unk50);
}

/**
 * @brief Called when the ball hits the ground; nothing to do here.
 * @param self Ball.
 */
void func_0026C720(void* self)
{
}

/**
 * @brief Called when the ball hits an obstacle; nothing to do here.
 * @param self Ball.
 */
void func_0026C730(void* self)
{
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Turn a ball by its spin.
 * @param self Ball.
 */
void spin_ball(BattleAttackBall* self)
{
    FieldVec4A rotation = self->rotation;
    FieldVec4A rotation_copy;
    FieldVec4A turned_copy;
    FieldVec4A turn;
    FieldVec4A turned;
    func_004CC1A0(&turn, self->spin.w / 2.0f * g_frame_seconds);
    float s = turn.w;
    float x = self->spin.x * s;
    float y = self->spin.y * s;
    float c = turn.z;
    float z = self->spin.z * s;
    turned.x = rotation.y * z + (rotation.w * x + c * rotation.x) - rotation.z * y;
    turned.y = rotation.z * x + (rotation.w * y + c * rotation.y) - rotation.x * z;
    turned.z = rotation.x * y + (rotation.w * z + c * rotation.z) - rotation.y * x;
    turned.w = rotation.w * c - rotation.x * x - rotation.y * y - rotation.z * z;
    turned_copy = turned;
    rotation = turned;
    rotation_copy = turned;
    lib_normalize_quaternion((FieldVec4B*)&rotation);
    self->rotation = rotation;
}
#pragma pop

/**
 * @brief Move and spin a ball, then hit the actors it touches.
 * @param self Ball.
 */
void step_ball(BattleAttackBall* self)
{
    move_ball((Battle26BD50Object*)self);
    spin_ball(self);

    if (self->contact_flags & 1)
    {
        hit_touched_actors((Battle268550Object4*)self);
    }
}

/**
 * @brief Run the ball's step with its stack in the scratchpad.
 * @param self Ball.
 */
void step_ball_on_scratchpad(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    step_ball((BattleAttackBall*)self);
    ee_restore_stack(stack);
}

struct Battle26C8D0Object2Bits490
{
    u8 bit0 : 1;
    u8 bit1 : 3;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle26C8D0Object2
{
    u8 unk00[0x290];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xC3];
    float unk368;
    u8 unk36c[0x3D];
    u8 unk3a9;
    u8 unk3aa[0xE6];
    union
    {
    u8 unk490;
    Battle26C8D0Object2Bits490 unk490_bits;
    };
    u8 unk491[0x3];
    float unk494;
    float unk498;
    u8 unk49c;
};

class Battle26C8D0Object
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Move an attack ball that lasts for a limited time, and let it blink before it disappears. */
void BattleAttackBall::update()
{
    Battle26C8D0Object2* self = (Battle26C8D0Object2*)this;
    u32 visible_frames;
    u32 blink_period;

    BattleStatus* status = g_battle->status;
    s32 mode = status->pause_flags;

    if (has_missing_bits(status->pause_flags, self->unk2a4) || status->phase >= 9)
    {
        return;
    }

    {
        {
            if (!has_missing_bits(mode, self->unk2a4) && status->phase < 9)
            {
                func_003B2750((Battle3B2750Object11*)self);
            }

            if (self->unk3a9 == 0)
            {
                if (g_battle->status->phase > 5 || !(self->unk368 <= self->unk494))
                {
                    self->unk490_bits.bit0 = 0;

                    if (self->unk490_bits.bit4 == 0)
                    {
                        self->unk498 = 120.0f;
                    }

                    self->unk490_bits.bit4 = 1;
                }

                if (g_battle->unk2c_bits.bit3 == 0)
                {
                    g_battle->unk2c_bits.bit3 = 1;
                    step_ball_on_scratchpad(self);
                    g_battle->unk2c_bits.bit3 = 0;
                }
                else
                {
                    step_ball((BattleAttackBall*)self);
                }

                self->unk368 += g_frame_ticks;
                self->unk494 -= g_frame_ticks;

                if (self->unk490_bits.bit4 != 0)
                {
                    float fade_time = self->unk498 - g_frame_ticks;
                    self->unk498 = fade_time;

                    if (fade_time < 60.0f)
                    {
                        visible_frames = 2;
                        blink_period = 4;
                    }
                    else
                    {
                        visible_frames = 4;
                        blink_period = 8;
                    }

                    if (self->unk49c < visible_frames)
                    {
                        battle_effect_body_set_visible((BattleEffectBody*)self, 1);
                    }
                    else
                    {
                        battle_effect_body_set_visible((BattleEffectBody*)self, 0);
                    }

                    self->unk49c++;
                    self->unk49c = self->unk49c % blink_period;

                    if (self->unk498 <= 0.0f)
                    {
                        ((Battle26C8D0Object*)self->unk290)->func_slot0C();
                    }
                }
            }
        }
    }
}

struct Battle26CB40Object2Bits490
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle26CB40Object2
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x1A4];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x30];
    Battle26CB40Object3* unk2d0;
    u8 unk2d4[0x7C];
    float unk350;
    u8 unk354[0x46];
    s8 unk39a;
    u8 unk39b[0x4];
    s8 unk39f;
    u8 unk3a0[0xE0];
    float unk480;
    u8 unk484[0xC];
    union
    {
    u8 unk490;
    Battle26CB40Object2Bits490 unk490_bits;
    };
    u8 unk491[0xF];
    float unk4a0;
    u8 unk4a4[0x4];
    float unk4a8;
};

struct Battle26CB40Object3
{
    u8 unk00[0x30];
    Battle26CB40Object5* unk30;
};

struct Battle26CB40Object5
{
    u8 unk00[0x1C];
    float unk1c;
};

/**
 * @brief Set up an effect and add it to the scene.
 * @param self Effect to set up.
 * @param object Object the effect belongs to.
 * @param value First setup value.
 * @param value2 Second setup value.
 * @param value3 Third setup value.
 * @return False if the setup fails or the scene has no room.
 */
static inline bool attach_effect(Battle26CB40Object2* self, void* object, s32 value, s32 value2, s32 value3)
{
    if (!load_effect((Battle3B31B0Object2*)self, object, value, value2, value3))
    {
        return false;
    }

    s32 result = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), self, 1, 2);

    if (result < 0)
    {
        return false;
    }

    self->unk290 = 2;
    self->unk294 = result;
    self->unk480 = 1.1f * self->unk2d0->unk30->unk1c;
    self->unk39a = 1;
    self->unk350 = 30.0f;
    self->unk39f = 0;
    return true;
}

/**
 * @brief Create the model of a ball, register it and compute its circumference.
 * @param self Ball to set up.
 * @param model Model data.
 * @param motion Motion data.
 * @param shape Collision shape data.
 * @param extra Passed on to the effect base.
 * @return 1 on success, otherwise 0.
 */
s32 set_up_attack_ball(Battle26CB40Object2* self, void* model, s32 motion, s32 shape, s32 extra)
{

    if (self->unk490_bits.bit5 != 0)
    {
        return 0;
    }

    if (!attach_effect(self, model, motion, shape, extra))
    {
        return 0;
    }

    self->unkeb = 0;
    func_002709E0((BattleEffectBody*)self, 0, 1);
    self->unk298 = 1;
    self->unk29c = 0x461C3C00;
    self->unk4a0 = 2.0f * (3.1415927f * self->unk480);
    float radius = self->unk480;
    self->unk4a8 = 1.1356858f * (radius * radius / 10000.0f);
    set_model_fog((BattleEffectBody*)(Battle270410Object*)self, 1);
    return 1;
}

struct Battle26CCA0Object
{
    s32 unk00;
    u8 unk04[0x14];
};

/** @brief Forget the balls of the previous battle. */
void clear_ball_table()
{
    g_ball_count = 0;
    s32 last_index = 0x1D;
    Battle26CCA0Object* entries = ((Battle26CCA0Object*)D_3E6704);

    do
    {
        *(s32*)((u8*)entries) = 0;
        *(s32*)((u8*)entries - 4) = 0;
        last_index -= 6;
        *(s32*)((u8*)entries - 8) = 0;
        *(s32*)((u8*)entries - 0xC) = 0;
        *(s32*)((u8*)entries - 0x10) = 0;
        *(s32*)((u8*)entries - 20) = 0;
        entries--;
    } while (last_index >= 0);
}

struct Battle26CCE0Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Show one of the common effect models at a position.
 * @param self Effect to set up.
 * @param position Where to show it.
 * @param index Entry of the common models; the next entry is its motion.
 * @return 1 on success, otherwise 0.
 */
s32 set_up_common_model_effect(BattleCommonModelEffect* self, Battle26CCE0Object2* position, s32 index)
{
    void* model = (void*)battle_get_indexed_entry(g_battle->app->item_effects->unk00, index);
    s32 motion = battle_get_indexed_entry(g_battle->app->item_effects->unk00, index + 1);
    self->has_light = 0;
    self->position = position->unk00;
    self->follows_owner_position = 0;
    self->follows_owner_rotation = 0;
    self->follows_owner_direction = 0;

    if (load_effect((Battle3B31B0Object2*)self, model, motion, 0, 0) == 0)
    {
        return 0;
    }

    s32 handle = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, self, 1, 2);

    if (handle < 0)
    {
        return 0;
    }

    self->unk290 = 2;
    self->unk294 = handle;
    self->unk458[0] = 1;
    self->ends_itself = 1;
    self->waits_for_particles = 1;
    self->unk298 = 3;
    self->unk29c = 0;
    return 1;
}
