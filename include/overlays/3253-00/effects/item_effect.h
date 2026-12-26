#ifndef SO3_OVERLAYS_3253_00_EFFECTS_ITEM_EFFECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_ITEM_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle3BFB60Object;
struct Battle3BFB60Object6;
struct Battle3BFB60Object9;
struct Battle3C1200Object4;
class Battle3C45D0Object2;

class Battle3C21B0Object;
class BattleAddedAttackShot;
class BattleAddedBlastShots;
class BattleAddedScatterShots;
class BattleAddedRingShots;
struct BattleBlastShot;
struct Battle3BFB60Object17;
struct Battle3C0670Object11;
struct Battle3C0FB0Object;
class BattleAddedScatterShots;
struct BattleScatterShot;
struct Battle3C1B60Object11;
struct Battle3C2260Object;
struct BattleRingShot;
struct Battle3C3010Object10;
struct Battle3C3900Object;
struct Battle3C3FC0Object7;
struct Battle3C46C0Object;
class BattleAddedDivingShot;
class BattleAddedRollingShot;
class FieldVec4A;
struct Battle3C5BB0Object;
class FieldVec4A;
struct Battle3C5C50Object5;
class FieldVec4A;
/** One of the three shots of the blast attack. */
struct BattleBlastShot
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    Battle3BFB60Object* light;
    Battle3BFB60Object9* cell;
    Battle3BFB60Object6* target;
    float unk2c;
    float unk30;
    u8 unk34;
    u8 unk35;
    u8 unk36[0xA];
};

/** One of the five shots of the scatter attack. */
struct BattleScatterShot
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    Battle3C1200Object4* cell;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37[0x9];
};

/** One of the eight shots of the ring attacks. */
struct BattleRingShot
{
    FieldVec4A unk00;
    void* cell;
    void* trail;
    float unk18;
    float unk1c;
    s32 grid_index;
    u8 unk24;
    u8 unk25;
    u8 unk26[0xA];
};

/** One of the three shots of the homing attack. */
struct BattleHomingShot
{
    FieldVec4A unk0;
    FieldVec4A unk10;
    u8 unk20[0x4];
    Battle3C45D0Object2* light;
    float unk28;
    float unk2c;
    float unk30;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u8 unk38[0x8];
};

/** Battle object with vtable D_169C10 in main data. */
class BattleAddedBlastShots : public BattleAddedAttackShot
{
public:
    BattleAddedBlastShots();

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

/** Battle object with vtable D_169C70 in main data. */
class BattleAddedScatterShots : public BattleAddedAttackShot
{
public:
    BattleAddedScatterShots();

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
    Battle3C21B0Object* light;
    u8 unk384[0xC];
};

/** Battle object with vtable D_169CD0 in main data. */
class BattleAddedRingShots : public BattleAddedAttackShot
{
public:
    BattleAddedRingShots();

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

/** Battle object with vtable D_169D30 in main data. */
class BattleAddedHomingShots : public BattleAddedAttackShot
{
public:
    BattleAddedHomingShots();

    virtual ~BattleAddedHomingShots();

    virtual void update();

    BattleHomingShot shots[3];
    s32 shot_count;
    u8 unk304[0xC];
};

struct BattleAddedAttackSettings;

/** Battle object with vtable D_169D90 in main data. */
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

/** Battle object with vtable D_169DF0 in main data. */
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

    void* spin_node;
    float spin_speed;
    u8 unk248[0x8];
};

/**
 * @brief Start three shots that fly off in a ring from the place of the hit.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_blast_shots(Battle3C0670Object11* self, BattleAddedAttackSettings* params);

void* func_003BC4A0(Battle3C0FB0Object* self);

/**
 * @brief Start five shots that fly from the place of the hit in random arcs.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_scatter_shots(Battle3C1B60Object11* self, BattleAddedAttackSettings* params);

void* func_003BD850(Battle3C2260Object* self);

/**
 * @brief Start shots that fly off in a full ring, from the place of the hit or from around the owner.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @param shot_count Number of shots, at most eight.
 * @param is_counter One for a counter attack, whose shots fly straight.
 * @return One if the effect was started.
 */
s32 start_added_ring_shots(Battle3C3010Object10* self, BattleAddedAttackSettings* params, s32 shot_count, u8 is_counter);

void* func_003BEF60(Battle3C3900Object* self);

/**
 * @brief Start shots that go up from the place of the hit, each with a random target of the other side.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @param shot_count Number of shots, at most three.
 * @return One if the effect was started.
 */
s32 start_added_homing_shots(Battle3C3FC0Object7* self, BattleAddedAttackSettings* params, s32 shot_count);

void* func_003BFE40(Battle3C46C0Object* self);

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
void turn_shot_toward_target(BattleAddedAttackShot* self, float turn_speed, FieldVec4A* position, Battle3C5C50Object5* direction);

#endif
