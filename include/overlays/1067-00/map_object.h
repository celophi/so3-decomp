#ifndef SO3_OVERLAYS_1067_00_MAP_OBJECT_H
#define SO3_OVERLAYS_1067_00_MAP_OBJECT_H

#include "types.h"
#include "overlays/lib/shape.h"
#include "overlays/1067-00/field_object.h"

struct FieldShapeResource;
class FieldBoundShapeChannel;
class FieldShapeChannel;
class LibTransform;
class LibShapeLines;

/**
 * @brief Fit three spheres in the channel shape's box, describe them as shape records, then store the sphere around
 *        all three.
 * @param channel Channel to update.
 */
void fit_channel_spheres(FieldBoundShapeChannel* channel);

class FieldVec4B;

/** Collision and trigger shapes of a FieldShapedObject, with vtable D_154D20 in main data. */
class FieldShapeChannel : public FieldShapeResource
{
public:
#ifdef SO3_FIELD_1070
    /** @brief Start without a bound transform. */
    FieldShapeChannel() : shape_lines(0), bound_transform(0)
    {
    }
#endif

    virtual ~FieldShapeChannel();

#ifdef SO3_FIELD_1070
    /** @brief Create the lines around the channel's shapes, hidden, and add them to the debug display. */
    virtual void create_shape_lines();
#else
    /** @brief Update the channel once a frame; the default does nothing. */
    virtual void update_channel();
#endif

    /**
     * @brief Copy the source channel.
     * @param other Source channel.
     */
    virtual void copy_channel(FieldShapeChannel* other);

#ifdef SO3_FIELD_1070
    /** @brief Update the channel once a frame. */
    virtual void update_channel();
#endif

    /**
     * @brief Return the shape to test.
     * @return The channel's shape.
     */
    virtual FieldShapeResource* get_shape();

    /**
     * @brief Bind the channel's shapes to the object's transform.
     * @param transform Transform to bind.
     */
    virtual void bind_transform(void* transform);

    /**
     * @brief Test the attached shape and its listed entries against two vectors.
     * @param query Two contiguous query vectors.
     * @return One when a predicate succeeds, otherwise zero.
     */
    s32 test_vectors(FieldVec4B* query);

    /**
     * @brief Test the attached shape and its listed entries against another resource.
     * @param other Resource storage supplying the other shape descriptors.
     * @return One when a predicate succeeds, otherwise zero.
     */
    s32 test_resource(FieldShapeResource* other);

#ifdef SO3_FIELD_1070
    LibShapeLines* shape_lines;
    LibTransform* bound_transform;
#endif
};

/**
 * FieldObject with a shape channel (collision and trigger shapes) and a collision radius and height, with vtable
 * D_151510 in main data. It sets FIELD_TYPE_SHAPED.
 */
class FieldShapedObject : public FieldObject
{
public:
    /** @brief Start with no shape resource or channel, a radius of 50 and a height of 180. */
    FieldShapedObject();

    /** @brief Delete the shape channel and destroy the object. */
    virtual ~FieldShapedObject();

    /** @brief Update the object and its shape channel. */
    virtual void update();

    /** @brief Re-apply the visibility settings, then build the shape channel if there is shape data but no channel. */
    virtual void restore_visibility();

    /**
     * @brief Load the 'CHAR' resource selected by its key.
     * @param key Resource key, or -1.
     * @return One on success, zero otherwise.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Unload the object, then drop its shape data and channel.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Copy the source object's scene and shape channel.
     * @param other FieldShapedObject to copy.
     * @return One on success, zero on failure.
     */
    virtual s32 copy_from(void* other);

    /** @brief Create the shape channel and bind it to the transform, shape data and scene. */
    virtual void bind_shape_channel();

    /**
     * @brief Allocate the shape channel.
     * @return Always one.
     */
    virtual s32 allocate_shape_channel();

    /**
     * @brief Store the shape resource and its 128-byte aligned data.
     * @param resource Shape resource.
     */
    virtual void set_shape_resource(void* resource);

    float radius;
    float height;
    FieldShapeChannel* shape_channel;
    void* shape_resource;
    void* shape_data;
    u8 unkB4[0xC];
};

#endif
