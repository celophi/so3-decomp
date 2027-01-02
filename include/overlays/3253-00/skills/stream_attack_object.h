#ifndef SO3_OVERLAYS_3253_00_SKILLS_STREAM_ATTACK_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_STREAM_ATTACK_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class BattleActor;
class BattleRogerActor;
struct BattleIndexedData;

class FieldVec4A;

/** Battle object with vtable D_15BC70 in main data. */
class BattleStreamAttackEffect : public BattleEffect
{
public:
    virtual ~BattleStreamAttackEffect();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /**
     * @brief Hit an actor with a strong push to the side, and keep it in the list of actors the shell can follow.
     * @param origin Point the hit comes from.
     * @param contact_point Point of contact.
     * @param actor Actor that was hit.
     */
    void hit_actor_with_stream_attack(FieldVec4A* origin, const FieldVec4A* contact_point, BattleActor* actor);

    BattleIndexedData* record;
    BattleActor* hit_actors[11];
    s32 hit_actor_count;
    u8 has_shell_target;
    u8 unk485[0xB];
};

class FieldVec4A;

/** Battle object with vtable D_15BBE0 in main data. */
class BattleStreamAttackShell : public BattleGeneralFlightModel
{
public:
    virtual ~BattleStreamAttackShell();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /**
     * @brief Show a burst where the shell hits, apply the hit and tell Roger that the shell has landed.
     * @param origin Point the hit comes from.
     * @param contact_point Point of contact.
     * @param actor Actor that was hit.
     */
    void hit_actor_with_stream_shell(FieldVec4A* origin, FieldVec4A* contact_point, BattleActor* actor);

    BattleIndexedData* record;
    u8 unk2c4[0xC];
};

#endif
