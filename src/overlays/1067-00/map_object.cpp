#include "include_asm.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/map_object.h"

void func_45B0E0(void*, void*, bool);

/** @brief Delete the optional channel and destroy the inherited field object. */
FieldShapedObject::~FieldShapedObject()
{
    if (shape_channel)
    {
        delete shape_channel;
        shape_channel = 0;
    }
}

/**
 * @brief Copy the source object's scene and shape channel, then bind the channel to the new transform.
 * @param other FieldShapedObject to copy.
 * @return One on success; zero if either copy fails.
 */
s32 FieldShapedObject::copy_from(void* other)
{
    if (!FieldObject::copy_from(other))
    {
        return 0;
    }

    FieldShapeChannel* channel = ((FieldShapedObject*)other)->shape_channel;

    if (channel)
    {
        if (!allocate_shape_channel())
        {
            return 0;
        }

        shape_channel->copy_channel(channel);
        shape_channel->bind_transform(transform);
    }

    return 1;
}

/**
 * @brief Default transform binding, which does nothing.
 * @param transform Unused.
 */
void FieldShapeChannel::bind_transform(void* transform)
{
}

/**
 * @brief Default copy handler.
 * @param other Unused source channel.
 */
void FieldShapeChannel::copy_channel(FieldShapeChannel* other)
{
}

/** @brief Re-apply the visibility settings, then build the shape channel if there is shape data but no channel yet. */
void FieldShapedObject::restore_visibility()
{
    FieldObject::restore_visibility();

    if (shape_data && !shape_channel)
    {
        bind_shape_channel();
    }
}

/** @brief Update the object and its shape channel. */
void FieldShapedObject::update()
{
    FieldObject::update();

    if (shape_channel)
    {
        shape_channel->update_channel();
    }
}

void FieldShapeChannel::update_channel()
{
}

/**
 * @brief Load the 'CHAR' resource selected by its key.
 * @param key Resource key, or -1.
 * @return One on success, zero otherwise.
 */
s32 FieldShapedObject::load_resource(s32 key)
{
    return FieldObject::load_resource(key) != 0;
}

/**
 * @brief Set the flag of a shape record of a shaped object's channel, when the object has shape data.
 * @param object FieldShapedObject, viewed through its shape channel and shape data.
 * @param record_id Record identifier.
 * @param enabled New flag value.
 */
void set_shape_record_flag(FieldCallbackState* object, void* record_id, u32 enabled)
{
    if (object->active)
    {
        func_45B0E0(object->target, record_id, enabled != 0);
    }
}

/**
 * @brief Unload the object, then drop its shape data and channel.
 * @param value Release mode; the release ring passes zero.
 */
void FieldShapedObject::unload(s32 value)
{
    FieldObject::unload(value);
    shape_data = 0;
    delete shape_channel;
    shape_channel = 0;
}

/** @brief Create the shape channel, bind it to the transform, shape data and scene, fit its spheres and take its size. */
void FieldShapedObject::bind_shape_channel()
{
    if (allocate_shape_channel())
    {
        FieldBoundShapeChannel* channel = static_cast<FieldBoundShapeChannel*>(shape_channel);
        channel->bind_transform(transform);
        func_0045B210(channel, shape_data);
        func_0045B110(channel, static_cast<LibScene*>(scene));
        fit_channel_spheres(channel);
        height = 2.0f * channel->volume.bounds.half_size.y;
        radius = channel->volume.spheres[0].w;
    }
}

/**
 * @brief Bind the built-in descriptor to the object's transform.
 * @param transform Transform the spheres move with.
 */
void FieldBoundShapeChannel::bind_transform(void* transform)
{
    body_descriptor.transform = static_cast<LibTransformOwner*>(transform);
}

/**
 * @brief Allocate the shape channel.
 * @return Always one.
 */
s32 FieldShapedObject::allocate_shape_channel()
{
    shape_channel = new (0) FieldBoundShapeChannel;
    return 1;
}

/**
 * @brief Store the shape resource and its 128-byte aligned data.
 * @param resource Shape resource.
 */
void FieldShapedObject::set_shape_resource(void* resource)
{
    shape_resource = resource;
    shape_data = (void*)(((u32)resource + 0x7F) & ~0x7F);
}

/** @brief Start with no shape resource or channel, a radius of 50 and a height of 180, and mark the object type. */
FieldShapedObject::FieldShapedObject()
{
    shape_resource = 0;
    shape_data = 0;
    shape_channel = 0;
    radius = 50.0f;
    height = 180.0f;
    type_flags |= FIELD_TYPE_SHAPED;
}
