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
#include "overlays/lib/transform_owner_inlines.h"
#include "main/archive.h"
#include "main/decode.h"
#include "main/resource_queue.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/field_class_1530A0.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/text_001DED80.h"
#include "overlays/1067-00/text_001F9B70.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_002CEAF0.h"
#include "overlays/1067-00/text_001ED7E0.h"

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

extern "C" s16 func_40CC70(ResidentObject1B64F8* inventory, u16 item_type, u8 modification_number, u8 creator_id, const u16* factors, bool new_item);

extern "C" const u16 D_32348E[];

extern "C" void func_40C690(ResidentObject1B64F8* inventory);

extern "C" u16 func_0040D930(const ItemCreationAllocationRecord* record, u32 index);

extern "C" const LibRecord504AA0 D_504AA0[];

extern "C" const s16 D_3234A0[][20];

extern "C" const u8 D_32A280[20];

extern "C" void func_40D1E0(ResidentObject1B64F8* inventory, ItemCreationAllocationRecord* record);

extern "C" void func_40D260(ResidentObject1B64F8* inventory, ItemCreationAllocationRecord* record);

extern "C" void func_40D050(ResidentObject1B64F8* inventory, u16 item_type);

extern "C" void func_40D2E0(ItemCreationAllocationRecord* record, u16 item_code, u8 modification_number, const u16* factors, bool new_item,
                            bool suppress_allocation_id);

extern "C" const u16 D_32A2A0[];

extern "C" s32 func_40C9F0(ResidentObject1B64F8* inventory, s16 identifier);

extern "C" const u16 D_501EE0[][200];

extern "C" const u16 D_31C730[][7][200];

/** GS A+D packet that flushes the texture cache and sets context 2's texture, blend and test state. */
struct FieldTextureStatePacket
{
    GsGifTag tag;
    GsRegisterValue registers[6];
};

extern "C" const u16* D_31A500[42];

/** Resident view of the 38 inventor records that follow the item types. */
struct TransactionInventors
{
    u8 unk00[0x10D88];
    FieldByteState0A inventors[38];
};

/** Six-byte NPC inventor record with its talent and one-based creation skill. */
struct TransactionInventorTalent
{
    u8 unk00;
    u8 unk01;
    u8 talent;
    u8 skill;
    s8 unk04;
    s8 unk05;
};

/** Thirteen-byte party inventor record with its eight creation-skill talents. */
struct TransactionPartyTalents
{
    u8 talents[8];
    u8 unk08;
    u8 unk09;
    u8 unk0a;
    s8 unk0b;
    s8 unk0c;
};

extern "C" const TransactionInventorTalent D_501DA0[];

extern "C" const TransactionPartyTalents D_501E50[];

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

/**
 * @brief Store a new Fol amount, limited to 0 through 99999999, when the record checksum is valid, and reseal it.
 * @param record Checked resident record.
 * @param value Fol to store.
 */
static inline void set_checked_fol(ResidentCheckedRecord* record, s32 value)
{
    u16 checksum = record->checksum;

    if (checksum == lib_compute_checksum(record->checksum_seed, record->unk26, (u8*)&record->checksum - record->unk26))
    {
        value += 40597;
        value = clamp(value, 40597, 100040596);
        value -= 40597;
        record->encoded_fol = value ^ 0x7CE3C7F7;
        record->checksum_seed = resident_next_random_word();
        record->checksum = lib_compute_checksum(record->checksum_seed, record->unk26, (u8*)&record->checksum - record->unk26);
    }
}

/**
 * @brief Test whether a target entry is still taking part (its state is not three).
 * @param entry Target entry.
 * @return One unless the entry is in state three.
 */
static inline u8 target_entry_active(const FieldStateTargetEntry* entry)
{
    return entry->unk1f != 3;
}

/**
 * @brief Add to a target's amount, keeping it at most 99999999.
 * @param amount Amount to add.
 * @param target Target to credit.
 */
static inline void add_target_amount(u32 amount, FieldByteState0A* target)
{
    amount += target->unk00;
    target->unk00 = amount < 100000000 ? amount : 99999999;
}

/**
 * @brief Test whether an inventor is a party member.
 * @param inventor_id Inventor ID.
 * @return One for party-member inventor IDs, otherwise zero.
 */
static inline u8 is_party_inventor(u8 inventor_id)
{
    return inventor_id >= 29;
}

/**
 * @brief Find a party member's creation talents.
 * @param index Party-member index within the table.
 * @return Talent record at that index.
 */
static inline const TransactionPartyTalents* party_talent_record(s32 index)
{
    return &D_501E50[index];
}

/**
 * @brief Find an NPC inventor's talent record.
 * @param index Inventor ID minus one.
 * @return Record at that index.
 */
static inline const TransactionInventorTalent* inventor_talent_record(s32 index)
{
    return &D_501DA0[index];
}

/**
 * @brief Read an inventor's byte at 0x1 (NPC table) or 0x9 (party table).
 * @param inventor_id Inventor ID.
 * @return The byte.
 */
static inline u8 inventor_unk01(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_talent_record(inventor_id - 29)->unk09;
    }

    return inventor_talent_record(inventor_id - 1)->unk01;
}

/**
 * @brief Read an inventor's signed byte at 0x4 (NPC table) or 0xB (party table).
 * @param inventor_id Inventor ID.
 * @return The byte.
 */
static inline s32 inventor_unk04(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_talent_record(inventor_id - 29)->unk0b;
    }

    return inventor_talent_record(inventor_id - 1)->unk04;
}

/**
 * @brief Read an inventor's signed byte at 0x5 (NPC table) or 0xC (party table).
 * @param inventor_id Inventor ID.
 * @return The byte.
 */
static inline s32 inventor_unk05(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_talent_record(inventor_id - 29)->unk0c;
    }

    return inventor_talent_record(inventor_id - 1)->unk05;
}

/**
 * @brief Test an optional inventor ID: zero or one through thirty-eight.
 * @param inventor_id Inventor ID, or zero.
 * @return One when the ID is valid.
 */
static inline u8 valid_inventor_id(u8 inventor_id)
{
    return inventor_id >= 1 && inventor_id < 39;
}

/**
 * @brief Test an optional one-based creation skill: one through nine.
 * @param skill Creation skill.
 * @return One when the skill is valid.
 */
static inline u8 valid_skill(u8 skill)
{
    return skill >= 1 && skill < 10;
}


/**
 * @brief Find a resident inventor record by its one-based ID.
 * @param inventory Resident item inventory.
 * @param inventor_id One-based inventor ID.
 * @return Inventor record.
 */
static inline FieldByteState0A* inventor_record(ResidentObject1B64F8* inventory, u8 inventor_id)
{
    return &reinterpret_cast<TransactionInventors*>(inventory)->inventors[inventor_id - 1];
}


/**
 * @brief Split a development difficulty between two or three inventors.
 * @param difficulty Creation difficulty, replaced with the lead inventor's part.
 * @param count Number of inventors sharing the work.
 * @return Part for each helping inventor; only meaningful for a count of two or three.
 */
