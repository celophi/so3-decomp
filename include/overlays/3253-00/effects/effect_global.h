#ifndef SO3_OVERLAYS_3253_00_EFFECTS_EFFECT_GLOBAL_H
#define SO3_OVERLAYS_3253_00_EFFECTS_EFFECT_GLOBAL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_actor.h"

struct Battle3AC3F0Object5;
struct Battle3AC5F0Object5;
class BattleActor;
struct Battle3ACC50Object;
class BattleActor;
class LibTransform;
struct Battle3AD110Object2;
struct Battle3AD460Object;
struct Battle3AD460Object2;
class FieldVec4A;
class BattleActor;
class BattleEnemyActor;
class BattleSequencer;
class FieldVec4A;
struct LibVector4;

/**
 * @brief Get the side an actor fights on.
 * @param actor Actor.
 * @return One for an enemy, zero for a party member.
 */
static inline u8 get_actor_side(const BattleActor* actor)
{
    return actor->is_enemy;
}

/** Particles of an emitter: one entry of flags for each. */
struct BattleEmitterCells
{
    u8 unk00[0x4];
    s32 count;
    s64* cells;
};

/** View of the particle pool of an emitter. */
class BattleEmitterPool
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

    virtual BattleEmitterCells* func_slot30();
};

struct BattleEmitterParticles
{
    u8 unk00[0xA80];
    BattleEmitterPool* pool;
};

struct BattleEmitterView
{
    u8 unk0[0x270];
    FieldVec4A unk270;
    u8 unk280[0x100];
    float unk380;
    float unk384;
    u8 unk388[0x8];
    float unk390;
    float unk394;
    u8 unk398[0x4C];
    BattleEmitterParticles* particles;
};

/**
 * @brief Report whether an emitter still shows particles.
 * @param emitter Emitter to test, or null.
 * @return True if a particle is alive.
 */
