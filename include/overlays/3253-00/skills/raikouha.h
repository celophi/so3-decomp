#ifndef SO3_OVERLAYS_3253_00_SKILLS_RAIKOUHA_H
#define SO3_OVERLAYS_3253_00_SKILLS_RAIKOUHA_H

#include "types.h"

class BattleRaikouhaEffect;
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class BattleNelActor;

class BattleActor;

/** Battle object with vtable D_15BCE0 in main data. */
class BattleRaikouhaEffect : public BattleGeneralFlightModel
{
public:
    virtual ~BattleRaikouhaEffect();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /** @brief Let the lightning look for its next target: a random other opponent within 750 units, or else the nearest one. */
    void find_next_raikouha_target();

    /**
     * @brief Hit an actor without ending the flight, and go on to the next target if it was the one the lightning was after.
     * @param origin Point the hit comes from.
     * @param contact_point Point of contact.
     * @param actor Actor that was hit.
     */
    void hit_actor_with_raikouha(s32 origin, void* contact_point, BattleActor* actor);
};

#endif
