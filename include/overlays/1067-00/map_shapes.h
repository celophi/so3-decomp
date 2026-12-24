#ifndef SO3_OVERLAYS_1067_00_MAP_SHAPES_H
#define SO3_OVERLAYS_1067_00_MAP_SHAPES_H

#include "types.h"
#include "overlays/1067-00/rigid_body.h"

class FieldTransformAttachment;
class FieldShapeNode;
struct FieldShapeResource;
class FieldShapeEntry;
class FieldMapShapeChannel;
struct FieldShapeHeader;
struct FieldShapeDescriptor;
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
 * @brief Create a water node for each kind 1 descriptor in a shape tree and mark its records for testing every
 *        third frame.
 * @param object Map shape channel receiving the nodes.
 * @param shape First descriptor in the terminated array.
 */
void create_water_nodes(struct FieldMapShapeChannel* object, struct FieldShapeDescriptor* shape);

class LibTransformOwner;
class LibWaterGrid;

/** Node for one map shape descriptor and its run of records, identified by MAIN vtable D_1515B0. */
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
    virtual void bind_shape_data(FieldShapeDescriptor* shape, FieldShapeHeader* data, s32 index);

    /**
     * @brief Test a specialized node against a shape descriptor.
     * @param other Other descriptor to test.
     * @return Predicate status.
     */
    s32 test_node(FieldShapeDescriptor* other);

    /**
     * @brief Test whether a point stands on or inside a shape node's cylinder.
     * @param query Point to test; w is set to 1 for a floor hit, 2 for a body hit, otherwise 0.
     * @return The node's transform for a floor hit, its parent for a body hit, otherwise null.
     */
    LibTransformOwner* is_point_in_cylinder(FieldVec4B* query);

    FieldShapeHeader* shape_data;
    FieldShapeDescriptor* descriptor;
    s32 record_index;
};

/**
 * Node for a water shape (a kind 1 descriptor) and the water grid model under its transform; rigid bodies float on
 * it. MAIN vtable D_1515E0.
 */
class FieldWaterShapeNode : public FieldShapeNode
{
public:
    /** @brief Start with no water grid. */
    FieldWaterShapeNode()
    {
        water_grid = 0;
    }

    virtual ~FieldWaterShapeNode();

    /**
     * @brief Bind shape data and find the water grid among the model's children (object kind 7).
     * @param shape Descriptor associated with the node.
     * @param data Shape data supplying the records.
     * @param index Starting record index.
     */
    virtual void bind_shape_data(FieldShapeDescriptor* shape, FieldShapeHeader* data, s32 index);

    LibWaterGrid* water_grid;
};

/** Camera zone: node for a descriptor of kind 0x40 + n, which selects the scene's camera "Camera" n + 1. */
class FieldCameraZoneNode : public FieldShapeNode
{
public:
    FieldCameraZoneNode()
    {
    }

    virtual ~FieldCameraZoneNode();
};

/** Mirror node: the mirror's plane and the matrix that reflects through it, identified by MAIN vtable D_151600. */
class FieldPlaneShapeNode : public FieldShapeNode
{
public:
    FieldPlaneShapeNode()
    {
    }

    virtual ~FieldPlaneShapeNode();

    /**
     * @brief Bind the descriptor and compute its plane and mirror matrix.
     * @param shape Associated shape descriptor.
     * @param data Shape data supplying the record.
     * @param index Record index.
     */
    virtual void bind_shape_data(FieldShapeDescriptor* shape, FieldShapeHeader* data, s32 index);

    /**
     * @brief Mirror a point in the node's plane.
     * @param point Point to mirror.
     * @return The mirrored point, with w = 1.
     */
    FieldVec4B mirror_point(const FieldVec4A& point) const;

    LibMatrix44Value mirror_matrix;
    FieldVec4A plane;
};

/**
 * Follows the animated transform that moves a shape descriptor: keeps the transform's matrix from the last update
 * and the motion since then, so points standing on the shape can be carried along.
 */
