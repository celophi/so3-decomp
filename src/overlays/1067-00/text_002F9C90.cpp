#include "include_asm.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/1067-00/text_002F9C90.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/text_002607B0.h"
#include "main/dma_queue.h"


extern "C" void* D_001B6610;

/** Partial receiver with a byte at offset 0x60. */

/** Partial receiver with a byte at offset 4. */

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
extern "C" ResidentObject1B64F8* D_001B64F8;

extern "C" u16 lib_compute_checksum(u16 seed, const void* data, s32 size);

extern "C" u32 func_414130(ItemCreationCategoryRecord* item);

extern "C" u32 func_40D760(ItemCreationAllocationRecord* allocation);

extern "C" void* memset_guess(void* destination, s32 value, u32 size);

extern "C" u8 func_40B360(u32 shop_id);


extern "C" const u16* D_31A500[42];

/**
 * @brief Find an inventory entry by its one-based item code.
 * @param inventory Resident item inventory.
 * @param code One-based item code.
 * @return Entry, or null when the code is out of range.
 */
static inline ItemCreationCategoryRecord* transaction_item_record(ResidentObject1B64F8* inventory, u16 code)
{
    u8 valid = code >= 1 && code < 751;

    if (valid)
    {
        return &inventory->item_types[code - 1];
    }

    return 0;
}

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
 * @brief Read an item's shop category.
 * @param item Catalog definition.
 * @return Shop category.
 */
static inline u8 transaction_item_category(const ItemCreationCategoryDefinition* item)
{
    return item->category;
}

/** Model request keys at offsets 18 and 1A and raw buffer addresses at 1C and 20. */
struct FieldModelRequests
{
    u8 pad00[0x18];
    s16 first_key;
    s16 second_key;
    u32 first_buffer_address;
    u32 second_buffer_address;
};

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", shop_sell_item);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", shop_complete_purchase);

void shop_clear_purchases(ShopTransaction* object)
{
    for (s32 index = 0; index < 750; index++)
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
    u8 valid = item_code > 0 && item_code < 751;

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
    ItemCreationCategoryRecord* item = transaction_item_record(D_001B64F8, item_code);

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
    u8 valid = item_code > 0 && item_code < 751;

    if (!valid)
    {
        return 0;
    }

    u32 price = shop_get_buy_price(transaction, code);
    ItemCreationCategoryRecord* item = transaction_item_record(D_001B64F8, item_code);
    u8* quantity = &transaction->purchase_quantities[item_code - 1];

    if (*quantity + static_cast<u8>(item->inventory_count + item->equipped_count) + 1 > 20)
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
        fol = record->encoded_fol ^ 0x7CE3C7F7;
    }

    if (fol < price + transaction->purchase_total)
    {
        return 0;
    }

    if (D_001B64F0[item->catalog_index].unsellable)
    {
        TransactionInventoryTotals* inventory = reinterpret_cast<TransactionInventoryTotals*>(D_001B64F8);

        if (transaction->pending_unsellable_count + inventory->unsellable_count + 1 > 100)
        {
            return 0;
        }

        ++transaction->pending_unsellable_count;
    }
    else
    {
        TransactionInventoryTotals* inventory = reinterpret_cast<TransactionInventoryTotals*>(D_001B64F8);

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
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    u32 price = func_40D760(allocation);
    u16 item_code = allocation->definition_index() + 1;

    if (item_code == 153)
    {
        price += transaction->play_time_seconds;

        if (price > 99999999)
        {
            price = 99999999;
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
    ItemCreationCategoryRecord* item = transaction_item_record(D_001B64F8, code);

    if (item == 0)
    {
        return 0;
    }

    s32 limit = 20 - static_cast<u8>(item->inventory_count + item->equipped_count);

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
    ItemCreationCategoryRecord* item = transaction_item_record(D_001B64F8, item_code);

    if (!item)
    {
        return 0;
    }

    u32 price = func_414130(item);

    if (item_code == 153)
    {
        price += transaction->play_time_seconds;

        if (price > 99999999)
        {
            price = 99999999;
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

    if (price > 99999999)
    {
        price = 99999999;
    }

    return price;
}

u16 shop_get_category_item(const ShopTransaction* object, u8 category, u16 index)
{
    u16 value = 0;

    if (category < 8)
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
    ShopItemList* all_items = &transaction->category_items[7];
    u16* output = all_items->item_codes;
    s32 count = 0;
    const u16* catalog = D_31A500[transaction->shop_index];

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
        DynamicShopInventory* shop = transaction_dynamic_shop(D_001B64F8, slot);

        for (s32 i = 0; i < 750; i++)
        {
            u16 item_code = i + 1;

            if (dynamic_shop_has_item(shop, item_code))
            {
                ItemCreationCategoryRecord* item = transaction_item_record(D_001B64F8, item_code);

                if (item->shop_stock > 0)
                {
                    *output++ = item_code;
                    ++count;
                }
            }
        }
    }

    all_items->count = count;
    const ShopItemList* list = &transaction->category_items[7];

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

extern "C" void func_002FB840(void* object);

/**
 * @brief Forward the object to func_002FB840.
 * @param object Object to forward.
 */
extern "C" void func_002FAE00(void* object)
{
    func_002FB840(object);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FAE20);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FAEB0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FAF50);

u8 func_002FB510(const FieldStateTargets* object, u8 key)
{
    const u8 count = object->unk87;
    u8 result = 0;
    const FieldStateTargetEntry* entry = object->entries;

    for (s32 i = 0; i < count; i++, entry++)
    {
        if (key == entry->unk1c)
        {
            result = entry->unk1f;
            break;
        }
    }

    return result;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FB560);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FB5B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FB650);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FB6F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FB840);

void func_002FB8A0(FieldStateTargets* object)
{
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++)
    {
        entry->target->unk0a = 2;
        entry++;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FB8E0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FB9B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FBA90);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FBED0);

