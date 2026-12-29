#include "include_asm.h"
#include "main/entry_table.h"
#include "main/item_category.h"
#include "main/sound.h"
#include "main/system.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/shop.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/item_debugger.h"
#include "overlays/1070-00/list_windows.h"
#include "overlays/lib/character.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/system_settings.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"

extern const char g_item_debugger_cpp_name[];
extern const u16 g_category_shop_masks[];

/** Place and text of a cell of FieldItemEditWindow; the item's name comes first. */
struct FieldItemEditPlace
{
    s16 x;
    s16 y;
    u16 text_key;
};

extern const FieldItemEditPlace D_336700[];

/** @brief Initialize the panel. */
inline LibAggregateFrame::LibAggregateFrame()
{
    kind = 2;
}

/** @brief Initialize the widget. */
inline LibPageWaitIcon::LibPageWaitIcon()
{
    kind = 8;
}

/** @brief Construct the multiline text. */
inline LibMessageWindowText::LibMessageWindowText()
{
}

/**
 * @brief Get an item type's record.
 * @param state Game state.
 * @param code One-based item code.
 * @return The record, or null for an invalid code.
 */
static inline ItemCreationCategoryRecord* item_type_record(LibGameState* state, u16 code)
{
    bool valid = code > 0 && code <= ITEM_TYPE_COUNT;

    if (valid)
    {
        return &state->item_types[code - 1];
    }

    return 0;
}

/**
 * @brief Test whether an item type has an inventor.
 * @param record Item type record.
 * @return True when the inventor ID is nonzero.
 */
static inline bool has_inventor(const ItemCreationCategoryRecord* record)
{
    return record->inventor_id ? true : false;
}

/**
 * @brief Read the player's Fol when the settings pass their checksum.
 * @param settings System settings.
 * @return Fol, or zero when the checksum fails.
 */
