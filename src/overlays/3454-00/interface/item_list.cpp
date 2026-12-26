#include "overlays/3454-00/interface/item_list.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/interface/battle_camp.h"

/**
 * @brief Open the item list with room for the item's name and up to ten rows. It stands in the middle, or on the
 *        right for equipment.
 * @param self Item list.
 * @param parent List that opens it.
 * @param starts_at_parent Nonzero to let the cursor start from the parent's cursor.
 * @param item_type Item type whose name sets the width.
 * @param entry_count Number of items.
 * @param for_equipment Whether the list belongs to the equipment page.
 */
void open_item_list(BattleCampItemList* self, BattleMenuList* parent, s8 starts_at_parent, u16 item_type, s32 entry_count, u8 for_equipment)
{
    self->parent_list = parent;
    self->starts_at_parent = starts_at_parent;
    s32 shown_rows = entry_count <= 9 ? entry_count : 10;
    float width = 368.0f;

    {
        LibItemCodeWidget measured_name;

        if (lib_item_code_init_rectangle(&measured_name, 0.0f, 0.0f, 0.0f, 0.0f, item_type, 99, 0) != 0)
        {
            width = 4.0f + measured_name.func_00413D30()->width;
        }
    }

    float x = 8.0f + (28.0f + width) - 16.0f;
    float right = 16.0f + x;
    float window_width = 12.0f + (14.0f + right);
    float height = shown_rows * 27;
    float window_height = 32.0f + height;
    float hint_y = window_height - 12.0f;
    float window_y = (330.0f - window_height) / 2.0f;
    s32 hint;
    float hint_x;
    float window_x;

    if (!for_equipment)
    {
        hint = MENU_IMAGE_ITEM_HINT;
        hint_x = window_width - 72.0f;
        window_x = (640.0f - window_width) / 2.0f;
    }
    else
    {
        hint = MENU_IMAGE_EQUIPMENT_HINT;
        hint_x = window_width - 128.0f;
        window_x = 608.0f - window_width;
    }

    self->list_frame.rect.width = window_width;
    self->list_frame.rect.height = window_height;
    self->list_frame.needs_redraw = 1;
    self->row_scissor.rect.width = x;
    self->row_scissor.rect.height = height;
    self->row_scissor.needs_redraw = 1;
    BattleItemCodeEntry* row = self->rows;

    for (s32 i = 0; i < 11; i++, row++)
    {
        row->code.rect.width = width;
        row->code.needs_redraw = 1;
    }

    self->selection_underline.rect.x = 28.0f;
    self->selection_underline.rect.y = 40.0f;
    self->selection_underline.rect.width = 0;
    self->selection_underline.needs_redraw = 1;
    self->scroll_indicator.rect.x = right;
    self->scroll_indicator.rect.height = height;
    self->scroll_indicator.needs_redraw = 1;
    self->hint_image.rect.x = hint_x;
    self->hint_image.rect.y = hint_y;
    self->hint_image.display_chunk = hint;
    self->hint_image.start_frame = 0;
    self->hint_image.reload_pending = 1;
    self->hint_image.needs_redraw = 1;
    self->list_cursor.snap_to(24.0f, 30.0f);
    self->configure_layout(entry_count, 1, shown_rows, x, 27.0f, 4.0f);
    self->set_position(window_x, window_y);
    self->is_for_equipment = for_equipment;
    self->step = LIST_OPENING;
    self->visible = 1;
    self->clear_choice();
}

/**
 * @brief Show or hide the eleven rows.
 * @param row First row.
 * @param is_shown Whether to show them.
 */
static inline void show_rows(BattleItemCodeEntry* row, u8 is_shown)
{
    for (s32 i = 0; i < 11; i++, row++)
    {
        row->code.enabled = is_shown;
    }
}

/**
 * @brief Let the cursor move to a cell of the list.
 * @param self List.
 * @param cell Cell.
 */
static inline void move_cursor_to_cell(BattleMenuList* self, s32 cell)
{
    s32 columns = self->columns;
    self->list_cursor.set_move_target(self->cursor_origin_x + self->column_width * (cell % columns), self->cursor_origin_y + self->row_height * (cell / columns), 0.16f);
}

