#ifndef SO3_OVERLAYS_3253_00_SKILLS_AERIAL_RAID_H
#define SO3_OVERLAYS_3253_00_SKILLS_AERIAL_RAID_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

class BattleCliffActor;

/** Battle object with vtable D_15C4C0 in main data. */
class BattleAerialRaidEffect : public BattleGeneralAttack
{
public:
    virtual ~BattleAerialRaidEffect();

    virtual void update();

    /**
     * @brief Start one of the two endings of the Aerial Raid attack and place it at the actor.
     * @param step New step of the attack. Ten holds the attack at its next stop, any other value jumps to the second ending.
     */
    void start_aerial_raid_ending(u8 step);
};

#endif
