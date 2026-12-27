#ifndef SO3_OVERLAYS_LIB_ANIMATION_TARGET_INLINES_H
#define SO3_OVERLAYS_LIB_ANIMATION_TARGET_INLINES_H

#include "overlays/lib/animation.h"
#include "overlays/lib/quaternion_inlines.h"

inline LibAnimationTarget::~LibAnimationTarget()
{
}

/**
 * @brief Copy the position and keep its change from the previous position.
 * @param value New position.
 */
inline void LibAnimationTarget::copy_translation(const LibVector4* value)
{
    LibVector4* previous = &translation;

    if (has_translation)
    {
        translation_delta.x = value->x - previous->x;
        translation_delta.y = value->y - previous->y;
        translation_delta.z = value->z - previous->z;
    }
    else
    {
        has_translation = 1;
    }

    transform_dirty = 1;
    copy_vector(&translation, value);
}

/**
 * @brief Copy the position and keep its change from the previous position.
 * @param value New position.
 */
inline void LibAnimationTarget::set_translation_vector(const LibVector4* value)
{
    LibVector4* previous = &translation;

    if (has_translation)
    {
        translation_delta.x = value->x - previous->x;
        translation_delta.y = value->y - previous->y;
        translation_delta.z = value->z - previous->z;
    }
    else
    {
        has_translation = 1;
    }

    transform_dirty = 1;
    copy_vector(&translation, value);
}

/**
 * @brief Set the position, w of one, and keep its change from the previous position.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
inline void LibAnimationTarget::set_translation(float x, float y, float z)
{
    LibVector4* previous = &translation;

    if (has_translation)
    {
        translation_delta.x = x - previous->x;
        translation_delta.y = y - previous->y;
        translation_delta.z = z - previous->z;
    }
    else
    {
        has_translation = 1;
    }

    transform_dirty = 1;
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
}

// TODO: The battle overlays only match when these three use the options of the library's own files. My guess is that they
// come from an object that was built with the library.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Copy the rotation and keep the rotation from the previous one.
 * @param value New rotation quaternion.
 */
inline void LibAnimationTarget::copy_orientation(const LibVector4* value)
{
    LibVector4* previous = &orientation;

    if (has_orientation)
    {
        orientation_delta = multiply_rotations(lib_quaternion_inverse(*reinterpret_cast<const FieldVec4B*>(previous)),
                                               *reinterpret_cast<const FieldVec4B*>(value));
    }
    else
    {
        has_orientation = 1;
    }

    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Copy the rotation and keep the rotation from the previous one.
 * @param value New rotation quaternion.
 */
inline void LibAnimationTarget::set_orientation(const LibVector4* value)
{
    LibVector4* previous = &orientation;

    if (has_orientation)
    {
        orientation_delta = multiply_rotations(lib_quaternion_inverse(*reinterpret_cast<const FieldVec4B*>(previous)),
                                               *reinterpret_cast<const FieldVec4B*>(value));
    }
    else
    {
        has_orientation = 1;
    }

    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Set the rotation and keep the rotation from the previous one.
 * @param x First quaternion component.
 * @param y Second quaternion component.
 * @param z Third quaternion component.
 * @param w Fourth quaternion component.
 */
inline void LibAnimationTarget::set_orientation_components(float x, float y, float z, float w)
{
    LibVector4* previous = &orientation;

    if (has_orientation)
    {
        orientation_delta = multiply_rotations(lib_quaternion_inverse(*reinterpret_cast<const FieldVec4B*>(previous)), FieldVec4B(x, y, z, w));
    }
    else
    {
        has_orientation = 1;
    }

    transform_dirty = 1;
    orientation.x = x;
    orientation.y = y;
    orientation.z = z;
    orientation.w = w;
}
#pragma pop

/**
 * @brief Copy the scale and keep its change from the previous scale.
 * @param value New scale.
 */
inline void LibAnimationTarget::copy_scale(const LibVector4* value)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = value->x - previous->x;
        scale_delta.y = value->y - previous->y;
        scale_delta.z = value->z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    copy_vector(&scale, value);
}

/**
 * @brief Copy the scale and keep its change from the previous scale.
 * @param value New scale.
 */
inline void LibAnimationTarget::set_scale_vector(const LibVector4* value)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = value->x - previous->x;
        scale_delta.y = value->y - previous->y;
        scale_delta.z = value->z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    copy_vector(&scale, value);
}

/**
 * @brief Set the scale's xyz and keep its change from the previous scale.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
inline void LibAnimationTarget::set_scale(float x, float y, float z)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = x - previous->x;
        scale_delta.y = y - previous->y;
        scale_delta.z = z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    scale.x = x;
    scale.y = y;
    scale.z = z;
}

#endif
