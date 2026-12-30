#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/target_shapes.h"

#define CAMERA_SHIFT_SCALE 0.2f
#define FOCUS_SHIFT_SCALE 0.4f
#define FOCUS_SHIFT_DISTANCE 40.0f
#define STRENGTH_FADE_RATE 0.1f
#define RETARGET_TIME 4.0f
#define RANDOM_OFFSET_STEPS 20
#define RANDOM_OFFSET_STEP_SIZE 0.075f

/**
 * @brief Move the map and every character.
 * @param shift Distance from their usual place.
 */
static inline void move_scene(const FieldVec4B& shift)
{
    ResidentContext*& context = g_field_context_ref->context;

    if (context->loader && context->loader->current_object)
    {
        context->loader->current_object->transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&shift));
    }

    FieldObjectManager* objects = g_field_context_ref->context->object_manager;

    if (objects)
    {
        objects->root_transform.set_translation_vector(reinterpret_cast<const LibVector4*>(&shift));
    }
}

/** @brief Move the camera and the point it looks at by the current offset, and the scene the other way. */
void FieldCameraShake::apply_offset()
{
    ResidentContext*& context = g_field_context_ref->context;
    FieldCamera* camera = static_cast<FieldCamera*>(context->camera);
    FieldFollowMotion* focus = &camera->focus;
    FieldVec4B value;
    FieldVec4B scene_shift;
    value = offset * CAMERA_SHIFT_SCALE;
    camera->motion.shake_offset = value;

    // The focus moves more the farther away it is, so the view turns by about the same angle at any distance.
    const FieldVec4A& focus_position = focus->target_position;
    value = camera->motion.target_position - focus_position;
    value = offset * FOCUS_SHIFT_SCALE * (FOCUS_SHIFT_DISTANCE + field_vector_length(value)) / FOCUS_SHIFT_DISTANCE;
    focus->shake_offset = value;

    scene_shift = offset * -CAMERA_SHIFT_SCALE;
    move_scene(scene_shift);
    scene_offset_y = scene_shift.y;
}

/**
 * @brief Copy the position and mark the transform dirty.
 * @param value New position.
 */
void FieldOrientedTransform::set_translation_vector(const FieldQword* value)
{
    transform_dirty = 1;
    translation.packed = *value;
}

/**
 * @brief Advance the ramp from the previous strength.
 * @return Strength to shake at now.
 */
inline float FieldCameraShake::advance_ramp()
{
    if (ramp_duration == 0.0f)
    {
        return strength;
    }

    if (ramp_elapsed >= ramp_duration)
    {
        return strength;
    }

    ramp_elapsed += g_frame_ticks;
    return previous_strength + (strength - previous_strength) * ramp_elapsed / ramp_duration;
}

/**
 * @brief Turn a random byte into an offset from -0.75 to 0.675, times the strength.
 * @param bits Random bits; only the lowest eight are used.
 * @param strength Strength of the shake.
 * @return The offset.
 */
static inline float random_offset(s32 bits, float strength)
{
    return RANDOM_OFFSET_STEP_SIZE * ((bits & 0xFF) % RANDOM_OFFSET_STEPS - RANDOM_OFFSET_STEPS / 2) * strength;
}

/** @brief Move the offset from one random target to the next, and fade the shake out when its time is up. */
void FieldCameraShake::update()
{
    float current_strength;

    if (duration != 0.0f && elapsed >= duration)
    {
        strength -= STRENGTH_FADE_RATE * g_frame_ticks;

        if (strength <= 0.0f)
        {
            lib_object_detach_owner(this);
            release();
            return;
        }

        current_strength = strength;
    }
    else
    {
        elapsed += g_frame_ticks;
        current_strength = advance_ramp();
    }

    retarget_timer -= speed * g_frame_ticks;

    if (retarget_timer <= 0.0f)
    {
        s32 seed = field_random();
        FieldVec4B target;
        target.x = random_offset(seed, current_strength);
        target.y = random_offset(seed >> 8, current_strength);
        target.z = random_offset(seed >> 16, current_strength);
        target -= offset;
        retarget_timer = RETARGET_TIME;
        offset_velocity = target / retarget_timer;
    }

    offset += offset_velocity * speed * g_frame_ticks;
    offset.w = 1.0f;
    apply_offset();
}

/** @brief Put the camera and the scene back, then queue the shake for deletion. */
void FieldCameraShake::release()
{
    offset.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    apply_offset();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

// TODO: I think this meant to ramp from the current strength, but reset() clears it again, so every ramp starts at zero.
/**
 * @brief Restart the shake, ramping up from zero.
 * @param strength Strength to reach.
 * @param duration Ticks before the shake fades out, or zero to shake until stopped.
 * @param ramp_duration Ticks to reach the strength, or zero to start at it.
 * @param speed How fast the offset moves and picks new targets.
 */
void FieldCameraShake::start(float strength, float duration, float ramp_duration, float speed)
{
    previous_strength = this->strength;
    reset();
    this->strength = strength;
    this->duration = duration;
    this->ramp_duration = ramp_duration;
    this->speed = speed;
}

/** @brief Destroy the shake. */
FieldCameraShake::~FieldCameraShake()
{
}

/** @brief Set the key and start with no shake. */
FieldCameraShake::FieldCameraShake()
{
    key = CAMERA_SHAKE_KEY;
    reset();
}
