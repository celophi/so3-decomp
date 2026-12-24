#include "include_asm.h"
#include "overlays/1070-00/text_00315E30.h"
#include "overlays/1067-00/window_model.h"
#include "overlays/1067-00/object_slots.h"
#include "overlays/lib/object_registry.h"
#include "overlays/1067-00/credits.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/archive.h"
#include "main/decode.h"
#include "main/resource_queue.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/workshop.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/shop.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/status_window.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/field_runtime.h"

/**
 * @brief Find an inventory entry by its one-based item code.
 * @param state Game state.
 * @param code One-based item code.
 * @return Entry, or null when the code is out of range.
 */
static inline ItemCreationCategoryRecord* transaction_item_record(LibGameState* state, u16 code)
{
    u8 valid = code >= 1 && code <= ITEM_TYPE_COUNT;

    if (valid)
    {
        return &state->item_types[code - 1];
    }

    return 0;
}

extern LibGameState* g_game_state;

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/shop", func_00316E70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/shop", func_003171A0);

void shop_clear_purchases(FieldHalfwordBuckets* object)
{
    for (s32 index = 0; index < 750; index++)
    {
        object->unk2f0c[index] = 0;
    }

    object->unk2f04 = 0;
    object->unk2f08 = 0;
    object->unk2f0a = 0;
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

    if (g_item_catalog[item->catalog_index].unsellable)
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/shop", func_00317570);

static const u32 SHOP_PRICE_MAX = 99999999;

enum
{
    ITEM_POMELLO_JUICE = 153,
    ITEM_CARRY_LIMIT = 20
};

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

    if (!g_item_catalog[item->catalog_index].unlimited_stock)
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
 * @brief Report whether an inventor is recorded for the item.
 * @param item Inventory item entry.
 * @return One when an inventor is recorded, otherwise zero.
 */
static inline u8 item_has_inventor(const ItemCreationCategoryRecord* item)
{
    return item->inventor_id != 0;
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

    u8 unlimited_stock = g_item_catalog[item->catalog_index].unlimited_stock;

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

u16 shop_get_category_item(const FieldHalfwordBuckets* object, u8 category, u16 index)
{
    u16 value = 0;

    if (category < 8)
    {
        const FieldHalfwordBucket* bucket = object->buckets + category;

        if (index < bucket->count)
        {
            value = bucket->values[index];
        }
    }

    return value;
}

/**
 * @brief Read an item's membership bit in a dynamic shop list.
 * @param shop Dynamic shop bitmap.
 * @param code One-based item code.
 * @return Membership bit, or zero when the item is absent.
 */
static inline u8 dynamic_shop_has_item(const LibDynamicShop* shop, u16 code)
{
    s32 index = code - 1;
    return shop->item_flags[index / 8] & (1 << (index & 7));
}

/**
 * @brief Select a dynamic shop.
 * @param state Game state.
 * @param slot One-based dynamic shop number.
 * @return Selected shop.
 */
static inline LibDynamicShop* transaction_dynamic_shop(LibGameState* state, u8 slot)
{
    return &state->dynamic_shops[slot - 1];
}

extern const u16* g_shop_item_lists[42];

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

    memset(transaction, 0, sizeof(*transaction));
    transaction->shop_id = shop_id;
    transaction->shop_index = shop_id - 1;
    transaction->dynamic_inventory_slot = lib_find_dynamic_shop(shop_id);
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
        LibDynamicShop* shop = transaction_dynamic_shop(g_game_state, slot);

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
        u8 category = transaction_item_category(&g_item_catalog[item_code - 1]);
        ShopItemList* destination = &transaction->category_items[category];
        destination->item_codes[destination->count] = item_code;
        ++destination->count;
    }

    return 1;
}
