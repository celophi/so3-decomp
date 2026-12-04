#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/multiline_text.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/character_names.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/grid_bounds_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/item_allocation.h"
#include "sdk/main/libm_guess_0013F3E0.h"

/**
 * @brief Return a shape's record at an offset from its first record.
 * @param shape Shape descriptor.
 * @param records Record array of the shape data.
 * @param offset Record offset from the shape's first record.
 * @return The record, or null when the shape has no records.
 */
static inline FieldShapeRecord20* shape_record_at(FieldShapeOwner18* shape, FieldShapeRecord20* records, s32 offset)
{
    return shape->unk0e == -1 ? 0 : &records[shape->unk0e + offset];
}

/**
 * @brief Count the children of a shape.
 * @param shape Shape descriptor.
 * @return Number of child shapes.
 */
static inline s32 shape_child_count(FieldShapeOwner18* shape)
{
    s32 count = 0;
    FieldShapeOwner18* child = shape->unk00;

    if (child == 0)
    {
        return 0;
    }

    for (;;)
    {
        count++;

        if (child->is_last())
        {
            break;
        }

        child++;
    }

    return count;
}

/**
 * @brief Return one child of a shape.
 * @param shape Shape descriptor.
 * @param index Child index.
 * @return The child, or null when the shape has fewer children.
 */
static inline FieldShapeOwner18* shape_child_at(FieldShapeOwner18* shape, s32 index)
{
    FieldShapeOwner18* child = shape->unk00;

    if (child == 0)
    {
        return 0;
    }

    while (child)
    {
        if (--index < 0)
        {
            return child;
        }

        if (child->is_last())
        {
            return 0;
        }

        child++;
    }

    return child;
}

/**
 * @brief Find a record of the shape with the given name in bound shape data.
 * @param storage Shape resource storage.
 * @param name Shape name, compared over sixteen characters.
 * @param offset Record offset from the shape's first record.
 * @return The record, or null when the data is not bound, no shape has the name or the shape has no records.
 */
FieldShapeRecord20* func_0045AE10(FieldClass1515D0* storage, const char* name, s32 offset)
{
    FieldShapeData30* data = storage->unk00;

    if (!(data->prefix.flags & LIB_SHAPE_DATA_BOUND))
    {
        return 0;
    }

    FieldShapeOwner18* shape = reinterpret_cast<FieldShapeOwner18*>(data + 1);
    FieldShapeRecord20* records = data->prefix.unk0c;
    s32 count = data->prefix.shape_count;

    for (s32 i = 0; i < count; i++)
    {
        if (lib_compare_bounded_strings(name, reinterpret_cast<const char*>(&storage->unk00->prefix.unk08[shape->unk0c].unk04),
                                        LIB_SHAPE_NAME_LENGTH) == 0)
        {
            return shape_record_at(shape, records, offset);
        }

        shape++;
    }

    return 0;
}

/**
 * @brief Set the flag of the record with the given identifier, searching a sibling run of shapes and their children.
 * @param storage Shape resource storage.
 * @param shape First shape of the sibling run.
 * @param id Record identifier.
 * @param flag New flag value.
 */
void func_0045AF10(FieldClass1515D0* storage, FieldShapeOwner18* shape, u16 id, s32 flag)
{
    FieldShapeRecord20* records = storage->unk00->prefix.unk0c;

    while (shape)
    {
        if (shape->unk0e != -1)
        {
            FieldShapeRecord20* record = &records[shape->unk0e];

            for (;;)
            {
                FieldShapeRecordInfo* info = &record->unk0c;

                if (record->unk0c.unk02 == id)
                {
                    info->unk00_4 = flag;
                    return;
                }

                if (info->unk00_5)
                {
                    break;
                }

                record++;
            }
        }

        s32 count = shape_child_count(shape);

        for (s32 i = 0; i < count; i++)
        {
            func_0045AF10(storage, shape_child_at(shape, i), id, flag);
        }

        if (shape->is_last())
        {
            return;
        }

        shape++;
    }
}

/**
 * @brief Set the flag of the record with the given identifier anywhere in the shape data.
 * @param storage Shape resource storage.
 * @param id Record identifier.
 * @param flag New flag value.
 */
void func_0045B0E0(FieldClass1515D0* storage, s32 id, s32 flag)
{
    func_0045AF10(storage, reinterpret_cast<FieldShapeOwner18*>(storage->unk00 + 1), id, flag);
}

/**
 * @brief Bind shape data: turn its offsets into pointers once and look up each shape's transform by name.
 * @param storage Shape resource storage.
 * @param manager Entry table searched for the shape names.
 */
void func_0045B110(FieldClass1515D0* storage, LibScene* manager)
{
    if (!(storage->unk00->prefix.flags & LIB_SHAPE_DATA_BOUND))
    {
        storage->unk00->prefix.unk08 =
            reinterpret_cast<FieldShapeEntry14*>(reinterpret_cast<u8*>(storage->unk00) + reinterpret_cast<s32>(storage->unk00->prefix.unk08));
        storage->unk00->prefix.unk0c =
            reinterpret_cast<FieldShapeRecord20*>(reinterpret_cast<u8*>(storage->unk00) + reinterpret_cast<s32>(storage->unk00->prefix.unk0c));
    }

    FieldShapeOwner18* shape = reinterpret_cast<FieldShapeOwner18*>(storage->unk00 + 1);
    s32 count = storage->unk00->prefix.shape_count;

    for (s32 i = 0; i < count; i++)
    {
        if (!(storage->unk00->prefix.flags & LIB_SHAPE_DATA_BOUND) && shape->unk00)
        {
            shape->unk00 = reinterpret_cast<FieldShapeOwner18*>(reinterpret_cast<u8*>(storage->unk00) + reinterpret_cast<s32>(shape->unk00));
        }

        shape->unk04 = static_cast<LibTransformOwner*>(
            lib_find_named_entry_cached(manager, reinterpret_cast<const char*>(&storage->unk00->prefix.unk08[shape->unk0c].unk04), 0));
        shape++;
    }

    storage->unk00->prefix.flags |= LIB_SHAPE_DATA_BOUND;
}

/**
 * @brief Bind shape storage to a resource, freeing the previous one unless it was borrowed, and find its attribute
 *        chunk.
 * @param storage Shape resource storage.
 * @param resource Resource chunks; the storage borrows them.
 * @return One when an attribute chunk was found, otherwise zero.
 */
s32 func_0045B210(FieldClass1515D0* storage, void* resource)
{
    if (!storage->unk08)
    {
        ::operator delete(storage->unk04);
    }

    storage->unk08 = 1;
    storage->unk04 = resource;
    LibResourceChunkHeader* chunk = static_cast<LibResourceChunkHeader*>(resource);

    for (;;)
    {
        if (chunk->magic == LIB_SHAPE_ATTRIBUTE_MAGIC)
        {
            break;
        }

        chunk = lib_next_chunk(chunk);

        if (chunk == 0)
        {
            return 0;
        }
    }

    storage->unk00 = reinterpret_cast<FieldShapeData30*>(chunk + 1);
    return 1;
}

/**
 * @brief Return one child of a shape.
 * @param shape Shape descriptor.
 * @param index Child index.
 * @return The child, or null when the shape has fewer children.
 */
FieldShapeOwner18* func_0045B2B0(FieldShapeOwner18* shape, s32 index)
{
    return shape_child_at(shape, index);
}

/**
 * @brief Count the children of a shape.
 * @param shape Shape descriptor.
 * @return Number of child shapes.
 */
