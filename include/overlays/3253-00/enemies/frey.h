#ifndef SO3_OVERLAYS_3253_00_ENEMIES_FREY_H
#define SO3_OVERLAYS_3253_00_ENEMIES_FREY_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

struct Battle30BE20Object7;
struct Battle30BE20Object8;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_15D340 in main data. */
class BattleFreyShot : public BattleGeneralFlightModel
{
public:
    BattleFreyShot()
    {
        unk2d4 = 0;
        shooter = 0;
    }

    virtual ~BattleFreyShot();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    void* shooter;
    s32 unk2d4;
    u8 unk2d8[0x8];
};

/** Battle object with vtable D_15D250 in main data. */
class BattleFreyActor : public BattleEnemyActor
{
public:
    BattleFreyActor();

    virtual ~BattleFreyActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_special_attack_1();

    u8 unk2f90[0x4];
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> effect;
    u8 unk2fb4[0xC];
};

/**
 * @brief Shoot one shot from her body. The table entry for the current shot gives the direction.
 * @param self Enemy that acts.
 * @param ref Receives the handle of the shot. May be null.
 * @return The shot, or 0 when it could not be created.
 */
s32 shoot_freya_shot(Battle30BE20Object7* self, Battle30BE20Object8* ref);

#endif