static inline bool has_emitter_particles(BattleEmitterView* emitter)
{
    if (emitter != 0)
    {
        BattleEmitterCells* cells = emitter->particles->pool->func_slot30();

        if (cells != 0)
        {
            s32 count = cells->count;
            s64* cell = cells->cells;

            for (s32 i = 0; i < count; cell++, i++)
            {
                if (*cell != 0)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

/**
 * @brief Get the height of the ground below a position.
 * @param self Position to start from.
 * @return Height of the ground, or zero outside the stage.
 */
float get_ground_height(void* self);

/**
 * @brief Move a list of points to the height of the ground.
 * @param self Not used.
 * @param points Points to move.
 * @param count Number of points.
 * @param mode Zero to replace the height, one to add the ground to it, two to subtract the ground from it.
 */
void set_points_on_ground(void* self, LibVector4* points, s32 count, u8 mode);

/**
 * @brief Get the angle of the line from one point to another.
 * @param start First point.
 * @param end Second point.
 * @param is_vertical 1 for the angle above the ground, 0 for the angle around the up axis.
 * @return Angle in radians.
 */
float battle_get_angle_between(FieldVec4A* start, FieldVec4A* end, u8 is_vertical);

/**
 * @brief Turn the pitch of a direction toward a goal.
 * @param start Where the direction starts.
 * @param goal Point to turn to.
 * @param direction Current direction.
 * @param max_angle Largest turn in radians.
 * @return Sine of the new pitch, which is the height of the direction.
 */
float turn_pitch_toward(void* start, void* goal, void* direction, float max_angle);

/**
 * @brief Turn a direction around the up axis toward a goal. It takes the shorter way.
 * @param start Where the direction starts.
 * @param goal Point to turn to.
 * @param direction Direction to turn.
 * @param max_angle Largest turn in radians.
 */
void turn_yaw_toward(void* start, void* goal, FieldVec4A* direction, float max_angle);

/**
 * @brief Turn a direction toward a goal with separate limits for sideways and up.
 * @param self Position to start from.
 * @param goal Position to turn to.
 * @param direction Direction to change.
 * @param yaw_step Largest sideways turn.
 * @param pitch_step Largest turn up or down.
 */
void turn_direction_by_yaw_pitch(void* self, void* goal, FieldVec4A* direction, float yaw_step, float pitch_step);

/**
 * @brief Start a sequence at a transform.
 * @param self Transform the sequence follows, or null.
 * @param data Sequence data.
 * @param owns_transform Nonzero to delete the transform with the sequence.
 * @return The sequencer, or null if it could not start.
 */
BattleSequencer* start_transform_sequencer(LibTransform* self, void* data, s32 owns_transform);

/**
 * @brief Start a sequence at an actor.
 * @param self Actor to work on.
 * @param data Sequence data.
 * @return The sequencer, or null if it could not start.
 */
void* start_actor_sequencer(BattleEnemyActor* self, void* data);

/**
 * @brief Create a sequencer for an actor and add it to the sequencer manager.
 * @param actor Actor the commands work on.
 * @param data Sequence data. Null creates nothing.
 * @return The sequencer, or null when there is no data or no free slot.
 */
BattleSequencer* battle_start_sequencer(void* actor, void* data);

/**
 * @brief Copy data into a new block. The copy starts at the first address in the block that is a multiple of 128.
 * @param data Data to copy.
 * @param size Size of the data in bytes.
 * @return The new block, or zero when memory ran out.
 */
s32 battle_copy_aligned(s32 data, s32 size);

/**
 * @brief Walk along a ray and store the first hit point and its distance. The distance is minus one when nothing was hit.
 * @param query Ray with start, direction, length and step.
 */
void trace_battle_ray(Battle3AD110Object2* query);

/**
 * @brief Trace a ray with the stack on the scratchpad.
 * @param query Ray with start, direction, length and step.
 */
void trace_battle_ray_on_scratchpad(void* query);

/**
 * @brief Follow a ray until it hits something.
 * @param self Start of the ray.
 * @param direction Direction of the ray.
 * @param hit_point Receives the position of the hit.
 * @param hits_actors Nonzero to stop at actors too.
 * @param ignored_actor Actor the ray passes through, or null.
 * @param uses_scratchpad Nonzero to allow the fast stack.
 * @param length Longest distance.
 * @param step Distance between two tests.
 * @return Distance to the hit, or minus one if nothing was hit.
 */
float cast_battle_ray(void* self, void* direction, void* hit_point, s32 hits_actors, void* ignored_actor, s32 uses_scratchpad, float length, float step);

/**
 * @brief Get the angle between where an actor looks and where another object is, seen from above.
 * @param self Actor that looks.
 * @param other Object to look at.
 * @return Angle in radians.
 */
float battle_get_angle_to(Battle3AD460Object* self, Battle3AD460Object2* other);

/**
 * @brief Find the point that is closest to a position.
 * @param self Position to start from.
 * @param points Points to compare.
 * @param count Number of points.
 * @param distance Receives the distance to the point, or null.
 * @return Index of the point.
 */
s32 find_nearest_point(void* self, void* points, s32 count, void* distance);

/**
 * @brief Report whether a player controls the actor.
 * @param self Actor to work on.
 * @return True for a player, false for the computer.
 * TODO: My guess is that the other control kind is the computer, because versus battles compare it with that one value only.
 */
static inline bool func_003AC860(BattleActor* self)
{
    return self->is_player_controlled() != 0;
}

/**
 * @brief Find out on which side of an actor there is more room.
 * @param actor Actor in the middle.
 * @param side_direction Receives the direction of the chosen side, or null.
 * @param angle Angle between the actor's facing and each side.
 * @return One or zero for the chosen side.
 */
s32 choose_open_side(void* actor, void* side_direction, float angle);

/**
 * @brief Report whether an actor's edge is within range, ignoring height.
 * @param self Center of the range.
 * @param actor Actor to test.
 * @param range Distance on the ground.
 * @return One if the actor is in range, zero otherwise.
 */
u8 is_actor_in_range(FieldVec4A* self, BattleActor* actor, float range);

/**
 * @brief Report whether an actor's edge is within range on the ground and in height.
 * @param self Center of the range.
 * @param actor Actor to test.
 * @param range Distance on the ground.
 * @param height_range Largest height difference.
 * @return One if the actor is in range, zero otherwise.
 */
u8 is_actor_in_cylinder(FieldVec4A* self, BattleActor* actor, float range, float height_range);

/**
 * @brief Test whether a point is within a distance of an actor. The actor counts as an upright cylinder.
 * @param point Point to test.
 * @param actor Actor to test.
 * @param distance Largest distance from the cylinder.
 * @return One when the point is near the actor.
 */
u8 battle_point_near_actor(Battle3ACC50Object* point, BattleActor* actor, float distance);

#endif
