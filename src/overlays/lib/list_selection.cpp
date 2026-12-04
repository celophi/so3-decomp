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
#pragma pop

/**
 * @brief Put the two markers on the selected cell, and give a marker with no width of its own the selected row's.
 * @param aggregate Widget aggregate.
 */
static inline void aggregate_place_markers(LibClass1723F0* aggregate)
{
    aggregate->unk20c.set_position(aggregate->unk2d4 + aggregate->unk2c0 * (float)(aggregate->unk312 % aggregate->unk310),
                                   aggregate->unk2d8 + aggregate->unk2c4 * (float)(aggregate->unk312 / aggregate->unk310));

    if (aggregate->unk2dc == 0.0f)
    {
        aggregate->unk20c.set_width(aggregate->func_00412C30());
    }

    aggregate->unk260.set_position(aggregate->unk2e0 + aggregate->unk2c0 * (float)(aggregate->unk312 % aggregate->unk310),
                                   aggregate->unk2e4 + aggregate->unk2c4 * (float)(aggregate->unk312 / aggregate->unk310));

    if (aggregate->unk2e8 == 0.0f)
    {
        aggregate->unk260.set_width(aggregate->func_00412C30());
    }
}

/**
 * @brief Set the scroll indicator's position from the first row shown and the scroll offset.
 * @param aggregate Widget aggregate.
 */
static inline void aggregate_update_indicator(LibClass1723F0* aggregate)
{
    aggregate->unk138.set_position(100.0f * (aggregate->unk2f0 + (float)aggregate->unk304 * aggregate->unk2c4) /
                                   ((float)aggregate->unk2fc * aggregate->unk2c4));
}

/**
 * @brief Apply pad input to the selection, scrolling and paging, and count down the page repeat delays.
 * @return True when the selection or scroll position changed.
 */
bool LibClass1723F0::func_00413020()
{
    bool changed = false;
    s32 selection = unk312;
    s32 row_step = 0;
    u16 buttons = g_field_runtime->inputs[unk315].unk04;
    s32 page_step = 0;

    if (buttons & 0x10)
    {
        if (selection < unk310)
        {
            row_step--;
        }
        else
        {
            selection -= unk310;
        }
    }
    else if (buttons & 0x40)
    {
        if (selection >= unk310 * (unk311 - 1))
        {
            row_step++;
        }
        else
        {
            selection += unk310;
        }
    }
    else if (buttons & 0x80)
    {
        if (unk310 > 1)
        {
            if (selection == 0)
            {
                selection = unk310 - 1;
                row_step--;
            }
            else
            {
                selection--;
            }
        }
    }
    else if (buttons & 0x20)
    {
        if (unk310 > 1)
        {
            if (selection == unk310 * unk311 - 1)
            {
                row_step++;
                selection = unk310 * (unk311 - 1);
            }
            else
            {
                selection++;
            }
        }
    }
    else if ((buttons & 0x400) && page_repeat_delay[0] <= 0.0f)
    {
        if (unk304 > 0)
        {
            page_step--;
        }
        else
        {
            selection %= unk310;
        }

        page_repeat_delay[0] = 4.0f;
        page_repeat_delay[1] = 0.0f;
    }
    else if ((buttons & 0x800) && page_repeat_delay[1] <= 0.0f)
    {
        if (unk304 < unk300)
        {
            page_step++;
        }
        else
        {
            selection = selection % unk310 + unk310 * (unk311 - 1);
        }

        page_repeat_delay[0] = 0.0f;
        page_repeat_delay[1] = 4.0f;
    }

    if (selection != unk312)
    {
        unk312 = selection;
        float duration;

        if (row_step != 0)
        {
            duration = unk2c8 / 60.0f;
        }
        else
        {
            duration = 0.05f;
        }

        unk190.set_move_target(unk2cc + unk2c0 * (selection % unk310), unk2d0 + unk2c4 * (selection / unk310), duration);
        changed = true;
    }

    if ((row_step < 0 && unk304 > 0) || (row_step > 0 && unk304 < unk300))
    {
        unk313 = row_step;
        unk314 = 1;
        changed = true;
        page_repeat_delay[1] = 0.0f;
        page_repeat_delay[0] = 0.0f;
    }

    if (page_step != 0)
    {
        if (page_step < 0)
        {
            unk304 -= unk311;

            if (unk304 < 0)
            {
                unk304 = 0;
            }
        }
        else
        {
            unk304 += unk311;

            if (unk304 > unk300)
            {
                unk304 = unk300;
            }
        }

        func_00412C10(unk304);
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
 * @brief Read the result of a running selection from the pad and record the chosen entry.
 * @param aggregate Widget aggregate.
 * @return Positive when an entry was chosen, negative when the selection was cancelled, otherwise zero.
 */
extern "C" s32 func_00413460(LibClass1723F0* aggregate)
{
    // TODO: a goto is the only way I've found to leave the loop from inside the switch without an extra test.
    s32 result = 0;
    aggregate->unk308 = aggregate->unk312 + aggregate->unk304 * aggregate->unk310 + 1;
    u32 mask = aggregate->unk2f4;
    u16 pressed = g_field_runtime->inputs[aggregate->unk315].unk02;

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
                    goto done;
                }

                break;

            case 1:
                if (pressed & g_field_runtime->button_map->buttons[0])
                {
                    result = 1;
                    goto done;
                }

                break;

            case 2:
                if (pressed & g_field_runtime->button_map->buttons[2])
                {
                    result = 2;
                    goto done;
                }

                break;

            case 3:
                if (pressed & g_field_runtime->button_map->buttons[3])
                {
                    result = 3;
                    goto done;
                }

                break;
            }
        }
    }

