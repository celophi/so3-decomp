#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/shop.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/code_widgets.h"

enum
{
    ITEM_POMELLO_JUICE = 153,
    ITEM_CARRY_LIMIT = 20
};

static const u32 SHOP_PRICE_MAX = 99999999;

/** Allocation totals used to enforce the two resident inventory pools. */
struct TransactionInventoryTotals
{
    u8 unk00[0x11722];
    u16 unsellable_count;
    u16 sellable_count;
};

/** Dynamic shop membership bitmap for the 750 catalog items. */
struct DynamicShopInventory
{
    u16 unk00;
    u8 item_flags[94];
};

/** Resident inventory view containing the eleven dynamic shop lists. */
struct TransactionDynamicInventory
{
    u8 unk00[0x11280];
    DynamicShopInventory shops[11];
};

// Resident library ABI spellings used by the Field overlay.
extern ResidentObject1B64F8* g_game_state;

u8 func_40B360(u32 shop_id);

extern const u16* g_shop_item_lists[42];

/**
 * @brief Find an inventory entry by its one-based item code.
 * @param inventory Resident item inventory.
 * @param code One-based item code.
 * @return Entry, or null when the code is out of range.
 */
static inline ItemCreationCategoryRecord* transaction_item_record(ResidentObject1B64F8* inventory, u16 code)
{
    u8 valid = code >= 1 && code <= ITEM_TYPE_COUNT;

    if (valid)
    {
        return &inventory->item_types[code - 1];
    }

    return 0;
}

/**
 * @brief Report whether an inventor is recorded for the item.
 * @param item Inventory item entry.
 * @return One when an inventor is recorded, otherwise zero.
 */
static inline u8 item_has_inventor(const ItemCreationCategoryRecord* item)
{
    return item->inventor_id != 0;
}

/**
 * @brief Read an item's membership bit in a dynamic shop list.
 * @param shop Dynamic shop bitmap.
 * @param code One-based item code.
 * @return Membership bit, or zero when the item is absent.
 */
static inline u8 dynamic_shop_has_item(const DynamicShopInventory* shop, u16 code)
{
    s32 index = code - 1;
    return shop->item_flags[index / 8] & (1 << (index & 7));
}

/**
 * @brief Select a resident dynamic shop list.
 * @param inventory Resident item inventory.
 * @param slot One-based dynamic shop slot.
 * @return Selected shop list.
 */
static inline DynamicShopInventory* transaction_dynamic_shop(ResidentObject1B64F8* inventory, u8 slot)
{
    return &reinterpret_cast<TransactionDynamicInventory*>(inventory)->shops[slot - 1];
}

/**
 * @brief Change an item's shop stock, keeping it within 0 through 99.
 * @param item Inventory item entry.
 * @param amount Signed change to the stock.
 */
static inline void add_shop_stock(ItemCreationCategoryRecord* item, s32 amount)
{
    amount += item->shop_stock;

    if (amount < 0)
    {
        amount = 0;
    }
    else if (amount > 99)
    {
        amount = 99;
    }

    item->shop_stock = amount;
}

/**
 * @brief Read the catalog definition index from a valid allocation, comparing the six halfwords in place.
 * @param record Allocation record.
 * @return Definition index, or zero when the checksum differs.
 */
static inline u16 sold_definition_index(ItemCreationAllocationRecord* record)
{
    if (record->checksum != (u16)(((record->factors_567.halves[0] + (*(const u16*)record + record->factors_234.halves[0])) ^
                                   (record->definition_factors.halves[1] + (record->factors_234.halves[1] + record->factors_567.halves[1]))) ^
                                  (0x83CF << record->checksum_shift)))
    {
        return 0;
    }

    return record->definition_factors.bits.definition_index;
}

/**
 * @brief Calculate the sale price of an item instance.
 * @param transaction Shop transaction containing the play time used for pricing.
 * @param identifier One-based allocation identifier.
 * @return Sale price, or zero for an invalid or unsellable instance.
 */
