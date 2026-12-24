#ifndef SO3_OVERLAYS_1067_00_SHAPE_CHANNEL_H
#define SO3_OVERLAYS_1067_00_SHAPE_CHANNEL_H

#include "types.h"
#include "overlays/1067-00/map_object.h"

struct FieldBoxBounds;
struct FieldShapeResource;
struct FieldVec4A;
struct FieldVec4B;

/** Box with the sphere around it and its half size. */
struct FieldBoxBounds
{
    /**
     * @brief Copy the corners, the sphere and the half size.
     * @param other Box to copy.
     * @return This box.
     */
    FieldBoxBounds& operator=(const FieldBoxBounds& other);

    /**
     * @brief Set a box's corners, then derive the sphere around it and its half size.
     * @param min Minimum corner.
     * @param max Maximum corner.
     */
    void set_box(const FieldVec4A* min, const FieldVec4A* max);

    FieldVec4B min;
    FieldVec4B max;
    FieldVec4B sphere;
    FieldVec4B half_size;
};

/** Channel bounds: the box around the shape and the three spheres stacked inside it. */
struct FieldChannelVolume
{
    /**
     * @brief Copy the box and the spheres.
     * @param other Volume to copy.
     * @return This volume.
     */
    FieldChannelVolume& operator=(const FieldChannelVolume& other)
    {
        bounds = other.bounds;
        spheres[0] = other.spheres[0];
        spheres[1] = other.spheres[1];
        spheres[2] = other.spheres[2];
        return *this;
    }

    FieldBoxBounds bounds;
    FieldVec4B spheres[3];
};

/**
 * Shape channel with one built-in descriptor: three spheres stacked in the object's box, the collision body of a
 * shaped object. Vtable D_153570 in main data.
 */
class FieldBoundShapeChannel : public FieldShapeChannel
{
public:
    /** @brief Point the built-in shape at its data: one descriptor with three sphere records. */
    FieldBoundShapeChannel();

    virtual ~FieldBoundShapeChannel();

#ifdef SO3_FIELD_1070
    /** @brief Create the lines around the channel's shapes, then add one for each of the three spheres. */
    virtual void create_shape_lines();

    /** @brief Show the lines while their debug option is on, creating them first. */
    virtual void update_channel();
#else
    /** @brief Do nothing. */
    virtual void update_channel();
#endif

    /**
     * @brief Copy the source channel.
     * @param other Source channel.
     */
    virtual void copy_channel(FieldShapeChannel* other);

    /**
     * @brief Bind the built-in descriptor to the object's transform.
     * @param transform Transform the spheres move with.
     */
    virtual void bind_transform(void* transform);

    /**
     * @brief Return the built-in shape.
     * @return The shape.
     */
    virtual FieldShapeResource* get_shape();

#ifdef SO3_FIELD_1070
    /**
     * @brief Replace the lines around the channel's shapes with new ones, or create the default ones.
     * @param enabled Nonzero for new lines, zero for the default ones.
     */
    void set_shape_lines(u8 enabled);
#endif

    FieldChannelVolume volume;
    FieldShapeResource body_shape;
    FieldShapeAttributes body_data;
    FieldShapeDescriptor body_descriptor;
    FieldShapeRecord body_records[3];
};

#endif
