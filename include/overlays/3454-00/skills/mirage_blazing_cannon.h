#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_BLAZING_CANNON_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_BLAZING_CANNON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2EB470Object11;
class BattleMirageActor;

/** Battle object with vtable D_161740 in main data. */
class BattleBlazingCannonShot : public BattleGeneralFlight
{
public:
    virtual ~BattleBlazingCannonShot();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);
};

/**
 * @brief Run Mirage's Blazing Cannon. She rushes at the target, and if she reaches an opponent she hits it several times and shoots from both hands. The shots repeat for as long as the player chains it.
 * @param self Actor to work on.
 */
void update_mirage_blazing_cannon(Battle2EB470Object11* self);

#endif
