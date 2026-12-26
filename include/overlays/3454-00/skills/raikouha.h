#ifndef SO3_OVERLAYS_3454_00_SKILLS_RAIKOUHA_H
#define SO3_OVERLAYS_3454_00_SKILLS_RAIKOUHA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class BattleRaikouhaEffect;
class BattleNelActor;

/** Battle object with vtable D_1606C0 in main data. */
class BattleRaikouhaEffect : public BattleGeneralFlightModel
{
public:
    virtual ~BattleRaikouhaEffect();

    virtual void update();

    virtual void on_hit_actor();

    /** @brief Let the lightning look for its next target: a random other opponent within 750 units, or else the nearest one. */
    void find_next_raikouha_target();

    /**
     * @brief Hit an actor without ending the flight, and go on to the next target if it was the one the lightning was after.
     * @param origin Point the hit comes from.
     * @param contact_point Point of contact.
     * @param actor Actor that was hit.
     */
    void hit_actor_with_raikouha(s32 origin, void* contact_point, s32 actor);
};

/**
 * @brief Update Raikouha: show the charge, then send out the lightning at frame 48. It lasts 180, 270 or 360 frames by the level of the ability.
 * @param actor Nel.
 */
void update_raikouha_skill(s32 actor);

#endif
