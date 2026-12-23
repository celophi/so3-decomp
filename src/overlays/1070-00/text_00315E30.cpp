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

enum
{
    WORKSHOP_FACTOR_SLOTS = 8,
    WORKSHOP_REFINEMENT_CHANGES = 20,
    WORKSHOP_SKILL_COUNT = 9
};

/**
 * @brief Test whether an inventor is still taking part in the line.
 * @param entry Line inventor.
 * @return One unless the inventor dropped out.
 */
static inline u8 target_entry_active(const FieldLineInventor* entry)
{
    return entry->state != WORKSHOP_INVENTOR_DROPPED;
}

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

void func_4EABF0(void);

void func_003189D0(void);

/** Partial callback interface with a method at offset 0x10. */
class FieldCallbackDispatch10
{
public:
    virtual void slot00();

    virtual void slot04();

    virtual void callback();
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00315E30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_003160A0);

s32 func_00316440(void* object)
{
    return 4;
}

/**
 * @brief Update a scalar after a delay and report when its update timer expires.
 * @param value Scalar receiving the saved increment on each active call.
 * @return True when the active-update timer has expired.
 */
bool FieldTimedValueState::update(float* value)
{
    if (updating)
    {
        update_remaining -= g_frame_ticks;

        if (update_remaining <= 0.0f)
        {
            return true;
        }

        *value += value_step;
    }

    if (!(delay_remaining <= 0.0f))
    {
        delay_remaining -= g_frame_ticks;

        if (delay_remaining <= 0.0f)
        {
            updating = 1;

            if (update_remaining != 0.0f)
            {
                value_step = *value / update_remaining;
            }
            else
            {
                update_remaining = 0.0f;
            }
        }
    }

    return false;
}

/**
 * @brief Detach and release every occupied object slot.
 */
void FieldObjectSlotOwner::clear_object_slots()
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (objects[i] != 0)
        {
            field_release_slot_object(objects[i]);
            pending_removal[i] = 0;
        }
    }
}

/**
 * @brief Register every occupied object slot with the Lib object list.
 */
void FieldObjectSlotOwner::register_object_slots()
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (objects[i] != 0)
        {
            LibUpdateList& list = lib_object_list_00507c40;
            list.append_node(objects[i], LibUpdateList::DEFAULT_NODE_KIND);
        }
    }
}

/**
 * @brief Detach every occupied object slot from its current list.
 *
 * Keep the stored pointers and removal flags for later registration.
 */
void FieldObjectSlotOwner::detach_object_slots()
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (objects[i] != 0)
        {
            lib_object_detach_owner(objects[i]);
        }
    }
}

void field_request_object_slot_removal(FieldMarkedObjectSlots* object, void* target)
{
    for (s32 index = 0; index < 32; index++)
    {
        if (object->unk18[index] == target)
        {
            object->unk98[index] = 1;
            return;
        }
    }
}

/**
 * @brief Store and register an object in the first vacant slot.
 *
 * A full owner leaves the object with the caller.
 * @param object Object to store and register.
 * @return True if a vacant slot was found; false when all slots are occupied.
 */
bool FieldObjectSlotOwner::add_object_slot(LibListObject* object)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (objects[i] == 0)
        {
            objects[i] = object;
            LibUpdateList& list = lib_object_list_00507c40;
            list.append_node(object, LibUpdateList::DEFAULT_NODE_KIND);
            pending_removal[i] = 0;
            return true;
        }
    }

    return false;
}

/** @brief Detach and release occupied slots marked for removal. */
void FieldObjectSlotOwner::update()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        if (pending_removal[i] != 0 && objects[i] != 0)
        {
            field_release_slot_object(objects[i]);
            pending_removal[i] = 0;
        }
    }
}

/** @brief Release every stored object and destroy the intrusive owner base. */
FieldObjectSlotOwner::~FieldObjectSlotOwner()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        field_release_slot_object(objects[i]);
    }
}

