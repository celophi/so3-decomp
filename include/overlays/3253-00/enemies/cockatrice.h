#ifndef SO3_OVERLAYS_3253_00_ENEMIES_COCKATRICE_H
#define SO3_OVERLAYS_3253_00_ENEMIES_COCKATRICE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleCockatriceActor;
struct Battle32F6D0Object6;
class FieldVec4A;
class FieldVec4A;

class BattleBreathObject;

/** Battle object with vtable D_15F7D0 in main data. */
class BattleCockatriceRockfall : public BattleGeneralFlightModel
{
public:
    BattleCockatriceRockfall()
    {
        has_landed = 0;
    }

    virtual ~BattleCockatriceRockfall();

    virtual void update();

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    /** @brief Note that the rock has reached the ground. */
    void land_rockfall();

    u8 has_landed;
    u8 unk2d1[0xF];
    FieldVec4A fixed_rotation;
};

/** Battle object with vtable D_15F860 in main data. */
class BattleCockatriceActor : public BattleEnemyActor
{
public:
    BattleCockatriceActor();

    virtual ~BattleCockatriceActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    BattleBreathObject* breath;
    float breath_time;
    u8 unk2f9c[0x4];
};

/**
 * @brief Drop a rock.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape.
 * @param position Start of the rock.
 * @param direction Direction of the fall.
 * @param velocity Velocity.
 */
void drop_cockatrice_rock(BattleCockatriceActor* self, Battle32F6D0Object6* files, FieldVec4A* position, FieldVec4A* direction, FieldVec4A* velocity);

#endif
