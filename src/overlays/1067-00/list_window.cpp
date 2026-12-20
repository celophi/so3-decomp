#include "include_asm.h"
#include "overlays/1067-00/list_window.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/text_widget.h"

/** Every button but the direction pad and Select, Start, L3 and R3; holding one stops a list that asks for it. */
static const u16 LIST_BLOCKING_BUTTONS =
    PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE;

/** @brief Count down the page delay, then move the selection and scroll the rows, or redraw the rows when asked. */
void FieldMenuListWindow::update()
{
    if (this->FieldMenuListNavigator::page_delay)
    {
        this->FieldMenuListNavigator::page_delay--;
    }

    if (this->FieldMenuListNavigator::input_active)
    {
        s32 active = static_cast<LibMovingWidget*>(this->FieldMenuListNavigator::list_cursor)->arrived != 0;
        active = active ? this->FieldMenuListNavigator::pad29[1] == 0 : active;

        if (active)
        {
            this->FieldMenuListNavigator::selected_index = this->FieldMenuListNavigator::cursor_cell + this->FieldMenuListNavigator::top_row * this->FieldMenuListNavigator::columns;
            FieldRuntime* runtime = g_field_runtime;
            FieldRuntime::ButtonMap* buttons = runtime->button_map;
            u16 pressed = runtime->inputs[0].pressed;

            if (!(pressed & buttons->buttons[0]) && (pressed & buttons->buttons[1]))
            {
                this->FieldMenuListNavigator::selected_index = -1;
            }

            (&static_cast<FieldMenuListNavigator&>(*this))->handle_navigation();
        }

        (&static_cast<FieldMenuListNavigator&>(*this))->step_scroll();
    }
    else if (this->FieldMenuListNavigator::refresh_pending)
    {
        this->refresh_rows(this->FieldMenuListNavigator::top_row);
        this->FieldMenuListNavigator::refresh_pending = 0;
    }
}

/**
 * @brief Move the selection marker under a widget, creating the marker on first use.
 * @param target Widget to underline, or null to hide the marker.
 * @param color Packed marker color.
 */
void FieldMenuListWindow::set_selection_marker(LibDrawWidget* target, u32 color)
{
    if (!this->selection_marker)
    {
        this->selection_marker = new (0) FieldTextUnderline;
        this->selection_marker->init_text_underline(static_cast<LibTextWidget*>(target), color);
        lib_container_attach_widget(this->FieldMenuWindow::window_container, this->selection_marker);

        if (this->FieldMenuListNavigator::marker_tracks)
        {
            this->selection_marker->tracking = 1;
        }
    }

    if (target)
    {
        if (this->FieldMenuListNavigator::pad29[1] == 0 || this->FieldMenuListNavigator::marker_tracks)
        {
            this->selection_marker->visible = 1;

            if (this->FieldMenuListNavigator::marker_tracks && this->FieldMenuListNavigator::pad29[1] == 2 && (s8)this->FieldMenuListNavigator::pad29[0] > 0)
            {
                this->selection_marker->visible = 0;
            }

            this->selection_marker->set_underline_target(static_cast<LibTextWidget*>(target));
            this->selection_marker->set_bright_color(color);
            update_text_underline(this->selection_marker);
        }
    }
    else
    {
        this->selection_marker->visible = 0;
    }
}

/**
 * @brief Report success without creating anything; list windows with their own displays create them here.
 * @param associated Resource slot for the text.
 * @return One.
 */
s32 FieldMenuListWindow::create_list_widgets(u32 associated)
{
    return 1;
}

/** @brief Release the list window and its base display lists. */
FieldMenuListWindow::~FieldMenuListWindow()
{
}

/** @brief Initialize the list window and its display slots. */
FieldMenuListWindow::FieldMenuListWindow()
{
    FieldMenuListNavigator::list_cursor = 0;
    FieldMenuListNavigator::scroll_indicator = 0;
    selection_marker = 0;
    list_entry_count = 0;
    FieldMenuListNavigator::enabled_directions = 0;
    FieldMenuListNavigator::pad30[0] = 0;
    input_active = 0;
    refresh_pending = 0;
    FieldMenuListNavigator::list_category = 0xFF;

    for (s32 i = 0; i <= 14; i++)
    {
        row_texts[i] = 0;
    }

    FieldMenuWindow();
    FieldMenuListNavigator::marker_tracks = 0;
}