static inline s32 settings_fol(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->encoded_fol ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Add an item type to a shop's stock.
 * @param shop Shop.
 * @param item_code One-based item code.
 */
static inline void stock_item(LibDynamicShop* shop, u16 item_code)
{
    s32 index = item_code - 1;
    shop->item_flags[index / 8] |= 1 << (index & 7);
    shop->item_count++;
}

/**
 * @brief Set the time a message window takes for each character.
 * @param window Message window.
 * @param delay Delay in seconds; zero shows the whole text at once.
 */
static inline void set_char_delay(LibMessageWindow* window, float delay)
{
    window->text.base_char_delay = window->text.char_delay = delay;
}

/**
 * @brief Get the number of items in a category of a shop.
 * @param transaction Shop transaction.
 * @param category Shop category.
 * @return The number of items, or zero for an invalid category.
 */
static inline s32 category_item_count(const ShopTransaction* transaction, u8 category)
{
    if (category < SHOP_CATEGORY_COUNT)
    {
        return transaction->category_items[category].count;
    }

    return 0;
}

/**
 * @brief Get the list kind used when registration requests the default.
 * @return Always 4.
 */
s32 FieldItemDebugger::get_default_list_kind()
{
    return 4;
}

/** @brief Called when the main menu has closed; does nothing here. */
void FieldItemDebugger::on_main_menu_closed()
{
}

/** @brief Read the pad, run the current screen and play its sound. */
void FieldItemDebugger::update()
{
    if (mode != FIELD_ITEM_DEBUGGER_OFF)
    {
        const FieldRuntime* runtime = g_field_runtime;
        held = runtime->inputs[0].held;
        pressed = runtime->inputs[0].pressed;
        repeated = runtime->inputs[0].repeated;

        switch (mode)
        {
        case FIELD_ITEM_DEBUGGER_MENU:
            update_menu();
            break;

        case FIELD_ITEM_DEBUGGER_ITEMS:
            update_items();
            break;

        case FIELD_ITEM_DEBUGGER_SHOP:
            update_shop();
            break;
        }

        if (sound >= 0)
        {
            resident_sound_play(g_sound, sound, 0, 0, 127, 64, 0);
            sound = -1;
        }

        if (mode == FIELD_ITEM_DEBUGGER_OFF)
        {
            on_main_menu_closed();
        }
    }
    else
    {
        held = pressed = repeated = 0;
    }
}

// TODO: The windows' constructors are inlined in the screens but their members' constructors are called; only depth 1
// gives both. I don't know what the original did.
#pragma push
#pragma inline_depth(1)
/** @brief Run the shop screen: pick a shop, a category and the items to buy. */
void FieldItemDebugger::update_shop()
{
    switch (step)
    {
    case 0:
        message = new (533, g_item_debugger_cpp_name) LibMessageWindow;
        message->setup(456.0f, 0.0f, 176.0f, 480.0f, text_source, 0x5F6, 0xC0000, true);
        message->set_codes_and_z(13, 0, 0.0f, 0, 0);
        set_char_delay(message, 0.0f);
        lib_queue_display_object(g_field_runtime, message);
        shop_list = new (539, g_item_debugger_cpp_name) FieldSelectWindow2;
        shop_list->init_list(text_source, 0x5AE, 42, 10, 8.0f, 16.0f, 384.0f);
        shop_list->set_codes_and_z(19, 0, 0.0f, 0, 0);
        lib_queue_display_object(g_field_runtime, shop_list);
        open_list(shop_list, 0, 0);
        step++;
        break;

    case 1:
        if (in_list_state(shop_list, 0))
        {
            if (shop_list->chosen_entry > 0)
            {
                shop = shop_list->chosen_entry;
                sound = 1;
                step += 2;
            }
            else
            {
                sound = 2;
                close_list(shop_list);
                message->func_00461B60();
                step++;
            }
        }

        break;

    case 2:
        if (in_list_state(shop_list, 0))
        {
            shop_list->destroy();
            shop_list = 0;
            message->destroy();
            message = 0;
            mode = FIELD_ITEM_DEBUGGER_MENU;
            step = 0;
        }

        break;

    case 3:
        transaction = new (577, g_item_debugger_cpp_name) ShopTransaction;
        shop_init_transaction(transaction, shop, 0);
        trade_menu = new (580, g_item_debugger_cpp_name) FieldSelectWindow2;
        trade_menu->init_list(text_source, 0x5EC, 2, 0, 16.0f, 320.0f, 128.0f);
        trade_menu->set_codes_and_z(18, 0, 0.0f, 0, 0);
        lib_queue_display_object(g_field_runtime, trade_menu);
        open_list(trade_menu, 0, 0);
        step++;
        break;

    case 4:
        if (in_list_state(trade_menu, 0))
        {
            if (trade_menu->chosen_entry == 1)
            {
                trade_mode = trade_menu->chosen_entry;
                sound = 1;
                step += 2;
            }
            else
            {
                sound = 2;
                close_list(trade_menu);
                step++;
            }
        }

        break;

    case 5:
        if (in_list_state(trade_menu, 0))
        {
            trade_menu->destroy();
            trade_menu = 0;
            delete transaction;
            transaction = 0;
            select_again(shop_list);
            step = 1;
        }

        break;

    case 6:
        category_menu = new (618, g_item_debugger_cpp_name) FieldSelectWindow2;
        category_menu->init_list(text_source, 0x5EE, 8, 0, 176.0f, 224.0f, 232.0f);
        category_menu->set_codes_and_z(17, 0, 0.0f, 0, 0);
        lib_queue_display_object(g_field_runtime, category_menu);
        open_list(category_menu, 0, 0);
        step++;
        break;

    case 7:
        if (in_list_state(category_menu, 0))
        {
            if (category_menu->chosen_entry > 0)
            {
                category = category_menu->chosen_entry == 1 ? 7 : category_menu->chosen_entry - 2;

                if (category_item_count(transaction, category) == 0)
                {
                    sound = 3;
                    select_again(category_menu);
                }
                else
                {
                    sound = 1;
                    step += 2;
                }
            }
            else
            {
                sound = 2;
                close_list(category_menu);
                step++;
            }
        }

        break;

    case 8:
        if (in_list_state(category_menu, 0))
        {
            category_menu->destroy();
            category_menu = 0;
            select_again(trade_menu);
            step = 4;
        }

        break;

    case 9:
        buy_list = new (659, g_item_debugger_cpp_name) FieldBuyItemWindow;
        buy_list->init_list(15, text_source, transaction, category, 8.0f, 32.0f, 448.0f);
        buy_list->set_codes_and_z(16, 0, 0.0f, 0, 0);
        lib_queue_display_object(g_field_runtime, buy_list);
        open_list(buy_list, 0, 0);
        step++;
        break;

    case 10:
        if (!in_list_state(buy_list, 0))
        {
            if (buy_list->selected_entry > 0)
            {
                u32 code = shop_get_category_item(transaction, category, buy_list->selected_entry - 1);

                if (repeated & 0x80)
                {
                    if (shop_decrease_quantity(transaction, code))
                    {
                        buy_list->refresh_pending = 1;
                        sound = 0;
                    }
                }
                else if (repeated & 0x20)
                {
                    if (shop_increase_quantity(transaction, code))
                    {
                        buy_list->refresh_pending = 1;
                        sound = 0;
                    }
                }
            }
        }
        else if (buy_list->chosen_entry > 0)
        {
            u16 count = transaction->pending_unsellable_count + transaction->pending_sellable_count;

            if (count > 0)
            {
                shop_complete_purchase(transaction);
                buy_list->refresh_pending = 1;
                sound = 4;
            }

            select_again(buy_list);
        }
        else
        {
            sound = 2;
            close_list(buy_list);
            step++;
        }

        break;

    case 11:
        if (in_list_state(buy_list, 0))
        {
            buy_list->destroy();
            buy_list = 0;
            select_again(category_menu);
            step = 7;
        }

        break;
    }

    g_field_runtime->message_arguments[0] = g_game_state->unsellable_count;
    g_field_runtime->message_arguments[1] = g_game_state->sellable_count;
    LibSystemSettings* settings =
        reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));
    g_field_runtime->message_arguments[2] = settings_fol(settings);
    s32 stock = 0;
    s32 room = 0;
    s32 buy_price = 0;
    s32 catalog_price = 0;

    if (buy_list != 0 && buy_list->selected_entry > 0)
    {
        u32 code = shop_get_category_item(transaction, category, buy_list->selected_entry - 1);

        if (code != 0)
        {
            ItemCreationCategoryRecord* record = item_type_record(g_game_state, code);
            stock = record->shop_stock;
            room = g_item_catalog[record->catalog_index].unlimited_stock ? 0 : 100 - stock;
            buy_price = shop_get_buy_price(transaction, code);
            catalog_price = lib_item_catalog_price(record);
        }
    }

    g_field_runtime->message_arguments[3] = stock;
    g_field_runtime->message_arguments[4] = room;
    g_field_runtime->message_arguments[5] = buy_price;
    g_field_runtime->message_arguments[6] = catalog_price;
    s32 unsellable_count = 0;
    s32 sellable_count = 0;
    s32 total = 0;

    if (transaction != 0)
    {
        unsellable_count = transaction->pending_unsellable_count;
        sellable_count = transaction->pending_sellable_count;
        total = transaction->purchase_total;
    }

    g_field_runtime->message_arguments[7] = unsellable_count;
    g_field_runtime->message_arguments[8] = sellable_count;
    g_field_runtime->message_arguments[9] = total;

    if (message != 0)
    {
        message->reload_text(text_source, 0x5F6, 0xC0000);
    }
}

