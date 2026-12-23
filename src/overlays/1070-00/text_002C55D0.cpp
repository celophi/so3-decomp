#include "include_asm.h"
#include "overlays/1070-00/text_002C55D0.h"
#include "overlays/1070-00/text_002D55D0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1070-00/text_00244310.h"

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/** Partial callback interface with a method at offset 0x10. */
class FieldCallbackDispatch10
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void callback();
};

/** Partial Lib receiver with primary vtable at 0x17C610. */
class LibClass17C610 : public LibReceiver4DD1F0
{
public:
    LibClass17C610();

    virtual ~LibClass17C610();

    u32 unk210;
    u32 unk214;
};

void func_002CFA20(void* object);

void func_002CE8E0(void* object);
#include "overlays/lib/vector.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/1067-00/field_context.h"
#include "main/resident_data.h"
#include "main/object.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/counted_list.h"
#include "vu0.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/plane_intersect_vu0.h"
#include "overlays/1067-00/project_triangle_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/1067-00/triangle_plane_vu0.h"
#include "ee.h"
#include "overlays/1067-00/ray_sphere_vu0.h"
#include "overlays/1067-00/segment_closest_vu0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/tangent_vu0.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/rigid_step_vu0.h"
#include "overlays/1067-00/segment_midpoint_vu0.h"
#include "overlays/1067-00/contact_impulse_vu0.h"
#include "overlays/1067-00/rigid_integrate_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/field_context.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/status_camera.h"
#include "overlays/1067-00/transform_list.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "clamp.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/packet.h"
#include "main/dma_queue.h"
#include "main/sound_set.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/light_list.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/shadow_caster.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/field_runtime.h"

/**
 * @brief Add the first three components of two vectors, keeping the left vector's fourth.
 * @param output Receives the sum; may be either input.
 * @param left First vector.
 * @param right Second vector.
 */
static inline void add_vector3(FieldVec4B* output, const FieldVec4B* left, const FieldVec4B* right)
{
    output->x = left->x + right->x;
    output->y = left->y + right->y;
    output->z = left->z + right->z;
    output->w = left->w;
}

/**
 * @brief Scale the first three components of a vector.
 * @param output Receives the scaled components; may be the input.
 * @param input Vector to scale.
 * @param scale Factor to multiply by.
 */
static inline void scale_vector3(FieldVec4B* output, const FieldVec4B* input, float scale)
{
    output->x = input->x * scale;
    output->y = input->y * scale;
    output->z = input->z * scale;
}

extern FieldMenuRuntime* g_menu_runtime;

void func_4815A0(void);

void func_481620(void);

extern void* D_001B66A0;
extern void* D_001B6694;

void func_002D7D00(void* object);

void func_002D7EA0(void* context, void* object);

void func_002D70E0(void* object);

void func_002D7E50(void* context, void* object);

void func_137F40(void* object, s32 start, s32 size);

extern void* g_quaternion_curve_track_pool;

void func_4F4840(void* object);

/**
 * @brief Project a triangle onto an axis.
 * @param object Unused.
 * @param axis Axis to project onto.
 * @param vertices The triangle's three vertices.
 * @param min Receives the smallest projection.
 * @param max Receives the largest projection.
 */
void project_triangle(void* object, const FieldVec4A* axis, const FieldVec4A* const* vertices, float* min, float* max)
{
    const FieldVec4A* first = vertices[0];
    const FieldVec4A* second = vertices[1];
    const FieldVec4A* third = vertices[2];
    FieldVec4A range;

    vu0_project_triangle(axis, first, second, third, &range);
    *min = range.x;
    *max = range.y;
}

/**
 * @brief Test two triangles for overlap by separating axes.
 * @param object Passed to the projections.
 * @param first The first triangle's three vertices.
 * @param second The second triangle's three vertices.
 * @return One when no axis separates the triangles, otherwise zero.
 */
s32 func_002C5650(void* object, const FieldVec4A* const* first, const FieldVec4A* const* second)
{
    float first_min;
    float first_max;
    float second_min;
    float second_max;
    FieldVec4A first_normal;
    FieldVec4A second_normal;
    FieldVec4A first_distance;
    FieldVec4A lengths;
    FieldVec4A second_distance;
    FieldVec4A edge_axis;
    FieldVec4A first_axis;
    FieldVec4A second_axis;

    vu0_triangle_a_setup(first);
    vu0_store_triangle_a_plane(&first_distance, &first_normal);
    project_triangle(object, &first_normal, second, &second_min, &second_max);

    if (first_distance.x < second_min || !(first_distance.x <= second_max))
    {
        return 0;
    }

    vu0_triangle_b_setup(second, &second_normal);
    vu0_store_vf30(&lengths);

    if (!(lengths.x < 1e-6f * lengths.y))
    {
        vu0_triangle_b_distance(&second_distance);
        project_triangle(object, &second_normal, first, &first_min, &first_max);

        if (second_distance.x < first_min || !(second_distance.x <= first_max))
        {
            return 0;
        }

        for (s32 i = 0; i < 3; i++)
        {
            vu0_select_b_edge_vf28(i);

            for (s32 j = 0; j < 3; j++)
            {
                vu0_select_a_edge_vf30(j);
                vu0_store_edge_cross(&edge_axis);
                project_triangle(object, &edge_axis, first, &first_min, &first_max);
                project_triangle(object, &edge_axis, second, &second_min, &second_max);

                if (first_max < second_min || second_max < first_min)
                {
                    return 0;
                }
            }
        }
    }
    else
    {
        for (s32 i = 0; i < 3; i++)
        {
            vu0_select_a_edge_vf30(i);
            vu0_store_a_normal_cross(&first_axis);
            project_triangle(object, &first_axis, first, &first_min, &first_max);
            project_triangle(object, &first_axis, second, &second_min, &second_max);

            if (first_max < second_min || second_max < first_min)
            {
                return 0;
            }
        }

        for (s32 i = 0; i < 3; i++)
        {
            vu0_select_b_edge_vf30(i);
            vu0_store_b_normal_cross(&second_axis);
            project_triangle(object, &second_axis, first, &first_min, &first_max);
            project_triangle(object, &second_axis, second, &second_min, &second_max);

            if (first_max < second_min || second_max < first_min)
            {
                return 0;
            }
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C5AF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C6330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C6F30);

u8 collide_body_with_shape_tree(FieldRigidBody* body, FieldShapeDescriptor* first, FieldShapeDescriptor* second, FieldRigidBody* other);

/**
 * @brief Collide the body with the shapes of the other active bodies in the field's object list.
 *
 * An ungrouped body meets every other body; a grouped body meets the awake grouped ones first, then the ungrouped ones.
 */
void FieldRigidBody::collide_with_bodies()
{
    if (ignore_bodies)
    {
        return;
    }

    g_second_shape_test_records = body_shapes->records;
    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldRigidBody* other = static_cast<FieldRigidBody*>(static_cast<FieldObject*>(current));

        if (!(other->type_flags & FIELD_TYPE_RIGID_BODY))
        {
            continue;
        }

        if (other == this || other->collided || other->ignore_bodies)
        {
            continue;
        }

        if (other->asleep && grouped && other->grouped)
        {
            continue;
        }

        if (grouped && !other->grouped)
        {
            continue;
        }

        FieldShapeDescriptor* shape = other->shape_root;

        if (!shape)
        {
            continue;
        }

        g_shape_test_records = other->body_shapes->records;
        collide_body_with_shape_tree(this, shape, shape_root, other);
    }

    if (!grouped)
    {
        return;
    }

    current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldRigidBody* other = static_cast<FieldRigidBody*>(static_cast<FieldObject*>(current));

        if (!(other->type_flags & FIELD_TYPE_RIGID_BODY))
        {
            continue;
        }

        if (other == this || other->collided || other->ignore_bodies)
        {
            continue;
        }

        if (other->asleep && grouped && other->grouped)
        {
            continue;
        }

        if (other->grouped)
        {
            continue;
        }

        FieldShapeDescriptor* shape = other->shape_root;

        if (!shape)
        {
            continue;
        }

        g_shape_test_records = other->body_shapes->records;
        collide_body_with_shape_tree(this, shape, shape_root, other);
    }
}

