#include "overlays/3454-00/interface/text_list.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/interface/battle_camp.h"
#include "overlays/3454-00/interface/item_list.h"

/**
 * @brief Return the text that explains a list entry.
 * @param menu Menu windows.
 * @param index Entry index.
 * @return Text number, 0 for none.
 */
static inline s32 help_text(const BattleMenuWindows* menu, s32 index)
{
    s32 text = 0;

    if (menu->page_kind == MENU_PAGE_SYMBOLOGY)
    {
        s32 symbol;

        if (find_symbol(menu->equipment, menu->character->character_id, index, &symbol) != 0)
        {
            text = symbol + 500;
        }
    }

    return text;
}

/** @brief Open the list, let the player choose a row while the tooltip explains a spell, then close it. */
void BattleTextList::update_state()
{
    s32 hint;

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
        get_list_position(windows, &opened_position);
        windows->factor_tooltip->hide();
        list_frame.transition_state = 1;
        BattleMenuList* parent = parent_list;
        s32 first_cell = opened_position.cell;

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
                move_cursor_to_cell(this, first_cell);
                set_widget_enabled(&list_cursor, 1);
            }
        }

        step++;
        break;
    case 2:
        if (is_equal(list_frame.transition_state, 0))
        {
            set_text_list_shown(this, 1);
            list_cursor.enabled = 1;

            if (list_cursor.arrived != 0)
            {
                start_selection(opened_position.first_row, opened_position.cell, opened_position.entry_count);

                switch (windows->page_kind)
                {
                case MENU_PAGE_SYMBOLOGY:
                    hint = MENU_IMAGE_SYMBOLOGY_HINT;
                    break;
                case MENU_PAGE_ITEMS:
                    hint = MENU_IMAGE_ITEM_HINT;
                    break;
                case MENU_PAGE_STRATEGY:
                    hint = MENU_IMAGE_STRATEGY_HINT;
                    break;
                case MENU_PAGE_EQUIPMENT:
                    hint = MENU_IMAGE_EQUIPMENT_HINT;
                    break;
                }

                hint_image.display_chunk = hint;
                hint_image.start_frame = 0;
                hint_image.reload_pending = 1;
                hint_image.needs_redraw = 1;
                hint_image.rect.x = 608 - *(u16*)((u8*)func_004650B0(g_field_runtime, hint) + 0x1C);
                hint_image.rect.y = 109.0f;
                hint_image.needs_redraw = 1;
                step = opens_idle != 0 ? LIST_IDLE : LIST_CHOOSING;
            }
        }

        break;
    case LIST_CHOOSING:
        if (ready_for_input())
        {
            const BattleTextNumber* entry = &rows[cursor_cell];
            selection_underline.set_bright_color(entry->is_usable != 0 ? 0x808080L : 0x505050L);
            s32 result = poll_choice();

            if (result > 0)
            {
                const BattleTextNumber* picked = &rows[cursor_cell];

                if (picked->is_usable != 0)
                {
                    windows->pending_sound = 1;
                    step = LIST_IDLE;
                    return;
                }

                chosen_entry = -1;

                if (picked->text_id != 0)
                {
                    windows->pending_sound = 3;
                }
            }
            else if (result < 0)
            {
                windows->pending_sound = 2;
                step = LIST_IDLE;
                return;
            }

            if (!handle_list_input())
            {
                s32 text = help_text(windows, selected_entry - 1);
                windows->factor_tooltip->show_text(text, cursor_cell % 2 * 287 + 36, cursor_cell / 2 * 27 + 53, 18.0f);
            }
            else
            {
                windows->factor_tooltip->hide();
            }
        }

        update_scroll();
        break;
    case LIST_CLOSING:
        set_text_list_shown(this, 0);
        remember_list_position(windows, chosen_entry, top_row, cursor_cell);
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
 * @brief Get the width of the text under the cursor.
 * @return Width.
 */
float BattleTextList::get_selected_width()
{
    BattleTextNumber* entry = &rows[cursor_cell];
    return entry->width;
}

/**
 * @brief Place the texts and numbers in two columns, and put the box around the current one.
 * @param offset Scroll offset of the first row.
 */
void BattleTextList::arrange_rows(float offset)
{
    current_box.enabled = 0;
    BattleTextNumber* cell = rows;
    float y = 24.0f + offset;

    for (s32 row = 0; row < 4; row++)
    {
        float text_x = 36.0f;
        float number_x = 24.0f;

        for (s32 column = 0; column < 2; column++)
        {
            cell->text.rect.x = text_x;
            cell->text.rect.y = y;
            cell->text.needs_redraw = 1;
            cell->number.rect.x = number_x;
            cell->number.rect.y = y;
            cell->number.needs_redraw = 1;

            if (cell->is_current != 0)
            {
                current_box.enabled = 1;
                current_box.rect.x = text_x;
                current_box.rect.y = y;
                current_box.needs_redraw = 1;
                current_box.rect.width = cell->width;
                current_box.needs_redraw = 1;
            }

            text_x += 287.0f;
            cell++;
            number_x += 287.0f;
        }

        y += 27.0f;
    }
}

