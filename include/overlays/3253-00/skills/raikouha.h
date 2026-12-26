#ifndef SO3_OVERLAYS_3253_00_SKILLS_RAIKOUHA_H
#define SO3_OVERLAYS_3253_00_SKILLS_RAIKOUHA_H

#include "types.h"

class BattleRaikouhaEffect;
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class BattleNelActor;

/** Battle object with vtable D_15BCE0 in main data. */
class BattleRaikouhaEffect : public BattleGeneralFlightModel
{
public:
    virtual ~BattleRaikouhaEffect();

    virtual void update();

    virtual void on_hit_actor();
};

/**
 * @brief Let the lightning look for its next target: a random other opponent within 750 units, or else the nearest one.
 * @param self Lightning effect.
 */
void find_next_raikouha_target(BattleRaikouhaEffect* self);

/**
 * @brief Stop Raikouha if Nel is interrupted before the lightning has left her.
 * @param self Nel.
 */
void cancel_raikouha(BattleNelActor* self);

/**
 * @brief Update Raikouha: show the charge, then send out the lightning at frame 48. It lasts 180, 270 or 360 frames by the level of the ability.
 * @param self Nel.
 */
void update_raikouha_skill(BattleNelActor* self);

#endif
