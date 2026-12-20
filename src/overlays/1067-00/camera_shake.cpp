#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_loader.h"

/**
 * @brief Divide all four components of a vector by a scalar.
 * @param left Vector to scale.
 * @param right Divisor.
 * @return The scaled vector.
 */
static inline FieldVec4B operator/(const FieldVec4B& left, float right)
{
    FieldVec4B result(left);
    float inverse = 1.0f / right;
    result.x *= inverse;
    result.y *= inverse;
    result.z *= inverse;
    result.w *= inverse;
    return result;
}

/** @brief Move the field camera, its follow target and the scene lights by the current offset. */
void FieldCameraShake::apply_offset()
{
    ResidentContext*& root = g_field_context_ref->context;
    FieldCamera* camera = static_cast<FieldCamera*>(root->camera);
    FieldFollowMotion* follow = &camera->focus;
    FieldVec4B value;
    FieldVec4B light;
    value = reinterpret_cast<const FieldVec4B&>(offset) * 0.2f;
    camera->motion.shake_offset = reinterpret_cast<FieldVec4A&>(value);
    const FieldVec4B& follow_position = reinterpret_cast<const FieldVec4B&>(follow->target_position);
    value = reinterpret_cast<const FieldVec4B&>(camera->motion.target_position) - follow_position;
    value = reinterpret_cast<const FieldVec4B&>(offset) * 0.4f *
            (40.0f + field_vector_length(reinterpret_cast<const FieldVec4A&>(value))) / 40.0f;
    follow->shake_offset = reinterpret_cast<FieldVec4A&>(value);
    light = reinterpret_cast<const FieldVec4B&>(offset) * -0.2f;
    ResidentContext*& context = g_field_context_ref->context;

    if (context->loader && context->loader->current_object)
    {
        static_cast<LibTransform*>(context->loader->current_object->transform)
            ->set_translation_vector(reinterpret_cast<LibVector4*>(&light));
    }

    FieldObjectManager* scene = g_field_context_ref->context->object_manager;

    if (scene)
    {
        scene->root_transform.set_translation_vector(reinterpret_cast<LibVector4*>(&light));
    }

    light_offset_y = light.y;
}

/**
 * @brief Ramp the strength in (or fade it out and release the object once it reaches zero), pick a new random
 *        target offset scaled by the strength every four time units, and drift the offset towards it.
 */
void FieldCameraShake::update()
{
    float level;

    if (duration != 0.0f && !(elapsed < duration))
    {
        strength -= 0.1f * g_frame_ticks;

        if (strength <= 0.0f)
        {
            lib_object_detach_owner(this);
            release();
            return;
        }

        level = strength;
    }
    else
    {
        elapsed += g_frame_ticks;

        if (ramp_duration == 0.0f)
        {
            level = strength;
        }
        else if (!(ramp_elapsed < ramp_duration))
        {
            level = strength;
        }
        else
        {
            ramp_elapsed += g_frame_ticks;
            level = previous_strength + (strength - previous_strength) * ramp_elapsed / ramp_duration;
        }
    }

    retarget_timer -= speed * g_frame_ticks;

    if (retarget_timer <= 0.0f)
    {
        s32 seed = field_random();
        FieldVec4B target;
        target.x = 0.075f * ((seed & 0xFF) % 20 - 10) * level;
        target.y = 0.075f * ((seed >> 8 & 0xFF) % 20 - 10) * level;
        target.z = 0.075f * ((seed >> 16 & 0xFF) % 20 - 10) * level;
        target -= reinterpret_cast<const FieldVec4B&>(offset);
        reinterpret_cast<FieldVec4B&>(offset_step) = target * (1.0f / (retarget_timer = 4.0f));
    }

    reinterpret_cast<FieldVec4B&>(offset) += reinterpret_cast<const FieldVec4B&>(offset_step) * speed * g_frame_ticks;
    offset.w = 1.0f;
    apply_offset();
}

/** @brief Clear the offset, apply it once more, then add this object to the resident queue. */
void FieldCameraShake::release()
{
    offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    apply_offset();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Restart the shake, ramping from the current strength to a new one.
 * @param strength Strength to shake at.
 * @param duration Time before the shake fades out, or zero to shake until stopped.
 * @param ramp_duration Time to reach the new strength, or zero to switch at once.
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

/** @brief Destroy the object. */
FieldCameraShake::~FieldCameraShake()
{
}

/** @brief Clear the queued object's state. */
FieldCameraShake::FieldCameraShake()
{
    key = 5;
    reset();
}
