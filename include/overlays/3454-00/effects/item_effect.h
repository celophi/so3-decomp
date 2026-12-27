#ifndef SO3_OVERLAYS_3454_00_EFFECTS_ITEM_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_ITEM_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class LibLight;
class LibParticleCell;
struct Battle3C5190Object3;

/** One of the three shots of the blast attack. */
struct BattleBlastShot
{
    FieldVec4A drift_target;
    FieldVec4A direction;
    LibLight* light;
    LibParticleCell* cell;
    BattleActor* target;
    float drift_time;
    float timer;
    u8 state;
    u8 is_active;
    u8 unk36[0xA];
};

/** One of the five shots of the scatter attack. */
struct BattleScatterShot
{
    FieldVec4A position;
    FieldVec4A velocity;
    LibParticleCell* cell;
    float timer;
    float trail_timer;
    float trail_interval;
    float smoke_timer;
    u8 state;
    u8 has_landed;
    u8 is_active;
    u8 unk37[0x9];
};

/** One of the eight shots of the ring attacks. */
struct BattleRingShot
{
    FieldVec4A direction;
    LibLight* light;
    LibParticleCell* cell;
    float timer;
    float unk1c;
    s32 tail_index;
    u8 state;
    u8 is_active;
    u8 unk26[0xA];
};

/** One of the three shots of the homing attack. */
struct BattleHomingShot
{
    FieldVec4A position;
    FieldVec4A direction;
    BattleActor* target;
    LibLight* light;
    float turn_speed;
    float max_turn_speed;
    float timer;
    u8 state;
    u8 is_flying;
    u8 is_active;
    u8 emission_kind;
    u8 unk38[0x8];
};

class LibLight;
class BattleAddedAttackShot;
class BattleAddedBlastShots;
class BattleAddedScatterShots;
class BattleAddedRingShots;
struct BattleBlastShot;
struct Battle3BFB60Object17;
class BattleAddedRollingShot;
struct Battle3C0FB0Object;
class BattleAddedScatterShots;
struct BattleScatterShot;
class BattleAddedScatterShots;
struct Battle3C2260Object;
struct BattleRingShot;
struct BattleRingShot;
class BattleAddedRingShots;
struct Battle3C3900Object;
class BattleAddedHomingShots;
struct Battle3C46C0Object;
class BattleAddedDivingShot;
class BattleAddedRollingShot;
class FieldVec4A;
struct Battle3C5BB0Object;
class FieldVec4A;
/** Battle object with vtable D_16FE80 in main data. */
class BattleAddedBlastShots : public BattleAddedAttackShot
{
public:
    virtual ~BattleAddedBlastShots();

    virtual void update();

    /**
     * @brief Update one of the three shots that explode.
     *
     * A shot drifts to a random point, picks a random enemy, homes in on it and explodes. The explosion hits every
     * enemy around it.
     *
     * @param shot The shot.
     * @param index Index of the shot.
     */
    void update_added_blast_shot(BattleBlastShot* shot, u32 index);

    BattleBlastShot shots[3];
};

/** Battle object with vtable D_16FEE0 in main data. */
class BattleAddedScatterShots : public BattleAddedAttackShot
{
public:
    virtual ~BattleAddedScatterShots();

    virtual void update();

    /**
     * @brief Hit every enemy inside an upright cylinder.
     *
     * An actor can be hit again only after a pause.
     *
     * @param center Center of the cylinder.
     * @param radius Radius.
     * @param height Height.
     * TODO: My guess is that the last two numbers of the test are the radius and the height.
     */
    void hit_actors_in_cylinder(void* center, float radius, float height);

    /**
     * @brief Update one of the five shots that fall and burn.
     *
     * A shot flies in an arc, stays on the ground and hits the enemies around it for a second, then fades.
     *
     * @param shot The shot.
     * @param index Index of the shot.
     */
    void update_added_scatter_shot(BattleScatterShot* shot, u32 index);

    BattleScatterShot shots[5];
    LibLight* light;
    u8 unk384[0xC];
};

/** Battle object with vtable D_16FF40 in main data. */
class BattleAddedRingShots : public BattleAddedAttackShot
{
public:
    virtual ~BattleAddedRingShots();

    virtual void update();

