#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/pad_vibration.h"
#include "overlays/lib/save_data.h"

/** @brief Stop the pad vibration. */
FieldClass1526A0::~FieldClass1526A0()
{
    resident_pad_set_vibration(g_input_system, 0, 0, 0);
}

/** @brief Detach the effect and add it to the resident release queue. */
void FieldClass1526A0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Advance the timers and send the current motor levels to the pad. */
void FieldClass1526A0::update()
{
    s32 level;

    elapsed += g_frame_ticks;

    if (!(elapsed < duration))
    {
        lib_object_detach_owner(this);
        func_001DD7B0();
        return;
    }

    if (ramp_duration > 0.0f)
    {
        ramp_elapsed += g_frame_ticks;
        level = large_motor_start + ((float)large_motor - (float)large_motor_start) * (ramp_elapsed / ramp_duration);

        if (!(ramp_elapsed < ramp_duration))
        {
            ramp_elapsed = 0.0f;
            ramp_duration = 0.0f;
            large_motor_start = large_motor;
        }
    }
    else
    {
        level = large_motor_start;
    }

    if (((LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->vibration)
    {
        resident_pad_set_vibration(g_input_system, 0, small_motor, level);
    }
}

/**
 * @brief Start the vibration.
 * @param small_motor Small motor setting.
 * @param large_motor Large motor level to reach.
 * @param duration Time before the effect ends.
 * @param ramp_duration Time to reach the large motor level, or zero to set it at once.
 */
void FieldClass1526A0::start(u8 small_motor, u8 large_motor, float duration, float ramp_duration)
{
    this->small_motor = 0;
    large_motor_start = 0;
    this->large_motor = 0;
    ramp_elapsed = 0.0f;
    this->ramp_duration = 0.0f;
    elapsed = 0.0f;
    this->duration = 0.0f;
    this->small_motor = small_motor;
    this->large_motor = large_motor;
    this->duration = duration;
    this->ramp_duration = ramp_duration;

    if (ramp_duration == 0.0f)
    {
        large_motor_start = this->large_motor;
    }
}

/** @brief Clear the motor levels and timers. */
void FieldClass1526A0::reset()
{
    small_motor = 0;
    large_motor_start = 0;
    large_motor = 0;
    ramp_elapsed = 0.0f;
    ramp_duration = 0.0f;
    elapsed = 0.0f;
    duration = 0.0f;
}