s32 func_0045B320(FieldShapeOwner18* shape)
{
    return shape_child_count(shape);
}

extern "C" u8 D_001B6288;

/** Transform of the shape a record test runs in. */
extern "C" LibTransform* D_001B6574;

/** Fractions along the segment where the last segment test found it enters and leaves a record. */
extern "C" float D_0050CB70[];

#define LIB_FLOAT_INFINITY (1.0f / 0.0f)

/**
 * @brief Test whether a shape transform's transpose of its base matrix is current.
 * @param transform Shape transform.
 * @return Whether the transpose is current.
 */
static inline bool transpose_current(const LibTransform* transform)
{
    return transform->unk20e_1;
}

/**
 * @brief Rebuild a shape transform's transpose of its base matrix unless it is current.
 * @param transform Shape transform.
 */
static inline void refresh_shape_transpose(LibTransform* transform)
{
    if (!transpose_current(transform))
    {
        transform->unk20e_1 = 1;
        transform->unk20e_0 = 0;
        ee_transpose_matrix(&transform->transposed_transform, &transform->base_transform);
    }
}

/**
 * @brief Recompute a shape transform's largest axis scale unless it is current.
 * @param transform Shape transform.
 */
static inline void refresh_shape_scale(LibTransform* transform)
{
    if (!transform->unk20e_3)
    {
        LibVector4 scales;

        transform->unk20e_3 = 1;
        vu0_start_microprogram_7f0_rows(&transform->transform);
        vu0_wait_microprogram();
        vu0_read_vf6(&scales);
        float largest = 0.0f;
        largest = scales.x;
        largest = ee_max(largest, scales.y);
        largest = ee_max(largest, scales.z);
        transform->unk204 = largest;
    }
}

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
                   const LibVector4* end)
{
    LibVector4 extents;
    LibVector4 offset;
    LibVector4 direction;

    vu0_box_segment_offset(centre, start, end, half_extents);
    D_0050CB70[0] = -LIB_FLOAT_INFINITY;
    D_0050CB70[1] = LIB_FLOAT_INFINITY;
    vu0_store_vf17(&extents);
    vu0_segment_direction();
    vu0_box_ray_project();
    vu0_store_box_ray_projection(&offset, &direction);
    float start_near = D_0050CB70[0];
    float start_far = D_0050CB70[1];

    bool clip_z = false;
    bool clip_z_low = false;
    bool clip_y = false;
    bool clip_y_low = false;
    bool clip_x = false;

    if (func_0045C350(&D_0050CB70[0], &D_0050CB70[1], direction.x, -offset.x - extents.x) &&
        func_0045C350(&D_0050CB70[0], &D_0050CB70[1], -direction.x, offset.x - extents.x))
    {
        clip_x = true;
    }

    if (clip_x && func_0045C350(&D_0050CB70[0], &D_0050CB70[1], direction.y, -offset.y - extents.y))
    {
        clip_y_low = true;
    }

    if (clip_y_low && func_0045C350(&D_0050CB70[0], &D_0050CB70[1], -direction.y, offset.y - extents.y))
    {
        clip_y = true;
    }

    if (clip_y && func_0045C350(&D_0050CB70[0], &D_0050CB70[1], direction.z, -offset.z - extents.z))
    {
        clip_z_low = true;
    }

    if (clip_z_low && func_0045C350(&D_0050CB70[0], &D_0050CB70[1], -direction.z, offset.z - extents.z))
    {
        clip_z = true;
    }

    bool hit = clip_z != false && (D_0050CB70[0] != start_near || D_0050CB70[1] != start_far);

    if (hit)
    {
        if (!(D_0050CB70[0] <= 0.0f) && D_0050CB70[0] < 1.0f)
        {
            return true;
        }

        if (!(D_0050CB70[1] <= 0.0f) && D_0050CB70[1] < 1.0f)
        {
            return true;
        }

        if (D_0050CB70[0] <= 0.0f && !(D_0050CB70[1] < 1.0f))
        {
            return true;
        }

        if (!(D_0050CB70[0] < 1.0f) && D_0050CB70[1] <= 0.0f)
        {
            return true;
        }

        return false;
    }

    return false;
}

/**
 * @brief Test whether a segment touches a sphere moved by the matrix in vf1-vf4, its radius scaled by vf5.x and grown
 *        by vf5.y, recording where it enters and leaves.
 * @param sphere Aligned sphere: centre in xyz, radius in w.
 * @param start Aligned segment start.
 * @param end Aligned segment end.
 * @return Whether the segment touches the sphere.
 */
extern "C" bool func_0045B740(const LibVector4* sphere, const LibVector4* start, const LibVector4* end)
{
    LibVector4 discriminant;
    LibVector4 enter;
    LibVector4 leave;

    vu0_segment_sphere_setup(sphere, start, end);
    vu0_segment_sphere_store_discriminant(&discriminant);

    if (discriminant.x < 0.0f)
    {
        return false;
    }

    if (!(discriminant.x <= -1e-6f) && discriminant.x < 1e-6f)
    {
        return true;
    }

    vu0_segment_sphere_fractions(&leave, &enter);

    if ((!(leave.x < 1.0f) && !(enter.x < 0.0f)) || (enter.x <= 0.0f && leave.x <= 1.0f))
    {
        return false;
    }

    D_0050CB70[0] = enter.x;
    D_0050CB70[1] = leave.x;
    return true;
}

/** Radius every segment test adds to the spheres it checks. */
extern "C" float D_001B6568;

/**
 * @brief Test whether a segment touches a collision record.
 * @param record Record to test.
 * @param start Aligned segment start.
 * @param end Aligned segment end.
 * @return Whether the record is enabled and the segment touches it.
 */
static inline bool segment_hits_record(FieldShapeRecord20* record, const LibVector4* start, const LibVector4* end)
{
    if (record->unk0c.unk00_4)
    {
        return false;
    }

    switch (record->unk0c.unk00_0_3)
    {
    case LIB_SHAPE_KIND_BOX:
        return func_0045B360((const LibVector4*)&record->unk10, record, start, end);
    case LIB_SHAPE_KIND_SPHERE:
        return func_0045B740((const LibVector4*)&record->unk10, start, end);
    default:
        return false;
    }
}

s32 func_0045B920(FieldShapeOwner18* shape, const LibVector4* start, const LibVector4* end)
{
    if (!(D_001B6288 & shape->unk08[1]))
    {
        return 0;
    }

    LibTransform* transform = (LibTransform*)shape->unk04;

    if (transform == 0)
    {
        return 0;
    }

    LibVector4 saved[8];
    LibVector4 scale;

    vu0_save_vf1_vf5(saved);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    refresh_shape_transpose(transform);
    refresh_shape_scale(transform);
    const LibVector4* bound = (const LibVector4*)&shape->unk10;
    scale.x = transform->unk204;
    scale.y = D_001B6568;
    vu0_load_matrix_and_scale(&transform->transposed_transform, &scale);

    if (!func_0045B740(bound, start, end))
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    s32 index = shape->unk0e;

    if (index >= 0)
    {
        D_001B6574 = transform;

        if (!(D_001B6288 & shape->unk08[0]))
        {
            vu0_restore_vf1_vf5(saved);
            return 0;
        }

        FieldShapeRecord20* record = &D_001B656C[index];

        for (;;)
        {
            if (segment_hits_record(record, start, end))
            {
                D_0050CB30.unk04 = shape;
                D_0050CB30.unk00 = 5;
                D_0050CB30.unk0c = record;
                D_0050CB30.unk2c = start;
                D_0050CB30.unk30 = end;
                D_0050CB30.unk14 = D_001B6574;
                return 1;
            }

            if (record->unk0c.unk00_5)
            {
                break;
            }

            record++;
        }
    }

    FieldShapeOwner18* child = shape->unk00;

    if (child == 0)
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    for (;;)
    {
        if (func_0045B920(child, start, end))
        {
            return 1;
        }

        if (child->is_last())
        {
            vu0_restore_vf1_vf5(saved);
            return 0;
        }

        child++;
    }
}