/** @brief Run the item screen: pick an item type, then create or edit items of it. */
void FieldItemDebugger::update_items()
{
    switch (step)
    {
    case 0:
        item_table = new (241, g_item_debugger_cpp_name) FieldItemTableWindow;
        item_table->init(this);
        item_table->set_codes_and_z(19, 0, 0.0f, 0, 0);
        lib_queue_display_object(g_field_runtime, item_table);
        item_table->open_list(table_row, table_cell, table_order);
        step++;
        break;

    case 1:
        if (item_table->chosen_entry > 0)
        {
            item_code = item_table->chosen_entry;

            switch (item_table->chosen_button)
            {
            case 1:
                sound = 1;
                edits_item = 0;
                step = 6;
                break;

            case 2:
                if (item_type_record(g_game_state, item_code)->inventory_count > 0)
                {
                    sound = 1;
                    step = 3;
                }
                else
                {
                    sound = 3;
                }

                break;

            case 3:
                if (invent_item(item_code))
                {
                    item_table->refresh_pending = 1;
                    sound = 4;
                }
                else
                {
                    sound = 3;
                }

                break;
            }

            if (step == 1)
            {
                item_table->select_again();
            }
        }
        else if (item_table->chosen_entry == 0)
        {
            sound = 2;
            item_table->close_list();
            step++;
        }

        break;

    case 2:
        if (item_table->in_state(FIELD_ITEM_WINDOW_IDLE))
        {
            table_row = item_table->top_row;
            table_cell = item_table->cursor_cell;
            table_order = item_table->order;
            item_table->destroy();
            item_table = 0;
            mode = FIELD_ITEM_DEBUGGER_MENU;
            step = 0;
        }

        break;

    case 3:
        item_list = new (306, g_item_debugger_cpp_name) FieldItemSelectWindow;
        item_list->init_list(item_code);
        item_list->set_codes_and_z(18, 0, 0.0f, 0, 0);
        lib_queue_display_object(g_field_runtime, item_list);
        open_list(item_list, 0, 0);
        step++;
        break;

    case 4:
        if (item_list->chosen_entry > 0)
        {
            item = item_list->items[item_list->selected_entry - 1];
            edits_item = 1;
            step = 6;
        }
        else if (item_list->chosen_entry == 0)
        {
            close_list(item_list);
            step++;
        }

        break;

    case 5:
        if (in_list_state(item_list, 0))
        {
            item_list->destroy();
            item_list = 0;
            item_table->select_again();
            step = 1;
        }

        break;

    case 6:
        if (!edits_item)
        {
            modification_number = 99;
            const ItemCreationCategoryDefinition* definition = &g_item_catalog[item_code - 1];
            factors[0] = definition->initial_factor;
            factors[1] = definition->factor1;
            factors[2] = definition->factor2;
            factors[3] = definition->factor3;
            factors[4] = definition->factor4;
            factors[5] = definition->factor5;
            factors[6] = definition->factor6;
            factors[7] = definition->final_factor;
        }
        else
        {
            modification_number = item->modification_number;

            for (s32 i = 0; i < FIELD_ITEM_FACTOR_COUNT; i++)
            {
                factors[i] = lib_allocation_factor(item, i);
            }
        }

        create_count = 1;
        previous_slot = -1;
        editor = new (363, g_item_debugger_cpp_name) FieldItemEditWindow;
        editor->init(this, edits_item);
        editor->set_codes_and_z(17, 0, 0.0f, 0, 0);
        lib_queue_display_object(g_field_runtime, editor);
        editor->open_window();
        step++;
        break;

    case 7:
        if (!editor->in_state(FIELD_ITEM_WINDOW_IDLE))
        {
            s32 selected = editor->selected_entry;

            if (selected == FIELD_ITEM_EDIT_MODIFICATION + 1)
            {
                s32 value = modification_number;

                if (repeated & 0x80)
                {
                    if (modification_number > 0)
                    {
                        value = modification_number - 1;
                    }
                }
                else if (repeated & 0x20)
                {
                    if (modification_number < 99)
                    {
                        value = modification_number + 1;
                    }
                }

                if (value != modification_number)
                {
                    modification_number = value;
                    editor->refresh_pending = 1;
                    sound = 0;
                }
            }
            else if (selected >= FIELD_ITEM_EDIT_FIRST_FACTOR + 1 && selected <= FIELD_ITEM_EDIT_LAST_FACTOR + 1)
            {
                u16* factor = &factors[selected - (FIELD_ITEM_EDIT_FIRST_FACTOR + 1)];
                s32 value = *factor;

                if (repeated & 0x80)
                {
                    value = *factor - 1;

                    if (value < 0)
                    {
                        value = 703;
                    }
                }
                else if (repeated & 0x20)
                {
                    value = *factor + 1;

                    if (value > 703)
                    {
                        value = 0;
                    }
                }

                if (value != *factor)
                {
                    previous_slot = -1;
                    *factor = value;
                    editor->refresh_pending = 1;
                    sound = 0;
                }
            }
            else if (selected == FIELD_ITEM_EDIT_COUNT + 1 && !edits_item)
            {
                s32 value = create_count;

                if (repeated & 0x80)
                {
                    if (create_count > 1)
                    {
                        value = create_count - 1;
                    }
                }
                else if (repeated & 0x20)
                {
                    if (create_count < 20)
                    {
                        value = create_count + 1;
                    }
                }

                if (value != create_count)
                {
                    create_count = value;
                    editor->refresh_pending = 1;
                    sound = 0;
                }
            }
        }
        else
        {
            s32 chosen = editor->chosen_entry;

            if (chosen > 0)
            {
                if (chosen >= FIELD_ITEM_EDIT_FIRST_FACTOR + 1 && chosen <= FIELD_ITEM_EDIT_LAST_FACTOR + 1)
                {
                    factor_slot = chosen - (FIELD_ITEM_EDIT_FIRST_FACTOR + 1);
                    sound = 1;
                    step = 9;
                }
                else if (!edits_item)
                {
                    if (chosen == FIELD_ITEM_EDIT_ACCEPT + 1)
                    {
                        for (s32 i = 0; i < create_count; i++)
                        {
                            g_game_state->create_item(item_code, modification_number, 29, factors, 1);
                        }

                        item_table->refresh_pending = 1;
                        sound = 4;
                        editor->close_window();
                        step++;
                    }
                }
                else
                {
                    lib_uncount_allocation_factors(g_game_state, item);
                    lib_allocation_initialize(item, item_code, modification_number, factors, 1, 0);
                    lib_count_allocation_factors(g_game_state, item);
                    g_game_state->recount_item_type(item_code);
                    item_list->refresh_pending = 1;
                    item_table->refresh_pending = 1;
                    sound = 4;
                    editor->close_window();
                    step++;
                }
            }
            else if (chosen == 0)
            {
                sound = 2;
                editor->close_window();
                step++;
            }
        }

        break;

    case 8:
        if (editor->in_state(FIELD_ITEM_WINDOW_IDLE))
        {
            editor->destroy();
            editor = 0;

            if (!edits_item)
            {
                item_table->select_again();
                step = 1;
            }
            else
            {
                select_again(item_list);
                step = 4;
            }
        }

        break;

    case 9:
        factor_list = new (483, g_item_debugger_cpp_name) FieldFactorSelectWindow;
        factor_list->init_list(text_source);
        factor_list->set_codes_and_z(16, 0, 0.0f, 0, 0);
        lib_queue_display_object(g_field_runtime, factor_list);

        if (factor_slot != previous_slot)
        {
            factor_list->select_factor(factors[factor_slot]);
        }
        else
        {
            open_list(factor_list, factor_row, factor_cell);
        }

        step++;
        break;

    case 10:
        if (in_list_state(factor_list, 0))
        {
            if (factor_list->chosen_entry > 0)
            {
                factors[factor_slot] = factor_list->chosen_entry - 1;
                editor->refresh_pending = 1;
                sound = 1;
            }
            else
            {
                sound = 2;
            }

            close_list(factor_list);
            step++;
        }

        break;

    case 11:
        if (in_list_state(factor_list, 0))
        {
            factor_row = factor_list->top_row;
            factor_cell = factor_list->cursor_cell;
            factor_list->destroy();
            factor_list = 0;
            previous_slot = factor_slot;
            editor->select_again();
            step = 7;
        }

        break;
    }
}