static inline s32 split_share(s32& difficulty, u8 count)
{
    s32 share;

    if (count == 3)
    {
        share = difficulty / 3;
        difficulty = share + difficulty % 3;
        return share;
    }

    if (count == 2)
    {
        share = difficulty / 2;
        difficulty = share + difficulty % 2;
        return share;
    }

    return share;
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

/** Model request keys at offsets 18 and 1A and raw buffer addresses at 1C and 20. */
struct FieldModelRequests
{
    u8 pad00[0x18];
    s16 first_key;
    s16 second_key;
    u32 first_buffer_address;
    u32 second_buffer_address;
};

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
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    u32 price = func_40D760(allocation);
    u16 item_code = sold_definition_index(allocation) + 1;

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
 * @brief Sell an item instance: credit its sale price and remove it from the inventory.
 * @param transaction Shop transaction containing the play time used for pricing.
 * @param identifier One-based allocation identifier.
 * @return Result of removing the instance, or zero for an invalid or unsellable instance.
 */
s32 shop_sell_item(ShopTransaction* transaction, s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    u32 price = transaction_sale_price(transaction, identifier);
    ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
    u16 checksum = record->checksum;
    u32 fol;

    if (checksum != lib_compute_checksum(record->checksum_seed, record->unk26, (u8*)&record->checksum - record->unk26))
    {
        fol = 0;
    }
    else
    {
        fol = record->encoded_fol ^ 0x7CE3C7F7;
    }

    fol += price;
    set_checked_fol(record, fol);
    return func_40C9F0(D_001B64F8, identifier);
}

/**
 * @brief Add every pending purchase to the inventory, reduce finite shop stock and charge the total.
 * @param transaction Shop transaction to complete.
 */
void shop_complete_purchase(ShopTransaction* transaction)
{
    ItemCreationCategoryRecord* item = D_001B64F8->item_types;

    for (s32 index = 0; index < 750; index++, item++)
    {
        s32 quantity = transaction->purchase_quantities[index];

        if (quantity > 0)
        {
            for (s32 count = 0; count < quantity; count++)
            {
                u8 creator = item->inventor_id;
                func_40CC70(D_001B64F8, item->catalog_index + 1, 0, creator, 0, true);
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

    if (checksum != lib_compute_checksum(record->checksum_seed, record->unk26, (u8*)&record->checksum - record->unk26))
    {
        fol = 0;
    }
    else
    {
        fol = record->encoded_fol ^ 0x7CE3C7F7;
    }

    fol -= transaction->purchase_total;
    set_checked_fol(record, fol);

    for (s32 index = 0; index < 750; index++)
    {
        transaction->purchase_quantities[index] = 0;
    }

    transaction->purchase_total = 0;
    transaction->pending_unsellable_count = 0;
    transaction->pending_sellable_count = 0;
}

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


/**
 * @brief Forward the object to func_002FB840.
 * @param object Object to forward.
 */
extern "C" void func_002FAE00(FieldStateTargets* object)
{
    func_002FB840(object);
}

/**
 * @brief Create the target's finished items, then release the targets.
 * @param object Category-one development target.
 */
extern "C" void func_002FAE20(FieldClass15BB30* object)
{
    if (object->unk3b0 > 0)
    {
        u8 creator = object->unk80[object->unk3c4];

        for (s32 index = 0; index < object->unk3b0; index++)
        {
            func_40CC70(D_001B64F8, object->unk3c8, 0, creator, 0, true);
        }
    }

    func_002FB840(object);
}

/**
 * @brief Advance the category-one development target by one step.
 * @param object Category-one development target.
 * @return One when the step produced an item, otherwise zero.
 */
extern "C" s32 func_002FAEB0(FieldClass15BB30* object)
{
    func_002FB8A0(object);
    s32 result = 0;

    if (func_002FB6F0(object))
    {
        s32 roll = resident_random_below(100);
        s32 chance = object->unk68 - object->unk3bc;

        if (roll < chance)
        {
            object->unk3b0++;
            result = 1;
        }

        func_002FB650(object);
    }

    func_002FB5B0(object, result != 0);
    object->unk60++;
    object->unk88[1] = result;
    return result;
}

/**
 * @brief Set up the new-item development target: draw candidate item types from the inventors' recipe lists.
 * @param object New-item development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill, or zero.
 * @return One on success, or zero for an invalid argument or when no recipe applies.
 */
extern "C" u8 func_002FAF50(FieldClass15BB30* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill)
{
    FieldClass15BB30Pick* pick = object->unk90;

    for (s32 index = 0; index < 200; index++, pick++)
    {
        pick->item_type = 0;
        pick->entry = 0;
    }

    object->unk3b0 = object->unk3b4 = object->unk3b8 = object->unk3bc = object->unk3c0 = object->unk3c4 = 0;
    object->unk3c8 = 0;

    if (!func_002FBA90(object, 1, workshop, line, first, second, third, skill))
    {
        return 0;
    }

    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            u8 inventor_id = entry->target->inventor_id;
            const u16* recipes;

            if (is_party_inventor(inventor_id))
            {
                recipes = D_31C730[(s32)inventor_id - 29][object->unk86 - 1];
            }
            else
            {
                recipes = D_501EE0[inventor_id - 1];
            }

            entry->recipes = recipes;

            if (recipes)
            {
                s32 count = 0;

                for (s32 slot = 0; slot < 200; slot++, recipes++)
                {
                    if (*recipes > 0 && !D_001B64F0[*recipes - 1].unused)
                    {
                        count++;
                    }
                }

                entry->unk1d = count;
            }
        }
    }

    pick = object->unk90;

    for (s32 slot = 0; slot < 200; slot++)
    {
        u16 best_type = 0;
        s32 best_entry = 0;
        u32 best_roll = 0;
        FieldStateTargetEntry* candidate = object->entries;

        for (s32 index = 0; index < object->unk87; index++, candidate++)
        {
            if (target_entry_active(candidate) && candidate->recipes)
            {
                u16 item_type = candidate->recipes[slot];

                if (item_type > 0 && !D_001B64F0[item_type - 1].unused)
                {
                    u32 roll = resident_next_random_word();

                    if (roll >= best_roll)
                    {
                        best_roll = roll;
                        best_type = item_type;
                        best_entry = index;
                    }
                }
            }
        }

        if (best_type)
        {
            pick->item_type = best_type;
            pick->entry = best_entry;
            pick++;
            object->unk3b4++;
            object->entries[best_entry].unk1e++;
        }
    }

    if (object->unk3b4 == 0)
    {
        return 0;
    }

    object->unk3b8 = resident_random_below(object->unk3b4);
    FieldClass15BB30Pick* chosen = &object->unk90[object->unk3b8];
    object->unk3c8 = chosen->item_type;
    object->unk3c4 = chosen->entry;
    FieldStateTargetEntry* other = object->entries;

    for (s32 index = 0; index < object->unk87; index++, other++)
    {
        if (target_entry_active(other) && index != object->unk3c4 && other->unk1e <= other->unk1d / 3)
        {
            other->unk1f = 3;
            object->unk88[0]--;
        }
    }

    func_002FB9B0(object);
    func_002FB8E0(object, func_414130(&D_001B64F8->item_types[object->unk3c8 - 1]) / 10);
    s32 difficulty = D_001B64F0[object->unk3c8 - 1].creation_difficulty;
    object->unk3bc = difficulty;
    object->unk3c0 = difficulty;
    s32 lead;
    s32 share;

    if (object->unk88[0] == 3)
    {
        s32 odd = difficulty % 2;
        lead = difficulty / 2 + odd;
        difficulty -= lead;
        odd = difficulty % 2;
        lead += odd;
        share = difficulty / 2;
    }
    else if (object->unk88[0] == 2)
    {
        share = difficulty / 3;
        lead = difficulty - share;
    }
    else
    {
        lead = difficulty;
        share = 0;
    }

    FieldStateTargetEntry* member = object->entries;

    for (s32 index = 0; index < object->unk87; index++, member++)
    {
        if (target_entry_active(member))
        {
            member->unk18 = index == object->unk3c4 ? lead : share;
        }
    }

    return 1;
}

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

/**
 * @brief Clear the state of every populated target that is not in state three.
 * @param object Receiver containing the target entries.
 */
extern "C" void func_002FB560(FieldStateTargets* object)
{
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            entry->unk1f = 0;
        }
    }
}

/**
 * @brief Finish every target that is not in state three, crediting each target's amount on success.
 * @param object Receiver containing the target entries.
 * @param succeeded Whether the step succeeded.
 */
extern "C" void func_002FB5B0(FieldStateTargets* object, bool succeeded)
{
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            s32 state;

            if (succeeded)
            {
                add_target_amount(entry->unk18, entry->target);

                state = 1;
            }
            else
            {
                state = 2;
            }

            entry->unk1f = state;
        }
    }
}

/**
 * @brief Randomly reduce the targets' remaining amount at 0x68 by up to a fifth of the per-target amount at 0x6C.
 * @param object Receiver containing the target entries.
 */
extern "C" void func_002FB650(FieldStateTargets* object)
{
    s32 roll = resident_random_below(200);
    s32 share = object->unk6c / object->unk87;

    if (share < roll)
    {
        s32 remaining = object->unk68 - (resident_random_below(share / 5) + 1);

        object->unk68 = remaining > 0 ? remaining : 0;
    }
}

/**
 * @brief Pay the receiver's Fol cost when the saved Fol covers it, otherwise flag the shortage.
 * @param object Receiver containing the cost.
 * @return True when the cost was paid.
 */
extern "C" bool func_002FB6F0(ItemCreationTargetPrefix* object)
{
    bool paid = false;
    ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
    u16 checksum = record->checksum;
    s32 fol;

    if (checksum != lib_compute_checksum(record->checksum_seed, record->unk26, (u8*)&record->checksum - record->unk26))
    {
        fol = 0;
    }
    else
    {
        fol = record->encoded_fol ^ 0x7CE3C7F7;
    }

    if (fol >= object->unk78)
    {
        fol -= object->unk78;
        set_checked_fol(record, fol);
        paid = true;
    }
    else
    {
        object->unk88[2] = 1;
    }

    return paid;
}

/**
 * @brief Clear every populated target's byte at 0xA, then run the game state update.
 * @param object Receiver containing the target entries.
 */
extern "C" void func_002FB840(FieldStateTargets* object)
{
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++)
    {
        entry->target->unk0a = 0;
        entry++;
    }

    func_40C690(D_001B64F8);
}

void func_002FB8A0(FieldStateTargets* object)
{
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++)
    {
        entry->target->unk0a = 2;
        entry++;
    }
}

/**
 * @brief Store the receiver's value at 0x70 and derive its Fol cost from it with a random markup.
 * @param object Receiver containing the targets' totals.
 * @param value Value to store.
 */
extern "C" void func_002FB8E0(FieldStateTargets* object, u32 value)
{
    object->unk70 = value;
    u32 base;
    s32 total;
    total = object->unk74;
    base = object->unk70;
    s32 percent = total + (resident_random_below(11) + 95);
    s32 cost = 0.5f + base * (float)percent / 100.0f;
    object->unk78 = cost > 0 ? cost : 1;
}

/**
 * @brief Total the active targets' amounts and store them in the receiver's totals.
 * @param object Receiver containing the target entries.
 */
extern "C" void func_002FB9B0(FieldStateTargets* object)
{
    s32 first = 0;
    s32 second = 0;
    s32 third = 0;
    s32 fourth = 0;
    FieldStateTargetEntry* entry = object->entries;

    for (s32 i = 0; i < object->unk87; i++, entry++)
    {
        if (target_entry_active(entry))
        {
            first += entry->unk08;
            second += entry->unk0c;
            third += entry->unk10;
            fourth += entry->unk14;
        }
    }

    u8 kind = object->unk86;

    if (kind > 0 && kind < 8)
    {
        s32 index = D_32348E[kind] - 1;
        ItemCreationCategoryRecord* item = &D_001B64F8->item_types[index];

        if (item->inventory_count > 0)
        {
            first += 20;
        }
    }

    object->unk68 = first;
    object->unk64 = first;
    object->unk6c = second;
    object->unk74 = third;
    object->unk7c = fourth;
}

/**
 * @brief Reset the targets and set them up for a workshop line and up to three inventors.
 * @param object Targets to set up.
 * @param kind Development kind.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill from one through nine, or zero.
 * @return One on success, or zero for an invalid argument.
 */