/** Select the referenced shape record and test its descriptor. */
s32 func_0045BD20(void* object, void* arg0, void* arg1)
{
    void* descriptor = *(void**)object;
    D_001B656C = (struct FieldShapeRecord20*)*(void**)((u8*)descriptor + 0xC);
    return func_0045B920((FieldShapeOwner18*)((u8*)descriptor + 0x30), (const LibVector4*)arg0,
                         (const LibVector4*)arg1);
}

/**
 * @brief Test whether a point moved by a matrix lies inside an axis-aligned box whose half extents are scaled by vf5.x.
 * @param centre Box centre.
 * @param half_extents Aligned half extents in xyz.
 * @param point Aligned point to test.
 * @param matrix Aligned matrix that moves the point into the box's space.
 * @return Whether the point is inside (or on) the box.
 */
extern "C" bool func_0045BD50(const LibVector4* centre, const void* half_extents, const LibVector4* point,
                              const LibMatrix44Value* matrix)
{
    LibVector4 local;
    LibVector4 extents;

    vu0_box_point_local(point, matrix, half_extents);
    vu0_store_vf14(&local);
    vu0_store_vf30(&extents);

    if (!(centre->x - extents.x <= local.x))
    {
        return false;
    }

    if (centre->x + extents.x < local.x)
    {
        return false;
    }

    if (!(centre->y - extents.y <= local.y))
    {
        return false;
    }

    if (centre->y + extents.y < local.y)
    {
        return false;
    }

    if (!(centre->z - extents.z <= local.z))
    {
        return false;
    }

    if (centre->z + extents.z < local.z)
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether a point is inside a sphere moved by the matrix in vf1-vf4 and scaled by vf5.x.
 * @param sphere Sphere: centre in xyz, radius in w.
 * @param point Point to test.
 * @return Whether the point is inside (or on) the sphere.
 */
extern "C" bool func_0045BE60(const LibVector4* sphere, const LibVector4* point)
{
    LibVector4 margin;

    vu0_sphere_point_margin(sphere, point);
    vu0_store_vf10(&margin);

    if (margin.w < 0.0f)
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether a point lies inside a collision shape; boxes are tested in the camera transform's space.
 * @param shape Shape to test.
 * @param point Aligned point to test.
 * @return Whether the shape is enabled and contains the point.
 */
extern "C" bool func_0045BED0(FieldShapeRecord20* shape, const LibVector4* point)
{
    if (shape->unk0c.unk00_4)
    {
        return false;
    }

    switch (shape->unk0c.unk00_0_3)
    {
    case LIB_SHAPE_KIND_BOX:
        if (!D_001B6574->unk20e_2)
        {
            // TODO: only two quadwords are saved, but the frame only matches with room for four.
            LibVector4 registers[4];

            vu0_save_vf6_vf8(registers);
            func_004D9E70(D_001B6574);
            vu0_restore_vf6_vf8(registers);
        }

        return func_0045BD50((const LibVector4*)&shape->unk10, shape, point, &D_001B6574->inverse_transform);
    case LIB_SHAPE_KIND_SPHERE:
        return func_0045BE60((const LibVector4*)&shape->unk10, point);
    default:
        return false;
    }
}

/**
 * @brief Test a point against a shape, its records and its children, recording the first record that contains it.
 *
 * The shape's bounding sphere is checked first, with the shape's transform in vf1-vf5. The caller's vf1-vf5 come
 * back only when nothing is hit.
 * @param shape Shape to test.
 * @param query Aligned point to test.
 * @return One when a record contains the point, otherwise zero.
 */
s32 func_0045BFB0(FieldShapeOwner18* shape, const LibVector4* query)
{
    if (!(D_001B6288 & shape->unk08[1]))
    {
        return 0;
    }

    LibTransform* transform = (LibTransform*)shape->unk04;

    if (transform == 0)
    {
        return 0;
    }

    LibVector4 saved[8];
    LibVector4 scale;
    LibVector4 margin;

    vu0_save_vf1_vf5(saved);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    refresh_shape_transpose(transform);

    refresh_shape_scale(transform);

    scale.x = transform->unk204;
    vu0_sphere_point_margin_with(&transform->transposed_transform, &shape->unk10, &scale, query);
    vu0_store_vf10(&margin);

    if (margin.w < 0.0f)
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    s32 index = shape->unk0e;

    if (index >= 0)
    {
        D_001B6574 = transform;

        if (!(D_001B6288 & shape->unk08[0]))
        {
            vu0_restore_vf1_vf5(saved);
            return 0;
        }

        FieldShapeRecord20* record = &D_001B656C[index];

        for (;;)
        {
            if (func_0045BED0(record, query))
            {
                D_0050CB30.unk04 = shape;
                D_0050CB30.unk00 = 4;
                D_0050CB30.unk0c = record;
                D_0050CB30.unk28 = query;
                D_0050CB30.unk14 = D_001B6574;
                return 1;
            }

            if (record->unk0c.unk00_5)
            {
                break;
            }

            record++;
        }
    }

    FieldShapeOwner18* child = shape->unk00;

    if (child == 0)
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    for (;;)
    {
        if (func_0045BFB0(child, query))
        {
            return 1;
        }

        if (child->is_last())
        {
            vu0_restore_vf1_vf5(saved);
            return 0;
        }

        child++;
    }
}

/**
 * @brief Clip a ray's fraction interval against one slab plane.
 * @param near_fraction Entry fraction, raised when the plane cuts the start of the interval.
 * @param far_fraction Exit fraction, lowered when the plane cuts the end of the interval.
 * @param direction Ray direction along the slab axis.
 * @param distance Signed distance from the ray start to the plane along the axis.
 * @return One while the interval is not empty, otherwise zero.
 */
extern "C" s32 func_0045C350(float* near_fraction, float* far_fraction, float direction, float distance)
{
    if (direction > 0.0f)
    {
        if (distance > direction * *far_fraction)
        {
            return 0;
        }

        if (distance > direction * *near_fraction)
        {
            *near_fraction = distance / direction;
        }

        return 1;
    }

    if (direction < 0.0f)
    {
        if (distance > direction * *near_fraction)
        {
            return 0;
        }

        if (distance > direction * *far_fraction)
        {
            *far_fraction = distance / direction;
        }

        return 1;
    }

    s32 result = 1;

    if (!(distance <= 0.0f))
    {
        result = 0;
    }

    return result;
}

/**
 * @brief Clip a ray against a box moved by the matrix in vf1-vf4 and store where it enters and leaves.
 * @param centre Aligned box centre.
 * @param half_extents Box half extents.
 * @param ray Aligned ray: origin, then direction.
 * @param points Receives the entry point, then the exit point when the ray leaves the box.
 * @return How many points were stored.
 */
extern "C" s32 func_0045C420(const LibVector4* centre, const float* half_extents, const LibVector4* ray,
                             LibVector4* points)
{
    LibVector4 fractions;
    LibVector4 offset;
    LibVector4 direction;

    vu0_box_ray_offset(ray, centre, ray + 1);
    fractions.x = 0.0f;
    fractions.y = LIB_FLOAT_INFINITY;
    vu0_box_ray_project();
    vu0_store_box_ray_projection(&offset, &direction);
    float start_near = fractions.x;
    float start_far = fractions.y;

    bool clip_z = false;
    bool clip_z_low = false;
    bool clip_y = false;
    bool clip_y_low = false;
    bool clip_x = false;

    if (func_0045C350(&fractions.x, &fractions.y, direction.x, -offset.x - half_extents[0]) &&
        func_0045C350(&fractions.x, &fractions.y, -direction.x, offset.x - half_extents[0]))
    {
        clip_x = true;
    }

    if (clip_x && func_0045C350(&fractions.x, &fractions.y, direction.y, -offset.y - half_extents[1]))
    {
        clip_y_low = true;
    }

    if (clip_y_low && func_0045C350(&fractions.x, &fractions.y, -direction.y, offset.y - half_extents[1]))
    {
        clip_y = true;
    }

    if (clip_y && func_0045C350(&fractions.x, &fractions.y, direction.z, -offset.z - half_extents[2]))
    {
        clip_z_low = true;
    }

    if (clip_z_low && func_0045C350(&fractions.x, &fractions.y, -direction.z, offset.z - half_extents[2]))
    {
        clip_z = true;
    }

    bool hit = clip_z != false && (fractions.x != start_near || fractions.y != start_far);

    if (hit)
    {
        vu0_load_vf16(&fractions);

        if (!(fractions.x <= 0.0f))
        {
            vu0_ray_points_at_fractions();

            if (fractions.y < LIB_FLOAT_INFINITY)
            {
                vu0_store_vf20_vf21(points);
                return 2;
            }

            vu0_store_vf20(points);
            return 1;
        }

        if (fractions.y < LIB_FLOAT_INFINITY)
        {
            vu0_ray_point_at_far_fraction();
            vu0_store_vf20(points);
            return 1;
        }

        return 0;
    }

    return 0;
}

/**
 * @brief Find where a ray, from its origin on, enters and leaves a sphere moved by the matrix in vf1-vf4.
 * @param sphere Aligned sphere: centre in xyz, radius in w.
 * @param ray Aligned ray: origin, then direction.
 * @param points Receives the entry point, then the exit point when both lie ahead of the origin.
 * @return How many points were stored.
 */
extern "C" s32 func_0045C770(const LibVector4* sphere, const LibVector4* ray, LibVector4* points)
{
    LibVector4 discriminant;
    LibVector4 root;
    LibVector4 enter;
    LibVector4 leave;
    LibVector4 touch;

    vu0_load_vf10(sphere);
    vu0_ray_sphere_setup(ray, ray + 1);
    vu0_ray_sphere_store_discriminant(&root, &discriminant);

    if (discriminant.x < 0.0f)
    {
        return 0;
    }

    if (!(discriminant.x <= 0.0f))
    {
        vu0_ray_sphere_fractions();
        vu0_store_ray_sphere_fractions(&enter, &leave);

        if (!(enter.x < 0.0f))
        {
            vu0_ray_sphere_points();
            vu0_store_vf23_vf24(points);
            return 2;
        }

        if (!(leave.x < 0.0f))
        {
            // TODO: this stores the point at the entry fraction, which is behind the origin here; it looks like a
            // slip for the exit point, but it's what the game does.
            vu0_ray_sphere_enter_point();
            vu0_store_vf23(points);
            return 1;
        }

        return 0;
    }

    vu0_ray_sphere_touch();
    vu0_store_vf20(&touch);

    if (!(touch.x < 0.0f))
    {
        vu0_store_vf23(points);
        return 1;
    }

    return 0;
}

/**
 * @brief Test whether a ray passes through a box moved by the matrix in vf1-vf4, by its separating axes.
 * @param centre Aligned box centre.
 * @param half_extents Aligned half extents in xyz.
 * @param ray Aligned ray: origin, then direction.
 * @return Whether no axis separates them.
 */
extern "C" bool func_0045C910(const LibVector4* centre, const void* half_extents, const LibVector4* ray)
{
    LibVector4 tests[2];

    vu0_box_ray_axis_x(centre, ray, ray + 1, half_extents);
    vu0_store_vf24_vf25(tests);

    if (!(tests[0].x <= 0.0f) && !(tests[1].x < 0.0f))
    {
        return false;
    }

    vu0_box_ray_axis_y();
    vu0_store_vf24_vf25(tests);

    if (!(tests[0].y <= 0.0f) && !(tests[1].y < 0.0f))
    {
        return false;
    }

    vu0_box_ray_axis_z();
    vu0_store_vf24_vf25(tests);

    if (!(tests[0].z <= 0.0f) && !(tests[1].z < 0.0f))
    {
        return false;
    }

    vu0_box_ray_cross_x();
    vu0_store_vf24(tests);

    if (tests[0].y < 0.0f)
    {
        return false;
    }

    vu0_box_ray_cross_y();
    vu0_store_vf24(tests);

    if (tests[0].x < 0.0f)
    {
        return false;
    }

    vu0_box_ray_cross_z();
    vu0_store_vf24(tests);

    if (tests[0].x < 0.0f)
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether a ray, from its origin on, passes through a sphere moved by the matrix in vf1-vf4 and scaled
 *        by vf5.x.
 * @param sphere Sphere: centre in xyz, radius in w.
 * @param ray Ray: origin, then unit direction.
 * @return Whether the ray touches the sphere.
 */
extern "C" bool func_0045CB40(const LibVector4* sphere, const LibVector4* ray)
{
    LibVector4 gap;

    vu0_sphere_ray_gap(sphere, ray, ray + 1);
    vu0_store_vf10(&gap);

    if (!(gap.w <= 0.0f))
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether a ray passes through a collision record.
 * @param record Record to test.
 * @param ray Aligned ray: origin, then direction.
 * @return Whether the record is enabled and the ray passes through it.
 */
static inline bool ray_hits_record(FieldShapeRecord20* record, const LibVector4* ray)
{
    if (record->unk0c.unk00_4)
    {
        return false;
    }

    switch (record->unk0c.unk00_0_3)
    {
    case LIB_SHAPE_KIND_BOX:
        return func_0045C910((const LibVector4*)&record->unk10, record, ray);
    case LIB_SHAPE_KIND_SPHERE:
        return func_0045CB40((const LibVector4*)&record->unk10, ray);
    default:
        return false;
    }
}

/**
 * @brief Test a ray against a shape, its records and its children, recording the first record it passes through.
 *
 * The shape's bounding sphere is checked first, with the shape's transform in vf1-vf5. The caller's vf1-vf5 come
 * back only when nothing is hit.
 * @param shape Shape to test.
 * @param ray Aligned ray: origin, then direction.
 * @return One when the ray passes through a record, otherwise zero.
 */
s32 func_0045CBE0(FieldShapeOwner18* shape, const LibVector4* ray)
{
    if (!(D_001B6288 & shape->unk08[1]))
    {
        return 0;
    }

    LibTransform* transform = (LibTransform*)shape->unk04;

    if (transform == 0)
    {
        return 0;
    }

    LibVector4 saved[8];
    LibVector4 scale;
    LibVector4 gap;

    vu0_save_vf1_vf5(saved);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    refresh_shape_transpose(transform);

    refresh_shape_scale(transform);

    scale.x = transform->unk204;
    vu0_sphere_ray_gap_with(&transform->transposed_transform, &shape->unk10, &scale, ray, ray + 1);
    vu0_store_vf10(&gap);

    if (!(gap.w <= 0.0f))
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    s32 index = shape->unk0e;

    if (index >= 0)
    {
        D_001B6574 = transform;

        if (!(D_001B6288 & shape->unk08[0]))
        {
            vu0_restore_vf1_vf5(saved);
            return 0;
        }

        FieldShapeRecord20* record = &D_001B656C[index];

        for (;;)
        {
            if (ray_hits_record(record, ray))
            {
                D_0050CB30.unk04 = shape;
                D_0050CB30.unk00 = 3;
                D_0050CB30.unk0c = record;
                D_0050CB30.unk24 = ray;
                D_0050CB30.unk14 = D_001B6574;
                return 1;
            }

            if (record->unk0c.unk00_5)
            {
                break;
            }

            record++;
        }
    }

    FieldShapeOwner18* child = shape->unk00;

    if (child == 0)
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    for (;;)
    {
        if (func_0045CBE0(child, ray))
        {
            return 1;
        }

        if (child->is_last())
        {
            vu0_restore_vf1_vf5(saved);
            return 0;
        }

        child++;
    }
}

/** Select the referenced shape record and run the two argument test. */
s32 func_0045D030(void* object, void* query)
{
    void* descriptor = *(void**)object;
    D_001B656C = (struct FieldShapeRecord20*)*(void**)((u8*)descriptor + 0xC);
    return func_0045CBE0((FieldShapeOwner18*)((u8*)descriptor + 0x30), (const LibVector4*)query);
}

/**
 * @brief Test whether a sphere touches a collision record; boxes are tested in the camera transform's space.
 * @param shape Record to test.
 * @param sphere Aligned sphere, moved by vf5-vf8 and scaled by vf9.y.
 * @param matrix Matrix already in vf5-vf8; unused.
 * @return Whether the record is enabled and touches the sphere.
 */
extern "C" bool func_0045D060(FieldShapeRecord20* shape, const LibVector4* sphere, const void* matrix)
{
    if (shape->unk0c.unk00_4)
    {
        return false;
    }

    switch (shape->unk0c.unk00_0_3)
    {
    case LIB_SHAPE_KIND_BOX:
        if (!D_001B6574->unk20e_2)
        {
            // TODO: only two quadwords are saved, but the frame only matches with room for four.
            LibVector4 registers[4];

            vu0_save_vf6_vf8(registers);
            func_004D9E70(D_001B6574);
            vu0_restore_vf6_vf8(registers);
        }

        return func_0045E240((const LibVector4*)&shape->unk10, shape, sphere, 1, &D_001B6574->inverse_transform);
    case LIB_SHAPE_KIND_SPHERE:
        return func_0045E980((const LibVector4*)&shape->unk10, sphere);
    default:
        return false;
    }
}

/** Matrix of the sphere in the last hit func_0045D140 recorded, in its first word. */
extern "C" const void* D_0050CB80[];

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
s32 func_0045D140(FieldShapeOwner18* shape, const LibVector4* sphere, const void* matrix, float scale)
{
    if (!(D_001B6288 & shape->unk08[1]))
    {
        return 0;
    }

    LibTransform* transform = (LibTransform*)shape->unk04;

    if (transform == 0)
    {
        return 0;
    }

    LibVector4 saved[12];
    LibVector4 scales;
    LibVector4 gap;

    vu0_save_vf1_vf9(saved);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    refresh_shape_transpose(transform);

    refresh_shape_scale(transform);

    scales.x = transform->unk204;
    scales.y = scale;
    vu0_sphere_sphere_gap_with(&shape->unk10, &scales, &transform->transposed_transform, sphere, matrix);
    vu0_store_vf12(&gap);

    if (!(gap.x <= 0.0f))
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    s32 index = shape->unk0e;

    if (index >= 0)
    {
        D_001B6574 = transform;

        if (!(D_001B6288 & shape->unk08[0]))
        {
            vu0_restore_vf1_vf9(saved);
            return 0;
        }

        FieldShapeRecord20* record = &D_001B656C[index];

        for (;;)
        {
            if (func_0045D060(record, sphere, matrix))
            {
                D_0050CB30.unk04 = shape;
                D_0050CB30.unk00 = 2;
                D_0050CB30.unk0c = record;
                D_0050CB30.unk20 = sphere;
                D_0050CB80[0] = matrix;
                D_0050CB30.unk14 = D_001B6574;
                return 1;
            }

            if (record->unk0c.unk00_5)
            {
                break;
            }

            record++;
        }
    }

    FieldShapeOwner18* child = shape->unk00;

    if (child == 0)
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    for (;;)
    {
        if (func_0045D140(child, sphere, matrix, scale))
        {
            return 1;
        }

        if (child->is_last())
        {
            vu0_restore_vf1_vf9(saved);
            return 0;
        }

        child++;
    }
}

/** Select the referenced shape record and run the four argument test. */
s32 func_0045D590(void* object, const LibVector4* sphere, const void* matrix, float scale)
{
    void* descriptor = *(void**)object;
    D_001B656C = (struct FieldShapeRecord20*)*(void**)((u8*)descriptor + 0xC);
    return func_0045D140((FieldShapeOwner18*)((u8*)descriptor + 0x30), sphere, matrix, scale);
}

/**
 * @brief Test whether a box touches a collision record.
 * @param record Record to test, moved by vf1-vf4.
 * @param box Aligned box block: its centre at index 2, its half extents at index 3.
 * @param inverse Aligned inverse of the box's matrix.
 * @return Whether the record is enabled and touches the box.
 */
static inline bool box_hits_record(FieldShapeRecord20* record, const LibVector4* box, const void* inverse)
{
    if (record->unk0c.unk00_4)
    {
        return false;
    }

    switch (record->unk0c.unk00_0_3)
    {
    case LIB_SHAPE_KIND_BOX:
    {
        const LibVector4* box_extents = box + 3;
        const LibVector4* box_centre = box + 2;
        return func_0045E400((const LibVector4*)&record->unk10, record, box_centre, box_extents);
    }
    case LIB_SHAPE_KIND_SPHERE:
    {
        const LibVector4* sphere = (const LibVector4*)&record->unk10;
        const LibVector4* box_extents = box + 3;
        const LibVector4* box_centre = box + 2;
        return func_0045E240(box_centre, box_extents, sphere, 0, inverse);
    }
    default:
        return false;
    }
}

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
                  float scale)
{
    if (!(D_001B6288 & shape->unk08[1]))
    {
        return 0;
    }

    LibTransform* transform = (LibTransform*)shape->unk04;

    if (transform == 0)
    {
        return 0;
    }

    LibVector4 saved[12];
    LibVector4 scales;
    LibVector4 gap;

    vu0_save_vf1_vf9(saved);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    refresh_shape_transpose(transform);
    refresh_shape_scale(transform);
    scales.x = transform->unk204;
    scales.y = scale;
    vu0_sphere_sphere_gap_with(&shape->unk10, &scales, &transform->transposed_transform, box + 2, matrix);
    vu0_store_vf12(&gap);

    if (!(gap.x <= 0.0f))
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    s32 index = shape->unk0e;

    if (index >= 0)
    {
        D_001B6574 = transform;

        if (!(D_001B6288 & shape->unk08[0]))
        {
            vu0_restore_vf1_vf9(saved);
            return 0;
        }

        FieldShapeRecord20* record = &D_001B656C[index];

        for (;;)
        {
            if (box_hits_record(record, box, inverse))
            {
                D_0050CB30.unk04 = shape;
                D_0050CB30.unk0c = record;
                D_0050CB30.unk1c = box;
                D_0050CB80[0] = matrix;
                D_0050CB30.unk00 = 1;
                D_0050CB30.unk14 = D_001B6574;
                return 1;
            }

            if (record->unk0c.unk00_5)
            {
                break;
            }

            record++;
        }
    }

    FieldShapeOwner18* child = shape->unk00;

    if (child == 0)
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    for (;;)
    {
        if (func_0045D5C0(child, box, matrix, inverse, scale))
        {
            return 1;
        }

        if (child->is_last())
        {
            vu0_restore_vf1_vf9(saved);
            return 0;
        }

        child++;
    }
}

/** Select the referenced shape record and run the five argument test. */
s32 func_0045DA90(void* object, const LibVector4* box, const void* matrix, const void* inverse, float scale)
{
    void* descriptor = *(void**)object;
    D_001B656C = (struct FieldShapeRecord20*)*(void**)((u8*)descriptor + 0xC);
    return func_0045D5C0((FieldShapeOwner18*)((u8*)descriptor + 0x30), box, matrix, inverse, scale);
}

/**
 * @brief Bring a shape transform's matrices up to date and copy out its transpose and inverse.
 * @param transform Shape transform.
 * @param transposed Receives the transpose of the base matrix.
 * @param inverse Receives the inverse matrix.
 * @return The transform's largest axis scale.
 */
extern "C" float func_0045DAC0(LibTransform* transform, LibMatrix44Value* transposed, LibMatrix44Value* inverse)
{
    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    refresh_shape_transpose(transform);
    *transposed = transform->transposed_transform;

    if (!transform->unk20e_2)
    {
        func_004D9E70(transform);
    }

    *inverse = transform->inverse_transform;
    refresh_shape_scale(transform);
    return transform->unk204;
}

/**
 * @brief Work out where the last recorded hit touched.
 *
 * Ray hits are clipped again and segment hits use the recorded fractions; other hits take, on each axis, the middle
 * of the overlap between the two shapes' moved boxes.
 * @param points Receives the contact points.
 * @return How many points were stored.
 */
extern "C" s32 func_0045DCC0(LibVector4* points)
{
    FieldShapeRecord20* first = (FieldShapeRecord20*)D_0050CB30.unk0c;
    FieldShapeRecord20* second = (FieldShapeRecord20*)D_0050CB30.unk10;
    FieldShapeRecordInfo& first_info = first->unk0c;
    FieldShapeRecordInfo& second_info = second->unk0c;

    if (D_0050CB30.unk00 == 3)
    {
        switch (first_info.unk00_0_3)
        {
        case LIB_SHAPE_KIND_BOX:
            return func_0045C420((const LibVector4*)&first->unk10, (const float*)first,
                                 (const LibVector4*)D_0050CB30.unk24, points);
        case LIB_SHAPE_KIND_SPHERE:
            return func_0045C770((const LibVector4*)&first->unk10, (const LibVector4*)D_0050CB30.unk24, points);
        }
    }
    else if (D_0050CB30.unk00 == 4)
    {
        *(FieldVec4B*)points = *(const FieldVec4B*)D_0050CB30.unk28;
        return 1;
    }
    else if (D_0050CB30.unk00 == 5)
    {
        s32 count = 0;

        const float* fractions = D_0050CB70;
        const void* start = D_0050CB30.unk2c;
        const void* end = D_0050CB30.unk30;
        vu0_segment_load(fractions, start, end);

        if ((!(D_0050CB70[0] <= 0.0f) && D_0050CB70[0] < 1.0f) ||
            (D_0050CB70[0] <= 0.0f && !(D_0050CB70[1] < 1.0f)) || (!(D_0050CB70[0] < 1.0f) && D_0050CB70[1] <= 0.0f))
        {
            vu0_segment_point_x();
            vu0_store_vf16(&points[count]);
            count++;
        }

        if ((!(D_0050CB70[1] <= 0.0f) && D_0050CB70[1] < 1.0f) ||
            (D_0050CB70[0] <= 0.0f && !(D_0050CB70[1] < 1.0f)) || (!(D_0050CB70[0] < 1.0f) && D_0050CB70[1] <= 0.0f))
        {
            vu0_segment_point_y();
            vu0_store_vf16(&points[count]);
            count++;
        }

        return count;
    }

    FieldVec4B first_extents;
    FieldVec4B second_extents;
    LibVector4 first_centre;
    LibVector4 second_centre;
    LibVector4 first_size;
    LibVector4 second_size;
    const void* second_matrix;
    const void* second_position;

    switch (first_info.unk00_0_3)
    {
    case LIB_SHAPE_KIND_BOX:
        first_extents = *(const FieldVec4B*)first;
        break;
    case LIB_SHAPE_KIND_SPHERE:
    {
        float radius = first->unk00;
        first_extents.x = radius;
        first_extents.y = radius;
        first_extents.z = radius;
        break;
    }
    }

    switch (D_0050CB30.unk00)
    {
    case 0:
    {
        second_position = &second->unk10;
        LibTransform* second_transform = static_cast<LibTransform*>(D_0050CB30.unk18);
        second_matrix = &second_transform->transposed_transform;

        switch (second_info.unk00_0_3)
        {
        case LIB_SHAPE_KIND_BOX:
            second_extents = *(const FieldVec4B*)second;
            break;
        case LIB_SHAPE_KIND_SPHERE:
        {
            float radius = second->unk00;
            second_extents.x = radius;
            second_extents.y = radius;
            second_extents.z = radius;
            break;
        }
        }

        break;
    }
    case 1:
    {
        const LibVector4* box = (const LibVector4*)D_0050CB30.unk1c;
        second_position = box + 2;
        second_extents = *(const FieldVec4B*)(box + 3);
        second_matrix = D_0050CB80[0];
        break;
    }
    case 2:
    {
        const LibVector4* sphere = (const LibVector4*)D_0050CB30.unk20;
        second_extents.x = sphere->w;
        second_extents.y = sphere->w;
        second_extents.z = sphere->w;
        second_position = sphere;
        second_matrix = D_0050CB80[0];
        break;
    }
    }

    vu0_move_box_pair(&first_extents, &second_extents, &first->unk10,
                      &static_cast<LibTransform*>(D_0050CB30.unk14)->transposed_transform, second_position,
                      second_matrix);
    vu0_store_box_pair(&first_centre, &second_centre, &first_size, &second_size);

    if (first_centre.x < second_centre.x)
    {
        points->x = 0.5f * ((second_centre.x - second_size.x) + (first_centre.x + first_size.x));
    }
    else
    {
        points->x = 0.5f * ((second_centre.x + second_size.x) + (first_centre.x - first_size.x));
    }

    if (first_centre.y < second_centre.y)
    {
        points->y = 0.5f * ((second_centre.y - second_size.y) + (first_centre.y + first_size.y));
    }
    else
    {
        points->y = 0.5f * ((second_centre.y + second_size.y) + (first_centre.y - first_size.y));
    }

    if (first_centre.z < second_centre.z)
    {
        points->z = 0.5f * ((second_centre.z - second_size.z) + (first_centre.z + first_size.z));
    }
    else
    {
        points->z = 0.5f * ((second_centre.z + second_size.z) + (first_centre.z - first_size.z));
    }

    return 1;
}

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
                   const void* matrix)
{
    LibVector4 local;
    LibVector4 smallest;
    LibVector4 largest;

    vu0_load_vf16_vf19(matrix);
    vu0_load_vf13(sphere);

    if (second)
    {
        vu0_move_vf13_by_vf5();
        vu0_scale_vf13_radius_y();
    }
    else
    {
        vu0_move_vf13_by_vf1();
        vu0_scale_vf13_radius_x();
    }

    vu0_sphere_into_box_space();
    vu0_store_vf14(&local);
    vu0_load_vf15(centre);
    vu0_load_vf16(half_extents);

    if (second)
    {
        vu0_scale_vf16_x();
    }
    else
    {
        vu0_scale_vf16_y();
    }

    vu0_box_corners();
    float distance = 0.0f;
    vu0_store_box_corners(&largest, &smallest);

    if (local.x < smallest.x)
    {
        float delta = local.x - smallest.x;
        distance += delta * delta;
    }
    else if (!(local.x <= largest.x))
    {
        float delta = local.x - largest.x;
        distance += delta * delta;
    }

    if (local.y < smallest.y)
    {
        float delta = local.y - smallest.y;
        distance += delta * delta;
    }
    else if (!(local.y <= largest.y))
    {
        float delta = local.y - largest.y;
        distance += delta * delta;
    }

    if (local.z < smallest.z)
    {
        float delta = local.z - smallest.z;
        distance += delta * delta;
    }
    else if (!(local.z <= largest.z))
    {
        float delta = local.z - largest.z;
        distance += delta * delta;
    }

    return distance <= local.w;
}

/**
 * @brief Test whether two boxes, moved by the matrices in vf1-vf4 and vf5-vf8 and scaled by vf9.x and vf9.y,
 *        overlap, by their fifteen separating axes.
 * @param first_centre First box centre.
 * @param first_half_extents Aligned half extents of the first box in xyz.
 * @param second_centre Second box centre.
 * @param second_half_extents Aligned half extents of the second box in xyz.
 * @return Whether no axis separates them.
 */
bool func_0045E400(const LibVector4* first_centre, const void* first_half_extents, const LibVector4* second_centre,
                   const void* second_half_extents)
{
    LibVector4 distance;
    LibVector4 extent;

    vu0_box_box_axis_1(first_centre, first_half_extents, second_centre, second_half_extents);
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.x <= extent.x))
    {
        return false;
    }

    vu0_box_box_axis_2();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.y <= extent.y))
    {
        return false;
    }

    vu0_box_box_axis_3();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.z <= extent.z))
    {
        return false;
    }

    vu0_box_box_axis_4();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.x <= extent.x) || !(distance.y <= extent.y) || !(distance.z <= extent.z))
    {
        return false;
    }

    vu0_box_box_axis_5();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.x <= extent.x))
    {
        return false;
    }

    vu0_box_box_axis_6();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.y <= extent.y))
    {
        return false;
    }

    vu0_box_box_axis_7();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.z <= extent.z))
    {
        return false;
    }

    vu0_box_box_axis_8();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.x <= extent.x))
    {
        return false;
    }

    vu0_box_box_axis_9();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.y <= extent.y))
    {
        return false;
    }

    vu0_box_box_axis_10();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.z <= extent.z))
    {
        return false;
    }

    vu0_box_box_axis_11();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.x <= extent.x))
    {
        return false;
    }

    vu0_box_box_axis_12();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.y <= extent.y))
    {
        return false;
    }

    vu0_box_box_axis_13();
    vu0_store_box_box_axis(&distance, &extent);

    if (!(distance.z <= extent.z))
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether two spheres, moved by the matrices in vf1-vf4 and vf5-vf8 and scaled by vf9.x and vf9.y, touch.
 * @param first First sphere: centre in xyz, radius in w.
 * @param second Second sphere.
 * @return Whether they overlap or touch.
 */
