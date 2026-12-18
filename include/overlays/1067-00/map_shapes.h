#ifndef SO3_OVERLAYS_1067_00_MAP_SHAPES_H
#define SO3_OVERLAYS_1067_00_MAP_SHAPES_H

#include "types.h"
#include "overlays/1067-00/rigid_body.h"

class FieldTransformAttachment;
class FieldShapeNode;
struct FieldClass1515D0;
class FieldShapeEntry;
class FieldMapShapeChannel;
struct FieldShapeData10;
struct FieldShapeOwner18;
struct FieldVec4A;
struct FieldVec4B;
class LibListObject;
struct LibUpdateList;

/**
 * @brief Find a camera entry for a shape node passing the position query.
 * @param object Shape list and resource owner.
 * @param query Query position.
 * @return Camera entry handle, or null.
 */
void* find_camera_entry(struct FieldMapShapeChannel* object, struct FieldVec4A* query);

/**
 * @brief Create specialized nodes for descriptors and mark their associated records.
 * @param object Receiver supplying shape data and the destination list.
 * @param shape First descriptor in the terminated array.
 */
void create_descriptor_nodes(struct FieldMapShapeChannel* object, struct FieldShapeOwner18* shape);

typedef struct FieldCbEntry { FieldCbLink link; u8 padC[0x62]; u16 kind; } FieldCbEntry;

class LibTransformOwner;

/** Shape node base identified by MAIN vtable D_1515B0. */
class FieldShapeNode : public FieldListObject
{
public:
    FieldShapeNode()
    {
    }

    virtual ~FieldShapeNode()
    {
    }

    /**
     * @brief Bind the descriptor, shape data and starting record index.
     * @param shape Descriptor associated with the node.
     * @param data Shape data supplying the records.
     * @param index Starting record index.
     */
    virtual void bind_shape_data(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index);

    /**
     * @brief Test a specialized node against a shape descriptor.
     * @param other Other descriptor to test.
     * @return Predicate status.
     */
    s32 test_node(FieldShapeOwner18* other);

    /**
     * @brief Test whether a point stands on or inside a shape node's cylinder.
     * @param query Point to test; w is set to 1 for a floor hit, 2 for a body hit, otherwise 0.
     * @return The node's transform for a floor hit, its parent for a body hit, otherwise null.
     */
    LibTransformOwner* is_point_in_cylinder(FieldVec4B* query);

    FieldShapeData10* unk14;
    FieldShapeOwner18* unk18;
    s32 unk1c;
};

/** 0x24-byte specialized shape node, identified by MAIN vtable D_1515E0. */
class FieldSpecializedShapeNode : public FieldShapeNode
{
public:
    /** @brief Initialize the optional associated list node. */
    FieldSpecializedShapeNode()
    {
        unk20 = 0;
    }

    virtual ~FieldSpecializedShapeNode();

    /**
     * @brief Bind shape data and find the transform's associated kind-seven node.
     * @param shape Descriptor associated with the node.
     * @param data Shape data supplying the records.
     * @param index Starting record index.
     */
    virtual void bind_shape_data(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index);

    LibListObject* unk20;
};

/** Shape node used for descriptors whose kind lies in the range 0x40-0x7E. */
class FieldRangeShapeNode : public FieldShapeNode
{
public:
    FieldRangeShapeNode()
    {
    }

    virtual ~FieldRangeShapeNode();
};

/** Matrix and plane shape node identified by MAIN vtable D_151600. */
class FieldPlaneShapeNode : public FieldShapeNode
{
public:
    FieldPlaneShapeNode()
    {
    }

    virtual ~FieldPlaneShapeNode();

    /**
     * @brief Bind the descriptor and compute its matrix and plane.
     * @param shape Associated shape descriptor.
     * @param data Shape data supplying the record.
     * @param index Record index.
     */
    virtual void bind_shape_data(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index);

    LibMatrix44Value unk20;
    FieldVec4A unk60;
};

/** Partial transform receiver with a parent transform link. */
struct FieldTransformParentLink20C
{
    u8 unk00[0x208];
    LibTransformOwner* unk208;
};

