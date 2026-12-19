#include "include_asm.h"
#include "overlays/1067-00/corner_boxes.h"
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
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/triangle_plane_vu0.h"
#include "ee.h"
#include "overlays/1067-00/ray_sphere_vu0.h"
#include "overlays/1067-00/segment_closest_vu0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/tangent_vu0.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/rigid_step_vu0.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "overlays/1067-00/segment_midpoint_vu0.h"
#include "overlays/1067-00/contact_impulse_vu0.h"
#include "overlays/1067-00/rigid_integrate_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/rigid_body.h"

enum
{
    BOX_CORNER_COUNT = 8,
    BOX_FACE_COUNT = 6,
    BOX_EDGE_COUNT = 12
};

static const float FLOAT_MAX = 3.4028235e38f;
static const float SPHERE_VOLUME_FACTOR = 4.1887903f;
static const float FIELD_FRICTION = 0.9f;
static const float WATER_DAMPING = 6000.0f;
static const float AIR_DAMPING = 30.0f;

/** Shape mask that lets a shape test meet every shape. */
enum
{
    SHAPE_MASK_ALL = 0xFF
};

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void on_impact(void* object)
{
}

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void on_splash(void* object)
{
}

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void on_water_entry(void* object)
{
}

/**
 * @brief Set or clear a rigid body's asleep flag; callers pass zero to wake the body.
 * @param value New flag value.
 */
void FieldFlags4B5::set_asleep(u8 value)
{
    asleep = value;
}

/**
 * @brief The rigid body's set_visible: only store the hidden flag, leaving the scene alone.
 * @param enable Nonzero to show.
 * @param update Nonzero to store !enable in the hidden flag.
 */
void FieldRigidBodyHiddenView::store_hidden_flag(u32 enable, u32 update)
{
    if (update != 0)
    {
        is_hidden = enable ? 0 : 1;
    }
}

/**
 * @brief The rigid body's set_position: copy the new position when one is given, without snapping to the ground.
 * @param value New position, or null.
 */
void FieldRigidBodyPositionView::set_position_unsnapped(const unsigned __int128* value)
{
    if (value != 0)
    {
        this->position = *value;
    }
}

/** Shape side of a box test, as far as fill_from_shape reads it. */
struct FieldBoxFrameShape
{
    u8 unk00[4];
    LibTransform* transform;
};

/** Bounds side of a box test, with a pointer to its two corners. */
struct FieldBoxFrameBounds
{
    u8 unk00[0x18];
    FieldVec4A* corners;
};

class FieldVec4A;

/** 0xB0-byte box frame: a matrix, then the corner difference and sum moved by the shape's offset. */
struct FieldBoxFrame
{
    /**
     * @brief Fill a box frame from a shape's transform and a pair of corners.
     * @param shape Shape whose transform matrix goes through the VU0 microprogram at 0x2D0.
     * @param bounds Bounds with the two corners.
     * @param unused Not used.
     */
    void fill_from_shape(FieldBoxFrameShape* shape, FieldBoxFrameBounds* bounds, const FieldVec4A* unused);

    LibMatrix44Value matrix;
    FieldVec4A extent;
    FieldVec4A centre;
    u8 unk60[0x50];
};

/**
 * @brief Add an offset's first three components to a vector, keeping its fourth.
 * @param vector Vector to move.
 * @param offset Offset to add.
 */
static inline void box_frame_move(FieldVec4A* vector, const LibVector4* offset)
{
    float x = vector->x;
    vector->x = x + offset->x;
    float y = vector->y;
    vector->y = y + offset->y;
    float z = vector->z;
    vector->z = z + offset->z;
    // TODO: Writing w back keeps the game's reload and store of it; probably an element-wise copy originally.
    float w = vector->w;
    vector->w = w;
}

/**
 * @brief Fill a box frame from a shape's transform and a pair of corners.
 * @param shape Shape whose transform matrix goes through the VU0 microprogram at 0x2D0.
 * @param bounds Bounds with the two corners.
 * @param unused Not used.
 */
void FieldBoxFrame::fill_from_shape(FieldBoxFrameShape* shape, FieldBoxFrameBounds* bounds, const FieldVec4A* unused)
{
    LibTransform* transform = shape->transform;
    vu0_start_microprogram_2d0_vf1_vf4(transform->get_transform_matrix());
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    const FieldVec4A* high = &bounds->corners[1];
    const FieldVec4A* low = &bounds->corners[0];
    extent.x = high->x - low->x;
    extent.y = high->y - low->y;
    extent.z = high->z - low->z;
    extent.w = high->w;
    centre.x = high->x + low->x;
    centre.y = high->y + low->y;
    centre.z = high->z + low->z;
    centre.w = high->w;
    box_frame_move(&extent, transform->get_offset_translation());
    box_frame_move(&centre, transform->get_offset_translation());
}

/**
 * @brief Report whether a row holds at least two values of a reference triple before its first 0xFF.
 * @param set Reference triple index.
 * @param row Row index.
 * @return One when at least two matches are found, otherwise zero.
 */