extern "C" bool func_0045E980(const LibVector4* first, const LibVector4* second)
{
    LibVector4 gap;

    vu0_sphere_sphere_gap(first, second);
    vu0_store_vf11(&gap);

    if (!(gap.x <= 0.0f))
    {
        return false;
    }

    return true;
}

/** Transform of the second shape in a two-shape test. */
extern "C" LibTransform* D_001B6578;

/**
 * @brief Test whether two collision records touch; boxes are tested in their owners' transform space.
 * @param first First record, moved by vf1-vf4 and scaled by vf9.x.
 * @param second Second record, moved by vf5-vf8 and scaled by vf9.y.
 * @return Whether both records are enabled and touch.
 */
extern "C" bool func_0045EA10(FieldShapeRecord20* first, FieldShapeRecord20* second)
{
    FieldShapeRecordInfo& first_info = first->unk0c;
    FieldShapeRecordInfo& second_info = second->unk0c;

    if (first_info.unk00_4 || second_info.unk00_4)
    {
        return false;
    }

    switch (first_info.unk00_0_3)
    {
    case LIB_SHAPE_KIND_BOX:
        switch (second_info.unk00_0_3)
        {
        case LIB_SHAPE_KIND_BOX:
        {
            const LibVector4* second_centre = (const LibVector4*)&second->unk10;
            const LibVector4* first_centre = (const LibVector4*)&first->unk10;
            return func_0045E400(first_centre, first, second_centre, second);
        }
        case LIB_SHAPE_KIND_SPHERE:
            if (!D_001B6574->unk20e_2)
            {
                // TODO: only two quadwords are saved, but the frame only matches with room for four.
                LibVector4 registers[4];

                vu0_save_vf6_vf8(registers);
                func_004D9E70(D_001B6574);
                vu0_restore_vf6_vf8(registers);
            }

            return func_0045E240((const LibVector4*)&first->unk10, first, (const LibVector4*)&second->unk10, 1,
                                 &D_001B6574->inverse_transform);
        }

        break;
    case LIB_SHAPE_KIND_SPHERE:
        switch (second_info.unk00_0_3)
        {
        case LIB_SHAPE_KIND_BOX:
            if (!D_001B6578->unk20e_2)
            {
                LibVector4 registers[4];

                vu0_save_vf6_vf8(registers);
                func_004D9E70(D_001B6578);
                vu0_restore_vf6_vf8(registers);
            }

            return func_0045E240((const LibVector4*)&second->unk10, second, (const LibVector4*)&first->unk10, 0,
                                 &D_001B6578->inverse_transform);
        case LIB_SHAPE_KIND_SPHERE:
        {
            const LibVector4* second_sphere = (const LibVector4*)&second->unk10;
            const LibVector4* first_sphere = (const LibVector4*)&first->unk10;
            return func_0045E980(first_sphere, second_sphere);
        }
        }

        break;
    }

    return false;
}

