#ifndef SO3_OVERLAYS_LIB_SHAPE_H
#define SO3_OVERLAYS_LIB_SHAPE_H

#include "types.h"
#include "overlays/lib/scene.h"

class FieldShapeResource;
struct FieldShapeDescriptor;
struct FieldShapeRecord;
class LibTransformOwner;
class LibTransform;
class LibMatrix44Value;

#define LIB_SHAPE_ATTRIBUTE_MAGIC 0x415452
#define LIB_SHAPE_DATA_BOUND 0x80
#define LIB_SHAPE_NAME_LENGTH 16
#define LIB_SHAPE_KIND_BOX 0
#define LIB_SHAPE_KIND_SPHERE 1

#define LIB_FLOAT_INFINITY (1.0f / 0.0f)

/** What the last successful shape test was. */
enum LibShapeTestKind
{
    LIB_SHAPE_TEST_SHAPES = 0,
    LIB_SHAPE_TEST_BOX = 1,
    LIB_SHAPE_TEST_SPHERE = 2,
    LIB_SHAPE_TEST_RAY = 3,
    LIB_SHAPE_TEST_POINT = 4,
    LIB_SHAPE_TEST_SEGMENT = 5
};

/**
 * Result of the last successful shape test: its kind, the shapes, records and transforms that met, and the probe
 * that was tested (box, sphere, ray, point or segment).
 */
struct LibShapeTestResult
{
    u32 test_kind;
    FieldShapeDescriptor* owner;
    FieldShapeDescriptor* other_owner;
    FieldShapeRecord* record;
    FieldShapeRecord* other_record;
    LibTransform* transform;
    LibTransform* other_transform;
    const void* test_box;
    const void* test_sphere;
    const void* test_ray;
    const void* test_point;
    const void* segment_start;
    const void* segment_end;
};

/** Last result selected by the Lib shape predicates. */
extern LibShapeTestResult g_last_shape_test;

/**
 * @brief Test a shape descriptor against a position query.
 * @param shape Descriptor supplying the transform and shape record index.
 * @param query Query position.
 * @return Predicate status.
 */
s32 shape_hits_point(FieldShapeDescriptor* shape, const LibVector4* query);

/**
 * @brief Publish the two bound shape record arrays for subsequent predicates.
 * @param first First shape resource storage.
 * @param second Second shape resource storage.
 */
void set_shape_test_records(void* first, void* second);

/**
 * @brief Test a segment against a shape, its records and its children, recording the first record it touches.
 *
 * The shape's bounding sphere is checked first, with the shape's transform in vf1-vf5. The caller's vf1-vf5 come
 * back only when nothing is hit.
 * @param shape Shape to test.
 * @param start Aligned segment start.
 * @param end Aligned segment end.
 * @return One when the segment touches a record, otherwise zero.
 */
bool shape_hits_segment(FieldShapeDescriptor* shape, const LibVector4* start, const LibVector4* end);

/**
 * @brief Clip a ray's fraction interval against one slab plane.
 * @param near_fraction Entry fraction, raised when the plane cuts the start of the interval.
 * @param far_fraction Exit fraction, lowered when the plane cuts the end of the interval.
 * @param direction Ray direction along the slab axis.
 * @param distance Signed distance from the ray start to the plane along the axis.
 * @return One while the interval is not empty, otherwise zero.
 */
s32 clip_ray_to_slab(float* near_fraction, float* far_fraction, float direction, float distance);

/**
 * @brief Bind shape data: turn its offsets into pointers once and look up each shape's transform by name.
 * @param storage Shape resource storage.
 * @param manager Entry table searched for the shape names.
 */
void bind_shape_transforms(FieldShapeResource* storage, LibScene* manager);

/**
 * @brief Bind shape storage to a resource, freeing the previous one unless it was borrowed, and find its attribute
 *        chunk.
 * @param storage Shape resource storage.
 * @param resource Resource chunks; the storage borrows them.
 * @return One when an attribute chunk was found, otherwise zero.
 */
