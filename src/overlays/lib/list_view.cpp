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
#include "main/system.h"
#include "main/input.h"

/**
 * @brief Called when the selected index changes; the base does nothing.
 * @param index Selected index.
 */
void LibClass1721F0::notify_index(s32 index)
{
}

/** @brief Called when the selection is cancelled; the base does nothing. */
void LibClass1721F0::notify_cancel()
{
}

/** @brief Draw in the bucket stored at unka8. */
void LibCallbackTransform::set_default_draw_bucket()
{
    draw_bucket = unka8;
}

/**
 * @brief Show or hide every row and the six aggregate widgets.
 * @param list List to change.
 * @param visible Nonzero to show them.
 */
static inline void aggregate_set_rows_visible(LibClass1721F0* list, u8 visible)
{
    for (s32 i = 0; i < list->unk4a0; i++)
    {
        static_cast<LibAggregateRow*>(list->rows[i])->set_visible(list, visible);
    }

    list->unk90.unk3d = visible;
    list->unk20c.unk3d = visible;
    list->unk260.unk3d = visible;
    list->unke4.unk3d = visible;
    list->unk138.unk3d = visible;
    list->unk190.unk3d = visible;
}

/**
 * @brief Run the list's open, select and close states, after applying a pending index.
 * @param first First update flag, unused here.
 * @param second Second update flag, unused here.
 * @param third Third update flag, unused here.
 */
void LibClass1721F0::func_00412C40(bool first, bool second, bool third)
{
    if (unk318 != 0)
    {
        func_00412C10(unk304);
        unk318 = 0;
    }

    if (unk4a4 == 0)
    {
        return;
    }

    switch (unk4a4)
    {
    case 1:
        unk00.transition_state = 1;
        unk4a4++;
        break;

    case 2:
        if (unk00.in_transition_state(0))
        {
            unk317 = 1;
            aggregate_set_rows_visible(this, 1);
            func_004138E0(&static_cast<LibClass1723F0&>(*this), unk304, unk312, unk2f8);
            unk4a4++;
        }

        break;

    case 3:
        if (func_004135D0(&static_cast<LibClass1723F0&>(*this)))
        {
            s32 result = func_00413460(&static_cast<LibClass1723F0&>(*this));

            if (result > 0)
            {
                if (!unk4a8)
                {
                    resident_sound_play(g_sound, 1, 0, 0, 127, 64, 0);
                }

                notify_index(unk30c);
            }
            else if (result < 0)
            {
                if (!unk4a9)
                {
                    resident_sound_play(g_sound, 2, 0, 0, 127, 64, 0);
                }

                notify_cancel();
            }

            if (result != 0)
            {
                unk4a4 = 0;
                return;
            }

            func_00413020();
        }

        func_00413750(&static_cast<LibClass1723F0&>(*this));
        break;

    case 4:
        unk317 = 0;
        aggregate_set_rows_visible(this, 0);
        unk00.transition_state = 5;
        unk4a4++;
        break;

    case 5:
        if (unk00.in_transition_state(0))
        {
            unk4a4 = 0;
            unkab = 0;
        }

        break;
    }
}

/**
 * @brief Read the float setting of the selected row.
 * @return The row's setting.
 */
float LibClass1721F0::func_00412C30()
{
    return static_cast<LibAggregateRow*>(rows[unk312])->get_setting(this);
}

/**
 * @brief Arrange the rows downwards from a height, one row spacing apart.
 * @param value Height of the first row before the 16-unit margin.
 */
void LibClass1721F0::func_00412C20(float value)
{
    float y = 16.0f + value;

    for (s32 i = 0; i < unk4a0; i++)
    {
        static_cast<LibAggregateRow*>(rows[i])->position_row(this, 32.0f, y);
        y += unk2c4;
    }
}

/**
 * @brief Refresh the visible rows for a starting index and hide the rows past the last entry.
 * @param index First entry index shown.
 */