s32 FieldRows66::row_has_triple(s32 set, s32 row)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 6; i++)
    {
        s8 value = rows[row][i];

        if (value == 0xFF)
        {
            break;
        }

        if (value == g_box_corner_faces[set][0])
        {
            count++;
        }

        if (value == g_box_corner_faces[set][1])
        {
            count++;
        }

        if (value == g_box_corner_faces[set][2])
        {
            count++;
        }

        if (count >= 2)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Report whether two rows together hold at least four values of a reference pair before their first 0xFF.
 * @param rows Index of the pair of rows to search.
 * @param pair Index of the reference pair.
 * @return True when at least four matches are found.
 */
bool FieldRows66::rows_have_pair(s32 rows, s32 pair)
{
    s8 count = 0;
    s8 first = g_box_edge_faces[pair][0];
    s8 second = g_box_edge_faces[pair][1];

    for (s32 i = 0; i < 2; i++)
    {
        for (s32 j = 0; j < 6; j++)
        {
            s8 value = this->rows[g_box_edge_faces[rows][i]][j];

            if (value == 0xFF)
            {
                break;
            }

            if (first == value)
            {
                count++;
            }
            else if (second == value)
            {
                count++;
            }
        }
    }

    return count >= 4;
}

/**
 * @brief Set each corner flag whose three adjoining face flags are all set; clear flags are left as they are.
 */
void FieldBoxFlags8A::set_corner_flags()
{
    if (faces[0])
    {
        if (faces[1])
        {
            if (faces[3])
            {
                corners[0] = 1;
            }

            if (faces[4])
            {
                corners[1] = 1;
            }
        }

        if (faces[2])
        {
            if (faces[3])
            {
                corners[4] = 1;
            }

            if (faces[4])
            {
                corners[5] = 1;
            }
        }
    }

    if (faces[5])
    {
        if (faces[1])
        {
            if (faces[3])
            {
                corners[2] = 1;
            }

            if (faces[4])
            {
                corners[3] = 1;
            }
        }

        if (faces[2])
        {
            if (faces[3])
            {
                corners[6] = 1;
            }

            if (faces[4])
            {
                corners[7] = 1;
            }
        }
    }
}

/**
 * @brief Draw a random offset in hundredths around zero.
 *
 * The difference stays unsigned when it is converted, so draws below 50 wrap to huge values instead of negative ones.
 * @return 0.01 times the random value modulo 100, minus 50.
 */
static inline float random_centered_hundredth()
{
    return 0.01f * (float)(field_random_spread(100) - 50);
}

/**
 * @brief Wake a body with a small random angular push scaled by its mass, then refresh its transform and world centre.
 * @param object Body to wake.
 */
void wake_body(void* object)
{
    FieldRigidBody* body = static_cast<FieldRigidBody*>(object);

    body->set_asleep(0);
    FieldVec4B push(random_centered_hundredth(), random_centered_hundredth(), random_centered_hundredth(), 1.0f);
    push *= body->mass / 20000.0f;
    reinterpret_cast<FieldVec4B&>(body->angular_momentum) += push;
    body->contact_flags |= FIELD_CONTACT_NUDGE;
    static_cast<LibTransform*>(body->transform)->update_transform_matrix();
    func_00433730(*reinterpret_cast<void**>(body->transform_matrix), &body->unk44c[4], body->unk44c + 0x14);
}

/**
 * @brief Report whether a list walk is back at the list's sentinel.
 * @param node Current node.
 * @param sentinel List sentinel.
 * @return True at the sentinel.
 */
static inline bool field_list_at_end(const LibListSentinel* node, const LibListSentinel* sentinel)
{
    if (sentinel == node)
    {
        return true;
    }

    return false;
}

/**
 * @brief Transform each of the body's shapes by its matrix and work out the box around all of them: the corners of
 *        each box shape, or the box around each sphere shape.
 * @param min Receives the minimum corner.
 * @param max Receives the maximum corner.
 */
void FieldRigidBody::compute_bounds(FieldVec4A* min, FieldVec4A* max)
{
    FieldVec4A extent;
    const FieldVec4A& lowest = FieldVec4A(FLOAT_MAX);
    *min = lowest;
    const FieldVec4A& highest = FieldVec4A(-FLOAT_MAX);
    *max = highest;
    vu0_load_bounds_vf1_vf2(min, max);
    LibListSentinel* node = &shapes.sentinel;

    for (;;)
    {
        node = node->next;

        if (field_list_at_end(node, &shapes.sentinel))
        {
            break;
        }

        FieldBoundingShape* shape = reinterpret_cast<FieldBoundingShape*>(node);

        if (!shape->unk14[0])
        {
            FieldBoundingBox* box = static_cast<FieldBoundingBox*>(shape);
            box->apply_transform(*reinterpret_cast<const FieldMatrix44**>(transform_matrix));

            for (s32 i = 0; i < BOX_CORNER_COUNT; i++)
            {
                vu0_extend_bounds_vf1_vf2(&box->world_corners[i]);
            }
        }
        else
        {
            FieldBoundingSphere* sphere = static_cast<FieldBoundingSphere*>(shape);
            sphere->apply_transform(*reinterpret_cast<const FieldMatrix44**>(transform_matrix));
            extent.x = sphere->radius;
            extent.y = sphere->radius;
            extent.z = sphere->radius;
            vu0_extend_bounds_vf1_vf2_box(&sphere->world_center, &extent);
        }
    }

    vu0_store_bounds_vf1_vf2(min, max);
}

class FieldLoader;

/**
 * @brief Create the body's contact table unless it already has one.
 * @param body Body that owns the table.
 * @return Whether the body has a contact table.
 */
static inline bool field_create_contacts(FieldRigidBody* body)
{
    if (!body->contacts)
    {
        body->contacts = new (0) FieldContactTable;

        if (!body->contacts)
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Create the contact table if needed, clear it, and reset the base state.
 * @return 0 when the table cannot be created, otherwise 1.
 */
s32 FieldRigidBody::reload()
{
    if (!field_create_contacts(this))
    {
        return 0;
    }

    contacts->average_correction = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    memset_guess(contacts->motion_samples, 0, sizeof(contacts->motion_samples));
    push_transform();
    is_unloaded = 0;
    unload_pending = 0;
    return 1;
}

/**
 * @brief Run the base handler, free the contact table, drop the transform and shapes, and mark the body unloaded.
 * @param value Release mode; the release ring passes zero.
 */
void FieldRigidBody::unload(s32 value)
{
    FieldActor::unload(value);
    delete contacts;
    contacts = 0;
    transform = 0;
    shape_root = 0;
    shapes.release_nodes();
    is_unloaded = 1;
}

/**
 * @brief Push a body: add a direction to its linear momentum, scaled by an amount times its mass over 60.
 * @param actor Body to push.
 * @param direction Direction of the push.
 * @param amount Push strength.
 */
void add_scaled_direction(FieldRigidBody* actor, const FieldVec4A* direction, float amount)
{
    float step = 0.016666668f * (amount * actor->mass);
    float x = direction->x * step;
    float y = direction->y * step;
    float z = direction->z * step;

    // TODO: The cast only makes the position load number first; the w copy is in the target too.
    actor->linear_momentum.x = static_cast<float>(actor->linear_momentum.x) + x;
    actor->linear_momentum.y += y;
    actor->linear_momentum.z += z;
    actor->linear_momentum.w = actor->linear_momentum.w;
}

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
 * @brief Restore the initial position and rotation, stop the body, rebuild the world inverse inertia and mark every
 *        shape for transforming again.
 * @param flag Unused.
 */
void FieldRigidBody::reset_to_initial_pose(s32 flag)
{
    LibMatrix44Value rotation_matrix;
    LibMatrix44Value transposed;

    position = initial_position;
    rotation = initial_rotation;
    push_transform();
    stop_motion();
    vu0_start_microprogram_720_vf5(&rotation);
    matrix_row_vector(rotation_matrix, 3).x = 0.0f;
    matrix_row_vector(rotation_matrix, 3).y = 0.0f;
    matrix_row_vector(rotation_matrix, 3).z = 0.0f;
    matrix_row_vector(rotation_matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&rotation_matrix);
    ee_transpose_matrix(&transposed, &rotation_matrix);
    vu0_multiply_matrix_output_first(&transposed, &transposed, inverse_inertia);
    vu0_multiply_matrix_output_first(world_inverse_inertia, &transposed, &rotation_matrix);

    LibListSentinel* node = &shapes.sentinel;

    for (;;)
    {
        node = node->next;

        if (list_at_end(&shapes.sentinel, node))
        {
            break;
        }

        reinterpret_cast<FieldBoundingShape*>(node)->clear_transformed_flag();
    }
}

/**
 * @brief Intersect a ray with a sphere.
 * @param object Unused.
 * @param center Sphere centre.
 * @param direction Ray direction.
 * @param origin Ray origin.
 * @param radius Sphere radius.
 * @param hits Receives the two intersection points.
 * @return One when the ray meets the sphere, otherwise zero.
 */
s32 intersect_ray_sphere(void* object, const FieldVec4A* center, const FieldVec4A* direction, const FieldVec4A* origin,
                             float radius, FieldVec4A* hits)
{
    FieldVec4A terms;
    FieldVec4A distances;
    float root;

    vu0_ray_sphere_terms(origin, center, direction, &terms);
    root = terms.y * terms.y - 2.0f * terms.x * (terms.z - radius * radius);

    if (root < 0.0f)
    {
        return 0;
    }

    root = ee_sqrt_in_place(root);
    distances.x = (-terms.y + root) / terms.x;
    distances.y = (-terms.y - root) / terms.x;
    vu0_ray_sphere_points(&distances, &hits[0], &hits[1]);
    return 1;
}

/**
 * @brief Find the closest points between two segments.
 * @param object Unused.
 * @param points The two segments' end points: a0, a1, b0 and b1.
 * @param closest Receives the point on the first segment, then the point on the second.
 */
void closest_segment_points(void* object, const FieldVec4A* const* points, FieldVec4A* closest)
{
    const FieldVec4A* a0 = points[0];
    const FieldVec4A* a1 = points[1];
    const FieldVec4A* b0 = points[2];
    const FieldVec4A* b1 = points[3];
    FieldVec4A determinant;

    vu0_segment_closest_setup(a0, a1, b0, b1, &determinant);

    if (determinant.x != 0.0f)
    {
        vu0_segment_closest_parameter();
    }
    else
    {
        vu0_segment_closest_parallel();
    }

    vu0_segment_closest_points(&closest[0], &closest[1]);
}

/**
 * @brief Intersect a line with a plane.
 * @param plane 16-byte aligned plane: normal in x, y and z, distance in w.
 * @param origin 16-byte aligned point on the line.
 * @param direction 16-byte aligned line direction.
 * @param output 16-byte aligned destination; receives the intersection with w = 1.
 */
void intersect_line_plane(const void* plane, const void* origin, const void* direction, void* output)
{
    vu0_intersect_plane(plane, origin, direction, output);
}

/**
 * @brief Compute the plane through a triangle.
 * @param triangle Three 16-byte aligned points.
 * @param plane 16-byte aligned destination: unit normal in x, y and z, distance in w.
 */
void triangle_plane(const FieldVec4A* triangle, FieldVec4A* plane)
{
    vu0_triangle_plane(&triangle[0], &triangle[1], &triangle[2], plane);
}

/**
 * @brief Compute the ground plane under a point from the ground heights at three nearby points.
 * @param owner Requesting object; unused.
 * @param position Point to sample around.
 * @param plane Receives the ground plane.
 */
void ground_plane_at(void* owner, const FieldVec4A* position, FieldVec4A* plane)
{
    FieldVec4A triangle[3];
    float height;

    triangle[0] = *position;
    triangle[1] = *position;
    triangle[2] = *position;
    triangle[0].z += 3.0f;
    triangle[0].x -= 1.5f;
    triangle[1].x -= 3.0f;
    triangle[1].z -= 1.5f;

    if (reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->ground_height_within_step(&triangle[0], &height))
    {
        triangle[0].y = height;
    }

    if (reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->ground_height_within_step(&triangle[1], &height))
    {
        triangle[1].y = height;
    }

    if (reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->ground_height_within_step(&triangle[2], &height))
    {
        triangle[2].y = height;
    }

    triangle_plane(triangle, plane);
}

/**
 * @brief Find a free contact record, unless an active one is within 2.5 of the point.
 * @param point Point to test, or null to skip the distance check.
 * @return First inactive record, or null when a contact is too close or none is free.
 */
FieldContact* FieldRigidBody::find_free_contact(const FieldVec4A* point)
{
    FieldContact* records = contacts->records;

    if (point)
    {
        for (s32 i = 0; i < FIELD_CONTACT_COUNT; i++)
        {
            if (records[i].active)
            {
                FieldVec4A delta = *point;
                float x = delta.x;
                delta.x = x - records[i].position.x;
                delta.y -= records[i].position.y;
                delta.z -= records[i].position.z;
                // TODO: The self-assignment keeps the game's reload and store of w; probably an element-wise vector copy originally.
                delta.w = delta.w;

                if (field_vector_length(delta) < 2.5f)
                {
                    return 0;
                }
            }
        }
    }

    for (s32 i = 0; i < FIELD_CONTACT_COUNT; i++)
    {
        if (!records[i].active)
        {
            return &records[i];
        }
    }

    return 0;
}

/** Vector of the last shape hit. */
extern FieldVec4A g_last_hit_impulse;

/** Position of the last shape hit. */
extern FieldVec4A g_last_hit_point;

/** @brief Squared length of a vector's first three components. */
static inline float length_squared3(const void* vector)
{
    FieldVec4A result;
    vu0_length_squared_xyz(vector, &result);
    return result.x;
}

/** @brief Length of a vector's first three components. */
static inline float length3(const void* vector)
{
    FieldVec4A result;
    vu0_length_xyz(&result, vector);
    return result.x;
}

/**
 * @brief Record a contact between two spheres of a body.
 * @param contact Free contact record.
 * @param point Point on the first sphere's surface facing the second.
 * @param normal Unit direction from the second sphere's centre to the first's.
 * @param offset From the first point to the far side of the second sphere.
 * @return Nonzero when the contact was recorded.
 */
s32 FieldRigidBody::record_sphere_contact(FieldContact* contact, const FieldVec4A* point, const FieldVec4A* normal, const FieldVec4A* offset)
{
    FieldVec4B velocity;
    FieldVec4B arm(*reinterpret_cast<const FieldVec4B*>(point));

    arm -= reinterpret_cast<const FieldVec4B&>(unk44c[0x14]);
    vu0_cross_xyz(&velocity, &angular_velocity, &arm);
    velocity.w = 1.0f;
    // TODO: Nothing reads friction, but the game still loads its 0.9; only a second dead assignment keeps the load.
    float friction = FIELD_FRICTION;
    velocity = reinterpret_cast<const FieldVec4B&>(this->linear_velocity) + velocity;
    FieldVec4B relative(velocity);
    float approach = dot3(normal, &relative);

    if (approach > 0.0f)
    {
        return 0;
    }

    float scale = length_squared3(normal) / this->mass;
    FieldVec4B turn;
    vu0_cross_xyz(&turn, &arm, normal);
    turn.w = 1.0f;
    func_00433730(world_inverse_inertia, &turn, &turn);
    vu0_cross_xyz(&turn, &turn, &arm);
    turn.w = 1.0f;
    scale += dot3(normal, &turn);

    if (scale != 0.0f)
    {
        scale = -1.3f * approach / scale;
    }

    FieldVec4B impulse(*reinterpret_cast<const FieldVec4B*>(normal));
    impulse *= scale;

    if (length3(&impulse) < 200.0f)
    {
        apply_force(&impulse, &arm, reinterpret_cast<const FieldVec4B*>(normal), this->friction);
        contact->position = *point;
        contact->correction.set(*reinterpret_cast<const FieldVec4B*>(offset));
        contact->kind = FIELD_CONTACT_FIELD;
        contact->other_body = 0;
        contact->active = 1;
        this->set_asleep(0);
        return 0;
    }

    if (length3(&velocity) == 0.0f)
    {
        return 0;
    }

    impulse.x *= -1.0f;
    impulse.y *= -1.0f;
    impulse.z *= -1.0f;
    reinterpret_cast<FieldVec4B&>(g_last_hit_impulse).set(impulse);
    reinterpret_cast<FieldVec4B&>(g_last_hit_point).set(*reinterpret_cast<const FieldVec4B*>(point));
    return 1;
}

/**
 * @brief Work out the friction against sliding along a plane: project a velocity change onto the plane and give it
 * length -friction_factor * force_magnitude against the slide; a change along the normal leaves the normalized
 * (x, y, z, 1) scaled by the same factor instead.
 * @param object Unused.
 * @param vector Velocity change to project.
 * @param normal Plane normal.
 * @param force_magnitude Size of the force pressing on the plane.
 * @param output Receives the friction.
 * @param friction_factor Friction coefficient.
 */
void plane_friction(void* object, const FieldVec4A* vector, const FieldVec4A* normal, float force_magnitude,
                              FieldVec4A* output, float friction_factor)
{
    FieldVec4A length_squared;
    float length;
    float factor;

    vu0_plane_tangent(vector, normal, output, &length_squared);
    length = length_squared.x;

    if (length > 0.0f)
    {
        factor = ee_sqrt(length);
        factor = -friction_factor * force_magnitude / factor;
        output->x *= factor;
        output->y *= factor;
        output->z *= factor;
    }
    else
    {
        output->w = 1.0f;
        func_004CF640(&output->x);
        float unit_factor = -friction_factor * force_magnitude;
        output->x *= unit_factor;
        output->y *= unit_factor;
        output->z *= unit_factor;
    }
}

/**
 * @brief Apply a force to the body at an offset from its centre, against a surface normal: four Runge-Kutta steps
 * of the momentum change at the offset point, each limited against the normal, then the weighted sums added to the
 * linear and angular momentum and the velocities rederived.
 * @param force Force to apply.
 * @param offset Offset from the body's centre.
 * @param normal Surface normal.
 * @param friction_factor Friction against the surface, scaling the momentum change kept along it.
 */
void FieldRigidBody::apply_force(const FieldVec4B* force, const FieldVec4B* offset, const FieldVec4B* normal, float friction_factor)
{
    float magnitude = length3(force);
    float inverse_mass = 1.0f / mass;
    FieldVec4B weights(inverse_mass, inverse_mass, inverse_mass, inverse_mass);
    FieldVec4B half(0.5f, 0.5f, 0.5f, 0.5f);
    FieldVec4A change1;
    FieldVec4A torque1;
    FieldVec4A change2;
    FieldVec4A torque2;
    FieldVec4A change3;
    FieldVec4A torque3;
    FieldVec4A change4;
    FieldVec4A torque4;

    vu0_load_rigid_step(force, offset, &weights, &linear_momentum, &angular_momentum, &half);
    vu0_rigid_point_velocity(&angular_velocity, &change1);
    plane_friction(this, &change1, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change1, friction_factor);
    vu0_rigid_first_torque(&change1, &torque1);
    vu0_rigid_half_angular(&torque2);
    func_00433730(world_inverse_inertia, &torque2, &torque2);
    vu0_rigid_half_velocity(&torque2, &change1, &change2);
    plane_friction(this, &change2, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change2, friction_factor);
    vu0_rigid_torque(&change2, &torque2);
    vu0_rigid_half_angular(&torque3);
    func_00433730(world_inverse_inertia, &torque3, &torque3);
    vu0_rigid_half_velocity(&torque3, &change2, &change3);
    plane_friction(this, &change3, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change3, friction_factor);
    vu0_rigid_torque(&change3, &torque3);
    vu0_rigid_full_angular(&torque4);
    func_00433730(world_inverse_inertia, &torque4, &torque4);
    vu0_rigid_full_velocity(&torque4, &change3, &change4);
    plane_friction(this, &change4, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change4, friction_factor);
    vu0_rigid_torque(&change4, &torque4);
    field_copy_vector(&weights, FieldVec4B(1.0f / 6.0f, 1.0f / 6.0f, 1.0f / 6.0f, 1.0f / 6.0f));
    vu0_load_rigid_steps_weighted(&change1, &change2, &change3, &change4, &impulse, &linear_momentum, &weights);
    vu0_apply_rigid_steps(&impulse, &linear_momentum);
    vu0_load_rigid_steps(&torque1, &torque2, &torque3, &torque4, &angular_impulse, &angular_momentum);
    vu0_apply_rigid_steps(&angular_impulse, &angular_momentum);
    func_00433730(world_inverse_inertia, &angular_momentum, &angular_velocity);
    float inverse = 1.0f / mass;
    linear_velocity.x = linear_momentum.x * inverse;
    linear_velocity.y = linear_momentum.y * inverse;
    linear_velocity.z = linear_momentum.z * inverse;
}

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
 * @brief Read the state word kept in the w slot of the contact table's header vector.
 * @param table Contact table.
 * @return The state: 2 after a step averaged the contact corrections, bit 0 once a body contact was recorded.
 */
static inline s32 contact_state(const FieldContactTable* table)
{
    return reinterpret_cast<const s32*>(&table->average_correction)[3];
}

/**
 * @brief Test bits of the contact table's state word.
 * @param table Contact table.
 * @param mask Bits to test.
 * @return Whether any of the bits is set.
 */
static inline bool contact_state_test(const FieldContactTable* table, s32 mask)
{
    if (contact_state(table) & mask)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test whether a direction points against a normal.
 * @param direction Aligned direction.
 * @param normal Aligned normal.
 * @return Whether their dot product is negative.
 */
static inline bool vector_points_against(const void* direction, const FieldVec4A* normal)
{
    FieldVec4A dot;
    vu0_dot_xyz(&dot, direction, normal);

    if (dot.x < 0.0f)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test whether the body is held by its flags or its contacts.
 * @param body Body to test.
 * @param direction Direction of the push, or null to accept any contact normal.
 * @return Whether the body is held: its held flag, contact state 2, or an average correction the push points against.
 */
static inline bool body_is_held(FieldRigidBody* body, const void* direction)
{
    if (body->held)
    {
        return true;
    }

    s32 state = contact_state(body->contacts);

    if (state & 2)
    {
        return true;
    }

    if (!direction)
    {
        return contact_state_test(body->contacts, 1);
    }

    if (!(state & 1))
    {
        return false;
    }

    if (body->contacts->average_correction.x == 0.0f && body->contacts->average_correction.y == 0.0f && body->contacts->average_correction.z == 0.0f)
    {
        return false;
    }

    return vector_points_against(direction, &body->contacts->average_correction);
}

/**
 * @brief Move the body's contact vectors by a delta unless it is held, and pass the move on to the bodies it touches.
 * @param delta Movement to add.
 * @param exclude Body that started the move; it is not visited again.
 */
void FieldRigidBody::move_contacts(const FieldVec4B* delta, void* exclude)
{
    if (moving_contacts || !contacts)
    {
        return;
    }

    moving_contacts = 1;
    FieldContact* records = contacts->records;

    if (body_is_held(this, 0))
    {
        for (s32 i = 0; i < FIELD_CONTACT_COUNT; i++)
        {
            FieldContact* contact = &records[i];

            if (contact->active)
            {
                FieldRigidBody* other = reinterpret_cast<FieldRigidBody*>(contact->other_body);

                if (other && exclude != other)
                {
                    other->move_contacts(delta, exclude);
                }
            }
        }
    }
    else
    {
        for (s32 i = 0; i < FIELD_CONTACT_COUNT; i++)
        {
            FieldContact* contact = &records[i];

            if (contact->active)
            {
                add_vector3(&contact->correction, &contact->correction, delta);
                FieldRigidBody* other = reinterpret_cast<FieldRigidBody*>(contact->other_body);

                if (other && exclude != other)
                {
                    other->move_contacts(delta, exclude);
                }
            }
        }
    }

    moving_contacts = 0;
}

/**
 * @brief Scale a vector's first three components into another vector.
 * @param out Receives the scaled components.
 * @param vector Vector to scale.
 * @param scale Scale.
 */
static inline void scale_xyz(FieldVec4A* out, const FieldVec4A* vector, float scale)
{
    out->x = vector->x * scale;
    out->y = vector->y * scale;
    out->z = vector->z * scale;
}

/**
 * @brief Record a contact's offset and kind in a free contact record.
 * @param contact Free contact record.
 * @param point Contact point.
 * @param offset Offset to the other surface.
 * @param kind Contact kind.
 * @param other Body on the other side, or null.
 */
static inline void fill_contact(FieldContact* contact, const FieldVec4A* point, const FieldVec4A* offset, u8 kind,
                                FieldRigidBody* other)
{
    contact->position = *point;
    reinterpret_cast<FieldVec4A&>(contact->correction) = *offset;
    contact->kind = kind;
    contact->other_body = (u32)other;
    contact->active = 1;
}

/**
 * @brief Set bit 0 of the state word kept in the w slot of the contact table's header vector.
 * @param table Contact table.
 */
static inline void mark_contact_state(FieldContactTable* table)
{
    reinterpret_cast<s32*>(&table->average_correction)[3] |= 1;
}

/**
 * @brief Resolve a contact between a body and a target: push both apart along the normal, then record the contact
 * on whichever of them is free to move.
 * @param contact Free contact slot.
 * @param other Body the contact is against, or null for the field.
 * @param point Contact point.
 * @param normal Contact normal.
 * @param offset Offset to the other surface.
 * @return Always one.
 */
s32 FieldRigidBody::resolve_contact(FieldContact* contact, FieldRigidBody* other, const FieldVec4A* point, const FieldVec4A* normal, const FieldVec4A* offset)
{
    FieldVec4A velocity;
    FieldVec4A other_velocity;
    FieldVec4A arm;
    FieldVec4A other_arm;
    FieldVec4A dot;
    float friction;

    vu0_contact_arm_vf6(point, &unk44c[0x14], &angular_velocity, &linear_velocity, &arm, &velocity);

    if (!other)
    {
        friction = FIELD_FRICTION;
        vu0_contact_still_vf7(&other_velocity);
    }
    else
    {
        friction = other->friction;
        vu0_contact_arm_vf7(&other->unk44c[0x14], &other->angular_velocity, &other->linear_velocity, &other_arm, &other_velocity);
    }

    vu0_contact_approach(normal, &dot);
    FieldVec4A impulse(0.0f, 0.0f, 0.0f, 0.0f);
    float approach = dot.x;
    float scale;
    FieldVec4A turn;
    FieldVec4A other_turn;
    FieldVec4A push;
    FieldVec4A against;

    if (approach < 0.0f)
    {
        float length_squared = length_squared3(normal);
        scale = length_squared / mass;
        vu0_cross_xyz(&turn, &arm, normal);
        turn.w = 1.0f;
        func_00433730(world_inverse_inertia, &turn, &turn);
        vu0_cross_xyz(&turn, &turn, &arm);
        turn.w = 1.0f;
        scale += dot3(normal, &turn);

        if (other)
        {
            scale += length_squared / other->mass;
            vu0_cross_xyz(&other_turn, &other_arm, normal);
            other_turn.w = 1.0f;
            func_00433730(other->world_inverse_inertia, &other_turn, &other_turn);
            vu0_cross_xyz(&other_turn, &other_turn, &other_arm);
            other_turn.w = 1.0f;
            scale += dot3(normal, &other_turn);
        }

        if (scale != 0.0f)
        {
            scale = -1.3f * approach / scale;
            impulse.x = normal->x * scale;
            impulse.y = normal->y * scale;
            impulse.z = normal->z * scale;
            apply_force(reinterpret_cast<const FieldVec4B*>(&impulse),
                          reinterpret_cast<const FieldVec4B*>(&arm), reinterpret_cast<const FieldVec4B*>(normal),
                          this->friction * friction);
        }
    }
    else
    {
        scale = 0.0f;
    }

    if (other)
    {
        scale_xyz(&push, offset, -1.0f);
        u8 held = 0;
        held |= body_is_held(this, offset) ? 1 : 0;
        held |= body_is_held(other, &push) ? 2 : 0;

        if (scale != 0.0f && !other->held)
        {
            if (!(held & 2) || ((held & 2) && !(scale <= 75000.0f)))
            {
                impulse.x *= -1.0f;
                impulse.y *= -1.0f;
                impulse.z *= -1.0f;
                scale_xyz(&against, normal, -1.0f);
                against.w = 1.0f;
                other->apply_force(reinterpret_cast<const FieldVec4B*>(&impulse),
                              reinterpret_cast<const FieldVec4B*>(&other_arm),
                              reinterpret_cast<const FieldVec4B*>(&against), this->friction * friction);
                other->set_asleep(0);
            }
        }

        switch (held)
        {
        case 0:
        {
            float speed = length3(&velocity);
            float other_speed = length3(&other_velocity);
            push.x = offset->x * (speed / (speed + other_speed));
            push.y = offset->y * (speed / (speed + other_speed));
            push.z = offset->z * (speed / (speed + other_speed));
            move_contacts(reinterpret_cast<const FieldVec4B*>(&push), this);
            fill_contact(contact, point, &push, FIELD_CONTACT_BODY, other);
            mark_contact_state(contacts);
            contact = other->find_free_contact(point);

            if (!contact)
            {
                break;
            }

            float share = -other_speed / (speed + other_speed);
            push.x = offset->x * share;
            push.y = offset->y * share;
            push.z = offset->z * share;
            other->move_contacts(reinterpret_cast<const FieldVec4B*>(&push), this);
            fill_contact(contact, point, &push, FIELD_CONTACT_BODY, this);
            mark_contact_state(other->contacts);
            break;
        }
        case 1:
            contact = other->find_free_contact(point);

            if (!contact)
            {
                break;
            }

            other->move_contacts(reinterpret_cast<const FieldVec4B*>(&push), this);
            fill_contact(contact, point, &push, FIELD_CONTACT_BODY, 0);
            mark_contact_state(other->contacts);
            break;
        case 2:
        case 3:
            move_contacts(reinterpret_cast<const FieldVec4B*>(offset), this);
            fill_contact(contact, point, offset, FIELD_CONTACT_BODY, 0);
            mark_contact_state(contacts);
            break;
        }
    }
    else
    {
        fill_contact(contact, point, offset, FIELD_CONTACT_FIELD, 0);
    }

    arm.x = point->x + offset->x;
    arm.y = point->y + offset->y;
    arm.z = point->z + offset->z;
    arm.w = point->w;
    on_impact(&arm, &impulse);
    return 1;
}

/**
 * @brief Offset a sphere sample point by the sphere's centre.
 * @param out Receives the world point.
 * @param offset Sample offset; its w is kept.
 * @param center Sphere centre.
 */
static inline void sphere_point(FieldVec4A* out, const FieldVec4B& offset, const FieldVec4A& center)
{
    FieldVec4B sum(offset);
    sum.x += center.x;
    sum.y += center.y;
    sum.z += center.z;
    *out = reinterpret_cast<FieldVec4A&>(sum);
}

/**
 * @brief Subtract the first three components of two vectors, keeping the first vector's w.
 * @param out Receives the difference.
 * @param a Vector to subtract from.
 * @param b Vector to subtract.
 */
static inline void vector_subtract(FieldVec4A* out, const FieldVec4A* a, const FieldVec4A* b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    out->w = a->w;
}

/**
 * @brief Push each dome point of a sphere shape that sank below the ground back out along the ground's normal.
 * @param shape Shape to handle.
 */
void FieldRigidBody::push_sphere_out_of_ground(FieldBoundingShape* shape)
{
    FieldBoundingSphere* sphere = static_cast<FieldBoundingSphere*>(shape);
    const FieldVec4A* center = &sphere->world_center;

    for (s32 i = 0; i < 25; i++)
    {
        FieldContact* contact;
        FieldVec4A point;
        float height;

        sphere_point(&point, sphere->dome_points[i], *center);
        contact = find_free_contact(&point);

        if (contact &&
            reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->ground_height_within_step(&point, &height) &&
            height <= point.y)
        {
            FieldVec4A plane;
            FieldVec4A hit;
            FieldVec4A offset;
            const FieldVec4A& ground = FieldVec4A(point.x, height, point.z, 1.0f);
            ground_plane_at(this, &ground, &plane);
            intersect_line_plane(&plane, center, &FieldVec4A(-plane.x, -plane.y, -plane.z, 1.0f), &hit);
            point.x = hit.x - center->x;
            point.y = hit.y - center->y;
            point.z = hit.z - center->z;
            point.w = 1.0f;
            func_004CF640(&point.x);
            vu0_add_scaled_xyz(&point, &point, center, sphere->radius);
            vector_subtract(&hit, &hit, &point);
            offset = plane;
            offset.w = 1.0f;
            func_004CF640(&offset.x);
            float length = field_vector_length(hit);
            offset.w = 1.0f;
            offset.x *= length;
            offset.y *= length;
            offset.z *= length;

            if (resolve_contact(contact, 0, &point, &plane, &offset))
            {
                contact->kind = FIELD_CONTACT_GROUND;
            }
        }
    }
}

/**
 * @brief Push each corner of a kind-0 shape that sank below the ground back out along the ground's normal.
 * @param shape Shape to handle.
 */
void FieldRigidBody::push_box_out_of_ground(FieldBoundingShape* shape)
{
    FieldBoundingBox* box = static_cast<FieldBoundingBox*>(shape);

    for (s32 i = 0; i < BOX_CORNER_COUNT; i++)
    {
        FieldContact* contact;
        const FieldVec4A* point = &box->world_corners[i];
        contact = find_free_contact(point);
        float height;

        if (contact &&
            reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->ground_height_within_step(point, &height) &&
            height <= point->y)
        {
            FieldVec4A plane;
            FieldVec4A offset;
            FieldVec4A ground(point->x, height, point->z, 1.0f);
            ground_plane_at(this, &ground, &plane);
            offset = plane;
            offset.w = 1.0f;
            func_004CF640(&offset.x);
            float depth = point->y - height;
            offset.x *= depth;
            offset.y *= depth;
            offset.z *= depth;
            offset.w = 1.0f;

            if (resolve_contact(contact, 0, point, &plane, &offset))
            {
                contact->kind = FIELD_CONTACT_GROUND;
            }
        }
    }
}

/**
 * @brief Transform every attached shape by the body's matrix, then run its kind's handler.
 */
void FieldRigidBody::transform_shapes()
{
    if (shapes_frozen)
    {
        return;
    }

    LibListSentinel* node = &shapes.sentinel;

    for (;;)
    {
        node = node->next;

        if (&shapes.sentinel == node)
        {
            break;
        }

        FieldBoundingShape* shape = reinterpret_cast<FieldBoundingShape*>(node);
        shape->apply_transform(*reinterpret_cast<const FieldMatrix44**>(transform_matrix));

        switch (shape->unk14[0])
        {
        case 0:
            push_box_out_of_ground(shape);
            break;
        case 1:
            push_sphere_out_of_ground(shape);
            break;
        }
    }
}

/**
 * @brief Record a contact between two spheres of a body along the line through their centres.
 * @param first First sphere.
 * @param second Second sphere.
 * @return One when a contact was recorded, zero when none is free or close enough to an existing one.
 */
s32 FieldRigidBody::record_sphere_pair_contact(FieldBoundingSphere* first, FieldBoundingSphere* second, void* unused3, void* unused4)
{
    const FieldVec4A* first_centre = &first->world_center;
    const FieldVec4A* second_centre = &second->world_center;
    FieldVec4A normal;
    normal.x = first_centre->x - second_centre->x;
    normal.y = first_centre->y - second_centre->y;
    normal.z = first_centre->z - second_centre->z;
    normal.w = 1.0f;
    func_004CF640(&normal.x);
    FieldVec4A point;
    vu0_add_scaled_xyz(&point, &normal, first_centre, -first->radius);
    FieldContact* contact = find_free_contact(&point);

    if (!contact)
    {
        return 0;
    }

    FieldVec4A offset;
    vu0_add_scaled_xyz(&offset, &normal, second_centre, second->radius);
    offset.x = offset.x - point.x;
    offset.y -= point.y;
    offset.z -= point.z;
    // TODO: The self-assignment keeps the game's reload and store of w; probably an element-wise vector copy originally.
    offset.w = offset.w;

    if (record_sphere_contact(contact, &point, &normal, &offset))
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Add an offset's first three components to a vector, keeping its fourth.
 * @param vector Vector to move.
 * @param offset Offset to add.
 */
static inline void box_corner_move(FieldVec4A* vector, const LibVector4* offset)
{
    vector->x += offset->x;
    vector->y += offset->y;
    vector->z += offset->z;
    // TODO: Writing w back keeps the game's reload and store of it; probably an element-wise copy originally.
    vector->w = vector->w;
}

/** Corner pairs of a box's twelve edges. */
extern const s8 g_box_edge_corners[BOX_EDGE_COUNT][2];

/**
 * @brief Record a contact between a box and a sphere of a body.
 * @param shape Box shape.
 * @param sphere Sphere shape.
 * @param owner Shape record whose transform places the box.
 * @param unused4 Not used.
 * @return One when a contact was recorded, otherwise zero.
 */
s32 FieldRigidBody::record_box_sphere_contact(FieldBoundingShape* shape, FieldBoundingSphere* sphere, FieldShapeOwner18* owner, void* unused4)
{
    FieldBoundingBox* box = static_cast<FieldBoundingBox*>(shape);
    const FieldVec4A* centre = &sphere->world_center;
    LibTransform* transform = (LibTransform*)owner->transform;
    float radius = sphere->source_record->extent_x;
    u8 corner_inside[BOX_CORNER_COUNT];
    u8 edge_open[BOX_EDGE_COUNT];
    LibMatrix44Value inverse;
    FieldVec4A low;
    FieldVec4A high;

    vu0_start_microprogram_2d0_vf1_vf4(transform->get_transform_matrix());
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&inverse);
    const FieldVec4A* top = &box->source_record->center;
    const FieldVec4A* bottom = reinterpret_cast<const FieldVec4A*>(box->source_record);
    low.x = top->x - bottom->x;
    low.y = top->y - bottom->y;
    low.z = top->z - bottom->z;
    low.w = top->w;
    high.x = top->x + bottom->x;
    high.y = top->y + bottom->y;
    high.z = top->z + bottom->z;
    high.w = top->w;
    box_corner_move(&low, transform->get_offset_translation());
    box_corner_move(&high, transform->get_offset_translation());

    for (s32 i = 0; i < BOX_FACE_COUNT; i++)
    {
        FieldVec4A* plane = box->face_plane(i);
        FieldVec4A hit;
        intersect_line_plane(plane, centre, plane, &hit);
        FieldContact* contact = find_free_contact(&hit);

        if (!contact)
        {
            continue;
        }

        FieldVec4A velocity;
        reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(&hit),
                      reinterpret_cast<LibVector4*>(&velocity));

        if (dot3(&velocity, plane) < 0.0f)
        {
            continue;
        }

        FieldVec4A offset;
        offset.x = hit.x - centre->x;
        offset.y = hit.y - centre->y;
        offset.z = hit.z - centre->z;
        offset.w = hit.w;
        float length = field_vector_length(offset);

        if (!(length <= radius))
        {
            continue;
        }

        vu0_add_scaled_xyz(&offset, &offset, centre, radius / length);
        offset.w = 1.0f;
        FieldVec4A local;
        func_00433730(&inverse, &offset, &local);

        if (!(low.x <= local.x) || high.x < local.x)
        {
            continue;
        }

        if (!(low.y <= local.y) || high.y < local.y)
        {
            continue;
        }

        if (!(low.z <= local.z) || high.z < local.z)
        {
            continue;
        }

        FieldVec4A normal;
        scale_xyz(&normal, plane, -1.0f);
        normal.w = 1.0f;
        offset.x -= hit.x;
        offset.y -= hit.y;
        offset.z -= hit.z;
        offset.w = offset.w;

        if (record_sphere_contact(contact, &hit, &normal, &offset))
        {
            return 1;
        }
    }

    for (s32 i = 0; i < BOX_CORNER_COUNT; i++)
    {
        corner_inside[i] = 0;
        const FieldVec4A* corner = &box->world_corners[i];
        FieldVec4A direction;
        direction.x = corner->x - centre->x;
        direction.y = corner->y - centre->y;
        direction.z = corner->z - centre->z;
        direction.w = corner->w;

        if (!(field_vector_length(direction) <= radius))
        {
            continue;
        }

        FieldVec4A velocity;
        reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(corner),
                      reinterpret_cast<LibVector4*>(&velocity));

        if (!(dot3(&velocity, &direction) <= 0.0f))
        {
            continue;
        }

        FieldContact* contact = find_free_contact(corner);

        if (!contact)
        {
            continue;
        }

        direction.w = 1.0f;
        func_004CF640(&direction.x);
        vu0_add_scaled_xyz(&velocity, &direction, centre, radius);
        velocity.x -= corner->x;
        velocity.y -= corner->y;
        velocity.z -= corner->z;
        velocity.w = velocity.w;

        if (record_sphere_contact(contact, corner, &direction, &velocity))
        {
            return 1;
        }

        corner_inside[i] = 1;
    }

    for (s32 i = 0; i < BOX_EDGE_COUNT; i++)
    {
        if (corner_inside[g_box_edge_corners[i][0]] && corner_inside[g_box_edge_corners[i][1]])
        {
            // TODO: The game clears the first edge here, not edge i.
            edge_open[0] = 0;
        }
        else
        {
            edge_open[i] = 1;
        }
    }

    for (s32 i = 0; i < BOX_EDGE_COUNT; i++)
    {
        if (!edge_open[i])
        {
            continue;
        }

        const FieldVec4A* start = &box->world_corners[g_box_edge_corners[i][0]];
        const FieldVec4A* end = &box->world_corners[g_box_edge_corners[i][1]];
        FieldVec4A hits[2];
        FieldVec4A direction;
        direction.x = end->x - start->x;
        direction.y = end->y - start->y;
        direction.z = end->z - start->z;
        direction.w = 1.0f;
        func_004CF640(&direction.x);

        if (!intersect_ray_sphere(this, centre, &direction, start, radius, hits))
        {
            continue;
        }

        FieldVec4A middle(0.5f, 0.5f, 0.5f, 0.5f);
        vu0_scale_sum_xyz(&hits[0], &hits[1], &middle);
        FieldContact* contact = find_free_contact(&middle);

        if (!contact)
        {
            continue;
        }

        FieldVec4A local;
        func_00433730(&inverse, &middle, &local);

        switch (i)
        {
        case 0:
        case 2:
        case 4:
        case 6:
            if (!(low.z <= local.z) || high.z < local.z)
            {
                continue;
            }

            break;
        case 1:
        case 3:
        case 5:
        case 7:
            if (!(low.x <= local.x) || high.x < local.x)
            {
                continue;
            }

            break;
        default:
            if (!(low.y <= local.y) || high.y < local.y)
            {
                continue;
            }

            break;
        }

        FieldVec4A normal;
        normal.x = middle.x - centre->x;
        normal.y = middle.y - centre->y;
        normal.z = middle.z - centre->z;
        normal.w = 1.0f;
        func_004CF640(&normal.x);
        vu0_add_scaled_xyz(&local, &normal, centre, radius);
        local.x -= middle.x;
        local.y -= middle.y;
        local.z -= middle.z;
        local.w = local.w;

        if (record_sphere_contact(contact, &middle, &normal, &local))
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Record a contact against a target between two spheres of a body along the line through their centres.
 * @param first First sphere.
 * @param second Second sphere.
 * @param unused3 Not used.
 * @param unused4 Not used.
 * @param target Target passed on with the contact.
 * @return One when a contact was recorded, zero when none is free or close enough to an existing one.
 */
u8 FieldRigidBody::record_target_sphere_contact(FieldBoundingSphere* first, FieldBoundingSphere* second, void* unused3, void* unused4, FieldRigidBody* target)
{
    const FieldVec4A* first_centre = &first->world_center;
    const FieldVec4A* second_centre = &second->world_center;
    FieldVec4A normal;
    normal.x = first_centre->x - second_centre->x;
    normal.y = first_centre->y - second_centre->y;
    normal.z = first_centre->z - second_centre->z;
    normal.w = 1.0f;
    func_004CF640(&normal.x);
    FieldVec4A point;
    vu0_add_scaled_xyz(&point, &normal, first_centre, -first->radius);
    FieldContact* contact = find_free_contact(&point);

    if (!contact)
    {
        return 0;
    }

    FieldVec4A offset;
    vu0_add_scaled_xyz(&offset, &normal, second_centre, second->radius);
    offset.x = offset.x - point.x;
    offset.y -= point.y;
    offset.z -= point.z;
    // TODO: The self-assignment keeps the game's reload and store of w; probably an element-wise vector copy originally.
    offset.w = offset.w;

    if (resolve_contact(contact, target, &point, &normal, &offset))
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Record contacts against a target between a sphere and a box of a body, at points on the sphere.
 * @param sphere Sphere shape.
 * @param box Box shape.
 * @param unused3 Not used.
 * @param owner Shape record whose transform places the box.
 * @param target Target passed on with the contacts; its velocity is taken off the body's.
 * @return Nonzero when a contact was recorded.
 */
u8 FieldRigidBody::record_target_sphere_box_contacts(FieldBoundingSphere* sphere, FieldBoundingBox* box, void* unused3, FieldShapeOwner18* owner,
                                                     FieldRigidBody* target)
{
    u8 hit = 0;
    const FieldVec4A* centre = &sphere->world_center;
    LibTransform* transform = (LibTransform*)owner->transform;
    float radius = sphere->source_record->extent_x;
    u8 corner_inside[BOX_CORNER_COUNT];
    u8 edge_open[BOX_EDGE_COUNT];
    LibMatrix44Value inverse;
    FieldVec4A low;
    FieldVec4A high;

    vu0_start_microprogram_2d0_vf1_vf4(transform->get_transform_matrix());
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&inverse);
    const FieldVec4A* top = &box->source_record->center;
    const FieldVec4A* bottom = reinterpret_cast<const FieldVec4A*>(box->source_record);
    low.x = top->x - bottom->x;
    low.y = top->y - bottom->y;
    low.z = top->z - bottom->z;
    low.w = top->w;
    high.x = top->x + bottom->x;
    high.y = top->y + bottom->y;
    high.z = top->z + bottom->z;
    high.w = top->w;
    box_corner_move(&low, transform->get_offset_translation());
    box_corner_move(&high, transform->get_offset_translation());

    for (s32 i = 0; i < BOX_FACE_COUNT; i++)
    {
        FieldVec4A* plane = box->face_plane(i);
        FieldVec4B face;
        FieldVec4B local;
        FieldVec4B point;
        FieldVec4A velocity;
        intersect_line_plane(plane, centre, plane, &face);
        local.x = face.x - centre->x;
        local.y = face.y - centre->y;
        local.z = face.z - centre->z;
        local.w = face.w;

        if (!(field_vector_length(reinterpret_cast<const FieldVec4A&>(local)) <= radius))
        {
            continue;
        }

        point.x = face.x - centre->x;
        point.y = face.y - centre->y;
        point.z = face.z - centre->z;
        point.w = 1.0f;
        func_004CF640(&point.x);
        vu0_add_scaled_xyz(&point, &point, centre, radius);
        point.w = 1.0f;
        FieldContact* contact = find_free_contact(reinterpret_cast<const FieldVec4A*>(&point));

        if (!contact)
        {
            continue;
        }

        reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(&point),
                      reinterpret_cast<LibVector4*>(&velocity));

        if (target)
        {
            FieldVec4A target_velocity;
            reinterpret_cast<const FieldRigidBodyVelocity*>(target)->point_velocity(reinterpret_cast<const LibVector4*>(&point),
                                                                                  reinterpret_cast<LibVector4*>(&target_velocity));
            vector_subtract(&velocity, &velocity, &target_velocity);
        }

        if (!(dot3(&velocity, plane) <= 0.0f))
        {
            continue;
        }

        func_00433730(&inverse, &point, &local);

        if (!(low.x <= local.x) || high.x < local.x)
        {
            continue;
        }

        if (!(low.y <= local.y) || high.y < local.y)
        {
            continue;
        }

        if (!(low.z <= local.z) || high.z < local.z)
        {
            continue;
        }

        local = face - point;

        if (resolve_contact(contact, target, reinterpret_cast<const FieldVec4A*>(&point), plane,
                          reinterpret_cast<const FieldVec4A*>(&local)))
        {
            hit = 1;
            break;
        }
    }

    for (s32 i = 0; i < BOX_CORNER_COUNT; i++)
    {
        corner_inside[i] = 0;
        const FieldVec4A* corner = &box->world_corners[i];
        FieldVec4B direction;
        FieldVec4A offset;
        FieldVec4A point;
        FieldVec4A velocity;
        direction.x = corner->x - centre->x;
        direction.y = corner->y - centre->y;
        direction.z = corner->z - centre->z;
        direction.w = corner->w;

        if (!(field_vector_length(reinterpret_cast<const FieldVec4A&>(direction)) <= radius))
        {
            continue;
        }

        direction.w = 1.0f;
        func_004CF640(&direction.x);
        vu0_add_scaled_xyz(&point, &direction, centre, radius);
        reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(&point),
                      reinterpret_cast<LibVector4*>(&velocity));

        if (target)
        {
            reinterpret_cast<const FieldRigidBodyVelocity*>(target)->point_velocity(reinterpret_cast<const LibVector4*>(&point),
                                                                                  reinterpret_cast<LibVector4*>(&offset));
            vector_subtract(&velocity, &velocity, &offset);
        }

        // TODO: The game tests against the target's velocity here (or whatever the offset last held), not the offset.
        if (dot3(&velocity, &offset) < 0.0f)
        {
            continue;
        }

        FieldContact* contact = find_free_contact(&point);

        if (!contact)
        {
            continue;
        }

        direction *= -1.0f;
        direction.w = 1.0f;
        offset.x = corner->x - point.x;
        offset.y = corner->y - point.y;
        offset.z = corner->z - point.z;
        offset.w = corner->w;

        if (resolve_contact(contact, target, &point, reinterpret_cast<const FieldVec4A*>(&direction), &offset))
        {
            hit = 1;
        }

        corner_inside[i] = 1;
    }

    for (s32 i = 0; i < BOX_EDGE_COUNT; i++)
    {
        if (corner_inside[g_box_edge_corners[i][0]] && corner_inside[g_box_edge_corners[i][1]])
        {
            // TODO: The game clears the first edge here, not edge i.
            edge_open[0] = 0;
        }
        else
        {
            edge_open[i] = 1;
        }
    }

    for (s32 i = 0; i < BOX_EDGE_COUNT; i++)
    {
        if (!edge_open[i])
        {
            continue;
        }

        const FieldVec4A* start = &box->world_corners[g_box_edge_corners[i][0]];
        const FieldVec4A* end = &box->world_corners[g_box_edge_corners[i][1]];
        FieldVec4A hits[2];
        FieldVec4A direction;
        direction.x = end->x - start->x;
        direction.y = end->y - start->y;
        direction.z = end->z - start->z;
        direction.w = 1.0f;
        func_004CF640(&direction.x);

        if (!intersect_ray_sphere(this, centre, &direction, start, radius, hits))
        {
            continue;
        }

        FieldVec4B middle;
        FieldVec4B point(0.5f, 0.5f, 0.5f, 0.5f);
        FieldVec4B local;
        FieldVec4A normal;
        vu0_scale_sum_from_xyz(&hits[0], &hits[1], &point, centre, &middle);
        point.w = 1.0f;
        func_004CF640(&point.x);
        vu0_add_scaled_xyz(&point, &point, centre, radius);
        FieldContact* contact = find_free_contact(reinterpret_cast<const FieldVec4A*>(&point));

        if (!contact)
        {
            continue;
        }

        func_00433730(&inverse, &point, &local);

        switch (i)
        {
        case 0:
        case 2:
        case 4:
        case 6:
            if (!(low.z <= local.z) || high.z < local.z)
            {
                continue;
            }

            break;
        case 1:
        case 3:
        case 5:
        case 7:
            if (!(low.x <= local.x) || high.x < local.x)
            {
                continue;
            }

            break;
        default:
            if (!(low.y <= local.y) || high.y < local.y)
            {
                continue;
            }

            break;
        }

        normal.x = centre->x - point.x;
        normal.y = centre->y - point.y;
        normal.z = centre->z - point.z;
        normal.w = 1.0f;
        func_004CF640(&normal.x);
        local = middle - point;

        if (resolve_contact(contact, target, reinterpret_cast<const FieldVec4A*>(&point), &normal,
                          reinterpret_cast<const FieldVec4A*>(&local)))
        {
            hit = 1;
        }
    }

    return hit;
}

/**
 * @brief Record contacts against a target between a box and a sphere of a body.
 * @param box Box shape.
 * @param sphere Sphere shape.
 * @param owner Shape record whose transform places the box.
 * @param unused4 Not used.
 * @param target Target passed on with the contacts; its velocity is taken off the body's.
 * @return Nonzero when a contact was recorded.
 */
u8 FieldRigidBody::record_target_box_sphere_contacts(FieldBoundingBox* box, FieldBoundingSphere* sphere, FieldShapeOwner18* owner, void* unused4,
                                                     FieldRigidBody* target)
{
    u8 hit = 0;
    const FieldVec4A* centre = &sphere->world_center;
    LibTransform* transform = (LibTransform*)owner->transform;
    float radius = sphere->source_record->extent_x;
    u8 corner_inside[BOX_CORNER_COUNT];
    u8 edge_open[BOX_EDGE_COUNT];
    LibMatrix44Value inverse;
    FieldVec4A low;
    FieldVec4A high;

    vu0_start_microprogram_2d0_vf1_vf4(transform->get_transform_matrix());
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&inverse);
    const FieldVec4A* top = &box->source_record->center;
    const FieldVec4A* bottom = reinterpret_cast<const FieldVec4A*>(box->source_record);
    low.x = top->x - bottom->x;
    low.y = top->y - bottom->y;
    low.z = top->z - bottom->z;
    low.w = top->w;
    high.x = top->x + bottom->x;
    high.y = top->y + bottom->y;
    high.z = top->z + bottom->z;
    high.w = top->w;
    box_corner_move(&low, transform->get_offset_translation());
    box_corner_move(&high, transform->get_offset_translation());

    for (s32 i = 0; i < BOX_FACE_COUNT; i++)
    {
        FieldVec4A* plane = box->face_plane(i);
        FieldVec4A point;
        intersect_line_plane(plane, centre, plane, &point);
        FieldContact* contact = find_free_contact(&point);

        if (!contact)
        {
            continue;
        }

        FieldVec4B offset;
        FieldVec4B velocity;
        reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(&point),
                      reinterpret_cast<LibVector4*>(&velocity));

        if (target)
        {
            reinterpret_cast<const FieldRigidBodyVelocity*>(target)->point_velocity(reinterpret_cast<const LibVector4*>(&point),
                                                                                  reinterpret_cast<LibVector4*>(&offset));
            velocity -= offset;
        }

        if (dot3(&velocity, plane) < 0.0f)
        {
            continue;
        }

        offset.x = point.x - centre->x;
        offset.y = point.y - centre->y;
        offset.z = point.z - centre->z;
        offset.w = point.w;

        if (!(field_vector_length(reinterpret_cast<const FieldVec4A&>(offset)) <= radius))
        {
            continue;
        }

        offset.w = 1.0f;
        func_004CF640(&offset.x);
        vu0_add_scaled_xyz(&offset, &offset, centre, radius);
        offset.w = 1.0f;
        FieldVec4A local;
        func_00433730(&inverse, &offset, &local);

        if (!(low.x <= local.x) || high.x < local.x)
        {
            continue;
        }

        if (!(low.y <= local.y) || high.y < local.y)
        {
            continue;
        }

        if (!(low.z <= local.z) || high.z < local.z)
        {
            continue;
        }

        FieldVec4A normal;
        scale_xyz(&normal, plane, -1.0f);
        normal.w = 1.0f;
        offset.x -= point.x;
        offset.y -= point.y;
        offset.z -= point.z;
        offset.w = offset.w;

        if (resolve_contact(contact, target, &point, &normal, reinterpret_cast<const FieldVec4A*>(&offset)))
        {
            return 1;
        }
    }

    for (s32 i = 0; i < BOX_CORNER_COUNT; i++)
    {
        corner_inside[i] = 0;
        const FieldVec4A* corner = &box->world_corners[i];
        FieldVec4A direction;
        direction.x = corner->x - centre->x;
        direction.y = corner->y - centre->y;
        direction.z = corner->z - centre->z;
        direction.w = corner->w;

        if (!(field_vector_length(direction) <= radius))
        {
            continue;
        }

        FieldVec4A velocity;
        reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(corner),
                      reinterpret_cast<LibVector4*>(&velocity));

        if (target)
        {
            FieldVec4A target_velocity;
            reinterpret_cast<const FieldRigidBodyVelocity*>(target)->point_velocity(reinterpret_cast<const LibVector4*>(corner),
                                                                                  reinterpret_cast<LibVector4*>(&target_velocity));
            vector_subtract(&velocity, &velocity, &target_velocity);
        }

        if (!(dot3(&velocity, &direction) <= 0.0f))
        {
            continue;
        }

        FieldContact* contact = find_free_contact(corner);

        if (!contact)
        {
            continue;
        }

        direction.w = 1.0f;
        func_004CF640(&direction.x);
        velocity.x = centre->x - corner->x;
        velocity.y = centre->y - corner->y;
        velocity.z = centre->z - corner->z;
        velocity.w = centre->w;
        vu0_add_scaled_xyz(&velocity, &direction, &velocity, radius);

        if (resolve_contact(contact, target, corner, &direction, &velocity))
        {
            hit = 1;
        }

        corner_inside[i] = 1;
    }

    for (s32 i = 0; i < BOX_EDGE_COUNT; i++)
    {
        if (corner_inside[g_box_edge_corners[i][0]] && corner_inside[g_box_edge_corners[i][1]])
        {
            // TODO: The game clears the first edge here, not edge i.
            edge_open[0] = 0;
        }
        else
        {
            edge_open[i] = 1;
        }
    }

    for (s32 i = 0; i < BOX_EDGE_COUNT; i++)
    {
        if (!edge_open[i])
        {
            continue;
        }

        const FieldVec4A* start = &box->world_corners[g_box_edge_corners[i][0]];
        const FieldVec4A* end = &box->world_corners[g_box_edge_corners[i][1]];
        FieldVec4A hits[2];
        FieldVec4A direction;
        direction.x = end->x - start->x;
        direction.y = end->y - start->y;
        direction.z = end->z - start->z;
        direction.w = 1.0f;
        func_004CF640(&direction.x);

        if (!intersect_ray_sphere(this, centre, &direction, start, radius, hits))
        {
            continue;
        }

        FieldVec4A middle(0.5f, 0.5f, 0.5f, 0.5f);
        vu0_scale_sum_xyz(&hits[0], &hits[1], &middle);
        FieldContact* contact = find_free_contact(&middle);

        if (!contact)
        {
            continue;
        }

        FieldVec4A local;
        func_00433730(&inverse, &middle, &local);

        switch (i)
        {
        case 0:
        case 2:
        case 4:
        case 6:
            if (!(low.z <= local.z) || high.z < local.z)
            {
                continue;
            }

            break;
        case 1:
        case 3:
        case 5:
        case 7:
            if (!(low.x <= local.x) || high.x < local.x)
            {
                continue;
            }

            break;
        default:
            if (!(low.y <= local.y) || high.y < local.y)
            {
                continue;
            }

            break;
        }

        FieldVec4A normal;
        normal.x = middle.x - centre->x;
        normal.y = middle.y - centre->y;
        normal.z = middle.z - centre->z;
        normal.w = 1.0f;
        func_004CF640(&normal.x);
        local.x = centre->x - middle.x;
        local.y = centre->y - middle.y;
        local.z = centre->z - middle.z;
        local.w = centre->w;
        vu0_add_scaled_xyz(&local, &normal, &local, radius);

        if (resolve_contact(contact, target, &middle, &normal, &local))
        {
            hit = 1;
        }
    }

    return hit;
}