extern "C" u8 func_002FBA90(ItemCreationTargetPrefix* object, u8 kind, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill)
{
    for (s32 index = 0; index < 3; index++)
    {
        FieldStateTargetEntry* entry = &object->entries[index];
        entry->target = 0;
        entry->recipes = 0;
        entry->unk08 = entry->unk0c = entry->unk10 = entry->unk14 = entry->unk18 = 0;
        entry->unk1c = entry->unk1d = entry->unk1e = entry->unk1f = 0;
    }

    object->unk60 = object->unk64 = object->unk68 = object->unk70 = object->unk78 = object->unk6c = 0;
    object->unk74 = object->unk7c = 0;

    for (s32 index = 0; index < 3; index++)
    {
        object->unk80[index] = 0;
    }

    object->unk83 = object->unk84 = object->unk85 = object->unk86 = object->unk87 = object->unk88[0] = 0;
    object->unk88[1] = object->unk88[2] = 0;
    u8 valid = workshop > 0 && workshop < 13;

    if (!valid)
    {
        return 0;
    }

    if (line < 0 || 2 < line)
    {
        return 0;
    }

    if (first > 0 && !valid_inventor_id(first))
    {
        return 0;
    }

    if (second > 0 && !valid_inventor_id(second))
    {
        return 0;
    }

    if (third > 0 && !valid_inventor_id(third))
    {
        return 0;
    }

    if (skill > 0 && !valid_skill(skill))
    {
        return 0;
    }

    object->unk83 = kind;
    object->unk84 = workshop;
    object->unk85 = line;
    object->unk80[0] = first;
    object->unk80[1] = second;
    object->unk80[2] = third;
    object->unk86 = skill;
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < 3; index++)
    {
        s32 id = object->unk80[index];

        if (id != 0)
        {
            FieldByteState0A* inventor = inventor_record(D_001B64F8, id);
            entry->unk1c = index;
            entry->target = inventor;
            u8 talent = 0;
            u8 valid_skill = object->unk86 > 0 && object->unk86 < 10;

            if (valid_skill)
            {
                u8 inventor_id = inventor->inventor_id;

                if (is_party_inventor(inventor_id))
                {
                    talent = party_talent_record(inventor_id - 29)->talents[object->unk86 - 1];
                }
                else
                {
                    const TransactionInventorTalent* record = inventor_talent_record(inventor_id - 1);

                    if (object->unk86 == record->skill)
                    {
                        talent = record->talent;
                    }
                }
            }

            entry->unk08 = talent;
            entry->unk0c = inventor_unk01(inventor->inventor_id);
            entry->unk10 = inventor_unk04(inventor->inventor_id);
            entry->unk14 = inventor_unk05(inventor->inventor_id);

            if (skill > 0 && entry->unk08 == 0)
            {
                entry->unk1f = 3;
            }
            else
            {
                object->unk88[0]++;
            }

            object->unk87++;
            entry++;
        }
    }

    return 1;
}

/**
 * @brief Test whether an item instance has a factor whose record has a nonzero five-bit field at bit 20.
 * @param identifier One-based allocation identifier.
 * @return One when such a factor exists, otherwise zero (also for an invalid or free instance).
 */
u8 func_002FBED0(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < 8; index++)
    {
        s32 factor = func_0040D930(allocation, index);

        if (factor > 0 && factor != 700)
        {
            s32 record = factor - 1;

            if (D_504AA0[record].unk14 > 0)
            {
                count++;
            }
        }
    }

    return count > 0;
}

/**
 * @brief Forward the object to func_002FB840.
 * @param object Object to forward.
 */
extern "C" void func_002FBFC0(FieldStateTargets* object)
{
    func_002FB840(object);
}

/**
 * @brief Apply the refinement target's factor changes to its allocation, then release the targets.
 * @param object Refinement development target.
 */
extern "C" void func_002FBFE0(FieldClass15BB50* object)
{
    if (object->unkb4 > 0)
    {
        ItemCreationAllocationRecord* record = object->unk90;
        ResidentObject1B64F8* inventory = D_001B64F8;
        func_40D1E0(inventory, record);
        u16 code = record->definition_index() + 1;
        ItemCreationCategoryRecord* item = &inventory->item_types[code - 1];
        u8 count = item->modification_count + 1;

        if (99 < count)
        {
            count = 99;
        }

        item->modification_count = count;
        func_40D2E0(record, code, count, object->unk96, true, false);
        func_40D260(inventory, record);
        func_40D050(inventory, code);
    }

    func_002FB840(object);
}

/**
 * @brief Advance the refinement development target by one step.
 * @param object Refinement development target.
 * @return Zero when nothing changed, one for a factor change, two once every planned change is done.
 */
extern "C" s32 func_002FC120(FieldClass15BB50* object)
{
    if (object->unk88[1] == 2)
    {
        return object->unk88[1];
    }

    func_002FB8A0(object);
    s32 result = 0;

    if (func_002FB6F0(object))
    {
        u16* factor = &object->unk96[object->unkac[object->unkb4]];
        const s16* changes = D_3234A0[*factor - 1];
        u8 candidates[20];
        s32 count = 0;

        for (s32 index = 0; index < 20; index++)
        {
            if (changes[index] != 0)
            {
                candidates[count++] = index;
            }
        }

        u8 pick = candidates[resident_random_below(count)];
        s32 change = changes[pick];
        s32 threshold = D_32A280[pick];
        s32 roll = resident_random_below(200);
        s32 chance = threshold + object->unk68 / 10;

        if (roll < chance)
        {
            result = 1;
        }

        if (result)
        {
            if (change == 0x7FFF)
            {
                *factor = 0;
            }
            else if (change > 0)
            {
                *factor = change;
            }
            else
            {
                u16* slot = object->unk96;

                for (s32 index = 0; index < 8; index++, slot++)
                {
                    if (*slot == 0)
                    {
                        *slot = -change;
                        break;
                    }
                }
            }

            if (++object->unkb4 >= object->unkb0)
            {
                result = 2;
            }
        }

        func_002FB650(object);
    }

    func_002FB5B0(object, result != 0);
    object->unk60++;
    object->unk88[1] = result;
    return result;
}

/**
 * @brief Set up the refinement development target for an item instance.
 * @param object Refinement development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill, or zero.
 * @param identifier One-based allocation identifier of the item to refine.
 * @return One on success, or zero for an invalid argument or an item without a qualifying factor.
 */
extern "C" u8 func_002FC310(FieldClass15BB50* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill, s16 identifier)
{
    object->unk90 = 0;
    object->unk94 = 0;

    for (s32 index = 0; index < 8; index++)
    {
        object->unk96[index] = 0;
    }

    object->unka8 = 0;

    for (s32 index = 0; index < 3; index++)
    {
        object->unkac[index] = 0;
    }

    object->unkb0 = object->unkb4 = 0;

    if (!func_002FBA90(object, 2, workshop, line, first, second, third, skill))
    {
        return 0;
    }

    func_002FB9B0(object);
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    object->unk90 = allocation;
    object->unk94 = identifier;
    s32 count = 0;
    u32 total = 0;
    u8 slots[8];

    for (s32 index = 0; index < 8; index++)
    {
        s32 factor = object->unk96[index] = func_0040D930(object->unk90, index);

        if (factor > 0 && factor != 700)
        {
            object->unka8++;
            const LibRecord504AA0* record = &D_504AA0[factor - 1];

            if (record->unk14 > 0)
            {
                slots[count++] = index;
            }

            total += record->price;
        }
    }

    if (count == 0)
    {
        return 0;
    }

    func_002FB8E0(object, total / object->unka8);
    object->unkb0 = resident_random_below(count < 4 ? count : 3) + 1;

    for (s32 index = 0; index < object->unkb0; index++)
    {
        s32 pick = resident_random_below(count);
        object->unkac[index] = slots[pick];
        count--;

        for (; pick < count; pick++)
        {
            slots[pick] = slots[pick + 1];
        }
    }

    u16 code = object->unk90->definition_index() + 1;
    s32 difficulty = D_001B64F0[code - 1].creation_difficulty;
    s32 share = split_share(difficulty, object->unk88[0]);

    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            entry->unk18 = index == 0 ? difficulty : share;
        }
    }

    return 1;
}

/**
 * @brief Test whether an item instance of category zero has an empty factor slot.
 * @param identifier One-based allocation identifier.
 * @return One when it has an empty factor slot, otherwise zero (also for an invalid or free instance).
 */
u8 func_002FC730(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, identifier);

    if (!allocation || !allocation_in_use(allocation) || transaction_item_category(&D_001B64F0[allocation->definition_index()]) != 0)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < 8; index++)
    {
        if (func_0040D930(allocation, index) == 0)
        {
            count++;
        }
    }

    return count > 0;
}

/**
 * @brief Test whether an item instance that is a synthesis material has a factor.
 * @param identifier One-based allocation identifier.
 * @return One when it has a factor, otherwise zero (also for an invalid or free instance).
 */
u8 func_002FC880(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, identifier);

    if (!allocation || !allocation_in_use(allocation) || !D_001B64F0[allocation->definition_index()].synthesis_material)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < 8; index++)
    {
        s32 factor = func_0040D930(allocation, index);

        if (factor > 0 && factor != 700)
        {
            count++;
        }
    }

    return count > 0;
}

/**
 * @brief Forward the object to func_002FB840.
 * @param object Object to forward.
 */
extern "C" void func_002FC9D0(FieldStateTargets* object)
{
    func_002FB840(object);
}

/**
 * @brief Apply the upgrade target's factors to its allocation, consume its material, then release the targets.
 * @param object Upgrade development target.
 */
extern "C" void func_002FC9F0(FieldClass15BB70* object)
{
    if (object->unk104 > 0)
    {
        ItemCreationAllocationRecord* record = object->unkdc;
        ResidentObject1B64F8* inventory = D_001B64F8;
        func_40D1E0(inventory, record);
        u16 code = record->definition_index() + 1;
        ItemCreationCategoryRecord* item = &inventory->item_types[code - 1];
        u8 count = item->modification_count + 1;

        if (99 < count)
        {
            count = 99;
        }

        item->modification_count = count;
        func_40D2E0(record, code, count, object->unkf0, true, false);
        func_40D260(inventory, record);
        func_40D050(inventory, code);
        func_40C9F0(D_001B64F8, object->unk94);
    }

    func_002FB840(object);
}

/**
 * @brief Advance the upgrade development target by one step.
 * @param object Upgrade development target.
 * @return One for a completed step, two once every step or factor slot is used.
 */
extern "C" s32 func_002FCB40(FieldClass15BB70* object)
{
    if (object->unk88[1] == 2)
    {
        return object->unk88[1];
    }

    func_002FB8A0(object);
    s32 result = 0;

    if (func_002FB6F0(object))
    {
        FieldClass15BB70Step* step = &object->unk98[object->unk100++];
        s32 index = step->unk04 - 1;
        u16 factor = D_32A2A0[index];

        if (factor != 0)
        {
            object->unkf0[object->unke2[object->unk104++]] = factor;
        }

        result = 1;

        if (object->unk100 >= object->unkd8 || object->unk104 >= object->unkec)
        {
            result = 2;
        }
    }

    func_002FB5B0(object, result != 0);
    object->unk60++;
    object->unk88[1] = result;
    return result;
}