static const float SPHERE_VOLUME_FACTOR = 4.1887903f;

static const float FLOAT_MAX = 3.4028235e38f;

/**
 * @brief Test whether a list walk is back at the sentinel.
 * @param sentinel List sentinel.
 * @param node Current node.
 * @return True at the sentinel.
 */
static inline bool list_at_end(const LibListSentinel* sentinel, const LibListSentinel* node)
{
    if (sentinel == node)
    {
        return true;
    }

    return false;
}

/**
 * @brief Sum the body's shape volumes lying above a level, each scaled by the fraction of its height above it.
 * @param level Height to measure from.
 * @return The summed volume.
 */
float FieldRigidBody::submerged_volume(float level)
{
    float volume = 0.0f;
    LibListSentinel* node = &shapes.sentinel;

    for (;;)
    {
        node = node->next;

        if (list_at_end(&shapes.sentinel, node))
        {
            break;
        }

        FieldBoundingShape* shape = reinterpret_cast<FieldBoundingShape*>(node);
        float depth = -FLOAT_MAX;
        // TODO: One pointer serves the box corners and the sphere's extent; with separate locals the sphere's
        // lands in v0 instead of a3.
        const FieldVec4A* data;

        switch (shape->shape_type)
        {
        case LIB_SHAPE_KIND_BOX:
        {
            FieldBoundingBox* box = static_cast<FieldBoundingBox*>(shape);
            data = box->world_corners;

            for (s32 i = 0; i < BOX_CORNER_COUNT; i++)
            {
                depth = ee_max(data[i].y, depth);
            }

            if (depth <= level)
            {
                break;
            }

            depth = (depth - level) / (2.0f * (depth - box->world_center.y));

            if (!(depth <= 1.0f))
            {
                depth = 1.0f;
            }

            FieldVec4B size = reinterpret_cast<const FieldVec4B&>(*box->source_record);
            size *= 2.0f;
            volume += depth * (size.z * (size.x * size.y));
            break;
        }
        case LIB_SHAPE_KIND_SPHERE:
        {
            FieldBoundingSphere* sphere = static_cast<FieldBoundingSphere*>(shape);
            float radius = sphere->radius;
            depth = sphere->world_center.y + radius;

            if (depth <= level)
            {
                break;
            }

            depth = (depth - level) / (2.0f * radius);

            if (!(depth <= 1.0f))
            {
                depth = 1.0f;
            }

            data = reinterpret_cast<const FieldVec4A*>(sphere->source_record);
            float size = data->x;
            volume += depth * (SPHERE_VOLUME_FACTOR * (size * (size * size)));
            break;
        }
        }
    }

    return volume;
}

/**
 * @brief Push the body with the water: the normal at its position, scaled by half the sampled height over
 * the time step, applied at the position's offset from the body.
 * @param position Position to sample.
 * @param grid Water grid.
 */
void FieldRigidBody::push_with_water_grid(const FieldVec4A* position, LibWaterGrid* grid)
{
    float velocity;
    FieldVec4B normal;
    FieldVec4B offset;
    FieldVec4B force;
    float height = lib_water_grid_sample(grid, reinterpret_cast<const LibVector4*>(position), &velocity, &normal);

    offset = *reinterpret_cast<const FieldVec4B*>(position) - world_centre;
    force = normal * (0.5f * height / time_step);

    apply_force(&force, &offset, &normal, 0.0f);
}

/** @brief Length of a vector's first three components. */
static inline float length3(const void* vector)
{
    FieldVec4A result;
    vu0_length_xyz(&result, vector);
    return result.x;
}

/** Shape mask that lets a shape test meet every shape. */
enum
{
    SHAPE_MASK_ALL = 0xFF
};

/**
 * @brief Float the body on the water under it: push each submerged shape up by the displaced volume, splash and
 * drag at the corners and sphere edges, and count the time spent in the water.
 */
