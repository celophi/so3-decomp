#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_EQUIPMENT_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_EQUIPMENT_H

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

/**
 * @brief Let the accessories that protected an actor from a hit break by chance.
 * @param self Actor that was hit.
 * @param by_effect Nonzero if an effect hit it.
 * @param always Nonzero to skip the chance.
 */
void wear_protective_accessories(BattlePlayerActor* self, s32 by_effect, u8 always);

/**
 * @brief Give an actor the lasting effect of an item.
 *
 * These are resistances and boosts, abilities without cost, a countdown to defeat, or a ban on attacks.
 *
 * @param self Actor to change.
 * @param factor Factor of the item.
 */
void start_item_effect(BattleActor* self, s32 factor);

#endif
