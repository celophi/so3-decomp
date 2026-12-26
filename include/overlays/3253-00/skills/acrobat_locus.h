#ifndef SO3_OVERLAYS_3253_00_SKILLS_ACROBAT_LOCUS_H
#define SO3_OVERLAYS_3253_00_SKILLS_ACROBAT_LOCUS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

class BattleCliffActor;

/**
 * @brief Stop Acrobat Locus early and fade out its attack.
 * @param self Actor to work on.
 */
void stop_cliff_acrobat_locus(BattleCliffActor* self);

void update_cliff_acrobat_locus(BattleCliffActor* self);

#endif
