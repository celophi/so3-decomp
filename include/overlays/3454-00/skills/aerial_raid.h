#ifndef SO3_OVERLAYS_3454_00_SKILLS_AERIAL_RAID_H
#define SO3_OVERLAYS_3454_00_SKILLS_AERIAL_RAID_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

class Battle2DB2C0Object5;
class BattleCliffActor;
struct Battle2DB080Object;

/** Battle object with vtable D_160EC0 in main data. */
class BattleAerialRaidEffect : public BattleGeneralAttack
{
public:
    virtual ~BattleAerialRaidEffect();

    virtual void update();
};

/**
 * @brief Start one of the two endings of the Aerial Raid attack and place it at the actor.
 * @param self Effect to work on.
 * @param phase New phase of the attack. Ten holds the attack at its next stop, any other value jumps to the second ending.
 * @param distance How far behind the actor the attack starts.
 */
void start_aerial_raid_ending(Battle2DB080Object* self, u8 phase, float distance);

/**
 * @brief Stop Aerial Raid early and fade out its attack.
 * @param self Actor to work on.
 */
void stop_cliff_aerial_raid(BattleCliffActor* self);

/**
 * @brief Run Cliff's Aerial Raid. Chaining the skill chooses the other ending. An actor that no player controls takes one by chance.
 * @param self Actor to work on.
 */
void update_cliff_aerial_raid(Battle2DB2C0Object5* self);

#endif
