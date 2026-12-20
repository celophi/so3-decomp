#ifndef SO3_OVERLAYS_LIB_GAME_STATE_H
#define SO3_OVERLAYS_LIB_GAME_STATE_H

#include "types.h"
#include "main/item_category.h"
#include "main/main.h"
#include "overlays/lib/character.h"

struct ItemCreationAllocationRecord;
struct ResidentObject1B64F8;

/**
 * @brief Remove a flagged record from its category list and update the resident counts.
 * @param state Resident record and category-list storage.
 * @param identifier One-based signed record identifier from one through three thousand.
 * @return One on success, or zero when the identifier is invalid or the record is not flagged.
 */
s32 func_0040C9F0(void* state, s16 identifier);

/**
 * @brief Record which character has an allocation equipped and update its item type's counts.
 * @param inventory Resident game state.
 * @param identifier One-based allocation ID.
 * @param owner One-based character number, or zero to unequip.
 * @return One when the allocation is in use; zero for an invalid ID or a free allocation.
 */
s32 lib_allocation_set_equipped_owner(ResidentObject1B64F8* inventory, s16 identifier, s32 owner);

/**
 * @brief Set up an allocation record for an item.
 * @param record Allocation record to configure.
 * @param item_code One-based item code.
 * @param modification_number Item type's factor-change count, or zero for an unmodified item.
 * @param factors Eight factor codes, or null for catalog defaults.
 * @param new_item Mark the item as new in inventory lists.
 * @param suppress_allocation_id Suppress the resident allocation identifier when the record checksum is valid.
 */
void lib_allocation_initialize(ItemCreationAllocationRecord* record, u16 item_code, u8 modification_number, const u16* factors, bool new_item,
                               bool suppress_allocation_id);

/**
 * @brief Collect a category's allocation records that have no equipped owner.
 * @param state Resident record and category-list storage.
 * @param records Output array receiving pointers to the collected records.
 * @param category One-based category identifier from one through seven hundred fifty.
 * @return Number of collected records, or zero for an invalid identifier or empty list.
 */
s32 lib_collect_unequipped_allocations(const void* state, ItemCreationAllocationRecord** records, u16 category);

/**
 * @brief Return a packed record's table identifier unless its validated flag suppresses it.
 * @param record Packed item record to validate and locate in the resident table.
 * @return One-based table identifier, or zero for a valid checksum and bit 6 set in byte 7.
 */
s16 lib_allocation_get_identifier(const ItemCreationAllocationRecord* record);

/** Store the word at receiver offset 0x0. */
void func_0040B690(void* object, u32 value);

/**
 * @brief Check whether the byte at receiver offset 0x6 is at least 0x1D.
 * @param object Receiver containing the byte.
 * @return One when the byte is at least 0x1D; otherwise zero.
 */
s32 func_0040B6A0(void* object);

/** Store the byte at receiver offset 0x33. */
void func_0040B640(void* object, u8 value);

/** Store the byte at receiver offset 0x32. */
void func_0040B660(void* object, u8 value);

/** Store the byte at receiver offset 0x8. */
void func_0040B670(void* object, u8 value);

/** Store the byte at receiver offset 0x9. */
void func_0040B680(void* object, u8 value);

/** Store the byte at receiver offset 0x6. */
void func_0040B6B0(void* object, u8 value);

/** Store the low halfword at receiver offset 0x30. */
void func_0040B650(void* object, u32 value);

/** Store the low halfword at receiver offset 0x2. */
void func_0040B6C0(void* object, u16 value);

/**
 * @brief Clear an allocation record, give it a random checksum shift and store its checksum.
 * @param record Allocation record.
 */
void func_0040B6D0(void* record);

/**
 * @brief Decode the item catalog and reset the resident game state for a new game.
 * @param data Game data resource, or null to load it from the archive here.
 * @return One on success, or zero when the catalog can't be loaded or decoded.
 */
s32 lib_reset_game_state(u8* data);

/**
 * @brief Find a code's one-based position in the eleven codes at D_00505620.
 * @param code Code to look for.
 * @return The last matching position, or zero when the code isn't listed.
 */
s32 func_0040B360(s32 code);

/**
 * @brief Allocate the item catalog buffer and the resident game state.
 * @return One when the game state was allocated; zero when either allocation fails.
 */
s32 func_0040B760();

void func_0040C690(LibGameState* state);

/**
 * @brief Lower the stored count of each of an allocation's factors by one.
 * @param object Unused.
 * @param record Allocation record whose factors are counted.
 */
void lib_uncount_allocation_factors(void* object, const ItemCreationAllocationRecord* record);

/**
 * @brief Raise the stored count of each of an allocation's factors by one.
 * @param object Unused.
 * @param record Allocation record whose factors are counted.
 */
void lib_count_allocation_factors(void* object, const ItemCreationAllocationRecord* record);

/**
 * @brief Add up the D_005055A0 values of an allocation's factors.
 * @param record Allocation record.
 * @return The total, at most 100; 100 when the factors add nothing and the allocation isn't equipped.
 */
s32 func_0040D680(const ItemCreationAllocationRecord* record);

/**
 * @brief Calculate an allocation's price: its catalog base price plus the price of each factor.
 * @param record Allocation record.
 * @return The price, at most 99999999.
 */
u32 lib_allocation_price(ItemCreationAllocationRecord* record);

/** @brief Remove the value table from the resident entry table and free it. */
void func_0040B1F0(void);

    /**
     * @brief Load and decode the game table resource at a random 16-byte offset inside a fresh allocation, then point
     *        the table globals into it.
     */
    void func_0040AFA0();

    /**
     * @brief Create the value table and store it in the resident entry table.
     * @return One when it was stored, or zero when the table is full.
     */
    u32 func_0040B250();

#endif