/** @brief Initialize the intrusive base and clear all slots and removal flags. */
FieldObjectSlotOwner::FieldObjectSlotOwner()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        objects[i] = 0;
        pending_removal[i] = 0;
    }
}

void func_003169A0(FieldByteState60* object)
{
    object->draw_bucket = 2;
}

/**
 * @brief Send the packet to channel 1 (VIF1) in normal mode.
 * @param channel DMA channel; unused.
 */
void FieldPanelTransform::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = quadwords;
    *D1_MADR = resident_packet_get_address(packet);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

void func_00316A00(void)
{
    func_4EABF0();
}

#pragma push
#pragma optimization_level 4
/** @brief Queue the object's DMA submission. */
void FieldPanelTransform::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}
#pragma pop

/**
 * @brief Rebuild the panel's packet while the panel and its container are shown and the panel is pending.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void FieldPanelTransform::build_packet(const void* matrix, void* context)
{
    LibPanel* panel = this->panel;

    if (panel == 0)
    {
        return;
    }

    if (!(panel->enabled && panel->visible))
    {
        return;
    }

    u32* direct;
    LibContainer* container = panel->container;

    if (container == 0)
    {
        return;
    }

    if (!(container->visible && container->draws_enabled))
    {
        return;
    }

    panel->draws_itself = !draws_panel;

    if (draws_panel)
    {
        resident_packet_rewind(packet);
        u64* buffer = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
        buffer[0] = 0;
        u32* vif = reinterpret_cast<u32*>(buffer + 1);
        vif[0] = 0x06008000;
        direct = vif + 1;
        LibPanelDrawArgs args;
        args.position = &container->translation;
        args.rect = panel->transition_state == 0 ? &panel->rect : &panel->transition_rect;
        args.depth = container->depth + panel->depth_offset;
        args.colors = panel->colors;
        args.alpha = container->alpha * panel->draw_alpha / 128.0f;
        args.fill_level = panel->fill_level;
        args.depth_masked = panel->depth_masked;
        args.dim_fill = panel->dim_fill;
        u8* end = lib_panel_write_packet(panel, reinterpret_cast<u8*>(buffer) + 0x10, &args);
        resident_packet_align_cursor(packet, end);
        quadwords = resident_packet_end_unmask_path3(packet);
        *direct = VIF_DIRECTHL(quadwords - 2);
        packet_built = 1;
    }
}

/**
 * @brief Invoke the receiver's callback while its fourth mark byte is clear.
 * @param object Receiver containing the mark bytes and callback vtable.
 */
void func_00316BF0(FieldMarkedObjectSlots* object)
{
    if (*(u32*)((u8*)object + 0x9C) == 0)
    {
        ((FieldCallbackDispatch10*)object)->callback();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316C30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316CF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", __ct__19FieldPanelTransformFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316E50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316E60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316E70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_003171A0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00317570);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", shop_get_buy_price__FP15ShopTransactionUi);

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

void func_00317FB0(void)
{
    func_003189D0();
}

/**
 * @brief Create the target's finished items, then release the targets.
 */
void FieldNewItemTarget::finish_items()
{
    if (made_count > 0)
    {
        u8 creator = inventor_ids[lead_entry];

        for (s32 index = 0; index < made_count; index++)
        {
            g_game_state->create_item(item_type, 0, creator, 0, true);
        }
    }

    clear_and_update();
}

/**
 * @brief Advance the category-one development target by one step.
 * @return One when the step produced an item, otherwise zero.
 */
s32 FieldNewItemTarget::advance_step()
{
    set_inventors_working();
    s32 result = 0;

    if (pay_cost())
    {
        s32 roll = resident_random_below(100);
        s32 chance = talent - difficulty;

        if (roll < chance)
        {
            made_count++;
            result = 1;
        }

        reduce_remaining_amounts();
    }

    finish_targets(result != 0);
    step_count++;
    status[1] = result;
    return result;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00318100);

u8 func_003186B0(const FieldLineTargets* object, u8 key)
{
    const u8 count = object->inventor_count;
    u8 result = 0;
    const FieldLineInventor* entry = object->entries;

    for (s32 i = 0; i < count; i++, entry++)
    {
        if (key == entry->column)
        {
            result = entry->state;
            break;
        }
    }

    return result;
}

/**
 * @brief Clear the state of every inventor still taking part in the line.
 * @param object Line targets.
 */
void reset_inventor_states(FieldLineTargets* object)
{
    FieldLineInventor* entry = object->entries;

    for (s32 index = 0; index < object->inventor_count; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            entry->state = WORKSHOP_INVENTOR_IDLE;
        }
    }
}