/**
 * @brief Move the list selection with the direction buttons and page with the shoulder buttons.
 * @return True when the selection, scroll or page changed (a cursor sound is played).
 */
bool FieldMenuListNavigator::handle_navigation()
{
    if (entry_count < 2)
    {
        return false;
    }

    bool changed = false;
    bool enabled = true;

    if (pad30[0])
    {
        u16 held = g_field_runtime->inputs[0].held;
        u16 pressed = g_field_runtime->inputs[0].pressed;

        if (g_field_runtime->inputs[0].repeated & LIST_BLOCKING_BUTTONS)
        {
            enabled = false;
        }

        if (held & LIST_BLOCKING_BUTTONS)
        {
            enabled = false;
        }

        if (pressed & LIST_BLOCKING_BUTTONS)
        {
            enabled = false;
        }
    }

    s32 index = cursor_cell;
    s32 scroll = 0;
    s32 page = 0;
    u16 buttons = g_field_runtime->inputs[0].repeated;

    if (buttons & PAD_UP)
    {
        if ((enabled_directions & 1) && enabled)
        {
            if (index < columns)
            {
                scroll--;
            }
            else
            {
                index -= columns;
            }
        }
    }
    else if (buttons & PAD_DOWN)
    {
        if ((enabled_directions & 2) && enabled)
        {
            if (index >= columns * (visible_rows - 1))
            {
                scroll++;
            }
            else
            {
                index += columns;
            }
        }
    }
    else if (buttons & PAD_LEFT)
    {
        if ((enabled_directions & 4) && enabled)
        {
            if (columns > 1)
            {
                if (index == 0)
                {
                    index = columns - 1;
                    scroll--;
                }
                else
                {
                    index--;
                }
            }
        }
    }
    else if (buttons & PAD_RIGHT)
    {
        if ((enabled_directions & 8) && enabled)
        {
            if (columns > 1)
            {
                if (index == columns * visible_rows - 1)
                {
                    index = columns * (visible_rows - 1);
                    scroll++;
                }
                else
                {
                    index++;
                }
            }
        }
    }
    else if ((buttons & PAD_L1) && page_delay == 0)
    {
        page_delay = 4;

        if (top_row > 0)
        {
            page--;
        }
        else
        {
            index = index % columns;
        }
    }
    else if ((buttons & PAD_R1) && page_delay == 0)
    {
        page_delay = 4;

        if (top_row < max_scroll)
        {
            page++;
        }
        else
        {
            index = index % columns + columns * (visible_rows - 1);
        }
    }

    if (index != cursor_cell)
    {
        cursor_cell = index;
        float duration = scroll ? 0.06666667f : 0.05f;
        LibMovingWidget* selector = (LibMovingWidget*)list_cursor;
        selector->set_move_target(cursor_x + (float)(column_width * (index % columns)),
                                  cursor_y + (float)(row_height * (index / columns)), duration);
        changed = true;
    }

    if ((scroll < 0 && top_row > 0) || (scroll > 0 && top_row < max_scroll))
    {
        pad29[0] = scroll;
        changed = true;
        pad29[1] = 1;
    }

    if (page != 0)
    {
        if (page < 0)
        {
            top_row -= visible_rows;

            if (top_row < 0)
            {
                top_row = 0;
            }
        }
        else
        {
            top_row += visible_rows;

            if (top_row > max_scroll)
            {
                top_row = max_scroll;
            }
        }

        refresh_rows(top_row);
        LibListIndicator* indicator = (LibListIndicator*)scroll_indicator;
        indicator->position = 100.0f * (scroll_progress + (float)(top_row * row_height)) / (float)(total_rows * row_height);
        indicator->needs_redraw = 1;
        changed = true;
    }

    if (changed)
    {
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    }

    return changed;
}

/**
 * @brief Store the selected entry and report whether confirm or cancel was pressed.
 * @param object List state.
 * @return 1 for confirm, 0xFFFF for cancel (the selected entry becomes -1), otherwise 0.
 */
u16 poll_list_choice(FieldMenuListState* object)
{
    object->selected_index = object->cursor_cell + object->top_row * object->columns;
    FieldRuntime* runtime = g_field_runtime;
    FieldRuntime::ButtonMap* buttons = runtime->button_map;
    u16 pressed = runtime->inputs[0].pressed;
    s32 result = 0;

    if (pressed & buttons->buttons[0])
    {
        result = 1;
    }
    else if (pressed & buttons->buttons[1])
    {
        result = -1;
        object->selected_index = result;
    }

    return result;
}

