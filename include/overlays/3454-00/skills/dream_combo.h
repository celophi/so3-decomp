#ifndef SO3_OVERLAYS_3454_00_SKILLS_DREAM_COMBO_H
#define SO3_OVERLAYS_3454_00_SKILLS_DREAM_COMBO_H

#include "types.h"

class Battle2BE9F0Object4;
class BattlePeppitaActor;

/**
 * @brief Update the ability with random strikes in a row.
 *
 * Each further strike needs the button and fury. The same strike never comes twice in a row.
 *
 * @param self Peppita.
 */
void update_dream_combo_skill(Battle2BE9F0Object4* self);

/**
 * @brief Update the ability in which Peppita hits in two phases of one motion. The second phase throws the target far away.
 * @param self Peppita.
 */
void func_002BEFF0(BattlePeppitaActor* self);

#endif