/** One box's side of a box-against-box test. */
struct FieldBoxTest
{
    LibMatrix44Value matrix;
    FieldVec4A low;
    FieldVec4A high;
    s8 face_counts[BOX_FACE_COUNT];
    s8 face_touches[BOX_FACE_COUNT][BOX_FACE_COUNT];
    u8 corners_done[BOX_CORNER_COUNT];
    u8 faces_done[BOX_FACE_COUNT];
    u8 edges[BOX_EDGE_COUNT];

    FieldBoxTest()
    {
        memset_guess(corners_done, 0, sizeof(corners_done));
        memset_guess(faces_done, 0, sizeof(faces_done));
        memset_guess(face_counts, 0, sizeof(face_counts));
        memset_guess(face_touches, 0xFF, sizeof(face_touches));
    }
};

/** An edge-against-edge contact kept for after the edge pass. */
struct FieldEdgeHit
{
    float depth;
    s32 first_edge;
    s32 second_edge;
    FieldVec4B line[2];
    FieldVec4A normal;
    FieldContact* contact;
};

/** Corners of each box face, as indices into the corner array. */
extern const s8 g_box_face_corners[BOX_FACE_COUNT][4];

/** "PBLOCKN62". */
extern const char g_pblock_n62_name[];

/** "PBLOCKN64". */
extern const char g_pblock_n64_name[];