/** Shape mask of the second shape in a two-shape test. */
extern "C" u8 D_001B628C;

/**
 * @brief Test two shapes, their records and their children against each other, recording the first touching pair.
 *
 * The bounding spheres are checked first, with the first shape's transform in vf1-vf4 and the second's in vf5-vf8.
 * The caller's vf1-vf9 come back only when nothing is hit.
 * @param first First shape.
 * @param second Second shape.
 * @return One when a pair of records touch, otherwise zero.
 */
s32 func_0045EBD0(FieldShapeOwner18* first, FieldShapeOwner18* second)
{
    if (!(D_001B6288 & first->unk08[1]) || !(D_001B628C & second->unk08[1]))
    {
        return 0;
    }

    LibTransform* first_transform = (LibTransform*)first->unk04;
    LibTransform* second_transform = (LibTransform*)second->unk04;

    if (first_transform == 0)
    {
        return 0;
    }

    if (second_transform == 0)
    {
        return 0;
    }

    LibVector4 saved[12];
    LibVector4 scales;
    LibVector4 gap;

    vu0_save_vf1_vf9(saved);

    if (!first_transform->matrix_ready)
    {
        first_transform->update_transform_matrix();
    }

    if (!second_transform->matrix_ready)
    {
        second_transform->update_transform_matrix();
    }

    refresh_shape_transpose(first_transform);
    refresh_shape_transpose(second_transform);
    refresh_shape_scale(first_transform);
    refresh_shape_scale(second_transform);

    scales.x = first_transform->unk204;
    scales.y = second_transform->unk204;
    vu0_sphere_sphere_gap_with(&first->unk10, &scales, &first_transform->transposed_transform, &second->unk10,
                               &second_transform->transposed_transform);
    vu0_store_vf12(&gap);

    if (!(gap.x <= 0.0f))
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    s32 first_index = first->unk0e;
    s16 second_index = second->unk0e;

    if (first_index >= 0 && second_index >= 0)
    {
        D_001B6574 = first_transform;
        D_001B6578 = second_transform;

        if (!(D_001B6288 & first->unk08[0]) || !(D_001B628C & second->unk08[0]))
        {
            vu0_restore_vf1_vf9(saved);
            return 0;
        }

        FieldShapeRecord20* first_record = &D_001B656C[first_index];

        for (;;)
        {
            FieldShapeRecord20* second_record = &D_001B6570[second_index];

            for (;;)
            {
                if (func_0045EA10(first_record, second_record))
                {
                    D_0050CB30.unk04 = first;
                    D_0050CB30.unk08 = second;
                    D_0050CB30.unk0c = first_record;
                    D_0050CB30.unk10 = second_record;
                    D_0050CB30.unk00 = 0;
                    D_0050CB30.unk14 = D_001B6574;
                    D_0050CB30.unk18 = D_001B6578;
                    return 1;
                }

                if (second_record->unk0c.unk00_5)
                {
                    break;
                }

                second_record++;
            }

            if (first_record->unk0c.unk00_5)
            {
                break;
            }

            first_record++;
        }
    }

    FieldShapeOwner18* first_child = first->unk00;
    FieldShapeOwner18* second_child = second->unk00;

    if (first_child != 0 && second_child != 0)
    {
        for (;;)
        {
            if (func_0045EBD0(first, second_child))
            {
                return 1;
            }

            if (second_child->is_last())
            {
                break;
            }

            second_child++;
        }

        for (;;)
        {
            if (func_0045EBD0(first_child, second))
            {
                return 1;
            }

            if (first_child->is_last())
            {
                break;
            }

            first_child++;
        }
    }
    else if (first_child != 0)
    {
        for (;;)
        {
            if (func_0045EBD0(first_child, second))
            {
                return 1;
            }

            if (first_child->is_last())
            {
                break;
            }

            first_child++;
        }
    }
    else if (second_child != 0)
    {
        for (;;)
        {
            if (func_0045EBD0(first, second_child))
            {
                return 1;
            }

            if (second_child->is_last())
            {
                break;
            }

            second_child++;
        }
    }

    vu0_restore_vf1_vf9(saved);
    return 0;
}

