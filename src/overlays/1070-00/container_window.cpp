#include "include_asm.h"
#include "main/item_category.h"
#include "main/sound.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/item_debugger.h"
#include "overlays/lib/character.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/widget_aggregate_inlines.h"

#pragma push
#pragma inline_depth(1)
/** @brief Destroy the window. */
FieldItemTableWindow::~FieldItemTableWindow()
{
}
#pragma pop

/** @brief Run the list's open, select and close states, after applying a pending refresh. */
void FieldItemTableWindow::update_state()
{
    if (refresh_pending)
    {
        refresh_rows(top_row);
        refresh_pending = 0;
    }

    if (state == FIELD_ITEM_WINDOW_IDLE)
    {
        return;
    }

    switch (state)
    {
    case FIELD_ITEM_WINDOW_OPEN:
        list_frame.transition_state = 1;
        rows_shown = 1;
        state++;
        break;

    case FIELD_ITEM_WINDOW_WAIT_OPEN:
        if (list_frame.in_transition_state(0))
        {
            sort_items();
            set_list_visible(1);
            (&static_cast<LibWidgetAggregate&>(*this))->start_selection(top_row, cursor_cell, entry_count);
            state++;
        }

        break;

    case FIELD_ITEM_WINDOW_SELECT:
        if ((&static_cast<LibWidgetAggregate&>(*this))->ready_for_input())
        {
            if (g_field_runtime->inputs[0].pressed & 1)
            {
                if (++order > FIELD_ITEM_TABLE_BY_SORT_ORDER)
                {
                    order = FIELD_ITEM_TABLE_BY_CODE;
                }

                sort_items();
                refresh_rows(top_row);
                resident_sound_play(g_sound, 8, 0, 0, 127, 64, 0);
                break;
            }

            s32 result = (&static_cast<LibWidgetAggregate&>(*this))->poll_choice();

            if (result)
            {
                if (result > 0)
                {
                    chosen_entry = item_order[chosen_entry - 1] + 1;
                }

                state = FIELD_ITEM_WINDOW_IDLE;
                break;
            }

            handle_list_input();
        }

        (&static_cast<LibWidgetAggregate&>(*this))->update_scroll();
        break;

    case FIELD_ITEM_WINDOW_CLOSE:
        set_list_visible(0);
        list_frame.transition_state = 5;
        rows_shown = 0;
        state++;
        break;

    case FIELD_ITEM_WINDOW_WAIT_CLOSE:
        if (list_frame.in_transition_state(0))
        {
            state = FIELD_ITEM_WINDOW_IDLE;
            visible = 0;
        }

        break;
    }
}

/**
 * @brief Swap two values.
 * @param first First value.
 * @param second Second value.
 */
template <class T>
static inline void swap_values(T& first, T& second)
{
    T value = second;
    second = first;
    first = value;
}

/** @brief Put the item types in the selected order and show the order's name. */
void FieldItemTableWindow::sort_items()
{
    switch (order)
    {
    case FIELD_ITEM_TABLE_BY_CODE:
        for (s32 i = 0; i < ITEM_TYPE_COUNT; i++)
        {
            item_order[i] = i;
        }

        break;

    case FIELD_ITEM_TABLE_BY_SORT_ORDER:
    {
        s32 keys[ITEM_TYPE_COUNT];

        const ItemCreationCategoryDefinition* definition = g_item_catalog;

        for (s32 i = 0; i < ITEM_TYPE_COUNT; i++, definition++)
        {
            keys[i] = definition->sort_order;
        }

        s32 low = 0;
        s32 high = ITEM_TYPE_COUNT - 1;

        do
        {
            // TODO: The registers only match with the locals declared in this order.
            s32* key;
            s32* next;
            s32 last_pair;
            s32 i;
            s32 last;
            last = low;
            last_pair = high - 1;
            key = &keys[low];
            next = key + 1;

            for (i = low; i <= last_pair; i++, key++, next++)
            {
                if (*next < *key)
                {
                    swap_values(*key, *next);
                    swap_values(item_order[i], item_order[i + 1]);
                    last = i;
                }
            }

            if (last == low)
            {
                break;
            }

            high = last;
            s32* back_key;
            s32* previous;
            s32 first_pair;
            s32 j;
            first_pair = low + 1;
            back_key = &keys[last];
            previous = back_key - 1;

            for (j = last; j >= first_pair; j--, back_key--, previous--)
            {
                if (*previous > *back_key)
                {
                    swap_values(*previous, *back_key);
                    swap_values(item_order[j - 1], item_order[j]);
                    last = j;
                }
            }

            if (last == high)
            {
                break;
            }

            low = last;
        } while (low < high);

        break;
    }
    }

    order_name.func_004C67C0(debugger->text_source, order + 0x5EA, 0);
}

/**
 * @brief Move a widget vertically.
 * @param widget Widget.
 * @param y Vertical position.
 */
static inline void set_widget_y(LibWidget* widget, float y)
{
    widget->rect.y = y;
    widget->needs_redraw = 1;
}

/**
 * @brief Lay the rows out from a scroll offset.
 * @param value Scroll offset of the first row.
 */