s32 bind_shape_resource(FieldShapeResource* storage, void* resource);

/**
 * @brief Return one child of a shape.
 * @param shape Shape descriptor.
 * @param index Child index.
 * @return The child, or null when the shape has fewer children.
 */
FieldShapeDescriptor* shape_child(FieldShapeDescriptor* shape, s32 index);

/**
 * @brief Count the children of a shape.
 * @param shape Shape descriptor.
 * @return Number of child shapes.
 */
s32 count_shape_children(FieldShapeDescriptor* shape);

/**
 * @brief Test a ray against a shape, its records and its children, recording the first record it passes through.
 *
 * The shape's bounding sphere is checked first, with the shape's transform in vf1-vf5. The caller's vf1-vf5 come
 * back only when nothing is hit.
 * @param shape Shape to test.
 * @param ray Aligned ray: origin, then direction.
 * @return One when the ray passes through a record, otherwise zero.
 */
s32 shape_hits_ray(FieldShapeDescriptor* shape, const LibVector4* ray);

/**
 * @brief Test whether the line between two points crosses one of an object's collision shapes.
 * @param object Object whose first word points at its collision data.
 * @param start Aligned start of the line.
 * @param end Aligned end of the line.
 * @return True when it hits a shape.
 */
bool collision_hits_segment(void* object, void* start, void* end);

/**
 * @brief Test whether a ray crosses one of an object's collision shapes.
 * @param object Object whose first word points at its collision data.
 * @param ray Aligned ray: origin, then direction.
 * @return One when it hits a shape, otherwise zero.
 */
s32 collision_hits_ray(void* object, void* ray);

/**
 * @brief Test whether a sphere touches one of an object's collision shapes.
 * @param object Object whose first word points at its collision data.
 * @param sphere Aligned sphere.
 * @param matrix Matrix that moves the sphere.
 * @param scale Scale of the sphere.
 * @return One when it touches a shape, otherwise zero.
 */
s32 collision_hits_sphere(void* object, const LibVector4* sphere, const void* matrix, float scale);

/**
 * @brief Test whether a box touches one of an object's collision shapes.
 * @param object Object whose first word points at its collision data.
 * @param box Aligned box block: its centre at index 2, its half extents at index 3.
 * @param matrix Matrix that moves the box.
 * @param inverse Inverse of that matrix.
 * @param scale Scale of the box.
 * @return One when it touches a shape, otherwise zero.
 */
s32 collision_hits_box(void* object, const LibVector4* box, const void* matrix, const void* inverse, float scale);

/** Shape mask a shape test checks against each shape's mask bytes. */
extern u8 g_shape_test_mask;

/** Shape mask of the second shape in a two-shape test. */
extern u8 g_second_shape_test_mask;

/** Current shape record selected by a shape test. */
extern struct FieldShapeRecord* g_shape_test_records;

/** Shape record of the other descriptor in a two-descriptor test. */
extern struct FieldShapeRecord* g_second_shape_test_records;

/** Transform of the shape a record test runs in. */
extern LibTransform* g_shape_test_transform;

/** Transform of the second shape in a two-shape test. */
extern LibTransform* g_second_shape_test_transform;

/**
 * @brief Test whether two collision records touch; boxes are tested in their owners' transform space.
 * @param first First record, moved by vf1-vf4 and scaled by vf9.x.
 * @param second Second record, moved by vf5-vf8 and scaled by vf9.y.
 * @return Whether both records are enabled and touch.
 */
bool records_touch(FieldShapeRecord* first, FieldShapeRecord* second);

/**
 * @brief Test whether a sphere touches a collision record; boxes are tested in the camera transform's space.
 * @param shape Record to test.
 * @param sphere Aligned sphere, moved by vf5-vf8 and scaled by vf9.y.
 * @param matrix Matrix already in vf5-vf8; unused.
 * @return Whether the record is enabled and touches the sphere.
 */
