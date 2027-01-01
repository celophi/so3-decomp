#ifndef SO3_OVERLAYS_3454_00_SYSTEM_INIT_H
#define SO3_OVERLAYS_3454_00_SYSTEM_INIT_H

#include "types.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_setup.h"

struct BattleIndexedData;
struct BattleIndexedDataBlock;

/**
 * @brief Get the type of an entry of a pack.
 * @param data Pack.
 * @param index Entry.
 * @return The type, or -1 when there is no such entry.
 */
s32 get_indexed_entry_type(BattleIndexedData* data, s32 index);

/**
 * @brief Get an entry's address from a pack.
 * @param self Pack.
 * @param index Entry.
 * @return The entry, or zero when there is none.
 */
s32 battle_get_indexed_entry(BattleIndexedData* self, s32 index);

/**
 * @brief Point at a loaded pack and remember the number of its entries.
 * @param data Receives the pack.
 * @param block Loaded pack.
 */
void set_indexed_data(BattleIndexedData* data, BattleIndexedDataBlock* block);

/** @brief Search for the largest block the heap can give, and free every block it tries. */
void probe_largest_free_block();

/**
 * @brief Allocate a block and free it again.
 * @param size Size in bytes.
 */
void probe_block(s32 size);

#endif