/**
 * @brief Test whether a transform's transpose of its combined matrix is current.
 * @param transform Transform.
 * @return Whether the transpose is current.
 */
static inline bool transform_transpose_current(const LibTransform* transform)
{
    return transform->unk20e_0;
}

/**
 * @brief Rebuild a transform's transpose of its combined matrix unless it is current.
 * @param transform Transform.
 */
static inline void refresh_transform_transpose(LibTransform* transform)
{
    if (!transform_transpose_current(transform))
    {
        transform->unk20e_0 = 1;
        transform->unk20e_1 = 0;
        ee_transpose_matrix(&transform->transposed_transform, &transform->transform);
    }
}

/**
 * @brief Load two shapes' matrices into vf1-vf4 and vf5-vf8 and their largest axis scales into vf9.
 * @param first First shape.
 * @param second Second shape.
 */
extern "C" void func_0045F2B0(FieldShapeOwner18* first, FieldShapeOwner18* second)
{
    LibTransform* first_transform = (LibTransform*)first->unk04;
    LibTransform* second_transform = (LibTransform*)second->unk04;

    if (first_transform != 0 && second_transform != 0)
    {
        LibVector4 scales;

        if (!first_transform->matrix_ready)
        {
            first_transform->update_transform_matrix();
        }

        if (!second_transform->matrix_ready)
        {
            second_transform->update_transform_matrix();
        }

        refresh_transform_transpose(first_transform);
        refresh_transform_transpose(second_transform);
        refresh_shape_scale(first_transform);
        refresh_shape_scale(second_transform);
        scales.x = first_transform->unk204;
        scales.y = second_transform->unk204;
        vu0_load_shape_pair(&first_transform->transposed_transform, &second_transform->transposed_transform, &scales);
    }
}