/**
 * @brief Set up the combination development target for a base item and a material item.
 * @param object Combination development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param base One-based allocation identifier of the item that receives factors.
 * @param material One-based allocation identifier of the item whose factors are transferred.
 * @return One on success, or zero for an invalid argument or items without usable factors.
 */
extern "C" u8 func_002FCC50(FieldClass15BB70* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, s16 base, s16 material)
{
    object->unk90 = 0;
    object->unk94 = 0;

    for (s32 index = 0; index < 8; index++)
    {
        object->unk98[index].unk00 = 0;
        object->unk98[index].unk04 = 0;
    }

    object->unkd8 = 0;
    object->unkdc = 0;
    object->unke0 = 0;

    for (s32 index = 0; index < 8; index++)
    {
        object->unke2[index] = 0;
    }

    object->unkec = 0;

    for (s32 index = 0; index < 8; index++)
    {
        object->unkf0[index] = 0;
    }

    object->unk100 = object->unk104 = 0;

    if (!func_002FBA90(object, 3, workshop, line, first, second, third, 0))
    {
        return 0;
    }

    func_002FB9B0(object);
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, material);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    object->unk90 = allocation;
    object->unk94 = material;
    FieldClass15BB70Step* step = object->unk98;

    for (s32 index = 0; index < 8; index++)
    {
        u16 factor = func_0040D930(object->unk90, index);

        if (factor > 0 && factor != 700)
        {
            step->unk00 = D_504AA0[factor - 1].price;
            step->unk04 = factor;
            step++;
            object->unkd8++;
        }
    }

    if (object->unkd8 == 0)
    {
        return 0;
    }

    allocation = transaction_allocation(D_001B64F8, base);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    object->unkdc = allocation;
    object->unke0 = base;

    for (s32 index = 0; index < 8; index++)
    {
        u16 factor = object->unkf0[index] = func_0040D930(object->unkdc, index);

        if (factor == 0)
        {
            object->unke2[object->unkec] = index;
            object->unkec++;
        }
    }

    s32 count = object->unkec;

    if (count == 0)
    {
        return 0;
    }

    count = count < object->unkd8 ? count : object->unkd8;

    u32 total = 0;
    FieldClass15BB70Step* source = object->unk98;

    for (s32 index = 0; index < count; index++)
    {
        total += source->unk00;
        source++;
    }

    func_002FB8E0(object, (total + func_40D760(object->unkdc)) / count);
    u16 code = object->unkdc->definition_index() + 1;
    s32 difficulty = D_001B64F0[code - 1].creation_difficulty;
    s32 share = split_share(difficulty, object->unk88[0]);
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            entry->unk18 = index == 0 ? difficulty : share;
        }
    }

    return 1;
}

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

/**
 * @brief Orbit the preview camera around the window's model and aim it at an offset point.
 * @param object Model window containing the camera and its look-at transform.
 * @param distance Distance from the model centre along the view direction.
 * @param pitch Vertical view angle, inverted before use.
 * @param yaw Horizontal view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point, inverted before use.
 */
extern "C" void func_002FD2E0(FieldStatus14* object, float distance, float pitch, float yaw, float side, float height)
{
    if (object->display)
    {
        pitch *= -1.0f;
        height *= -1.0f;
        float forward_x = lib_cosine(yaw) * lib_cosine(pitch);
        float forward_y = lib_sine(pitch);
        float forward_z = lib_sine(yaw) * lib_cosine(pitch);
        float lift = height * lib_sine(pitch);
        float offset_y = height * lib_cosine(pitch);
        float offset_x = side * lib_sine(yaw) - lift * lib_cosine(yaw);
        float offset_z = side * -lib_cosine(yaw) - lift * lib_sine(yaw);
        LibVector4 position;
        position.x = offset_x + (object->unk80.x + forward_x * distance);
        position.y = offset_y + (object->unk80.y + forward_y * distance);
        position.z = offset_z + (object->unk80.z + forward_z * distance);
        object->member.set_translation(offset_x, offset_y, offset_z);
        object->member.transform_dirty = 1;
        object->member.matrix_ready = 0;
        object->member.unk51 = 0;
        ((LibCamera*)object->display)->set_translation_vector(&position);
    }
}

extern "C" s32 func_002FD480(const FieldStatus14* object)
{
    return object->status == 0;
}

/**
 * @brief Apply the current animation set at a frame.
 * @param object Model window.
 * @param frame Frame to apply.
 */
static inline void apply_model_frame(FieldStatus14* object, float frame)
{
    if (object->unk44[object->unk2c0])
    {
        lib_animation_apply_frame(object->unk44[object->unk2c0], frame, 0);
    }

    if (object->unk44[object->unk2c0 + 2])
    {
        lib_animation_apply_frame(object->unk44[object->unk2c0 + 2], frame, 2);
    }
}

/**
 * @brief Wrap a frame into the current animation's length and apply it.
 * @param object Model window.
 * @param frame Frame to wrap and apply.
 * @return One when the animation has no length or the frame wrapped around, otherwise zero.
 */
static inline u8 play_model_frame(FieldStatus14* object, float frame)
{
    u8 looped = 0;

    if (object->unk78 < 1e-6f)
    {
        return 1;
    }

    while (frame >= object->unk78)
    {
        frame -= object->unk78;
        looped = 1;
    }

    apply_model_frame(object, frame);
    return looped;
}

/**
 * @brief Advance the window's model animation; at the end of a loop switch to a random animation set.
 * @param object Model window.
 */
extern "C" void func_002FD490(FieldStatus14* object)
{
    if (play_model_frame(object, object->unk2c4 += g_frame_ticks))
    {
        play_model_frame(object, object->unk2c4 = func_002FD640(object, resident_random_below(2), 0.0f));
    }
}

/**
 * @brief Switch the window's model to one of its two animation sets.
 * @param object Model window.
 * @param index Animation set, zero or one.
 * @param blend Blend duration from the previous set, or zero to restart without blending.
 * @return Starting frame after the switch, or zero when nothing changed.
 */
extern "C" float func_002FD640(FieldStatus14* object, s32 index, float blend)
{
    if (index < 0 || index > 1)
    {
        return 0.0f;
    }

    if (!object->unk44[index])
    {
        return 0.0f;
    }

    s32 previous = object->unk2c0;
    object->unk2c0 = index;

    if (object->unk44[object->unk2c0])
    {
        object->unk44[object->unk2c0]->started = 0;
    }

    if (object->unk44[object->unk2c0 + 2])
    {
        object->unk44[object->unk2c0 + 2]->started = 0;
    }

    if (object->unk44[object->unk2c0])
    {
        object->unk78 = object->unk44[object->unk2c0]->unk64;
    }

    if (object->unk44[object->unk2c0 + 2] && object->unk78 < object->unk44[object->unk2c0 + 2]->unk64)
    {
        object->unk78 = object->unk44[object->unk2c0 + 2]->unk64;
    }

    if (object->unk2c0 == previous)
    {
        return 0.0f;
    }

    if (blend == 0.0f)
    {
        object->unk2c4 = 0.0f;
        return 0.0f;
    }

    if (object->unk44[object->unk2c0] && object->unk44[previous])
    {
        object->unk2c4 = func_004BDE00(object->unk44[object->unk2c0], object->unk3c, object->unk44[previous], blend);
    }

    if (object->unk44[object->unk2c0 + 2] && object->unk44[previous + 2])
    {
        func_004BDE00(object->unk44[object->unk2c0 + 2], object->unk40, object->unk44[previous + 2], blend);
    }

    return object->unk2c4;
}

/**
 * @brief Release the window's animations, resource buffers, model objects and allocations.
 * @param object Model window.
 */
extern "C" void func_002FD800(FieldStatus14* object)
{
    FieldModelRequests* requests = (FieldModelRequests*)object;

    for (s32 index = 0; index < 4; index++)
    {
        if (object->unk44[index])
        {
            object->unk44[index]->destroy();
            object->unk44[index] = 0;
        }
    }

    for (s32 index = 0; index < 4; index++)
    {
        if (object->unk2c[index])
        {
            delete[] object->unk2c[index];
            object->unk2c[index] = 0;
        }
    }

    if (object->unk3c)
    {
        object->unk3c->destroy();
        object->unk3c = 0;
    }

    if (object->unk24)
    {
        resident_queue_allocation_release(g_resident_release_queues, object->unk24);
        object->unk24 = 0;
    }

    if (object->unk40)
    {
        object->unk40->destroy();
        object->unk40 = 0;
    }

    if (object->unk28)
    {
        resident_queue_allocation_release(g_resident_release_queues, object->unk28);
        object->unk28 = 0;
    }

    if (requests->first_buffer_address)
    {
        delete[] (u8*)requests->first_buffer_address;
        requests->first_buffer_address = 0;
    }

    if (requests->second_buffer_address)
    {
        delete[] (u8*)requests->second_buffer_address;
        requests->second_buffer_address = 0;
    }

    object->unk54 = 0;
}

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

/**
 * @brief Allocate aligned buffers and request two model resources for an idle window.
 * @param object Model window receiving the resources.
 * @param first_key Resident resource key of the first resource.
 * @param second_key Resident resource key of the second resource.
 * @return One when both requests are accepted, or zero when busy, an allocation fails or a submission fails.
 */
