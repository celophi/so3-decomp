#ifndef SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_TROPHIES_H
#define SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_TROPHIES_H

#include "types.h"

struct Battle230EA0Object4;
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
 * @brief Read the definition index from an item record.
 * @param record Item record.
 * @return The definition index.
 */
u16 get_item_definition_index(ItemCreationAllocationRecord* record);

#endif
