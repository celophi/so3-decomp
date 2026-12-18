#ifndef SO3_OVERLAYS_1067_00_MAP_OBJECT_H
#define SO3_OVERLAYS_1067_00_MAP_OBJECT_H

#include "types.h"
#include "overlays/lib/shape.h"
#include "overlays/1067-00/field_object.h"

struct FieldClass1515D0;
class FieldBoundShapeChannel;
class FieldShapeChannel;

void func_0024C6E0(FieldBoundShapeChannel* channel);

class FieldVec4B;

/** Partial FieldClass1515D0 with four more virtual slots, with vtable D_154D20 in main data. */
class FieldShapeChannel : public FieldClass1515D0
{
public:
    virtual ~FieldShapeChannel();

    /** @brief Virtual handler slot 1. */
    virtual void update_channel();

    /**
     * @brief Copy the source channel.
     * @param other Source channel.
     */
    virtual void copy_channel(FieldShapeChannel* other);

    /**
     * @brief Return the FieldClass1515D0 part to use.
     * @return This object.
     */
    virtual FieldClass1515D0* get_shape();

    /**
     * @brief Bind the channel context.
     * @param context Context pointer.
     */
    virtual void bind_transform(void* context);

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
    s32 test_resource(FieldClass1515D0* other);
};

/**
 * Partial FieldObject with three more virtual slots, with vtable D_151510
 * in main data. Its constructor (func_0020BF70) sets type bit 0x1 in unk78.
 * Overrides of earlier slots are not declared yet.
 */
class FieldShapedObject : public FieldObject
{
public:
    /** @brief Clear the optional channel and set the default scalar values. */
    FieldShapedObject();

    /** @brief Delete the optional channel and destroy the inherited actor. */
    virtual ~FieldShapedObject();

    /** @brief Update the actor. */
    virtual void update();

    /** @brief Update the actor state. */
    virtual void restore_visibility();

    /**
     * @brief Load the actor resource selected by its key.
     * @param key Resource key, or -1.
     * @return One on success, zero otherwise.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Reset the attached channel.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Test or update the actor using another object.
     * @param other Other object.
     * @return Status result.
     */
    virtual s32 copy_from(void* other);

    /** @brief Run the actor handler. */
    virtual void bind_shape_channel();

    /**
     * @brief Allocate the optional channel.
     * @return Always one.
     */
    virtual s32 allocate_shape_channel();

    /**
     * @brief Store the resource and its 128-byte aligned payload pointer.
     * @param resource Resource address.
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