/**
 * @brief Test two triangles for overlap by separating axes.
 * @param object Passed to the projections.
 * @param first The first triangle's three vertices.
 * @param second The second triangle's three vertices.
 * @return One when no axis separates the triangles, otherwise zero.
 */
s32 triangles_overlap(void* object, const FieldVec4A* const* first, const FieldVec4A* const* second);

/**
 * @brief Copy a vector through a pointer to it.
 * @param out Destination.
 * @param value Vector to copy.
 */
static inline void copy_vector(FieldVec4A* out, const FieldVec4A* value)
{
    *out = *value;
}

/**
 * @brief Record that a face of one box touches a face of the other.
 * @param first First box's test.
 * @param first_face Face of the first box.
 * @param second Second box's test.
 * @param second_face Face of the second box.
 */
static inline void record_face_touch(FieldBoxTest* first, s32 first_face, FieldBoxTest* second, s32 second_face)
{
    first->face_touches[first_face][first->face_counts[first_face]] = second_face;
    first->face_counts[first_face]++;
    second->face_touches[second_face][second->face_counts[second_face]] = first_face;
    second->face_counts[second_face]++;
}

/**
 * @brief Collide two boxes of a body: faces, then corners of each box in the other, then edges.
 * @param first First box.
 * @param second Second box.
 * @param first_owner Shape record that owns the first box.
 * @param second_owner Shape record that owns the second box.
 * @param target Body the second box belongs to, or null for the field.
 * @return Nonzero when a contact was recorded.
 */