bool sphere_hits_record(FieldShapeRecord* shape, const LibVector4* sphere, const void* matrix);

#ifdef SO3_FIELD_1070
/**
 * @brief Test whether a ray passes through a collision record.
 * @param shape Record to test.
 * @param ray Aligned ray: origin, then direction.
 * @return Whether the ray passes through the record.
 */
s32 ray_hits_record(FieldShapeRecord* shape, const LibVector4* ray);
#endif

/**
 * @brief Bring a shape transform's matrices up to date and copy out its transpose and inverse.
 * @param transform Shape transform.
 * @param transposed Receives the transpose of the base matrix.
 * @param inverse Receives the inverse matrix.
 * @return The transform's largest axis scale.
 */
float shape_transform_matrices(LibTransform* transform, LibMatrix44Value* transposed, LibMatrix44Value* inverse);

/**
 * @brief Test a sphere against a shape, its records and its children, recording the first record it touches.
 *
 * The shape's bounding sphere is checked first, with the shape's transform in vf1-vf4 and the sphere's matrix in
 * vf5-vf8. The caller's vf1-vf9 come back only when nothing is hit.
 * @param shape Shape to test.
 * @param sphere Aligned sphere: centre in xyz, radius in w.
 * @param matrix Aligned matrix that moves the sphere.
 * @param scale Scale of the sphere's radius.
 * @return One when a record touches the sphere, otherwise zero.
 */
s32 shape_hits_sphere(FieldShapeDescriptor* shape, const LibVector4* sphere, const void* matrix, float scale);

/**
 * @brief Run shapes_touch on the objects referenced by the first words of two objects.
 *
 * The word at offset 0xC of each referenced object is stored in a global first.
 * @param object Object whose first word refers to the first tested object.
 * @param other Object whose first word refers to the second tested object.
 * @return The shapes_touch result.
 */
s32 collisions_touch(void* object, void* other);

/**
 * @brief Test two shape descriptors.
 * @param first First shape descriptor.
 * @param second Second shape descriptor.
 * @return One when the shape test succeeds, otherwise zero.
 */
s32 shapes_touch(FieldShapeDescriptor* first, FieldShapeDescriptor* second);

/** @brief Reset D_0050CAF0 to the identity matrix. */
void reset_shape_test_matrix();

/** Flags and identifier of a FieldShapeRecord, at its offset 0xC. */
struct FieldShapeRecordInfo
{
    u8 shape_type : 4;
    u8 every_third_frame : 1;
    u8 is_last : 1;
    u8 unk00_6 : 1;
    u16 unk00_7_15 : 9;
    u16 id;
};

struct LibVector4;

/**
 * 32-byte shape record. The first 16 bytes are read as a FieldVec4B of half
 * extents, so the flag byte at offset 0xC overlaps its fourth component.
 */
struct FieldShapeRecord
{
    /**
     * @brief Test whether a point lies inside a collision shape; boxes are tested in the camera transform's space.
     * @param point Aligned point to test.
     * @return Whether the shape is enabled and contains the point.
     */
    bool contains_point(const LibVector4* point);

    float half_x;
    float half_y;
    float half_z;
    FieldShapeRecordInfo info;
    FieldVec4A centre;
};

struct LibVector4;

/**
 * Node of a shape tree: its first child, its transform, the masks shape tests check, its kind, its name entry and
 * record indices and its bounding sphere. The nodes follow the FieldShapeAttributes header.
 */
