#ifndef SO3_OVERLAYS_3454_00_SKILLS_AERIAL_RAID_H
#define SO3_OVERLAYS_3454_00_SKILLS_AERIAL_RAID_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

class BattleCliffActor;
class BattleCliffActor;

/** Battle object with vtable D_160EC0 in main data. */
class BattleAerialRaidEffect : public BattleGeneralAttack
{
public:
    virtual ~BattleAerialRaidEffect();

    /**
     * @brief Start one of the two endings of the Aerial Raid attack and place it at the actor.
     * @param phase New phase of the attack. Ten holds the attack at its next stop, any other value jumps to the second ending.
     * @param distance How far behind the actor the attack starts.
     */
    void start_aerial_raid_ending(u8 phase, float distance);

    virtual void update();
};

#endif