/**
 * @brief Add to an inventor's invention points, keeping them at most 99999999.
 * @param amount Points to add.
 * @param target Inventor to credit.
 */
static inline void add_invention_points(u32 amount, LibInventorRecord* target)
{
    amount += target->points;
    target->points = amount < 100000000 ? amount : 99999999;
}


/**
 * @brief Give every inventor still taking part the step's result, crediting each one's difficulty share on success.
 * @param succeeded Whether the step succeeded.
 */
void FieldLineTargets::finish_targets(bool succeeded)
{
    FieldLineInventor* entry = entries;

    for (s32 index = 0; index < inventor_count; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            s32 state;

            if (succeeded)
            {
                add_invention_points(entry->difficulty_share, entry->inventor);

                state = WORKSHOP_INVENTOR_SUCCEEDED;
            }
            else
            {
                state = WORKSHOP_INVENTOR_FAILED;
            }

            entry->state = state;
        }
    }
}

/**
 * @brief When a roll below 200 beats the inventors' average unk6c, take one to a fifth of that average off the
 * talent.
 */
void FieldLineTargets::reduce_remaining_amounts()
{
    s32 roll = resident_random_below(200);
    s32 share = unk6c / inventor_count;

    if (share < roll)
    {
        s32 remaining = talent - (resident_random_below(share / 5) + 1);

        talent = remaining > 0 ? remaining : 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00318890);

/**
 * @brief Clear every inventor's work state, then run the game state update.
 */
void FieldLineTargets::clear_and_update()
{
    FieldLineInventor* entry = entries;

    for (s32 index = 0; index < inventor_count; index++)
    {
        entry->inventor->work_state = LIB_INVENTOR_STANDBY;
        entry++;
    }

    lib_rank_inventors(g_game_state);
}

void func_00318A30(FieldLineTargets* object)
{
    FieldLineInventor* entry = object->entries;

    for (s32 index = 0; index < object->inventor_count; index++)
    {
        entry->inventor->work_state = 2;
        entry++;
    }
}

/**
 * @brief Store the receiver's value at 0x70 and derive its Fol cost from it with a random markup.
 * @param value Value to store.
 */
void FieldLineTargets::set_value_and_cost(u32 value)
{
    this->value = value;
    u32 base;
    s32 total;
    total = cost_percent;
    base = this->value;
    s32 percent = total + (resident_random_below(11) + 95);
    s32 cost = 0.5f + base * (float)percent / 100.0f;
    this->cost = cost > 0 ? cost : 1;
}

extern const u16 g_creation_skill_items[];

/**
 * @brief Total the talents and other values of the inventors still taking part; owning the skill's item adds 20 talent.
 */
void FieldLineTargets::total_amounts()
{
    s32 first = 0;
    s32 second = 0;
    s32 third = 0;
    s32 fourth = 0;
    FieldLineInventor* entry = entries;

    for (s32 i = 0; i < inventor_count; i++, entry++)
    {
        if (target_entry_active(entry))
        {
            first += entry->talent;
            second += entry->unk0c;
            third += entry->cost_percent;
            fourth += entry->unk14;
        }
    }

    u8 kind = skill;

    if (kind > 0 && kind < 8)
    {
        s32 index = g_creation_skill_items[kind] - 1;
        ItemCreationCategoryRecord* item = &g_game_state->item_types[index];

        if (item->inventory_count > 0)
        {
            first += 20;
        }
    }

    talent = first;
    base_talent = first;
    unk6c = second;
    cost_percent = third;
    unk7c = fourth;
}

/**
 * @brief Find the profile of an inventor met in the world.
 * @param index Inventor ID minus one.
 * @return Profile at that index.
 */
static inline const LibInventorProfile* inventor_profile(s32 index)
{
    return &g_inventor_profiles[index];
}

/**
 * @brief Find a party character's inventor profile.
 * @param index Inventor ID minus LIB_FIRST_PARTY_INVENTOR.
 * @return Profile at that index.
 */
static inline const LibPartyInventorProfile* party_inventor_profile(s32 index)
{
    return &g_party_inventor_profiles[index];
}

/**
 * @brief Test whether an inventor is a party character.
 * @param inventor_id Inventor ID.
 * @return One for party characters' inventor IDs, otherwise zero.
 */
static inline u8 is_party_inventor(u8 inventor_id)
{
    return inventor_id >= LIB_FIRST_PARTY_INVENTOR;
}

/**
 * @brief Read an inventor's last signed profile byte.
 * @param inventor_id Inventor ID.
 * @return The byte.
 */
static inline s32 inventor_unk05(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_inventor_profile(inventor_id - LIB_FIRST_PARTY_INVENTOR)->unk0c;
    }

    return inventor_profile(inventor_id - 1)->unk05;
}