void LibClass1721F0::func_00412C10(s32 index)
{
    for (s32 row_index = 0; row_index < unk4a0; index++, row_index++)
    {
        LibAggregateRow* row = static_cast<LibAggregateRow*>(rows[row_index]);

        if (index < unk2f8)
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
void LibClass1721F0::set_rows_visible(u8 visible)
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
s32 LibClass1721F0::init(s32 count, s32 flags, float x, float y, float width, float height, float row_height, float timing)
{
    lib_container_init(this, 5, x, y, 0, 0.0f, 0);
    unk490 = x;
    unk494 = y;
    unk498 = width;
    unk49c = height;
    s32 visible_rows = (s32)(height - 32.0f) / row_height;
    unk4a0 = visible_rows + 2;

    if (unk4a0 <= 0 || unk4a0 > 32)
    {
        return 0;
    }

    if (!unk00.init_frame(width, height))
    {
        return 0;
    }

    lib_container_attach_widget(this, &unk00);

    if (!lib_scissor_init_rectangle(&unk90, 32.0f, 16.0f, width - 66.0f, height - 32.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &unk90);

    if (!func_0041AD10(&unk20c, 32.0f, 16.0f, width - 66.0f, row_height))
    {
        return 0;
    }

    if (flags & 2)
    {
        lib_container_attach_widget(this, &unk20c);
    }

    if (!lib_marker_init_rectangle(&unk260, 32.0f, 40.0f, width - 66.0f, 2.25f))
    {
        return 0;
    }

    if (flags & 4)
    {
        lib_container_attach_widget(this, &unk260);
    }

    for (s32 index = 0; index < 32; index++)
    {
        rows[index] = 0;
    }

    for (s32 index = 0; index < unk4a0; index++)
    {
        void* row = create_row(index);

        if (!row)
        {
            return 0;
        }

        rows[index] = row;
    }

    if (!lib_scissor_init_reset(&unke4, 1))
    {
        return 0;
    }

    lib_container_attach_widget(this, &unke4);

    if (!lib_list_indicator_init(&unk138, width - 26.0f, 16.0f, height - 32.0f, 100.0f, 0.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &unk138);

    if (!lib_moving_widget_init_position(&unk190, 32.0f, 30.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &unk190);
    aggregate_set_rows_visible(this, 0);
    func_00413C00(&static_cast<LibClass1723F0&>(*this), count, 1, visible_rows, width - 66.0f, row_height, timing);
    unk4a8 = (flags & 8) != 0;
    unk4a9 = (flags & 0x10) != 0;
    unk4aa = (flags & 1) != 0;

    if (unk4aa)
    {
        unk00.unk8c = 1;
        unk00.transition_state = 0;
        unk00.needs_redraw = 1;
        unk4a4 = 2;
    }
    else
    {
        unkab = 0;
        unk4a4 = 0;
    }

    return 1;
}

/** @brief Destroy the panel. */
inline LibClass1722E0::~LibClass1722E0()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

/** @brief Destroy the indicator. */
inline LibListIndicator::~LibListIndicator()
{
}

/** @brief Release the widget storage and destroy its bases. */
inline ItemCreationClass175030::~ItemCreationClass175030()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172600::~ItemCreationClass172600()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172870::~ItemCreationClass172870()
{
}

// TODO: the list's destructor inlines LibClass172320's but calls LibClass1723F0's, and LibClass172320's own copy
// inlines LibClass1723F0's but calls the widgets', so I've scoped the inline depth to one around these two.
#pragma push
#pragma inline_depth(1)

/** @brief Destroy the aggregate and the container. */
inline LibClass172320::~LibClass172320()
{
}

/** @brief Detach the remaining widgets and delete the rows. */
LibClass1721F0::~LibClass1721F0()
{
    for (;;)
    {
        LibListSentinel* node = sentinel.next;

        if (&sentinel == node)
        {
            break;
        }

        func_004C6120(this, static_cast<LibWidget*>(node));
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
 * @brief Update the aggregate index; the base does nothing.
 * @param index Requested index.
 */
void LibClass1723F0::func_00412C10(s32 index)
{
}

/**
 * @brief Update the aggregate float setting; the base does nothing.
 * @param value Requested setting.
 */
void LibClass1723F0::func_00412C20(float value)
{
}

/**
 * @brief Read the aggregate float setting.
 * @return Zero in the base.
 */
float LibClass1723F0::func_00412C30()
{
    return 0.0f;
}

/**
 * @brief Run the default container state hook; the base does nothing.
 * @param first First update flag.
 * @param second Second update flag.
 * @param third Third update flag.
 */
void LibContainer::func_00412C40(bool first, bool second, bool third)
{
}
extern "C" s32 func_00413460(LibClass1723F0* aggregate);
extern "C" u8 func_004135D0(LibClass1723F0* aggregate);
extern "C" void func_00413750(LibClass1723F0* aggregate);
extern "C" void func_004138E0(LibClass1723F0* aggregate, s32 first, s32 selected, s32 count);
extern "C" void func_00413C00(LibClass1723F0* aggregate, s32 count, s32 per_page, s32 visible, float x, float y, float z);

// TODO: the compiler emits its out-of-line copies of inline destructors with whatever inline depth is set here at
// the end of the file. The list aggregate's copies (LibClass172320, LibClass1723F0) only match at depth one.
#pragma inline_depth(1)
