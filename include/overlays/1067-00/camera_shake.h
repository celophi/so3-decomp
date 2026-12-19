#ifndef SO3_OVERLAYS_1067_00_CAMERA_SHAKE_H
#define SO3_OVERLAYS_1067_00_CAMERA_SHAKE_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"

struct FieldVec4A;

/** Field camera shake (vtable D_152E90 in main data), attached to the field script as its kind 5 object. */
class FieldCameraShake : public FieldScriptAttachment
{
public:
    /** @brief Clear the queued object's state. */
    FieldCameraShake();

    virtual ~FieldCameraShake();

    /** @brief Clear the offset, apply it once more, then add this object to the resident queue. */
    virtual void release();

    /** @brief Advance the shake and apply its offset. */
    virtual void update();

    /**
     * @brief Restart the shake, ramping from the current strength to a new one.
     * @param strength Strength to shake at.
     * @param duration Time before the shake fades out, or zero to shake until stopped.
     * @param ramp_duration Time to reach the new strength, or zero to switch at once.
     * @param speed How fast the offset moves and picks new targets.
     */
    void start(float strength, float duration, float ramp_duration, float speed);

    /** @brief Move the field camera, its follow target and the scene lights by the current offset. */
    void apply_offset();

    /** @brief Clear the strengths, timers and offsets. */
    void reset()
    {
        strength = previous_strength = 0.0f;
        duration = elapsed = ramp_duration = ramp_elapsed = 0.0f;
        offset_step = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        retarget_timer = 0;
    }

    u8 unk1c[4];
    FieldVec4A offset_step;
    FieldVec4A offset;
    float retarget_timer;
    float strength;
    float previous_strength;
    float duration;
    float elapsed;
    float ramp_duration;
    float ramp_elapsed;
    float speed;
    float light_offset_y;
    u8 unk64[0xC];
};

#endif