/**
 * @brief Read the percentage an inventor adds to a development's Fol cost.
 * @param inventor_id Inventor ID.
 * @return Signed percentage.
 */
static inline s32 inventor_cost_percent(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_inventor_profile(inventor_id - LIB_FIRST_PARTY_INVENTOR)->cost_percent;
    }

    return inventor_profile(inventor_id - 1)->cost_percent;
}

/**
 * @brief Read an inventor's profile byte that FieldLineTargets::reduce_remaining_amounts averages.
 * @param inventor_id Inventor ID.
 * @return The byte.
 */
static inline u8 inventor_unk01(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_inventor_profile(inventor_id - LIB_FIRST_PARTY_INVENTOR)->unk09;
    }

    return inventor_profile(inventor_id - 1)->unk01;
}

/**
 * @brief Find an inventor by their one-based ID.
 * @param state Game state.
 * @param inventor_id One-based inventor ID.
 * @return Inventor record.
 */
static inline LibInventorRecord* inventor_record(LibGameState* state, u8 inventor_id)
{
    return &state->inventors[inventor_id - 1];
}

/**
 * @brief Test an optional one-based creation skill: one through nine.
 * @param skill Creation skill.
 * @return One when the skill is valid.
 */
static inline u8 valid_skill(u8 skill)
{
    return skill >= 1 && skill <= WORKSHOP_SKILL_COUNT;
}

/**
 * @brief Test an optional inventor ID: zero or one through thirty-eight.
 * @param inventor_id Inventor ID, or zero.
 * @return One when the ID is valid.
 */
static inline u8 valid_inventor_id(u8 inventor_id)
{
    return inventor_id >= 1 && inventor_id < LIB_INVENTOR_COUNT + 1;
}

/**
 * @brief Reset the targets and set them up for a workshop line and up to three inventors.
 * @param kind Development kind.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill from one through nine, or zero.
 * @return One on success, or zero for an invalid argument.
 */
