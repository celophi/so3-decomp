#ifndef SO3_OVERLAYS_LIB_SHAPE_H
#define SO3_OVERLAYS_LIB_SHAPE_H

#include "types.h"
#include "overlays/lib/scene.h"

#ifdef __cplusplus
class FieldClass1515D0;
struct FieldShapeOwner18;
struct FieldShapeRecord20;
class LibTransformOwner;
class LibTransform;
class LibMatrix44Value;
#else
typedef struct FieldClass1515D0 FieldClass1515D0;
typedef struct FieldShapeOwner18 FieldShapeOwner18;
typedef struct FieldShapeRecord20 FieldShapeRecord20;
typedef struct LibTransformOwner LibTransformOwner;
typedef struct LibTransform LibTransform;
typedef struct LibMatrix44Value LibMatrix44Value;
#endif

#define LIB_SHAPE_ATTRIBUTE_MAGIC 0x415452
#define LIB_SHAPE_DATA_BOUND 0x80
#define LIB_SHAPE_NAME_LENGTH 16
#define LIB_SHAPE_KIND_BOX 0
#define LIB_SHAPE_KIND_SPHERE 1

#define LIB_FLOAT_INFINITY (1.0f / 0.0f)

/** Partial result selected by Lib shape predicates. */
typedef struct LibShapeTestResult1C
{
    u32 unk00;
    void* unk04;
    void* unk08;
    void* unk0c;
    void* unk10;
    struct LibTransformOwner* unk14;
    struct LibTransformOwner* unk18;
    const void* unk1c;
    const void* unk20;
    const void* unk24;
    const void* unk28;
    const void* unk2c;
    const void* unk30;
} LibShapeTestResult1C;