void FieldRigidBody::float_on_water()
{
    FieldShapeDescriptor* flags = shape_root;
    u8 first = flags->shape_masks[0];
    u8 second = flags->shape_masks[1];
    flags->shape_masks[0] = 1;
    FieldShapeDescriptor* other = shape_root;
    other->shape_masks[1] = 1;
    g_shape_test_mask = SHAPE_MASK_ALL;
    g_second_shape_test_mask = SHAPE_MASK_ALL;
    float level;
    FieldWaterShapeNode* water = find_water_surface(
        reinterpret_cast<FieldMapShapeChannel*>(
            static_cast<FieldActor*>(g_field_context_ref->context->loader->current_object)->shape_channel),
        shape_root, body_shapes, &level);

    if (water)
    {
        float volume = submerged_volume(level);
        float lift = -volume * time_step;
        FieldVec4B force(0.0f, 0.9f * lift, 0.0f, 1.0f);
        FieldVec4B normal(0.0f, -1.0f, 0.0f, 1.0f);
        LibWaterGrid* grid = water->water_grid;
        LibListSentinel* node = &shapes.sentinel;

        for (;;)
        {
            node = node->next;

            if (list_at_end(&shapes.sentinel, node))
            {
                break;
            }

            FieldBoundingShape* shape = reinterpret_cast<FieldBoundingShape*>(node);
            shape->apply_transform(transform_matrix);

            switch (shape->shape_type)
            {
            case LIB_SHAPE_KIND_BOX:
            {
                FieldBoundingBox* box = static_cast<FieldBoundingBox*>(shape);
                const FieldVec4A* corners = box->world_corners;
                s32 count = 20;
                FieldVec4B sum;
                scale_vector3(&sum, reinterpret_cast<const FieldVec4B*>(&box->world_center), 20.0f);

                for (s32 i = 0; i < BOX_CORNER_COUNT; i++)
                {
                    if (corners[i].y <= level)
                    {
                        continue;
                    }

                    count++;
                    add_vector3(&sum, &sum, reinterpret_cast<const FieldVec4B*>(&corners[i]));
                    FieldVec4B velocity;
                    point_velocity(&corners[i], reinterpret_cast<FieldVec4A*>(&velocity));

                    if (grid)
                    {
                        if (water_time < 2.0f)
                        {
                            lib_water_grid_disturb(grid, reinterpret_cast<const LibVector4*>(corners + i), length3(&velocity));
                        }

                        push_with_water_grid(corners + i, grid);
                    }

                    if ((corners[i].y - level < 5.0f || !in_water) && !(velocity.y <= 0.0f))
                    {
                        FieldVec4A point = corners[i];
                        point.y = level;
                        scale_vector3(&velocity, &velocity, time_step);
                        on_splash(&point, reinterpret_cast<const FieldVec4A*>(&velocity),
                                            object_id | (i << 16) | 0x80000000);
                    }

                    if (water_time < 15.0f)
                    {
                        on_water_entry(corners + i, level);
                    }
                }

                sum = sum * (1.0f / count) - world_centre;
                apply_force(&force, &sum, &normal, 0.0f);
                break;
            }
            case LIB_SHAPE_KIND_SPHERE:
            {
                FieldBoundingSphere* sphere = static_cast<FieldBoundingSphere*>(shape);
                const FieldVec4A* centre = &sphere->world_center;
                float radius = sphere->radius;
                float top = sphere->world_center.y + radius;

                if (top <= level)
                {
                    break;
                }

                FieldVec4B offset(0.0f, radius, 0.0f, 1.0f);
                apply_force(&force, &offset, &normal, 0.0f);

                if (grid)
                {
                    if (water_time < 4.0f)
                    {
                        FieldVec4A peak = *centre;
                        peak.y = top;
                        FieldVec4B velocity;
                        point_velocity(&peak, reinterpret_cast<FieldVec4A*>(&velocity));
                        lib_water_grid_disturb(grid, reinterpret_cast<const LibVector4*>(&peak), length3(&velocity));
                    }

                    push_with_water_grid(centre, grid);
                }

                if (!in_water)
                {
                    FieldVec4A point = *centre;
                    point.y = level;
                    float size = sphere->radius;
                    point.x += 0.5f * size;
                    FieldVec4B velocity;
                    point_velocity(&point, reinterpret_cast<FieldVec4A*>(&velocity));
                    scale_vector3(&velocity, &velocity, time_step);
                    u32 id = object_id | 0x80000000;
                    on_splash(&point, reinterpret_cast<const FieldVec4A*>(&velocity), id);
                    point.x -= sphere->radius;
                    on_splash(&point, reinterpret_cast<const FieldVec4A*>(&velocity), id);
                }

                if (water_time < 15.0f)
                {
                    FieldVec4A point = *centre;
                    point.y += sphere->radius;
                    float size = sphere->radius;
                    point.x += 0.5f * size;
                    on_water_entry(&point, level);
                    point.x -= sphere->radius;
                    on_water_entry(&point, level);
                }

                break;
            }
            }
        }

        contact_flags |= FIELD_CONTACT_WATER;
        in_water = true;
        float ticks = g_frame_ticks;
        water_time += ticks;
    }
    else
    {
        in_water = false;
        water_time = 0.0f;
    }

    shape_root->shape_masks[0] = first;
    shape_root->shape_masks[1] = second;
}

/**
 * @brief Collide the body against the current object's map shapes: the shape resource first, then every listed shape
 * node, with the body's shape flags forced on for the pass.
 */