extern "C" s32 func_002FDA70(FieldStatus14* object, s32 first_key, s32 second_key)
{
    FieldModelRequests* state = (FieldModelRequests*)object;

    if (object->status != 0)
    {
        return 0;
    }

    state->first_key = first_key;
    state->second_key = second_key;
    state->first_buffer_address = (u32)memalign(64, resident_get_resource_size(g_resource_archive, first_key));

    if (!state->first_buffer_address)
    {
        return 0;
    }

    state->second_buffer_address = (u32)memalign(64, resident_get_resource_size(g_resource_archive, second_key));

    if (!state->second_buffer_address)
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        return 0;
    }

    if (!resident_queue_resource_request(g_resource_queue, first_key, (void*)state->first_buffer_address, 0x1357F, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        delete[] (u8*)state->second_buffer_address;
        state->second_buffer_address = 0;
        return 0;
    }

    if (!resident_queue_resource_request(g_resource_queue, second_key, (void*)state->second_buffer_address, 0x1357F, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->second_buffer_address;
        state->second_buffer_address = 0;
        resident_cancel_resource_requests(g_resource_queue, first_key, state->first_buffer_address, 0, -1, 0);
        object->status = 8;
        return 0;
    }

    object->status = 1;
    return 1;
}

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

/**
 * @brief Build the window's model scenes and animations from the loaded resources.
 * @param object Model window whose resources finished loading.
 * @return One on success, or zero when an object couldn't be created.
 */
extern "C" s32 func_002FDCD0(FieldStatus14* object)
{
    FieldModelRequests* requests = (FieldModelRequests*)object;
    delete (u8*)requests->first_buffer_address;
    requests->first_buffer_address = 0;
    delete (u8*)requests->second_buffer_address;
    requests->second_buffer_address = 0;

    if (object->unk5a < 3 && object->unk58)
    {
        u8* swap = object->unk2c[2];
        object->unk2c[2] = object->unk2c[1];
        object->unk2c[1] = swap;
    }

    if (object->unk24)
    {
        object->unk3c = new (0) LibScene;

        if (!object->unk3c)
        {
            return 0;
        }

        lib_scene_use_data(object->unk3c, (u8*)RESIDENT_ALIGN_RESOURCE(object->unk24));
        FlushCache(0);
        lib_scene_build_objects(object->unk3c, g_display, g_update_list, g_light_list, g_display_manager, static_cast<LibRenderer*>(g_renderer), 0);
        static const char root_name[] = "Root";
        object->unk54 = static_cast<LibTransformOwner*>(lib_find_transform_entry(object->unk3c, root_name));
        object->unk54->set_translation_vector(&object->unk80);
        object->unk54->set_orientation(&object->unk90);
    }

    if (object->unk28 && object->unk3c)
    {
        object->unk40 = new (0) LibScene;

        if (!object->unk40)
        {
            return 0;
        }

        object->unk40->linked = object->unk3c;
        lib_scene_use_data(object->unk40, (u8*)RESIDENT_ALIGN_RESOURCE(object->unk28));
        FlushCache(0);
        lib_scene_build_objects(object->unk40, g_display, g_update_list, g_light_list, g_display_manager, static_cast<LibRenderer*>(g_renderer), 0);
    }

    for (s32 index = 0; index < 4; index++)
    {
        if (object->unk2c[index])
        {
            object->unk44[index] = new (0) LibAnimation;

            if (!object->unk44[index])
            {
                return 0;
            }

            object->unk44[index]->set_resource((void*)RESIDENT_ALIGN_RESOURCE(object->unk2c[index]));

            switch (index)
            {
                case 0:
                    lib_animation_bind_channels(object->unk44[0], object->unk3c, 0);
                    lib_animation_apply_frame(object->unk44[0], 0.0f, 0);
                    object->unk78 = object->unk44[0]->unk64;
                    break;
                case 1:
                    lib_animation_bind_channels(object->unk44[1], object->unk3c, 0);
                    break;
                case 2:
                    lib_animation_bind_channels(object->unk44[2], object->unk40, 0);
                    lib_animation_apply_frame(object->unk44[2], 0.0f, 0);

                    if (object->unk78 < object->unk44[2]->unk64)
                    {
                        object->unk78 = object->unk44[2]->unk64;
                    }

                    break;
                case 3:
                    lib_animation_bind_channels(object->unk44[3], object->unk40, 0);
                    break;
            }
        }
    }

    object->unk2c4 = 0.0f;
    object->unk2c0 = 0;
    return 1;
}

/**
 * @brief Decode the next block of the window's loaded model resources.
 * @param object Model window whose resources are being decoded.
 */
extern "C" void func_002FE020(FieldStatus14* object)
{
    FieldModelRequests* requests = (FieldModelRequests*)object;

    switch (object->unk16)
    {
        case 0:
            switch (object->unk17)
            {
                case 0:
                    object->unk24 = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 0, 1);

                    if (!object->unk24)
                    {
                        object->status = 7;
                        return;
                    }

                    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->unk24), 0);
                    object->unk17++;
                    object->unk59++;
                    break;
                case 1:
                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 1))
                    {
                        object->unk2c[0] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 1, 1);

                        if (!object->unk2c[0])
                        {
                            object->status = 7;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->unk2c[0]), 1);
                        object->unk5a++;
                        object->unk17++;
                        object->unk58 = 0;
                    }
                    else
                    {
                        object->unk16 = 1;
                        object->unk17 = 0;
                    }

                    break;
                case 2:
                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 2))
                    {
                        object->unk2c[1] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 2, 1);

                        if (!object->unk2c[1])
                        {
                            object->status = 7;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->unk2c[1]), 2);
                        object->unk5a++;
                        object->unk58 = 0;
                    }

                    object->unk16 = 1;
                    object->unk17 = 0;
                    break;
            }

            break;
        case 1:
            if (!requests->second_buffer_address)
            {
                object->status = 3;
                return;
            }

            switch (object->unk17)
            {
                case 0:
                    object->unk28 = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, 0, 1);

                    if (!object->unk28)
                    {
                        object->status = 7;
                        return;
                    }

                    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->unk28), 0);
                    object->unk17++;
                    object->unk59++;
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, object->unk17))
                    {
                        object->unk58 = 1;
                        object->unk2c[object->unk5a] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, object->unk17, 1);

                        if (!object->unk2c[object->unk5a])
                        {
                            object->status = 7;
                            return;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->unk2c[object->unk5a]),
                                                       object->unk17);
                        object->unk17++;
                        object->unk5a++;
                    }
                    else
                    {
                        object->status = 3;
                    }

                    break;
                default:
                    object->status = 3;
                    break;
            }

            break;
    }
}

/** @brief Advance the model window: wait for and decode its resources, build and animate the model, then release it. */
void FieldClass15BB90::update()
{
    FieldModelRequests* requests = (FieldModelRequests*)this;

    switch (status)
    {
        case 0:
            break;
        case 1:
            if (requests->first_buffer_address
                && resident_find_resource_request(g_resource_queue, requests->first_key, requests->first_buffer_address, 0, -1, 0))
            {
                break;
            }

            if (requests->second_buffer_address
                && resident_find_resource_request(g_resource_queue, requests->second_key, requests->second_buffer_address, 0, -1, 0))
            {
                break;
            }

            unk16 = 0;
            unk17 = 0;
            unk59 = 0;
            unk5a = 0;
            status = 2;
        case 2:
            func_002FE020(this);
            break;
        case 3:
            if (func_002FDCD0(this))
            {
                status = 4;
            }
            else
            {
                status = 5;
            }

            break;
        case 4:
            if (unk5b)
            {
                func_002FD490(this);
            }

            if (unk5c)
            {
                rotation += values[0] * g_frame_seconds;
                func_002FD2E0(this, values[1], values[2], rotation, values[3], values[4]);
            }

            break;
        case 5:
            func_002FD800(this);

            if (display && display_attached && previous_display)
            {
                display_attached = 0;
                g_display_manager->current_display = previous_display;
                lib_object_detach_owner(display);
                display->destroy();
                display = 0;
            }

            status = 6;
            break;
        case 6:
            status = 0;
            break;
        case 7:
            delete[] unk24;
            unk24 = 0;
            delete[] unk28;
            unk28 = 0;
            delete[] unk2c[0];
            unk2c[0] = 0;
            delete[] unk2c[1];
            unk2c[1] = 0;
            delete[] unk2c[2];
            unk2c[2] = 0;
            delete[] unk2c[3];
            unk2c[3] = 0;
            delete (u8*)requests->first_buffer_address;
            requests->first_buffer_address = 0;
            delete (u8*)requests->second_buffer_address;
            requests->second_buffer_address = 0;
            status = 0;
            break;
        case 8:
            if (requests->first_buffer_address
                && resident_find_resource_request(g_resource_queue, requests->first_key, requests->first_buffer_address, 0, -1, 0))
            {
                break;
            }

            if (requests->second_buffer_address
                && resident_find_resource_request(g_resource_queue, requests->second_key, requests->second_buffer_address, 0, -1, 0))
            {
                break;
            }

            if (resident_update_resource_queue(g_resource_queue))
            {
                break;
            }

            if (g_resource_archive->read_busy)
            {
                break;
            }

            delete[] (u8*)requests->first_buffer_address;
            requests->first_buffer_address = 0;
            delete[] (u8*)requests->second_buffer_address;
            requests->second_buffer_address = 0;
            status = 0;
            break;
    }
}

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
    unk2c[0] = 0;
    unk2c[1] = 0;
    unk2c[2] = 0;
    unk2c[3] = 0;
    unk3c = 0;
    unk40 = 0;
    unk44[0] = 0;
    unk44[1] = 0;
    unk44[2] = 0;
    unk44[3] = 0;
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

/**
 * @brief Free a marker slot.
 * @param marker Marker to clear.
 */
static inline void clear_marker(FieldClass15BBB0Marker* marker)
{
    marker->kind = -1;
    marker->timer = 0.0f;
    marker->pulsing = 0;
    marker->fading = 0;
    marker->expiring = 0;
}

/**
 * @brief Advance a marker's timer: count an expiring marker down, swing a pulsing one between 15 and 30, or fade a
 * plain one in up to 30.
 * @param marker Marker to advance.
 */
extern "C" void func_002FE8C0(FieldClass15BBB0Marker* marker)
{
    if (marker->kind == -1)
    {
        return;
    }

    if (marker->expiring)
    {
        marker->timer -= g_frame_ticks;

        if (marker->timer <= 0.0f)
        {
            clear_marker(marker);
        }
    }
    else if (marker->pulsing)
    {
        if (marker->fading)
        {
            marker->timer -= 0.25f * g_frame_ticks;

            if (marker->timer <= 15.0f)
            {
                marker->timer = 15.0f;
                marker->fading = 0;
            }
        }
        else
        {
            marker->timer += 0.25f * g_frame_ticks;

            if (marker->timer >= 30.0f)
            {
                marker->timer = 30.0f;
                marker->fading = 1;
            }
        }
    }
    else if (marker->timer < 30.0f)
    {
        marker->timer += g_frame_ticks;

        if (marker->timer > 30.0f)
        {
            marker->timer = 30.0f;
        }
    }
}

