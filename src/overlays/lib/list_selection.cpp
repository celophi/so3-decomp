#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/widget_aggregate.h"
#include "main/resident_data.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/movie_player.h"
#include "main/sound.h"
#include "main/sound_stream.h"
#include "main/stream_thread.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libkernl_00121940.h"
#include "clamp.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/indicators_inlines.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/marker_inlines.h"
#include "main/system.h"
#include "main/input.h"

/**
 * @brief Put the two markers on the selected cell, and give a marker with no width of its own the selected row's.
 * @param aggregate Widget aggregate.
 */
static inline void aggregate_place_markers(LibWidgetAggregate* aggregate)
{
    aggregate->selection_box.set_position(aggregate->box_origin_x + aggregate->column_width * (float)(aggregate->cursor_cell % aggregate->columns),
                                   aggregate->box_origin_y + aggregate->row_height * (float)(aggregate->cursor_cell / aggregate->columns));

    if (aggregate->box_width == 0.0f)
    {
        aggregate->selection_box.set_width(aggregate->get_selected_width());
    }

    aggregate->selection_underline.set_position(aggregate->underline_origin_x + aggregate->column_width * (float)(aggregate->cursor_cell % aggregate->columns),
                                   aggregate->underline_origin_y + aggregate->row_height * (float)(aggregate->cursor_cell / aggregate->columns));

    if (aggregate->underline_width == 0.0f)
    {
        aggregate->selection_underline.set_width(aggregate->get_selected_width());
    }
}

/**
 * @brief Set the scroll indicator's position from the first row shown and the scroll offset.
 * @param aggregate Widget aggregate.
 */
static inline void aggregate_update_indicator(LibWidgetAggregate* aggregate)
{
    aggregate->scroll_indicator.set_position(100.0f * (aggregate->scroll_progress + (float)aggregate->top_row * aggregate->row_height) /
                                   ((float)aggregate->total_rows * aggregate->row_height));
}

/**
 * @brief Apply pad input to the selection, scrolling and paging, and count down the page repeat delays.
 * @return True when the selection or scroll position changed.
 */
bool LibWidgetAggregate::handle_list_input()
{
    bool changed = false;
    s32 selection = cursor_cell;
    s32 row_step = 0;
    u16 buttons = g_field_runtime->inputs[pad_port].repeated;
    s32 page_step = 0;

    if (buttons & PAD_UP)
    {
        if (selection < columns)
        {
            row_step--;
        }
        else
        {
            selection -= columns;
        }
    }
    else if (buttons & PAD_DOWN)
    {
        if (selection >= columns * (visible_rows - 1))
        {
            row_step++;
        }
        else
        {
            selection += columns;
        }
    }
    else if (buttons & PAD_LEFT)
    {
        if (columns > 1)
        {
            if (selection == 0)
            {
                selection = columns - 1;
                row_step--;
            }
            else
            {
                selection--;
            }
        }
    }
    else if (buttons & PAD_RIGHT)
    {
        if (columns > 1)
        {
            if (selection == columns * visible_rows - 1)
            {
                row_step++;
                selection = columns * (visible_rows - 1);
            }
            else
            {
                selection++;
            }
        }
    }
    else if ((buttons & PAD_L1) && page_repeat_delay[0] <= 0.0f)
    {
        if (top_row > 0)
        {
            page_step--;
        }
        else
        {
            selection %= columns;
        }

        page_repeat_delay[0] = 4.0f;
        page_repeat_delay[1] = 0.0f;
    }
    else if ((buttons & PAD_R1) && page_repeat_delay[1] <= 0.0f)
    {
        if (top_row < max_scroll)
        {
            page_step++;
        }
        else
        {
            selection = selection % columns + columns * (visible_rows - 1);
        }

        page_repeat_delay[0] = 0.0f;
        page_repeat_delay[1] = 4.0f;
    }

    if (selection != cursor_cell)
    {
        cursor_cell = selection;
        float duration;

        if (row_step != 0)
        {
            duration = scroll_frames / 60.0f;
        }
        else
        {
            duration = 0.05f;
        }

        list_cursor.set_move_target(cursor_origin_x + column_width * (selection % columns), cursor_origin_y + row_height * (selection / columns), duration);
        changed = true;
    }

    if ((row_step < 0 && top_row > 0) || (row_step > 0 && top_row < max_scroll))
    {
        scroll_step = row_step;
        scroll_state = 1;
        changed = true;
        page_repeat_delay[1] = 0.0f;
        page_repeat_delay[0] = 0.0f;
    }

    if (page_step != 0)
    {
        if (page_step < 0)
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
        aggregate_update_indicator(this);
        changed = true;
    }

    if (changed)
    {
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    }

    float rate = g_field_runtime->rate;

    for (s32 i = 0; i < 2; i++)
    {
        float delay = page_repeat_delay[i];

        if (delay > 0.0f)
        {
            delay -= rate;
        }

        page_repeat_delay[i] = delay;
    }

    return changed;
}

/**
 * @brief Look for a newly pressed choice button.
 * @param result Receives 1 for confirm, 2 or 3 for the extra buttons and -1 for cancel; unchanged when none is pressed.
 */
inline void LibWidgetAggregate::poll_choice_buttons(s32& result)
{
    u32 mask = choice_buttons;
    u16 pressed = g_field_runtime->inputs[pad_port].pressed;

    for (s32 i = 0; i < 4; i++, mask >>= 1)
    {
        if (mask & 1)
        {
            switch (i)
            {
            case 0:
                if (pressed & g_field_runtime->button_map->buttons[1])
                {
                    result = -1;
                    return;
                }

                break;
            case 1:
                if (pressed & g_field_runtime->button_map->buttons[0])
                {
                    result = 1;
                    return;
                }

                break;
            case 2:
                if (pressed & g_field_runtime->button_map->buttons[2])
                {
                    result = 2;
                    return;
                }

                break;
            case 3:
                if (pressed & g_field_runtime->button_map->buttons[3])
                {
                    result = 3;
                    return;
                }

                break;
            }
        }
    }
}