done:
    if (result < 0)
    {
        aggregate->unk30c = 0;
        aggregate->unk316 = 0;
    }
    else if (result > 0)
    {
        if (aggregate->unk308 <= aggregate->unk2f8)
        {
            aggregate->unk30c = aggregate->unk308;
            aggregate->unk316 = result;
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
 * @param aggregate Widget aggregate.
 * @return One when the cursor has arrived and no scroll is running, otherwise zero.
 */
extern "C" u8 func_004135D0(LibClass1723F0* aggregate)
{
    u8 ready = aggregate->unk190.arrived && aggregate->unk314 == 0;

    if (ready)
    {
        aggregate_place_markers(aggregate);
    }

    return ready;
}

/**
 * @brief Run a pending row scroll and update the scroll indicator.
 * @param aggregate Widget aggregate.
 */
extern "C" void func_00413750(LibClass1723F0* aggregate)
{
    if (aggregate->unk314 == 1)
    {
        aggregate->unk2f0 = 0.0f;
        aggregate->unk314 = 2;

        if (aggregate->unk313 < 0)
        {
            aggregate->func_00412C10(aggregate->unk304 - 1);
            aggregate->unk2ec = -aggregate->unk2c4;
        }
    }

    if (aggregate->unk314 == 2)
    {
        float per_frame = aggregate->unk2c4 / aggregate->unk2c8;
        float step = per_frame * g_field_runtime->rate;

        if (aggregate->unk313 < 0)
        {
            aggregate->unk2f0 -= step;
            aggregate->unk2ec += step;

            if (!(aggregate->unk2ec < 0.0f))
            {
                aggregate->unk2f0 = 0.0f;
                aggregate->unk2ec = 0.0f;
                aggregate->unk304--;
                aggregate->unk314 = 0;
            }
        }
        else
        {
            aggregate->unk2f0 += step;
            aggregate->unk2ec -= step;

            if (aggregate->unk2ec <= -aggregate->unk2c4)
            {
                aggregate->unk2f0 = 0.0f;
                aggregate->unk2ec = 0.0f;
                aggregate->unk304++;
                aggregate->func_00412C10(aggregate->unk304);
                aggregate->unk314 = 0;
            }
        }

        aggregate->func_00412C20(aggregate->unk2ec);
        aggregate_update_indicator(aggregate);
    }
}

/**
 * @brief Start a selection: set the entry count and position, refresh the rows and place the cursor and markers.
 * @param aggregate Widget aggregate.
 * @param first First entry index shown.
 * @param selected Selected row.
 * @param count Number of entries.
 */
extern "C" void func_004138E0(LibClass1723F0* aggregate, s32 first, s32 selected, s32 count)
{
    aggregate->unk2f8 = count;
    aggregate->unk2fc = (aggregate->unk2f8 + aggregate->unk310 - 1) / aggregate->unk310;
    aggregate->unk300 = aggregate->unk2fc - aggregate->unk311;

    if (aggregate->unk300 < 0)
    {
        aggregate->unk300 = 0;
    }

    aggregate->unk304 = first;
    aggregate->unk312 = selected;
    aggregate->unk308 = selected + first * aggregate->unk310 + 1;
    aggregate->unk30c = -1;
    aggregate->func_00412C10(aggregate->unk304);
    aggregate->unk2f0 = 0.0f;
    aggregate->unk2ec = 0.0f;
    aggregate->unk314 = 0;
    aggregate->func_00412C20(aggregate->unk2ec);
    aggregate->unk190.snap_to(aggregate->unk2cc + aggregate->unk2c0 * (float)(aggregate->unk312 % aggregate->unk310),
                              aggregate->unk2d0 + aggregate->unk2c4 * (float)(aggregate->unk312 / aggregate->unk310));
    aggregate_place_markers(aggregate);
    aggregate->unk138.set_extent(100.0f * (float)aggregate->unk311 / (float)aggregate->unk2fc);
    aggregate_update_indicator(aggregate);
    aggregate->page_repeat_delay[1] = 0.0f;
    aggregate->page_repeat_delay[0] = 0.0f;
}

/**
 * @brief Point the aggregate's list indicator at its scroll position, as a percentage.
 * @param aggregate Widget aggregate.
 */
extern "C" void func_00413BB0(LibClass1723F0* aggregate)
{
    aggregate_update_indicator(aggregate);
}

/**
 * @brief Set the aggregate's list up for a number of entries and pages, and remember where its parts start.
 * @param aggregate Widget aggregate.
 * @param count Entry count.
 * @param per_page Entries per page.
 * @param visible Pages shown at once.
 * @param x First value for unk2c0.
 * @param y Second value for unk2c4.
 * @param z Third value for unk2c8.
 */
extern "C" void func_00413C00(LibClass1723F0* aggregate, s32 count, s32 per_page, s32 visible, float x, float y, float z)
{
    aggregate->unk2f8 = count;
    aggregate->unk310 = per_page;
    aggregate->unk311 = visible;
    aggregate->unk2c0 = x;
    aggregate->unk2c4 = y;
    aggregate->unk2c8 = z;
    aggregate->unk2fc = (count + per_page - 1) / per_page;
    aggregate->unk300 = aggregate->unk2fc - visible;

    if (aggregate->unk300 < 0)
    {
        aggregate->unk300 = 0;
    }

    aggregate->unk304 = 0;
    aggregate->unk312 = 0;
    aggregate->unk30c = -1;
    aggregate->unk308 = -1;
    aggregate->unk2cc = aggregate->unk190.position.x;
    aggregate->unk2d0 = aggregate->unk190.position.y;
    aggregate->unk2d4 = aggregate->unk20c.unk18.unk00;
    aggregate->unk2d8 = aggregate->unk20c.unk18.unk04;
    aggregate->unk2dc = aggregate->unk20c.unk18.unk08;
    aggregate->unk2e0 = aggregate->unk260.unk18.unk00;
    aggregate->unk2e4 = aggregate->unk260.unk18.unk04;
    aggregate->unk2e8 = aggregate->unk260.unk18.unk08;
    aggregate->unk315 = 0;
    aggregate->unk2f4 = 3;
    aggregate->unk317 = 0;
    aggregate->unk318 = 0;
}

// TODO: the compiler emits its out-of-line copies of inline destructors with whatever inline depth is set here at
// the end of the file. The list aggregate's copies (LibClass172320, LibClass1723F0) only match at depth one.
#pragma inline_depth(1)
