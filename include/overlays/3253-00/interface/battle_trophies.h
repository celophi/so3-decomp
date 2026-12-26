#ifndef SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_TROPHIES_H
#define SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_TROPHIES_H

#include "types.h"

struct Battle230EA0Object4;
struct BattleTrophies;
class BattlePlayerActor;
struct ItemCreationAllocationRecord;

/**
 * @brief Add up the item factors and trophy bonuses that work for the whole party: party effects, enemy attack and defense, experience and money.
 * @param self Unused.
 */
void refresh_party_item_effects(void* self);

/**
 * @brief Read the factors of the items an actor wears again: critical and gauge bonuses, HP and MP costs, survival chance, speed, recovery and resistances.
 * @param self Actor to update.
 */
void refresh_item_factors(Battle230EA0Object4* self);

/**
 * @brief Award the trophies that are still open, up to the limit of one battle.
 * @param self Trophy conditions.
 */
void award_open_trophies(BattleTrophies* self);

#endif
