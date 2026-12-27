#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/list_windows.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/character.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/panel.h"

extern const char g_buy_item_win_cpp_name[];

/** @brief Destroy the list. */
FieldBuyItemWindow::~FieldBuyItemWindow()
{
}

/**
 * @brief Create a row and its widgets.
 * @param index Row index; unused.
 * @return The new row, or null when it couldn't be set up.
 */
void* FieldBuyItemWindow::create_row(s32 index)
{
    FieldBuyItemRow* row = new (121, g_buy_item_win_cpp_name) FieldBuyItemRow;

    if (row == 0)
    {
        return 0;
    }

    if (!row->code.init_numeric_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, 0x7FFFFFFF, 0, 0))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row->code);

    if (!row->name.init_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0))
    {
        return 0;
    }

    row->name.set_scale(0.75f);
    lib_container_attach_widget(this, &row->name);

    if (!row->quantity.init_numeric_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, 0x7FFFFFFF, 0, 0))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row->quantity);
    return row;
}

/**
 * @brief Set the list up for a shop category.
 * @param shown_rows Rows to make room for.
 * @param source Text bank with the item names.
 * @param shop Shop transaction.
 * @param category Shop category.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width List width.
 * @return One on success, otherwise zero.
 */
s32 FieldBuyItemWindow::init_list(s32 shown_rows, s32 source, ShopTransaction* shop, u8 category, float x, float y, float width)
{
    text_source = source;
    items.set(shop, category);
    s32 height = shown_rows * 27 + 32;
    return init(items.count(), 0x1A, x, y, width, height, 27.0f, 3.0f);
}

/**
 * @brief Move the row's widgets.
 * @param owner List that owns the row.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
void FieldBuyItemRow::position_row(LibRowContainer* owner, float x, float y)
{
    float width = owner->column_width;
    float height = owner->row_height;
    code.set_rect(x, y, 40.0f, height);
    name.set_position(52.0f + x, y);
    quantity.set_rect(x, y, width - 4.0f, height);
}

/**
 * @brief Test whether a number is an item code.
 * @param code Number to test.
 * @return True for a valid item code.
 */
static inline bool is_item_code(u16 code)
{
    return code > 0 && code <= ITEM_TYPE_COUNT;
}

/**
 * @brief Get an item type's record.
 * @param state Game state.
 * @param code One-based item code.
 * @return The record, or null for an invalid code.
 */
static inline ItemCreationCategoryRecord* item_type_record(LibGameState* state, u16 code)
{
    if (is_item_code(code))
    {
        return &state->item_types[code - 1];
    }

    return 0;
}

/**
 * @brief Show an item's code, name and quantity, in a colour that depends on its stock.
 * @param owner List that owns the row.
 * @param index Entry index.
 */
void FieldBuyItemRow::refresh_row(LibRowContainer* owner, s32 index)
{
    s32 item_code = static_cast<FieldBuyItemWindow*>(owner)->items.item_code(index);
    ItemCreationCategoryRecord* record = item_type_record(g_game_state, item_code);
    u32 color;

    if (g_item_catalog[record->catalog_index].unlimited_stock)
    {
        color = 0x808080;
    }
    else if (static_cast<u8>(record->flags & 4))
    {
        color = 0x805050;
    }
    else
    {
        color = 0x505080;
    }

    code.set_value(item_code);
    code.set_tint(color);
    name.func_004C67C0(static_cast<FieldBuyItemWindow*>(owner)->text_source, item_code, 0);
    name.set_tint(color);
    quantity.set_value(static_cast<FieldBuyItemWindow*>(owner)->items.purchase_quantity(item_code));
    quantity.set_tint(color);
}

/**
 * @brief Show or hide the row's widgets.
 * @param owner List that owns the row.
 * @param visible Nonzero to show the row.
 */
void FieldBuyItemRow::set_visible(LibRowContainer* owner, u8 visible)
{
    code.enabled = visible;
    name.enabled = visible;
    quantity.enabled = visible;
}