    /**
     * @brief Update one shot of the ring.
     *
     * It flies outward, waits, turns to the target with a tail line behind it and homes in until it hits something.
     *
     * @param shot The shot.
     * @param index Index of the shot.
     */
    void update_added_ring_shot(BattleRingShot* shot, u32 index);

    /**
     * @brief Update one shot of a counter attack. It flies straight and hits the first enemy it meets.
     * @param shot The shot.
     * @param index Index of the shot.
     */
    void update_counter_ring_shot(BattleRingShot* shot, u32 index);

    BattleRingShot shots[8];
    s32 shot_count;
    u8 is_counter;
    u8 unk3c5[0xB];
};

/** Battle object with vtable D_16FFA0 in main data. */
class BattleAddedHomingShots : public BattleAddedAttackShot
{
public:
    virtual ~BattleAddedHomingShots();

    virtual void update();

    BattleHomingShot shots[3];
    s32 shot_count;
    u8 unk304[0xC];
};

struct BattleAddedAttackSettings;

/** Battle object with vtable D_170000 in main data. */
class BattleAddedDivingShot : public BattleAddedAttackShot
{
public:
    BattleAddedDivingShot()
    {
        unk250 = 0;
    }

    virtual ~BattleAddedDivingShot();

    virtual void update();

    /**
     * @brief Start a shot that first rises to a random point above the target.
     * @param params Target, owner, start position and damage.
     * @return One if the effect was started.
     */
    s32 start_added_diving_shot(BattleAddedAttackSettings* params);

    FieldVec4A dive_start;
    s32 unk250;
    u8 unk254[0xC];
};

struct BattleAddedAttackSettings;

/** Battle object with vtable D_170060 in main data. */
class BattleAddedRollingShot : public BattleAddedAttackShot
{
public:
    virtual ~BattleAddedRollingShot();

    virtual void update();

    /**
     * @brief Start a shot that is thrown up from the place of the hit.
     * @param params Target, owner, start position and damage.
     * @return One if the effect was started.
     */
    s32 start_added_rolling_shot(BattleAddedAttackSettings* params);

    Battle3C5190Object3* spin_node;
    float spin_speed;
    u8 unk248[0x8];
};

/**
 * @brief Start three shots that fly off in a ring from the place of the hit.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_blast_shots(BattleAddedRollingShot* self, BattleAddedAttackSettings* params);

void* func_003C0FB0(Battle3C0FB0Object* self);

/**
 * @brief Start five shots that fly from the place of the hit in random arcs.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_scatter_shots(BattleAddedScatterShots* self, BattleAddedAttackSettings* params);

void* func_003C2260(Battle3C2260Object* self);

/**
 * @brief Start shots that fly off in a full ring, from the place of the hit or from around the owner.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @param shot_count Number of shots, at most eight.
 * @param is_counter One for a counter attack, whose shots fly straight.
 * @return One if the effect was started.
 */
s32 start_added_ring_shots(BattleAddedRingShots* self, BattleAddedAttackSettings* params, s32 shot_count, u8 is_counter);

void* func_003C3900(Battle3C3900Object* self);

/**
 * @brief Start shots that go up from the place of the hit, each with a random target of the other side.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @param shot_count Number of shots, at most three.
 * @return One if the effect was started.
 */
s32 start_added_homing_shots(BattleAddedHomingShots* self, BattleAddedAttackSettings* params, s32 shot_count);

void* func_003C46C0(Battle3C46C0Object* self);

/**
 * @brief Get the place on the surface of an actor that faces a point.
 * @param self Unused.
 * @param actor The actor.
 * @param output Place on the surface.
 * @param point The point.
 */
void get_near_side_of_actor(void* self, Battle3C5BB0Object* actor, Battle3BFB60Object17* output, FieldVec4A* point);

/**
 * @brief Turn the flight direction toward the target, unless the target is down.
 * @param self Shot effect, which receives the direction.
 * @param turn_speed Greatest turn per frame, in radians.
 * @param position Position of the shot, or null for the effect's own.
 * @param direction Current direction, or null for the effect's own.
 */
void turn_shot_toward_target(BattleAddedAttackShot* self, float turn_speed, FieldVec4A* position, FieldVec4A* direction);

#endif