#ifdef __cplusplus
extern "C" {
#endif

/** Last result selected by the Lib shape predicates. */
extern LibShapeTestResult1C D_0050CB30;

/**
 * @brief Test a shape descriptor against a position query.
 * @param shape Descriptor supplying the transform and shape record index.
 * @param query Query position.
 * @return Predicate status.
 */
s32 func_0045BFB0(FieldShapeOwner18* shape, const LibVector4* query);

/**
 * @brief Test whether a sphere, moved by vf1-vf4 or vf5-vf8, overlaps a box moved by a matrix.
 * @param centre Box centre.
 * @param half_extents Aligned half extents in xyz.
 * @param sphere Aligned sphere: centre in xyz, radius in w.
 * @param second Non-zero to move the sphere by vf5-vf8 and scale it by vf9.y rather than vf1-vf4 and vf9.x.
 * @param matrix Aligned matrix that moves the sphere into the box's space.
 * @return Whether they overlap.
 */
bool func_0045E240(const LibVector4* centre, const void* half_extents, const LibVector4* sphere, s32 second,
                  const void* matrix);

/**
 * @brief Test whether two boxes, moved by the matrices in vf1-vf4 and vf5-vf8, overlap.
 * @param first_centre First box centre.
 * @param first_half_extents Aligned half extents of the first box in xyz.
 * @param second_centre Second box centre.
 * @param second_half_extents Aligned half extents of the second box in xyz.
 * @return Whether they overlap.
 */
bool func_0045E400(const LibVector4* first_centre, const void* first_half_extents, const LibVector4* second_centre,
                   const void* second_half_extents);

/**
 * @brief Test whether two spheres, moved by the matrices in vf1-vf4 and vf5-vf8 and scaled by vf9.x and vf9.y, touch.
 * @param first First sphere: centre in xyz, radius in w.
 * @param second Second sphere.
 * @return Whether they overlap or touch.
 */
bool func_0045E980(const LibVector4* first, const LibVector4* second);

/**
 * @brief Publish the two bound shape record arrays for subsequent predicates.
 * @param first First shape resource storage.
 * @param second Second shape resource storage.
 */
void func_0045F580(void* first, void* second);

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
s32 func_0045B920(FieldShapeOwner18* shape, const LibVector4* start, const LibVector4* end);

/**
 * @brief Clip a ray's fraction interval against one slab plane.
 * @param near_fraction Entry fraction, raised when the plane cuts the start of the interval.
 * @param far_fraction Exit fraction, lowered when the plane cuts the end of the interval.
 * @param direction Ray direction along the slab axis.
 * @param distance Signed distance from the ray start to the plane along the axis.
 * @return One while the interval is not empty, otherwise zero.
 */
s32 func_0045C350(float* near_fraction, float* far_fraction, float direction, float distance);

/**
 * @brief Test whether a segment touches a box moved by the matrix in vf1-vf4, its half extents grown by vf5.y,
 *        recording where it enters and leaves.
 * @param centre Aligned box centre.
 * @param half_extents Aligned half extents in xyz.
 * @param start Aligned segment start.
 * @param end Aligned segment end.
 * @return Whether the segment touches the box.
 */
bool func_0045B360(const LibVector4* centre, const void* half_extents, const LibVector4* start,
                   const LibVector4* end);

/**
 * @brief Set the flag of the record with the given identifier, searching a sibling run of shapes and their children.
 * @param storage Shape resource storage.
 * @param shape First shape of the sibling run.
 * @param id Record identifier.
 * @param flag New flag value.
 */
void func_0045AF10(FieldClass1515D0* storage, FieldShapeOwner18* shape, u16 id, s32 flag);

/**
 * @brief Set the flag of the record with the given identifier anywhere in the shape data.
 * @param storage Shape resource storage.
 * @param id Record identifier.
 * @param flag New flag value.
 */
void func_0045B0E0(FieldClass1515D0* storage, s32 id, s32 flag);

/**
 * @brief Bind shape data: turn its offsets into pointers once and look up each shape's transform by name.
 * @param storage Shape resource storage.
 * @param manager Entry table searched for the shape names.
 */
void func_0045B110(FieldClass1515D0* storage, LibScene* manager);

/**
 * @brief Bind shape storage to a resource, freeing the previous one unless it was borrowed, and find its attribute
 *        chunk.
 * @param storage Shape resource storage.
 * @param resource Resource chunks; the storage borrows them.
 * @return One when an attribute chunk was found, otherwise zero.
 */
s32 func_0045B210(FieldClass1515D0* storage, void* resource);

/**
 * @brief Return one child of a shape.
 * @param shape Shape descriptor.
 * @param index Child index.
 * @return The child, or null when the shape has fewer children.
 */
FieldShapeOwner18* func_0045B2B0(FieldShapeOwner18* shape, s32 index);

/**
 * @brief Count the children of a shape.
 * @param shape Shape descriptor.
 * @return Number of child shapes.
 */
s32 func_0045B320(FieldShapeOwner18* shape);

/**
 * @brief Test a ray against a shape, its records and its children, recording the first record it passes through.
 *
 * The shape's bounding sphere is checked first, with the shape's transform in vf1-vf5. The caller's vf1-vf5 come
 * back only when nothing is hit.
 * @param shape Shape to test.
 * @param ray Aligned ray: origin, then direction.
 * @return One when the ray passes through a record, otherwise zero.
 */
s32 func_0045CBE0(FieldShapeOwner18* shape, const LibVector4* ray);

/**
 * @brief Run the test at offset 0x30 of the object referenced by the first word of object.
 * @param object Object whose first word refers to the tested object.
 * @param arg0 First argument passed to the test.
 * @param arg1 Second argument passed to the test.
 * @return The test result.
 */
s32 func_0045BD20(void* object, void* arg0, void* arg1);

/** Run the two argument shape test on the referenced descriptor at offset 0x30. */
s32 func_0045D030(void* object, void* query);

/** Run the four argument shape test on the referenced descriptor at offset 0x30. */
s32 func_0045D590(void* object, const LibVector4* sphere, const void* matrix, float scale);

/** Run the five argument shape test on the referenced descriptor at offset 0x30. */
s32 func_0045DA90(void* object, const LibVector4* box, const void* matrix, const void* inverse, float scale);

/** Shape mask a shape test checks against each shape's mask bytes. */
extern u8 D_001B6288;

/** Shape mask of the second shape in a two-shape test. */
extern u8 D_001B628C;

/** Current shape record selected by a shape test. */
extern struct FieldShapeRecord20* D_001B656C;

/** Shape record of the other descriptor in a two-descriptor test. */
extern struct FieldShapeRecord20* D_001B6570;

/** Transform of the shape a record test runs in. */
extern LibTransform* D_001B6574;

/** Transform of the second shape in a two-shape test. */
extern LibTransform* D_001B6578;

/**
 * @brief Test whether two collision records touch; boxes are tested in their owners' transform space.
 * @param first First record, moved by vf1-vf4 and scaled by vf9.x.
 * @param second Second record, moved by vf5-vf8 and scaled by vf9.y.
 * @return Whether both records are enabled and touch.
 */
bool func_0045EA10(FieldShapeRecord20* first, FieldShapeRecord20* second);

/**
 * @brief Test whether a sphere touches a collision record; boxes are tested in the camera transform's space.
 * @param shape Record to test.
 * @param sphere Aligned sphere, moved by vf5-vf8 and scaled by vf9.y.
 * @param matrix Matrix already in vf5-vf8; unused.
 * @return Whether the record is enabled and touches the sphere.
 */
bool func_0045D060(FieldShapeRecord20* shape, const LibVector4* sphere, const void* matrix);

/**
 * @brief Bring a shape transform's matrices up to date and copy out its transpose and inverse.
 * @param transform Shape transform.
 * @param transposed Receives the transpose of the base matrix.
 * @param inverse Receives the inverse matrix.
 * @return The transform's largest axis scale.
 */
float func_0045DAC0(LibTransform* transform, LibMatrix44Value* transposed, LibMatrix44Value* inverse);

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
s32 func_0045D140(FieldShapeOwner18* shape, const LibVector4* sphere, const void* matrix, float scale);

/**
 * @brief Test a box against a shape, its records and its children, recording the first record it touches.
 *
 * The shape's bounding sphere is checked against the box's first, with the shape's transform in vf1-vf4 and the
 * box's matrix in vf5-vf8. The caller's vf1-vf9 come back only when nothing is hit.
 * @param shape Shape to test.
 * @param box Aligned box block: its bounding sphere (centred on the box) at index 2, its half extents at index 3.
 * @param matrix Aligned matrix that moves the box.
 * @param inverse Aligned inverse of the box's matrix.
 * @param scale Scale of the box.
 * @return One when a record touches the box, otherwise zero.
 */
s32 func_0045D5C0(FieldShapeOwner18* shape, const LibVector4* box, const void* matrix, const void* inverse,
                  float scale);

/**
 * @brief Run func_0045EBD0 on the objects referenced by the first words of two objects.
 *
 * The word at offset 0xC of each referenced object is stored in a global first.
 * @param object Object whose first word refers to the first tested object.
 * @param other Object whose first word refers to the second tested object.
 * @return The func_0045EBD0 result.
 */
s32 func_0045F5A0(void* object, void* other);

/**
 * @brief Test two shape descriptors.
 * @param first First shape descriptor.
 * @param second Second shape descriptor.
 * @return One when the shape test succeeds, otherwise zero.
 */
s32 func_0045EBD0(FieldShapeOwner18* first, FieldShapeOwner18* second);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
    void func_0045F5E0();
}