/** @brief Run the main menu: open a screen, clear the new marks, create every item or invent every item. */
void FieldItemDebugger::update_menu()
{
    s32 chosen;

    switch (step)
    {
    case 0:
        if (main_menu == 0)
        {
            main_menu = new (131, g_item_debugger_cpp_name) FieldSelectWindow2;
            main_menu->init_list(text_source, 0x5D8, 5, 0, 120.0f, 128.0f, 400.0f);
            main_menu->set_codes_and_z(20, 0, 0.0f, 0, 0);
            lib_queue_display_object(g_field_runtime, main_menu);
            open_list(main_menu, 0, menu_cell);
        }
        else
        {
            select_again(main_menu);
        }

        step++;
        break;

    case 1:
        if (!in_list_state(main_menu, 0))
        {
            if (pressed & 1)
            {
                close_list(main_menu);
                step++;
                sound = 2;
            }
        }
        else if ((chosen = main_menu->chosen_entry) > 0)
        {
            switch (chosen)
            {
            case 1:
                mode = FIELD_ITEM_DEBUGGER_ITEMS;
                step = 0;
                sound = 1;
                break;

            case 2:
                mode = FIELD_ITEM_DEBUGGER_SHOP;
                step = 0;
                sound = 1;
                break;

            case 3:
            {
                LibGameState* state = g_game_state;
                ItemCreationAllocationRecord* allocation = reinterpret_cast<ItemCreationAllocationRecord*>(state->allocations);

                for (s32 i = 0; i < LIB_ALLOCATION_COUNT; i++, allocation++)
                {
                    allocation->new_item = 0;
                }

                ItemCreationCategoryRecord* record = state->item_types;

                for (s32 i = 0; i < ITEM_TYPE_COUNT; i++, record++)
                {
                    record->flags &= ~1;
                }

                sound = 9;
                select_again(main_menu);
                break;
            }

            case 4:
            {
                s32 created = 0;
                ItemCreationCategoryRecord* record = g_game_state->item_types;

                for (s32 i = 0; i < ITEM_TYPE_COUNT; i++, record++)
                {
                    if (!g_item_catalog[record->catalog_index].unlimited_stock && !has_inventor(record))
                    {
                        if (g_game_state->create_item(record->catalog_index + 1, 0, 29, 0, 1))
                        {
                            created++;
                        }
                    }
                }

                if (created > 0)
                {
                    sound = 4;
                }

                select_again(main_menu);
                break;
            }

            case 5:
            {
                s32 invented = 0;
                ItemCreationCategoryRecord* record = g_game_state->item_types;

                for (s32 i = 0; i < ITEM_TYPE_COUNT; i++, record++)
                {
                    const ItemCreationCategoryDefinition* definition = &g_item_catalog[record->catalog_index];

                    if (!definition->unused && !definition->unlimited_stock && !has_inventor(record))
                    {
                        if (record->first_creator_id == 0)
                        {
                            record->first_creator_id = 1;
                        }

                        if (g_game_state->record_invention(record->catalog_index + 1, 1, 1))
                        {
                            u8 category = transaction_item_category(&g_item_catalog[record->catalog_index]);
                            u32 mask = g_category_shop_masks[category];
                            LibDynamicShop* shops = g_game_state->dynamic_shops;

                            for (s32 j = 0; j < LIB_DYNAMIC_SHOP_COUNT; j++)
                            {
                                if (mask & 1)
                                {
                                    stock_item(shops, record->catalog_index + 1);
                                }

                                shops++;
                                mask >>= 1;
                            }

                            record->flags |= 0x10;
                            g_game_state->delivered_items++;
                            invented++;
                        }
                    }
                }

                if (invented > 0)
                {
                    sound = 4;
                }

                select_again(main_menu);
                break;
            }
            }
        }
        else
        {
            close_list(main_menu);
            step++;
            sound = 2;
        }

        break;

    case 2:
        if (in_list_state(main_menu, 0))
        {
            menu_cell = main_menu->cursor_cell;
            main_menu->destroy();
            main_menu = 0;
            mode = FIELD_ITEM_DEBUGGER_OFF;
            step = 0;
        }

        break;
    }
}

