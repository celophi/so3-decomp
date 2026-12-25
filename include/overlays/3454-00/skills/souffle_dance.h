#ifndef SO3_OVERLAYS_3454_00_SKILLS_SOUFFLE_DANCE_H
#define SO3_OVERLAYS_3454_00_SKILLS_SOUFFLE_DANCE_H

#include "types.h"

class Battle2B7DA0Object4;
class BattlePeppitaActor;

/**
 * @brief Stop the dance and the effects on everybody it works on.
 * @param self Peppita.
 */
void stop_souffle_dance(BattlePeppitaActor* self);

/**
 * @brief Update the abilities in which Peppita dances. The first moments protect her from hits.
 *
 * The four dances raise the attack, restore HP, restore MP and confuse the opponents.
 *
 * @param self Peppita.
 */
void update_souffle_dance_skill(Battle2B7DA0Object4* self);

#endif
