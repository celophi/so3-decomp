#ifndef SO3_OVERLAYS_1067_00_CAMERA_SHAKE_H
#define SO3_OVERLAYS_1067_00_CAMERA_SHAKE_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/vector.h"

#define CAMERA_SHAKE_KEY 5

/** Shakes the field camera and the scene; a script has at most one attached, under CAMERA_SHAKE_KEY. */
class FieldCameraShake : public FieldScriptAttachment
{
public:
    /** @brief Set the key and start with no shake. */
    FieldCameraShake();

    virtual ~FieldCameraShake();

    /** @brief Put the camera and the scene back, then queue the shake for deletion. */
    virtual void release();

    /** @brief Move the offset from one random target to the next, and fade the shake out when its time is up. */
    virtual void update();

    /**
     * @brief Restart the shake, ramping up from zero.
     * @param strength Strength to reach.
     * @param duration Ticks before the shake fades out, or zero to shake until stopped.
     * @param ramp_duration Ticks to reach the strength, or zero to start at it.
     * @param speed How fast the offset moves and picks new targets.
     */
    void start(float strength, float duration, float ramp_duration, float speed);

    /** @brief Move the camera and the point it looks at by the current offset, and the scene the other way. */
    void apply_offset();

    /**
     * @brief Advance the ramp from the previous strength.
     * @return Strength to shake at now.
     */
    inline float advance_ramp();

    /** @brief Clear the strengths, timers and offsets. */
    void reset()
    {
        strength = previous_strength = 0.0f;
        duration = elapsed = ramp_duration = ramp_elapsed = 0.0f;
        offset_velocity.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        offset.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        retarget_timer = 0.0f;
    }

    FieldVec4B offset_velocity;
    FieldVec4B offset;
    float retarget_timer;
    float strength;
    float previous_strength;
    float duration;
    float elapsed;
    float ramp_duration;
    float ramp_elapsed;
    float speed;
    float scene_offset_y;
};

#endif