/** @brief Open the list, let the player choose an item while the tooltip shows its factors, then close it. */
void BattleCampItemList::update_state()
{
    if (refresh_pending != 0)
    {
        refresh_rows(top_row);
        refresh_pending = 0;
    }

    if (step == LIST_IDLE)
    {
        return;
    }

    switch (step)
    {
    case LIST_OPENING:
        windows->factor_tooltip->hide();
        list_frame.transition_state = 1;
        BattleMenuList* parent = parent_list;

        if (parent != 0)
        {
            set_list_cursor_alpha(parent, 64.0f);

            if (starts_at_parent != 0)
            {
                BattleScreenPoint cursor_point;
                get_list_cursor_position(parent_list, &cursor_point);
                const LibVector4* origin = get_transform_translation(*this);
                float offset_x = cursor_point.x - origin->x;
                parent_cursor_x = offset_x;
                float offset_y = cursor_point.y - origin->y;
                parent_cursor_y = offset_y;
                snap_list_cursor(&list_cursor, offset_x, offset_y);
                move_cursor_to_cell(this, 0);
                set_widget_enabled(&list_cursor, 1);
            }
        }

        step++;
        break;
    case 2:
        if (is_equal(list_frame.transition_state, 0))
        {
            show_rows(rows, 1);
            row_scissor.enabled = 1;
            scissor_reset.enabled = 1;
            selection_underline.enabled = 1;
            scroll_indicator.enabled = 1;
            hint_image.enabled = 1;
            list_cursor.enabled = 1;

            if (list_cursor.arrived != 0)
            {
                start_selection(0, 0, entry_count);
                step++;
                return;
            }
        }

        break;
    case LIST_CHOOSING:
        if (ready_for_input())
        {
            s32 choice = poll_choice();

            if (choice > 0)
            {
                windows->pending_sound = 1;
                step = LIST_IDLE;
                return;
            }

            if (choice < 0)
            {
                windows->pending_sound = 2;
                step = LIST_IDLE;
                return;
            }

            if (!handle_list_input())
            {
                u16 factor_texts[8];
                get_item_factor_texts(windows, factor_texts, selected_entry - 1);
                const LibVector4* position = &translation;
                windows->factor_tooltip->show_factor_tooltip(factor_texts, 28.0f + position->x, 45.0f + (position->y + cursor_cell * 27), 4.0f);
            }
            else
            {
                windows->factor_tooltip->hide();
            }
        }

        update_scroll();
        break;
    case LIST_CLOSING:
        show_rows(rows, 0);
        row_scissor.enabled = 0;
        scissor_reset.enabled = 0;
        selection_underline.enabled = 0;
        scroll_indicator.enabled = 0;
        hint_image.enabled = 0;
        windows->factor_tooltip->hide();
        list_frame.transition_state = 5;

        if (parent_list != 0 && returns_to_parent != 0)
        {
            list_cursor.set_move_target(parent_cursor_x, parent_cursor_y, 0.16f);
        }
        else
        {
            list_cursor.enabled = 0;
        }

        step++;
        break;
    case 5:
        if (is_equal(list_frame.transition_state, 0) && return_to_parent())
        {
            step = LIST_IDLE;
            visible = 0;
        }

        break;
    }
}

/**
 * @brief Turn a widget on or off.
 * @param widget Widget.
 * @param is_enabled One to draw the widget.
 */
void set_widget_enabled(LibWidget* widget, u8 is_enabled)
{
    widget->enabled = is_enabled;
}

/**
 * @brief Put a cursor at a position at once, without letting it move there.
 * @param self Cursor of a list.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
void snap_list_cursor(LibMovingWidget* self, float x, float y)
{
    self->position.x = x;
    self->position.y = y;
    self->arrived = 1;
}

/**
 * @brief Get the position of a transform.
 * @param transform Transform.
 * @return Position.
 */
const LibVector4* get_transform_translation(const LibPositionTransform& transform)
{
    return &transform.translation;
}

