#include "overlays/1067-00/field_duration.h"
#include "include_asm.h"
#include "types.h"
#include "main/resident_data.h"

/** Partial receiver and guarded nested state for the constant reset. */

/**
 * @brief Get the duration in seconds.
 * @return Hours, minutes and seconds combined.
 */
s32 FieldDuration::get_seconds() const
{
    s32 total = 0;

    total += hours * 3600;
    total += minutes * 60;
    total += seconds;
    return total;
}

void FieldDuration::set_unk00(u32 value)
{
    unk00 = value;
}

/**
 * @brief Split seconds into hours, minutes, and seconds, capped at 999:59:59.
 * @param value Unsigned duration in seconds; zero clears every field.
 */
void FieldDuration::set_seconds(u32 value)
{
    split_seconds(value);
}

u32 FieldDuration::get_play_seconds()
{
    return resident_input_get_seconds(g_input_system);
}

s16 FieldDuration::second_digit(s32 position)
{
    if (seconds <= 0)
    {
        return 0;
    }

    switch (position)
    {
    case 0:
        return seconds;
    case 1:
        return seconds % 10;
    case 2:
        return seconds / 10;
    case 3:
        break;
    }

    return -1;
}

s16 FieldDuration::minute_digit(s32 position)
{
    if (minutes <= 0)
    {
        return 0;
    }

    switch (position)
    {
    case 0:
        return minutes;
    case 1:
        return minutes % 10;
    case 2:
        return minutes / 10;
    case 3:
        break;
    }

    return -1;
}

s16 FieldDuration::hour_digit(s32 position)
{
    s16 value = hours;

    if (value <= 0)
    {
        return 0;
    }

    switch (position)
    {
    case 0:
        return value;
    case 1:
        return value % 10;
    case 2:
        value %= 100;
        return value / 10;
    case 3:
        return value / 100;
    }

    return -1;
}

void FieldDuration::reset_seconds(u32 value)
{
    unk00 = hours = minutes = seconds = 0;
    split_seconds(value);
}

void FieldDuration::load_play_time()
{
    u32 value = resident_input_get_seconds(g_input_system);

    if (value == 0)
    {
        unk00 = hours = minutes = seconds = 0;
    }
    else
    {
        split_seconds(value);
    }
}

FieldDuration::~FieldDuration()
{
}

FieldDuration::FieldDuration()
{
    unk00 = hours = minutes = seconds = 0;
}
