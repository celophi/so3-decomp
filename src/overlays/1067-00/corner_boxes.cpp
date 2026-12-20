#include "include_asm.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/lib/heap_probe.h"
#include "vu0.h"

FieldBoundingSphere::~FieldBoundingSphere()
{
}

void FieldBoundingShape::set_source_record(FieldShapeExtentRecord* source)
{
    source_record = source;
}

void FieldBoundingShape::clear_transformed_flag()
{
    transformed = 0;
}

/**
 * @brief Transform the centre into world space unless that's already done.
 * @param matrix Body-to-world matrix.
 */
void FieldBoundingSphere::apply_transform(const FieldMatrix44* matrix)
{
    if (transformed)
    {
        return;
    }

    lib_transform_vector(matrix, &center, &world_center);
    transformed = 1;
}

// The pole copy leaves no dead stack store but the ring copies do; vector member types unresolved.
// TODO: The index has to be computed once, after the origin is built, and the copy has to be this helper's return
// value; an out parameter is the only form I found that does both.
/**
 * @brief Reset one ring point of the sphere to (0, 0, 0, 1).
 * @param object Sphere whose point is reset.
 * @param n Receives the point's index.
 * @param ring Ring index.
 * @param i Point index in the ring.
 * @return A copy of the point.
 */
static inline FieldVec4B reset_ring_point(FieldBoundingSphere* object, s32& n, s32 ring, s32 i)
{
    FieldVec4A origin(0.0f, 0.0f, 0.0f, 1.0f);
    n = ring * 8 + i + 1;
    return object->dome_points[n] = origin;
}

/**
 * @brief Move a centre by an offset.
 * @param center Centre to move.
 * @param offset Offset to add.
 */
static inline void add_center(FieldVec4B& center, const FieldVec4A& offset)
{
    center += offset;
}

/**
 * @brief Store the scaled radius and, with a matrix, build the dome points and put the centre at the matrix
 * translation plus the record's centre; without one, use the record's centre.
 * @param source Shape record; its first extent is the radius.
 * @param matrix Optional placement matrix.
 * @param scale Radius scale.
 */
void FieldBoundingSphere::build_from_record(FieldShapeExtentRecord* source, const FieldMatrix44* matrix, float scale)
{
    source_record = source;
    radius = scale * source->extent_x;

    if (matrix)
    {
        float radius = source->extent_x;
        float pitch = 0.3926991f;
        dome_points[0].set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        dome_points[0].y += radius;

        for (s32 ring = 0; ring < 3; ring++, pitch += 0.3926991f)
        {
            float yaw = 0.0f;
            float height = radius * lib_cosine(pitch);
            float width = radius * lib_sine_degree9(pitch);

            for (s32 i = 0; i < 8; i++)
            {
                s32 n;

                reset_ring_point(this, n, ring, i);
                dome_points[n].y += height;
                dome_points[n].x += width * lib_cosine(yaw);
                dome_points[n].z += width * lib_sine_degree9(yaw);
                yaw += 0.7853982f;
            }
        }

        center.x = matrix->m[0][3];
        center.y = matrix->m[1][3];
        center.z = matrix->m[2][3];
        center.w = 1.0f;
        const FieldVec4A* offset = &source->center;
        add_center(center, *offset);
    }
    else
    {
        center.set(source->center);
        center.w = 1.0f;
    }
}

/**
 * @brief Return the plane of one face, building it from three world corners when it is stale.
 * @param face Face index, 0 to 5.
 * @return The face's plane.
 */
FieldVec4A* FieldBoundingBox::face_plane(s32 face)
{
    if (face_planes[face].w == 0.0f)
    {
        FieldVec4A points[3];

        switch (face)
        {
        case 0:
            points[0] = world_corners[0];
            points[1] = world_corners[4];
            points[2] = world_corners[5];
            break;
        case 1:
            points[0] = world_corners[0];
            points[1] = world_corners[1];
            points[2] = world_corners[3];
            break;
        case 2:
            points[0] = world_corners[5];
            points[1] = world_corners[4];
            points[2] = world_corners[6];
            break;
        case 3:
            points[0] = world_corners[0];
            points[1] = world_corners[2];
            points[2] = world_corners[6];
            break;
        case 4:
            points[0] = world_corners[1];
            points[1] = world_corners[5];
            points[2] = world_corners[7];
            break;
        case 5:
            points[0] = world_corners[2];
            points[1] = world_corners[3];
            points[2] = world_corners[7];
            break;
        }

        triangle_plane(points, &face_planes[face]);
    }

    return &face_planes[face];
}

/**
 * @brief Transform the corners and centre into world space unless that's already done.
 * @param matrix Body-to-world matrix.
 */
void FieldBoundingBox::apply_transform(const FieldMatrix44* matrix)
{
    s32 i;

    if (transformed)
    {
        return;
    }

    vu0_load_matrix(matrix);

    for (i = 0; i < 8; i++)
    {
        lib_transform_vector_loaded(&corners[i], &world_corners[i]);
    }

    lib_transform_vector_loaded(&center, &world_center);
    transformed = 1;
}

/**
 * @brief Build the eight corners from the record's centre and extents, optionally placed by a matrix.
 * @param source Shape record.
 * @param matrix Optional placement matrix.
 * @param scale Unused by this class.
 */
void FieldBoundingBox::build_from_record(FieldShapeExtentRecord* source, const FieldMatrix44* matrix, float scale)
{
    const FieldVec4A* record_center = &source->center;
    source_record = source;

    for (s32 i = 0; i < 8; i++)
    {
        corners[i] = *record_center;
        corners[i].w = 1.0f;
    }

    corners[0].x += source->extent_x;
    corners[0].y -= source->extent_y;
    corners[0].z += source->extent_z;
    corners[1].x += source->extent_x;
    corners[1].y -= source->extent_y;
    corners[1].z -= source->extent_z;
    corners[2].x += source->extent_x;
    corners[2].y += source->extent_y;
    corners[2].z += source->extent_z;
    corners[3].x += source->extent_x;
    corners[3].y += source->extent_y;
    corners[3].z -= source->extent_z;
    corners[4].x -= source->extent_x;
    corners[4].y -= source->extent_y;
    corners[4].z += source->extent_z;
    corners[5].x -= source->extent_x;
    corners[5].y -= source->extent_y;
    corners[5].z -= source->extent_z;
    corners[6].x -= source->extent_x;
    corners[6].y += source->extent_y;
    corners[6].z += source->extent_z;
    corners[7].x -= source->extent_x;
    corners[7].y += source->extent_y;
    corners[7].z -= source->extent_z;
    center = *record_center;

    if (matrix)
    {
        vu0_load_matrix(matrix);

        for (s32 i = 0; i < 8; i++)
        {
            lib_transform_vector_loaded(&corners[i], &corners[i]);
        }
    }
}

void FieldBoundingShape::apply_transform(const FieldMatrix44* matrix)
{
    transformed = 1;
}

FieldBoundingBox::~FieldBoundingBox()
{
}

void FieldBoundingBox::clear_transformed_flag()
{
    s32 i;
    transformed = 0;

    for (i = 0; i < 6; i++)
    {
        face_planes[i].w = 0.0f;
    }
}