static inline s32 transaction_sale_price(ShopTransaction* transaction, s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    u32 price = lib_allocation_price(allocation);
    u16 item_code = sold_definition_index(allocation) + 1;

    if (item_code == ITEM_POMELLO_JUICE)
    {
        price += transaction->play_time_seconds;

        if (price > SHOP_PRICE_MAX)
        {
            price = SHOP_PRICE_MAX;
        }
    }

    price = (s32)(0.2f * price);

    if (price == 0)
    {
        price = 1;
    }

    return price;
}

/**
 * @brief Sell an item instance: credit its sale price and remove it from the inventory.
 * @param transaction Shop transaction containing the play time used for pricing.
 * @param identifier One-based allocation identifier.
 * @return Result of removing the instance, or zero for an invalid or unsellable instance.
 */
s32 shop_sell_item(ShopTransaction* transaction, s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    u32 price = transaction_sale_price(transaction, identifier);
    ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
    u16 checksum = record->checksum;
    u32 fol;

    if (checksum != lib_compute_checksum(record->checksum_seed, record->checksummed, (u8*)&record->checksum - record->checksummed))
    {
        fol = 0;
    }
    else
    {
        fol = record->encoded_fol ^ LIB_RECORD_XOR_WORD;
    }

    fol += price;
    set_checked_fol(record, fol);
    return func_40C9F0(g_game_state, identifier);
}

/**
 * @brief Add every pending purchase to the inventory, reduce finite shop stock and charge the total.
 * @param transaction Shop transaction to complete.
 */
void shop_complete_purchase(ShopTransaction* transaction)
{
    ItemCreationCategoryRecord* item = g_game_state->item_types;

    for (s32 index = 0; index < ITEM_TYPE_COUNT; index++, item++)
    {
        s32 quantity = transaction->purchase_quantities[index];

        if (quantity > 0)
        {
            for (s32 count = 0; count < quantity; count++)
            {
                u8 creator = item->inventor_id;
                reinterpret_cast<LibGameState*>(g_game_state)->create_item(item->catalog_index + 1, 0, creator, 0, true);
            }

            if (!D_001B64F0[item->catalog_index].unlimited_stock)
            {
                add_shop_stock(item, -quantity);
            }
        }
    }

    ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
    u16 checksum = record->checksum;
    u32 fol;

    if (checksum != lib_compute_checksum(record->checksum_seed, record->checksummed, (u8*)&record->checksum - record->checksummed))
    {
        fol = 0;
    }
    else
    {
        fol = record->encoded_fol ^ LIB_RECORD_XOR_WORD;
    }

    fol -= transaction->purchase_total;
    set_checked_fol(record, fol);

    for (s32 index = 0; index < ITEM_TYPE_COUNT; index++)
    {
        transaction->purchase_quantities[index] = 0;
    }

    transaction->purchase_total = 0;
    transaction->pending_unsellable_count = 0;
    transaction->pending_sellable_count = 0;
}

void shop_clear_purchases(ShopTransaction* object)
{
    for (s32 index = 0; index < ITEM_TYPE_COUNT; index++)
    {
        object->purchase_quantities[index] = 0;
    }

    object->purchase_total = 0;
    object->pending_unsellable_count = 0;
    object->pending_sellable_count = 0;
}

/**
 * @brief Decrease the selected purchase quantity by one.
 * @param transaction Shop transaction to update.
 * @param code Item code in the low halfword.
 * @return One on success, or zero for an invalid code or an empty quantity.
 */
s32 shop_decrease_quantity(ShopTransaction* transaction, u32 code)
{
    u16 item_code = code;
    u8 valid = item_code > 0 && item_code <= ITEM_TYPE_COUNT;

    if (!valid)
    {
        return 0;
    }

    u8* quantity = &transaction->purchase_quantities[item_code - 1];

    if (*quantity == 0)
    {
        return 0;
    }

    --*quantity;
    ItemCreationCategoryRecord* item = transaction_item_record(g_game_state, item_code);

    if (D_001B64F0[item->catalog_index].unsellable)
    {
        --transaction->pending_unsellable_count;
    }
    else
    {
        --transaction->pending_sellable_count;
    }

    transaction->purchase_total -= shop_get_buy_price(transaction, code);
    return 1;
}

