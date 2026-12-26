#ifndef SO3_OVERLAYS_3454_00_BATTLE_ITEMS_H
#define SO3_OVERLAYS_3454_00_BATTLE_ITEMS_H

#include "types.h"
#include "overlays/lib/character.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/item_allocation.h"

/**
 * @brief Check whether an allocation ID is inside the table.
 * @param identifier One-based allocation ID.
 * @return Whether the ID is valid.
 */
static inline u8 is_item_identifier(s16 identifier)
{
    return identifier >= 1 && identifier <= LIB_ALLOCATION_COUNT;
}

/**
 * @brief Find the allocation record of an item.
 * @param state Game state that holds the records.
 * @param identifier One-based allocation ID.
 * @return The record, or null for an invalid ID.
 */
static inline ItemCreationAllocationRecord* find_item_record(LibGameState* state, s16 identifier)
{
    return is_item_identifier(identifier) ? &((ItemCreationAllocationRecord*)state->allocations)[identifier - 1] : 0;
}

#endif