// TODO: The containers' constructors are defined after their callers because the game calls these copies; defined earlier,
// the aggregate's copy doesn't inline its members.
/** @brief Initialize the container and the widget aggregate. */
inline LibAggregateContainer::LibAggregateContainer()
{
}

/** @brief Initialize the aggregate container. */
inline LibRowContainer::LibRowContainer()
{
}
#pragma pop

/**
 * @brief Invent an item type and put it in the shops of its category.
 * @param item_code One-based item code.
 * @return True when the item type was invented.
 */
bool FieldItemDebugger::invent_item(u16 item_code)
{
    bool invented = false;
    ItemCreationCategoryRecord* record = item_type_record(g_game_state, item_code);

    if (record->first_creator_id == 0)
    {
        record->first_creator_id = 1;
    }

    if (!g_item_catalog[record->catalog_index].unused && g_game_state->record_invention(item_code, 1, 1))
    {
        u8 category = transaction_item_category(&g_item_catalog[record->catalog_index]);
        u32 mask = g_category_shop_masks[category];
        LibDynamicShop* shops = g_game_state->dynamic_shops;

        for (s32 i = 0; i < LIB_DYNAMIC_SHOP_COUNT; i++)
        {
            if (mask & 1)
            {
                stock_item(shops, this->item_code);
            }

            shops++;
            mask >>= 1;
        }

        record->flags |= 0x10;
        g_game_state->delivered_items++;
        invented = true;
    }

    return invented;
}