u8 FieldRigidBody::collide_boxes(FieldBoundingBox* first, FieldBoundingBox* second, FieldShapeOwner18* first_owner, FieldShapeOwner18* second_owner,
                                 FieldRigidBody* target)
{
    u8 hit = 0;
    FieldBoxTest tests[4];
    char names[2][0x11];
    // TODO: The game copies the first two tests onto themselves and never uses the other two; maybe left over from
    // copies it once made. Copying through a separate source pointer is the only order that matches.
    const FieldBoxTest* source = &tests[0];
    FieldBoxTest* second_test = &tests[1];
    FieldBoxTest* first_test = &tests[0];

    memcpy_guess(first_test, source, sizeof(FieldBoxTest));
    memcpy_guess(second_test, &tests[1], sizeof(FieldBoxTest));

    if (target)
    {
        lib_copy_handle_entry_name(
            static_cast<const LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene),
            this->transform, names[0]);
        void* handle = target->transform;
        lib_copy_handle_entry_name(
            static_cast<const LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene),
            handle, names[1]);

        if (!strcmp(names[0], g_pblock_n62_name) && !strcmp(names[1], g_pblock_n64_name))
        {
            memcpy_guess(second_test, &tests[1], sizeof(FieldBoxTest));
        }
    }

    const FieldVec4A* second_centre = &second->world_center;
    reinterpret_cast<FieldBoxFrame*>(first_test)->fill_from_shape(reinterpret_cast<FieldBoxFrameShape*>(first_owner),
                  reinterpret_cast<FieldBoxFrameBounds*>(first), second_centre);
    const FieldVec4A* first_centre = &first->world_center;
    reinterpret_cast<FieldBoxFrame*>(second_test)->fill_from_shape(reinterpret_cast<FieldBoxFrameShape*>(second_owner),
                  reinterpret_cast<FieldBoxFrameBounds*>(second), first_centre);

    for (s32 i = 0; i < BOX_FACE_COUNT; i++)
    {
        if (first_test->faces_done[i])
        {
            continue;
        }

        const FieldVec4A* first_upper[3];
        const FieldVec4A* first_lower[3];
        first_upper[0] = &first->world_corners[g_box_face_corners[i][0]];
        first_upper[1] = &first->world_corners[g_box_face_corners[i][1]];
        first_upper[2] = &first->world_corners[g_box_face_corners[i][2]];
        first_lower[0] = &first->world_corners[g_box_face_corners[i][1]];
        first_lower[1] = &first->world_corners[g_box_face_corners[i][3]];
        first_lower[2] = &first->world_corners[g_box_face_corners[i][2]];

        for (s32 j = 0; j < BOX_FACE_COUNT; j++)
        {
            if (second_test->faces_done[j])
            {
                continue;
            }

            const FieldVec4A* triangle[3];
            triangle[0] = &second->world_corners[g_box_face_corners[j][0]];
            triangle[1] = &second->world_corners[g_box_face_corners[j][1]];
            triangle[2] = &second->world_corners[g_box_face_corners[j][2]];

            if (triangles_overlap(this, first_upper, triangle))
            {
                record_face_touch(first_test, i, second_test, j);
            }
            else if (triangles_overlap(this, first_lower, triangle))
            {
                record_face_touch(first_test, i, second_test, j);
            }
            else
            {
                triangle[0] = &second->world_corners[g_box_face_corners[j][1]];
                triangle[1] = &second->world_corners[g_box_face_corners[j][3]];
                triangle[2] = &second->world_corners[g_box_face_corners[j][2]];

                if (triangles_overlap(this, first_upper, triangle))
                {
                    record_face_touch(first_test, i, second_test, j);
                }
                else if (triangles_overlap(this, first_lower, triangle))
                {
                    record_face_touch(first_test, i, second_test, j);
                }
            }
        }
    }

    for (s32 i = 0; i < BOX_FACE_COUNT; i++)
    {
        if (!first_test->face_counts[i])
        {
            first_test->faces_done[i] = 1;
        }
    }

    for (s32 i = 0; i < BOX_FACE_COUNT; i++)
    {
        if (!second_test->face_counts[i])
        {
            second_test->faces_done[i] = 1;
        }
    }

    reinterpret_cast<FieldBoxFlags8A*>(first_test)->set_corner_flags();
    reinterpret_cast<FieldBoxFlags8A*>(second_test)->set_corner_flags();

    const FieldVec4A* second_low = &second_test->low;
    const FieldVec4A* second_high = &second_test->high;

    for (s32 i = 0; i < BOX_CORNER_COUNT; i++)
    {
        if (first_test->corners_done[i])
        {
            continue;
        }

        FieldVec4A* corner = &first->world_corners[i];
        FieldVec4A local;
        func_00433730(&second_test->matrix, corner, &local);

        float low_x = second_low->x;
        float high_x = second_high->x;
        float low_y = second_low->y;
        float high_y = second_high->y;
        float low_z = second_low->z;
        float high_z = second_high->z;
        float x = local.x;
        float y = local.y;
        float z = local.z;

        if (!(low_x <= x && high_x >= x && low_y <= y && high_y >= y && low_z <= z && high_z >= z))
        {
            continue;
        }

        FieldVec4A velocity;
        reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(corner),
                      reinterpret_cast<LibVector4*>(&velocity));

        if (target)
        {
            reinterpret_cast<const FieldRigidBodyVelocity*>(target)->point_velocity(reinterpret_cast<const LibVector4*>(corner),
                                                                                  reinterpret_cast<LibVector4*>(&local));
            vector_subtract(&velocity, &velocity, &local);
        }

        float best = FLOAT_MAX;
        FieldVec4A* best_plane;
        FieldVec4A best_offset;

        for (s32 j = 0; j < BOX_FACE_COUNT; j++)
        {
            if (!second_test->faces_done[j] && reinterpret_cast<FieldRows66*>(second_test)->row_has_triple(i, j))
            {
                FieldVec4A* plane = second->face_plane(j);
                float distance = dot3(plane, &velocity);

                if (distance <= 0.0f)
                {
                    FieldVec4A offset;
                    intersect_line_plane(plane, corner, plane, &offset);
                    vector_subtract(&offset, &offset, corner);

                    if (distance < best && length3(&offset) < 25.0f)
                    {
                        best = distance;
                        best_plane = plane;
                        best_offset = offset;
                    }
                }
            }
        }

        if (best != FLOAT_MAX)
        {
            FieldContact* contact = find_free_contact(corner);

            if (contact)
            {
                FieldVec4A normal = *best_plane;
                normal.w = 1.0f;

                if (dot3(&normal, &best_offset) <= 0.0f)
                {
                    copy_vector(&best_offset, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
                }

                if (resolve_contact(contact, target, corner, &normal, &best_offset))
                {
                    first_test->corners_done[i] = 1;
                    hit = 1;
                }
            }
        }
    }

    const FieldVec4A* first_low = &first_test->low;
    const FieldVec4A* first_high = &first_test->high;

    for (s32 i = 0; i < BOX_CORNER_COUNT; i++)
    {
        if (second_test->corners_done[i])
        {
            continue;
        }

        FieldVec4A* corner = &second->world_corners[i];
        FieldVec4A local;
        func_00433730(&first_test->matrix, corner, &local);

        if (!(first_low->x <= local.x && first_high->x >= local.x && first_low->y <= local.y &&
              first_high->y >= local.y && first_low->z <= local.z && first_high->z >= local.z))
        {
            continue;
        }

        FieldVec4A velocity;
        reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(corner),
                      reinterpret_cast<LibVector4*>(&velocity));

        if (target)
        {
            reinterpret_cast<const FieldRigidBodyVelocity*>(target)->point_velocity(reinterpret_cast<const LibVector4*>(corner),
                                                                                  reinterpret_cast<LibVector4*>(&local));
            vector_subtract(&velocity, &velocity, &local);
        }

        float best = -FLOAT_MAX;
        FieldVec4A* best_plane;
        FieldVec4A best_offset;

        for (s32 j = 0; j < BOX_FACE_COUNT; j++)
        {
            if (!first_test->faces_done[j] && reinterpret_cast<FieldRows66*>(first_test)->row_has_triple(i, j))
            {
                FieldVec4A* plane = first->face_plane(j);
                float distance = dot3(plane, &velocity);

                if (distance >= 0.0f)
                {
                    FieldVec4A offset;
                    intersect_line_plane(plane, corner, plane, &offset);
                    vector_subtract(&offset, corner, &offset);

                    if (distance > best && length3(&offset) < 25.0f)
                    {
                        best = distance;
                        best_plane = plane;
                        best_offset = offset;
                    }
                }
            }
        }

        if (best != -FLOAT_MAX)
        {
            FieldContact* contact = find_free_contact(corner);

            if (contact)
            {
                FieldVec4A normal = *best_plane;
                normal.x = -best_plane->x;
                normal.y = -best_plane->y;
                normal.z = -best_plane->z;
                normal.w = 1.0f;

                if (dot3(&normal, &best_offset) < 0.0f)
                {
                    copy_vector(&best_offset, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
                }

                if (resolve_contact(contact, target, corner, &normal, &best_offset))
                {
                    second_test->corners_done[i] = 1;
                    hit = 1;
                }
            }
        }
    }

    for (s32 i = 0; i < BOX_EDGE_COUNT; i++)
    {
        if (first_test->corners_done[g_box_edge_corners[i][0]] && first_test->corners_done[g_box_edge_corners[i][1]])
        {
            first_test->edges[i] = 0;
        }
        else
        {
            first_test->edges[i] = 1;
        }

        if (first_test->face_counts[g_box_edge_faces[i][0]] < 2 && first_test->face_counts[g_box_edge_faces[i][1]] < 2)
        {
            first_test->edges[i] = 0;
        }
    }

    for (s32 i = 0; i < BOX_EDGE_COUNT; i++)
    {
        if (second_test->corners_done[g_box_edge_corners[i][0]] && second_test->corners_done[g_box_edge_corners[i][1]])
        {
            second_test->edges[i] = 0;
        }
        else
        {
            second_test->edges[i] = 1;
        }

        if (second_test->face_counts[g_box_edge_faces[i][0]] < 2 && second_test->face_counts[g_box_edge_faces[i][1]] < 2)
        {
            second_test->edges[i] = 0;
        }
    }

    FieldEdgeHit edge_hits[4];

    for (s32 i = 0; i < 4; i++)
    {
        edge_hits[i].depth = FLOAT_MAX;
    }

    for (s32 i = 0; i < BOX_EDGE_COUNT; i++)
    {
        if (!first_test->edges[i])
        {
            continue;
        }

        const FieldVec4A* points[4];
        points[0] = &first->world_corners[g_box_edge_corners[i][0]];
        points[1] = &first->world_corners[g_box_edge_corners[i][1]];
        FieldVec4A first_normal(0.5f);
        FieldVec4A* first_planes[2];
        first_planes[0] = first->face_plane(g_box_edge_faces[i][0]);
        first_planes[1] = first->face_plane(g_box_edge_faces[i][1]);
        FieldVec4A* plane = first_planes[0];
        vu0_scale_sum_xyz(plane, first_planes[1], &first_normal);

        for (s32 j = 0; j < BOX_EDGE_COUNT; j++)
        {
            if (!second_test->edges[j] || !reinterpret_cast<FieldRows66*>(first_test)->rows_have_pair(i, j) ||
                !reinterpret_cast<FieldRows66*>(second_test)->rows_have_pair(j, i))
            {
                continue;
            }

            FieldVec4A from_start;
            FieldVec4A from_end;
            FieldVec4A direction;
            FieldVec4A crossings[2];
            points[2] = &second->world_corners[g_box_edge_corners[j][0]];
            points[3] = &second->world_corners[g_box_edge_corners[j][1]];
            FieldVec4A second_normal(0.5f);
            FieldVec4A* second_planes[2];
            second_planes[0] = second->face_plane(g_box_edge_faces[j][0]);
            second_planes[1] = second->face_plane(g_box_edge_faces[j][1]);
            FieldVec4A* second_plane = second_planes[0];
            vu0_scale_sum_xyz(second_plane, second_planes[1], &second_normal);

            if (dot3(&first_normal, &second_normal) > 0.0f)
            {
                continue;
            }

            vector_subtract(&direction, points[1], points[0]);
            intersect_line_plane(second_planes[0], points[0], &direction, &crossings[0]);
            intersect_line_plane(second_planes[1], points[0], &direction, &crossings[1]);
            s8 between = 0;
            vector_subtract(&from_start, &crossings[0], points[0]);
            vector_subtract(&from_end, &crossings[0], points[1]);

            if (dot3(&direction, &from_start) >= 0.0f && dot3(&direction, &from_end) < 0.0f)
            {
                between = 1;
            }

            vector_subtract(&from_start, &crossings[1], points[0]);
            vector_subtract(&from_end, &crossings[1], points[1]);

            if (dot3(&direction, &from_start) >= 0.0f && dot3(&direction, &from_end) < 0.0f)
            {
                between |= 2;
            }

            if (between == 0)
            {
                continue;
            }

            u8 inside = 0;

            for (s32 k = 0; k < 2; k++)
            {
                func_00433730(&second_test->matrix, &crossings[k], &direction);

                switch (g_box_edge_faces[j][k])
                {
                case 0:
                case 5:
                    if (second_low->x <= direction.x && second_high->x > direction.x &&
                        second_low->z <= direction.z && second_high->z > direction.z)
                    {
                        inside = 1;
                    }

                    break;
                case 1:
                case 2:
                    if (second_low->y <= direction.y && second_high->y > direction.y &&
                        second_low->z <= direction.z && second_high->z > direction.z)
                    {
                        inside = 1;
                    }

                    break;
                case 3:
                case 4:
                    if (second_low->x <= direction.x && second_high->x > direction.x &&
                        second_low->y <= direction.y && second_high->y > direction.y)
                    {
                        inside = 1;
                    }

                    break;
                }
            }

            if (!inside)
            {
                continue;
            }

            closest_segment_points(this, points, crossings);
            FieldVec4A velocity;
            reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(&crossings[0]),
                                                                                reinterpret_cast<LibVector4*>(&velocity));
            FieldVec4A offset;
            vector_subtract(&offset, &crossings[1], &crossings[0]);

            if (dot3(&velocity, &offset) > 0.0f)
            {
                continue;
            }

            func_00433730(&second_test->matrix, &crossings[0], &from_start);
            func_00433730(&first_test->matrix, &crossings[1], &from_end);

            if (!(second_low->x <= from_start.x && second_high->x >= from_start.x &&
                  second_low->y <= from_start.y && second_high->y >= from_start.y &&
                  second_low->z <= from_start.z && second_high->z >= from_start.z) &&
                !(first_low->x <= from_end.x && first_high->x >= from_end.x && first_low->y <= from_end.y &&
                  first_high->y >= from_end.y && first_low->z <= from_end.z && first_high->z >= from_end.z))
            {
                continue;
            }

            FieldContact* contact = find_free_contact(&crossings[0]);

            if (!contact)
            {
                continue;
            }

            float depth = length3(&offset);

            if (depth >= 25.0f)
            {
                continue;
            }

            s32 slot = -1;

            for (s32 k = 0; k < 4; k++)
            {
                if (edge_hits[k].depth == FLOAT_MAX)
                {
                    slot = k;
                    break;
                }
            }

            if (slot == -1)
            {
                float worst = -FLOAT_MAX;

                for (s32 k = 0; k < 4; k++)
                {
                    if (edge_hits[k].depth > depth && edge_hits[k].depth > worst)
                    {
                        worst = edge_hits[k].depth;
                        slot = k;
                    }
                }
            }

            if (slot != -1)
            {
                edge_hits[slot].depth = depth;
                edge_hits[slot].first_edge = i;
                edge_hits[slot].second_edge = j;
                reinterpret_cast<FieldVec4A&>(edge_hits[slot].line[0]) = crossings[0];
                reinterpret_cast<FieldVec4A&>(edge_hits[slot].line[1]) = offset;
                second_normal.w = 1.0f;
                func_004CF640(&second_normal.x);
                edge_hits[slot].normal = second_normal;
                edge_hits[slot].contact = contact;
            }
        }
    }

    for (s32 i = 0; i < 4; i++)
    {
        if (edge_hits[i].depth == FLOAT_MAX)
        {
            continue;
        }

        if (dot3(&edge_hits[i].normal, &edge_hits[i].line[1]) < 0.0f)
        {
            copy_vector(reinterpret_cast<FieldVec4A*>(&edge_hits[i].line[1]), &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
        }

        FieldContact* contact = find_free_contact(reinterpret_cast<FieldVec4A*>(&edge_hits[i].line[0]));

        if (contact && resolve_contact(contact, target, reinterpret_cast<FieldVec4A*>(&edge_hits[i].line[0]),
                                     &edge_hits[i].normal, reinterpret_cast<FieldVec4A*>(&edge_hits[i].line[1])))
        {
            hit = 1;
        }
    }

    return hit;
}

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
s32 triangles_overlap(void* object, const FieldVec4A* const* first, const FieldVec4A* const* second)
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

