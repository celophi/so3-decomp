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
 * @brief Copy the inherited resource and optional channel, then bind its context.
 * @param other Source actor using the same channel protocol.
 * @return One on success; zero if either initialization fails.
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
 * @brief Default context handler.
 * @param context Unused context pointer.
 */
void FieldShapeChannel::bind_transform(void* context)
{
}

/**
 * @brief Default copy handler.
 * @param other Unused source channel.
 */
void FieldShapeChannel::copy_channel(FieldShapeChannel* other)
{
}

/** @brief Re-apply the inherited enable state, then load the channel if the resource is set but has none yet. */
void FieldShapedObject::restore_visibility()
{
    FieldObject::restore_visibility();

    if (shape_data && !shape_channel)
    {
        bind_shape_channel();
    }
}

/** @brief Update the inherited object and optional channel. */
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
 * @brief Load the selected actor resource.
 * @param key Resource key, or -1.
 * @return One on success, zero otherwise.
 */
s32 FieldShapedObject::load_resource(s32 key)
{
    return FieldObject::load_resource(key) != 0;
}

void func_0020BDD0(FieldCallbackState* object, void* context, u32 enabled)
{
    if (object->active)
    {
        func_45B0E0(object->target, context, enabled != 0);
    }
}

/**
 * @brief Clear the inherited resource, aligned payload pointer, and optional channel.
 * @param value Release mode; the release ring passes zero.
 */
void FieldShapedObject::unload(s32 value)
{
    FieldObject::unload(value);
    shape_data = 0;
    delete shape_channel;
    shape_channel = 0;
}

/** @brief Create the channel and bind it to the actor's context, resource and scene, then take its sizes. */
void FieldShapedObject::bind_shape_channel()
{
    if (allocate_shape_channel())
    {
        FieldBoundShapeChannel* channel = static_cast<FieldBoundShapeChannel*>(shape_channel);
        channel->bind_transform(transform);
        func_0045B210(channel, shape_data);
        func_0045B110(channel, static_cast<LibScene*>(scene));
        func_0024C6E0(channel);
        height = 2.0f * channel->volume.bounds.half_size.y;
        radius = channel->volume.spheres[0].w;
    }
}

/**
 * @brief Store the channel context.
 * @param context Context pointer.
 */
void FieldBoundShapeChannel::bind_transform(void* context)
{
    unkC4 = context;
}

/**
 * @brief Allocate the optional channel.
 * @return Always one.
 */
s32 FieldShapedObject::allocate_shape_channel()
{
    shape_channel = new (0) FieldBoundShapeChannel;
    return 1;
}

/**
 * @brief Store the resource pointer and its aligned payload address.
 * @param resource Resource address.
 */
void FieldShapedObject::set_shape_resource(void* resource)
{
    shape_resource = resource;
    shape_data = (void*)(((u32)resource + 0x7F) & ~0x7F);
}

/** @brief Clear the optional channel, set defaults 50 and 180, and set type bit one. */
FieldShapedObject::FieldShapedObject()
{
    shape_resource = 0;
    shape_data = 0;
    shape_channel = 0;
    radius = 50.0f;
    height = 180.0f;
    type_flags |= 0x1;
}
