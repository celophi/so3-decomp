#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_EQUIPMENT_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_EQUIPMENT_H

#include "types.h"

class Battle2ABE30Object5;
class Battle2AC310Object6;
class BattleActor;
class BattlePlayerActor;

/**
 * @brief Let the weapon or the accessories of an actor break by chance.
 *
 * Accessories that revive do not break here. After a break the bonuses are computed again.
 *
 * @param self Actor that wears them.
 * @param accessories 0 for the weapon, nonzero for the accessories.
 */
void wear_equipment(Battle2ABE30Object5* self, s32 accessories);

/**
 * @brief Break the equipped item that has a certain factor, by the chance of that factor.
 * @param self Actor that wears it.
 * @param factor Factor to look for.
 * @param always Nonzero to break it without a chance.
 * @param weapon Nonzero for the weapon, 0 for the accessories.
 * @return True if an item broke.
 */
bool try_break_factor_item(Battle2AC310Object6* self, s32 factor, u8 always, s32 weapon);

#endif