/**
 * @brief Give the menu its text bank and make the bank the one that messages name items from.
 * @param debugger Item debugger.
 * @param text_source Text bank.
 * @return Always 1.
 */
s32 item_debugger_set_text_source(FieldItemDebugger* debugger, s32 text_source)
{
    debugger->text_source = text_source;
    FieldRuntime* runtime = g_field_runtime;
    runtime->text_banks[0].resource_slot = debugger->text_source;
    runtime->text_banks[0].base_key = 1;
    debugger->sound = -1;
    debugger->mode = FIELD_ITEM_DEBUGGER_OFF;
    return 1;
}

/** @brief Destroy the menu. */
FieldItemDebugger::~FieldItemDebugger()
{
}

/** @brief Create the menu without any windows. */
FieldItemDebugger::FieldItemDebugger()
{
    main_menu = 0;
    item_table = 0;
    item_list = 0;
    editor = 0;
    factor_list = 0;
    shop_list = 0;
    trade_menu = 0;
    category_menu = 0;
    buy_list = 0;
    message = 0;
    transaction = 0;
    menu_cell = 0;
    table_row = 0;
    table_cell = 0;
    table_order = 0;
    factor_row = 0;
    factor_cell = 0;
}

#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/indicators_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"

/** @brief Destroy the window. */
FieldItemEditWindow::~FieldItemEditWindow()
{
}