/**
 * @brief Work out where on the screen the cursor of a list is.
 * @param self List.
 * @param point Receives the position.
 */
void get_list_cursor_position(const BattleMenuList* self, BattleScreenPoint* point)
{
    point->x = self->translation.x + self->list_cursor.position.x;
    point->y = self->translation.y + self->list_cursor.position.y;
}

/** @brief Set the point to zero. */
BattleScreenPoint::BattleScreenPoint()
{
    x = y = 0;
}

/**
 * @brief Set the opacity of a list's cursor.
 * @param self List.
 * @param alpha Opacity, 128 for opaque.
 */
void set_list_cursor_alpha(BattleMenuList* self, float alpha)
{
    self->list_cursor.alpha = alpha;
    self->list_cursor.needs_redraw = 1;
}

/**
 * @brief Get the width of the item name under the cursor.
 * @return Width.
 */
float BattleCampItemList::get_selected_width()
{
    BattleItemCodeEntry* entry = &rows[cursor_cell];
    return entry->width;
}

/**
 * @brief Place the item names one below the other.
 * @param offset Scroll offset of the first row.
 */
void BattleCampItemList::arrange_rows(float offset)
{
    BattleItemCodeEntry* row = rows;
    float y = 16.0f + offset;

    for (s32 i = 0; i < 11; i++, row++)
    {
        row->code.rect.y = y;
        row->code.needs_redraw = 1;
        y += 27.0f;
    }
}

/**
 * @brief Fill the rows with the item names from a row on.
 * @param index First entry shown.
 */
void BattleCampItemList::refresh_rows(s32 index)
{
    BattleItemCodeEntry* row = rows;

    for (s32 i = 0; i < 11; i++)
    {
        const BattleMenuWindows* menu = windows;
        u16 item = 0;
        s32 modification_number = 0;

        if (index < menu->item_record_count)
        {
            ItemCreationAllocationRecord* record = menu->item_records[index];
            item = record->definition_index() + 1;
            modification_number = record->modification_number;
        }

        row->code.set_item(item, modification_number);
        row->width = row->code.func_00413D30()->width;
        index++;
        row++;
    }
}

/**
 * @brief Set the item list up with its eleven names, cursor and scroll bar, all hidden.
 * @param self Item list.
 * @param windows Menu windows that own the list.
 * @return One on success, else zero.
 */
s32 init_item_list(BattleCampItemList* self, BattleMenuWindows* windows)
{
    self->windows = windows;
    lib_container_init(self, 0.0f, 0.0f, 5, 0, 0.0f, 0);
    self->type_id = 0x7FF4;

    if (!self->list_frame.init_frame(0.0f, 0.0f))
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->list_frame);

    if (!lib_scissor_init_rectangle(&self->row_scissor, 16.0f, 16.0f, 0.0f, 0.0f))
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->row_scissor);
    BattleItemCodeEntry* row = self->rows;

    for (s32 i = 0; i < 11; i++, row++)
    {
        if (lib_item_code_init_rectangle(&row->code, 28.0f, 0.0f, 0.0f, 24.0f, 0, 0, 0) == 0)
        {
            return 0;
        }

        lib_container_attach_widget(self, &row->code);
    }

    if (!lib_scissor_init_reset(&self->scissor_reset, 1))
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->scissor_reset);

    if (lib_marker_init_rectangle(&self->selection_underline, 0.0f, 0.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->selection_underline);

    if (lib_list_indicator_init(&self->scroll_indicator, 0.0f, 16.0f, 0.0f, 100.0f, 0.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->scroll_indicator);

    if (lib_image_widget_init(&self->hint_image, 0, 0, 0, 0, 0, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->hint_image);

    if (lib_moving_widget_init_position(&self->list_cursor, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->list_cursor);
    self->list_cursor.enabled = 0;
    show_rows(self->rows, 0);
    self->row_scissor.enabled = 0;
    self->scissor_reset.enabled = 0;
    self->selection_underline.enabled = 0;
    self->scroll_indicator.enabled = 0;
    self->hint_image.enabled = 0;
    self->step = LIST_IDLE;
    self->visible = 0;
    return 1;
}