/**
 * @brief Forward the object to func_002FB840.
 * @param object Object to forward.
 */
extern "C" void func_002FBFC0(void* object)
{
    func_002FB840(object);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FBFE0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FC120);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FC310);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FC730);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FC880);

/**
 * @brief Forward the object to func_002FB840.
 * @param object Object to forward.
 */
extern "C" void func_002FC9D0(void* object)
{
    func_002FB840(object);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FC9F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FCB40);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FCC50);

extern "C" void func_002FD1B0(FieldFloatState5C* object, float first, float second, float third, float fourth, float fifth)
{
    object->enabled = 1;
    object->values[0] = first;
    object->values[1] = second;
    object->values[2] = third;
    object->values[3] = fourth;
    object->values[4] = fifth;
}

extern "C" LibDisplayManager* g_display_manager;

/**
 * @brief Attach the window's auxiliary display to the resident display manager.
 * @param object Window containing the display.
 */
extern "C" void field_attach_model_display(FieldStatus14* object)
{
    g_display_manager->append_node(object->display, -1);
    g_display_manager->current_display = object->display;
    object->display_attached = 1;
}

extern "C" void field_replace_model_camera(FieldStatus14* object, void* attached)
{
    if (object->display != 0)
    {
        g_display_manager->current_display = object->previous_display;
        object->display->destroy();
        object->display = 0;
    }

    object->previous_display = g_display_manager->current_display;
    object->display = new (0) LibCamera(g_display);
    ((LibCamera*)object->display)->copy_camera((const LibCamera*)attached);
    ((LibCamera*)object->display)->look_at_target = &object->member;
    object->rotation = 1.57f;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FD2E0);

extern "C" s32 func_002FD480(const FieldStatus14* object)
{
    return object->status == 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FD490);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FD640);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FD800);

/**
 * @brief Cancel pending model requests or restore and release an attached display.
 * @param object Model window containing the request state and auxiliary display.
 */