/**
 * @brief Find the body's shape built from a collision record.
 * @param body Body owning the shapes.
 * @param record Record to look for.
 * @return The shape, or null when none was built from the record.
 */
static inline FieldBoundingShape* find_record_shape(FieldRigidBody* body, const FieldShapeRecord20* record)
{
    LibListSentinel* node = &body->shapes.sentinel;

    for (;;)
    {
        node = node->next;

        if (list_at_end(&body->shapes.sentinel, node))
        {
            break;
        }

        // TODO: Reading the record before casting the node is the only order that keeps the sentinel copy in v0.
        const FieldShapeRecord20* shape_record =
            reinterpret_cast<const FieldShapeRecord20*>(reinterpret_cast<FieldBoundingShape*>(node)->source_record);
        FieldBoundingShape* shape = reinterpret_cast<FieldBoundingShape*>(node);

        if (record == shape_record)
        {
            return shape;
        }
    }

    return 0;
}

/**
 * @brief Collide a body's shapes with a shape tree, building a sphere for each touching record of the tree.
 *
 * The bounding spheres are checked first, with the tree shape's transform in vf1-vf4 and the body shape's in vf5-vf8.
 * The caller's vf1-vf9 always come back.
 * @param first Shape tree to test against.
 * @param second The body's own shape record.
 * @return One when a contact was recorded, otherwise zero.
 */