/**
 * @brief Fill the rows with texts and numbers from a row on. Long texts are squeezed to fit.
 * @param index First row shown.
 */
void BattleTextList::refresh_rows(s32 index)
{
    BattleListRow content;
    s32 text_slot = windows->text_slot;
    BattleTextNumber* row = rows;
    s32 entry = index * 2;

    for (s32 i = 0; i < 8; i++)
    {
        get_list_row(windows, &content, entry);
        row->text_id = content.text;
        row->is_current = content.is_current;
        row->is_usable = content.is_usable;
        row->text.enabled = 0;
        row->number.enabled = 0;
        row->width = 0.0f;

        if (content.text > 0)
        {
            row->text.enabled = 1;
            row->text.tint = content.color;
            row->text.draw_scale = 1.0f;
            row->text.func_004C67C0(text_slot, content.text);
            float width = row->text.extent.width;
            float max_width = max_text_width;

            if (!(width <= max_width))
            {
                float shrink = max_width / width;
                width *= shrink;
                row->text.draw_scale = shrink;
            }

            row->width = width;

            if (content.number >= 0)
            {
                row->number.enabled = 1;
                row->number.tint = content.color;
                row->number.numeric_value = content.number;
                row->number.needs_redraw = 1;
            }
        }

        row++;
        entry++;
    }
}

/**
 * @brief Show or hide the widgets of the text list. The images above the numbers only appear for symbology.
 * @param self Text list.
 * @param is_shown One to show them.
 */
void set_text_list_shown(BattleTextList* self, s32 is_shown)
{
    for (s32 i = 0; i < 8; i++)
    {
        self->rows[i].text.enabled = is_shown;
        self->rows[i].number.enabled = is_shown;
    }

    self->row_scissor.enabled = is_shown;
    self->scissor_reset.enabled = is_shown;
    self->current_box.enabled = is_shown;
    self->selection_underline.enabled = is_shown;
    self->scroll_indicator.enabled = is_shown;
    self->hint_image.enabled = is_shown;

    if (is_shown == 0 || self->shows_cost_labels != 0)
    {
        self->cost_labels[0].enabled = is_shown;
        self->cost_labels[1].enabled = is_shown;
    }
}

/**
 * @brief Set the text list up with eight texts and numbers in two columns, all hidden.
 * @param self Text list.
 * @param windows Menu windows that own the list.
 * @return One on success, else zero.
 */
s32 init_text_list(BattleTextList* self, BattleMenuWindows* windows)
{
    bool is_frame_ready;
    self->windows = windows;
    lib_container_init(self, 0.0f, 0.0f, 5, 0, 0.0f, 0);
    self->type_id = 0x7FF1;

    if (lib_panel_init_rectangle(&self->list_frame, 0, 8.0f, 8.0f, 624.0f, 113.0f, 88.0f) == 0)
    {
        is_frame_ready = false;
    }
    else
    {
        self->list_frame.draws_itself = 0;
        is_frame_ready = true;
    }

    if (!is_frame_ready)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->list_frame);

    if (!lib_scissor_init_rectangle(&self->row_scissor, 24.0f, 24.0f, 574.0f, 81.0f))
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->row_scissor);

    if (lib_selection_box_init(&self->current_box, 0.0f, 0.0f, 0.0f, 27.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->current_box);
    BattleTextNumber* row = self->rows;

    for (s32 i = 0; i < 8; i++, row++)
    {
        if (row->text.func_004C6910(0x40) == 0)
        {
            return 0;
        }

        lib_container_attach_widget(self, &row->text);

        if (lib_numeric_widget_init_rectangle(&row->number, 0, 0, 0, 0.0f, 0.0f, 285.0f, 27.0f) == 0)
        {
            return 0;
        }

        lib_container_attach_widget(self, &row->number);
    }

    if (!lib_scissor_init_reset(&self->scissor_reset, 1))
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->scissor_reset);

    if (lib_marker_init_rectangle(&self->selection_underline, 36.0f, 48.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->selection_underline);

    if (lib_list_indicator_init(&self->scroll_indicator, 606.0f, 24.0f, 81.0f, 100.0f, 0.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->scroll_indicator);

    if (lib_image_widget_init(&self->hint_image, 0, 0, 0, 0, 0, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->hint_image);

    if (lib_image_widget_init(&self->cost_labels[0], MENU_IMAGE_COST_LABEL, 0, 0, 0, 0, 287.0f, 9.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->cost_labels[0]);

    if (lib_image_widget_init(&self->cost_labels[1], MENU_IMAGE_COST_LABEL, 0, 0, 0, 0, 574.0f, 9.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->cost_labels[1]);

    if (lib_moving_widget_init_position(&self->list_cursor, 32.0f, 38.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->list_cursor);
    self->list_cursor.enabled = 0;
    set_text_list_shown(self, 0);
    self->configure_layout(0, 2, 3, 287.0f, 27.0f, 4.0f);
    self->step = LIST_IDLE;
    self->shows_cost_labels = 0;
    self->visible = 0;
    return 1;
}