void field_cancel_model_request(FieldStatus14* object)
{
    FieldModelRequests* requests = (FieldModelRequests*)object;

    switch (object->status)
    {
        case 0:
        case 5:
            return;
        case 1:
            if (requests->first_buffer_address)
            {
                resident_cancel_resource_requests(g_resource_queue, requests->first_key, requests->first_buffer_address, 0, -1, 0);
            }

            if (requests->second_buffer_address)
            {
                resident_cancel_resource_requests(g_resource_queue, requests->second_key, requests->second_buffer_address, 0, -1, 0);
            }

            object->status = 8;
            return;
        case 2:
            object->status = 7;
            return;
        case 3:
        case 4:
            object->status = 5;
            return;
        default:
            if (object->display && object->display_attached && object->previous_display)
            {
                object->display_attached = 0;
                g_display_manager->current_display = object->previous_display;
                lib_object_detach_owner(object->display);
                object->display->destroy();
                object->display = 0;
            }

            return;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FDA70);

/**
 * @brief Allocate an aligned byte buffer and request a model resource for an idle window.
 * @param object Model window receiving the resource.
 * @param key Resident resource key.
 * @return One when the request is accepted, or zero when busy, allocation fails or submission fails.
 */
s32 field_request_model_resource(FieldStatus14* object, s32 key)
{
    FieldModelRequests* state = (FieldModelRequests*)object;

    if (object->status != 0)
    {
        return 0;
    }

    state->first_key = key;
    state->second_key = 0;
    state->first_buffer_address = (u32)memalign(64, resident_get_resource_size(g_resource_archive, key));

    if (!state->first_buffer_address)
    {
        return 0;
    }

    state->second_buffer_address = 0;

    if (!resident_queue_resource_request(g_resource_queue, key, (void*)state->first_buffer_address, 0x1357F, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        return 0;
    }

    object->status = 1;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FDCD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FE020);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", update__16FieldClass15BB90Fv);

extern "C" void func_002FD800(FieldStatus14* object);

/** @brief Restore the previous display, release the auxiliary display, and delete the window. */
void FieldClass15BB90::func_001DD7B0()
{
    func_002FD800(this);

    if (display && display_attached && previous_display)
    {
        display_attached = 0;
        g_display_manager->current_display = previous_display;
        lib_object_detach_owner(display);
        display->destroy();
        display = 0;
    }

    lib_object_detach_owner(this);
    delete this;
}

FieldClass15BB90::~FieldClass15BB90()
{
}

/** @brief Initialize window state, owned transform storage, and homogeneous vectors. */
FieldClass15BB90::FieldClass15BB90()
{
    status = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2c = 0;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    unk3c = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk4c = 0;
    unk50 = 0;
    previous_display = 0;
    unk58 = 0;
    unk54 = 0;
    unk5b = 0;
    display_attached = 0;
    unk5c = 0;
    display = 0;
    unk78 = 0;
    clear_vector(&unk80);
    unk80.w = 1.0f;
    clear_vector(&unk90);
    unk90.w = 1.0f;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldClass15BBB0::get_default_list_kind()
{
    return 3;
}

/** @brief Draw in bucket 9. */
void FieldClass15BBB0::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldClass15BBB0::destroy()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FE8C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FEA60);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", func_002FEC10);

/**
 * @brief Start the object's DMA chain on channel 1 (VIF1).
 * @param channel DMA channel; unused.
 */
void FieldClass15BBB0::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = 0;
    *D1_TADR = reinterpret_cast<u32>(chain) & 0x0FFFFFFF;
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the object's packet.
 * @param channel DMA channel; unused.
 */
void FieldClass15BBB0::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the object's DMA submission. */
void FieldClass15BBB0::render()
{
    resident_dma_queue_push(reinterpret_cast<ResidentDmaQueue*>(D_001B6610), this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", build_packet__16FieldClass15BBB0FPCvPv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", update__16FieldClass15BBB0Fv);

// TODO: The target inlines all six Lib base destructors, one more level than the default depth allows.
#pragma push
#pragma inline_depth(6)

/** @brief Free the buffers and the packet buffer, and clear the context's camera flag. */
FieldClass15BBB0::~FieldClass15BBB0()
{
    for (s32 i = 0; i < 6; i++)
    {
        delete[] unk980[i];
        unk980[i] = 0;
    }

    delete[] unk998;
    unk998 = 0;
    delete packet;
    packet = 0;
    g_field_context_ref->context->unkdd.unk5 = 0;
}
#pragma pop

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F9C90", __ct__16FieldClass15BBB0Fv);

/**
 * @brief Flag the stop request.
 * @param argument Unused.
 */
void FieldClass15BC40::func_001DDB30(void* argument)
{
    requested = 1;
}