// TODO: Only level 4 reuses the slot offset across the placement switches like the game does.
#pragma push
#pragma optimization_level 4
/**
 * @brief Show a marker of the given kind unless one is already up, in the first free slot.
 * @param object Window that owns the markers.
 * @param kind Marker kind; picks the height.
 * @param pulsing Whether the marker pulses.
 */
extern "C" void func_002FEA60(FieldClass15BBB0* object, s8 kind, bool pulsing)
{
    for (s32 i = 0; i < 4; i++)
    {
        if (object->markers[i].kind == kind)
        {
            return;
        }
    }

    for (s32 i = 0; i < 4; i++)
    {
        if (object->markers[i].kind == -1)
        {
            object->markers[i].kind = -1;
            object->markers[i].timer = 0.0f;
            object->markers[i].pulsing = false;
            object->markers[i].fading = false;
            object->markers[i].expiring = false;
            object->markers[i].kind = kind;
            object->markers[i].pulsing = pulsing;

            if (object->unk9c4 != 0x8D0)
            {
                switch (kind)
                {
                case 2:
                    object->markers[i].x = 0x2C;
                    object->markers[i].y = 0x144;
                    return;
                case 4:
                case 5:
                    object->markers[i].x = 0x2C;
                    object->markers[i].y = 0x124;
                    return;
                default:
                    object->markers[i].x = 0x2C;
                    object->markers[i].y = 0x2C;
                    return;
                }
            }
            else
            {
                switch (kind)
                {
                case 2:
                    object->markers[i].x = 0x149;
                    object->markers[i].y = 0x144;
                case 4:
                case 5:
                    object->markers[i].x = 0x149;
                    object->markers[i].y = 0x124;
                    return;
                default:
                    object->markers[i].x = 0x149;
                    object->markers[i].y = 0x2C;
                    return;
                }
            }

            return;
        }
    }
}
#pragma pop

/**
 * @brief Add the texture state packet to the object's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2 and TEXA.
 * @param object Field camera overlay whose packet to extend.
 */
extern "C" void func_002FEC10(FieldClass15BBB0* object)
{
    FieldTextureStatePacket* state = reinterpret_cast<FieldTextureStatePacket*>(resident_packet_reserve(object->packet, 7));

    if (state == 0)
    {
        return;
    }

    state->tag.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 6;
    state->tag.registers = 0;
    state->tag.fields.register0 = GIF_REGISTER_AD;
    state->registers[0].data = 1;
    state->registers[0].address = GS_REGISTER_TEXFLUSH;
    state->registers[1].data = 4;
    state->registers[1].address = GS_REGISTER_TEXCLUT;
    state->registers[2].data = 0x61;
    state->registers[2].address = GS_REGISTER_TEX1_2;
    state->registers[3].data = 0x44;
    state->registers[3].address = GS_REGISTER_ALPHA_2;
    state->registers[4].data = 0x5000D;
    state->registers[4].address = GS_REGISTER_TEST_2;
    state->registers[5].data = 0x8000008080ULL;
    state->registers[5].address = GS_REGISTER_TEXA;
    resident_packet_align_cursor(object->packet, reinterpret_cast<u8*>(state + 1));
}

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

extern "C" u64 D_4ED330[];

/** Glyph of the disc change prompt: its texture rectangle in 4096ths, packed as u and v halves, and its size. */
struct FieldPromptGlyph
{
    u32 first;
    u32 second;
    u16 width;
    u16 height;
    u32 unk0c;
};

extern "C" const FieldPromptGlyph D_31A5C4[];

extern "C" const FieldPromptGlyph D_31A6A4[];

/**
 * @brief Build a grey RGBAQ colour with the same level in every component.
 * @param level Component level.
 * @return Packed colour.
 */
static inline u32 grey_colour(u32 level)
{
    return level << 24 | (level << 16 | (level | level << 8));
}

/**
 * @brief Build a marker's grey level from its timer.
 * @param timer Marker timer, full at 30.
 * @param strength Level scale.
 * @return Packed colour.
 */
static inline u32 prompt_colour(float timer, float strength)
{
    return grey_colour((u32)(128.0f * (timer / 30.0f) * strength));
}

/**
 * @brief Build a UV value that points at a texel's centre.
 * @param u Texel column.
 * @param v Texel row.
 * @return UV register value.
 */
static inline u64 texel_centre(s32 u, s32 v)
{
    return (s64)(s32)((u * 16 + 8) | ((v * 16 + 8) << 16));
}

/**
 * @brief Build an XYZ2 value for a point of the screen.
 * @param depth Depth value.
 * @param x Horizontal position in pixels.
 * @param y Vertical position in pixels.
 * @return XYZ2 register value.
 */
static inline u64 screen_point(s32 depth, s32 x, s32 y)
{
    return ((s64)depth << 32) | ((s64)(x << 4) | ((s64)(y << 4) << 16));
}

/**
 * @brief Find a texture's slot, freeing unstamped textures and then the whole cache when it doesn't fit.
 * @param image Image to upload.
 * @param name Image name.
 * @param id Image ID.
 * @param slot Texture slot.
 * @param flags Texture flags.
 * @return VRAM word address, or less than two when nothing fits.
 */