void FieldRigidBody::collide_with_map_shapes()
{
    if (ignore_map_shapes)
    {
        return;
    }

    FieldMapShapeChannel* shapes;
    FieldShapeEntry* node;
    u8 first;
    u8 second;
    FieldShapeDescriptor* flags = shape_root;
    first = flags->shape_masks[0];
    FieldObject* current = g_field_context_ref->context->loader->current_object;
    second = flags->shape_masks[1];

    if (!current)
    {
        return;
    }

    flags->shape_masks[0] = 1;
    shape_root->shape_masks[1] = 1;
    g_shape_test_mask = 1;
    g_second_shape_test_mask = SHAPE_MASK_ALL;
    shapes = reinterpret_cast<FieldMapShapeChannel*>(static_cast<FieldActor*>(current)->shape_channel);

    if (shapes)
    {
        FieldShapeResource* resource = shapes->get_shape();
        g_shape_test_records = reinterpret_cast<FieldShapeHeader*>(resource->data)->records;
        g_second_shape_test_records = body_shapes->records;
        collide_body_with_shape_tree(this, reinterpret_cast<FieldShapeDescriptor*>(resource->data + 1),
                      shape_root, 0);
        node = reinterpret_cast<FieldShapeEntry*>(&static_cast<FieldUpdateList&>(*shapes));

        for (;;)
        {
            node = static_cast<FieldShapeEntry*>(node->next);

            if (reinterpret_cast<FieldShapeEntry*>(&static_cast<FieldUpdateList&>(*shapes)) == node)
            {
                break;
            }

            g_shape_test_records = &node->record;
            collide_body_with_shape_tree(this, &node->shape, shape_root, 0);
        }
    }

    shape_root->shape_masks[0] = first;
    shape_root->shape_masks[1] = second;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", apply_contacts__14FieldRigidBodyFv);

/**
 * @brief While the body has a time step and is active, select the default shape layers; unless the body is frozen,
 * step the body and mark it stepped.
 */
void FieldRigidBody::step_physics()
{
    if (time_step == 0.0f || !is_active())
    {
        return;
    }

    g_shape_test_mask = 1;
    g_second_shape_test_mask = 1;

    if (asleep || time_step == 0.0f)
    {
        return;
    }

    collide_with_player();
    collide_with_bodies();
    collided = 1;
}



/**
 * @brief Step an active body: refresh its matrix and previous position, run the contact passes, and store the average
 * of the active contacts' vectors in the contact table with state 2.
 */
void FieldRigidBody::resolve_collisions()
{
    if (asleep || !is_active() || time_step == 0.0f)
    {
        return;
    }

    contact_flags = 0;
    push_transform();
    LibTransformOwner* owner = transform;

    if (!owner->matrix_ready)
    {
        owner->update_transform_matrix();
    }

    transform_matrix = transform->get_transform_matrix();
    previous_world_centre.set(*&world_centre);
    lib_transform_vector(transform_matrix, &local_centre, &world_centre);
    reinterpret_cast<s32*>(&contacts->average_correction)[3] = 0;
    g_shape_test_mask = 1;
    g_second_shape_test_mask = 1;
    collide_with_map_shapes();

    if (!(actor_flags & 0x8000000))
    {
        transform_shapes();
    }

    FieldContact* contact = contacts->records;
    FieldVec4B sum(0.0f, 0.0f, 0.0f, 1.0f);
    s32 count = 0;

    for (s32 i = 0; i < FIELD_CONTACT_COUNT; i++, contact++)
    {
        if (contact->active)
        {
            count++;
            FieldVec4B* total = &sum;
            add_vector3(total, total, &contact->correction);
        }
    }

    if (count > 0)
    {
        float scale = 1.0f / count;
        scale_vector3(&sum, &sum, scale);
        reinterpret_cast<FieldVec4B&>(contacts->average_correction).set(sum);
        reinterpret_cast<s32*>(&contacts->average_correction)[3] = 2;
    }

    float_on_water();
}

/**
 * @brief Compute the velocity of a point on the body, with w set to one.
 * @param point Aligned point.
 * @param velocity Aligned vector receiving the velocity.
 */
void FieldRigidBody::point_velocity(const FieldVec4A* point, FieldVec4A* velocity) const
{
    vu0_point_velocity(velocity, point, &world_centre, &angular_velocity, &linear_velocity);
    velocity->w = 1.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", step_motion__14FieldRigidBodyFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C9540);

/** @brief Update the node list, then apply gravity and update the children while the body is active. */
void FieldRigidBody::update()
{
    tint_flags = 0;
    reinterpret_cast<FieldUpdateList*>(&commands)->update_nodes();
    this->time_step = g_frame_seconds;
    collided = 0;
    impulse = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    angular_impulse = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);

    if (asleep || !is_active() || this->time_step == 0.0f)
    {
        return;
    }

    linear_momentum.y += 980.665f * mass * time_step;
    LibListSentinel* node = &shapes.sentinel;

    for (;;)
    {
        node = node->next;

        if (&shapes.sentinel == node)
        {
            break;
        }

        reinterpret_cast<FieldBoundingShape*>(node)->clear_transformed_flag();
    }

    if (!asleep && !neighbours_woken)
    {
        neighbours_woken = 1;
        wake_nearby_bodies();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C9AF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CA1E0);

/** @brief Reset the body's vectors and state flags, then clear the contact table and its eight records. */
void FieldRigidBody::stop_motion()
{
    linear_momentum = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    linear_velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    contacts->average_correction = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    angular_momentum = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    angular_velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    impulse = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    angular_impulse = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    asleep = 1;
    neighbours_woken = 0;
    collided = 0;
    in_water = 0;
    contact_flags = 0;
    water_time = 0;
    FieldContactTable* table = contacts;
    memset(table->motion_samples, 0, sizeof(table->motion_samples));

    for (s32 i = 0; i < FIELD_CONTACT_COUNT; i++)
    {
        FieldContact* contact = &table->records[i];
        contact->active = 0;
        contact->correction = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        contact->other_body = 0;
        contact->kind = 0;
    }
}

FieldRigidBody::~FieldRigidBody()
{
    shapes.release_nodes();
    delete contacts;
    contacts = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CACA0);

FieldLightingTask::~FieldLightingTask()
{
}

s32 func_002CAF30(void* object)
{
    return 2;
}

/** Makes a display current a few frames after it was created, then releases itself. */
class FieldDelayedDisplaySwitch : public LibListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldDelayedDisplaySwitch();

    /**
     * @brief Report this object's default list kind.
     * @return Always 2.
     */
    virtual s32 get_default_list_kind();

    /** @brief Count frames; on the fourth, make the stored display current and queue this object for release. */
    virtual void update();

    /**
     * @brief Create the object for a display.
     * @param display Display to make current.
     */
    FieldDelayedDisplaySwitch(LibListObject* display) : display(display), frames(0)
    {
    }

    LibListObject* display;
    u8 frames;
};


/** @brief Count frames; on the fourth, make the stored display current and queue this object for release. */
void FieldDelayedDisplaySwitch::update()
{
    if (3 < ++frames)
    {
        g_display_manager->current_display = display;
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", update__22FieldMenuDisplayCameraFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", step_glide__22FieldMenuDisplayCameraFv);

/**
 * @brief Add the first three components of a point to a transformed vector.
 * @param value Transformed vector.
 * @param point Point to add.
 * @return The sum, with value's fourth component.
 */
static inline FieldVec4B translate(const FieldVec4A& value, const FieldVec4B& point)
{
    FieldVec4B result(value);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
}

/**
 * @brief Build a unit quaternion from an axis and angle.
 * @param rotation Receives the quaternion.
 * @param axis_angle Axis in x, y and z, angle in radians in w.
 */
static inline void axis_rotation(FieldVec4B* rotation, const FieldVec4B& axis_angle)
{
    const LibVector4* axis = reinterpret_cast<const LibVector4*>(&axis_angle);
    lib_quaternion_from_axis_angle(rotation, axis);
    lib_normalize_quaternion(rotation);
}

extern float g_menu_spin_degrees;

/** FieldMenuDisplayCamera::view_angle_fade: raise or lower the orbit tilt by one step this frame, then go idle. */
enum FieldMenuViewAngleFade
{
    MENU_VIEW_ANGLE_INCREASE = 0,
    MENU_VIEW_ANGLE_DECREASE = 1,
    MENU_VIEW_ANGLE_IDLE = 0x80
};

/** FieldMenuDisplayCamera::move: the camera move update runs each frame. */
enum FieldMenuCameraMove
{
    MENU_CAMERA_MOVE_NONE = 0,
    MENU_CAMERA_MOVE_GLIDE = 1,
    MENU_CAMERA_MOVE_ORBIT = 2,
    MENU_CAMERA_MOVE_TURN = 3
};

/**
 * Menu camera that eases towards target positions and orientations: moves glide to a position, orbit the look-at point
 * or turn around it by a set of angles.
 */
class FieldMenuDisplayCamera : public LibCamera
{
public:
    /**
     * @brief Create the camera with no move, no target orientation and the view angle fade idle.
     * @param context Display context.
     */
    FieldMenuDisplayCamera(void* context) : LibCamera(context)
    {
        target_orientation = FieldVec4C(0.0f);
        target_translation.clear();
        look_at_point.clear();
        orbit_start.clear();
        move = MENU_CAMERA_MOVE_NONE;
        move_elapsed = 0.0f;
        move_time = 0.0f;
        turn_angles.clear();
        unk8ec = 0.0f;
        unk8e8 = 0.0f;
        view_angle_fade = MENU_VIEW_ANGLE_IDLE;
        view_angle = 0.0f;
    }

    /** @brief Destroy the camera. */
    virtual ~FieldMenuDisplayCamera();

    /** @brief Fade the view angle, run the current camera move, face the look-at point and update the camera. */
    virtual void update();

    /**
     * @brief Move the camera and its target position.
     * @param value New position.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Move the camera and its target position.
     * @param value New position.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Turn the camera and its target orientation.
     * @param value New orientation.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Turn the camera and its target orientation.
     * @param value New orientation.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Report the camera kind.
     * @return Always 2.
     */
    virtual s32 get_camera_kind();

    /** @brief Keep a copy of the screen bounds. */
    void save_screen_bounds();

    /** @brief Glide the position towards the target position. */
    void step_glide();

    /** @brief Orbit the look-at point, spinning by the shared orbit angle and tilted by the view angle. */
    void step_orbit();

    /** @brief Turn around the look-at point by a share of the turn angles each frame, easing the position towards the result. */
    void step_turn();

    /**
     * @brief Turn the camera to face a point.
     * @param point Point to face.
     * @param roll Roll angle in radians.
     * @param apply Nonzero to turn the camera now; zero only sets the target orientation.
     */
    void look_at(const FieldVec4B* point, float roll, s32 apply);

    /**
     * @brief Move a value towards its target over the move's remaining time.
     * @param value Value to move.
     * @param target Target value.
     * @param snap Distance per second under which the value jumps to the target.
     * @return One while the value is still moving, otherwise zero.
     */
    s32 approach(float* value, const float* target, float snap);

    FieldVec4C target_orientation;
    FieldVec4B target_translation;
    FieldVec4B look_at_point;
    FieldVec4B orbit_start;
    u8 move;
    u8 unk8c1[0xF];
    FieldVec4B turn_angles;
    float move_time;
    float move_elapsed;
    float unk8e8;
    float unk8ec;
    FieldVec4B saved_screen_min;
    FieldVec4B saved_screen_max;
    float view_angle;
    u8 view_angle_fade;
    u8 unk915[0x2B];
};


/** @brief Orbit the look-at point, spinning by the shared orbit angle and tilted by the view angle. */
void FieldMenuDisplayCamera::step_orbit()
{
    if (move_time <= 0.0f)
    {
        return;
    }

    if (move_time <= move_elapsed)
    {
        move = MENU_CAMERA_MOVE_NONE;
        return;
    }

    FieldVec4B offset = orbit_start - look_at_point;
    FieldVec4B rotation;
    FieldVec4B tilt;
    FieldVec4B spin;
    g_menu_spin_degrees += 0.4f;
    axis_rotation(&tilt, FieldVec4B(1.0f, 0.0f, 0.0f, view_angle));
    axis_rotation(&spin, FieldVec4B(0.0f, 1.0f, 0.0f, 0.017453292f * g_menu_spin_degrees));
    rotation = multiply_rotations(spin, tilt);
    lib_normalize_quaternion(&rotation);
    LibMatrix44Value matrix = lib_quaternion_to_scaled_matrix(rotation);
    lib_transpose_matrix(matrix);
    vu0_start_microprogram_830_matrix(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    offset = translate(lib_multiply_vector_matrix(offset, matrix), look_at_point);
    transform_dirty = 1;
    copy_vector(&translation, &offset);

    if (g_menu_spin_degrees >= 360.0f)
    {
        g_menu_spin_degrees = 0.0f;
    }
}

/** @brief Turn around the look-at point by a share of the turn angles each frame, easing the position towards the result. */
void FieldMenuDisplayCamera::step_turn()
{
    if (move_time <= 0.0f)
    {
        return;
    }

    if (move_time <= this->move_elapsed)
    {
        move = MENU_CAMERA_MOVE_NONE;
        return;
    }

    FieldVec4B offset = orbit_start - look_at_point;
    FieldVec4B angles = turn_angles * (1.0f / move_time) * move_elapsed;
    FieldVec4B rotation;
    move_elapsed += 1.0f;
    lib_quaternion_from_euler(&rotation, &angles.x);
    LibMatrix44Value matrix = lib_quaternion_to_scaled_matrix(rotation);
    lib_transpose_matrix(matrix);
    vu0_start_microprogram_830_matrix(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    offset = translate(lib_multiply_vector_matrix(offset, matrix), look_at_point);
    target_translation.set(offset);
    target_orientation.set(rotation);
    approach(&offset.x, &target_translation.x, 0.1f);
    approach(&offset.y, &target_translation.y, 0.1f);
    approach(&offset.z, &target_translation.z, 0.1f);
    transform_dirty = 1;
    copy_vector(&translation, &offset);
}

void func_002CB620(void* object)
{
    u8* bytes = (u8*)object;
    *(FieldVec4B*)(bytes + 0x8F0) = *(const FieldVec4A*)(bytes + 0x290);
    *(FieldVec4B*)(bytes + 0x900) = *(const FieldVec4A*)(bytes + 0x2A0);
}

/**
 * @brief Turn the camera to face a point.
 * @param point Point to face.
 * @param roll Roll angle in radians.
 * @param apply Nonzero to turn the camera now; zero only sets the target orientation.
 */
void FieldMenuDisplayCamera::look_at(const FieldVec4B* point, float roll, s32 apply)
{
    FieldVec4B position(*reinterpret_cast<const FieldVec4B*>(&translation));
    FieldVec4B direction = *point - position;
    LibMatrix44Value matrix;
    lib_matrix_look_at(&matrix, &position, &direction, roll);
    FieldVec4B rotation;
    lib_matrix_to_quaternion(&rotation, &matrix);

    if (apply)
    {
        target_orientation.set(rotation);
        transform_dirty = 1;
        copy_vector(&orientation, reinterpret_cast<const LibVector4*>(&rotation));
    }
    else
    {
        target_orientation.set(rotation);
    }
}

/**
 * @brief Move a value towards its target over the move's remaining time.
 * @param value Value to move.
 * @param target Target value.
 * @param snap Distance per second under which the value jumps to the target.
 * @return One while the value is still moving, otherwise zero.
 */
s32 FieldMenuDisplayCamera::approach(float* value, const float* target, float snap)
{
    float delta;
    float size;
    float step;

    if (move_time <= 0.0f)
    {
        return 0;
    }

    delta = *target - *value;

    if (delta == 0.0f)
    {
        return 0;
    }

    step = delta / move_time * field_frame_ticks();
    size = ee_abs(step);

    if (size < snap / move_time * field_frame_ticks())
    {
        *value = *target;
        return 0;
    }

    *value = *value + step;
    return 1;
}

/**
 * @brief Invoke the callback at offset 0x10 on the receiver's field at 0x4C.
 * @param object Receiver containing the callback interface at offset 0x4C.
 */
void func_002CB7A0(void* object)
{
    FieldCallbackDispatch10* callback = *(FieldCallbackDispatch10**)((u8*)object + 0x4C);
    callback->callback();
}

/**
 * @brief Ask the active menu window to close without fading the field back in.
 * @param object Unused.
 * @return Zero when no menu is open, one otherwise.
 */
s32 field_close_menu_without_fade(void* object)
{
    if (!g_menu_runtime)
    {
        return 0;
    }

    static_cast<FieldMenuWindow*>(g_menu_runtime->manager->controller->get_focus_window())->set_state(FIELD_MENU_CLOSE, FIELD_MENU_CLOSE_WITHOUT_FADE);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CB840);

void func_002CB980(FieldLinkedState* object, void* receiver, u32 value)
{
    object->unk24 = receiver;
    object->unk28 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CB990);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CBA50);

s32 field_menu_heap_has_room(void* owner);

/**
 * @brief Report whether every preloader and scene loader has finished, freeing preload buffers for the owner while it
 * still needs room.
 * @param owner Owner passed to field_menu_heap_has_room.
 * @return 1 when the loaders are done or the owner was satisfied, 0 while one is still busy.
 */
u8 field_free_preloads_for_menu(void* owner)
{
    FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
    FieldListLinks* node = manager->list_head();
    u8 done = 1;

    while (true)
    {
        node = node->next;

        if (manager->list_head() == node)
        {
            break;
        }

        FieldResourceLoadTask* task = static_cast<FieldResourceLoadTask*>(node);

        if (task->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || task->get_load_kind() == FIELD_LOAD_KIND_BATTLE)
        {
            if (task->get_load_kind() == FIELD_LOAD_KIND_BATTLE)
            {
                while (true)
                {
                    if (!static_cast<FieldResourcePreloader*>(task)->free_last_request_buffer())
                    {
                        break;
                    }

                    if (field_menu_heap_has_room(owner))
                    {
                        return 1;
                    }
                }
            }

            if (task->poll_request_release() == 1)
            {
                done = 1;
            }
            else
            {
                done = 0;
            }
        }
    }

    return done;
}

/**
 * @brief Report whether the heap has room: one 4000 KiB block, two 2000 KiB blocks, or one 2000 KiB block and two
 * thirds of 2000 KiB twice. Every probe block is freed again.
 * @param owner Unused.
 * @return 1 when one of the layouts fits.
 */
s32 func_002CC000(void* owner)
{
    void* third;
    void* second;
    void* first;
    void* whole = malloc(0x3E8000);

    if (whole)
    {
        free(whole);
        return 1;
    }

    first = malloc(0x1F4000);
    second = malloc(0x1F4000);

    if (first && second)
    {
        free(first);
        free(second);
        return 1;
    }

    if (first)
    {
        free(first);
    }

    if (second)
    {
        free(second);
    }

    first = malloc(0x1F4000);
    second = malloc(0x14D555);
    third = malloc(0x14D555);

    if (first && second && third)
    {
        free(first);
        free(second);
        free(third);
        return 1;
    }

    if (first)
    {
        free(first);
    }

    if (second)
    {
        free(second);
    }

    if (third)
    {
        free(third);
    }

    return 0;
}

/** @brief Make the scene's display current again and destroy the owner's display. */
void FieldMenuOwner::restore_scene_display()
{
    g_display_manager->current_display = g_field_context_ref->context->camera->active_camera;

    if (display)
    {
        display->destroy();
        display = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CC1C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CC300);

void func_002CC6B0(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk890 = *value;
    object->unk50 = 1;
    object->unk20 = *value;
}

void func_002CC6D0(unsigned __int128* vector)
{
    *vector = 0;
}

void func_002CC6E0(unsigned __int128* first, unsigned __int128* second, const unsigned __int128* source)
{
    unsigned __int128 value = *source;
    *second = value;
    *first = value;
}

FieldVector* func_002CC6F0(FieldVector* vector, float value)
{
    vector->x = value;
    vector->y = value;
    vector->z = value;
    vector->w = value;
    return vector;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", fit_display__14FieldMenuOwnerFv);

/** @brief Give the renderer back the light list the owner replaced, and release the owner's scene light. */
void FieldMenuOwner::restore_light_list()
{
    g_light_list = previous_lights;
    static_cast<LibRenderer*>(g_renderer)->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    resident_enqueue_object(g_resident_release_queues, light);
    light = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CC850);

void func_002CCB50(FieldVectorBits* value)
{
    value->bits = 0;
    value->vector.w = 1.0f;
}

/** Construct the receiver and clear its two observed fields. */
LibClass17C610::LibClass17C610()
{
    unk210 = 0;
    unk214 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CCBA0);

/**
 * @brief Report whether the menu window has closed; on closing, start the field fade-in unless the window asked
 * to skip it.
 * @return Zero while the window is open, otherwise one.
 */
u8 FieldMenuOwner::is_window_closed()
{
    u8 state = static_cast<FieldMenuWindow*>(this->menu_manager->controller->get_focus_window())->get_next_menu();

    if (state != FIELD_MENU_CLOSE)
    {
        return 0;
    }

    // TODO: This second test can never fail, but the game tests the state twice and dropping it changes the
    // branches.
    if (state == FIELD_MENU_CLOSE)
    {
        u8 flags = static_cast<FieldMenuWindow*>(this->menu_manager->controller->get_focus_window())->get_menu_argument();

        if (!(flags & FIELD_MENU_CLOSE_WITHOUT_FADE))
        {
            start_screen_transition(g_field_context_ref->context->script, 0, 0, 0x80000000, 0, 0, 0, 8.0f, 0.0f, 0.0f);
            FieldColorTransition* transition;
            (transition = g_field_context_ref->context->script->effects.transition)->depth = g_screen_overlay_depth;
            transition->draw_bucket_default = 10;
            this->close_delay = 8.0f;
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CCE40);

/** @brief Destroy the camera. */
FieldMenuDisplayCamera::~FieldMenuDisplayCamera()
{
}


/** @brief Release the request handler, the menu manager, the buffer slots and the menu runtime. */
void FieldMenuOwner::release_systems()
{
    if (request_handler)
    {
        lib_object_detach_owner(request_handler);
        request_handler->release();
        request_handler = 0;
    }

    if (menu_manager)
    {
        lib_object_detach_owner(menu_manager);
        menu_manager->release();
        menu_manager = 0;
    }

    if (buffers)
    {
        buffers->release();
        buffers = 0;
    }

    if (g_menu_runtime)
    {
        if (g_menu_runtime)
        {
            delete g_menu_runtime;
            g_menu_runtime = 0;
        }
    }
}

/** @brief Destroy the runtime. */
FieldMenuRuntime::~FieldMenuRuntime()
{
}

/**
 * @brief Create the request handler, the menu manager, the buffer slots and the menu runtime.
 * @return True when all four were created.
 */
u8 FieldMenuOwner::create_systems()
{
    if (create_request_handler() == false)
    {
        return false;
    }

    if (create_menu_manager() == false)
    {
        return false;
    }

    if (create_buffer_slots() == false)
    {
        return false;
    }

    if (create_runtime() == false)
    {
        return false;
    }

    request_handler->unk24 = (u32)menu_manager;
    request_handler->buffer_slots = buffers;
    return true;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD4E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD5C0);

/** @brief Destroy the menu owner. */
FieldMenuOwner::~FieldMenuOwner()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD6F0);

/**
 * @brief Look up the resident save section, note whether this is the main menu, then prepare the owner.
 * @param requested_menu FieldMenuId to open; FIELD_MENU_MAIN sets is_main_menu.
 * @param argument Menu argument.
 */
FieldMenuOwner::FieldMenuOwner(s32 requested_menu, u32 argument)
{
    resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (requested_menu == FIELD_MENU_MAIN)
    {
        is_main_menu = 1;
    }
    else
    {
        is_main_menu = 0;
    }

    prepare(requested_menu, argument);
}

s32 func_002CD940(void* object)
{
    return 2;
}

void func_002CD950(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk880 = *value;
    object->unk50 = 1;
    object->unk30 = *value;
}

void func_002CD970(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk880 = *value;
    object->unk50 = 1;
    object->unk30 = *value;
}

void func_002CD990(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk890 = *value;
    object->unk50 = 1;
    object->unk20 = *value;
}

s32 func_002CD9B0(void* object)
{
    return 3;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD9E0);

s32 func_002CDA70(void* object)
{
    return 9;
}

/** @brief Run the next shutdown stage; after the last one, ask the field to exit and release the sequence. */
void FieldShutdownSequence::update()
{
    field_run_shutdown_stage(g_field_context_ref->context, stage);
    stage++;

    if (stage >= 4)
    {
        g_field_context_ref->context->state_flags.exit_requested = 1;
        g_program_running = 0;
        lib_object_detach_owner(this);
        release();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CDB10);

bool ResidentContext::is_disc_notice_shown()
{
    FieldDiscNotice* notice = disc_notice;

    if (notice == 0)
    {
        return false;
    }

    return notice->read_notice_shown || notice->flag_notice_shown;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CDBA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", rebuild_field_display__FP15ResidentContextiUi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CE4F0);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002CE640(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Release the current update callback and retain its replacement.
 * @param context Field context owning the callback.
 * @param callback Replacement callback, or null.
 */
void field_set_update_callback(ResidentContext* context, FieldMapChange* callback)
{
    if (context->update_callback != 0)
    {
        context->update_callback->release_map_change();
        context->update_callback = 0;
    }

    context->update_callback = callback;
}

/**
 * @brief Recalculate the scaled field increments and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment; ordered values at or below zero retain the current one.
 */
static inline void field_apply_time_step(ResidentContext* context, float step)
{
    if (!(step <= 0.0f))
    {
        context->time_step = step;
    }

    float scaled_step = context->time_step * context->time_scale;
    g_frame_ticks = scaled_step;
    g_frame_seconds = scaled_step / 60.0f;

    if (g_field_runtime != 0)
    {
        g_field_runtime->rate = scaled_step;
    }
}

/**
 * @brief Recalculate the scaled field increments and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment; ordered values at or below zero retain the current one.
 */
void field_update_time_step(ResidentContext* context, float step)
{
    field_apply_time_step(context, step);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CE710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CE8E0);

void func_002CEEB0(void* object)
{
    func_002CFA20(object);
    func_002CE8E0(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", field_run_shutdown_stage__FP15ResidentContexti);

/** @brief Release the listed objects and destroy the inherited list. */
FieldOccluderList::~FieldOccluderList()
{
    release_nodes();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CFA20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D1AB0);

void field_clear_flags_5000(void* object)
{
    func_137F40((u8*)object + 0x184, 0, 4);
}

/** @brief Disable display blending and restore the default alpha. */
FieldDisplayBlendNode::~FieldDisplayBlendNode()
{
    LibDisplay* state = g_display;
    state->blend_enabled = 0;
    state->blend_alpha = 0.5f;
}

s32 func_002D1C40(void* object)
{
    return 14;
}

void func_002D1C50(void)
{
    func_4F4840(g_quaternion_curve_track_pool);
}

void func_002D1C70(FieldRecordQueue* object, u32 value, u8 kind, u8 flag)
{
    if (object->unk31 < object->unk24)
    {
        FieldRecord1C* record = &object->unk1c[object->unk31];
        record->unk0c = -1;
        record->unk04 = 0;
        record->unk10 = 0;
        record->unk16_0 = 0;
        record->unk16_1 = 1;
        record->unk08_0 = 0;
        record->unk16_2 = 0;
        record->unk14 = 0;
        record->unk15 = 0;
        record = &object->unk1c[object->unk31];
        record->unk04 = value;
        record->unk08_0 = 1;
        object->unk1c[object->unk31].unk16_1 = flag;
        object->unk1c[object->unk31].unk16_0 = 1;
        object->unk1c[object->unk31].unk14 = object->unk31;
        object->unk1c[object->unk31].unk15 = kind;
        object->unk31++;
    }
}

s32 func_002D1DE0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D1E40);

FieldPooledFloatTrack::~FieldPooledFloatTrack()
{
}

/** @brief Construct the track. */
FieldPooledFloatTrack::FieldPooledFloatTrack()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2290);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D22F0);

s32 func_002D2490(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D24F0);

FieldPooledVectorTrack::~FieldPooledVectorTrack()
{
}

/** @brief Construct the track. */
FieldPooledVectorTrack::FieldPooledVectorTrack()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D28E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2950);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D29B0);

s32 func_002D2B50(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2BB0);

FieldPooledSlerpQuaternionTrack::~FieldPooledSlerpQuaternionTrack()
{
}

/** @brief Construct the track. */
FieldPooledSlerpQuaternionTrack::FieldPooledSlerpQuaternionTrack()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2F80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2FE0);

s32 func_002D3180(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D31E0);

/** @brief Construct the keyframe object. */
FieldPooledHermiteTrack::FieldPooledHermiteTrack()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D3550);

s32 func_002D36F0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D3750);

FieldPooledHermiteVectorTrack::~FieldPooledHermiteVectorTrack()
{
}

/** @brief Construct the track. */
FieldPooledHermiteVectorTrack::FieldPooledHermiteVectorTrack()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D3B30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D3B90);

s32 func_002D3D30(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D3D90);

FieldPooledFloatQuaternionTrack::~FieldPooledFloatQuaternionTrack()
{
}

extern u8 D_17BB30[];
extern u8 D_17ACD0[];
extern u8 D_179540[];

struct FieldPrimaryVTableState
{
    void* vtable;
};

void* func_002D40E0(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D8130(object);
    state->vtable = D_17BB30;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4120);

s32 func_002D42B0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4310);