/**
 * @brief Read the result of a running selection from the pad and record the chosen entry.
 * @return Positive when an entry was chosen, negative when the selection was cancelled, otherwise zero.
 */
s32 LibWidgetAggregate::poll_choice()
{
    s32 result = 0;
    this->selected_entry = this->cursor_cell + this->top_row * this->columns + 1;
    poll_choice_buttons(result);

    if (result < 0)
    {
        this->chosen_entry = 0;
        this->chosen_button = 0;
    }
    else if (result > 0)
    {
        if (this->selected_entry <= this->entry_count)
        {
            this->chosen_entry = this->selected_entry;
            this->chosen_button = result;
        }
        else
        {
            result = 0;
        }
    }

    return result;
}

/**
 * @brief Test whether the aggregate takes input this frame, and place the markers when it does.
 * @return One when the cursor has arrived and no scroll is running, otherwise zero.
 */
u8 LibWidgetAggregate::ready_for_input()
{
    u8 ready = list_cursor.arrived && scroll_state == 0;

    if (ready)
    {
        aggregate_place_markers(this);
    }

    return ready;
}

/**
 * @brief Run a pending row scroll and update the scroll indicator.
 */
void LibWidgetAggregate::update_scroll()
{
    if (scroll_state == 1)
    {
        scroll_progress = 0.0f;
        scroll_state = 2;

        if (scroll_step < 0)
        {
            refresh_rows(top_row - 1);
            scroll_offset = -row_height;
        }
    }

    if (scroll_state == 2)
    {
        float per_frame = row_height / scroll_frames;
        float step = per_frame * g_field_runtime->rate;

        if (scroll_step < 0)
        {
            scroll_progress -= step;
            scroll_offset += step;

            if (!(scroll_offset < 0.0f))
            {
                scroll_progress = 0.0f;
                scroll_offset = 0.0f;
                top_row--;
                scroll_state = 0;
            }
        }
        else
        {
            scroll_progress += step;
            scroll_offset -= step;

            if (scroll_offset <= -row_height)
            {
                scroll_progress = 0.0f;
                scroll_offset = 0.0f;
                top_row++;
                refresh_rows(top_row);
                scroll_state = 0;
            }
        }

        arrange_rows(scroll_offset);
        aggregate_update_indicator(this);
    }
}

/**
 * @brief Start a selection: set the entry count and position, refresh the rows and place the cursor and markers.
 * @param first First row shown.
 * @param selected Cell the cursor starts on.
 * @param count Number of entries.
 */
void LibWidgetAggregate::start_selection(s32 first, s32 selected, s32 count)
{
    entry_count = count;
    total_rows = (entry_count + columns - 1) / columns;
    max_scroll = total_rows - visible_rows;

    if (max_scroll < 0)
    {
        max_scroll = 0;
    }

    top_row = first;
    cursor_cell = selected;
    selected_entry = selected + first * columns + 1;
    chosen_entry = -1;
    refresh_rows(top_row);
    scroll_progress = 0.0f;
    scroll_offset = 0.0f;
    scroll_state = 0;
    arrange_rows(scroll_offset);
    list_cursor.snap_to(cursor_origin_x + column_width * (float)(cursor_cell % columns),
                              cursor_origin_y + row_height * (float)(cursor_cell / columns));
    aggregate_place_markers(this);
    scroll_indicator.set_extent(100.0f * (float)visible_rows / (float)total_rows);
    aggregate_update_indicator(this);
    page_repeat_delay[1] = 0.0f;
    page_repeat_delay[0] = 0.0f;
}

/**
 * @brief Point the aggregate's list indicator at its scroll position, as a percentage.
 */
void LibWidgetAggregate::update_indicator()
{
    aggregate_update_indicator(this);
}

/**
 * @brief Set the aggregate's entry count, grid shape and cell size, and take the widgets' current places as origins.
 * @param count Number of entries.
 * @param columns Cells per row.
 * @param visible_rows Rows shown at once.
 * @param column_width Distance between columns.
 * @param row_height Distance between rows.
 * @param scroll_frames Frames a one-row scroll takes.
 */
void LibWidgetAggregate::configure_layout(s32 count, s32 columns, s32 visible_rows, float column_width, float row_height,
                                          float scroll_frames)
{
    entry_count = count;
    this->columns = columns;
    this->visible_rows = visible_rows;
    this->column_width = column_width;
    this->row_height = row_height;
    this->scroll_frames = scroll_frames;
    total_rows = (count + columns - 1) / columns;
    max_scroll = total_rows - visible_rows;

    if (max_scroll < 0)
    {
        max_scroll = 0;
    }

    top_row = 0;
    cursor_cell = 0;
    chosen_entry = -1;
    selected_entry = -1;
    cursor_origin_x = list_cursor.position.x;
    cursor_origin_y = list_cursor.position.y;
    box_origin_x = selection_box.rect.x;
    box_origin_y = selection_box.rect.y;
    box_width = selection_box.rect.width;
    underline_origin_x = selection_underline.rect.x;
    underline_origin_y = selection_underline.rect.y;
    underline_width = selection_underline.rect.width;
    pad_port = 0;
    choice_buttons = 3;
    rows_shown = 0;
    refresh_pending = 0;
}

// TODO: the compiler emits its out-of-line copies of inline destructors with whatever inline depth is set here at
// the end of the file. The list aggregate's copies (LibAggregateContainer, LibWidgetAggregate) only match at depth one.
#pragma inline_depth(1)
