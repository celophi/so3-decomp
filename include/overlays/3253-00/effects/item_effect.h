#ifndef SO3_OVERLAYS_3253_00_EFFECTS_ITEM_EFFECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_ITEM_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle3C21B0Object;
class BattleClass15EDC0;
class BattleClass16FE80;
class BattleClass16FEE0;
class BattleClass16FF40;
struct Battle3BFB60Object16;
struct Battle3BFB60Object17;
struct Battle3C0670Object11;
struct Battle3C0670Object12;
struct Battle3C0FB0Object;
struct Battle3C1200Object10;
struct Battle3C1200Object11;
struct Battle3C1B60Object11;
struct Battle3C1B60Object12;
struct Battle3C2260Object;
struct Battle3C2310Object10;
struct Battle3C2740Object12;
struct Battle3C3010Object10;
struct Battle3C3010Object11;
struct Battle3C3900Object;
struct Battle3C3FC0Object7;
struct Battle3C3FC0Object8;
struct Battle3C46C0Object;
struct Battle3C4E70Object3;
struct Battle3C4E70Object4;
struct Battle3C58C0Object3;
struct Battle3C58C0Object4;
struct Battle3C5BB0Object3;
struct Battle3C5BB0Object;
struct Battle3C5C50Object4;
struct Battle3C5C50Object5;
struct Battle3C5D60Object3;

/** One of the three shots of the blast attack. */
struct BattleBlastShot
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    void* light;
    void* cell;
    void* target;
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
    void* cell;
    u8 unk24[0x10];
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
    u8 unk18[0x8];
    s32 grid_index;
    u8 unk24;
    u8 unk25;
    u8 unk26[0xA];
};

/** One of the three shots of the homing attack. */
struct BattleHomingShot
{
    u8 unk00[0x24];
    void* light;
    u8 unk28[0xE];
    u8 unk36;
    u8 unk37[0x9];
};

/** Battle object with vtable D_169C10 in main data. */
class BattleClass16FE80 : public BattleClass15EDC0
{
public:
    BattleClass16FE80();

    virtual ~BattleClass16FE80();

    virtual void update();

    BattleBlastShot shots[3];
};

/** Battle object with vtable D_169C70 in main data. */
class BattleClass16FEE0 : public BattleClass15EDC0
{
public:
    BattleClass16FEE0();

    virtual ~BattleClass16FEE0();

    virtual void update();

    BattleScatterShot shots[5];
    Battle3C21B0Object* light;
    u8 unk384[0xC];
};

/** Battle object with vtable D_169CD0 in main data. */
class BattleClass16FF40 : public BattleClass15EDC0
{
public:
    BattleClass16FF40();

    virtual ~BattleClass16FF40();

    virtual void update();

    BattleRingShot shots[8];
    s32 shot_count;
    u8 is_counter;
    u8 unk3c5[0xB];
};

/** Battle object with vtable D_169D30 in main data. */
class BattleClass16FFA0 : public BattleClass15EDC0
{
public:
    BattleClass16FFA0();

    virtual ~BattleClass16FFA0();

    virtual void update();

    BattleHomingShot shots[3];
    s32 shot_count;
    u8 unk304[0xC];
};

/** Battle object with vtable D_169D90 in main data. */
class BattleClass170000 : public BattleClass15EDC0
{
public:
    BattleClass170000()
    {
        unk250 = 0;
    }

    virtual ~BattleClass170000();

    virtual void update();

    FieldVec4A dive_start;
    s32 unk250;
    u8 unk254[0xC];
};

/** Battle object with vtable D_169DF0 in main data. */
class BattleClass170060 : public BattleClass15EDC0
{
public:
    virtual ~BattleClass170060();

    virtual void update();

    void* spin_node;
    float spin_speed;
    u8 unk248[0x8];
};

/**
 * @brief Update one of the three shots that explode.
 *
 * A shot drifts to a random point, picks a random enemy, homes in on it and explodes. The explosion hits every
 * enemy around it.
 *
 * @param self Effect that owns the shots.
 * @param shot The shot.
 * @param index Index of the shot.
 */
void update_added_blast_shot(BattleClass16FE80* self, Battle3BFB60Object16* shot, u32 index);

/**
 * @brief Start three shots that fly off in a ring from the place of the hit.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_blast_shots(Battle3C0670Object11* self, Battle3C0670Object12* params);

void* func_003BC4A0(Battle3C0FB0Object* self);

/**
 * @brief Hit every enemy inside an upright cylinder.
 *
 * An actor can be hit again only after a pause.
 *
 * @param self Shot effect.
 * @param center Center of the cylinder.
 * @param radius Radius.
 * @param height Height.
 * TODO: My guess is that the last two numbers of the test are the radius and the height.
 */