/**
 * @brief Step the list's row scroll and move the scroll indicator with it.
 */
void FieldMenuListNavigator::step_scroll()
{
    if (pad29[1] == 1)
    {
        scroll_progress = 0.0f;
        pad29[1] = 2;

        if ((s8)pad29[0] < 0)
        {
            refresh_rows(top_row - 1);
            scroll_offset = -row_height;
        }
    }

    if (pad29[1] == 2)
    {
        float step = (float)(u32)row_height / 4.0f * g_field_runtime->rate;

        if ((s8)pad29[0] < 0)
        {
            scroll_progress -= step;
            scroll_offset += step;

            if (scroll_offset >= 0.0f)
            {
                scroll_offset = 0.0f;
                scroll_progress = 0.0f;
                top_row--;
                pad29[1] = 0;
            }
        }
        else
        {
            scroll_progress += step;
            float position = scroll_offset - step;
            scroll_offset = position;

            if (position <= -(float)(u32)row_height)
            {
                scroll_offset = 0.0f;
                scroll_progress = 0.0f;
                top_row++;
                refresh_rows(top_row);
                pad29[1] = 0;
            }
        }

        set_scroll_position(scroll_offset);
        LibListIndicator* indicator = (LibListIndicator*)scroll_indicator;
        indicator->position = 100.0f * (scroll_progress + (float)(top_row * row_height)) / (float)(total_rows * row_height);
        indicator->needs_redraw = 1;
    }
}

/**
 * @brief Store the selector coordinates and enable position updates.
 * @param selector Selector widget to update.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void set_selector_position(LibMovingWidget* selector, float x, float y)
{
    selector->LibMovementState::position.x = x;
    selector->LibMovementState::position.y = y;
    selector->arrived = 1;
    selector->needs_redraw = 1;
}

/**
 * @brief Set the entry count, scroll to a row and place the cursor on a cell.
 * @param count Number of entries.
 * @param start Top row.
 * @param selected Cursor cell within the visible rows.
 */
void FieldMenuListNavigator::configure_selection(s32 count, s32 start, s32 selected)
{
    this->entry_count = count;
    this->total_rows = (this->entry_count + this->columns - 1) / this->columns;
    this->max_scroll = this->total_rows - this->visible_rows;

    if (this->max_scroll < 0)
    {
        this->max_scroll = 0;
    }

    this->top_row = start;
    this->refresh_rows(this->top_row);
    this->scroll_progress = 0.0f;
    this->scroll_offset = 0.0f;
    this->pad29[1] = 0;
    this->set_scroll_position(this->scroll_offset);
    this->cursor_cell = selected;
    LibMovingWidget* selector = (LibMovingWidget*)this->list_cursor;
    set_selector_position(selector,
                          this->cursor_x + (float)(this->column_width * (this->cursor_cell % this->columns)),
                          this->cursor_y + (float)(this->row_height * (this->cursor_cell / this->columns)));
    this->list_cursor->needs_redraw = 1;
    LibListIndicator* indicator = (LibListIndicator*)this->scroll_indicator;
    indicator->extent = 100.0f * (u32)this->visible_rows / (u32)this->total_rows;
    indicator->needs_redraw = 1;
    indicator = (LibListIndicator*)this->scroll_indicator;
    indicator->position = 100.0f * (this->scroll_progress + (float)(this->top_row * this->row_height)) / (float)(this->total_rows * this->row_height);
    indicator->needs_redraw = 1;
}

/**
 * @brief Set the list's grid layout and put the cursor on the first entry.
 * @param object List state.
 * @param columns Number of columns.
 * @param visible_rows Number of rows shown at once; its low byte is stored.
 * @param column_width Horizontal distance between columns.
 * @param row_height Vertical distance between rows.
 */
void configure_list_layout(FieldMenuListState* object, u8 columns, u32 visible_rows, u16 column_width, u16 row_height)
{
    object->columns = columns;
    object->visible_rows = visible_rows;
    object->column_width = column_width;
    object->row_height = row_height;
    object->cursor_x = object->cursor_origin_x;
    object->cursor_y = object->cursor_origin_y;
    object->top_row = 0;
    object->cursor_cell = 0;
    object->page_delay = 0;
}