s32 FieldRigidBody::collide_with_shape_tree(FieldShapeOwner18* first, FieldShapeOwner18* second)
{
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

    if (!transpose_is_current(first_transform))
    {
        transpose_transform(first_transform);
    }

    if (!transpose_is_current(second_transform))
    {
        transpose_transform(second_transform);
    }

    refresh_shape_scale(first_transform);
    refresh_shape_scale(second_transform);

    const LibMatrix44Value* first_matrix = &first_transform->transposed_transform;
    const LibMatrix44Value* second_matrix = &second_transform->transposed_transform;
    const FieldVec4A* first_bound = &first->bounding_sphere;
    const FieldVec4A* second_bound = &second->bounding_sphere;
    LibVector4* scale = &scales;
    float first_scale = first_transform->unk204;
    scales.x = 1.1f * first_scale;
    scales.y = second_transform->unk204;
    vu0_sphere_sphere_gap_with(first_bound, scale, first_matrix, second_bound, second_matrix);
    vu0_store_vf12(&gap);

    if (!(gap.x <= 0.0f))
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    s16 first_index = first->record_index;
    s16 second_index = second->record_index;
    u8 hit = 0;

    if (first_index >= 0 && second_index >= 0)
    {
        D_001B6574 = first_transform;
        D_001B6578 = second_transform;
        const FieldMatrix44* matrix =
            reinterpret_cast<const FieldMatrix44*>(((LibTransform*)first->transform)->get_transform_matrix());
        FieldShapeRecord20* first_record = &D_001B656C[first_index];

        for (;;)
        {
            FieldShapeRecord20* second_record = &D_001B6570[second_index];

            for (;;)
            {
                if (func_0045EA10(first_record, second_record))
                {
                    LibVector4 registers[12];

                    vu0_save_vf1_vf9(registers);
                    FieldBoundingShape* shape = find_record_shape(this, second_record);
                    shape->apply_transform(*reinterpret_cast<const FieldMatrix44**>(transform_matrix));
                    FieldBoundingSphere* sphere = new (0) FieldBoundingSphere;
                    sphere->build_from_record(reinterpret_cast<FieldShapeExtentRecord*>(first_record), 0, 1.1f);
                    sphere->apply_transform(matrix);

                    if (shape && sphere)
                    {
                        FieldShapeRecord20* first_records = D_001B656C;
                        FieldShapeRecord20* second_records = D_001B6570;

                        switch (second_record->info.shape_type)
                        {
                        case LIB_SHAPE_KIND_BOX:
                            hit = record_box_sphere_contact(shape, sphere, second, first);
                            break;
                        case LIB_SHAPE_KIND_SPHERE:
                            hit = record_sphere_pair_contact(static_cast<FieldBoundingSphere*>(shape), sphere, second, first);
                            break;
                        }

                        D_001B656C = first_records;
                        D_001B6570 = second_records;
                    }

                    delete sphere;
                    sphere = 0;
                    vu0_restore_vf1_vf9(registers);
                }

                if (hit)
                {
                    vu0_restore_vf1_vf9(saved);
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

    FieldShapeOwner18* child = second->children;

    if (child != 0)
    {
        for (;;)
        {
            if (collide_with_shape_tree(first, child))
            {
                vu0_restore_vf1_vf9(saved);
                return 1;
            }

            if (child->is_last())
            {
                break;
            }

            child++;
        }
    }

    vu0_restore_vf1_vf9(saved);
    return 0;
}

/** "PBLOCK", the name prefix of the field shapes that bodies pass through. */
extern const char g_body_pass_shape_prefix[];

/**
 * @brief Collide a body's shapes with a shape tree, of the field or of another body.
 *
 * The bounding spheres are checked first, with the tree shape's transform in vf1-vf4 and the body shape's in vf5-vf8.
 * The caller's vf1-vf9 always come back.
 * @param body Body to collide.
 * @param first Shape tree to test against.
 * @param second The body's own shape record.
 * @param other Body that owns the tree, or null for the field's own shapes.
 * @return Always zero.
 */
u8 collide_body_with_shape_tree(FieldRigidBody* body, FieldShapeOwner18* first, FieldShapeOwner18* second,
                             FieldRigidBody* other)
{
    if (!(D_001B6288 & first->unk08[1]) || !(D_001B628C & second->unk08[1]))
    {
        return 0;
    }

    if (!other)
    {
        FieldShapeEntry14* names =
            reinterpret_cast<FieldMapShapeChannel*>(
                static_cast<FieldActor*>(g_field_context_ref->context->loader->current_object)->shape_channel)
                ->data->prefix.entries;

        if (!lib_compare_bounded_strings(reinterpret_cast<const char*>(&names[first->entry_index].state),
                                         g_body_pass_shape_prefix, 6))
        {
            return 0;
        }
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

    if (!transpose_is_current(first_transform))
    {
        transpose_transform(first_transform);
    }

    if (!transpose_is_current(second_transform))
    {
        transpose_transform(second_transform);
    }

    refresh_shape_scale(first_transform);
    refresh_shape_scale(second_transform);

    scales.x = first_transform->unk204;
    scales.y = second_transform->unk204;
    vu0_sphere_sphere_gap_with(&first->bounding_sphere, &scales, &first_transform->transposed_transform, &second->bounding_sphere,
                               &second_transform->transposed_transform);
    vu0_store_vf12(&gap);

    if (!(gap.x <= 0.0f))
    {
        vu0_restore_vf1_vf9(saved);
        return 0;
    }

    s16 first_index = first->record_index;
    s16 second_index = second->record_index;
    u8 hit = 0;

    if (first_index >= 0 && second_index >= 0 && (D_001B6288 & first->unk08[0]) && (D_001B628C & second->unk08[0]))
    {
        D_001B6574 = first_transform;
        D_001B6578 = second_transform;
        const FieldMatrix44* matrix;

        if (!other)
        {
            matrix = reinterpret_cast<const FieldMatrix44*>(((LibTransform*)first->transform)->get_transform_matrix());
        }

        FieldShapeRecord20* first_record = &D_001B656C[first_index];

        for (;;)
        {
            FieldShapeRecord20* second_record = &D_001B6570[second_index];

            for (;;)
            {
                if (func_0045EA10(first_record, second_record))
                {
                    LibVector4 registers[12];

                    vu0_save_vf1_vf9(registers);
                    FieldBoundingShape* shape = find_record_shape(body, second_record);
                    shape->apply_transform(*reinterpret_cast<const FieldMatrix44**>(body->transform_matrix));
                    FieldBoundingShape* other_shape;

                    if (other)
                    {
                        other_shape = find_record_shape(other, first_record);
                        LibTransform* transform = (LibTransform*)other->transform;

                        if (!transform->matrix_ready)
                        {
                            transform->update_transform_matrix();
                        }

                        *reinterpret_cast<const LibMatrix44Value**>(other->transform_matrix) =
                            ((LibTransform*)other->transform)->get_transform_matrix();
                        other_shape->apply_transform(*reinterpret_cast<const FieldMatrix44**>(other->transform_matrix));
                    }
                    else
                    {
                        switch (first_record->info.shape_type)
                        {
                        case LIB_SHAPE_KIND_BOX:
                            other_shape = new (0) FieldBoundingBox;
                            other_shape->build_from_record(reinterpret_cast<FieldShapeExtentRecord*>(first_record), 0, 1.0f);
                            other_shape->apply_transform(matrix);
                            break;
                        case LIB_SHAPE_KIND_SPHERE:
                            other_shape = new (0) FieldBoundingSphere;
                            other_shape->build_from_record(reinterpret_cast<FieldShapeExtentRecord*>(first_record), 0, 1.0f);
                            other_shape->apply_transform(matrix);
                            break;
                        }
                    }

                    if (shape && other_shape)
                    {
                        FieldShapeRecord20* first_records = D_001B656C;
                        FieldShapeRecord20* second_records = D_001B6570;

                        switch (second_record->info.shape_type)
                        {
                        case LIB_SHAPE_KIND_BOX:
                            switch (first_record->info.shape_type)
                            {
                            case LIB_SHAPE_KIND_BOX:
                                hit |= body->collide_boxes(static_cast<FieldBoundingBox*>(shape),
                                                     static_cast<FieldBoundingBox*>(other_shape), second, first, other);
                                break;
                            case LIB_SHAPE_KIND_SPHERE:
                                hit |= body->record_target_box_sphere_contacts(static_cast<FieldBoundingBox*>(shape),
                                                     static_cast<FieldBoundingSphere*>(other_shape), second, first, other);
                                break;
                            }

                            break;
                        case LIB_SHAPE_KIND_SPHERE:
                            switch (first_record->info.shape_type)
                            {
                            case LIB_SHAPE_KIND_BOX:
                                hit |= body->record_target_sphere_box_contacts(static_cast<FieldBoundingSphere*>(shape),
                                                     static_cast<FieldBoundingBox*>(other_shape), second, first, other);
                                break;
                            case LIB_SHAPE_KIND_SPHERE:
                                hit |= body->record_target_sphere_contact(static_cast<FieldBoundingSphere*>(shape),
                                                     static_cast<FieldBoundingSphere*>(other_shape), second, first, other);
                                break;
                            }

                            break;
                        }

                        D_001B656C = first_records;
                        D_001B6570 = second_records;
                    }

                    if (!other)
                    {
                        delete other_shape;
                        other_shape = 0;
                    }

                    vu0_restore_vf1_vf9(registers);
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

    FieldShapeOwner18* child = second->children;

    if (child != 0)
    {
        for (;;)
        {
            hit |= collide_body_with_shape_tree(body, first, child, other);

            if (child->is_last())
            {
                break;
            }

            child++;
        }
    }

    child = first->children;

    if (child != 0)
    {
        for (;;)
        {
            hit |= collide_body_with_shape_tree(body, child, second, other);

            if (child->is_last())
            {
                break;
            }

            child++;
        }
    }

    vu0_restore_vf1_vf9(saved);
    return 0;
}

struct FieldOwner291130;

/**
 * @brief Test the first flag of the owner's held target.
 * @param object Receiver whose first word is the owner.
 * @return One when the target exists and its state's first flag is set.
 */
s32 field_map_keeps_explored_cells(FieldOwner291130** object);

/**
 * @brief Knock the actor back: store the target and duration, reset its state and motion, and play the hit sound.
 * @param actor Actor to knock back.
 * @param position Knock-back target.
 * @param duration Knock-back duration.
 */
void knock_back(FieldPlayerActor* actor, const FieldVec4A* position, float duration);

/**
 * @brief Test the widget's state byte at offset 0x4C.
 * @param widget Widget to test.
 * @return Whether the byte is positive.
 */
static inline bool field_widget_active(const FieldActionPrompt* widget)
{
    if (widget->step > 0)
    {
        return true;
    }

    return false;
}

/**
 * @brief Return the vector of the last shape hit.
 * @return g_last_hit_impulse.
 */
static inline const FieldVec4A& shape_hit_vector()
{
    return g_last_hit_impulse;
}

/**
 * @brief Collide the body with the current object's shape resource; on a hit, knock the object back and start a
 * FieldReturnTransition effect at the hit.
 */
void FieldRigidBody::collide_with_player()
{
    FieldActionPrompt* widget = D_001B6428;

    if (g_field_context_ref->context->transition_active || ignore_player ||
        !field_map_keeps_explored_cells(reinterpret_cast<FieldOwner291130**>(g_field_context_ref)) ||
        ((!widget || (widget && !field_widget_active(widget))) && g_field_context_ref->context->script->event_active))
    {
        return;
    }

    FieldPlayerActor* player = static_cast<FieldPlayerActor*>(g_field_context_ref->context->player);
    FieldMapShapeChannel* shapes = reinterpret_cast<FieldMapShapeChannel*>(static_cast<FieldActor*>(player)->shape_channel);

    if (!shapes)
    {
        return;
    }

    FieldShapeResource* resource = shapes->get_shape();

    if (!resource)
    {
        return;
    }

    D_001B656C = reinterpret_cast<FieldShapeData10*>(resource->data)->records;
    D_001B6570 = (*reinterpret_cast<FieldShapeData10**>(unk44c))->records;

    if (!collide_with_shape_tree(reinterpret_cast<FieldShapeOwner18*>(resource->data + 1),
                       static_cast<FieldShapeOwner18*>(shape_root)))
    {
        return;
    }

    if (D_001B6440)
    {
        return;
    }

    FieldVec4A push(shape_hit_vector());
    push.y = 0.0f;
    push.x /= 1000000.0f;
    push.z /= 1000000.0f;

    if (field_vector_length(push) > 20.0f)
    {
        push.w = 1.0f;
        func_004CF640(&push.x);
        push.x *= 20.0f;
        push.y *= 20.0f;
        push.z *= 20.0f;
    }

    push.w = 1.0f;
    knock_back(player, &push, 60.0f);
    FieldReturnTransition* loader = new (0) FieldReturnTransition;
    push = shape_hit_vector();
    push.w = 1.0f;
    func_004CF640(&push.x);

    if (start_timed_transition(loader, 1, &g_last_hit_point, &push, 150.0f))
    {
        g_update_list->append_node(loader, -1);
    }
}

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

    D_001B6570 = (*reinterpret_cast<FieldShapeData10**>(unk44c))->records;
    FieldListLinks* head = (FieldListLinks*)g_field_context_ref->context->object_manager;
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

        FieldShapeOwner18* shape = static_cast<FieldShapeOwner18*>(other->shape_root);

        if (!shape)
        {
            continue;
        }

        D_001B656C = (*reinterpret_cast<FieldShapeData10**>(other->unk44c))->records;
        collide_body_with_shape_tree(this, shape, static_cast<FieldShapeOwner18*>(shape_root), other);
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

        FieldShapeOwner18* shape = static_cast<FieldShapeOwner18*>(other->shape_root);

        if (!shape)
        {
            continue;
        }

        D_001B656C = (*reinterpret_cast<FieldShapeData10**>(other->unk44c))->records;
        collide_body_with_shape_tree(this, shape, static_cast<FieldShapeOwner18*>(shape_root), other);
    }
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

        switch (shape->unk14[0])
        {
        case 0:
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
        case 1:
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
 * @brief Push the body with a surface grid: the cell value at its position, scaled by half the sampled height over
 * the time step, applied at the position's offset from the body.
 * @param position Position to sample.
 * @param grid Surface grid.
 */
void FieldRigidBody::push_with_surface_grid(const FieldVec4A* position, LibClass174C20* grid)
{
    float depth;
    FieldVec4B value;
    FieldVec4B offset;
    FieldVec4B force;
    float height = func_00451E30(grid, reinterpret_cast<const LibVector4*>(position), &depth, &value);

    offset = *reinterpret_cast<const FieldVec4B*>(position) - reinterpret_cast<const FieldVec4B&>(unk44c[0x14]);
    force = value * (0.5f * height / time_step);

    apply_force(&force, &offset, &value, 0.0f);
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

/**
 * @brief Float the body on the water under it: push each submerged shape up by the displaced volume, splash and
 * drag at the corners and sphere edges, and count the time spent in the water.
 */
void FieldRigidBody::float_on_water()
{
    FieldShapeTreeRecord* flags = static_cast<FieldShapeTreeRecord*>(shape_root);
    u8 first = flags->shape_mask_0;
    u8 second = flags->shape_mask_1;
    flags->shape_mask_0 = 1;
    FieldShapeTreeRecord* other = static_cast<FieldShapeTreeRecord*>(shape_root);
    other->shape_mask_1 = 1;
    D_001B6288 = SHAPE_MASK_ALL;
    D_001B628C = SHAPE_MASK_ALL;
    float level;
    FieldShapeNode* water = find_node_with_offset(
        reinterpret_cast<FieldMapShapeChannel*>(
            static_cast<FieldActor*>(g_field_context_ref->context->loader->current_object)->shape_channel),
        static_cast<FieldShapeOwner18*>(shape_root), *reinterpret_cast<FieldShapeData10**>(unk44c), &level);

    if (water)
    {
        float volume = submerged_volume(level);
        float lift = -volume * time_step;
        FieldVec4B force(0.0f, 0.9f * lift, 0.0f, 1.0f);
        FieldVec4B normal(0.0f, -1.0f, 0.0f, 1.0f);
        LibClass174C20* grid = reinterpret_cast<LibClass174C20*>(static_cast<FieldSpecializedShapeNode*>(water)->unk20);
        LibListSentinel* node = &shapes.sentinel;

        for (;;)
        {
            node = node->next;

            if (list_at_end(&shapes.sentinel, node))
            {
                break;
            }

            FieldBoundingShape* shape = reinterpret_cast<FieldBoundingShape*>(node);
            shape->apply_transform(*reinterpret_cast<const FieldMatrix44**>(transform_matrix));

            switch (shape->unk14[0])
            {
            case 0:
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
                    reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(&corners[i]),
                                  reinterpret_cast<LibVector4*>(&velocity));

                    if (grid)
                    {
                        if (water_time < 2.0f)
                        {
                            func_00452270(grid, reinterpret_cast<const LibVector4*>(corners + i), length3(&velocity));
                        }

                        push_with_surface_grid(corners + i, grid);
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

                sum = sum * (1.0f / count) - reinterpret_cast<const FieldVec4B&>(unk44c[0x14]);
                apply_force(&force, &sum, &normal, 0.0f);
                break;
            }
            case 1:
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
                        reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(&peak),
                                      reinterpret_cast<LibVector4*>(&velocity));
                        func_00452270(grid, reinterpret_cast<const LibVector4*>(&peak), length3(&velocity));
                    }

                    push_with_surface_grid(centre, grid);
                }

                if (!in_water)
                {
                    FieldVec4A point = *centre;
                    point.y = level;
                    float size = sphere->radius;
                    point.x += 0.5f * size;
                    FieldVec4B velocity;
                    reinterpret_cast<const FieldRigidBodyVelocity*>(this)->point_velocity(reinterpret_cast<const LibVector4*>(&point),
                                  reinterpret_cast<LibVector4*>(&velocity));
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

    static_cast<FieldShapeTreeRecord*>(shape_root)->shape_mask_0 = first;
    static_cast<FieldShapeTreeRecord*>(shape_root)->shape_mask_1 = second;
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
    FieldShapeTreeRecord* flags = static_cast<FieldShapeTreeRecord*>(shape_root);
    first = flags->shape_mask_0;
    FieldObject* current = g_field_context_ref->context->loader->current_object;
    second = flags->shape_mask_1;

    if (!current)
    {
        return;
    }

    flags->shape_mask_0 = 1;
    static_cast<FieldShapeTreeRecord*>(shape_root)->shape_mask_1 = 1;
    D_001B6288 = 1;
    D_001B628C = SHAPE_MASK_ALL;
    shapes = reinterpret_cast<FieldMapShapeChannel*>(static_cast<FieldActor*>(current)->shape_channel);

    if (shapes)
    {
        FieldShapeResource* resource = shapes->get_shape();
        D_001B656C = reinterpret_cast<FieldShapeData10*>(resource->data)->records;
        D_001B6570 = (*reinterpret_cast<FieldShapeData10**>(unk44c))->records;
        collide_body_with_shape_tree(this, reinterpret_cast<FieldShapeOwner18*>(resource->data + 1),
                      static_cast<FieldShapeOwner18*>(shape_root), 0);
        node = reinterpret_cast<FieldShapeEntry*>(&static_cast<FieldUpdateList&>(*shapes));

        for (;;)
        {
            node = static_cast<FieldShapeEntry*>(node->next);

            if (reinterpret_cast<FieldShapeEntry*>(&static_cast<FieldUpdateList&>(*shapes)) == node)
            {
                break;
            }

            D_001B656C = &node->record;
            collide_body_with_shape_tree(this, &node->shape, static_cast<FieldShapeOwner18*>(shape_root), 0);
        }
    }

    static_cast<FieldShapeTreeRecord*>(shape_root)->shape_mask_0 = first;
    static_cast<FieldShapeTreeRecord*>(shape_root)->shape_mask_1 = second;
}

/** Motion sample kept per step in the contact table: scaled spin, speed and the position change. */
struct FieldMotionSample
{
    float spin;
    float speed;
    float movement;
};

/**
 * @brief Subtract the first three components of two vectors, keeping the left w.
 * @param output Receives the difference.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 */
static inline void subtract_vector3(FieldVec4B* output, const FieldVec4B* left, const FieldVec4B* right)
{
    output->x = left->x - right->x;
    output->y = left->y - right->y;
    output->z = left->z - right->z;
    output->w = left->w;
}

/**
 * @brief Make a contact inactive and clear its vector and fields.
 * @param contact Contact to clear.
 */
static inline void reset_contact(FieldContact* contact)
{
    contact->active = 0;
    contact->correction = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    contact->other_body = 0;
    contact->kind = 0;
}

/**
 * @brief Test whether a contact is active.
 * @param contact Contact to test.
 * @return Whether the contact is active.
 */
static inline bool contact_active(const FieldContact* contact)
{
    return contact->active;
}

/**
 * @brief Average the active contacts into the body's position, clear them, record this step's motion and put the
 *        body to sleep once the recorded motion has stayed small and nonzero for every kept step.
 */
void FieldRigidBody::apply_contacts()
{
    if (!asleep && is_active() && time_step != 0.0f)
    {
        FieldContact* records = this->contacts->records;
        s32 count = 0;
        FieldVec4B sum(0.0f, 0.0f, 0.0f, 1.0f);

        for (s32 i = 0; i < FIELD_CONTACT_COUNT; i++)
        {
            FieldContact* contact = &records[i];

            if (contact->active)
            {
                count++;
                u8 kind = contact->kind;
                contact_flags |= kind;
                const FieldVec4B* value = &contact->correction;
                add_vector3(&sum, &sum, value);
            }
        }

        if (count)
        {
            vu0_add_scaled_xyz(&position, &sum, &position, 1.0f / count);
        }

        for (s32 i = 0; i < FIELD_CONTACT_COUNT; i++)
        {
            FieldContact* contact = &records[i];

            if (contact_active(contact))
            {
                reset_contact(contact);
            }
        }

        FieldMotionSample* samples = reinterpret_cast<FieldMotionSample*>(this->contacts->motion_samples);

        for (s32 i = FIELD_MOTION_SAMPLE_COUNT - 2; i >= 0; i--)
        {
            samples[i + 1] = samples[i];
        }

        samples[0].spin = length3(&impulse) / mass;
        samples[0].speed = length3(&this->angular_velocity);
        FieldVec4B movement;
        subtract_vector3(&movement, reinterpret_cast<const FieldVec4B*>(unk44c + 0x14),
                         reinterpret_cast<const FieldVec4B*>(unk468 + 8));
        samples[0].movement = length3(&movement);

        s32 flags = contact_flags;
        bool settled = true;
        float spin_limit;
        float speed_limit;
        float movement_limit;

        if (flags & FIELD_CONTACT_WATER)
        {
            spin_limit = 24.0f;
            speed_limit = 0.075f;
            movement_limit = 0.225f;
        }
        else if (flags & FIELD_CONTACT_GROUND)
        {
            spin_limit = 24.0f * 6;
            speed_limit = 0.075f * 6;
            movement_limit = 0.225f * 6;
        }
        else
        {
            spin_limit = 24.0f;
            speed_limit = 0.2f;
            movement_limit = 0.35f;
        }

        for (s32 i = 0; i < FIELD_MOTION_SAMPLE_COUNT; i++)
        {
            FieldMotionSample* sample = &samples[i];

            if (!(sample->spin <= spin_limit && sample->spin != 0.0f && sample->speed <= speed_limit &&
                  sample->speed != 0.0f && sample->movement <= movement_limit && sample->movement != 0.0f))
            {
                settled = false;
                break;
            }
        }

        if (settled)
        {
            for (s32 i = 0; i < FIELD_MOTION_SAMPLE_COUNT; i++)
            {
                samples[i].spin = 0.0f;
                samples[i].speed = 0.0f;
                samples[i].movement = 0.0f;
            }

            asleep = 1;
            neighbours_woken = 0;
            // TODO: The game reads each reset value back through a register holding its stack address, which only
            // copying through the temporary's address gives.
            copy_vector(&this->linear_momentum, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
            copy_vector(&this->angular_momentum, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
            copy_vector(&this->linear_velocity, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
            copy_vector(&this->angular_velocity, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
            copy_vector(&this->contacts->average_correction, &FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        }
    }

    push_transform();
}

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

    D_001B6288 = 1;
    D_001B628C = 1;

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
    LibTransformOwner* owner = static_cast<LibTransformOwner*>(transform);

    if (!owner->matrix_ready)
    {
        owner->update_transform_matrix();
    }

    *reinterpret_cast<const LibMatrix44Value**>(transform_matrix) = static_cast<LibTransformOwner*>(transform)->get_transform_matrix();
    reinterpret_cast<FieldVec4B*>(unk468 + 8)->set(*reinterpret_cast<const FieldVec4B*>(unk44c + 0x14));
    func_00433730(*reinterpret_cast<void**>(transform_matrix), &unk44c[4], unk44c + 0x14);
    reinterpret_cast<s32*>(&contacts->average_correction)[3] = 0;
    D_001B6288 = 1;
    D_001B628C = 1;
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
void FieldRigidBodyVelocity::point_velocity(const LibVector4* point, LibVector4* velocity) const
{
    vu0_point_velocity(velocity, point, &centre, &angular_velocity, &linear_velocity);
    velocity->w = 1.0f;
}

/**
 * @brief Rotate a body-space tensor into world space for a rotation.
 * @param output Receives the rotated tensor.
 * @param quaternion Aligned rotation.
 * @param tensor Body-space tensor.
 */
static inline void rotate_tensor(void* output, const void* quaternion, const void* tensor)
{
    LibMatrix44Value rotation;
    LibMatrix44Value transposed;
    vu0_start_microprogram_720_vf5(quaternion);
    matrix_row_vector(rotation, 3).x = 0.0f;
    matrix_row_vector(rotation, 3).y = 0.0f;
    matrix_row_vector(rotation, 3).z = 0.0f;
    matrix_row_vector(rotation, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&rotation);
    ee_transpose_matrix(&transposed, &rotation);
    vu0_multiply_matrix_output_first(&transposed, &transposed, tensor);
    vu0_multiply_matrix_output_first(output, &transposed, &rotation);
}

/**
 * @brief Rotate the body's inverse inertia tensor into world space by the body's rotation.
 * @param body Body whose body-space tensor is already inverted.
 */
static inline void rotate_inverse_inertia(FieldRigidBody* body)
{
    rotate_tensor(body->world_inverse_inertia, &body->rotation, body->inverse_inertia);
}

/**
 * @brief Scale all four components of a quaternion.
 * @param quaternion Quaternion to scale in place.
 * @param scale Scale.
 */
static inline void scale_quaternion(FieldVec4B* quaternion, float scale)
{
    quaternion->x *= scale;
    quaternion->y *= scale;
    quaternion->z *= scale;
    quaternion->w *= scale;
}

/**
 * @brief Keep the current position as the previous one and clear the velocity.
 * @param body Body to update.
 */
static inline void start_motion(FieldRigidBody* body)
{
    body->previous_position = body->position;
    copy_vector(&body->correction, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
}

/**
 * @brief Advance the body by one frame: damp the momenta, move the centre, then turn the rotation by a Runge-Kutta
 *        step of the angular velocity and keep the shape origin in place.
 */
void FieldRigidBody::step_motion()
{
    start_motion(this);
    copy_vector(&displacement, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));

    if (asleep || this->time_step == 0.0f)
    {
        return;
    }

    FieldVec4A velocity;
    float mass = this->mass;
    velocity.x = linear_momentum.x / mass;
    velocity.y = linear_momentum.y / mass;
    velocity.z = linear_momentum.z / mass;
    FieldVec4A spin;
    mass = this->mass;
    spin.x = angular_momentum.x / mass;
    spin.y = angular_momentum.y / mass;
    spin.z = angular_momentum.z / mass;

    if (in_water)
    {
        vu0_subtract_scaled_xyz(&linear_momentum, &velocity, &linear_momentum, WATER_DAMPING * this->time_step);
        vu0_subtract_scaled_xyz(&angular_momentum, &spin, &angular_momentum, WATER_DAMPING * this->time_step);
    }
    else
    {
        vu0_subtract_scaled_xyz(&linear_momentum, &velocity, &linear_momentum, AIR_DAMPING * this->time_step);
        vu0_subtract_scaled_xyz(&angular_momentum, &spin, &angular_momentum, AIR_DAMPING * this->time_step);
    }

    func_00433730(world_inverse_inertia, &angular_momentum, &angular_velocity);
    float inverse = 1.0f / this->mass;
    linear_velocity.x = linear_momentum.x * inverse;
    linear_velocity.y = linear_momentum.y * inverse;
    linear_velocity.z = linear_momentum.z * inverse;
    vu0_add_scaled_xyz(&position, &linear_velocity, &position, this->time_step);

    if (angular_momentum.x == 0.0f && angular_momentum.y == 0.0f && angular_momentum.z == 0.0f)
    {
        return;
    }

    lib_normalize_quaternion(reinterpret_cast<FieldVec4B*>(&rotation));
    LibMatrix44Value rotation_matrix;
    FieldVec4A before;
    FieldVec4A omega;
    FieldVec4A turned;
    FieldVec4A momentum;
    quaternion_matrix(&rotation_matrix, &rotation);
    func_00433730(&rotation_matrix, &unk44c[4], &before);
    FieldVec4A weights(0.5f, 0.5f, 0.5f, 0.5f);
    vu0_load_quaternion_step(&weights, &rotation);
    float step = 0.5f * time_step;
    momentum = angular_momentum;
    func_00433730(world_inverse_inertia, &angular_momentum, &omega);
    FieldVec4B first = reinterpret_cast<const FieldVec4B&>(rotation);
    vu0_quaternion_multiply_assign_first_in_vf1(&first, &FieldVec4B(omega.x, omega.y, omega.z, 0.0f));
    scale_quaternion(&first, step);
    vu0_quaternion_weighted_step(&turned, &first);

    rotate_tensor(&rotation_matrix, &turned, inverse_inertia);
    func_00433730(&rotation_matrix, &momentum, &omega);
    FieldVec4B second = reinterpret_cast<const FieldVec4B&>(turned);
    vu0_quaternion_multiply_assign_first_in_vf1(&second, &FieldVec4B(omega.x, omega.y, omega.z, 0.0f));
    scale_quaternion(&second, step);
    vu0_quaternion_weighted_step(&turned, &second);

    rotate_tensor(&rotation_matrix, &turned, inverse_inertia);
    func_00433730(&rotation_matrix, &momentum, &omega);
    FieldVec4B third = reinterpret_cast<const FieldVec4B&>(turned);
    vu0_quaternion_multiply_assign_first_in_vf1(&third, &FieldVec4B(omega.x, omega.y, omega.z, 0.0f));
    scale_quaternion(&third, step);
    vu0_quaternion_full_step(&turned, &third);

    rotate_tensor(&rotation_matrix, &turned, inverse_inertia);
    func_00433730(&rotation_matrix, &momentum, &omega);
    FieldVec4B fourth = reinterpret_cast<const FieldVec4B&>(turned);
    vu0_quaternion_multiply_assign_first_in_vf1(&fourth, &FieldVec4B(omega.x, omega.y, omega.z, 0.0f));
    scale_quaternion(&fourth, step);
    copy_vector(&weights, &FieldVec4A(1.0f / 6.0f, 1.0f / 6.0f, 1.0f / 6.0f, 1.0f / 6.0f));
    vu0_quaternion_rk4_sum(&rotation, &first, &second, &third, &fourth, &weights);
    lib_normalize_quaternion(reinterpret_cast<FieldVec4B*>(&rotation));
    rotate_inverse_inertia(this);
    FieldVec4A after;
    quaternion_matrix(&rotation_matrix, &rotation);
    func_00433730(&rotation_matrix, &unk44c[4], &after);
    vu0_add_change_from_vf5_xyz(&position, &before);
}

/**
 * @brief Read a transform's position from its combined matrix.
 * @param transform Transform to read.
 * @param position Receives the position, with w set to one.
 */
static inline void transform_position(const LibTransform* transform, FieldVec4B* position)
{
    position->x = transform->base_transform.m[0][3];
    position->y = transform->base_transform.m[1][3];
    position->z = transform->base_transform.m[2][3];
    position->w = 1.0f;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's fourth component.
 */
static inline void difference3(LibVector4* output, const LibVector4* left, const FieldVec4B* right)
{
    output->x = left->x - right->x;
    output->y = left->y - right->y;
    output->z = left->z - right->z;
    output->w = left->w;
}

/** @brief Wake every resting body whose shapes touch this body's enlarged bounding sphere. */
void FieldRigidBody::wake_nearby_bodies()
{
    if (wakes_neighbours)
    {
        FieldVec4A sphere = static_cast<FieldShapeOwner18*>(shape_root)->bounding_sphere;

        if (!static_cast<LibTransform*>(transform)->matrix_ready)
        {
            static_cast<LibTransform*>(transform)->update_transform_matrix();
        }

        if (!transpose_is_current(static_cast<LibTransform*>(transform)))
        {
            transpose_transform(static_cast<LibTransform*>(transform));
        }

        FieldVec4B position;
        LibTransform* shape_transform = static_cast<LibTransform*>(transform);
        position.x = shape_transform->base_transform.m[0][3];
        position.y = shape_transform->base_transform.m[1][3];
        position.z = shape_transform->base_transform.m[2][3];
        float top;
        float radius = sphere.w;
        top = position.y + 0.5f * radius;
        position.w = 1.0f;
        sphere.w *= 1.2f;
        D_001B6288 = SHAPE_MASK_ALL;
        D_001B628C = SHAPE_MASK_ALL;
        ResidentContextRef* ref = g_field_context_ref;
        FieldListLinks* list = reinterpret_cast<FieldListLinks*>(ref->context->object_manager);
        FieldListLinks* link = list;

        for (;;)
        {
            link = link->next;

            if (object_list_end(list, link))
            {
                break;
            }

            FieldRigidBody* body = static_cast<FieldRigidBody*>(link);

            if (!(body->type_flags & FIELD_TYPE_RIGID_BODY) || body == this)
            {
                continue;
            }

            if ((body->object_id & FIELD_OBJECT_ID_SUSPENDED) ? true : false)
            {
                continue;
            }

            if (!body->asleep || body->held)
            {
                continue;
            }

            if (body->asleep && grouped && body->grouped)
            {
                continue;
            }

            if (body->grouped)
            {
                continue;
            }

            LibTransform* other = static_cast<LibTransform*>(body->transform);

            if (!other)
            {
                continue;
            }

            if (!other->matrix_ready)
            {
                other->update_transform_matrix();
            }

            if (!transpose_is_current(other))
            {
                transpose_transform(other);
            }

            refresh_shape_scale(other);

            if (top < body->centre_height)
            {
                continue;
            }

            LibVector4 delta;
            transform_position(static_cast<LibTransform*>(body->transform), reinterpret_cast<FieldVec4B*>(&delta));
            difference3(&delta, &delta, &position);
            FieldShapeOwner18* shape = static_cast<FieldShapeOwner18*>(body->shape_root);

            if (!shape)
            {
                continue;
            }

            const FieldVec4A* bound = &shape->bounding_sphere;

            if (!(length3(&delta) <= radius + bound->w))
            {
                continue;
            }

            if (func_0045D140(shape, reinterpret_cast<const LibVector4*>(&sphere), &static_cast<LibTransform*>(transform)->transposed_transform, 1.0f))
            {
                wake_body(body);
            }
        }
    }
}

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

// TODO: reading the total through a helper keeps it as a second load next to the one in the divisor, as the game has
//       it. A plain dereference gets merged into one load.
/**
 * @brief Read a mass through its pointer.
 * @param mass Mass to read.
 * @return The mass.
 */
static inline float read_mass(const float* mass)
{
    return *mass;
}

/**
 * @brief Subtract the first three components of a vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's fourth component.
 */
static inline FieldVec4B operator-(const FieldVec4B& left, const FieldVec4A& right)
{
    FieldVec4B result(left);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
}

/**
 * @brief Divide all four components of a vector by multiplying with the reciprocal.
 * @param left Vector to divide.
 * @param right Divisor.
 * @return The divided vector.
 */
static inline FieldVec4B operator/(const FieldVec4B& left, float right)
{
    FieldVec4B result(left);
    float scale = 1.0f / right;
    result.x *= scale;
    result.y *= scale;
    result.z *= scale;
    result.w *= scale;
    return result;
}

/**
 * @brief Create the box and sphere shapes of an owner's records, then of its children, adding each shape's mass to
 *        the running total and moving the body's centre of mass towards it.
 * @param owner Shape owner whose records and children are added.
 * @param total_mass Running mass total, updated in place.
 */
void FieldRigidBody::create_shapes(FieldShapeOwner18* owner, float* total_mass)
{
    if (owner->record_index != -1)
    {
        FieldShapeData10* data = *reinterpret_cast<FieldShapeData10**>(unk44c);
        FieldShapeRecord20* records = data->records;
        FieldShapeEntry14* entries = data->entries;
        float density = *reinterpret_cast<const float*>(&entries[owner->entry_index]);
        LibTransformOwner* transform = static_cast<LibTransformOwner*>(this->transform);

        if (!transform->matrix_ready)
        {
            transform->update_transform_matrix();
        }

        LibMatrix44Value matrix;
        vu0_start_microprogram_2d0_vf1_vf4(static_cast<LibTransformOwner*>(this->transform)->get_transform_matrix());
        vu0_wait_microprogram();
        vu0_store_vf1_vf4(&matrix);
        LibTransformOwner* local = owner->transform;

        if (!local->matrix_ready)
        {
            local->update_transform_matrix();
        }

        matrix = func_004CF7C0(matrix, *local->get_transform_matrix());
        s32 index = owner->record_index;
        float mass;

        for (;;)
        {
            const FieldShapeRecordInfo& info = records[index].info;

            switch (info.shape_type)
            {
            case 0:
            {
                FieldVec4B size(*reinterpret_cast<const FieldVec4B*>(&records[index]));
                size *= 2.0f;
                mass = density * (size.z * (size.x * size.y)) / 1000.0f;
                FieldBoundingBox* box = new (0) FieldBoundingBox;
                box->build_from_record(reinterpret_cast<FieldShapeExtentRecord*>(&records[index]),
                                   reinterpret_cast<const FieldMatrix44*>(&matrix), 1.0f);
                box->mass = mass;
                shapes.append_node(box, LibUpdateList::DEFAULT_NODE_KIND);
                break;
            }
            case 1:
            {
                float radius = records[index].unk00;
                mass = density * (SPHERE_VOLUME_FACTOR * (radius * (radius * radius))) / 1000.0f;
                FieldBoundingSphere* sphere = new (0) FieldBoundingSphere;
                sphere->build_from_record(reinterpret_cast<FieldShapeExtentRecord*>(&records[index]),
                                      reinterpret_cast<const FieldMatrix44*>(&matrix), 1.0f);
                sphere->mass = mass;
                shapes.append_node(sphere, LibUpdateList::DEFAULT_NODE_KIND);
                break;
            }
            }

            FieldVec4A centre(records[index].centre);
            centre.w = 1.0f;
            func_00433730(&matrix, &centre, &centre);

            if (*total_mass == 0.0f)
            {
                reinterpret_cast<FieldVec4B&>(unk44c[4]).set(centre);
            }
            else
            {
                FieldVec4B offset(reinterpret_cast<FieldVec4B&>(unk44c[4]));
                offset = (offset - centre) * read_mass(total_mass) / (*total_mass + mass);
                reinterpret_cast<FieldVec4B&>(unk44c[4]).set(centre);
                reinterpret_cast<FieldVec4B&>(unk44c[4]) += offset;
            }

            *total_mass += mass;

            if (info.is_last)
            {
                break;
            }

            index++;
        }
    }

    s32 count = func_0045B320(owner);

    for (s32 i = 0; i < count; i++)
    {
        create_shapes(func_0045B2B0(owner, i), total_mass);
    }
}

/**
 * @brief Set up the body from its transform owner and shapes: create the shapes, find the centre of mass, and build
 *        the inertia tensor, its inverse and the inverse in the current rotation.
 * @param transform_owner Transform owner.
 * @param root Root shape owner.
 * @param shape_data Shape data.
 * @param body_friction Friction other bodies meet against this one.
 */
void FieldRigidBody::bind_source(void* transform_owner, void* root, void* shape_data, float body_friction)
{
    if (!field_create_contacts(this))
    {
        return;
    }

    transform = transform_owner;
    friction = body_friction;
    shape_root = root;
    *reinterpret_cast<void**>(unk44c) = shape_data;
    time_step = g_frame_seconds;
    radius = 0.75f * static_cast<FieldShapeOwner18*>(shape_root)->bounding_sphere.w;
    height = 2.0f * static_cast<FieldShapeOwner18*>(shape_root)->bounding_sphere.w;
    this->mass = 0.0f;
    create_shapes(static_cast<FieldShapeOwner18*>(shape_root), &this->mass);
    reinterpret_cast<FieldVec4B&>(unk44c[4]).w = 1.0f;
    LibTransformOwner* shape_transform = static_cast<LibTransformOwner*>(transform);

    if (!shape_transform->matrix_ready)
    {
        shape_transform->update_transform_matrix();
    }

    *reinterpret_cast<const LibMatrix44Value**>(transform_matrix) = static_cast<LibTransformOwner*>(transform)->get_transform_matrix();
    func_00433730(*reinterpret_cast<void**>(transform_matrix), &unk44c[4], unk44c + 0x14);
    func_004CFF80(reinterpret_cast<LibMatrix44Value*>(inverse_inertia));
    LibListSentinel* node = &shapes.sentinel;

    for (;;)
    {
        node = node->next;

        if (list_at_end(&shapes.sentinel, node))
        {
            break;
        }

        FieldBoundingShape* shape = reinterpret_cast<FieldBoundingShape*>(node);
        FieldShapeExtentRecord* record = shape->source_record;
        float mass = shape->mass;
        LibMatrix44Value tensor;
        FieldVec4B vector;
        func_004CFF80(&tensor);

        switch (shape->unk14[0])
        {
        case 0:
        {
            vector.set(*reinterpret_cast<const FieldVec4B*>(record));
            vector *= 2.0f;
            vector *= vector;
            tensor.m[0][0] = mass * (vector.y + vector.z) / 12.0f;
            tensor.m[1][1] = mass * (vector.z + vector.x) / 12.0f;
            tensor.m[2][2] = mass * (vector.x + vector.y) / 12.0f;
            break;
        }
        case 1:
        {
            float radius = record->extent_x;
            tensor.m[0][0] = tensor.m[1][1] = tensor.m[2][2] = mass * (2.0f * (radius * radius) / 5.0f);
            break;
        }
        }

        subtract_vector3(&vector, reinterpret_cast<const FieldVec4B*>(&record->center),
                         reinterpret_cast<const FieldVec4B*>(&unk44c[4]));
        FieldVec4B squares;
        vu0_multiply_xyzw(&squares, &vector, &vector);
        tensor.m[0][0] += mass * (squares.y + squares.z);
        tensor.m[1][1] += mass * (squares.z + squares.x);
        tensor.m[2][2] += mass * (squares.x + squares.y);
        tensor.m[0][1] -= mass * (vector.x * vector.y);
        tensor.m[0][2] -= mass * (vector.x * vector.z);
        tensor.m[1][0] -= mass * (vector.y * vector.x);
        tensor.m[1][2] -= mass * (vector.y * vector.z);
        tensor.m[2][0] -= mass * (vector.z * vector.x);
        tensor.m[2][1] -= mass * (vector.z * vector.y);

        s32 i;
        s32 j;

        for (i = 0; i < 3; i++)
        {
            float* source = tensor.m[i];
            float* destination = reinterpret_cast<LibMatrix44Value*>(inverse_inertia)->m[i];

            for (j = 0; j < 3; j++)
            {
                destination[j] += source[j];
            }
        }
    }

    vu0_start_microprogram_2d0_vf1_vf4(inverse_inertia);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(inverse_inertia);
    rotate_inverse_inertia(this);
}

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
    memset_guess(table->motion_samples, 0, sizeof(table->motion_samples));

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

/** @brief Initialize the actor, mark it as a rigid body and stop its motion. */
FieldRigidBody::FieldRigidBody()
{
    actor_flags |= ACTOR_FLAG_RIGID_BODY;
    type_flags |= FIELD_TYPE_RIGID_BODY;
    wakes_neighbours = 1;
    grouped = 0;
    held = 0;
    moving_contacts = 0;
    ignore_player = 0;
    shapes_frozen = 0;
    ignore_map_shapes = 0;
    ignore_bodies = 0;
    contacts = 0;
    shape_root = 0;

    if (!field_create_contacts(this))
    {
        return;
    }

    stop_motion();
}

// TODO: The search inlines these accessors and itself twice before calling them out of line, which only
// auto-inlining to depth two reproduces.
#pragma push
#pragma auto_inline on

#pragma inline_depth(2)
#pragma pop