u8 ItemCreationTargetPrefix::setup_workshop(u8 kind, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill)
{
    for (s32 index = 0; index < LIB_LINE_INVENTOR_COUNT; index++)
    {
        FieldLineInventor* entry = &entries[index];
        entry->inventor = 0;
        entry->recipes = 0;
        entry->talent = entry->unk0c = entry->cost_percent = entry->unk14 = entry->difficulty_share = 0;
        entry->column = entry->recipe_count = entry->pick_count = entry->state = 0;
    }

    step_count = base_talent = talent = value = cost = unk6c = 0;
    cost_percent = unk7c = 0;

    for (s32 index = 0; index < LIB_LINE_INVENTOR_COUNT; index++)
    {
        inventor_ids[index] = 0;
    }

    this->kind = this->workshop = this->line = this->skill = inventor_count = status[0] = 0;
    status[1] = status[2] = 0;
    u8 valid = workshop > 0 && workshop <= LIB_WORKSHOP_COUNT;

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

    this->kind = kind;
    this->workshop = workshop;
    this->line = line;
    inventor_ids[0] = first;
    inventor_ids[1] = second;
    inventor_ids[2] = third;
    this->skill = skill;
    FieldLineInventor* entry = entries;

    for (s32 index = 0; index < LIB_LINE_INVENTOR_COUNT; index++)
    {
        s32 id = inventor_ids[index];

        if (id != 0)
        {
            LibInventorRecord* inventor = inventor_record(g_game_state, id);
            entry->column = index;
            entry->inventor = inventor;
            u8 talent = 0;
            u8 valid_skill = this->skill > 0 && this->skill <= WORKSHOP_SKILL_COUNT;

            if (valid_skill)
            {
                u8 inventor_id = inventor->id;

                if (is_party_inventor(inventor_id))
                {
                    talent = party_inventor_profile(inventor_id - LIB_FIRST_PARTY_INVENTOR)->talents[this->skill - 1];
                }
                else
                {
                    const LibInventorProfile* record = inventor_profile(inventor_id - 1);

                    if (this->skill == record->skill)
                    {
                        talent = record->talent;
                    }
                }
            }

            entry->talent = talent;
            entry->unk0c = inventor_unk01(inventor->id);
            entry->cost_percent = inventor_cost_percent(inventor->id);
            entry->unk14 = inventor_unk05(inventor->id);

            if (skill > 0 && entry->talent == 0)
            {
                entry->state = WORKSHOP_INVENTOR_DROPPED;
            }
            else
            {
                status[0]++;
            }

            inventor_count++;
            entry++;
        }
    }

    return 1;
}


/**
 * @brief Test whether an item instance has a factor that can be refined (one with a nonzero LibFactorRecord::unk14).
 * @param identifier One-based allocation identifier.
 * @return One when such a factor exists, otherwise zero (also for an invalid or free instance).
 */
u8 can_refine_item(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        s32 factor = lib_allocation_factor(allocation, index);

        if (factor > 0 && factor != 700)
        {
            s32 record = factor - 1;

            if (g_factor_records[record].unk14 > 0)
            {
                count++;
            }
        }
    }

    return count > 0;
}

void func_00319150(void)
{
    func_003189D0();
}

/**
 * @brief Apply the refinement target's factor changes to its allocation, then release the targets.
 */
void FieldRefinementTarget::apply_factor_changes()
{
    if (changes_done > 0)
    {
        ItemCreationAllocationRecord* record = this->item;
        LibGameState* state = g_game_state;
        lib_uncount_allocation_factors(state, record);
        u16 code = record->definition_index() + 1;
        ItemCreationCategoryRecord* item = &state->item_types[code - 1];
        u8 count = item->modification_count + 1;

        if (99 < count)
        {
            count = 99;
        }

        item->modification_count = count;
        lib_allocation_initialize(record, code, count, factors, true, false);
        lib_count_allocation_factors(state, record);
        state->recount_item_type(code);
    }

    clear_and_update();
}

extern const u8 g_refinement_chances[WORKSHOP_REFINEMENT_CHANGES];

extern const s16 g_factor_refinements[][WORKSHOP_REFINEMENT_CHANGES];

/**
 * @brief Advance the refinement development target by one step.
 * @return Zero when nothing changed, one for a factor change, two once every planned change is done.
 */
