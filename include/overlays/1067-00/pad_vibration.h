#ifndef SO3_OVERLAYS_1067_00_PAD_VIBRATION_H
#define SO3_OVERLAYS_1067_00_PAD_VIBRATION_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"

#ifdef __cplusplus

/** Timed pad vibration with an optional ramp of the large motor level; vtable D_1526A0. */
class FieldClass1526A0 : public FieldClass1507A0
{
public:
    /** @brief Use list key 4 and clear the motor levels and timers. */
    FieldClass1526A0()
    {
        unk18 = 4;
        reset();
    }

    virtual ~FieldClass1526A0();

    /** @brief Detach the effect and add it to the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Advance the timers and send the current motor levels to the pad. */
    virtual void update();

    /**
     * @brief Start the vibration.
     * @param small_motor Small motor setting.
     * @param large_motor Large motor level to reach.
     * @param duration Time before the effect ends.
     * @param ramp_duration Time to reach the large motor level, or zero to set it at once.
     */
    void start(u8 small_motor, u8 large_motor, float duration, float ramp_duration);

    /** @brief Clear the motor levels and timers. */
    void reset();

    u8 small_motor;
    u8 large_motor;
    u8 large_motor_start;
    u8 unk1f;
    float duration;
    float elapsed;
    float ramp_duration;
    float ramp_elapsed;
};
#endif

#endif