FieldPooledQuaternionCurveTrack::~FieldPooledQuaternionCurveTrack()
{
}

void* func_002D4670(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D8B70(object);
    state->vtable = D_17ACD0;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D46B0);

s32 func_002D4850(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D48B0);

FieldPooledPackedQuaternionTrack::~FieldPooledPackedQuaternionTrack()
{
}

void* func_002D4C20(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D7EF0(object);
    state->vtable = D_179540;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4C60);

void func_002D4E00(void)
{
    func_4815A0();
}

void FieldPooledHermiteVectorTrack::release_track()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

/**
 * @brief Clear the receiver state, then update it through the shared context.
 * @param object Receiver to update.
 */
void func_002D4E80(void* object)
{
    func_002D7D00(object);
    func_002D7EA0(D_001B66A0, object);
}

void func_002D4EB0(void)
{
    func_481620();
}

void FieldPooledVectorTrack::release_track()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

/**
 * @brief Reset receiver state, then update it through the shared context.
 * @param object Receiver to update.
 */
void func_002D4F30(void* object)
{
    func_002D70E0(object);
    func_002D7E50(D_001B6694, object);
}

struct ResetVector90_002C55D0 { u8 pad[0x90]; FieldVec4B value; };

void func_002D4F60(void* object)
{
    ((ResetVector90_002C55D0*)object)->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_002D6D10((FieldSequenceState20*)object);
}

