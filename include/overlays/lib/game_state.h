#ifndef SO3_OVERLAYS_LIB_GAME_STATE_H
#define SO3_OVERLAYS_LIB_GAME_STATE_H

#include "types.h"
#include "main/item_category.h"
#include "main/main.h"
#include "overlays/lib/character.h"

#define LIB_INVENTOR_RECIPE_COUNT 200

struct ItemCreationAllocationRecord;

/** Talent and costs of an inventor met in the world. */
typedef struct LibInventorProfile
{
    u8 unk00;
    u8 unk01;
    u8 talent;
    u8 skill;
    s8 cost_percent;
    s8 unk05;
} LibInventorProfile;

/** Talents and costs of a party character as an inventor. */
typedef struct LibPartyInventorProfile
{
    u8 talents[8];
    u8 unk08;
    u8 unk09;
    u8 unk0a;
    s8 cost_percent;
    s8 unk0c;
} LibPartyInventorProfile;

/** Profiles of the inventors met in the world, indexed by inventor ID minus one. */
extern const LibInventorProfile g_inventor_profiles[];

/** Profiles of the party characters as inventors, indexed by inventor ID minus LIB_FIRST_PARTY_INVENTOR. */
extern const LibPartyInventorProfile g_party_inventor_profiles[];

/** Item types each inventor met in the world can invent, by inventor ID minus one; zero entries are skipped. */
extern const u16 g_inventor_recipes[][LIB_INVENTOR_RECIPE_COUNT];

/**
 * @brief Remove an allocation in use from its item type's list and update the factor and inventory counts.
 * @param object Game state.
 * @param identifier One-based allocation ID.
 * @return One on success, or zero when the ID is invalid or the allocation is free.
 */
s32 lib_remove_allocation(void* object, s16 identifier);

/**
 * @brief Record which character has an allocation equipped and update its item type's counts.
 * @param state Game state.
 * @param identifier One-based allocation ID.
 * @param owner One-based character number, or zero to unequip.
 * @return One when the allocation is in use; zero for an invalid ID or a free allocation.
 */
s32 lib_allocation_set_equipped_owner(LibGameState* state, s16 identifier, s32 owner);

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

/**
 * @brief Set an inventor's invention points.
 * @param object Inventor record.
 * @param value Invention points.
 */
void lib_inventor_set_points(void* object, u32 value);

/**
 * @brief Test whether an inventor is a party character.
 * @param object Inventor record.
 * @return One for a party character's inventor ID; otherwise zero.
 */
s32 lib_inventor_is_party_member(void* object);

/**
 * @brief Set a workshop's number of development lines.
 * @param object Workshop record.
 * @param value Line count.
 */
void lib_workshop_set_line_count(void* object, u8 value);

/**
 * @brief Set a workshop's ID.
 * @param object Workshop record.
 * @param value One-based workshop ID.
 */
void lib_workshop_set_id(void* object, u8 value);

/**
 * @brief Set an inventor's contract status.
 * @param object Inventor record.
 * @param value LibInventorContract value.
 */
void lib_inventor_set_contract(void* object, u8 value);

/**
 * @brief Set whether an inventor invents on their own.
 * @param object Inventor record.
 * @param value Nonzero when the inventor invents on their own.
 */
void lib_inventor_set_invents_alone(void* object, u8 value);

/**
 * @brief Set an inventor's ID.
 * @param object Inventor record.
 * @param value One-based inventor ID.
 */
void lib_inventor_set_id(void* object, u8 value);

/**
 * @brief Set a workshop's facilities.
 * @param object Workshop record.
 * @param value Facility bits.
 */
void lib_workshop_set_facilities(void* object, u32 value);

/**
 * @brief Set an item type's catalog index.
 * @param object Item type record.
 * @param value Zero-based catalog index.
 */
void lib_item_type_set_catalog_index(void* object, u16 value);

/**
 * @brief Clear an allocation record, give it a random checksum shift and store its checksum.
 * @param record Allocation record.
 */
void lib_allocation_clear(void* record);

/**
 * @brief Decode the item catalog and reset the resident game state for a new game.
 * @param data Game data resource, or null to load it from the archive here.
 * @return One on success, or zero when the catalog can't be loaded or decoded.
 */
s32 lib_reset_game_state(u8* data);

/**
 * @brief Find a shop's dynamic shop number.
 * @param shop_id Shop ID to look for.
 * @return One-based dynamic shop number (the last match), or zero when the shop isn't a dynamic shop.
 */
s32 lib_find_dynamic_shop(s32 shop_id);

/**
 * @brief Allocate the item catalog buffer and the resident game state.
 * @return One when the game state was allocated; zero when either allocation fails.
 */
s32 lib_allocate_game_state();

/**
 * @brief Rank the inventors who have been met by their invention points, highest first: list their IDs in
 * inventor_ranking, give each their place in rank (equal points share one) and count them in ranked_inventor_count.
 * @param state Game state.
 */
void lib_rank_inventors(LibGameState* state);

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
void lib_free_value_table(void);

    /**
     * @brief Load and decode the game table resource at a random 16-byte offset inside a fresh allocation, then point
     *        the table globals into it.
     */
    void lib_load_game_tables();

    /**
     * @brief Create the value table and store it in the resident entry table.
     * @return One when it was stored, or zero when the table is full.
     */
    u32 lib_create_value_table();

#endif