s32 FieldRefinementTarget::advance_step()
{
    if (status[1] == 2)
    {
        return status[1];
    }

    set_inventors_working();
    s32 result = 0;

    if (pay_cost())
    {
        u16* factor = &factors[change_slots[changes_done]];
        const s16* changes = g_factor_refinements[*factor - 1];
        u8 candidates[WORKSHOP_REFINEMENT_CHANGES];
        s32 count = 0;

        for (s32 index = 0; index < WORKSHOP_REFINEMENT_CHANGES; index++)
        {
            if (changes[index] != 0)
            {
                candidates[count++] = index;
            }
        }

        u8 pick = candidates[resident_random_below(count)];
        s32 change = changes[pick];
        s32 threshold = g_refinement_chances[pick];
        s32 roll = resident_random_below(200);
        s32 chance = threshold + talent / 10;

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
                u16* slot = factors;

                for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++, slot++)
                {
                    if (*slot == 0)
                    {
                        *slot = -change;
                        break;
                    }
                }
            }

            if (++changes_done >= change_count)
            {
                result = 2;
            }
        }

        reduce_remaining_amounts();
    }

    finish_targets(result != 0);
    step_count++;
    status[1] = result;
    return result;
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
u8 setup_refinement_target(FieldRefinementTarget* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill, s16 identifier)
{
    object->item = 0;
    object->item_id = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        object->factors[index] = 0;
    }

    object->factor_count = 0;

    for (s32 index = 0; index < 3; index++)
    {
        object->change_slots[index] = 0;
    }

    object->change_count = object->changes_done = 0;

    if (!object->setup_workshop(WORKSHOP_KIND_REFINEMENT, workshop, line, first, second, third, skill))
    {
        return 0;
    }

    object->total_amounts();
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    object->item = allocation;
    object->item_id = identifier;
    s32 count = 0;
    u32 total = 0;
    u8 slots[8];

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        s32 factor = object->factors[index] = lib_allocation_factor(object->item, index);

        if (factor > 0 && factor != 700)
        {
            object->factor_count++;
            const LibFactorRecord* record = &g_factor_records[factor - 1];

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

    object->set_value_and_cost(total / object->factor_count);
    object->change_count = resident_random_below(count < 4 ? count : 3) + 1;

    for (s32 index = 0; index < object->change_count; index++)
    {
        s32 pick = resident_random_below(count);
        object->change_slots[index] = slots[pick];
        count--;

        for (; pick < count; pick++)
        {
            slots[pick] = slots[pick + 1];
        }
    }

    u16 code = object->item->definition_index() + 1;
    s32 difficulty = g_item_catalog[code - 1].creation_difficulty;
    s32 share = split_share(difficulty, object->status[0]);

    FieldLineInventor* entry = object->entries;

    for (s32 index = 0; index < object->inventor_count; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            entry->difficulty_share = index == 0 ? difficulty : share;
        }
    }

    return 1;
}

/**
 * @brief Test whether an item instance of category zero has an empty factor slot.
 * @param identifier One-based allocation identifier.
 * @return One when it has an empty factor slot, otherwise zero (also for an invalid or free instance).
 */
u8 has_empty_factor_slot(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, identifier);

    if (!allocation || !allocation_in_use(allocation) || transaction_item_category(&g_item_catalog[allocation->definition_index()]) != 0)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        if (lib_allocation_factor(allocation, index) == 0)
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
u8 is_factor_material(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, identifier);

    if (!allocation || !allocation_in_use(allocation) || !g_item_catalog[allocation->definition_index()].synthesis_material)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        s32 factor = lib_allocation_factor(allocation, index);

        if (factor > 0 && factor != 700)
        {
            count++;
        }
    }

    return count > 0;
}

void func_00319B60(void)
{
    func_003189D0();
}

/**
 * @brief Apply the upgrade target's factors to its allocation, consume its material, then release the targets.
 */