/** Transform attachment with two matrices and an optional owner. */
class FieldTransformAttachment : public FieldListObject
{
public:
    /** @brief Initialize an unattached object and its identity matrix. */
    FieldTransformAttachment()
    {
        unk14 = 0;
        unk70.set_identity();
        unk20 = 0;
    }

    /** @brief Detach the optional owner, then destroy the inherited node. */
    virtual ~FieldTransformAttachment();

    /** @brief Detach this node and enqueue it for deferred removal. */
    virtual void release();

    /** @brief Update both matrices from the attached transform. */
    virtual void update();

    LibTransformOwner* unk14;
    LibTransformOwner* unk18;
    FieldShapeOwner18* unk1c;
    FieldShapeEntry* unk20;
    u8 unk24[0xC];
    LibMatrix44Value unk30;
    LibMatrix44Value unk70;
};

/** A0-byte shape entry identified by MAIN vtable151620 and caller1FCD60. */
class FieldShapeEntry : public FieldListObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Required storage.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Start with a cleared shape, label and attachment. */
    FieldShapeEntry()
    {
        shape.unk08[0] = 3;
        shape.unk0b = 0;
        shape.unk0c = 0;
        shape.unk0e = -1;
        // TODO: Only FieldVec4B's by-value assignment gives the extra stack copy, so unk10 may really be one.
        reinterpret_cast<FieldVec4B&>(shape.unk10) = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        memset_guess(&label, 0, 0x14);
        unk80 = 0;
    }

    /** @brief Detach the optional attachment and destroy the inherited list node. */
    virtual ~FieldShapeEntry();

    u8 unk14[0xC];
    FieldShapeOwner18 shape;
    FieldShapeLabel label;
    u8 unk58[8];
    FieldShapeRecord20 record;
    FieldTransformAttachment* unk80;
    char unk84[17];
};

/** Attribute resource header followed by the shape data bound by the Lib loader. */
struct FieldShapeAttributeResource
{
    u32 tag;
    u8 unk04[0xC];
    FieldShapeData30 data;
};

class FieldListObject;
struct FieldContext26FF70;

/** Shape-resource and list owner identified by MAIN vtable D_151640. */
class FieldMapShapeChannel : public FieldShapeChannel, public FieldUpdateList
{
public:
    /** @brief Destroy all shape lists and the inherited resource storage. */
    virtual ~FieldMapShapeChannel();

    /** @brief Update the list at offset 0x88. */
    virtual void update_channel();

    /**
     * @brief Return this shape resource.
     * @return The inherited resource receiver.
     */
    virtual FieldClass1515D0* get_shape();

    /** @brief Delete all nodes in the inherited list. */
    virtual void release_nodes();

    /**
     * @brief Allocate a transform attachment and append it to the receiver's list.
     * @param shape Shape descriptor supplying the transform receiver.
     */
    void add_transform_attachment(FieldShapeOwner18* shape);

    /**
     * @brief Create nodes for range-kind descriptors and mark their records.
     * @param shape First descriptor in the terminated array.
     */
    void create_range_nodes(FieldShapeOwner18* shape);

    /**
     * @brief Create shape nodes for descriptors.
     * @param shape First descriptor in the terminated array.
     */
    void create_shape_nodes(FieldShapeOwner18* shape);

    /**
     * @brief Create shape nodes and optional animation attachments.
     * @param context Optional animation context.
     */
    void create_shape_nodes_with_animation(FieldContext26FF70* context);

    /**
     * @brief Refresh the named transforms of the attached shape entries.
     */
    void refresh_named_transforms();

    /**
     * @brief Move source nodes into the inherited shape list.
     * @param source Source list.
     */
    void move_source_nodes(LibUpdateList* source);

    /**
     * @brief Detach and delete an optional shape node.
     * @param node Node to remove, or null.
     */
    void delete_shape_node(FieldListObject* node);

    FieldUpdateList unk88;
    FieldUpdateList unk100;
    FieldUpdateList unk178;
    FieldUpdateList unk1f0;
};

#endif
