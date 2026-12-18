#ifndef SO3_OVERLAYS_1067_00_SHAPE_CHANNEL_H
#define SO3_OVERLAYS_1067_00_SHAPE_CHANNEL_H

#include "types.h"
#include "overlays/1067-00/map_object.h"

struct FieldBounds40;
struct FieldClass1515D0;
struct FieldVec4A;
struct FieldVec4B;

/** Box with the sphere around it and its half size. */
struct FieldBounds40
{
    /**
     * @brief Copy the corners, the sphere and the half size.
     * @param other Box to copy.
     * @return This box.
     */
    FieldBounds40& operator=(const FieldBounds40& other);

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

    FieldBounds40 bounds;
    FieldVec4B spheres[3];
};

/**
 * Partial 0x140-byte FieldShapeChannel with vtable D_153570 in main data and a
 * FieldClass1515D0 member at offset 0x80. Its constructor is func_0024CB40.
 */
class FieldBoundShapeChannel : public FieldShapeChannel
{
public:
    /** @brief Set up the embedded single-shape data. */
    FieldBoundShapeChannel();

    virtual ~FieldBoundShapeChannel();

    /** @brief Do nothing. */
    virtual void update_channel();

    /**
     * @brief Copy the source channel.
     * @param other Source channel.
     */
    virtual void copy_channel(FieldShapeChannel* other);

    /**
     * @brief Store the channel context.
     * @param context Context pointer.
     */
    virtual void bind_transform(void* context);

    /**
     * @brief Return the FieldClass1515D0 member at offset 0x80.
     * @return The member.
     */
    virtual FieldClass1515D0* get_shape();

    FieldChannelVolume volume;
    FieldClass1515D0 unk80;
    FieldShapeData30 unk90;
    u32 unkC0;
    void* unkC4;
    u8 unkC8;
    u8 unkC9;
    u8 unkCA;
    u8 unkCB;
    s16 unkCC;
    s16 unkCE;
    FieldVec4A unkD0;
    FieldShapeRecord20 unke0[3];
};

#endif