/**
 * @brief Increase the selected purchase quantity after checking stock, fol and inventory space.
 * @param transaction Shop transaction to update.
 * @param code Item code in the low halfword.
 * @return One on success, or zero when the item cannot be added.
 */
s32 shop_increase_quantity(ShopTransaction* transaction, u32 code)
{
    u16 item_code = code;
    u8 valid = item_code > 0 && item_code <= ITEM_TYPE_COUNT;

    if (!valid)
    {
        return 0;
    }

    u32 price = shop_get_buy_price(transaction, code);
    ItemCreationCategoryRecord* item = transaction_item_record(g_game_state, item_code);
    u8* quantity = &transaction->purchase_quantities[item_code - 1];

    if (*quantity + static_cast<u8>(item->inventory_count + item->equipped_count) + 1 > ITEM_CARRY_LIMIT)
    {
        return 0;
    }

    if (!D_001B64F0[item->catalog_index].unlimited_stock)
    {
        if (*quantity + 1 > item->shop_stock)
        {
            return 0;
        }
    }

    ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
    u16 checksum = record->checksum;
    const u8* end = reinterpret_cast<const u8*>(&record->checksum);
    u32 fol;

    if (checksum != lib_compute_checksum(record->checksum_seed, reinterpret_cast<u8*>(record) + 0x26, end - (reinterpret_cast<const u8*>(record) + 0x26)))
    {
        fol = 0;
    }
    else
    {
        fol = record->encoded_fol ^ LIB_RECORD_XOR_WORD;
    }

    if (fol < price + transaction->purchase_total)
    {
        return 0;
    }

    if (D_001B64F0[item->catalog_index].unsellable)
    {
        TransactionInventoryTotals* inventory = reinterpret_cast<TransactionInventoryTotals*>(g_game_state);

        if (transaction->pending_unsellable_count + inventory->unsellable_count + 1 > 100)
        {
            return 0;
        }

        ++transaction->pending_unsellable_count;
    }
    else
    {
        TransactionInventoryTotals* inventory = reinterpret_cast<TransactionInventoryTotals*>(g_game_state);

        if (transaction->pending_sellable_count + inventory->sellable_count + 1 > 2900)
        {
            return 0;
        }

        ++transaction->pending_sellable_count;
    }

    ++*quantity;
    transaction->purchase_total += price;
    return 1;
}

/**
 * @brief Calculate the sale price of an item instance.
 * @param transaction Shop transaction containing the play time used for pricing.
 * @param identifier One-based allocation identifier.
 * @return Sale price, or zero for an invalid or unsellable instance.
 */
s32 shop_get_sale_price(ShopTransaction* transaction, s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    u32 price = lib_allocation_price(allocation);
    u16 item_code = allocation->definition_index() + 1;

    if (item_code == ITEM_POMELLO_JUICE)
    {
        price += transaction->play_time_seconds;

        if (price > SHOP_PRICE_MAX)
        {
            price = SHOP_PRICE_MAX;
        }
    }

    price = (s32)(0.2f * price);

    if (price == 0)
    {
        price = 1;
    }

    return price;
}

/**
 * @brief Limit purchases by the per-item inventory capacity and finite shop stock.
 * @param transaction Shop transaction; unused by this accessor.
 * @param code One-based item code.
 * @return Purchase limit, or zero when the code is invalid or the inventory is full.
 */
s32 shop_get_buy_limit(ShopTransaction* transaction, u16 code)
{
    ItemCreationCategoryRecord* item = transaction_item_record(g_game_state, code);

    if (item == 0)
    {
        return 0;
    }

    s32 limit = ITEM_CARRY_LIMIT - static_cast<u8>(item->inventory_count + item->equipped_count);

    if (limit <= 0)
    {
        return 0;
    }

    if (!D_001B64F0[item->catalog_index].unlimited_stock)
    {
        u8 stock = item->shop_stock;

        if (stock < limit)
        {
            limit = stock;
        }
    }

    return limit;
}

/**
 * @brief Calculate an item's purchase price with stock adjustments and the shop discount.
 * @param transaction Shop transaction containing the price adjustments.
 * @param code One-based item code in the low halfword.
 * @return Purchase price from one through 99999999, or zero for an invalid code.
 */
