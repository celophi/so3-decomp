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
 * @brief Called when the selected index changes; the base does nothing.
 * @param index Selected index.
 */
void LibRowContainer::notify_index(s32 index)
{
}

/** @brief Called when the selection is cancelled; the base does nothing. */
void LibRowContainer::notify_cancel()
{
}

/** @brief Draw in the default bucket. */
void LibCallbackTransform::set_default_draw_bucket()
{
    draw_bucket = default_draw_bucket;
}

/**
 * @brief Show or hide every row and the six aggregate widgets.
 * @param list List to change.
 * @param visible Nonzero to show them.
 */
static inline void aggregate_set_rows_visible(LibRowContainer* list, u8 visible)
{
    for (s32 i = 0; i < list->row_count; i++)
    {
        static_cast<LibAggregateRow*>(list->rows[i])->set_visible(list, visible);
    }

    list->row_scissor.enabled = visible;
    list->selection_box.enabled = visible;
    list->selection_underline.enabled = visible;
    list->scissor_reset.enabled = visible;
    list->scroll_indicator.enabled = visible;
    list->list_cursor.enabled = visible;
}

/** @brief Run the list's open, select and close states, after applying a pending index. */
void LibRowContainer::update_state()
{
    if (refresh_pending != 0)
    {
        refresh_rows(top_row);
        refresh_pending = 0;
    }

    if (list_state == 0)
    {
        return;
    }

    switch (list_state)
    {
    case 1:
        list_frame.transition_state = 1;
        list_state++;
        break;

    case 2:
        if (list_frame.in_transition_state(0))
        {
            rows_shown = 1;
            aggregate_set_rows_visible(this, 1);
            (&static_cast<LibWidgetAggregate&>(*this))->start_selection(top_row, cursor_cell, entry_count);
            list_state++;
        }

        break;

    case 3:
        if ((&static_cast<LibWidgetAggregate&>(*this))->ready_for_input())
        {
            s32 result = (&static_cast<LibWidgetAggregate&>(*this))->poll_choice();

            if (result > 0)
            {
                if (!mute_confirm)
                {
                    resident_sound_play(g_sound, 1, 0, 0, 127, 64, 0);
                }

                notify_index(chosen_entry);
            }
            else if (result < 0)
            {
                if (!mute_cancel)
                {
                    resident_sound_play(g_sound, 2, 0, 0, 127, 64, 0);
                }

                notify_cancel();
            }

            if (result != 0)
            {
                list_state = 0;
                return;
            }

            handle_list_input();
        }

        (&static_cast<LibWidgetAggregate&>(*this))->update_scroll();
        break;

    case 4:
        rows_shown = 0;
        aggregate_set_rows_visible(this, 0);
        list_frame.transition_state = 5;
        list_state++;
        break;

    case 5:
        if (list_frame.in_transition_state(0))
        {
            list_state = 0;
            visible = 0;
        }

        break;
    }
}

/**
 * @brief Report the selected row's width, which markers without one of their own take.
 * @return The selected row's setting.
 */
float LibRowContainer::get_selected_width()
{
    return static_cast<LibAggregateRow*>(rows[cursor_cell])->get_setting(this);
}

/**
 * @brief Arrange the rows downwards from a height, one row spacing apart.
 * @param value Height of the first row before the 16-unit margin.
 */
void LibRowContainer::arrange_rows(float value)
{
    float y = 16.0f + value;

    for (s32 i = 0; i < row_count; i++)
    {
        static_cast<LibAggregateRow*>(rows[i])->position_row(this, 32.0f, y);
        y += row_height;
    }
}

/**
 * @brief Refresh the visible rows for a starting index and hide the rows past the last entry.
 * @param index First entry index shown.
 */
void LibRowContainer::refresh_rows(s32 index)
{
    for (s32 row_index = 0; row_index < row_count; index++, row_index++)
    {
        LibAggregateRow* row = static_cast<LibAggregateRow*>(rows[row_index]);

        if (index < entry_count)
        {
            row->set_visible(this, 1);
            row->refresh_row(this, index);
        }
        else
        {
            row->set_visible(this, 0);
        }
    }
}

/**
 * @brief Show or hide every row and the six aggregate widgets.
 * @param visible Nonzero to show them.
 */
void LibRowContainer::set_rows_visible(u8 visible)
{
    aggregate_set_rows_visible(this, visible);
}

/**
 * @brief Set the list up: its frame, scissors, markers, indicator, cursor and rows.
 * @param count Number of entries.
 * @param flags Bit 0 opens the list with its transition, bits 1 and 2 show the two markers, bits 3 and 4 mute the
 *              confirm and cancel sounds.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width List width.
 * @param height List height.
 * @param row_height Height of one row.
 * @param timing Scroll timing passed to the aggregate.
 * @return One on success, or zero when a widget or row couldn't be set up.
 */