/**
 * @brief Get the place of a chosen or selected entry.
 * @param entry One-based entry, or negative for none.
 * @return Its place; the first one for no entry.
 */
static inline const FieldItemEditPlace* entry_place(s32 entry)
{
    return &D_336700[entry < 0 ? 0 : entry - 1];
}

/** @brief Run the window's open, select and close states, after applying a pending refresh. */
void FieldItemEditWindow::update_state()
{
    if (refresh_pending)
    {
        refresh_values();
        refresh_pending = 0;
    }

    if (state == FIELD_ITEM_WINDOW_IDLE)
    {
        return;
    }

    switch (state)
    {
    case FIELD_ITEM_WINDOW_OPEN:
        frame.transition_state = 1;
        state++;
        break;

    case FIELD_ITEM_WINDOW_WAIT_OPEN:
        if (frame.in_transition_state(0))
        {
            set_widgets_visible(1);
            refresh_values();
            const FieldItemEditPlace* place = entry_place(selected_entry);
            cursor.position.y = place->y + 14;
            cursor.needs_redraw = 1;
            selection_box.rect.y = place->y;
            selection_box.needs_redraw = 1;
            state++;
        }

        break;

    case FIELD_ITEM_WINDOW_SELECT:
        if (cursor.arrived)
        {
            selected_entry = cell + 1;
            const FieldItemEditPlace* place = entry_place(selected_entry);
            cursor.position.y = place->y + 14;
            cursor.needs_redraw = 1;
            selection_box.rect.y = place->y;
            selection_box.needs_redraw = 1;

            if (g_field_runtime->inputs[0].pressed & g_field_runtime->button_map->buttons[0])
            {
                if ((cell >= FIELD_ITEM_EDIT_FIRST_FACTOR && cell <= FIELD_ITEM_EDIT_LAST_FACTOR) || cell == FIELD_ITEM_EDIT_ACCEPT)
                {
                    chosen_entry = selected_entry;
                    state = FIELD_ITEM_WINDOW_IDLE;
                    break;
                }
            }
            else if (g_field_runtime->inputs[0].pressed & g_field_runtime->button_map->buttons[1])
            {
                chosen_entry = 0;
                state = FIELD_ITEM_WINDOW_IDLE;
                break;
            }

            s32 next = cell;

            if (g_field_runtime->inputs[0].repeated & 0x10)
            {
                if (cell > 0)
                {
                    next = cell - 1;

                    if (edits_item == 1 && next == FIELD_ITEM_EDIT_COUNT)
                    {
                        next--;
                    }
                }
            }
            else if (g_field_runtime->inputs[0].repeated & 0x40)
            {
                if (cell < FIELD_ITEM_EDIT_ACCEPT)
                {
                    next = cell + 1;

                    if (edits_item == 1 && next == FIELD_ITEM_EDIT_COUNT)
                    {
                        next++;
                    }
                }
            }

            if (next != cell)
            {
                cell = next;
                const FieldItemEditPlace* place = &D_336700[cell];
                cursor.set_move_target(place->x, place->y + 14, 0.05f);
            }
        }

        break;

    case FIELD_ITEM_WINDOW_CLOSE:
        set_widgets_visible(0);
        frame.transition_state = 5;
        state++;
        break;

    case FIELD_ITEM_WINDOW_WAIT_CLOSE:
        if (frame.in_transition_state(0))
        {
            state = FIELD_ITEM_WINDOW_IDLE;
            visible = 0;
        }

        break;
    }
}