struct FieldShapeDescriptor
{
    /**
     * @brief Test a box against a shape, its records and its children, recording the first record it touches.
     *
     * The shape's bounding sphere is checked against the box's first, with the shape's transform in vf1-vf4 and the
     * box's matrix in vf5-vf8. The caller's vf1-vf9 come back only when nothing is hit.
     * @param box Aligned box block: its bounding sphere (centred on the box) at index 2, its half extents at index 3.
     * @param matrix Aligned matrix that moves the box.
     * @param inverse Aligned inverse of the box's matrix.
     * @param scale Scale of the box.
     * @return One when a record touches the box, otherwise zero.
     */
    s32 func_0045D5C0(const LibVector4* box, const void* matrix, const void* inverse, float scale);

    /**
     * @brief Load two shapes' matrices into vf1-vf4 and vf5-vf8 and their largest axis scales into vf9.
     * @param second Second shape.
     */
    void load_shape_pair(FieldShapeDescriptor* second);

    FieldShapeDescriptor* children;
    LibTransformOwner* transform;
    u8 shape_masks[2];
    u8 flags;
    u8 kind;
    s16 entry_index;
    s16 record_index;
    FieldVec4A bounding_sphere;

    /**
     * @brief Test whether this is the last shape of its sibling run.
     * @return True for the last sibling.
     */
    bool is_last() const
    {
        if (flags & 0x20)
        {
            return true;
        }

        return false;
    }
};

/** Shape name, not terminated when it uses all LIB_SHAPE_NAME_LENGTH characters. */
struct FieldShapeName
{
    char text[LIB_SHAPE_NAME_LENGTH];
};

/** Name table entry of a shape tree. */
struct FieldShapeNameEntry
{
    u32 unk00;
    FieldShapeName name;
};

/** Shape data header: the name entry array and the shape-record array, offsets until the data is bound. */
struct FieldShapeHeader
{
    u8 unk00;
    u8 flags;
    s16 shape_count;
    s16 unk04;
    u8 unk06[2];
    FieldShapeNameEntry* entries;
    FieldShapeRecord* records;
};

/** Fixed attribute payload header; the shape descriptors follow it. */
struct FieldShapeAttributes
{
    FieldShapeHeader prefix;
    FieldVec4B min;
    FieldVec4B max;
};

/**
 * Partial 16-byte class with vtable D_1515D0 in main data. Its vtable pointer
 * follows its data at offset 0xC.
 */
class FieldShapeResource
{
public:
    /**
     * @brief Find a record of the shape with the given name in bound shape data.
     * @param name Shape name, compared over sixteen characters.
     * @param offset Record offset from the shape's first record.
     * @return The record, or null when the data is not bound, no shape has the name or the shape has no records.
     */
    FieldShapeRecord* func_0045AE10(const char* name, s32 offset);

    /**
     * @brief Set the flag of the record with the given identifier, searching a sibling run of shapes and their children.
     * @param shape First shape of the sibling run.
     * @param id Record identifier.
     * @param flag New flag value.
     */
    void func_0045AF10(FieldShapeDescriptor* shape, u16 id, s32 flag);

    /**
     * @brief Set the every-third-frame flag of the record with the given identifier anywhere in the shape data.
     * @param id Record identifier.
     * @param flag New flag value.
     */
    void set_record_every_third_frame(s32 id, s32 flag);

    /** @brief Initialize empty owned resource storage. */
    FieldShapeResource()
    {
        borrowed = 0;
        buffer = 0;
        data = 0;
    }

    FieldShapeAttributes* data;
    void* buffer;
    u8 borrowed;
    u8 unk09[3];

    /** @brief Release the buffer when this object owns its storage. */
    virtual ~FieldShapeResource()
    {
        if (!borrowed)
        {
            ::operator delete(buffer);
        }
    }
};

/**
 * @brief Work out where the last recorded hit touched.
 *
 * Ray hits are clipped again and segment hits use the recorded fractions; other hits take, on each axis, the middle
 * of the overlap between the two shapes' moved boxes.
 * @param points Receives the contact points.
 * @return How many points were stored.
 */
s32 shape_hit_contact_points(LibVector4* points);

#endif