void FieldUpgradeTarget::apply_upgrade()
{
    if (factors_added > 0)
    {
        ItemCreationAllocationRecord* record = base;
        LibGameState* state = g_game_state;
        lib_uncount_allocation_factors(state, record);
        u16 code = record->definition_index() + 1;
        ItemCreationCategoryRecord* item = &state->item_types[code - 1];
        u8 count = item->modification_count + 1;

        if (99 < count)
        {
            count = 99;
        }

        item->modification_count = count;
        lib_allocation_initialize(record, code, count, factors, true, false);
        lib_count_allocation_factors(state, record);
        state->recount_item_type(code);
        lib_remove_allocation(g_game_state, material_id);
    }

    clear_and_update();
}

extern const u16 g_upgrade_factors[];

/**
 * @brief Advance the upgrade development target by one step.
 * @return One for a completed step, two once every step or factor slot is used.
 */
s32 FieldUpgradeTarget::advance_step()
{
    if (status[1] == 2)
    {
        return status[1];
    }

    set_inventors_working();
    s32 result = 0;

    if (pay_cost())
    {
        FieldUpgradeStep* step = &steps[steps_done++];
        s32 index = step->factor - 1;
        u16 factor = g_upgrade_factors[index];

        if (factor != 0)
        {
            factors[empty_slots[factors_added++]] = factor;
        }

        result = 1;

        if (steps_done >= upgrade_step_count || factors_added >= empty_count)
        {
            result = 2;
        }
    }

    finish_targets(result != 0);
    step_count++;
    status[1] = result;
    return result;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00319DE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A3C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A4C0);

void func_0031A5F0(FieldFloatPairState20* object, float first, float second)
{
    object->first = first;
    object->second = second;
    object->initialized = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A610);

void func_0031A6D0(FieldByteState45* object, void* unused, u8 value)
{
    object->unk45 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A6E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A770);

void func_0031A780(void* object, float first, float second, float third, float fourth, float fifth)
{
    u8* bytes = (u8*)object;
    bytes[0x5C] = 1;
    *(float*)(bytes + 0x64) = first;
    *(float*)(bytes + 0x68) = second;
    *(float*)(bytes + 0x6C) = third;
    *(float*)(bytes + 0x70) = fourth;
    *(float*)(bytes + 0x74) = fifth;
}

/**
 * @brief Attach the window's preview camera to the resident display manager.
 */
void FieldStatusModelWindow::attach_display()
{
    g_display_manager->append_node(display, -1);
    g_display_manager->current_display = display;
    display_attached = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A7F0);

/**
 * @brief Orbit the preview camera around the window's model and aim it at an offset point.
 * @param object Model window containing the camera and its look-at transform.
 * @param distance Distance from the model centre along the view direction.
 * @param pitch Vertical view angle, inverted before use.
 * @param yaw Horizontal view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point, inverted before use.
 */
void func_0031A8C0(FieldStatusModelWindow* object, float distance, float pitch, float yaw, float side, float height)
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
        position.x = offset_x + (object->model_position.x + forward_x * distance);
        position.y = offset_y + (object->model_position.y + forward_y * distance);
        position.z = offset_z + (object->model_position.z + forward_z * distance);
        object->look_at_target.set_translation(offset_x, offset_y, offset_z);
        object->look_at_target.transform_dirty = 1;
        object->look_at_target.matrix_ready = 0;
        object->look_at_target.unk51 = 0;
        ((LibCamera*)object->display)->set_translation_vector(&position);
    }
}

s32 func_0031AA60(const FieldSignedHalfAt14* object)
{
    return object->unk14 == 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031AA70);

/**
 * @brief Switch the window's model to one of its two animation sets.
 * @param index Animation set, zero or one.
 * @param blend Blend duration from the previous set, or zero to restart without blending.
 * @return Starting frame after the switch, or zero when nothing changed.
 */
