#ifndef SO3_OVERLAYS_3454_00_EFFECTS_ITEM_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_ITEM_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle3C5190Object3;

class LibLight;
class BattleAddedAttackShot;
class BattleAddedBlastShots;
class BattleAddedScatterShots;
class BattleAddedRingShots;
struct Battle3BFB60Object16;
struct Battle3BFB60Object17;
class BattleAddedRollingShot;
struct Battle3C0FB0Object;
class BattleAddedScatterShots;
struct Battle3C1200Object11;
class BattleAddedScatterShots;
struct Battle3C2260Object;
struct Battle3C2310Object10;
struct Battle3C2740Object12;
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
    void update_added_blast_shot(Battle3BFB60Object16* shot, u32 index);

    u8 unk240[0x10];
    FieldVec4A unk250;
    void* unk260;
    void* unk264;
    void* unk268;
    float unk26c;
    float unk270;
    u8 unk274;
    u8 unk275;
    u8 unk276[0x8A];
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
    void update_added_scatter_shot(Battle3C1200Object11* shot, u32 index);

    FieldVec4A unk240;
    FieldVec4A unk250;
    void* unk260;
    float unk264;
    float unk268;
    float unk26c;
    float unk270;
    u8 unk274;
    u8 unk275;
    u8 unk276;
    u8 unk277[0x29];
    s32 unk2a0;
    u8 unk2a4[0x12];
    s8 unk2b6;
    u8 unk2b7[0x29];
    s32 unk2e0;
    u8 unk2e4[0x12];
    s8 unk2f6;
    u8 unk2f7[0x29];
    s32 unk320;
    u8 unk324[0x12];
    s8 unk336;
    u8 unk337[0x29];
    s32 unk360;
    u8 unk364[0x12];
    s8 unk376;
    u8 unk377[0x9];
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
    void update_added_ring_shot(Battle3C2740Object12* shot, u32 index);

    /**
     * @brief Update one shot of a counter attack. It flies straight and hits the first enemy it meets.
     * @param shot The shot.
     * @param index Index of the shot.
     */
    void update_counter_ring_shot(Battle3C2310Object10* shot, u32 index);

    FieldVec4A unk240;
    void* unk250;
    void* unk254;
    float unk258;
    float unk25c;
    s32 unk260;
    u8 unk264;
    u8 unk265;
    u8 unk266[0x15A];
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

    u8 unk240[0x24];
    void* unk264;
    u8 unk268[0x98];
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