/**
 * @brief Publish the two bound shape record arrays for subsequent predicates.
 * @param first First shape resource storage.
 * @param second Second shape resource storage.
 */
void func_0045F580(void* first, void* second)
{
    D_001B656C = (struct FieldShapeRecord20*)*(void**)(*(u8**)first + 0xC);
    D_001B6570 = (struct FieldShapeRecord20*)*(void**)(*(u8**)second + 0xC);
}

/**
 * @brief Run func_0045EBD0 on the objects referenced by the first words of two objects.
 *
 * The word at offset 0xC of each referenced object is stored in a global first.
 * @param object Object whose first word refers to the first tested object.
 * @param other Object whose first word refers to the second tested object.
 * @return The func_0045EBD0 result.
 */
s32 func_0045F5A0(void* object, void* other)
{
    u8* first = *(u8**)object;
    u8* second = *(u8**)other + 0x30;
    D_001B656C = (struct FieldShapeRecord20*)*(void**)(first + 0xC);
    D_001B6570 = (struct FieldShapeRecord20*)*(void**)(*(u8**)other + 0xC);
    return func_0045EBD0((FieldShapeOwner18*)(first + 0x30), (FieldShapeOwner18*)second);
}

/** Matrix func_0045F5E0 resets. */
extern "C" LibMatrix44Value D_0050CAF0;

/** @brief Reset D_0050CAF0 to the identity matrix. */
extern "C" void func_0045F5E0()
{
    D_0050CAF0.set_identity();
}

void func_0045F600(void* object)
{
}

void func_0045F610(void* object)
{
}

void func_0045F620(void* object)
{
}

void func_0045F630(void* object)
{
}

void func_0045F640(void* object)
{
}

void func_0045F650(void* object)
{
}

/** @brief Destroy the panel. */
inline LibClass1722E0::~LibClass1722E0()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

/** @brief Destroy the widget. */
inline LibClass175170::~LibClass175170()
{
}

/** @brief Release the widget storage and destroy its bases. */
inline ItemCreationClass175030::~ItemCreationClass175030()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172600::~ItemCreationClass172600()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172870::~ItemCreationClass172870()
{
}

// TODO: The cursor's destructor inlines LibCallbackTransform's (which text_0044ABE0 keeps out of line) but not
// LibClass172000's, so the base destructor is only inline in this unit and the inline depth is one here.
inline LibCallbackTransform::~LibCallbackTransform()
{
}
