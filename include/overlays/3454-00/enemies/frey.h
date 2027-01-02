#ifndef SO3_OVERLAYS_3454_00_ENEMIES_FREY_H
#define SO3_OVERLAYS_3454_00_ENEMIES_FREY_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleFreyActor;

struct Battle30BE20Object8;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_1621F0 in main data. */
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

    /**
     * @brief Hit an actor. Only the first hit counts, but the shot flies on.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_frey_shot(s32 origin, void* point, void* hit_actor);

    void* shooter;
    s32 unk2d4;
    u8 unk2d8[0x8];
};

/** Battle object with vtable D_162E50 in main data. */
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
s32 shoot_freya_shot(BattleFreyActor* self, Battle30BE20Object8* ref);

#endif
