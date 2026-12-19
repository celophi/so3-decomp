#ifndef SO3_OVERLAYS_1067_00_SHOP_H
#define SO3_OVERLAYS_1067_00_SHOP_H

#include "types.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/character.h"

struct ItemCreationAllocationRecord;

/** Shop item categories, in the order of the category tabs. */
enum ShopCategory
{
    SHOP_CATEGORY_WEAPONS = 0,
    SHOP_CATEGORY_ARMOR = 1,
    SHOP_CATEGORY_ACCESSORIES = 2,
    SHOP_CATEGORY_USABLE_ITEMS = 3,
    SHOP_CATEGORY_FOOD = 4,
    SHOP_CATEGORY_OTHER_ITEMS = 5,
    SHOP_CATEGORY_MATERIALS = 6,
    SHOP_CATEGORY_ALL = 7,
    SHOP_CATEGORY_COUNT = 8
};

/** Item codes in one shop category, with a signed used count. */
typedef struct ShopItemList
{
    u16 item_codes[ITEM_TYPE_COUNT];
    s32 count;
} ShopItemList;

/** Shop inventory lists, pending purchases and price adjustments. */
typedef struct ShopTransaction
{
    ShopItemList category_items[SHOP_CATEGORY_COUNT];
    u32 play_time_seconds;
    u32 purchase_total;
    u16 pending_unsellable_count;
    u16 pending_sellable_count;
    u8 purchase_quantities[ITEM_TYPE_COUNT];
    u8 shop_id;
    u8 shop_index;
    u8 dynamic_inventory_slot;
    u8 discount_percent;
    u8 unk31fe[2];
} ShopTransaction;

/**
 * @brief Clear pending purchase quantities and totals.
 * @param object Shop transaction to reset.
 */
void shop_clear_purchases(ShopTransaction* object);

/**
 * @brief Read an item code from a shop category.
 * @param object Shop transaction containing the item lists.
 * @param category Item category, including the all-items list.
 * @param index Index within the selected category.
 * @return One-based item code, or zero when either index is out of range.
 */
u16 shop_get_category_item(const ShopTransaction* object, u8 category, u16 index);

/**
 * @brief Sell one item allocation, credit fol and update the inventory counts.
 * @param transaction Shop transaction containing the play time used for pricing.
 * @param identifier One-based allocation identifier.
 * @return One when the allocation is removed, or zero for an invalid or inactive allocation.
 */
s32 shop_sell_item(ShopTransaction* transaction, s16 identifier);

/**
 * @brief Complete pending purchases, update stock and deduct the total from fol.
 * @param transaction Shop transaction to complete and reset.
 */
void shop_complete_purchase(ShopTransaction* transaction);

/**
 * @brief Decrease the selected purchase quantity by one.
 * @param transaction Shop transaction to update.
 * @param code Item code in the low halfword.
 * @return One on success, or zero for an invalid code or an empty quantity.
 */
s32 shop_decrease_quantity(ShopTransaction* transaction, u32 code);

/**
 * @brief Increase the selected purchase quantity after checking stock, fol and inventory space.
 * @param transaction Shop transaction to update.
 * @param code Item code in the low halfword.
 * @return One on success, or zero when the item cannot be added.
 */
s32 shop_increase_quantity(ShopTransaction* transaction, u32 code);

/**
 * @brief Calculate the sale price of an item instance.
 * @param transaction Shop transaction containing the play time used for pricing.
 * @param identifier One-based allocation identifier.
 * @return Sale price, or zero for an invalid or unsellable instance.
 */
s32 shop_get_sale_price(ShopTransaction* transaction, s16 identifier);

/**
 * @brief Limit purchases by the per-item inventory capacity and finite shop stock.
 * @param transaction Shop transaction; unused by this accessor.
 * @param code One-based item code.
 * @return Purchase limit, or zero when the code is invalid or the inventory is full.
 */
s32 shop_get_buy_limit(ShopTransaction* transaction, u16 code);

/**
 * @brief Calculate an item's purchase price with stock adjustments and the shop discount.
 * @param transaction Shop transaction containing the price adjustments.
 * @param code One-based item code in the low halfword.
 * @return Purchase price from one through 99999999, or zero for an invalid code.
 */
s32 shop_get_buy_price(ShopTransaction* transaction, u32 code);

/**
 * @brief Initialize the shop lists, pending purchases and price adjustments.
 * @param transaction Shop transaction to initialize.
 * @param shop_id One-based shop identifier from one through 42.
 * @param discount_percent Purchase discount, capped at 99 percent.
 * @return One on success, or zero for an invalid shop identifier.
 */
s32 shop_init_transaction(ShopTransaction* transaction, u8 shop_id, u8 discount_percent);

u32 func_414130(ItemCreationCategoryRecord* item);

s32 func_40C9F0(ResidentObject1B64F8* inventory, s16 identifier);

/**
 * @brief Find an allocation by its one-based instance identifier.
 * @param inventory Resident item inventory.
 * @param identifier One-based instance identifier.
 * @return Allocation, or null when the identifier is out of range.
 */
static inline ItemCreationAllocationRecord* transaction_allocation(ResidentObject1B64F8* inventory, s16 identifier)
{
    u8 valid = identifier > 0 && identifier < 3001;

    if (valid)
    {
        return &reinterpret_cast<ItemCreationAllocationRecord*>(inventory)[identifier - 1];
    }

    return 0;
}

/**
 * @brief Read an item's shop category.
 * @param item Catalog definition.
 * @return Shop category.
 */
static inline u8 transaction_item_category(const ItemCreationCategoryDefinition* item)
{
    return item->category;
}

#endif