float FieldStatusModelWindow::switch_animation_set(s32 index, float blend)
{
    if (index < 0 || index > 1)
    {
        return 0.0f;
    }

    if (!animations[index])
    {
        return 0.0f;
    }

    s32 previous = animation_set;
    animation_set = index;

    if (animations[animation_set])
    {
        animations[animation_set]->started = 0;
    }

    if (animations[animation_set + 2])
    {
        animations[animation_set + 2]->started = 0;
    }

    if (animations[animation_set])
    {
        animation_length = animations[animation_set]->length;
    }

    if (animations[animation_set + 2] && animation_length < animations[animation_set + 2]->length)
    {
        animation_length = animations[animation_set + 2]->length;
    }

    if (animation_set == previous)
    {
        return 0.0f;
    }

    if (blend == 0.0f)
    {
        animation_frame = 0.0f;
        return 0.0f;
    }

    if (animations[animation_set] && animations[previous])
    {
        animation_frame = lib_animation_prepare_transition(animations[animation_set], scene, animations[previous], blend);
    }

    if (animations[animation_set + 2] && animations[previous + 2])
    {
        lib_animation_prepare_transition(animations[animation_set + 2], linked_scene, animations[previous + 2], blend);
    }

    return animation_frame;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031ADE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", cancel_request__22FieldStatusModelWindowFv);

static const u32 MODEL_REQUEST_TAG = 0x1357F;

/**
 * @brief Allocate aligned buffers and request two model resources for an idle window.
 * @param first_key Resident resource key of the first resource.
 * @param second_key Resident resource key of the second resource.
 * @return One when both requests are accepted, or zero when busy, an allocation fails or a submission fails.
 */
s32 FieldStatusModelWindow::request_resources(s32 first_key, s32 second_key)
{
    FieldModelRequests* state = (FieldModelRequests*)this;

    if (status != MODEL_WINDOW_IDLE)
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

    if (!resident_queue_resource_request(g_resource_queue, first_key, (void*)state->first_buffer_address, MODEL_REQUEST_TAG, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        delete[] (u8*)state->second_buffer_address;
        state->second_buffer_address = 0;
        return 0;
    }

    if (!resident_queue_resource_request(g_resource_queue, second_key, (void*)state->second_buffer_address, MODEL_REQUEST_TAG, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->second_buffer_address;
        state->second_buffer_address = 0;
        resident_cancel_resource_requests(g_resource_queue, first_key, state->first_buffer_address, 0, -1, 0);
        status = MODEL_WINDOW_CANCELLING;
        return 0;
    }

    status = MODEL_WINDOW_LOADING;
    return 1;
}

/**
 * @brief Allocate an aligned byte buffer and request a model resource for an idle window.
 * @param key Resident resource key.
 * @return One when the request is accepted, or zero when busy, allocation fails or submission fails.
 */
s32 FieldStatusModelWindow::request_resource(s32 key)
{
    FieldModelRequests* state = (FieldModelRequests*)this;

    if (status != MODEL_WINDOW_IDLE)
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

    if (!resident_queue_resource_request(g_resource_queue, key, (void*)state->first_buffer_address, MODEL_REQUEST_TAG, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        return 0;
    }

    status = MODEL_WINDOW_LOADING;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031B280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031B6F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", update__22FieldStatusModelWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031BD50);

FieldStatusModelWindow::~FieldStatusModelWindow()
{
}

/** @brief Initialize window state, owned transform storage, and homogeneous vectors. */
FieldStatusModelWindow::FieldStatusModelWindow()
{
    status = MODEL_WINDOW_IDLE;
    first_buffer_address = 0;
    second_buffer_address = 0;
    scene_data = 0;
    linked_scene_data = 0;
    animation_data[0] = 0;
    animation_data[1] = 0;
    animation_data[2] = 0;
    animation_data[3] = 0;
    scene = 0;
    linked_scene = 0;
    animations[0] = 0;
    animations[1] = 0;
    animations[2] = 0;
    animations[3] = 0;
    previous_display = 0;
    second_animations = 0;
    root_transform = 0;
    animating = 0;
    display_attached = 0;
    orbiting = 0;
    display = 0;
    animation_length = 0;
    clear_vector(&model_position);
    model_position.w = 1.0f;
    clear_vector(&model_orientation);
    model_orientation.w = 1.0f;
}