void hit_actors_in_cylinder(BattleClass16FEE0* self, void* center, float radius, float height);

/**
 * @brief Update one of the five shots that fall and burn.
 *
 * A shot flies in an arc, stays on the ground and hits the enemies around it for a second, then fades.
 *
 * @param self Effect that owns the shots.
 * @param shot The shot.
 * @param index Index of the shot.
 */
void update_added_scatter_shot(Battle3C1200Object10* self, Battle3C1200Object11* shot, u32 index);

/**
 * @brief Start five shots that fly from the place of the hit in random arcs.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_scatter_shots(Battle3C1B60Object11* self, Battle3C1B60Object12* params);

void* func_003BD850(Battle3C2260Object* self);

/**
 * @brief Update one shot of a counter attack. It flies straight and hits the first enemy it meets.
 * @param self Effect that owns the shots.
 * @param shot The shot.
 * @param index Index of the shot.
 */
void update_counter_ring_shot(BattleClass16FF40* self, Battle3C2310Object10* shot, u32 index);

/**
 * @brief Update one shot of the ring.
 *
 * It flies outward, waits, turns to the target with a tail line behind it and homes in until it hits something.
 *
 * @param self Effect that owns the shots.
 * @param shot The shot.
 * @param index Index of the shot.
 */
void update_added_ring_shot(BattleClass16FF40* self, Battle3C2740Object12* shot, u32 index);

/**
 * @brief Start shots that fly off in a full ring, from the place of the hit or from around the owner.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @param shot_count Number of shots, at most eight.
 * @param is_counter One for a counter attack, whose shots fly straight.
 * @return One if the effect was started.
 */
s32 start_added_ring_shots(Battle3C3010Object10* self, Battle3C3010Object11* params, s32 shot_count, u8 is_counter);

void* func_003BEF60(Battle3C3900Object* self);

/**
 * @brief Start shots that go up from the place of the hit, each with a random target of the other side.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @param shot_count Number of shots, at most three.
 * @return One if the effect was started.
 */
s32 start_added_homing_shots(Battle3C3FC0Object7* self, Battle3C3FC0Object8* params, s32 shot_count);

void* func_003BFE40(Battle3C46C0Object* self);

/**
 * @brief Start a shot that first rises to a random point above the target.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_diving_shot(Battle3C4E70Object3* self, Battle3C4E70Object4* params);

/**
 * @brief Start a shot that is thrown up from the place of the hit.
 * @param self Shot effect.
 * @param params Target, owner, start position and damage.
 * @return One if the effect was started.
 */
s32 start_added_rolling_shot(Battle3C58C0Object3* self, Battle3C58C0Object4* params);

/**
 * @brief Find an actor of one side near a point and remember it together with the place of the hit.
 * @param self Shot effect.
 * @param point Position to test.
 * @param side Side of the actors to test.
 * @param distance Greatest distance.
 * @return One if there is such an actor.
 */
u8 find_shot_hit(BattleClass15EDC0* self, void* point, u8 side, float distance);

/**
 * @brief Get the place on the surface of an actor that faces a point.
 * @param self Unused.
 * @param actor The actor.
 * @param output Place on the surface.
 * @param point The point.
 */
void get_near_side_of_actor(void* self, Battle3C5BB0Object* actor, Battle3BFB60Object17* output, Battle3C5BB0Object3* point);

/**
 * @brief Turn the flight direction toward the target, unless the target is down.
 * @param self Shot effect, which receives the direction.
 * @param turn_speed Greatest turn per frame, in radians.
 * @param position Position of the shot, or null for the effect's own.
 * @param direction Current direction, or null for the effect's own.
 */
void turn_shot_toward_target(BattleClass15EDC0* self, float turn_speed, Battle3C5C50Object4* position, Battle3C5C50Object5* direction);

/**
 * @brief Set the flight direction from where the target is.
 *
 * The modes are: 1 away on the level, 2 toward it but rising or falling the other way, 3 straight at it, 4 away
 * and up, 5 away in a high arc, 6 random and up.
 *
 * @param self Shot effect, which receives the direction.
 * @param mode Mode, 1 to 6. Others mean straight away from the target.
 * @param position Position of the shot, or null for the effect's own.
 */
void set_shot_direction(BattleClass15EDC0* self, u32 mode, Battle3C5D60Object3* position);

#endif