static inline u32 find_prompt_texture(LibImageInfo* image, u32 name, s32 id, s32 slot, u16 flags)
{
    u32 address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image), name, id, slot, flags, 1, 0);

    if (address < 2)
    {
        g_texture_cache->release_unstamped();
        address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image), name, id, slot, flags, 1, 0);

        if (address < 2)
        {
            g_texture_cache->reset();
            address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image), name, id, slot, flags, 1, 0);
        }
    }

    return address;
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/**
 * @brief Build the disc change screen's packet: upload the five background strips and draw them, upload the prompt
 *        image, then draw each marker's prompt with a shadow.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void FieldClass15BBB0::build_packet(const void* matrix, void* context)
{
    unk63 = 0;
    dma_pending = 0;

    if (!unk9fd_1)
    {
        return;
    }

    resident_packet_rewind(packet);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    packet_start = cursor;
    vif_flush = reinterpret_cast<u32*>(cursor);
    *cursor = 0;
    cursor++;
    *vif_flush = VIF_FLUSH;
    *cursor = 0;
    *reinterpret_cast<u32*>(cursor) = 0x06008000;
    vif_direct = reinterpret_cast<u32*>(cursor) + 1;
    cursor++;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 7));

    if (!cursor)
    {
        return;
    }

    cursor[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 6;
    reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_AD;
    cursor[2] = 0x61;
    cursor[3] = GS_REGISTER_TEX1_2;
    cursor[4] = 0x356;
    cursor[5] = GS_REGISTER_PRIM;
    *reinterpret_cast<u32*>(cursor + 6) = grey_colour((u32)(128.0f * (unk9bc / 20.0f)));
    cursor[7] = GS_REGISTER_RGBAQ;
    cursor[8] = 0x5000D;
    cursor[9] = GS_REGISTER_TEST_2;
    cursor[10] = 0x44;
    cursor[11] = GS_REGISTER_ALPHA_2;
    cursor[12] = 0x8000008080ULL;
    cursor[13] = GS_REGISTER_TEXA;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 14));
    // TODO: only the byte-offset address keeps this separate from the other uses of chain, as the game has it.
    chain_cursor = reinterpret_cast<DmaSourceTag*>(reinterpret_cast<u32>(reinterpret_cast<u8*>(this) + 0x130) | UNCACHED_SEGMENT);
    LibImageHeader* header = reinterpret_cast<LibImageHeader*>(((reinterpret_cast<u32>(unk980[0]) + 127) & ~127) + 0x10);
    LibImageInfo* image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);
    g_texture_cache->stamp = 1;
    u32 address = find_prompt_texture(image, 0x4A6F686E, 0x3F, 0x3F, 0);
    g_texture_cache->stamp = 0;

    if (address > 1)
    {
        texture = address;
    }
    else
    {
        return;
    }

    s32 column = 0;

    for (s32 i = 0; i < 5; i++, column += 0x80)
    {
        header = reinterpret_cast<LibImageHeader*>((((reinterpret_cast<u32>(unk980[i]) + 127) & ~127) + 0x10) | UNCACHED_SEGMENT);
        LibImageInfo* strip_image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);

        if ((((reinterpret_cast<u32>(chain_cursor) & 0x0FFFFFFF) - reinterpret_cast<u32>(chain)) >> 4) < 0x7E)
        {
            u64* upload = reinterpret_cast<u64*>(reinterpret_cast<u8*>(header) + strip_image->pixel_offset);
            reinterpret_cast<u32*>(upload)[0] = VIF_FLUSH;
            reinterpret_cast<u32*>(upload)[2] = 0x06008000;
            reinterpret_cast<u32*>(upload)[3] = VIF_DIRECTHL(((strip_image->data_size + 0x80) >> 4) - 1);
            upload[4] = (upload[4] & ~(0x3FFFULL << 32)) | ((u64)texture >> 6) << 32;
            *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 12) | EE_UNCACHED_ACCELERATED) = 0;
            *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 13) | EE_UNCACHED_ACCELERATED) = 0;
            (chain_cursor++)->control = DMA_TAG((u32)(((s32)strip_image->data_size >> 4) + 8), DMA_TAG_ID_REF, reinterpret_cast<u32>(upload) & 0x0FFFFFFF);
        }

        resident_packet_add_register(packet, GS_REGISTER_TEXFLUSH, 0);
        resident_packet_set_tex0_2(packet, g_texture_cache->entries[g_texture_cache->slot_entries[0x3F]].tex0);
        cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 3));

        if (!cursor)
        {
            return;
        }

        cursor[0] = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register1 = GIF_REGISTER_XYZ2;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register2 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register3 = GIF_REGISTER_XYZ2;
        cursor[2] = texel_centre(0, 0);
        cursor[3] = ((s64)(top << 4) << 16 | ((column + left) << 4)) | (s64)(D_001B6694 - 0x10) << 32;
        cursor[4] = texel_centre(0x80, 0x1C0);
        cursor[5] = ((s64)((top + 0x1C0) << 4) << 16 | ((column + 0x80 + left) << 4)) | (s64)(D_001B6694 - 0x10) << 32;
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 6));
        cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));

        if (!cursor)
        {
            return;
        }

        if (reinterpret_cast<u8*>(cursor) != reinterpret_cast<u8*>(vif_flush) + 0x10)
        {
            *cursor++ = GIF_TAG_EOP;
            *cursor++ = 0;
            resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
            u32 start = reinterpret_cast<u32>(packet_start) & 0x0FFFFFFF;
            s32 qwords = ((reinterpret_cast<u32>(cursor) & 0x0FFFFFFF) - start) >> 4;
            u64 source = (u64)start << 32;
            (chain_cursor++)->control = (s64)qwords | DMA_TAG_ID_REF | source;
            *vif_direct = VIF_DIRECTHL(qwords - 1);
            packet_start = cursor;
            vif_flush = reinterpret_cast<u32*>(cursor);
            *cursor = 0;
            *vif_flush = VIF_FLUSH;
            cursor++;
            *cursor = 0;
            *reinterpret_cast<u32*>(cursor) = 0x06008000;
            vif_direct = reinterpret_cast<u32*>(cursor) + 1;
            cursor++;
            resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
        }
    }

    LibImageHeader* file = reinterpret_cast<LibImageHeader*>(((reinterpret_cast<u32>(unk980[5]) + 127) & ~127) + 0x10);
    LibImageInfo* prompt = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(file) + file->image_offset);
    g_texture_cache->stamp = 1;
    address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(prompt), *reinterpret_cast<u32*>(file->name), file->id, 1, 0, 1, 0);

    if (address < 2)
    {
        g_texture_cache->release_unstamped();
        address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(prompt), *reinterpret_cast<u32*>(file->name), file->id, 1, 0, 1, 0);

        if (address < 2)
        {
            g_texture_cache->reset();
            address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(prompt), *reinterpret_cast<u32*>(file->name), file->id, 1, 0, 1, 0);
        }
    }

    g_texture_cache->stamp = 0;

    if (address > 1)
    {
        texture = address;
    }
    else
    {
        return;
    }

    header = reinterpret_cast<LibImageHeader*>((((reinterpret_cast<u32>(unk980[5]) + 127) & ~127) + 0x10) | UNCACHED_SEGMENT);

    if (header->unk02)
    {
        u32 clut = g_texture_cache->func_004A6EA0(header, 0, 0);

        if (clut)
        {
            u64* upload = reinterpret_cast<u64*>(reinterpret_cast<u8*>(header) + header->palette_offset);
            reinterpret_cast<u32*>(upload)[0] = VIF_FLUSH;
            reinterpret_cast<u32*>(upload)[2] = 0x06008000;
            reinterpret_cast<u32*>(upload)[3] = VIF_DIRECTHL(((u32)(header->palette_size + 0x80) >> 4) - 1);
            upload[4] = (upload[4] & ~(0x3FFFULL << 32)) | ((u64)clut >> 6) << 32;
            *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 12) | EE_UNCACHED_ACCELERATED) = 0;
            *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 13) | EE_UNCACHED_ACCELERATED) = 0;
            (chain_cursor++)->control = DMA_TAG((u32)((header->palette_size >> 4) + 8), DMA_TAG_ID_REF, reinterpret_cast<u32>(upload) & 0x0FFFFFFF);
        }
    }

    LibImageInfo* pixel_image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);

    if ((((reinterpret_cast<u32>(chain_cursor) & 0x0FFFFFFF) - reinterpret_cast<u32>(chain)) >> 4) < 0x7E)
    {
        u64* upload = reinterpret_cast<u64*>(reinterpret_cast<u8*>(header) + pixel_image->pixel_offset);
        reinterpret_cast<u32*>(upload)[0] = VIF_FLUSH;
        reinterpret_cast<u32*>(upload)[2] = 0x06008000;
        reinterpret_cast<u32*>(upload)[3] = VIF_DIRECTHL(((pixel_image->data_size + 0x80) >> 4) - 1);
        upload[4] = (upload[4] & ~(0x3FFFULL << 32)) | ((u64)texture >> 6) << 32;
        *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 12) | EE_UNCACHED_ACCELERATED) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 13) | EE_UNCACHED_ACCELERATED) = 0;
        (chain_cursor++)->control = DMA_TAG((u32)(((s32)pixel_image->data_size >> 4) + 8), DMA_TAG_ID_REF, reinterpret_cast<u32>(upload) & 0x0FFFFFFF);
    }

    resident_packet_add_register(packet, GS_REGISTER_TEXFLUSH, 0);
    u64 tex0 = g_texture_cache->entries[g_texture_cache->slot_entries[1]].tex0;
    u64 clut_tex0 = g_texture_cache->get_clut_tex0(0, 0, 1) | 0x621300000ULL;
    tex0 = tex0 | (4ULL << 32) | g_texture_cache->get_clut_tex0(0, 0, 2);
    resident_packet_set_tex0_2(packet, clut_tex0);
    resident_packet_set_tex0_2(packet, tex0);

    for (s32 i = 0; i < 4; i++)
    {
        if (markers[i].kind == -1)
        {
            continue;
        }

        s32 index = markers[i].kind * 2;
        s32 x = markers[i].x;
        s32 y = markers[i].y;
        u32 color = prompt_colour(markers[i].timer, 0.5f);
        const FieldPromptGlyph* glyphs;

        switch (g_field_context_ref->context->unkdc)
        {
        case 0:
            glyphs = D_31A5C4;
            break;
        case 1:
            glyphs = D_31A6A4;
            break;
        }

        float left_u = (float)(glyphs[index + 1].first & 0xFFFF) / 4096.0f;
        float top_v = (float)(glyphs[index + 1].first >> 16) / 4096.0f;
        float right_u = (float)(glyphs[index + 1].second & 0xFFFF) / 4096.0f;
        float bottom_v = (float)(glyphs[index + 1].second >> 16) / 4096.0f;
        resident_packet_set_alpha_2(packet, D_4ED330[1]);
        cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 4));

        if (!cursor)
        {
            return;
        }

        cursor[0] = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_PRIM;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register1 = GIF_REGISTER_RGBAQ;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register2 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register3 = GIF_REGISTER_XYZ2;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register4 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register5 = GIF_REGISTER_XYZ2;
        cursor[2] = 0x356;
        *reinterpret_cast<u32*>(cursor + 3) = color;
        cursor[4] = texel_centre((s32)(512.0f * left_u), (s32)(512.0f * top_v));
        cursor[5] = screen_point(D_001B6694, x + 4 + left, y + 4 + top);
        cursor[6] = texel_centre((s32)(512.0f * right_u), (s32)(512.0f * bottom_v));
        cursor[7] = screen_point(D_001B6694, left + (x + 4 + glyphs[index + 1].width), top + (y + 4 + glyphs[index + 1].height));
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 8));
        resident_packet_set_alpha_2(packet, D_4ED330[0]);
        color = prompt_colour(markers[i].timer, 1.0f);
        left_u = (float)(glyphs[index].first & 0xFFFF) / 4096.0f;
        top_v = (float)(glyphs[index].first >> 16) / 4096.0f;
        right_u = (float)(glyphs[index].second & 0xFFFF) / 4096.0f;
        bottom_v = (float)(glyphs[index].second >> 16) / 4096.0f;
        cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 4));

        if (!cursor)
        {
            return;
        }

        cursor[0] = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_PRIM;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register1 = GIF_REGISTER_RGBAQ;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register2 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register3 = GIF_REGISTER_XYZ2;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register4 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register5 = GIF_REGISTER_XYZ2;
        cursor[2] = 0x356;
        *reinterpret_cast<u32*>(cursor + 3) = color;
        cursor[4] = texel_centre((s32)(512.0f * left_u), (s32)(512.0f * top_v));
        cursor[5] = screen_point(D_001B6694, x + left, y + top);
        cursor[6] = texel_centre((s32)(512.0f * right_u), (s32)(512.0f * bottom_v));
        cursor[7] = screen_point(D_001B6694, left + (x + glyphs[index].width), top + (y + glyphs[index].height));
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 8));
    }

    func_002FEC10(this);
    cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    cursor[0] = GIF_TAG_EOP;
    cursor[1] = 0;
    cursor[2] = 0;
    reinterpret_cast<u32*>(cursor)[6] = VIF_FLUSH;
    reinterpret_cast<u32*>(cursor)[7] = 0x06000000;
    cursor += 4;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    u32 start = reinterpret_cast<u32>(packet_start) & 0x0FFFFFFF;
    s32 qwords = ((reinterpret_cast<u32>(cursor) & 0x0FFFFFFF) - start) >> 4;
    *vif_direct = VIF_DIRECTHL(qwords - 2);
    (chain_cursor++)->control = (s64)qwords | (u64)(reinterpret_cast<u32>(packet_start) & 0x0FFFFFFF) << 32;

    if (texture && ((reinterpret_cast<u32>(chain_cursor) & 0x0FFFFFFF) - reinterpret_cast<u32>(reinterpret_cast<u8*>(this) + 0x130)) >> 4)
    {
        unk63 = 1;
    }
}
#pragma pop

extern "C" s32 sceCdDiskReady(s32 mode);

extern "C" s32 sceCdGetDiskType(void);

extern "C" void func_0027B6D0(FieldClass1557B0* list);

extern "C" void func_00226110(FieldClass152410* owner, s32 flag);

/**
 * @brief Start every marker of a kind counting down.
 * @param object Window that owns the markers.
 * @param kind Marker kind.
 */
static inline void expire_markers(FieldClass15BBB0* object, s8 kind)
{
    for (s32 i = 0; i < 4; i++)
    {
        if (object->markers[i].kind == kind)
        {
            object->markers[i].expiring = 1;
        }
    }
}

/**
 * @brief Drop the animation player's current node and release its two cached nodes.
 * @param player Animation player.
 */
static inline void release_motions(FieldClass1502E0* player)
{
    player->unk7c = 0;

    for (s32 i = 0; i < 2; i++)
    {
        if (player->unk80[i])
        {
            player->unk80[i]->func_001DD7B0();
            player->unk80[i] = 0;
        }
    }
}

