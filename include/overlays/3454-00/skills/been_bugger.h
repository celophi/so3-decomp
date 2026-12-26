#ifndef SO3_OVERLAYS_3454_00_SKILLS_BEEN_BUGGER_H
#define SO3_OVERLAYS_3454_00_SKILLS_BEEN_BUGGER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_attack.h"

class Battle2E0CF0Object5;
class BattleCliffActor;

struct Battle2E0910Object3;

/** Battle object with vtable D_1611F0 in main data. */
class BattleBeenBuggerEffect : public BattleGeneralAttack
{
public:
    BattleBeenBuggerEffect()
    {
        ends_with_animation = 0;
    }

    virtual ~BattleBeenBuggerEffect();

    virtual void on_hit_actor();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /**
     * @brief Hit an actor with the current uppercut. The upward push varies a little.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_been_bugger(void* origin, Battle2E0910Object3* point, void* hit_actor);
};

/**
 * @brief Run Cliff's Been Bugger. Each time the player chains it, the next uppercut depends on how high the target is.
 * @param self Actor to work on.
 */
void update_cliff_been_bugger(Battle2E0CF0Object5* self);

#endif