/**
 * @brief Scale all four components of a vector.
 * @param scale Factor to multiply by.
 * @param vector Vector to scale.
 * @return The scaled vector.
 */
static inline FieldVec4B track_vector_scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B track_vector_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A FieldVectorTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;

    if (!keys || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<FieldVectorKey*>(keys)[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[0].value);
    }

    if (key < static_cast<FieldVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = fold_key(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[0].value);
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[state.key_count - 1].value);
        }

        extrapolate = find_segment(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        FieldVec4B* first = lower >= 0 ? &static_cast<FieldVectorKey*>(keys)[lower].value : &single_key;
        history.clear_samples();
        history.push_sample(first->w, reinterpret_cast<const FieldVec4A*>(first));
        s32 last = state.key_count - 1;
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < static_cast<FieldVectorKey*>(keys)[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < static_cast<FieldVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            FieldVectorKey* entries = static_cast<FieldVectorKey*>(keys);
            FieldVectorKey* second = entries + upper_index;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&entries[0].value));
        }
        else if (lower < upper_index)
        {
            FieldVectorKey* second = static_cast<FieldVectorKey*>(keys) + upper_index;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&second->value));
        }
        else
        {
            FieldVectorKey* second = static_cast<FieldVectorKey*>(keys) + last;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[upper_index].value));
        }
    }

    FieldVec4B result = history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        FieldVec4B delta = track_vector_difference(static_cast<FieldVectorKey*>(keys)[state.key_count - 1].value, static_cast<FieldVectorKey*>(keys)[0].value);
        result += track_vector_scaled((float)state.cycle_count, delta);
    }

    rate = track_vector_scaled(1.0f / g_frame_ticks, track_vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}

/**
 * @brief Subtract the first three components.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return Difference, keeping the left vector's fourth component.
 */
static inline FieldVec4A sequence_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

void FieldVectorTrack::get_total_change(FieldVec4B* output) const
{
    if (keys != 0)
    {
        *output = sequence_difference(static_cast<const FieldVectorKey*>(keys)[state.key_count - 1].value, static_cast<const FieldVectorKey*>(keys)[0].value);
    }
}

void func_002D5500(const void* object, void* result)
{
    *(FieldVec4B*)result = *(const FieldVec4A*)((const u8*)object + 0xA0);
}

void func_002D5520(void* object)
{
    *(u32*)((u8*)object + 0x48) = 0;
    func_002D71E0((FieldSequenceState10*)object);
}

void func_002D5540(void* object, float* result)
{
    float* values = *(float**)((u8*)object + 4);

    if (values != 0)
    {
        s16 count = *(s16*)((u8*)object + 0x18);
        *result = values[count * 2 - 1] - values[1];
    }
}

void func_002D5570(const FieldFloat4C* object, float* result)
{
    *result = object->unk4c;
}

FieldQuaternionHistory::FieldQuaternionHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}