s32 shop_get_buy_price(ShopTransaction* transaction, u32 code)
{
    u16 item_code = code;
    ItemCreationCategoryRecord* item = transaction_item_record(g_game_state, item_code);

    if (!item)
    {
        return 0;
    }

    u32 price = lib_item_catalog_price(item);

    if (item_code == ITEM_POMELLO_JUICE)
    {
        price += transaction->play_time_seconds;

        if (price > SHOP_PRICE_MAX)
        {
            price = SHOP_PRICE_MAX;
        }
    }

    u8 unlimited_stock = D_001B64F0[item->catalog_index].unlimited_stock;

    if (!unlimited_stock && item_has_inventor(item))
    {
        s32 stock_adjustment;

        if (unlimited_stock)
        {
            stock_adjustment = 0;
        }
        else
        {
            stock_adjustment = 100 - item->shop_stock;
        }

        price = (s32)(price * ((stock_adjustment + 100) / 100.0f) + 0.99f);
    }

    if (static_cast<u8>(item->flags & 4))
    {
        price = (s32)(0.2f * price + 0.99f);
    }

    price = (s32)(price * ((100 - transaction->discount_percent) / 100.0f) + 0.99f);

    if (price == 0)
    {
        return 1;
    }

    if (price > SHOP_PRICE_MAX)
    {
        price = SHOP_PRICE_MAX;
    }

    return price;
}

u16 shop_get_category_item(const ShopTransaction* object, u8 category, u16 index)
{
    u16 value = 0;

    if (category < SHOP_CATEGORY_COUNT)
    {
        const ShopItemList* items = object->category_items + category;

        if (index < items->count)
        {
            value = items->item_codes[index];
        }
    }

    return value;
}

/**
 * @brief Initialize the shop lists, pending purchases and price adjustments.
 * @param transaction Shop transaction to initialize.
 * @param shop_id One-based shop identifier from one through 42.
 * @param discount_percent Purchase discount, capped at 99 percent.
 * @return One on success, or zero for an invalid shop identifier.
 */
s32 shop_init_transaction(ShopTransaction* transaction, u8 shop_id, u8 discount_percent)
{
    u8 valid = shop_id > 0 && shop_id < 43;

    if (!valid)
    {
        return 0;
    }

    memset_guess(transaction, 0, sizeof(*transaction));
    transaction->shop_id = shop_id;
    transaction->shop_index = shop_id - 1;
    transaction->dynamic_inventory_slot = func_40B360(shop_id);
    transaction->discount_percent = discount_percent < 100 ? discount_percent : 99;
    transaction->play_time_seconds = resident_input_get_seconds(resident_system_get_input(resident_get_system()));
    ShopItemList* all_items = &transaction->category_items[SHOP_CATEGORY_ALL];
    u16* output = all_items->item_codes;
    s32 count = 0;
    const u16* catalog = g_shop_item_lists[transaction->shop_index];

    while (true)
    {
        u16 item_code = *catalog++;

        if (item_code == 0)
        {
            break;
        }

        *output++ = item_code;
        ++count;
    }

    s32 slot = transaction->dynamic_inventory_slot;

    if (slot != 0)
    {
        DynamicShopInventory* shop = transaction_dynamic_shop(g_game_state, slot);

        for (s32 i = 0; i < ITEM_TYPE_COUNT; i++)
        {
            u16 item_code = i + 1;

            if (dynamic_shop_has_item(shop, item_code))
            {
                ItemCreationCategoryRecord* item = transaction_item_record(g_game_state, item_code);

                if (item->shop_stock > 0)
                {
                    *output++ = item_code;
                    ++count;
                }
            }
        }
    }

    all_items->count = count;
    const ShopItemList* list = &transaction->category_items[SHOP_CATEGORY_ALL];

    for (s32 i = 0; i < list->count; i++)
    {
        u16 item_code = list->item_codes[i];
        u8 category = transaction_item_category(&D_001B64F0[item_code - 1]);
        ShopItemList* destination = &transaction->category_items[category];
        destination->item_codes[destination->count] = item_code;
        ++destination->count;
    }

    return 1;
}