class FieldTransformAttachment : public FieldListObject
{
public:
    /** @brief Initialize an unattached object and its identity matrix. */
    FieldTransformAttachment()
    {
        shape_transform = 0;
        motion_matrix.set_identity();
        entry = 0;
    }

    /** @brief Detach the optional owner, then destroy the inherited node. */
    virtual ~FieldTransformAttachment();

    /** @brief Detach this node and enqueue it for deferred removal. */
    virtual void release();

    /** @brief Store the motion since the last update and the transform's current matrix. */
    virtual void update();

    LibTransformOwner* shape_transform;
    LibTransformOwner* animated_transform;
    FieldShapeDescriptor* descriptor;
    FieldShapeEntry* entry;
    u8 unk24[0xC];
    LibMatrix44Value previous_matrix;
    LibMatrix44Value motion_matrix;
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
        shape.shape_masks[0] = 3;
        shape.kind = 0;
        shape.entry_index = 0;
        shape.record_index = -1;
        // TODO: Only FieldVec4B's by-value assignment gives the extra stack copy, so unk10 may really be one.
        reinterpret_cast<FieldVec4B&>(shape.bounding_sphere) = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        memset(&label, 0, 0x14);
        attachment = 0;
    }

    /** @brief Detach the optional attachment and destroy the inherited list node. */
    virtual ~FieldShapeEntry();

    u8 unk14[0xC];
    FieldShapeDescriptor shape;
    FieldShapeLabel label;
    u8 unk58[8];
    FieldShapeRecord record;
    FieldTransformAttachment* attachment;
    char transform_name[17];
};

/** Attribute resource header followed by the shape data bound by the Lib loader. */
struct FieldShapeAttributeResource
{
    u32 tag;
    u8 unk04[0xC];
    FieldShapeAttributes data;
};

class FieldListObject;
class FieldMapAnimationList;

/** Shape-resource and list owner identified by MAIN vtable D_151640. */
class FieldMapShapeChannel : public FieldShapeChannel, public FieldUpdateList
{
public:
    /** @brief Destroy all shape lists and the inherited resource storage. */
    virtual ~FieldMapShapeChannel();

#ifdef SO3_FIELD_1070
    /** @brief Update the transform attachments, then show or create the shape lines and update them. */
    virtual void update_channel();
#else
    /** @brief Update the transform attachments. */
    virtual void update_channel();
#endif

    /**
     * @brief Return this shape resource.
     * @return The inherited resource receiver.
     */
    virtual FieldShapeResource* get_shape();

    /** @brief Delete all nodes in the inherited list. */
    virtual void release_nodes();

    /**
     * @brief Allocate a transform attachment and append it to the receiver's list.
     * @param shape Shape descriptor supplying the transform receiver.
     */
    void add_transform_attachment(FieldShapeDescriptor* shape);

    /**
     * @brief Create camera zone nodes for descriptors of the camera kinds and mark their records.
     * @param shape First descriptor in the terminated array.
     */
    void create_range_nodes(FieldShapeDescriptor* shape);

    /**
     * @brief Create mirror nodes for the records of mirror descriptors.
     * @param shape First descriptor in the terminated array.
     */
    void create_shape_nodes(FieldShapeDescriptor* shape);

    /**
     * @brief Create the mirror, camera zone and kind-1 nodes, and the attachments for animated descriptors.
     * @param context Optional animation context.
     */
    void create_shape_nodes_with_animation(FieldMapAnimationList* context);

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

    /**
     * @brief Test the shape entries with a temporary borrowed attribute resource.
     * @param query Input passed to the shape predicate.
     * @return One when a shape passes the predicate, otherwise zero.
     */
    s32 test_with_borrowed_attributes(void* query);

    FieldUpdateList attachments;
    FieldUpdateList mirror_nodes;
    FieldUpdateList camera_zone_nodes;
    FieldUpdateList water_nodes;
};

#endif
