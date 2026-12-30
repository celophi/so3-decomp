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
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/indicators_inlines.h"
#include "overlays/lib/marker_inlines.h"
#include "sdk/main/libm_guess_0013F3E0.h"

/**
 * @brief Return a shape's record at an offset from its first record.
 * @param shape Shape descriptor.
 * @param records Record array of the shape data.
 * @param offset Record offset from the shape's first record.
 * @return The record, or null when the shape has no records.
 */
static inline FieldShapeRecord* shape_record_at(FieldShapeDescriptor* shape, FieldShapeRecord* records, s32 offset)
{
    return shape->record_index == -1 ? 0 : &records[shape->record_index + offset];
}

/**
 * @brief Count the children of a shape.
 * @param shape Shape descriptor.
 * @return Number of child shapes.
 */
static inline s32 shape_child_count(FieldShapeDescriptor* shape)
{
    s32 count = 0;
    FieldShapeDescriptor* child = shape->children;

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
static inline FieldShapeDescriptor* shape_child_at(FieldShapeDescriptor* shape, s32 index)
{
    FieldShapeDescriptor* child = shape->children;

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
 * @param name Shape name, compared over sixteen characters.
 * @param offset Record offset from the shape's first record.
 * @return The record, or null when the data is not bound, no shape has the name or the shape has no records.
 */
FieldShapeRecord* FieldShapeResource::func_0045AE10(const char* name, s32 offset)
{
    FieldShapeAttributes* data = this->data;

    if (!(data->prefix.flags & LIB_SHAPE_DATA_BOUND))
    {
        return 0;
    }

    FieldShapeDescriptor* shape = reinterpret_cast<FieldShapeDescriptor*>(data + 1);
    FieldShapeRecord* records = data->prefix.records;
    s32 count = data->prefix.shape_count;

    for (s32 i = 0; i < count; i++)
    {
        if (lib_compare_bounded_strings(name, this->data->prefix.entries[shape->entry_index].name.text,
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
 * @param shape First shape of the sibling run.
 * @param id Record identifier.
 * @param flag New flag value.
 */
void FieldShapeResource::func_0045AF10(FieldShapeDescriptor* shape, u16 id, s32 flag)
{
    FieldShapeRecord* records = data->prefix.records;

    while (shape)
    {
        if (shape->record_index != -1)
        {
            FieldShapeRecord* record = &records[shape->record_index];

            for (;;)
            {
                FieldShapeRecordInfo* info = &record->info;

                if (record->info.id == id)
                {
                    info->every_third_frame = flag;
                    return;
                }

                if (info->is_last)
                {
                    break;
                }

                record++;
            }
        }

        s32 count = shape_child_count(shape);

        for (s32 i = 0; i < count; i++)
        {
            func_0045AF10(shape_child_at(shape, i), id, flag);
        }

        if (shape->is_last())
        {
            return;
        }

        shape++;
    }
}

/**
 * @brief Set the every-third-frame flag of the record with the given identifier anywhere in the shape data.
 * @param id Record identifier.
 * @param flag New flag value.
 */
void FieldShapeResource::set_record_every_third_frame(s32 id, s32 flag)
{
    func_0045AF10(reinterpret_cast<FieldShapeDescriptor*>(data + 1), id, flag);
}

/**
 * @brief Bind shape data: turn its offsets into pointers once and look up each shape's transform by name.
 * @param storage Shape resource storage.
 * @param manager Entry table searched for the shape names.
 */
void bind_shape_transforms(FieldShapeResource* storage, LibScene* manager)
{
    if (!(storage->data->prefix.flags & LIB_SHAPE_DATA_BOUND))
    {
        storage->data->prefix.entries =
            reinterpret_cast<FieldShapeNameEntry*>(reinterpret_cast<u8*>(storage->data) + reinterpret_cast<s32>(storage->data->prefix.entries));
        storage->data->prefix.records =
            reinterpret_cast<FieldShapeRecord*>(reinterpret_cast<u8*>(storage->data) + reinterpret_cast<s32>(storage->data->prefix.records));
    }

    FieldShapeDescriptor* shape = reinterpret_cast<FieldShapeDescriptor*>(storage->data + 1);
    s32 count = storage->data->prefix.shape_count;

    for (s32 i = 0; i < count; i++)
    {
        if (!(storage->data->prefix.flags & LIB_SHAPE_DATA_BOUND) && shape->children)
        {
            shape->children = reinterpret_cast<FieldShapeDescriptor*>(reinterpret_cast<u8*>(storage->data) + reinterpret_cast<s32>(shape->children));
        }

        shape->transform = static_cast<LibTransformOwner*>(
            manager->lib_find_named_entry_cached(storage->data->prefix.entries[shape->entry_index].name.text, 0));
        shape++;
    }

    storage->data->prefix.flags |= LIB_SHAPE_DATA_BOUND;
}

/**
 * @brief Bind shape storage to a resource, freeing the previous one unless it was borrowed, and find its attribute
 *        chunk.
 * @param storage Shape resource storage.
 * @param resource Resource chunks; the storage borrows them.
 * @return One when an attribute chunk was found, otherwise zero.
 */
s32 bind_shape_resource(FieldShapeResource* storage, void* resource)
{
    if (!storage->borrowed)
    {
        ::operator delete(storage->buffer);
    }

    storage->borrowed = 1;
    storage->buffer = resource;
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

    storage->data = reinterpret_cast<FieldShapeAttributes*>(chunk + 1);
    return 1;
}

/**
 * @brief Return one child of a shape.
 * @param shape Shape descriptor.
 * @param index Child index.
 * @return The child, or null when the shape has fewer children.
 */
FieldShapeDescriptor* shape_child(FieldShapeDescriptor* shape, s32 index)
{
    return shape_child_at(shape, index);
}

/**
 * @brief Count the children of a shape.
 * @param shape Shape descriptor.
 * @return Number of child shapes.
 */
s32 count_shape_children(FieldShapeDescriptor* shape)
{
    return shape_child_count(shape);
}

/** Fractions along the segment where the last segment test found it enters and leaves a record. */
extern float g_shape_test_segment_fractions[];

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
 * @brief Test whether a segment touches a box moved by the matrix in vf1-vf4, its half extents grown by vf5.y,
 *        recording where it enters and leaves.
 * @param half_extents Aligned half extents in xyz.
 * @param start Aligned segment start.
 * @param end Aligned segment end.
 * @return Whether the segment touches the box.
 */
bool LibVector4::func_0045B360(const void* half_extents, const LibVector4* start, const LibVector4* end) const
{
    LibVector4 extents;
    LibVector4 offset;
    LibVector4 direction;

    vu0_box_segment_offset(this, start, end, half_extents);
    g_shape_test_segment_fractions[0] = -LIB_FLOAT_INFINITY;
    g_shape_test_segment_fractions[1] = LIB_FLOAT_INFINITY;
    vu0_store_vf17(&extents);
    vu0_segment_direction();
    vu0_box_ray_project();
    vu0_store_box_ray_projection(&offset, &direction);
    float start_near = g_shape_test_segment_fractions[0];
    float start_far = g_shape_test_segment_fractions[1];

    bool clip_z = false;
    bool clip_z_low = false;
    bool clip_y = false;
    bool clip_y_low = false;
    bool clip_x = false;

    if (clip_ray_to_slab(&g_shape_test_segment_fractions[0], &g_shape_test_segment_fractions[1], direction.x, -offset.x - extents.x) &&
        clip_ray_to_slab(&g_shape_test_segment_fractions[0], &g_shape_test_segment_fractions[1], -direction.x, offset.x - extents.x))
    {
        clip_x = true;
    }

    if (clip_x && clip_ray_to_slab(&g_shape_test_segment_fractions[0], &g_shape_test_segment_fractions[1], direction.y, -offset.y - extents.y))
    {
        clip_y_low = true;
    }

    if (clip_y_low && clip_ray_to_slab(&g_shape_test_segment_fractions[0], &g_shape_test_segment_fractions[1], -direction.y, offset.y - extents.y))
    {
        clip_y = true;
    }

    if (clip_y && clip_ray_to_slab(&g_shape_test_segment_fractions[0], &g_shape_test_segment_fractions[1], direction.z, -offset.z - extents.z))
    {
        clip_z_low = true;
    }

    if (clip_z_low && clip_ray_to_slab(&g_shape_test_segment_fractions[0], &g_shape_test_segment_fractions[1], -direction.z, offset.z - extents.z))
    {
        clip_z = true;
    }

    bool hit = clip_z != false && (g_shape_test_segment_fractions[0] != start_near || g_shape_test_segment_fractions[1] != start_far);

    if (hit)
    {
        if (!(g_shape_test_segment_fractions[0] <= 0.0f) && g_shape_test_segment_fractions[0] < 1.0f)
        {
            return true;
        }

        if (!(g_shape_test_segment_fractions[1] <= 0.0f) && g_shape_test_segment_fractions[1] < 1.0f)
        {
            return true;
        }

        if (g_shape_test_segment_fractions[0] <= 0.0f && !(g_shape_test_segment_fractions[1] < 1.0f))
        {
            return true;
        }

        if (!(g_shape_test_segment_fractions[0] < 1.0f) && g_shape_test_segment_fractions[1] <= 0.0f)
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
 * @param start Aligned segment start.
 * @param end Aligned segment end.
 * @return Whether the segment touches the sphere.
 */
bool LibVector4::func_0045B740(const LibVector4* start, const LibVector4* end) const
{
    LibVector4 discriminant;
    LibVector4 enter;
    LibVector4 leave;

    vu0_segment_sphere_setup(this, start, end);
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

    g_shape_test_segment_fractions[0] = enter.x;
    g_shape_test_segment_fractions[1] = leave.x;
    return true;
}

/** Radius every segment test adds to the spheres it checks. */
extern float D_001B6568;

/**
 * @brief Test whether a segment touches a collision record.
 * @param record Record to test.
 * @param start Aligned segment start.
 * @param end Aligned segment end.
 * @return Whether the record is enabled and the segment touches it.
 */
static inline bool segment_hits_record(FieldShapeRecord* record, const LibVector4* start, const LibVector4* end)
{
    if (record->info.every_third_frame)
    {
        return false;
    }

    switch (record->info.shape_type)
    {
    case LIB_SHAPE_KIND_BOX:
        return ((const LibVector4*)&record->centre)->func_0045B360(record, start, end);
    case LIB_SHAPE_KIND_SPHERE:
        return ((const LibVector4*)&record->centre)->func_0045B740(start, end);
    default:
        return false;
    }
}

bool shape_hits_segment(FieldShapeDescriptor* shape, const LibVector4* start, const LibVector4* end)
{
    if (!(g_shape_test_mask & shape->shape_masks[1]))
    {
        return 0;
    }

    LibTransform* transform = (LibTransform*)shape->transform;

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
    const LibVector4* bound = (const LibVector4*)&shape->bounding_sphere;
    scale.x = transform->max_scale;
    scale.y = D_001B6568;
    vu0_load_matrix_and_scale(&transform->transposed_transform, &scale);

    if (!bound->func_0045B740(start, end))
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    s32 index = shape->record_index;

    if (index >= 0)
    {
        g_shape_test_transform = transform;

        if (!(g_shape_test_mask & shape->shape_masks[0]))
        {
            vu0_restore_vf1_vf5(saved);
            return 0;
        }

        FieldShapeRecord* record = &g_shape_test_records[index];

        for (;;)
        {
            if (segment_hits_record(record, start, end))
            {
                g_last_shape_test.owner = shape;
                g_last_shape_test.test_kind = LIB_SHAPE_TEST_SEGMENT;
                g_last_shape_test.record = record;
                g_last_shape_test.segment_start = start;
                g_last_shape_test.segment_end = end;
                g_last_shape_test.transform = g_shape_test_transform;
                return 1;
            }

            if (record->info.is_last)
            {
                break;
            }

            record++;
        }
    }

    FieldShapeDescriptor* child = shape->children;

    if (child == 0)
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    for (;;)
    {
        if (shape_hits_segment(child, start, end))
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
 * @brief Test whether the line between two points crosses one of an object's collision shapes.
 * @param object Object whose first word points at its collision data.
 * @param start Aligned start of the line.
 * @param end Aligned end of the line.
 * @return True when it hits a shape.
 */
bool collision_hits_segment(void* object, void* start, void* end)
{
    void* descriptor = *(void**)object;
    g_shape_test_records = (struct FieldShapeRecord*)*(void**)((u8*)descriptor + 0xC);
    return shape_hits_segment((FieldShapeDescriptor*)((u8*)descriptor + 0x30), (const LibVector4*)start,
                         (const LibVector4*)end);
}

/**
 * @brief Test whether a point moved by a matrix lies inside an axis-aligned box whose half extents are scaled by vf5.x.
 * @param half_extents Aligned half extents in xyz.
 * @param point Aligned point to test.
 * @param matrix Aligned matrix that moves the point into the box's space.
 * @return Whether the point is inside (or on) the box.
 */
bool LibVector4::func_0045BD50(const void* half_extents, const LibVector4* point, const LibMatrix44Value* matrix) const
{
    LibVector4 local;
    LibVector4 extents;

    vu0_box_point_local(point, matrix, half_extents);
    vu0_store_vf14(&local);
    vu0_store_vf30(&extents);

    if (!(x - extents.x <= local.x))
    {
        return false;
    }

    if (x + extents.x < local.x)
    {
        return false;
    }

    if (!(y - extents.y <= local.y))
    {
        return false;
    }

    if (y + extents.y < local.y)
    {
        return false;
    }

    if (!(z - extents.z <= local.z))
    {
        return false;
    }

    if (z + extents.z < local.z)
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether a point is inside a sphere moved by the matrix in vf1-vf4 and scaled by vf5.x.
 * @param point Point to test.
 * @return Whether the point is inside (or on) the sphere.
 */
bool LibVector4::func_0045BE60(const LibVector4* point) const
{
    LibVector4 margin;

    vu0_sphere_point_margin(this, point);
    vu0_store_vf10(&margin);

    if (margin.w < 0.0f)
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether a point lies inside a collision shape; boxes are tested in the camera transform's space.
 * @param point Aligned point to test.
 * @return Whether the shape is enabled and contains the point.
 */
bool FieldShapeRecord::contains_point(const LibVector4* point)
{
    if (info.every_third_frame)
    {
        return false;
    }

    switch (info.shape_type)
    {
    case LIB_SHAPE_KIND_BOX:
        if (!g_shape_test_transform->inverse_current)
        {
            // TODO: only two quadwords are saved, but the frame only matches with room for four.
            LibVector4 registers[4];

            vu0_save_vf6_vf8(registers);
            g_shape_test_transform->update_inverse();
            vu0_restore_vf6_vf8(registers);
        }

        return ((const LibVector4*)&this->centre)->func_0045BD50(this, point, &g_shape_test_transform->inverse_transform);
    case LIB_SHAPE_KIND_SPHERE:
        return ((const LibVector4*)&this->centre)->func_0045BE60(point);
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
s32 shape_hits_point(FieldShapeDescriptor* shape, const LibVector4* query)
{
    if (!(g_shape_test_mask & shape->shape_masks[1]))
    {
        return 0;
    }

    LibTransform* transform = (LibTransform*)shape->transform;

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

    scale.x = transform->max_scale;
    vu0_sphere_point_margin_with(&transform->transposed_transform, &shape->bounding_sphere, &scale, query);
    vu0_store_vf10(&margin);

    if (margin.w < 0.0f)
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    s32 index = shape->record_index;

    if (index >= 0)
    {
        g_shape_test_transform = transform;

        if (!(g_shape_test_mask & shape->shape_masks[0]))
        {
            vu0_restore_vf1_vf5(saved);
            return 0;
        }

        FieldShapeRecord* record = &g_shape_test_records[index];

        for (;;)
        {
            if (record->contains_point(query))
            {
                g_last_shape_test.owner = shape;
                g_last_shape_test.test_kind = LIB_SHAPE_TEST_POINT;
                g_last_shape_test.record = record;
                g_last_shape_test.test_point = query;
                g_last_shape_test.transform = g_shape_test_transform;
                return 1;
            }

            if (record->info.is_last)
            {
                break;
            }

            record++;
        }
    }

    FieldShapeDescriptor* child = shape->children;

    if (child == 0)
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    for (;;)
    {
        if (shape_hits_point(child, query))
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
s32 clip_ray_to_slab(float* near_fraction, float* far_fraction, float direction, float distance)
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
 * @param half_extents Box half extents.
 * @param ray Aligned ray: origin, then direction.
 * @param points Receives the entry point, then the exit point when the ray leaves the box.
 * @return How many points were stored.
 */
s32 LibVector4::func_0045C420(const float* half_extents, const LibVector4* ray, LibVector4* points) const
{
    LibVector4 fractions;
    LibVector4 offset;
    LibVector4 direction;

    vu0_box_ray_offset(ray, this, ray + 1);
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

    if (clip_ray_to_slab(&fractions.x, &fractions.y, direction.x, -offset.x - half_extents[0]) &&
        clip_ray_to_slab(&fractions.x, &fractions.y, -direction.x, offset.x - half_extents[0]))
    {
        clip_x = true;
    }

    if (clip_x && clip_ray_to_slab(&fractions.x, &fractions.y, direction.y, -offset.y - half_extents[1]))
    {
        clip_y_low = true;
    }

    if (clip_y_low && clip_ray_to_slab(&fractions.x, &fractions.y, -direction.y, offset.y - half_extents[1]))
    {
        clip_y = true;
    }

    if (clip_y && clip_ray_to_slab(&fractions.x, &fractions.y, direction.z, -offset.z - half_extents[2]))
    {
        clip_z_low = true;
    }

    if (clip_z_low && clip_ray_to_slab(&fractions.x, &fractions.y, -direction.z, offset.z - half_extents[2]))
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
 * @param ray Aligned ray: origin, then direction.
 * @param points Receives the entry point, then the exit point when both lie ahead of the origin.
 * @return How many points were stored.
 */
s32 LibVector4::func_0045C770(const LibVector4* ray, LibVector4* points) const
{
    LibVector4 discriminant;
    LibVector4 root;
    LibVector4 enter;
    LibVector4 leave;
    LibVector4 touch;

    vu0_load_vf10(this);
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
 * @param half_extents Aligned half extents in xyz.
 * @param ray Aligned ray: origin, then direction.
 * @return Whether no axis separates them.
 */
bool LibVector4::func_0045C910(const void* half_extents, const LibVector4* ray) const
{
    LibVector4 tests[2];

    vu0_box_ray_axis_x(this, ray, ray + 1, half_extents);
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
 * @param ray Ray: origin, then unit direction.
 * @return Whether the ray touches the sphere.
 */
bool LibVector4::func_0045CB40(const LibVector4* ray) const
{
    LibVector4 gap;

    vu0_sphere_ray_gap(this, ray, ray + 1);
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
static inline bool ray_hits_record(FieldShapeRecord* record, const LibVector4* ray)
{
    if (record->info.every_third_frame)
    {
        return false;
    }

    switch (record->info.shape_type)
    {
    case LIB_SHAPE_KIND_BOX:
        return ((const LibVector4*)&record->centre)->func_0045C910(record, ray);
    case LIB_SHAPE_KIND_SPHERE:
        return ((const LibVector4*)&record->centre)->func_0045CB40(ray);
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
s32 shape_hits_ray(FieldShapeDescriptor* shape, const LibVector4* ray)
{
    if (!(g_shape_test_mask & shape->shape_masks[1]))
    {
        return 0;
    }

    LibTransform* transform = (LibTransform*)shape->transform;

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

    scale.x = transform->max_scale;
    vu0_sphere_ray_gap_with(&transform->transposed_transform, &shape->bounding_sphere, &scale, ray, ray + 1);
    vu0_store_vf10(&gap);

    if (!(gap.w <= 0.0f))
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    s32 index = shape->record_index;

    if (index >= 0)
    {
        g_shape_test_transform = transform;

        if (!(g_shape_test_mask & shape->shape_masks[0]))
        {
            vu0_restore_vf1_vf5(saved);
            return 0;
        }

        FieldShapeRecord* record = &g_shape_test_records[index];

        for (;;)
        {
            if (ray_hits_record(record, ray))
            {
                g_last_shape_test.owner = shape;
                g_last_shape_test.test_kind = LIB_SHAPE_TEST_RAY;
                g_last_shape_test.record = record;
                g_last_shape_test.test_ray = ray;
                g_last_shape_test.transform = g_shape_test_transform;
                return 1;
            }

            if (record->info.is_last)
            {
                break;
            }

            record++;
        }
    }

    FieldShapeDescriptor* child = shape->children;

    if (child == 0)
    {
        vu0_restore_vf1_vf5(saved);
        return 0;
    }

    for (;;)
    {
        if (shape_hits_ray(child, ray))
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
 * @brief Test whether a ray crosses one of an object's collision shapes.
 * @param object Object whose first word points at its collision data.
 * @param ray Aligned ray: origin, then direction.
 * @return One when it hits a shape, otherwise zero.
 */
s32 collision_hits_ray(void* object, void* ray)
{
    void* descriptor = *(void**)object;
    g_shape_test_records = (struct FieldShapeRecord*)*(void**)((u8*)descriptor + 0xC);
    return shape_hits_ray((FieldShapeDescriptor*)((u8*)descriptor + 0x30), (const LibVector4*)ray);
}

/**
 * @brief Test whether a sphere touches a collision record; boxes are tested in the camera transform's space.
 * @param shape Record to test.
 * @param sphere Aligned sphere, moved by vf5-vf8 and scaled by vf9.y.
 * @param matrix Matrix already in vf5-vf8; unused.
 * @return Whether the record is enabled and touches the sphere.
 */
bool sphere_hits_record(FieldShapeRecord* shape, const LibVector4* sphere, const void* matrix)
{
    if (shape->info.every_third_frame)
    {
        return false;
    }

    switch (shape->info.shape_type)
    {
    case LIB_SHAPE_KIND_BOX:
        if (!g_shape_test_transform->inverse_current)
        {
            // TODO: only two quadwords are saved, but the frame only matches with room for four.
            LibVector4 registers[4];

            vu0_save_vf6_vf8(registers);
            g_shape_test_transform->update_inverse();
            vu0_restore_vf6_vf8(registers);
        }

        return ((const LibVector4*)&shape->centre)->func_0045E240(shape, sphere, 1, &g_shape_test_transform->inverse_transform);
    case LIB_SHAPE_KIND_SPHERE:
        return ((const LibVector4*)&shape->centre)->func_0045E980(sphere);
    default:
        return false;
    }
}

/** Matrix of the box or sphere the last box or sphere test hit, in its first word. */
extern const void* g_shape_test_probe_matrix[];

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
s32 shape_hits_sphere(FieldShapeDescriptor* shape, const LibVector4* sphere, const void* matrix, float scale)
{
    if (!(g_shape_test_mask & shape->shape_masks[1]))
    {
        return 0;
    }

    LibTransform* transform = (LibTransform*)shape->transform;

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

    scales.x = transform->max_scale;
    scales.y = scale;
    vu0_sphere_sphere_gap_with(&shape->bounding_sphere, &scales, &transform->transposed_transform, sphere, matrix);
    vu0_store_vf12(&gap);

    if (!(gap.x <= 0.0f))
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    s32 index = shape->record_index;

    if (index >= 0)
    {
        g_shape_test_transform = transform;

        if (!(g_shape_test_mask & shape->shape_masks[0]))
        {
            vu0_restore_vf1_vf9(saved);
            return 0;
        }

        FieldShapeRecord* record = &g_shape_test_records[index];

        for (;;)
        {
            if (sphere_hits_record(record, sphere, matrix))
            {
                g_last_shape_test.owner = shape;
                g_last_shape_test.test_kind = LIB_SHAPE_TEST_SPHERE;
                g_last_shape_test.record = record;
                g_last_shape_test.test_sphere = sphere;
                g_shape_test_probe_matrix[0] = matrix;
                g_last_shape_test.transform = g_shape_test_transform;
                return 1;
            }

            if (record->info.is_last)
            {
                break;
            }

            record++;
        }
    }

    FieldShapeDescriptor* child = shape->children;

    if (child == 0)
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    for (;;)
    {
        if (shape_hits_sphere(child, sphere, matrix, scale))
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

/**
 * @brief Test whether a sphere touches one of an object's collision shapes.
 * @param object Object whose first word points at its collision data.
 * @param sphere Aligned sphere.
 * @param matrix Matrix that moves the sphere.
 * @param scale Scale of the sphere.
 * @return One when it touches a shape, otherwise zero.
 */
s32 collision_hits_sphere(void* object, const LibVector4* sphere, const void* matrix, float scale)
{
    void* descriptor = *(void**)object;
    g_shape_test_records = (struct FieldShapeRecord*)*(void**)((u8*)descriptor + 0xC);
    return shape_hits_sphere((FieldShapeDescriptor*)((u8*)descriptor + 0x30), sphere, matrix, scale);
}

/**
 * @brief Test whether a box touches a collision record.
 * @param record Record to test, moved by vf1-vf4.
 * @param box Aligned box block: its centre at index 2, its half extents at index 3.
 * @param inverse Aligned inverse of the box's matrix.
 * @return Whether the record is enabled and touches the box.
 */
static inline bool box_hits_record(FieldShapeRecord* record, const LibVector4* box, const void* inverse)
{
    if (record->info.every_third_frame)
    {
        return false;
    }

    switch (record->info.shape_type)
    {
    case LIB_SHAPE_KIND_BOX:
    {
        const LibVector4* box_extents = box + 3;
        const LibVector4* box_centre = box + 2;
        return ((const LibVector4*)&record->centre)->func_0045E400(record, box_centre, box_extents);
    }
    case LIB_SHAPE_KIND_SPHERE:
    {
        const LibVector4* sphere = (const LibVector4*)&record->centre;
        const LibVector4* box_extents = box + 3;
        const LibVector4* box_centre = box + 2;
        return box_centre->func_0045E240(box_extents, sphere, 0, inverse);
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
 * @param box Aligned box block: its bounding sphere (centred on the box) at index 2, its half extents at index 3.
 * @param matrix Aligned matrix that moves the box.
 * @param inverse Aligned inverse of the box's matrix.
 * @param scale Scale of the box.
 * @return One when a record touches the box, otherwise zero.
 */
s32 FieldShapeDescriptor::func_0045D5C0(const LibVector4* box, const void* matrix, const void* inverse, float scale)
{
    if (!(g_shape_test_mask & shape_masks[1]))
    {
        return 0;
    }

    LibTransform* transform = (LibTransform*)this->transform;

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
    scales.x = transform->max_scale;
    scales.y = scale;
    vu0_sphere_sphere_gap_with(&bounding_sphere, &scales, &transform->transposed_transform, box + 2, matrix);
    vu0_store_vf12(&gap);

    if (!(gap.x <= 0.0f))
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    s32 index = record_index;

    if (index >= 0)
    {
        g_shape_test_transform = transform;

        if (!(g_shape_test_mask & shape_masks[0]))
        {
            vu0_restore_vf1_vf9(saved);
            return 0;
        }

        FieldShapeRecord* record = &g_shape_test_records[index];

        for (;;)
        {
            if (box_hits_record(record, box, inverse))
            {
                g_last_shape_test.owner = this;
                g_last_shape_test.record = record;
                g_last_shape_test.test_box = box;
                g_shape_test_probe_matrix[0] = matrix;
                g_last_shape_test.test_kind = LIB_SHAPE_TEST_BOX;
                g_last_shape_test.transform = g_shape_test_transform;
                return 1;
            }

            if (record->info.is_last)
            {
                break;
            }

            record++;
        }
    }

    FieldShapeDescriptor* child = children;

    if (child == 0)
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    for (;;)
    {
        if (child->func_0045D5C0(box, matrix, inverse, scale))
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

/**
 * @brief Test whether a box touches one of an object's collision shapes.
 * @param object Object whose first word points at its collision data.
 * @param box Aligned box block: its centre at index 2, its half extents at index 3.
 * @param matrix Matrix that moves the box.
 * @param inverse Inverse of that matrix.
 * @param scale Scale of the box.
 * @return One when it touches a shape, otherwise zero.
 */
s32 collision_hits_box(void* object, const LibVector4* box, const void* matrix, const void* inverse, float scale)
{
    void* descriptor = *(void**)object;
    g_shape_test_records = (struct FieldShapeRecord*)*(void**)((u8*)descriptor + 0xC);
    return ((FieldShapeDescriptor*)((u8*)descriptor + 0x30))->func_0045D5C0(box, matrix, inverse, scale);
}

/**
 * @brief Bring a shape transform's matrices up to date and copy out its transpose and inverse.
 * @param transform Shape transform.
 * @param transposed Receives the transpose of the base matrix.
 * @param inverse Receives the inverse matrix.
 * @return The transform's largest axis scale.
 */
float shape_transform_matrices(LibTransform* transform, LibMatrix44Value* transposed, LibMatrix44Value* inverse)
{
    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    refresh_shape_transpose(transform);
    *transposed = transform->transposed_transform;

    if (!transform->inverse_current)
    {
        transform->update_inverse();
    }

    *inverse = transform->inverse_transform;
    refresh_shape_scale(transform);
    return transform->max_scale;
}

/**
 * @brief Work out where the last recorded hit touched.
 *
 * Ray hits are clipped again and segment hits use the recorded fractions; other hits take, on each axis, the middle
 * of the overlap between the two shapes' moved boxes.
 * @param points Receives the contact points.
 * @return How many points were stored.
 */
s32 shape_hit_contact_points(LibVector4* points)
{
    FieldShapeRecord* first = g_last_shape_test.record;
    FieldShapeRecord* second = g_last_shape_test.other_record;
    FieldShapeRecordInfo& first_info = first->info;
    FieldShapeRecordInfo& second_info = second->info;

    if (g_last_shape_test.test_kind == LIB_SHAPE_TEST_RAY)
    {
        switch (first_info.shape_type)
        {
        case LIB_SHAPE_KIND_BOX:
            return ((const LibVector4*)&first->centre)->func_0045C420((const float*)first,
                                 (const LibVector4*)g_last_shape_test.test_ray, points);
        case LIB_SHAPE_KIND_SPHERE:
            return ((const LibVector4*)&first->centre)->func_0045C770((const LibVector4*)g_last_shape_test.test_ray, points);
        }
    }
    else if (g_last_shape_test.test_kind == LIB_SHAPE_TEST_POINT)
    {
        *(FieldVec4B*)points = *(const FieldVec4B*)g_last_shape_test.test_point;
        return 1;
    }
    else if (g_last_shape_test.test_kind == LIB_SHAPE_TEST_SEGMENT)
    {
        s32 count = 0;

        const float* fractions = g_shape_test_segment_fractions;
        const void* start = g_last_shape_test.segment_start;
        const void* end = g_last_shape_test.segment_end;
        vu0_segment_load(fractions, start, end);

        if ((!(g_shape_test_segment_fractions[0] <= 0.0f) && g_shape_test_segment_fractions[0] < 1.0f) ||
            (g_shape_test_segment_fractions[0] <= 0.0f && !(g_shape_test_segment_fractions[1] < 1.0f)) || (!(g_shape_test_segment_fractions[0] < 1.0f) && g_shape_test_segment_fractions[1] <= 0.0f))
        {
            vu0_segment_point_x();
            vu0_store_vf16(&points[count]);
            count++;
        }

        if ((!(g_shape_test_segment_fractions[1] <= 0.0f) && g_shape_test_segment_fractions[1] < 1.0f) ||
            (g_shape_test_segment_fractions[0] <= 0.0f && !(g_shape_test_segment_fractions[1] < 1.0f)) || (!(g_shape_test_segment_fractions[0] < 1.0f) && g_shape_test_segment_fractions[1] <= 0.0f))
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

    switch (first_info.shape_type)
    {
    case LIB_SHAPE_KIND_BOX:
        first_extents = *(const FieldVec4B*)first;
        break;
    case LIB_SHAPE_KIND_SPHERE:
    {
        float radius = first->half_x;
        first_extents.x = radius;
        first_extents.y = radius;
        first_extents.z = radius;
        break;
    }
    }

    switch (g_last_shape_test.test_kind)
    {
    case LIB_SHAPE_TEST_SHAPES:
    {
        second_position = &second->centre;
        LibTransform* second_transform = g_last_shape_test.other_transform;
        second_matrix = &second_transform->transposed_transform;

        switch (second_info.shape_type)
        {
        case LIB_SHAPE_KIND_BOX:
            second_extents = *(const FieldVec4B*)second;
            break;
        case LIB_SHAPE_KIND_SPHERE:
        {
            float radius = second->half_x;
            second_extents.x = radius;
            second_extents.y = radius;
            second_extents.z = radius;
            break;
        }
        }

        break;
    }
    case LIB_SHAPE_TEST_BOX:
    {
        const LibVector4* box = (const LibVector4*)g_last_shape_test.test_box;
        second_position = box + 2;
        second_extents = *(const FieldVec4B*)(box + 3);
        second_matrix = g_shape_test_probe_matrix[0];
        break;
    }
    case LIB_SHAPE_TEST_SPHERE:
    {
        const LibVector4* sphere = (const LibVector4*)g_last_shape_test.test_sphere;
        second_extents.x = sphere->w;
        second_extents.y = sphere->w;
        second_extents.z = sphere->w;
        second_position = sphere;
        second_matrix = g_shape_test_probe_matrix[0];
        break;
    }
    }

    vu0_move_box_pair(&first_extents, &second_extents, &first->centre, &g_last_shape_test.transform->transposed_transform,
                      second_position, second_matrix);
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
 * @param half_extents Aligned half extents in xyz.
 * @param sphere Aligned sphere: centre in xyz, radius in w.
 * @param second Non-zero to move the sphere by vf5-vf8 and scale it by vf9.y rather than vf1-vf4 and vf9.x.
 * @param matrix Aligned matrix that moves the sphere into the box's space.
 * @return Whether they overlap.
 */
bool LibVector4::func_0045E240(const void* half_extents, const LibVector4* sphere, s32 second, const void* matrix) const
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
    vu0_load_vf15(this);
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
 * @param first_half_extents Aligned half extents of the first box in xyz.
 * @param second_centre Second box centre.
 * @param second_half_extents Aligned half extents of the second box in xyz.
 * @return Whether no axis separates them.
 */
bool LibVector4::func_0045E400(const void* first_half_extents, const LibVector4* second_centre, const void* second_half_extents) const
{
    LibVector4 distance;
    LibVector4 extent;

    vu0_box_box_axis_1(this, first_half_extents, second_centre, second_half_extents);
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
 * @param second Second sphere.
 * @return Whether they overlap or touch.
 */
bool LibVector4::func_0045E980(const LibVector4* second) const
{
    LibVector4 gap;

    vu0_sphere_sphere_gap(this, second);
    vu0_store_vf11(&gap);

    if (!(gap.x <= 0.0f))
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether two collision records touch; boxes are tested in their owners' transform space.
 * @param first First record, moved by vf1-vf4 and scaled by vf9.x.
 * @param second Second record, moved by vf5-vf8 and scaled by vf9.y.
 * @return Whether both records are enabled and touch.
 */
bool records_touch(FieldShapeRecord* first, FieldShapeRecord* second)
{
    FieldShapeRecordInfo& first_info = first->info;
    FieldShapeRecordInfo& second_info = second->info;

    if (first_info.every_third_frame || second_info.every_third_frame)
    {
        return false;
    }

    switch (first_info.shape_type)
    {
    case LIB_SHAPE_KIND_BOX:
        switch (second_info.shape_type)
        {
        case LIB_SHAPE_KIND_BOX:
        {
            const LibVector4* second_centre = (const LibVector4*)&second->centre;
            const LibVector4* first_centre = (const LibVector4*)&first->centre;
            return first_centre->func_0045E400(first, second_centre, second);
        }
        case LIB_SHAPE_KIND_SPHERE:
            if (!g_shape_test_transform->inverse_current)
            {
                // TODO: only two quadwords are saved, but the frame only matches with room for four.
                LibVector4 registers[4];

                vu0_save_vf6_vf8(registers);
                g_shape_test_transform->update_inverse();
                vu0_restore_vf6_vf8(registers);
            }

            return ((const LibVector4*)&first->centre)->func_0045E240(first, (const LibVector4*)&second->centre, 1,
                                 &g_shape_test_transform->inverse_transform);
        }

        break;
    case LIB_SHAPE_KIND_SPHERE:
        switch (second_info.shape_type)
        {
        case LIB_SHAPE_KIND_BOX:
            if (!g_second_shape_test_transform->inverse_current)
            {
                LibVector4 registers[4];

                vu0_save_vf6_vf8(registers);
                g_second_shape_test_transform->update_inverse();
                vu0_restore_vf6_vf8(registers);
            }

            return ((const LibVector4*)&second->centre)->func_0045E240(second, (const LibVector4*)&first->centre, 0,
                                 &g_second_shape_test_transform->inverse_transform);
        case LIB_SHAPE_KIND_SPHERE:
        {
            const LibVector4* second_sphere = (const LibVector4*)&second->centre;
            const LibVector4* first_sphere = (const LibVector4*)&first->centre;
            return first_sphere->func_0045E980(second_sphere);
        }
        }

        break;
    }

    return false;
}

/**
 * @brief Test two shapes, their records and their children against each other, recording the first touching pair.
 *
 * The bounding spheres are checked first, with the first shape's transform in vf1-vf4 and the second's in vf5-vf8.
 * The caller's vf1-vf9 come back only when nothing is hit.
 * @param first First shape.
 * @param second Second shape.
 * @return One when a pair of records touch, otherwise zero.
 */
s32 shapes_touch(FieldShapeDescriptor* first, FieldShapeDescriptor* second)
{
    if (!(g_shape_test_mask & first->shape_masks[1]) || !(g_second_shape_test_mask & second->shape_masks[1]))
    {
        return 0;
    }

    LibTransform* first_transform = (LibTransform*)first->transform;
    LibTransform* second_transform = (LibTransform*)second->transform;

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

    scales.x = first_transform->max_scale;
    scales.y = second_transform->max_scale;
    vu0_sphere_sphere_gap_with(&first->bounding_sphere, &scales, &first_transform->transposed_transform, &second->bounding_sphere,
                               &second_transform->transposed_transform);
    vu0_store_vf12(&gap);

    if (!(gap.x <= 0.0f))
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    s32 first_index = first->record_index;
    s16 second_index = second->record_index;

    if (first_index >= 0 && second_index >= 0)
    {
        g_shape_test_transform = first_transform;
        g_second_shape_test_transform = second_transform;

        if (!(g_shape_test_mask & first->shape_masks[0]) || !(g_second_shape_test_mask & second->shape_masks[0]))
        {
            vu0_restore_vf1_vf9(saved);
            return 0;
        }

        FieldShapeRecord* first_record = &g_shape_test_records[first_index];

        for (;;)
        {
            FieldShapeRecord* second_record = &g_second_shape_test_records[second_index];

            for (;;)
            {
                if (records_touch(first_record, second_record))
                {
                    g_last_shape_test.owner = first;
                    g_last_shape_test.other_owner = second;
                    g_last_shape_test.record = first_record;
                    g_last_shape_test.other_record = second_record;
                    g_last_shape_test.test_kind = LIB_SHAPE_TEST_SHAPES;
                    g_last_shape_test.transform = g_shape_test_transform;
                    g_last_shape_test.other_transform = g_second_shape_test_transform;
                    return 1;
                }

                if (second_record->info.is_last)
                {
                    break;
                }

                second_record++;
            }

            if (first_record->info.is_last)
            {
                break;
            }

            first_record++;
        }
    }

    FieldShapeDescriptor* first_child = first->children;
    FieldShapeDescriptor* second_child = second->children;

    if (first_child != 0 && second_child != 0)
    {
        for (;;)
        {
            if (shapes_touch(first, second_child))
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
            if (shapes_touch(first_child, second))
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
            if (shapes_touch(first_child, second))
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
            if (shapes_touch(first, second_child))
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
 * @param second Second shape.
 */
void FieldShapeDescriptor::load_shape_pair(FieldShapeDescriptor* second)
{
    LibTransform* first_transform = (LibTransform*)transform;
    LibTransform* second_transform = (LibTransform*)second->transform;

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
        scales.x = first_transform->max_scale;
        scales.y = second_transform->max_scale;
        vu0_load_shape_pair(&first_transform->transposed_transform, &second_transform->transposed_transform, &scales);
    }
}

/**
 * @brief Publish the two bound shape record arrays for subsequent predicates.
 * @param first First shape resource storage.
 * @param second Second shape resource storage.
 */
void set_shape_test_records(void* first, void* second)
{
    g_shape_test_records = (struct FieldShapeRecord*)*(void**)(*(u8**)first + 0xC);
    g_second_shape_test_records = (struct FieldShapeRecord*)*(void**)(*(u8**)second + 0xC);
}

/**
 * @brief Run shapes_touch on the objects referenced by the first words of two objects.
 *
 * The word at offset 0xC of each referenced object is stored in a global first.
 * @param object Object whose first word refers to the first tested object.
 * @param other Object whose first word refers to the second tested object.
 * @return The shapes_touch result.
 */
s32 collisions_touch(void* object, void* other)
{
    u8* first = *(u8**)object;
    u8* second = *(u8**)other + 0x30;
    g_shape_test_records = (struct FieldShapeRecord*)*(void**)(first + 0xC);
    g_second_shape_test_records = (struct FieldShapeRecord*)*(void**)(*(u8**)other + 0xC);
    return shapes_touch((FieldShapeDescriptor*)(first + 0x30), (FieldShapeDescriptor*)second);
}

/** Matrix reset_shape_test_matrix resets. */
extern LibMatrix44Value D_0050CAF0;

/** @brief Reset D_0050CAF0 to the identity matrix. */
void reset_shape_test_matrix()
{
    D_0050CAF0.set_identity();
}

void notify_restart(void* object)
{
}

void notify_end(void* object)
{
}

void notify_voice_code(void* object)
{
}

void notify_event_code(void* object)
{
}

void notify_event_wait_code(void* object)
{
}

void notify_page_wait(void* object)
{
}