s32 LibRowContainer::init(s32 count, s32 flags, float x, float y, float width, float height, float row_height, float timing)
{
    lib_container_init(this, x, y, 5, 0, 0.0f, 0);
    list_x = x;
    list_y = y;
    list_width = width;
    list_height = height;
    s32 visible_rows = (s32)(height - 32.0f) / row_height;
    row_count = visible_rows + 2;

    if (row_count <= 0 || row_count > 32)
    {
        return 0;
    }

    if (!list_frame.init_frame(width, height))
    {
        return 0;
    }

    lib_container_attach_widget(this, &list_frame);

    if (!lib_scissor_init_rectangle(&row_scissor, 32.0f, 16.0f, width - 66.0f, height - 32.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row_scissor);

    if (!lib_selection_box_init(&selection_box, 32.0f, 16.0f, width - 66.0f, row_height))
    {
        return 0;
    }

    if (flags & 2)
    {
        lib_container_attach_widget(this, &selection_box);
    }

    if (!lib_marker_init_rectangle(&selection_underline, 32.0f, 40.0f, width - 66.0f, 2.25f))
    {
        return 0;
    }

    if (flags & 4)
    {
        lib_container_attach_widget(this, &selection_underline);
    }

    for (s32 index = 0; index < 32; index++)
    {
        rows[index] = 0;
    }

    for (s32 index = 0; index < row_count; index++)
    {
        void* row = create_row(index);

        if (!row)
        {
            return 0;
        }

        rows[index] = row;
    }

    if (!lib_scissor_init_reset(&scissor_reset, 1))
    {
        return 0;
    }

    lib_container_attach_widget(this, &scissor_reset);

    if (!lib_list_indicator_init(&scroll_indicator, width - 26.0f, 16.0f, height - 32.0f, 100.0f, 0.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &scroll_indicator);

    if (!lib_moving_widget_init_position(&list_cursor, 32.0f, 30.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &list_cursor);
    aggregate_set_rows_visible(this, 0);
    (&static_cast<LibWidgetAggregate&>(*this))->configure_layout(count, 1, visible_rows, width - 66.0f, row_height, timing);
    mute_confirm = (flags & 8) != 0;
    mute_cancel = (flags & 0x10) != 0;
    start_open = (flags & 1) != 0;

    if (start_open)
    {
        list_frame.draws_itself = 1;
        list_frame.transition_state = 0;
        list_frame.needs_redraw = 1;
        list_state = 2;
    }
    else
    {
        visible = 0;
        list_state = 0;
    }

    return 1;
}

// TODO: the list's destructor inlines LibAggregateContainer's but calls LibWidgetAggregate's, and LibAggregateContainer's own copy
// inlines LibWidgetAggregate's but calls the widgets', so I've scoped the inline depth to one around these two.
#pragma push
#pragma inline_depth(1)

/** @brief Detach the remaining widgets and delete the rows. */
LibRowContainer::~LibRowContainer()
{
    for (;;)
    {
        LibListSentinel* node = sentinel.next;

        if (&sentinel == node)
        {
            break;
        }

        detach_widget(static_cast<LibWidget*>(node));
    }

    for (s32 i = 0; i < 32; i++)
    {
        if (rows[i])
        {
            delete static_cast<LibAggregateRow*>(rows[i]);
            rows[i] = 0;
        }
    }
}
#pragma pop

/** @brief Called once the position reaches the target; the base version does nothing. */
void LibMovementState::on_arrived()
{
}

/**
 * @brief Fill the visible rows with the entries from a scroll row on; the base has no rows.
 * @param index First entry row shown.
 */
void LibWidgetAggregate::refresh_rows(s32 index)
{
}

/**
 * @brief Lay the rows out from a scroll offset; the base has no rows.
 * @param value Scroll offset of the first row.
 */
void LibWidgetAggregate::arrange_rows(float value)
{
}

/**
 * @brief Report the width the selection markers take when they have none of their own.
 * @return Zero in the base.
 */
float LibWidgetAggregate::get_selected_width()
{
    return 0.0f;
}

/** @brief Run the default container state hook; the base does nothing. */
void LibContainer::update_state()
{
}

// TODO: the compiler emits its out-of-line copies of inline destructors with whatever inline depth is set here at
// the end of the file. The list aggregate's copies (LibAggregateContainer, LibWidgetAggregate) only match at depth one.
#pragma inline_depth(1)