/** @brief Show the debugger's current item, factors and count. */
void FieldItemEditWindow::refresh_values()
{
    name.set_item(debugger->item_code, debugger->modification_number);
    s32 source = debugger->text_source;
    LibNumberWidget* number = factor_numbers;
    LibTextWidget* factor_name = factor_names;

    for (s32 i = 0; i < FIELD_ITEM_FACTOR_COUNT; i++, number++, factor_name++)
    {
        u16 factor = debugger->factors[i];
        number->set_value(factor);
        factor_name->func_004C67C0(source, factor == 0 ? 0x5E9 : factor + 0x2EE, 1);
        LibTextExtent* extent = lib_text_measure_bounds(factor_name);

        if (extent->width > 384.0f)
        {
            factor_name->set_scale(384.0f / extent->width);
        }
    }

    count.set_value(debugger->create_count);
}

/**
 * @brief Show or hide the widgets, keeping the count hidden while an existing item is edited.
 * @param visible Nonzero to show them.
 */
void FieldItemEditWindow::set_widgets_visible(u8 visible)
{
    selection_box.enabled = visible;
    LibTextWidget* label = labels;

    for (s32 i = 0; i < FIELD_ITEM_LABEL_COUNT; i++, label++)
    {
        label->enabled = visible;
    }

    name.enabled = visible;

    for (s32 i = 0; i < FIELD_ITEM_FACTOR_COUNT; i++)
    {
        factor_numbers[i].enabled = visible;
        factor_names[i].enabled = visible;
    }

    count.enabled = visible;
    cursor.enabled = visible;

    if (edits_item == 1)
    {
        count.enabled = 0;
        labels[FIELD_ITEM_COUNT_LABEL].enabled = 0;
    }
}

/**
 * @brief Set the window up.
 * @param debugger Item debugger that owns the window.
 * @param edits_item Nonzero to edit an existing item, zero to create new ones.
 * @return One on success, otherwise zero.
 */
s32 FieldItemEditWindow::init(FieldItemDebugger* debugger, s32 edits_item)
{
    this->debugger = debugger;
    this->edits_item = edits_item;
    lib_container_init(this, 28.0f, 63.0f, 5, 0, 0.0f, 0);

    if (!frame.init_frame(584.0f, 353.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &frame);

    if (!lib_selection_box_init(&selection_box, 32.0f, 16.0f, 536.0f, 27.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &selection_box);
    s32 source = this->debugger->text_source;
    const FieldItemEditPlace* place = &D_336700[1];
    LibTextWidget* label = labels;

    for (s32 i = 0; i < FIELD_ITEM_LABEL_COUNT; i++, place++, label++)
    {
        s32 key = place->text_key;

        if (this->edits_item == 1 && key == 0x5E7)
        {
            key = 0x5E8;
        }

        if (!label->init_resource_rectangle(place->x, place->y, 0.0f, 0.0f, source, key, 0))
        {
            return 0;
        }

        if (i < FIELD_ITEM_LABEL_COUNT - 1)
        {
            label->draw_scale = 0.7f;
        }

        lib_container_attach_widget(this, label);
    }

    if (!lib_item_code_init_rectangle(&name, 32.0f, 16.0f, 0.0f, 0.0f, 0, 0, 0))
    {
        return 0;
    }

    lib_container_attach_widget(this, &name);

    LibNumberWidget* number = factor_numbers;
    LibTextWidget* factor_name = factor_names;

    for (s32 i = 0; i < FIELD_ITEM_FACTOR_COUNT; i++, number++, factor_name++)
    {
        if (!number->init_numeric_resource_rectangle(132.0f, i * 27 + 51, 40.0f, 27.0f, 0, 0, 0))
        {
            return 0;
        }

        lib_container_attach_widget(this, number);

        if (!factor_name->init_resource_rectangle(184.0f, i * 27 + 51, 0.0f, 0.0f, 0, 0, 0))
        {
            return 0;
        }

        lib_container_attach_widget(this, factor_name);
    }

    if (!count.init_numeric_resource_rectangle(132.0f, 275.0f, 0.0f, 0.0f, 0, 0, 0))
    {
        return 0;
    }

    count.set_horizontal_align(0);
    lib_container_attach_widget(this, &count);

    if (!lib_moving_widget_init_position(&cursor, 28.0f, 30.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &cursor);
    set_widgets_visible(0);
    cell = 0;
    state = FIELD_ITEM_WINDOW_IDLE;
    refresh_pending = 0;
    visible = 0;
    return 1;
}
