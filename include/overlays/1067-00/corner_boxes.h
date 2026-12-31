#ifndef SO3_OVERLAYS_1067_00_CORNER_BOXES_H
#define SO3_OVERLAYS_1067_00_CORNER_BOXES_H

#include "types.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/shape.h"
#include "overlays/1067-00/PhysicSimulationCharacter.h"

struct FieldVec4A;
struct FieldVec4B;

/**
 * Collision shape of a rigid body, built from a shape record. The world copies are cached until the transformed flag is
 * cleared.
 */
class FieldBoundingShape : public FieldListObject
{
public:
    /** @brief Start with no world copy. */
    FieldBoundingShape()
    {
        transformed = 0;
    }

    virtual ~FieldBoundingShape()
    {
    }

    /**
     * @brief Store the shape record.
     * @param source Shape record.
     */
    virtual void set_source_record(FieldShapeRecord* source);

    /**
     * @brief Mark the world copy as built.
     * @param matrix Body-to-world matrix used by the overrides; ignored here.
     */
    virtual void apply_transform(const LibMatrix44Value* matrix);

    /** @brief Mark the world copy as stale. */
    virtual void clear_transformed_flag();

    /**
     * @brief Build the shape from its record, optionally placed by a matrix.
     * @param source Shape record.
     * @param matrix Optional placement matrix.
     * @param scale Radius scale; ignored by FieldBoundingBox.
     */
    virtual void build_from_record(FieldShapeRecord* source, const LibMatrix44Value* matrix, float scale) = 0;

    u8 shape_type;
    u8 unk15[3];
    FieldShapeRecord* source_record;
    float mass;
    u8 transformed : 1;
    u8 unk20_1 : 1;
    u8 unk20_2_7 : 6;
};

/** Bounding sphere with a dome of points (a pole and three rings of eight) for contact tests. */
class FieldBoundingSphere : public FieldBoundingShape
{
public:
    /** @brief Start as a sphere shape. */
    FieldBoundingSphere()
    {
        shape_type = LIB_SHAPE_KIND_SPHERE;
    }

    virtual ~FieldBoundingSphere();

    /**
     * @brief Transform the centre into world space unless that's already done.
     * @param matrix Body-to-world matrix.
     */
    virtual void apply_transform(const LibMatrix44Value* matrix);

    /**
     * @brief Store the scaled radius and, with a matrix, build the dome points and put the centre at the matrix
     * translation plus the record's centre; without one, use the record's centre.
     * @param source Shape record; its first extent is the radius.
     * @param matrix Optional placement matrix.
     * @param scale Radius scale.
     */
    virtual void build_from_record(FieldShapeRecord* source, const LibMatrix44Value* matrix, float scale);

    u8 unk24[0xC];
    FieldVec4B dome_points[25];
    FieldVec4B center;
    FieldVec4A world_center;
    float radius;
};

/** Oriented bounding box: eight corners and a centre, their world copies, and lazily built face planes. */
class FieldBoundingBox : public FieldBoundingShape
{
public:
    /** @brief Start as a box shape with none of its face planes built. */
    FieldBoundingBox()
    {
        shape_type = LIB_SHAPE_KIND_BOX;

        for (s32 i = 0; i < 6; i++)
        {
            face_planes[i].w = 0.0f;
        }
    }

    virtual ~FieldBoundingBox();

    /**
     * @brief Transform the corners and centre into world space unless that's already done.
     * @param matrix Body-to-world matrix.
     */
    virtual void apply_transform(const LibMatrix44Value* matrix);

    /** @brief Mark the world copy and every face plane as stale. */
    virtual void clear_transformed_flag();

    /**
     * @brief Return the plane of one face, building it from three world corners when it is stale.
     * @param face Face index, 0 to 5.
     * @return The face's plane.
     */
    FieldVec4A* face_plane(s32 face);

    /**
     * @brief Build the eight corners from the record's centre and extents, optionally placed by a matrix.
     * @param source Shape record.
     * @param matrix Optional placement matrix.
     * @param scale Unused by this class.
     */
    virtual void build_from_record(FieldShapeRecord* source, const LibMatrix44Value* matrix, float scale);

    u8 unk24[0xC];
    FieldVec4A corners[8];
    FieldVec4A world_corners[8];
    FieldVec4A face_planes[6];
    FieldVec4A center;
    FieldVec4A world_center;
};

#endif