/** Flags and identifier of a FieldShapeRecord20, at its offset 0xC. */
struct FieldShapeRecordInfo
{
    u8 unk00_0_3 : 4;
    u8 unk00_4 : 1;
    u8 unk00_5 : 1;
    u8 unk00_6 : 1;
    u16 unk00_7_15 : 9;
    u16 unk02;
};

/**
 * 32-byte shape record. The first 16 bytes are read as a FieldVec4B of half
 * extents, so the flag byte at offset 0xC overlaps its fourth component.
 */
struct FieldShapeRecord20
{
    float unk00;
    float unk04;
    float unk08;
    FieldShapeRecordInfo unk0c;
    FieldVec4A unk10;
};

/** Partial owner of FieldClass150330 shapes: an object at offset 4, an index at 0xC and a vector at 0x10. */
struct FieldShapeOwner18
{
    FieldShapeOwner18* unk00;
    LibTransformOwner* unk04;
    u8 unk08[2];
    u8 unk0a;
    u8 unk0b;
    s16 unk0c;
    s16 unk0e;
    FieldVec4A unk10;

    /**
     * @brief Test whether this is the last shape of its sibling run.
     * @return True for the last sibling.
     */
    bool is_last() const
    {
        if (unk0a & 0x20)
        {
            return true;
        }

        return false;
    }
};

/** Opaque 16-byte state attached to a shape. */
struct FieldShapeState10
{
    u8 unk00[0x10];
};

/** Twenty-byte entry containing a shape state at offset 4. */
struct FieldShapeEntry14
{
    u32 unk00;
    FieldShapeState10 unk04;
};

/** Shape data header: the name entry array and the shape-record array, offsets until the data is bound. */
struct FieldShapeData10
{
    u8 unk00;
    u8 flags;
    s16 shape_count;
    s16 unk04;
    u8 unk06[2];
    FieldShapeEntry14* unk08;
    FieldShapeRecord20* unk0c;
};

/** Fixed attribute payload header; the shape descriptors follow it. */
struct FieldShapeData30
{
    FieldShapeData10 prefix;
    FieldVec4B min;
    FieldVec4B max;
};

/**
 * Partial 16-byte class with vtable D_1515D0 in main data. Its vtable pointer
 * follows its data at offset 0xC.
 */
class FieldClass1515D0
{
public:
    /** @brief Initialize empty owned resource storage. */
    FieldClass1515D0()
    {
        unk08 = 0;
        unk04 = 0;
        unk00 = 0;
    }

    FieldShapeData30* unk00;
    void* unk04;
    u8 unk08;
    u8 unk09[3];

    /** @brief Release the buffer when this object owns its storage. */
    virtual ~FieldClass1515D0()
    {
        if (!unk08)
        {
            ::operator delete(unk04);
        }
    }
};
#endif

#endif
