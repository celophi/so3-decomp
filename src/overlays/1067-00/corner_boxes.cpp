#include "include_asm.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/lib/heap_probe.h"
#include "vu0.h"

FieldBoundingSphere::~FieldBoundingSphere()
{
}

void FieldBoundingShape::set_source_record(FieldRecord150220* source)
{
    unk18 = source;
}

void FieldBoundingShape::clear_transformed_flag()
{
    unk20_0 = 0;
}

void FieldBoundingSphere::func_001E73D0(const FieldMatrix44* matrix)
{
    if (unk20_0)
    {
        return;
    }

    func_00433730(matrix, &unk1c0, &unk1d0);
    unk20_0 = 1;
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
    return object->unk30[n] = origin;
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
 * @brief Store the scaled source radius at offset 0x1E0 and, with a matrix, build a pole and three rings of eight
 * points at offset 0x30 on a dome of that radius; set the vector at offset 0x1C0 from the matrix translation (or
 * from the source centre without one) plus the source centre.
 * @param source Source record, stored at offset 0x18; its first float is the radius.
 * @param matrix Optional 4x4 matrix.
 * @param scale Scale applied to the radius stored at offset 0x1E0.
 */
void FieldBoundingSphere::build_from_record(FieldRecord150220* source, const FieldMatrix44* matrix, float scale)
{
    unk18 = source;
    unk1e0 = scale * source->unk00;

    if (matrix)
    {
        float radius = source->unk00;
        float pitch = 0.3926991f;
        unk30[0].set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        unk30[0].y += radius;

        for (s32 ring = 0; ring < 3; ring++, pitch += 0.3926991f)
        {
            float yaw = 0.0f;
            float height = radius * lib_cosine(pitch);
            float width = radius * lib_sine_degree9(pitch);

            for (s32 i = 0; i < 8; i++)
            {
                s32 n;

                reset_ring_point(this, n, ring, i);
                unk30[n].y += height;
                unk30[n].x += width * lib_cosine(yaw);
                unk30[n].z += width * lib_sine_degree9(yaw);
                yaw += 0.7853982f;
            }
        }

        unk1c0.x = matrix->m[0][3];
        unk1c0.y = matrix->m[1][3];
        unk1c0.z = matrix->m[2][3];
        unk1c0.w = 1.0f;
        const FieldVec4A* offset = &source->unk10;
        add_center(unk1c0, *offset);
    }
    else
    {
        unk1c0.set(source->unk10);
        unk1c0.w = 1.0f;
    }
}

FieldVec4A* FieldBoundingBox::func_001E6FC0(s32 face)
{
    if (unk130[face].w == 0.0f)
    {
        FieldVec4A points[3];

        switch (face)
        {
        case 0:
            points[0] = unkb0[0];
            points[1] = unkb0[4];
            points[2] = unkb0[5];
            break;
        case 1:
            points[0] = unkb0[0];
            points[1] = unkb0[1];
            points[2] = unkb0[3];
            break;
        case 2:
            points[0] = unkb0[5];
            points[1] = unkb0[4];
            points[2] = unkb0[6];
            break;
        case 3:
            points[0] = unkb0[0];
            points[1] = unkb0[2];
            points[2] = unkb0[6];
            break;
        case 4:
            points[0] = unkb0[1];
            points[1] = unkb0[5];
            points[2] = unkb0[7];
            break;
        case 5:
            points[0] = unkb0[2];
            points[1] = unkb0[3];
            points[2] = unkb0[7];
            break;
        }

        triangle_plane(points, &unk130[face]);
    }

    return &unk130[face];
}

void FieldBoundingBox::func_001E73D0(const FieldMatrix44* matrix)
{
    s32 i;

    if (unk20_0)
    {
        return;
    }

    vu0_load_matrix(matrix);

    for (i = 0; i < 8; i++)
    {
        func_004336E0(&unk30[i], &unkb0[i]);
    }

    func_004336E0(&unk190, &unk1a0);
    unk20_0 = 1;
}

void FieldBoundingBox::build_from_record(FieldRecord150220* source, const FieldMatrix44* matrix, float scale)
{
    const FieldVec4A* center = &source->unk10;
    unk18 = source;

    for (s32 i = 0; i < 8; i++)
    {
        unk30[i] = *center;
        unk30[i].w = 1.0f;
    }

    unk30[0].x += source->unk00;
    unk30[0].y -= source->unk04;
    unk30[0].z += source->unk08;
    unk30[1].x += source->unk00;
    unk30[1].y -= source->unk04;
    unk30[1].z -= source->unk08;
    unk30[2].x += source->unk00;
    unk30[2].y += source->unk04;
    unk30[2].z += source->unk08;
    unk30[3].x += source->unk00;
    unk30[3].y += source->unk04;
    unk30[3].z -= source->unk08;
    unk30[4].x -= source->unk00;
    unk30[4].y -= source->unk04;
    unk30[4].z += source->unk08;
    unk30[5].x -= source->unk00;
    unk30[5].y -= source->unk04;
    unk30[5].z -= source->unk08;
    unk30[6].x -= source->unk00;
    unk30[6].y += source->unk04;
    unk30[6].z += source->unk08;
    unk30[7].x -= source->unk00;
    unk30[7].y += source->unk04;
    unk30[7].z -= source->unk08;
    unk190 = *center;

    if (matrix)
    {
        vu0_load_matrix(matrix);

        for (s32 i = 0; i < 8; i++)
        {
            func_004336E0(&unk30[i], &unk30[i]);
        }
    }
}

void FieldBoundingShape::func_001E73D0(const FieldMatrix44* matrix)
{
    unk20_0 = 1;
}

FieldBoundingBox::~FieldBoundingBox()
{
}

void FieldBoundingBox::clear_transformed_flag()
{
    s32 i;
    unk20_0 = 0;

    for (i = 0; i < 6; i++)
    {
        unk130[i].w = 0.0f;
    }
}