/**
 * @brief Run the disc change screen: free the field, decode the prompt images, wait for the other disc, then start the
 * scene load.
 */
void FieldClass15BBB0::update()
{
    ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

    for (s32 i = 0; i < 4; i++)
    {
        func_002FE8C0(&markers[i]);
    }

    if (unk9c8 > 6 && unk9c8 < 0x60 && unk9bc < 20.0f)
    {
        unk9bc += g_frame_ticks;
    }

    switch (unk9c8)
    {
    case 0:
        if (unk9c0 >= 0)
        {
            if (resident_archive_has_resource(g_resource_archive, record->unk23 + 1) == 1)
            {
                unk9c8 = 0x7F;
            }
            else
            {
                unk9c8 = 1;
            }
        }
        else
        {
            unk9c8 = 1;
        }

        break;
    case 1:
    {
        if (g_field_context_ref->context->unkdd.unk6)
        {
            break;
        }

        g_program_running = 0;
        FieldClass1530A0* change = new FieldClass1530A0(-1, 2);

        if (!change)
        {
            break;
        }

        if (unk9ca < 0)
        {
            unk9ca = record->unk23 == 0;
        }

        record->unk23 = unk9ca;
        g_field_context_ref->context->unk4c->func_001DD730();
        func_001DEF00(reinterpret_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04));
        func_001DEF70(reinterpret_cast<FieldClass150060*>(g_field_context_ref->context->unk04), 1);
        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->func_001DD730();
        change->unk18 = &receiver;
        g_update_list->append_node(change, -1);
        func_00226110(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14), 0);
        FieldClass1557B0* music = reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58);
        func_0027B6D0(music);
        music->func_001DD730();
        func_0027CB50(music, -1, 60, 0);
        func_00258860(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), 0, unk9c0 < 0);
        static_cast<FieldClass152430*>(g_field_context_ref->context->unk18)->func_00204370(0, 1);
        static_cast<FieldClass1505F0*>(g_field_context_ref->context->unk3c)->func_001DD730();
        func_001FEDF0(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38));
        reinterpret_cast<FieldClass15B0E0*>(g_field_context_ref->context->unk64)->func_002D1D70();
        static_cast<FieldClass156B50*>(g_field_context_ref->context->unk20)->unk34_4 = 1;
        unk9c8 = 2;
        g_field_context_ref->context->unkdd.unk2 = 1;

        if (unk9c0 >= 0 && unk9fd_0)
        {
            field_request_loader_removal(static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30), 1);
        }

        break;
    }
    case 2:
    {
        if (!receiver.requested)
        {
            break;
        }

        FieldClass150EB0* player = static_cast<FieldClass150EB0*>(g_field_context_ref->context->unk18);
        player->func_00204E40(0);
        player->func_00228DD0();

        if (player->unk3a0)
        {
            release_motions(player->unk3a0);
        }

        func_00201FF0(g_field_context_ref->context->unk2c, 0);
        unk9c4 = field_random_spread(3) + 0x8CF;
        unk9c8 = 3;
        break;
    }
    case 3:
    {
        func_00433AA0();
        u32 size = resident_get_resource_size(g_resource_archive, unk9c4);
        unk998 = reinterpret_cast<u32>(func_00433880(size, 0x40));

        if (!unk998)
        {
            break;
        }

        receiver.requested = 0;
        resident_queue_resource_request(g_resource_queue, unk9c4, reinterpret_cast<void*>(unk998), 0x80000000, 0x34BC0, &receiver, size, 0, 1);
        unk9c8 = 4;
        break;
    }
    case 4:
    {
        u32 size = resident_get_resource_size(g_resource_archive, unk9c4);

        if (!resident_find_resource_request(g_resource_queue, unk9c4, unk998, 0x80000000, size, 0) || receiver.requested)
        {
            unk9c8 = 5;
        }

        break;
    }
    case 5:
    {
        s8 index = unk9c9;

        if (index == 5)
        {
            index += g_field_context_ref->context->unkdc;
        }

        unk980[unk9c9] = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(unk998), index, 1);

        if (!unk980[unk9c9])
        {
            break;
        }

        resident_decode_resource_block(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(unk998),
                                       reinterpret_cast<void*>((reinterpret_cast<u32>(unk980[unk9c9]) + 127) & ~127), index);
        unk9c9++;

        if (unk9c9 < 6)
        {
            break;
        }

        delete[] reinterpret_cast<u8*>(unk998);
        unk998 = 0;
        unk9c8 = 6;
        break;
    }
    case 6:
    {
        packet = new (0) FieldClass1525F0(0x400);

        if (!packet)
        {
            break;
        }

        s32 i;
        FieldClass1516A0* field = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);

        for (i = 0; i < 8; i++)
        {
            if (field->effects.objects[i])
            {
                field->effects.objects[i]->func_001DD7B0();
                field->effects.objects[i] = 0;
            }
        }

        if (field->unk5c4)
        {
            field->unk5c4->func_001DD7B0();
            field->unk5c4 = 0;
        }

        if (unk9c0 >= 0)
        {
            reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->func_00217AD0(0, 0, 0);
        }

        func_002B0D80(g_field_context_ref->context, 1, 0x7F000000);
        LibCameraContext* display = g_display;
        left = 2048 - display->display_area.width / 2;
        top = 2048 - display->display_area.height / 2;
        right = display->display_area.width / 2 + 2048;
        bottom = display->display_area.height / 2 + 2048;
        unk9fd_1 = 1;
        unk9c8 = 7;
        resident_sound_play(g_sound, 8, 0, 0, 0x7F, 0x40, 0);
        break;
    }
    case 7:
        if (g_resource_archive->read_busy)
        {
            break;
        }

        func_002FEA60(this, record->unk23, false);
        unk9c8 = 8;
        break;
    case 8:
        if (!resident_archive_get_flag_cc(g_resource_archive))
        {
            break;
        }

        unk9c8 = 9;
        break;
    case 9:
        if (resident_archive_get_flag_cc(g_resource_archive))
        {
            break;
        }

        unk9b8 = 120.0f;
        unk9c8 = 10;
        break;
    case 10:
        unk9b8 -= g_frame_ticks;

        if (unk9b8 <= 0.0f)
        {
            expire_markers(this, record->unk23);
            expire_markers(this, 2);
            expire_markers(this, 4);
            expire_markers(this, 5);
            func_002FEA60(this, 3, false);
            unk9c8 = 11;
            unk9b8 = 40.0f;
        }

        break;
    case 11:
    {
        unk9b8 -= g_frame_ticks;

        if (!(unk9b8 <= 0.0f))
        {
            break;
        }

        sceCdDiskReady(0);
        s32 type = sceCdGetDiskType();

        if (type == 1)
        {
            break;
        }

        if (type != 0x14)
        {
            unk9c8 = 7;
            resident_sound_play(g_sound, 3, 0, 0, 0x7F, 0x40, 0);
            expire_markers(this, 3);

            if (type == 0)
            {
                func_002FEA60(this, 4, true);
            }
            else
            {
                func_002FEA60(this, 2, true);
            }

            break;
        }

        if (!resident_archive_read_table(g_resource_archive))
        {
            break;
        }

        expire_markers(this, 3);
        unk9c8 = 12;
    }
    case 12:
    {
        ResidentCheckedRecord* current = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

        if (resident_archive_has_resource(g_resource_archive, current->unk23 + 1) == 1)
        {
            unk9c8 = 0x7D;
            resident_sound_play(g_sound, 4, 0, 0, 0x7F, 0x40, 0);
        }
        else
        {
            unk9c8 = 7;
            resident_sound_play(g_sound, 3, 0, 0, 0x7F, 0x40, 0);
            func_002FEA60(this, 2, true);
        }

        break;
    }
    case 0x7D:
        unk9bc -= g_frame_ticks;

        if (!(unk9bc <= 0.0f))
        {
            break;
        }

        unk9c8 = 0x7F;
    case 0x7F:
        if (g_field_context_ref->context->unkdd.unk6)
        {
            break;
        }

        if (unk9fd_1)
        {
            func_002B0D80(g_field_context_ref->context, 0, 0x7F000000);
        }

        g_field_context_ref->context->unkdd.unk5 = 0;
        reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->refresh_field_character_state();

        if (unk9c0 >= 0)
        {
            FieldClass150C10* callback = new FieldClass150C10;

            if (!callback)
            {
                break;
            }

            func_001FC400(callback, unk9c0, reinterpret_cast<const FieldVec4B*>(&unk9d0), unk9e0, unk9e4, unk9e8, name, unk9fd_0);
            field_set_update_callback(g_field_context_ref->context, callback);
        }

        unk9fd_1 = 0;
        unk9b8 = 15.0f;
        unk9c8 = 0x7E;
    case 0x7E:
        if (!g_field_context_ref->context->unkde_1)
        {
            break;
        }

        g_program_running = 1;
        g_field_context_ref->context->unkdd.unk2 = 0;
        destroy();
        break;
    }
}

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

    delete[] reinterpret_cast<u8*>(unk998);
    unk998 = 0;
    delete packet;
    packet = 0;
    g_field_context_ref->context->unkdd.unk5 = 0;
}
#pragma pop

/** @brief Set up the camera overlay with free marker slots, no buffers, and an origin translation. */
FieldClass15BBB0::FieldClass15BBB0()
{
    unk9c8 = 0;

    for (s32 i = 0; i < 6; i++)
    {
        unk980[i] = 0;
    }

    unk998 = 0;
    unk9c9 = 0;
    unk9fd_1 = 0;
    packet = 0;
    texture = 0;
    unk9fd_2 = 0;
    unk9c0 = -1;
    memset_guess(name, 0, sizeof(name));
    unk9bc = 0;
    unk9ca = -1;
    unk65 = 0;
    set_draw_flags(LIB_DRAW_FLAG_0400);
    LibVector4 origin;
    origin.w = 1.0f;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    set_translation_vector(&origin);
    set_type_id(0x402C);
    g_field_context_ref->context->unkdd.unk5 = 1;
}

/**
 * @brief Flag the stop request.
 * @param argument Unused.
 */
void FieldClass15BC40::func_001DDB30(void* argument)
{
    requested = 1;
}

