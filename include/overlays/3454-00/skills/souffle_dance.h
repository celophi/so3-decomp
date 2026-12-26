#ifndef SO3_OVERLAYS_3454_00_SKILLS_SOUFFLE_DANCE_H
#define SO3_OVERLAYS_3454_00_SKILLS_SOUFFLE_DANCE_H

#include "types.h"

class BattlePeppitaActor;
class BattlePeppitaActor;

/**
 * @brief Update the abilities in which Peppita dances. The first moments protect her from hits.
 *
 * The four dances raise the attack, restore HP, restore MP and confuse the opponents.
 *
 * @param self Peppita.
 */
void update_souffle_dance_skill(BattlePeppitaActor* self);

#endif