void FieldItemTableWindow::arrange_rows(float value)
{
    FieldItemTableRow* row = rows;
    float y = 16.0f + value;

    for (s32 i = 0; i < FIELD_ITEM_TABLE_ROW_COUNT; i++, row++)
    {
        set_widget_y(&row->code, y);
        set_widget_y(&row->name, y);
        set_widget_y(&row->quantity, y);
        y += 27.0f;
    }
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
 * @brief Test whether an item type is in the game.
 * @param code One-based item code.
 * @return True when it is; false for an invalid code or an unused type.
 */
static inline bool is_used_item(u16 code)
{
    if (!is_item_code(code))
    {
        return false;
    }

    if (g_item_catalog[code - 1].unused)
    {
        return false;
    }

    return true;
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
 * @brief Fill the rows with the item types from a position on.
 * @param index Position of the first row's item type.
 */
void FieldItemTableWindow::refresh_rows(s32 index)
{
    ItemCreationCategoryRecord* types = g_game_state->item_types;
    FieldItemTableRow* row = rows;

    for (s32 i = 0; i < FIELD_ITEM_TABLE_ROW_COUNT; i++, index++, row++)
    {
        if (index < ITEM_TYPE_COUNT)
        {
            ItemCreationCategoryRecord* record = &types[item_order[index]];
            u32 color;

            if (!is_used_item(record->catalog_index + 1))
            {
                if (has_inventor(record))
                {
                    color = 0x806080;
                }
                else
                {
                    color = 0x505080;
                }
            }
            else if (record->flags & 1)
            {
                color = 0x508050;
            }
            else if (g_item_catalog[record->catalog_index].unlimited_stock)
            {
                color = 0x808080;
            }
            else
            {
                if (has_inventor(record))
                {
                    color = 0x805050;
                }
                else
                {
                    color = 0x505050;
                }
            }

            row->code.set_value(static_cast<u16>(record->catalog_index + 1));
            row->code.tint = color;
            row->code.enabled = 1;
            row->name.set_item(record->catalog_index + 1, 0);
            row->name.tint = color;
            row->name.enabled = 1;
            row->quantity.set_value(record->inventory_count);
            row->quantity.tint = color;
            row->quantity.enabled = 1;
        }
        else
        {
            row->set_visible(0);
        }
    }
}

/**
 * @brief Show or hide the rows and the list's widgets.
 * @param visible Nonzero to show them.
 */
void FieldItemTableWindow::set_list_visible(u8 visible)
{
    FieldItemTableRow* row = rows;

    for (s32 i = 0; i < FIELD_ITEM_TABLE_ROW_COUNT; i++, row++)
    {
        row->set_visible(visible);
    }

    row_scissor.enabled = visible;
    selection_box.enabled = visible;
    scissor_reset.enabled = visible;
    scroll_indicator.enabled = visible;
    list_cursor.enabled = visible;
    help.enabled = visible;
    order_name.enabled = visible;
}

/**
 * @brief Set the window up.
 * @param debugger Item debugger that owns the window.
 * @return One on success, otherwise zero.
 */
s32 FieldItemTableWindow::init(FieldItemDebugger* debugger)
{
    this->debugger = debugger;
    lib_container_init(this, 5, 45.0f, 48.0f, 0, 0.0f, 0);

    if (!list_frame.init_frame(550.0f, 383.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &list_frame);

    if (!lib_scissor_init_rectangle(&row_scissor, 16.0f, 16.0f, 500.0f, 351.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row_scissor);

    if (!lib_selection_box_init(&selection_box, 16.0f, 16.0f, 500.0f, 27.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &selection_box);

    FieldItemTableRow* row = rows;

    for (s32 i = 0; i < FIELD_ITEM_TABLE_ROW_COUNT; i++, row++)
    {
        if (!row->code.init_numeric_resource_rectangle(32.0f, 0.0f, 36.0f, 24.0f, 0, 0, 0))
        {
            return 0;
        }

        lib_container_attach_widget(this, &row->code);

        if (!lib_item_code_init_rectangle(&row->name, 80.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0))
        {
            return 0;
        }

        lib_container_attach_widget(this, &row->name);

        if (!row->quantity.init_numeric_resource_rectangle(492.0f, 0.0f, 24.0f, 24.0f, 0, 0, 0))
        {
            return 0;
        }

        lib_container_attach_widget(this, &row->quantity);
    }

    if (!lib_scissor_init_reset(&scissor_reset, 1))
    {
        return 0;
    }

    lib_container_attach_widget(this, &scissor_reset);

    if (!lib_list_indicator_init(&scroll_indicator, 524.0f, 16.0f, 351.0f, 100.0f, 0.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &scroll_indicator);

    if (!lib_moving_widget_init_position(&list_cursor, 28.0f, 30.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &list_cursor);

    if (!help.init_resource_rectangle(0.0f, 383.0f, 550.0f, 0.0f, this->debugger->text_source, 0x5DD, 1))
    {
        return 0;
    }

    help.set_horizontal_align(1);
    lib_container_attach_widget(this, &help);

    if (!order_name.init_resource_rectangle(0.0f, -24.0f, 550.0f, 0.0f, this->debugger->text_source, 0x5EA, 1))
    {
        return 0;
    }

    order_name.set_horizontal_align(2);
    lib_container_attach_widget(this, &order_name);
    set_list_visible(0);
    (&static_cast<LibWidgetAggregate&>(*this))->configure_layout(ITEM_TYPE_COUNT, 1, FIELD_ITEM_TABLE_VISIBLE_ROWS, 500.0f, 27.0f, 3.0f);
    choice_buttons = 0xF;

    for (s32 i = 0; i < ITEM_TYPE_COUNT; i++)
    {
        item_order[i] = i;
    }

    order = FIELD_ITEM_TABLE_BY_CODE;
    state = FIELD_ITEM_WINDOW_IDLE;
    visible = 0;
    return 1;
}
