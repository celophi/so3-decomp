#include "include_asm.h"
#include "overlays/1067-00/plane_intersect_vu0.h"
#include "overlays/1067-00/project_triangle_vu0.h"
#include "overlays/1067-00/text_0023DC90.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/field_class_155780.h"
#include "overlays/1067-00/text_0027D380.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_002CEAF0.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "main/entry_table.h"
#include "overlays/1067-00/text_002CABC0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libc_0013C6D0.h"
#include "vu0.h"
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/field_class_153400.h"
#include "overlays/1067-00/triangle_plane_vu0.h"
#include "ee.h"
#include "overlays/1067-00/ray_sphere_vu0.h"
#include "overlays/1067-00/segment_closest_vu0.h"
#include "ee.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/tangent_vu0.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/rigid_step_vu0.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
class FieldClass153CD0;

extern "C" bool func_00259170(FieldClass153CD0* loader, const FieldVec4A* position, float* height);


typedef struct FieldContextDC49880
{
    u8 unk00[0x7C];
    void* active;
} FieldContextDC49880;

extern "C" void func_00249760(FieldObject24B6B0* object, void* target, const void* value);

/** "SBLOCK", a scene entry name prefix. */
extern "C" const char D_31AA60[];

/** "SHADOW", a scene entry name prefix. */
extern "C" const char D_31AA68[];

/** "PBDEL", the name prefix of entries whose draw flag follows the actor. */
extern "C" const char D_31AA70[];

/** Partial object at the field context's offset 0x14, with a vector at 0x260. */
struct FieldContextObject14
{
    u8 unk00[0x260];
    LibVector4 unk260;
};

struct FieldObject24B490
{
    u8 unk00[0x7C];
    void* target;
};

struct FieldObject24B4C0
{
    u8 unk00[0x6C];
    u16 value;
};

/** Scene entry found by name, with its position, rotation and scale vectors. */
struct FieldNamedTransform24BE00
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    FieldVec4A unk30;
    FieldVec4A unk40;
};

/**
 * @brief Return the field context's current object.
 * @return The current object.
 */
static inline FieldClass152430* current_field_object()
{
    return static_cast<FieldClass152430*>(g_field_context_ref->context->unk08->current_object);
}

/**
 * @brief Create the body's contact table unless it already has one.
 * @param body Body that owns the table.
 * @return Whether the body has a contact table.
 */
static inline bool field_create_contacts(FieldClass153330* body)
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
s32 FieldClass153330::func_00205140()
{
    if (!field_create_contacts(this))
    {
        return 0;
    }

    contacts->unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    memset_guess(contacts->unk10, 0, sizeof(contacts->unk10));
    func_00204FC0(this);
    unk8c_0 = 0;
    unk8c_1 = 0;
    return 1;
}

/**
 * @brief Run the base handler, free the buffer at offset 0x4B8, clear the attached objects and set bit 0 at 0x8C.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass153330::func_00204E40(s32 value)
{
    FieldClass152430::func_00204E40(value);
    delete contacts;
    contacts = 0;
    unk80 = 0;
    unk448 = 0;
    unk3d0.func_001DD730();
    unk8c_0 = 1;
}

/**
 * @brief Add a scaled direction to the vector at offset 0x2F0.
 * @param actor Actor to move.
 * @param direction Direction to add.
 * @param amount Scale, multiplied by the actor's rate at offset 0x4AC over 60.
 */
void func_0023DE30(FieldClass153330* actor, const FieldVec4A* direction, float amount)
{
    float step = 0.016666668f * (amount * actor->unk4ac);
    float x = direction->x * step;
    float y = direction->y * step;
    float z = direction->z * step;

    // TODO: The cast only makes the position load number first; the w copy is in the target too.
    actor->unk2f0.x = static_cast<float>(actor->unk2f0.x) + x;
    actor->unk2f0.y += y;
    actor->unk2f0.z += z;
    actor->unk2f0.w = actor->unk2f0.w;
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
 * @brief Restore the saved position and rotation, rebuild the shape transform from the rotation, and clear every
 * shape's done flag.
 * @param flag Unused.
 */
void FieldClass153330::func_0023DE90(s32 flag)
{
    LibMatrix44Value rotation;
    LibMatrix44Value transposed;

    unk20 = unk480;
    unk30 = unk490;
    func_00204FC0(this);
    func_00228DD0();
    vu0_start_microprogram_720_vf5(&unk30);
    matrix_row_vector(rotation, 3).x = 0.0f;
    matrix_row_vector(rotation, 3).y = 0.0f;
    matrix_row_vector(rotation, 3).z = 0.0f;
    matrix_row_vector(rotation, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&rotation);
    ee_transpose_matrix(&transposed, &rotation);
    vu0_multiply_matrix_output_first(&transposed, &transposed, unk350);
    vu0_multiply_matrix_output_first(unk350 + 0x40, &transposed, &rotation);

    LibListSentinel* node = &unk3d0.sentinel;

    for (;;)
    {
        node = node->next;

        if (list_at_end(&unk3d0.sentinel, node))
        {
            break;
        }

        reinterpret_cast<FieldClass150220*>(node)->func_001E6D00();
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
extern "C" s32 func_0023E0C0(void* object, const FieldVec4A* center, const FieldVec4A* direction, const FieldVec4A* origin,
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
extern "C" void func_0023E1B0(void* object, const FieldVec4A* const* points, FieldVec4A* closest)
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
void func_0023E2A0(const void* plane, const void* origin, const void* direction, void* output)
{
    vu0_intersect_plane(plane, origin, direction, output);
}

/**
 * @brief Compute the plane through a triangle.
 * @param triangle Three 16-byte aligned points.
 * @param plane 16-byte aligned destination: unit normal in x, y and z, distance in w.
 */
void func_0023E2F0(const FieldVec4A* triangle, FieldVec4A* plane)
{
    vu0_triangle_plane(&triangle[0], &triangle[1], &triangle[2], plane);
}

/**
 * @brief Compute the ground plane under a point from the ground heights at three nearby points.
 * @param owner Requesting object; unused.
 * @param position Point to sample around.
 * @param plane Receives the ground plane.
 */
extern "C" void func_0023E3D0(void* owner, const FieldVec4A* position, FieldVec4A* plane)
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

    if (func_00259170(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), &triangle[0], &height))
    {
        triangle[0].y = height;
    }

    if (func_00259170(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), &triangle[1], &height))
    {
        triangle[1].y = height;
    }

    if (func_00259170(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), &triangle[2], &height))
    {
        triangle[2].y = height;
    }

    func_0023E2F0(triangle, plane);
}

/**
 * @brief Find a free contact record, unless an active one is within 2.5 of the point.
 * @param body Body with the contact table.
 * @param point Point to test, or null to skip the distance check.
 * @return First inactive record, or null when a contact is too close or none is free.
 */
extern "C" FieldContact* func_0023E4E0(FieldClass153330* body, const FieldVec4A* point)
{
    FieldContact* records = body->contacts->records;

    if (point)
    {
        for (s32 i = 0; i < 8; i++)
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

    for (s32 i = 0; i < 8; i++)
    {
        if (!records[i].active)
        {
            return &records[i];
        }
    }

    return 0;
}

/**
 * @brief Apply a force to the body at an offset from its centre, against a surface normal.
 * @param body Body to push.
 * @param force Force to apply.
 * @param offset Offset from the body's centre.
 * @param normal Surface normal.
 * @param amount Extra amount.
 */
extern "C" void func_0023EAE0(FieldClass153330* body, const FieldVec4B* force, const FieldVec4B* offset,
                              const FieldVec4B* normal, float amount);

/** Vector of the last shape hit. */
extern "C" FieldVec4A D_32B500;

/** Position of the last shape hit. */
extern "C" FieldVec4A D_32B510;

/** @brief Dot product of the first three components of two vectors. */
static inline float dot3(const void* left, const void* right)
{
    FieldVec4A result;
    vu0_dot_xyz(&result, left, right);
    return result.x;
}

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
 * @param body Body with the contact table.
 * @param contact Free contact record.
 * @param point Point on the first sphere's surface facing the second.
 * @param normal Unit direction from the second sphere's centre to the first's.
 * @param offset From the first point to the far side of the second sphere.
 * @return Nonzero when the contact was recorded.
 */
extern "C" s32 func_0023E610(FieldClass153330* body, FieldContact* contact, const FieldVec4A* point,
                             const FieldVec4A* normal, const FieldVec4A* offset)
{
    FieldVec4B velocity;
    FieldVec4B arm(*reinterpret_cast<const FieldVec4B*>(point));

    arm -= reinterpret_cast<const FieldVec4B&>(body->unk44c[0x14]);
    vu0_cross_xyz(&velocity, &body->unk320, &arm);
    velocity.w = 1.0f;
    // TODO: Nothing reads friction, but the game still loads its 0.9; only a second dead assignment keeps the load.
    float friction = 0.9f;
    velocity = reinterpret_cast<const FieldVec4B&>(body->unk300) + velocity;
    FieldVec4B relative(velocity);
    float approach = dot3(normal, &relative);

    if (approach > 0.0f)
    {
        return 0;
    }

    float scale = length_squared3(normal) / body->unk4ac;
    FieldVec4B turn;
    vu0_cross_xyz(&turn, &arm, normal);
    turn.w = 1.0f;
    func_00433730(body->unk350 + 0x40, &turn, &turn);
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
        func_0023EAE0(body, &impulse, &arm, reinterpret_cast<const FieldVec4B*>(normal), body->unk4a8);
        contact->position = *point;
        contact->unk10.set(*reinterpret_cast<const FieldVec4B*>(offset));
        contact->unk24 = 1;
        contact->unk20 = 0;
        contact->active = 1;
        body->func_0023D3C0(0);
        return 0;
    }

    if (length3(&velocity) == 0.0f)
    {
        return 0;
    }

    impulse.x *= -1.0f;
    impulse.y *= -1.0f;
    impulse.z *= -1.0f;
    reinterpret_cast<FieldVec4B&>(D_32B500).set(impulse);
    reinterpret_cast<FieldVec4B&>(D_32B510).set(*reinterpret_cast<const FieldVec4B*>(point));
    return 1;
}

/**
 * @brief Project a vector onto a plane and scale it to length -amount * scale against the vector; a vector along
 * the normal leaves the normalized (x, y, z, 1) scaled by the same factor instead.
 * @param object Unused.
 * @param vector Vector to project.
 * @param normal Plane normal.
 * @param scale Scale factor.
 * @param output Receives the scaled projection.
 * @param amount Length before scaling.
 */
extern "C" void func_0023E9E0(void* object, const FieldVec4A* vector, const FieldVec4A* normal, float scale,
                              FieldVec4A* output, float amount)
{
    FieldVec4A length_squared;
    float length;
    float factor;

    vu0_plane_tangent(vector, normal, output, &length_squared);
    length = length_squared.x;

    if (length > 0.0f)
    {
        factor = ee_sqrt(length);
        factor = -amount * scale / factor;
        output->x *= factor;
        output->y *= factor;
        output->z *= factor;
    }
    else
    {
        output->w = 1.0f;
        func_004CF640(&output->x);
        float unit_factor = -amount * scale;
        output->x *= unit_factor;
        output->y *= unit_factor;
        output->z *= unit_factor;
    }
}

/**
 * @brief Apply a force to the body at an offset from its centre, against a surface normal: four Runge-Kutta steps
 * of the momentum change at the offset point, each limited against the normal, then the weighted sums added to the
 * linear and angular momentum and the velocities rederived.
 * @param body Body to push.
 * @param force Force to apply.
 * @param offset Offset from the body's centre.
 * @param normal Surface normal.
 * @param amount Extra amount.
 */
extern "C" void func_0023EAE0(FieldClass153330* body, const FieldVec4B* force, const FieldVec4B* offset,
                              const FieldVec4B* normal, float amount)
{
    float magnitude = length3(force);
    float inverse_mass = 1.0f / body->unk4ac;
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

    vu0_load_rigid_step(force, offset, &weights, &body->unk2f0, &body->unk310, &half);
    vu0_rigid_point_velocity(&body->unk320, &change1);
    func_0023E9E0(body, &change1, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change1, amount);
    vu0_rigid_first_torque(&change1, &torque1);
    vu0_rigid_half_angular(&torque2);
    func_00433730(body->unk350 + 0x40, &torque2, &torque2);
    vu0_rigid_half_velocity(&torque2, &change1, &change2);
    func_0023E9E0(body, &change2, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change2, amount);
    vu0_rigid_torque(&change2, &torque2);
    vu0_rigid_half_angular(&torque3);
    func_00433730(body->unk350 + 0x40, &torque3, &torque3);
    vu0_rigid_half_velocity(&torque3, &change2, &change3);
    func_0023E9E0(body, &change3, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change3, amount);
    vu0_rigid_torque(&change3, &torque3);
    vu0_rigid_full_angular(&torque4);
    func_00433730(body->unk350 + 0x40, &torque4, &torque4);
    vu0_rigid_full_velocity(&torque4, &change3, &change4);
    func_0023E9E0(body, &change4, reinterpret_cast<const FieldVec4A*>(normal), magnitude, &change4, amount);
    vu0_rigid_torque(&change4, &torque4);
    field_copy_vector(&weights, FieldVec4B(1.0f / 6.0f, 1.0f / 6.0f, 1.0f / 6.0f, 1.0f / 6.0f));
    vu0_load_rigid_steps_weighted(&change1, &change2, &change3, &change4, &body->unk330, &body->unk2f0, &weights);
    vu0_apply_rigid_steps(&body->unk330, &body->unk2f0);
    vu0_load_rigid_steps(&torque1, &torque2, &torque3, &torque4, &body->unk340, &body->unk310);
    vu0_apply_rigid_steps(&body->unk340, &body->unk310);
    func_00433730(body->unk350 + 0x40, &body->unk310, &body->unk320);
    float inverse = 1.0f / body->unk4ac;
    body->unk300.x = body->unk2f0.x * inverse;
    body->unk300.y = body->unk2f0.y * inverse;
    body->unk300.z = body->unk2f0.z * inverse;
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
 * @return The state: 2 after a step averaged the contact vectors, bit 0 when the header holds a contact normal.
 */
static inline s32 contact_state(const FieldContactTable* table)
{
    return reinterpret_cast<const s32*>(&table->unk00)[3];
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
static inline bool vector_points_against(const FieldVec4A* direction, const FieldVec4A* normal)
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
 * @return Whether the body is held: bit 6 at 0x4B5, contact state 2, or a contact normal the push points against.
 */
static inline bool body_is_held(FieldClass153330* body, const FieldVec4A* direction)
{
    if (body->unk4b5_6)
    {
        return true;
    }

    if (contact_state(body->contacts) & 2)
    {
        return true;
    }

    if (!direction)
    {
        return contact_state_test(body->contacts, 1);
    }

    if (!(contact_state(body->contacts) & 1))
    {
        return false;
    }

    if (body->contacts->unk00.x == 0.0f && body->contacts->unk00.y == 0.0f && body->contacts->unk00.z == 0.0f)
    {
        return false;
    }

    return vector_points_against(direction, &body->contacts->unk00);
}

/**
 * @brief Move the body's contact vectors by a delta unless it is held, and pass the move on to the bodies it touches.
 * @param body Body to move.
 * @param delta Movement to add.
 * @param exclude Body that started the move; it is not visited again.
 */
extern "C" void func_0023EF20(FieldClass153330* body, const FieldVec4B* delta, void* exclude)
{
    if (body->unk4b5_7 || !body->contacts)
    {
        return;
    }

    body->unk4b5_7 = 1;
    FieldContact* records = body->contacts->records;

    if (body_is_held(body, 0))
    {
        for (s32 i = 0; i < 8; i++)
        {
            FieldContact* contact = &records[i];

            if (contact->active)
            {
                FieldClass153330* other = reinterpret_cast<FieldClass153330*>(contact->unk20);

                if (other && exclude != other)
                {
                    func_0023EF20(other, delta, exclude);
                }
            }
        }
    }
    else
    {
        for (s32 i = 0; i < 8; i++)
        {
            FieldContact* contact = &records[i];

            if (contact->active)
            {
                add_vector3(&contact->unk10, &contact->unk10, delta);
                FieldClass153330* other = reinterpret_cast<FieldClass153330*>(contact->unk20);

                if (other && exclude != other)
                {
                    func_0023EF20(other, delta, exclude);
                }
            }
        }
    }

    body->unk4b5_7 = 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_0023F1E0);

/**
 * @brief Record a contact against a target.
 * @param body Body with the contact table.
 * @param contact Free contact slot.
 * @param target Target the contact is against.
 * @param point Contact point.
 * @param normal Contact normal.
 * @param offset Offset to the other surface.
 * @return Nonzero when the contact was recorded.
 */
extern "C" s32 func_0023F1E0(FieldClass153330* body, FieldContact* contact, void* target, const FieldVec4A* point,
                             const FieldVec4A* normal, const FieldVec4A* offset);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_0023FBC0);

/**
 * @brief Push each corner of a kind-0 shape that sank below the ground back out along the ground's normal.
 * @param body Body owning the shape.
 * @param shape Shape to handle.
 */
extern "C" void func_0023FE70(FieldClass153330* body, FieldClass150220* shape)
{
    FieldClass150250* box = static_cast<FieldClass150250*>(shape);

    for (s32 i = 0; i < 8; i++)
    {
        FieldContact* contact;
        const FieldVec4A* point = &box->unkb0[i];
        contact = func_0023E4E0(body, point);
        float height;

        if (contact &&
            func_00259170(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), point, &height) &&
            height <= point->y)
        {
            FieldVec4A plane;
            FieldVec4A offset;
            FieldVec4A ground(point->x, height, point->z, 1.0f);
            func_0023E3D0(body, &ground, &plane);
            offset = plane;
            offset.w = 1.0f;
            func_004CF640(&offset.x);
            float depth = point->y - height;
            offset.x *= depth;
            offset.y *= depth;
            offset.z *= depth;
            offset.w = 1.0f;

            if (func_0023F1E0(body, contact, 0, point, &plane, &offset))
            {
                contact->unk24 = 2;
            }
        }
    }
}

/**
 * @brief Handle a kind-1 shape after it moves.
 * @param body Body owning the shape.
 * @param shape Shape to handle.
 */
extern "C" void func_0023FBC0(FieldClass153330* body, FieldClass150220* shape);

/**
 * @brief Transform every attached shape by the body's matrix, then run its kind's handler.
 * @param body Body owning the shapes.
 */
extern "C" void func_00240000(FieldClass153330* body)
{
    if (body->unk4b6_1)
    {
        return;
    }

    LibListSentinel* node = &body->unk3d0.sentinel;

    for (;;)
    {
        node = node->next;

        if (&body->unk3d0.sentinel == node)
        {
            break;
        }

        FieldClass150220* shape = reinterpret_cast<FieldClass150220*>(node);
        shape->func_001E73D0(*reinterpret_cast<const FieldMatrix44**>(body->unk4a0));

        switch (shape->unk14[0])
        {
        case 0:
            func_0023FE70(body, shape);
            break;
        case 1:
            func_0023FBC0(body, shape);
            break;
        }
    }
}

/**
 * @brief Record a contact between two spheres of a body.
 * @param body Body with the contact table.
 * @param contact Free contact record.
 * @param point Point on the first sphere's surface facing the second.
 * @param normal Unit direction from the second sphere's centre to the first's.
 * @param offset From the first point to the far side of the second sphere.
 * @return Nonzero when the contact was recorded.
 */
extern "C" s32 func_0023E610(FieldClass153330* body, FieldContact* contact, const FieldVec4A* point,
                             const FieldVec4A* normal, const FieldVec4A* offset);

/**
 * @brief Record a contact between two spheres of a body along the line through their centres.
 * @param body Body with the contact table.
 * @param first First sphere.
 * @param second Second sphere.
 * @return One when a contact was recorded, zero when none is free or close enough to an existing one.
 */
extern "C" s32 func_002400C0(FieldClass153330* body, FieldClass1501F0* first, FieldClass1501F0* second)
{
    const FieldVec4A* first_centre = &first->unk1d0;
    const FieldVec4A* second_centre = &second->unk1d0;
    FieldVec4A normal;
    normal.x = first_centre->x - second_centre->x;
    normal.y = first_centre->y - second_centre->y;
    normal.z = first_centre->z - second_centre->z;
    normal.w = 1.0f;
    func_004CF640(&normal.x);
    FieldVec4A point;
    vu0_add_scaled_xyz(&point, &normal, first_centre, -first->unk1e0);
    FieldContact* contact = func_0023E4E0(body, &point);

    if (!contact)
    {
        return 0;
    }

    FieldVec4A offset;
    vu0_add_scaled_xyz(&offset, &normal, second_centre, second->unk1e0);
    offset.x = offset.x - point.x;
    offset.y -= point.y;
    offset.z -= point.z;
    // TODO: The self-assignment keeps the game's reload and store of w; probably an element-wise vector copy originally.
    offset.w = offset.w;

    if (func_0023E610(body, contact, &point, &normal, &offset))
    {
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00240240);

/**
 * @brief Record a contact against a target between two spheres of a body along the line through their centres.
 * @param body Body with the contact table.
 * @param first First sphere.
 * @param second Second sphere.
 * @param unused3 Not used.
 * @param unused4 Not used.
 * @param target Target passed on with the contact.
 * @return One when a contact was recorded, zero when none is free or close enough to an existing one.
 */
extern "C" s32 func_00240B20(FieldClass153330* body, FieldClass1501F0* first, FieldClass1501F0* second, void* unused3,
                             void* unused4, void* target)
{
    const FieldVec4A* first_centre = &first->unk1d0;
    const FieldVec4A* second_centre = &second->unk1d0;
    FieldVec4A normal;
    normal.x = first_centre->x - second_centre->x;
    normal.y = first_centre->y - second_centre->y;
    normal.z = first_centre->z - second_centre->z;
    normal.w = 1.0f;
    func_004CF640(&normal.x);
    FieldVec4A point;
    vu0_add_scaled_xyz(&point, &normal, first_centre, -first->unk1e0);
    FieldContact* contact = func_0023E4E0(body, &point);

    if (!contact)
    {
        return 0;
    }

    FieldVec4A offset;
    vu0_add_scaled_xyz(&offset, &normal, second_centre, second->unk1e0);
    offset.x = offset.x - point.x;
    offset.y -= point.y;
    offset.z -= point.z;
    // TODO: The self-assignment keeps the game's reload and store of w; probably an element-wise vector copy originally.
    offset.w = offset.w;

    if (func_0023F1E0(body, contact, target, &point, &normal, &offset))
    {
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00240CB0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_002416D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00242080);

/**
 * @brief Project a triangle onto an axis.
 * @param object Unused.
 * @param axis Axis to project onto.
 * @param vertices The triangle's three vertices.
 * @param min Receives the smallest projection.
 * @param max Receives the largest projection.
 */
void func_00243AB0(void* object, const FieldVec4A* axis, const FieldVec4A* const* vertices, float* min, float* max)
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
extern "C" s32 func_00243B30(void* object, const FieldVec4A* const* first, const FieldVec4A* const* second)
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
    func_00243AB0(object, &first_normal, second, &second_min, &second_max);

    if (first_distance.x < second_min || !(first_distance.x <= second_max))
    {
        return 0;
    }

    vu0_triangle_b_setup(second, &second_normal);
    vu0_store_vf30(&lengths);

    if (!(lengths.x < 1e-6f * lengths.y))
    {
        vu0_triangle_b_distance(&second_distance);
        func_00243AB0(object, &second_normal, first, &first_min, &first_max);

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
                func_00243AB0(object, &edge_axis, first, &first_min, &first_max);
                func_00243AB0(object, &edge_axis, second, &second_min, &second_max);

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
            func_00243AB0(object, &first_axis, first, &first_min, &first_max);
            func_00243AB0(object, &first_axis, second, &second_min, &second_max);

            if (first_max < second_min || second_max < first_min)
            {
                return 0;
            }
        }

        for (s32 i = 0; i < 3; i++)
        {
            vu0_select_b_edge_vf30(i);
            vu0_store_b_normal_cross(&second_axis);
            func_00243AB0(object, &second_axis, first, &first_min, &first_max);
            func_00243AB0(object, &second_axis, second, &second_min, &second_max);

            if (first_max < second_min || second_max < first_min)
            {
                return 0;
            }
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00243FD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_002447E0);

struct FieldOwner291130;

/**
 * @brief Test the first flag of the owner's held target.
 * @param object Receiver whose first word is the owner.
 * @return One when the target exists and its state's first flag is set.
 */
extern "C" s32 func_00291130(FieldOwner291130** object);

/**
 * @brief Collide a body with one shape, without a second body.
 * @param body Body to update.
 * @param shape Shape to test against.
 * @param owner The body's own shape record.
 * @return Nonzero when the shapes touched.
 */
extern "C" s32 func_00243FD0(FieldClass153330* body, FieldShapeOwner18* shape, void* owner);

/**
 * @brief Knock the actor back: store the target and duration, reset its state and motion, and play the hit sound.
 * @param actor Actor to knock back.
 * @param position Knock-back target.
 * @param duration Knock-back duration.
 */
extern "C" void func_002201B0(FieldClass152350* actor, const FieldVec4A* position, float duration);

/** Nonzero while hits on the current object are ignored. */
extern "C" u8 D_001B6440;

/**
 * @brief Test the widget's state byte at offset 0x4C.
 * @param widget Widget to test.
 * @return Whether the byte is positive.
 */
static inline bool field_widget_active(const FieldClass1504F0* widget)
{
    if (widget->unk4c > 0)
    {
        return true;
    }

    return false;
}

/**
 * @brief Return the vector of the last shape hit.
 * @return D_32B500.
 */
static inline const FieldVec4A& shape_hit_vector()
{
    return D_32B500;
}

/**
 * @brief Collide the body with the current object's shape resource; on a hit, knock the object back and start a
 * FieldClass155540 effect at the hit.
 * @param body Body to update.
 */
extern "C" void func_00245360(FieldClass153330* body)
{
    FieldClass1504F0* widget = D_001B6428;

    if (g_field_context_ref->context->unkde_2 || body->unk4b6_0 ||
        !func_00291130(reinterpret_cast<FieldOwner291130**>(g_field_context_ref)) ||
        ((!widget || (widget && !field_widget_active(widget))) && g_field_context_ref->context->unk38->unk4c8_0))
    {
        return;
    }

    FieldClass152350* player = static_cast<FieldClass152350*>(g_field_context_ref->context->unk18);
    FieldClass151640* shapes = reinterpret_cast<FieldClass151640*>(static_cast<FieldClass152430*>(player)->unkA8);

    if (!shapes)
    {
        return;
    }

    FieldClass1515D0* resource = shapes->func_001DDCD0();

    if (!resource)
    {
        return;
    }

    D_001B656C = reinterpret_cast<FieldShapeData10*>(resource->unk00)->unk0c;
    D_001B6570 = (*reinterpret_cast<FieldShapeData10**>(body->unk44c))->unk0c;

    if (!func_00243FD0(body, reinterpret_cast<FieldShapeOwner18*>(resource->unk00 + 1), body->unk448))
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
    func_002201B0(player, &push, 60.0f);
    FieldClass155540* loader = new (0) FieldClass155540;
    push = shape_hit_vector();
    push.w = 1.0f;
    func_004CF640(&push.x);

    if (func_00278760(loader, 1, &D_32B510, &push, 150.0f))
    {
        g_update_list->append_node(loader, -1);
    }
}

/**
 * @brief Collide a body with one shape.
 * @param body Body to update.
 * @param shape Shape to test against.
 * @param owner The body's own shape record.
 * @param other Body that owns the shape, or null for the field's own shapes.
 */
extern "C" void func_002447E0(FieldClass153330* body, FieldShapeOwner18* shape, void* owner, FieldClass153330* other);

/**
 * @brief Collide the body with the shapes of the other active bodies in the field's object list.
 *
 * A body with bit 5 set first meets only the others with that bit, then, in a second pass, the others without it.
 * @param body Body to update.
 */
extern "C" void func_00245650(FieldClass153330* body)
{
    if (body->unk4b6_3)
    {
        return;
    }

    D_001B6570 = (*reinterpret_cast<FieldShapeData10**>(body->unk44c))->unk0c;
    FieldClass150060* head = (FieldClass150060*)g_field_context_ref->context->unk04;
    FieldClass150060* current = head;

    while (true)
    {
        current = current->unk08;

        if (head == current)
        {
            break;
        }

        FieldClass153330* other = static_cast<FieldClass153330*>(static_cast<FieldClass150F90*>(current));

        if (!(other->unk78 & 0x400))
        {
            continue;
        }

        if (other == body || other->unk4b5_3 || other->unk4b6_3)
        {
            continue;
        }

        if (other->unk4b5_0 && body->unk4b5_5 && other->unk4b5_5)
        {
            continue;
        }

        if (body->unk4b5_5 && !other->unk4b5_5)
        {
            continue;
        }

        FieldShapeOwner18* shape = static_cast<FieldShapeOwner18*>(other->unk448);

        if (!shape)
        {
            continue;
        }

        D_001B656C = (*reinterpret_cast<FieldShapeData10**>(other->unk44c))->unk0c;
        func_002447E0(body, shape, body->unk448, other);
    }

    if (!body->unk4b5_5)
    {
        return;
    }

    current = head;

    while (true)
    {
        current = current->unk08;

        if (head == current)
        {
            break;
        }

        FieldClass153330* other = static_cast<FieldClass153330*>(static_cast<FieldClass150F90*>(current));

        if (!(other->unk78 & 0x400))
        {
            continue;
        }

        if (other == body || other->unk4b5_3 || other->unk4b6_3)
        {
            continue;
        }

        if (other->unk4b5_0 && body->unk4b5_5 && other->unk4b5_5)
        {
            continue;
        }

        if (other->unk4b5_5)
        {
            continue;
        }

        FieldShapeOwner18* shape = static_cast<FieldShapeOwner18*>(other->unk448);

        if (!shape)
        {
            continue;
        }

        D_001B656C = (*reinterpret_cast<FieldShapeData10**>(other->unk44c))->unk0c;
        func_002447E0(body, shape, body->unk448, other);
    }
}

/**
 * @brief Sum the body's shape volumes lying above a level, each scaled by the fraction of its height above it.
 * @param body Body owning the shapes.
 * @param level Height to measure from.
 * @return The summed volume.
 */
extern "C" float func_00245860(FieldClass153330* body, float level)
{
    float volume = 0.0f;
    LibListSentinel* node = &body->unk3d0.sentinel;

    for (;;)
    {
        node = node->next;

        if (list_at_end(&body->unk3d0.sentinel, node))
        {
            break;
        }

        FieldClass150220* shape = reinterpret_cast<FieldClass150220*>(node);
        float depth = -3.4028235e38f;
        // TODO: One pointer serves the box corners and the sphere's extent; with separate locals the sphere's
        // lands in v0 instead of a3.
        const FieldVec4A* data;

        switch (shape->unk14[0])
        {
        case 0:
        {
            FieldClass150250* box = static_cast<FieldClass150250*>(shape);
            data = box->unkb0;

            for (s32 i = 0; i < 8; i++)
            {
                depth = ee_max(data[i].y, depth);
            }

            if (depth <= level)
            {
                break;
            }

            depth = (depth - level) / (2.0f * (depth - box->unk1a0.y));

            if (!(depth <= 1.0f))
            {
                depth = 1.0f;
            }

            FieldVec4B size = reinterpret_cast<const FieldVec4B&>(*box->unk18);
            size *= 2.0f;
            volume += depth * (size.z * (size.x * size.y));
            break;
        }
        case 1:
        {
            FieldClass1501F0* sphere = static_cast<FieldClass1501F0*>(shape);
            float radius = sphere->unk1e0;
            depth = sphere->unk1d0.y + radius;

            if (depth <= level)
            {
                break;
            }

            depth = (depth - level) / (2.0f * radius);

            if (!(depth <= 1.0f))
            {
                depth = 1.0f;
            }

            data = reinterpret_cast<const FieldVec4A*>(sphere->unk18);
            float size = data->x;
            volume += depth * (4.1887903f * (size * (size * size)));
            break;
        }
        }
    }

    return volume;
}

/**
 * @brief Push the body with a surface grid: the cell value at its position, scaled by half the sampled height over
 * the body's rate, applied at the position's offset from the body.
 * @param body Body to push.
 * @param position Position to sample.
 * @param grid Surface grid.
 */
extern "C" void func_00245A20(FieldClass153330* body, const FieldVec4A* position, LibClass174C20* grid)
{
    float depth;
    FieldVec4B value;
    FieldVec4B offset;
    FieldVec4B force;
    float height = func_00451E30(grid, reinterpret_cast<const LibVector4*>(position), &depth, &value);

    offset = *reinterpret_cast<const FieldVec4B*>(position) - reinterpret_cast<const FieldVec4B&>(body->unk44c[0x14]);
    force = value * (0.5f * height / body->unk4a4);

    func_0023EAE0(body, &force, &offset, &value, 0.0f);
}

extern "C" u8 D_001B6288;

extern "C" u8 D_001B628C;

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
 * @param body Body to float.
 */
extern "C" void func_00245B20(FieldClass153330* body)
{
    FieldNameRecord24BE00* flags = static_cast<FieldNameRecord24BE00*>(body->unk448);
    u8 first = flags->unk08;
    u8 second = flags->unk09;
    flags->unk08 = 1;
    FieldNameRecord24BE00* other = static_cast<FieldNameRecord24BE00*>(body->unk448);
    other->unk09 = 1;
    D_001B6288 = 0xFF;
    D_001B628C = 0xFF;
    float level;
    FieldClass1515B0* water = func_0020CB70(
        reinterpret_cast<FieldClass151640*>(
            static_cast<FieldClass152430*>(g_field_context_ref->context->unk08->current_object)->unkA8),
        static_cast<FieldShapeOwner18*>(body->unk448), *reinterpret_cast<FieldShapeData10**>(body->unk44c), &level);

    if (water)
    {
        float volume = func_00245860(body, level);
        float lift = -volume * body->unk4a4;
        FieldVec4B force(0.0f, 0.9f * lift, 0.0f, 1.0f);
        FieldVec4B normal(0.0f, -1.0f, 0.0f, 1.0f);
        LibClass174C20* grid = reinterpret_cast<LibClass174C20*>(static_cast<FieldClass1515E0*>(water)->unk20);
        LibListSentinel* node = &body->unk3d0.sentinel;

        for (;;)
        {
            node = node->next;

            if (list_at_end(&body->unk3d0.sentinel, node))
            {
                break;
            }

            FieldClass150220* shape = reinterpret_cast<FieldClass150220*>(node);
            shape->func_001E73D0(*reinterpret_cast<const FieldMatrix44**>(body->unk4a0));

            switch (shape->unk14[0])
            {
            case 0:
            {
                FieldClass150250* box = static_cast<FieldClass150250*>(shape);
                const FieldVec4A* corners = box->unkb0;
                s32 count = 20;
                FieldVec4B sum;
                scale_vector3(&sum, reinterpret_cast<const FieldVec4B*>(&box->unk1a0), 20.0f);

                for (s32 i = 0; i < 8; i++)
                {
                    if (corners[i].y <= level)
                    {
                        continue;
                    }

                    count++;
                    add_vector3(&sum, &sum, reinterpret_cast<const FieldVec4B*>(&corners[i]));
                    FieldVec4B velocity;
                    func_00246B50(reinterpret_cast<const FieldRigidBody246B50*>(body),
                                  reinterpret_cast<const LibVector4*>(&corners[i]),
                                  reinterpret_cast<LibVector4*>(&velocity));

                    if (grid)
                    {
                        if (body->unk4b0 < 2.0f)
                        {
                            func_00452270(grid, reinterpret_cast<const LibVector4*>(corners + i), length3(&velocity));
                        }

                        func_00245A20(body, corners + i, grid);
                    }

                    if ((corners[i].y - level < 5.0f || !body->unk4b5_4) && !(velocity.y <= 0.0f))
                    {
                        FieldVec4A point = corners[i];
                        point.y = level;
                        scale_vector3(&velocity, &velocity, body->unk4a4);
                        body->func_0023D3A0(&point, reinterpret_cast<const FieldVec4A*>(&velocity),
                                            body->unk70 | (i << 16) | 0x80000000);
                    }

                    if (body->unk4b0 < 15.0f)
                    {
                        body->func_0023D3B0(corners + i, level);
                    }
                }

                sum = sum * (1.0f / count) - reinterpret_cast<const FieldVec4B&>(body->unk44c[0x14]);
                func_0023EAE0(body, &force, &sum, &normal, 0.0f);
                break;
            }
            case 1:
            {
                FieldClass1501F0* sphere = static_cast<FieldClass1501F0*>(shape);
                const FieldVec4A* centre = &sphere->unk1d0;
                float radius = sphere->unk1e0;
                float top = sphere->unk1d0.y + radius;

                if (top <= level)
                {
                    break;
                }

                FieldVec4B offset(0.0f, radius, 0.0f, 1.0f);
                func_0023EAE0(body, &force, &offset, &normal, 0.0f);

                if (grid)
                {
                    if (body->unk4b0 < 4.0f)
                    {
                        FieldVec4A peak = *centre;
                        peak.y = top;
                        FieldVec4B velocity;
                        func_00246B50(reinterpret_cast<const FieldRigidBody246B50*>(body),
                                      reinterpret_cast<const LibVector4*>(&peak),
                                      reinterpret_cast<LibVector4*>(&velocity));
                        func_00452270(grid, reinterpret_cast<const LibVector4*>(&peak), length3(&velocity));
                    }

                    func_00245A20(body, centre, grid);
                }

                if (!body->unk4b5_4)
                {
                    FieldVec4A point = *centre;
                    point.y = level;
                    float size = sphere->unk1e0;
                    point.x += 0.5f * size;
                    FieldVec4B velocity;
                    func_00246B50(reinterpret_cast<const FieldRigidBody246B50*>(body),
                                  reinterpret_cast<const LibVector4*>(&point),
                                  reinterpret_cast<LibVector4*>(&velocity));
                    scale_vector3(&velocity, &velocity, body->unk4a4);
                    u32 id = body->unk70 | 0x80000000;
                    body->func_0023D3A0(&point, reinterpret_cast<const FieldVec4A*>(&velocity), id);
                    point.x -= sphere->unk1e0;
                    body->func_0023D3A0(&point, reinterpret_cast<const FieldVec4A*>(&velocity), id);
                }

                if (body->unk4b0 < 15.0f)
                {
                    FieldVec4A point = *centre;
                    point.y += sphere->unk1e0;
                    float size = sphere->unk1e0;
                    point.x += 0.5f * size;
                    body->func_0023D3B0(&point, level);
                    point.x -= sphere->unk1e0;
                    body->func_0023D3B0(&point, level);
                }

                break;
            }
            }
        }

        body->unk4b4 |= 0x10;
        body->unk4b5_4 = true;
        float ticks = g_frame_ticks;
        body->unk4b0 += ticks;
    }
    else
    {
        body->unk4b5_4 = false;
        body->unk4b0 = 0.0f;
    }

    static_cast<FieldNameRecord24BE00*>(body->unk448)->unk08 = first;
    static_cast<FieldNameRecord24BE00*>(body->unk448)->unk09 = second;
}

/**
 * @brief Collide the body against the current object's map shapes: the shape resource first, then every listed shape
 * node, with the body's shape flags forced on for the pass.
 * @param body Body to collide.
 */
extern "C" void func_00246230(FieldClass153330* body)
{
    if (body->unk4b6_2)
    {
        return;
    }

    FieldClass151640* shapes;
    FieldClass151620* node;
    u8 first;
    u8 second;
    FieldNameRecord24BE00* flags = static_cast<FieldNameRecord24BE00*>(body->unk448);
    first = flags->unk08;
    FieldClass150F90* current = g_field_context_ref->context->unk08->current_object;
    second = flags->unk09;

    if (!current)
    {
        return;
    }

    flags->unk08 = 1;
    static_cast<FieldNameRecord24BE00*>(body->unk448)->unk09 = 1;
    D_001B6288 = 1;
    D_001B628C = 0xFF;
    shapes = reinterpret_cast<FieldClass151640*>(static_cast<FieldClass152430*>(current)->unkA8);

    if (shapes)
    {
        FieldClass1515D0* resource = shapes->func_001DDCD0();
        D_001B656C = reinterpret_cast<FieldShapeData10*>(resource->unk00)->unk0c;
        D_001B6570 = (*reinterpret_cast<FieldShapeData10**>(body->unk44c))->unk0c;
        func_002447E0(body, reinterpret_cast<FieldShapeOwner18*>(resource->unk00 + 1),
                      body->unk448, 0);
        node = reinterpret_cast<FieldClass151620*>(&static_cast<FieldClass1502A0&>(*shapes));

        for (;;)
        {
            node = static_cast<FieldClass151620*>(node->unk08);

            if (reinterpret_cast<FieldClass151620*>(&static_cast<FieldClass1502A0&>(*shapes)) == node)
            {
                break;
            }

            D_001B656C = &node->record;
            func_002447E0(body, &node->shape, body->unk448, 0);
        }
    }

    static_cast<FieldNameRecord24BE00*>(body->unk448)->unk08 = first;
    static_cast<FieldNameRecord24BE00*>(body->unk448)->unk09 = second;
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
    contact->unk10 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    contact->unk20 = 0;
    contact->unk24 = 0;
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
 * @brief Copy a vector through a pointer to it.
 * @param out Destination.
 * @param value Vector to copy.
 */
static inline void copy_vector(FieldVec4A* out, const FieldVec4A* value)
{
    *out = *value;
}

/**
 * @brief Average the active contacts into the body's position, clear them, record this step's motion and put the
 *        body to sleep once the recorded motion has stayed small and nonzero for every kept step.
 * @param body Body to update.
 */
extern "C" void func_00246360(FieldClass153330* body)
{
    if (!body->unk4b5_0 && body->func_00204420() && body->unk4a4 != 0.0f)
    {
        FieldContact* records = body->contacts->records;
        s32 count = 0;
        FieldVec4B sum(0.0f, 0.0f, 0.0f, 1.0f);

        for (s32 i = 0; i < 8; i++)
        {
            FieldContact* contact = &records[i];

            if (contact->active)
            {
                count++;
                u8 kind = contact->unk24;
                body->unk4b4 |= kind;
                const FieldVec4B* value = &contact->unk10;
                add_vector3(&sum, &sum, value);
            }
        }

        if (count)
        {
            vu0_add_scaled_xyz(&body->unk20, &sum, &body->unk20, 1.0f / count);
        }

        for (s32 i = 0; i < 8; i++)
        {
            FieldContact* contact = &records[i];

            if (contact_active(contact))
            {
                reset_contact(contact);
            }
        }

        FieldMotionSample* samples = reinterpret_cast<FieldMotionSample*>(body->contacts->unk10);

        for (s32 i = 14; i >= 0; i--)
        {
            samples[i + 1] = samples[i];
        }

        samples[0].spin = length3(&body->unk330) / body->unk4ac;
        samples[0].speed = length3(&body->unk320);
        FieldVec4B movement;
        subtract_vector3(&movement, reinterpret_cast<const FieldVec4B*>(body->unk44c + 0x14),
                         reinterpret_cast<const FieldVec4B*>(body->unk468 + 8));
        samples[0].movement = length3(&movement);

        s32 flags = body->unk4b4;
        bool settled = true;
        float spin_limit;
        float speed_limit;
        float movement_limit;

        if (flags & 0x10)
        {
            spin_limit = 24.0f;
            speed_limit = 0.075f;
            movement_limit = 0.225f;
        }
        else if (flags & 2)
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

        for (s32 i = 0; i < 16; i++)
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
            for (s32 i = 0; i < 16; i++)
            {
                samples[i].spin = 0.0f;
                samples[i].speed = 0.0f;
                samples[i].movement = 0.0f;
            }

            body->unk4b5_0 = 1;
            body->unk4b5_1 = 0;
            // TODO: The game reads each reset value back through a register holding its stack address, which only
            // copying through the temporary's address gives.
            copy_vector(&body->unk2f0, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
            copy_vector(&body->unk310, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
            copy_vector(&body->unk300, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
            copy_vector(&body->unk320, &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));
            copy_vector(&body->contacts->unk00, &FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        }
    }

    func_00204FC0(body);
}

/**
 * @brief Step the body's motion.
 * @param body Body to step.
 */
extern "C" void func_00245360(FieldClass153330* body);

/**
 * @brief Resolve the body's contacts after a step.
 * @param body Body to update.
 */
extern "C" void func_00245650(FieldClass153330* body);

/**
 * @brief While the body has a time step and is active, select the default shape layers; unless the body is frozen,
 * step the body and mark it stepped.
 */
void FieldClass153330::func_001DE3C0()
{
    if (unk4a4 == 0.0f || !func_00204420())
    {
        return;
    }

    D_001B6288 = 1;
    D_001B628C = 1;

    if (unk4b5_0 || unk4a4 == 0.0f)
    {
        return;
    }

    func_00245360(this);
    func_00245650(this);
    unk4b5_3 = 1;
}

/**
 * @brief Step an active body: refresh its matrix and previous position, run the contact passes, and store the average
 * of the active contacts' vectors in the contact table with state 2.
 */
void FieldClass153330::func_00227CC0()
{
    if (unk4b5_0 || !func_00204420() || unk4a4 == 0.0f)
    {
        return;
    }

    unk4b4 = 0;
    func_00204FC0(this);
    LibTransformOwner* owner = static_cast<LibTransformOwner*>(unk80);

    if (!owner->matrix_ready)
    {
        owner->update_transform_matrix();
    }

    *reinterpret_cast<const LibMatrix44Value**>(unk4a0) = static_cast<LibTransformOwner*>(unk80)->get_transform_matrix();
    reinterpret_cast<FieldVec4B*>(unk468 + 8)->set(*reinterpret_cast<const FieldVec4B*>(unk44c + 0x14));
    func_00433730(*reinterpret_cast<void**>(unk4a0), &unk44c[4], unk44c + 0x14);
    reinterpret_cast<s32*>(&contacts->unk00)[3] = 0;
    D_001B6288 = 1;
    D_001B628C = 1;
    func_00246230(this);

    if (!(unk204 & 0x8000000))
    {
        func_00240000(this);
    }

    FieldContact* contact = contacts->records;
    FieldVec4B sum(0.0f, 0.0f, 0.0f, 1.0f);
    s32 count = 0;

    for (s32 i = 0; i < 8; i++, contact++)
    {
        if (contact->active)
        {
            count++;
            FieldVec4B* total = &sum;
            add_vector3(total, total, &contact->unk10);
        }
    }

    if (count > 0)
    {
        float scale = 1.0f / count;
        scale_vector3(&sum, &sum, scale);
        reinterpret_cast<FieldVec4B&>(contacts->unk00).set(sum);
        reinterpret_cast<s32*>(&contacts->unk00)[3] = 2;
    }

    func_00245B20(this);
}

/**
 * @brief Compute the velocity of a point on the body, with w set to one.
 * @param body Rigid body.
 * @param point Aligned point.
 * @param velocity Aligned vector receiving the velocity.
 */
void func_00246B50(const FieldRigidBody246B50* body, const LibVector4* point, LibVector4* velocity)
{
    vu0_point_velocity(velocity, point, &body->centre, &body->angular_velocity, &body->linear_velocity);
    velocity->w = 1.0f;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_001DE3D0__16FieldClass153330Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00247940__16FieldClass153330Fv);

/** @brief Update the node list, then apply gravity and update the children while the body is active. */
void FieldClass153330::update()
{
    unk208 = 0;
    reinterpret_cast<FieldClass1502A0*>(&unkc4)->update_nodes();
    unk4a4 = g_frame_seconds;
    unk4b5_3 = 0;
    unk330 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk340 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);

    if (unk4b5_0 || !func_00204420() || unk4a4 == 0.0f)
    {
        return;
    }

    unk2f0.y += 980.665f * unk4ac * unk4a4;
    LibListSentinel* node = &unk3d0.sentinel;

    for (;;)
    {
        node = node->next;

        if (&unk3d0.sentinel == node)
        {
            break;
        }

        reinterpret_cast<FieldClass150220*>(node)->func_001E6D00();
    }

    if (!unk4b5_0 && !unk4b5_1)
    {
        unk4b5_1 = 1;
        func_00247940();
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
 * @param body Body receiving the shapes.
 * @param owner Shape owner whose records and children are added.
 * @param total_mass Running mass total, updated in place.
 */
extern "C" void func_00247F20(FieldClass153330* body, FieldShapeOwner18* owner, float* total_mass)
{
    if (owner->unk0e != -1)
    {
        FieldShapeData10* data = *reinterpret_cast<FieldShapeData10**>(body->unk44c);
        FieldShapeRecord20* records = data->unk0c;
        FieldShapeEntry14* entries = data->unk08;
        float density = *reinterpret_cast<const float*>(&entries[owner->unk0c]);
        LibTransformOwner* transform = static_cast<LibTransformOwner*>(body->unk80);

        if (!transform->matrix_ready)
        {
            transform->update_transform_matrix();
        }

        LibMatrix44Value matrix;
        vu0_start_microprogram_2d0_vf1_vf4(static_cast<LibTransformOwner*>(body->unk80)->get_transform_matrix());
        vu0_wait_microprogram();
        vu0_store_vf1_vf4(&matrix);
        LibTransformOwner* local = owner->unk04;

        if (!local->matrix_ready)
        {
            local->update_transform_matrix();
        }

        matrix = func_004CF7C0(matrix, *local->get_transform_matrix());
        s32 index = owner->unk0e;
        float mass;

        for (;;)
        {
            const FieldShapeRecordInfo& info = records[index].unk0c;

            switch (info.unk00_0_3)
            {
            case 0:
            {
                FieldVec4B size(*reinterpret_cast<const FieldVec4B*>(&records[index]));
                size *= 2.0f;
                mass = density * (size.z * (size.x * size.y)) / 1000.0f;
                FieldClass150250* box = new (0) FieldClass150250;
                box->func_001E6D80(reinterpret_cast<FieldRecord150220*>(&records[index]),
                                   reinterpret_cast<const FieldMatrix44*>(&matrix), 1.0f);
                box->unk1c = mass;
                body->unk3d0.append_node(box, LibUpdateList::DEFAULT_NODE_KIND);
                break;
            }
            case 1:
            {
                float radius = records[index].unk00;
                mass = density * (4.1887903f * (radius * (radius * radius))) / 1000.0f;
                FieldClass1501F0* sphere = new (0) FieldClass1501F0;
                sphere->func_001E6D80(reinterpret_cast<FieldRecord150220*>(&records[index]),
                                      reinterpret_cast<const FieldMatrix44*>(&matrix), 1.0f);
                sphere->unk1c = mass;
                body->unk3d0.append_node(sphere, LibUpdateList::DEFAULT_NODE_KIND);
                break;
            }
            }

            FieldVec4A centre(records[index].unk10);
            centre.w = 1.0f;
            func_00433730(&matrix, &centre, &centre);

            if (*total_mass == 0.0f)
            {
                reinterpret_cast<FieldVec4B&>(body->unk44c[4]).set(centre);
            }
            else
            {
                FieldVec4B offset(reinterpret_cast<FieldVec4B&>(body->unk44c[4]));
                offset = (offset - centre) * read_mass(total_mass) / (*total_mass + mass);
                reinterpret_cast<FieldVec4B&>(body->unk44c[4]).set(centre);
                reinterpret_cast<FieldVec4B&>(body->unk44c[4]) += offset;
            }

            *total_mass += mass;

            if (info.unk00_5)
            {
                break;
            }

            index++;
        }
    }

    s32 count = func_0045B320(owner);

    for (s32 i = 0; i < count; i++)
    {
        func_00247F20(body, func_0045B2B0(owner, i), total_mass);
    }
}

/**
 * @brief Store the body's inverse inertia tensor in world space at offset 0x390: rotate it by the body's rotation.
 * @param body Body whose tensor at offset 0x350 is already inverted.
 */
static inline void rotate_inverse_inertia(FieldClass153330* body)
{
    LibMatrix44Value rotation;
    LibMatrix44Value transposed;
    vu0_start_microprogram_720_vf5(&body->unk30);
    matrix_row_vector(rotation, 3).x = 0.0f;
    matrix_row_vector(rotation, 3).y = 0.0f;
    matrix_row_vector(rotation, 3).z = 0.0f;
    matrix_row_vector(rotation, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&rotation);
    ee_transpose_matrix(&transposed, &rotation);
    vu0_multiply_matrix_output_first(&transposed, &transposed, body->unk350);
    vu0_multiply_matrix_output_first(body->unk350 + 0x40, &transposed, &rotation);
}

/**
 * @brief Set up the body from its transform owner and shapes: create the shapes, find the centre of mass, and build
 *        the inertia tensor, its inverse and the inverse in the current rotation.
 * @param arg0 Transform owner.
 * @param arg1 Root shape owner.
 * @param arg2 Shape data.
 * @param value Value stored at offset 0x4A8.
 */
void FieldClass153330::func_002485B0(void* arg0, void* arg1, void* arg2, float value)
{
    if (!field_create_contacts(this))
    {
        return;
    }

    unk80 = arg0;
    unk4a8 = value;
    unk448 = arg1;
    *reinterpret_cast<void**>(unk44c) = arg2;
    unk4a4 = g_frame_seconds;
    unkA0 = 0.75f * static_cast<FieldShapeOwner18*>(unk448)->unk10.w;
    unkA4 = 2.0f * static_cast<FieldShapeOwner18*>(unk448)->unk10.w;
    unk4ac = 0.0f;
    func_00247F20(this, static_cast<FieldShapeOwner18*>(unk448), &unk4ac);
    reinterpret_cast<FieldVec4B&>(unk44c[4]).w = 1.0f;
    LibTransformOwner* transform = static_cast<LibTransformOwner*>(unk80);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    *reinterpret_cast<const LibMatrix44Value**>(unk4a0) = static_cast<LibTransformOwner*>(unk80)->get_transform_matrix();
    func_00433730(*reinterpret_cast<void**>(unk4a0), &unk44c[4], unk44c + 0x14);
    func_004CFF80(reinterpret_cast<LibMatrix44Value*>(unk350));
    LibListSentinel* node = &unk3d0.sentinel;

    for (;;)
    {
        node = node->next;

        if (list_at_end(&unk3d0.sentinel, node))
        {
            break;
        }

        FieldClass150220* shape = reinterpret_cast<FieldClass150220*>(node);
        FieldRecord150220* record = shape->unk18;
        float mass = shape->unk1c;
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
            float radius = record->unk00;
            tensor.m[0][0] = tensor.m[1][1] = tensor.m[2][2] = mass * (2.0f * (radius * radius) / 5.0f);
            break;
        }
        }

        subtract_vector3(&vector, reinterpret_cast<const FieldVec4B*>(&record->unk10),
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
            float* destination = reinterpret_cast<LibMatrix44Value*>(unk350)->m[i];

            for (j = 0; j < 3; j++)
            {
                destination[j] += source[j];
            }
        }
    }

    vu0_start_microprogram_2d0_vf1_vf4(unk350);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(unk350);
    rotate_inverse_inertia(this);
}

/** @brief Reset the body's vectors and state flags, then clear the contact table and its eight records. */
void FieldClass153330::func_00228DD0()
{
    unk2f0 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk300 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    contacts->unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk310 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk320 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk330 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk340 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk4b5_0 = 1;
    unk4b5_1 = 0;
    unk4b5_3 = 0;
    unk4b5_4 = 0;
    unk4b4 = 0;
    unk4b0 = 0;
    FieldContactTable* table = contacts;
    memset_guess(table->unk10, 0, sizeof(table->unk10));

    for (s32 i = 0; i < 8; i++)
    {
        FieldContact* contact = &table->records[i];
        contact->active = 0;
        contact->unk10 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        contact->unk20 = 0;
        contact->unk24 = 0;
    }
}

FieldClass153330::~FieldClass153330()
{
    unk3d0.func_001DD730();
    delete contacts;
    contacts = 0;
}

/** @brief Initialize the actor and set type bit 0x400. */
FieldClass153330::FieldClass153330()
{
    unk204 |= 0x800;
    unk78 |= 0x400;
    unk4b5_2 = 1;
    unk4b5_5 = 0;
    unk4b5_6 = 0;
    unk4b5_7 = 0;
    unk4b6_0 = 0;
    unk4b6_1 = 0;
    unk4b6_2 = 0;
    unk4b6_3 = 0;
    contacts = 0;
    unk448 = 0;

    if (!field_create_contacts(this))
    {
        return;
    }

    func_00228DD0();
}

extern "C" void func_0027E580(FieldHeldObject20* object);

extern "C" void func_0024A470(FieldClass153400* actor, float duration);

extern "C" void func_0023D830(void* object);

extern "C" void* D_001B6454;

extern "C" void func_0027EE30(void* object, const FieldVec4A* position, const FieldVec4A* vector);

extern "C" void func_0020F050(ResidentContextObject38* object, float strength, float x, float y, float z);

/** Partial object at FieldClass153330's offset 0x448. */
struct FieldObject24A950
{
    u8 unk00[0x10];
    FieldVec4B sphere;
};

FieldClass1533E0::~FieldClass1533E0()
{
}

s32 FieldClass1533E0::get_default_list_kind()
{
    return 2;
}

void FieldClass1533E0::func_00249290(void* target)
{
    char name[32];
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->unk08->current_object->unk7c);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    if (scene->entries[index].unk00 == 0)
    {
        LibModelBase* model = static_cast<LibModelBase*>(target);

        lib_copy_entry_name(scene, index, name);

        if (model->type_id == 0x100 && strncmp(name, D_31AA60, 6) != 0 && strncmp(name, D_31AA68, 6) != 0 &&
            strncmp(name, D_31AA70, 5) != 0)
        {
            if (unk24_0)
            {
                func_004A29D0(model);
                model->light_mask |= 0x80000000;

                if (!unk24_1)
                {
                    unk24_1 = 1;
                    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource));

                    if (mesh->unk54 & 1)
                    {
                        *unk20 = 1;
                        mesh->unk54 &= ~1;
                    }
                    else
                    {
                        *unk20 = 0;
                    }
                }
            }
            else
            {
                func_004A2370(model);
                model->light_mask &= 0x7FFFFFFF;

                if (!unk24_1)
                {
                    unk24_1 = 1;

                    if (*unk20)
                    {
                        reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource))->unk54 |= 1;
                        model->resource->unk01 |= 1;
                    }
                }
            }
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        func_00249290(lib_get_entry_child(scene, index, i));
    }
}

void FieldClass1533E0::update()
{
    if (!g_field_context_ref->context->unkde_1 && !unk24_2)
    {
        func_00249290(unk18);
    }

    unk1c->unk588 = 0;
    lib_object_detach_owner(this);
    func_001DD7B0();
}

void FieldClass153400::func_00249600(void* target)
{
    char name[32];
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->unk08->current_object->unk7c);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    if (scene->entries[index].unk00 == 0)
    {
        LibTransformOwner* object = static_cast<LibTransformOwner*>(target);

        lib_copy_entry_name(scene, index, name);

        if ((object->type_id == 0x100 || ((u32)object->type_id >> 8) == 1) && strncmp(name, D_31AA70, 5) == 0)
        {
            if (unk591_0)
            {
                object->draw_flags |= 1;
            }
            else
            {
                object->draw_flags &= ~1;
            }
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        func_00249600(lib_get_entry_child(scene, index, i));
    }
}

void func_00249760(FieldObject24B6B0* object, void* target, const void* value)
{
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->unk08->current_object->unk7c);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    if (scene->entries[index].unk00 == 0)
    {
        LibColorModel* model = static_cast<LibColorModel*>(target);

        if (model->type_id == 0x100 || ((u32)model->type_id >> 8) == 1)
        {
            copy_vector(&model->base_color_factor, static_cast<const LibVector4*>(value));
            model->update_combined_color_factor();
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        func_00249760(object, lib_get_entry_child(scene, index, i), value);
    }
}

/**
 * @brief Set the colour factor on the object's target entry tree while the current field object is active.
 * @param object Receiver to process.
 * @param value Colour factor to set.
 */
static inline void apply_color_factor(FieldObject24B6B0* object, const void* value)
{
    FieldContextDC49880* context = (FieldContextDC49880*)g_field_context_ref->context->unk08->current_object;

    if (object->target != 0 && context != 0 && context->active != 0)
    {
        func_00249760(object, object->target, value);
    }
}

void func_00249880(FieldObject24B6B0* object, const void* value)
{
    apply_color_factor(object, value);
}

void FieldClass153400::func_00247940()
{
    if (unk4b5_2)
    {
        bool found = false;

        for (s32 i = 0; i < 0x18; i++)
        {
            if (unk500[i] != 0)
            {
                found = true;
                func_0023D830(unk500[i]);
            }
        }

        if (!found)
        {
            FieldClass153330::func_00247940();
        }
    }
}

void FieldClass153400::func_00249960()
{
    if (!(unk4c0 & 0x400))
    {
        FieldClass155B40* effect = new (0) FieldClass155B40;

        effect->unk30 = *get_position();
        effect->unk40 = 0.25f * static_cast<FieldObject24A950*>(unk448)->sphere.w;
        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(effect, -1);
    }

    ResidentContextObject38* items = g_field_context_ref->context->unk38;

    if ((unk4c0 & 0x200) && func_00217600(items, 0x4E9))
    {
        ResidentHudSection1B4* section =
            (ResidentHudSection1B4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

        if ((s32)section->unk1b0 > 0 &&
            reinterpret_cast<FieldClass15B0E0*>(g_field_context_ref->context->unk64)->func_002D22B0(get_position()))
        {
            section->unk1b0--;

            if (D_001B6428 != 0)
            {
                func_001EB690(reinterpret_cast<FieldCountOwner34*>(D_001B6428), section->unk1b0);
            }
        }
    }
}

void func_00249AB0(void* object, s32 value)
{
    FieldClass153400* actor = static_cast<FieldClass153400*>(object);

    if (value != -2)
    {
        actor->unk584 = value;
    }

    if (actor->unk584 != -1)
    {
        if (func_00217600(g_field_context_ref->context->unk38, actor->unk584))
        {
            func_0024A750(actor, 1);
        }
        else
        {
            actor->unk58d = 0;
            actor->unk570 = 0.0f;
            actor->restart_motion(0.0f, FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f), 0);
        }

        actor->unk4c0 |= 0x80;
    }
    else
    {
        actor->unk4c0 &= ~0x80;
    }
}

void FieldClass153400::func_00249B90(void* target, s32 restore, bool saved)
{
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->unk08->current_object->unk7c);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    if (scene->entries[index].unk00 == 0)
    {
        LibTransformOwner* object = static_cast<LibTransformOwner*>(target);

        if (object->type_id == 0x100)
        {
            if (restore != 0)
            {
                if (unk590_5)
                {
                    object->draw_flags |= 2;
                }
            }
            else
            {
                if (!saved)
                {
                    if (object->draw_flags & 2)
                    {
                        unk590_5 = 1;
                    }
                    else
                    {
                        unk590_5 = 0;
                    }

                    saved = true;
                }

                object->draw_flags &= ~2;
            }
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        func_00249B90(lib_get_entry_child(scene, index, i), restore, saved);
    }
}

void FieldClass153400::func_00249D40()
{
    if (unk588 != 0)
    {
        unk588->unk24_2 = 1;
    }

    unk588 = new FieldClass1533E0;
    unk588->attach(this, 0, unk80, &unk592);
    g_update_list->append_node(unk588, -1);
    unk590_4 = 0;

    if (D_001B645C != 0)
    {
        func_0027E520(D_001B645C);
    }
}

void FieldClass153400::func_00249E90()
{
    if (unk4c0 & 0x400)
    {
        return;
    }

    if (unk588 != 0)
    {
        unk588->unk24_2 = 1;
    }

    unk588 = new FieldClass1533E0;
    unk588->attach(this, 1, unk80, &unk592);
    g_update_list->append_node(unk588, -1);
    unk590_4 = 1;

    if (D_001B645C != 0)
    {
        func_0027E580(D_001B645C);
    }
}

// TODO: Out of line in text_002CABC0 but inlined here, so it is only inline in this unit.
/** @brief Point offset 0x50 at the embedded Lib object. */
inline FieldClass152740::FieldClass152740()
{
    unk50 = &unk60;
}

/**
 * @brief Send the actor's packet word at offset 0x580, when it has one, to the context object at offset 0x38.
 * @param object Actor to read.
 */
extern "C" void func_00249FE0(void* object)
{
    FieldClass153400* actor = static_cast<FieldClass153400*>(object);

    if (actor->unk580 != 0)
    {
        reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)
            ->func_0021DC60(actor->unk580, (actor->unk70 << 16) | 0x203);
    }
}

void func_0024A030(void* object, void* value, float strength)
{
    if (g_field_class_155f30 != 0)
    {
        func_0027EB80(static_cast<FieldClass154E20*>(g_field_class_155f30), static_cast<const LibVector4*>(value), 1, strength);
    }
}

void FieldClass153400::func_0023D3A0(const FieldVec4A* position, const FieldVec4A* vector, u32 id)
{
    if (D_001B6454 != 0)
    {
        func_0027EE30(D_001B6454, position, vector);
    }

    if (func_0027BF70(reinterpret_cast<FieldLookupList2BF70*>(g_field_context_ref->context->unk58), id) != 0)
    {
        return;
    }

    FieldClass152740* sound = new (0) FieldClass152740;

    if (sound != 0)
    {
        FieldVec4A length;
        u32 pitch;
        s32 volume;

        vu0_length_xyz(&length, vector);
        s32 level = (s32)length.x * 4;

        if (level < 10)
        {
            pitch = 0xF8;
            volume = level * 6;
        }
        else
        {
            level -= 10;
            volume = level * 12;
            pitch = 0xE2;

            if (volume > 0x7F)
            {
                volume = 0x7F;
            }
        }

        func_0027A9D0(sound, id, position, pitch, volume, 0, 0);
        reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    }
}

void FieldClass153400::func_0023D390(const FieldVec4A* position, const FieldVec4A* vector)
{
    if (!unk4b5_4)
    {
        FieldVec4A length;

        vu0_length_xyz(&length, vector);

        if (!(length.x < 300000.0f))
        {
            float strength = 3.3333333e-6f * length.x;

            if (!(strength <= 5.0f))
            {
                strength = 5.0f;
            }

            func_0020F050(g_field_context_ref->context->unk38, strength, 12.0f, 5.0f, 1.5f);
        }

        FieldClass15AC40::func_0023D390(position, vector);
    }
}

// TODO: Nothing calls this and its body is restart_motion's, so it may really be an out-of-line copy of that inline.
void FieldClass153400::func_0024A3C0(float duration, const FieldVec4A& scale, s32 target)
{
    restart_motion(duration, scale, target);
}

/**
 * @brief Run the base reset, then clear the motion flag and state and detach the update-list helper.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass153400::func_00204E40(s32 value)
{
    FieldClass153330::func_00204E40(value);
    unk590_0 = 0;
    unk58c = 0;

    if (unk588 != 0)
    {
        lib_object_detach_owner(unk588);
    }
}

void func_0024A470(FieldClass153400* actor, float duration)
{
    if (!(actor->unk4c0 & 0x400))
    {
        actor->func_00204EC0((void*)1);
        actor->restart_motion(duration, FieldVec4A(4.0f, 4.0f, 4.0f, 4.0f), -1);

        FieldClass152740* sound = new (0) FieldClass152740;

        if (sound != 0)
        {
            func_0027A9D0(sound, -1, actor->get_position(), 0x25A, 0x7F, ((D_001B65B8 = 1664525L * D_001B65B8 + 1013904223L) & 0x7FF) - 0x400, 0);
            reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
        }
    }
    else
    {
        actor->func_00204EC0((void*)2);
        actor->restart_motion(duration, FieldVec4A(1.0f, 1.0f, 1.0f, 0.0f), -1);
    }
}

void func_0024A750(FieldClass153330* object, u32 flags)
{
    FieldClass153400* actor = static_cast<FieldClass153400*>(object);

    if (flags & 1)
    {
        actor->unk58d = 6;
        actor->unk570 = 0.0f;
        actor->unk574 = 0.0f;
        actor->restart_motion(0.0f, FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f), -1);
        actor->unk20.y += 100000.0f;
    }
    else
    {
        if (actor->unk590_0 || actor->unk590_1)
        {
            return;
        }

        actor->unk58d = 7;
        actor->unk570 = 40.0f;
        func_0024A470(actor, 40.0f);
        actor->func_00249E90();
    }

    actor->unk574 = 0.0f;
    actor->unk590_0 = 1;
    actor->unk590_1 = 1;
    actor->func_00204EC0((void*)1);

    FieldPairAt08* pair = static_cast<FieldPairAt08*>(actor->unk448);

    if (pair != 0)
    {
        pair->unk08 = 0;
        pair->unk09 = 0;
    }
}

/**
 * @brief Copy two signed bytes to a target when it exists.
 * @param target Target containing the byte pair.
 * @param first First byte.
 * @param second Second byte.
 */
static inline void set_pair_bytes(FieldPairAt08* target, s8 first, s8 second)
{
    if (target != 0)
    {
        target->unk08 = first;
        target->unk09 = second;
    }
}

void func_0024A8A0(void* owner, FieldPairAt08* target, s8 first, s8 second)
{
    set_pair_bytes(target, first, second);
}

/**
 * @brief Set state bits 0 and 1, enter mode 4 and start the 70-frame motion.
 * @param actor Actor to update.
 */
extern "C" void func_0024A8C0(FieldClass153400* actor)
{
    actor->unk590_0 = 1;
    actor->unk590_1 = 1;
    actor->unk58d = 4;
    actor->unk570 = 40.0f;

    FieldPairAt08* pair = static_cast<FieldPairAt08*>(actor->unk448);

    if (pair != 0)
    {
        pair->unk08 = 0;
        pair->unk09 = 0;
    }

    actor->func_00249E90();
    func_0024A470(actor, 70.0f);
}

void FieldClass153400::func_001DE3D0()
{
    if (func_00204420())
    {
        u8 flags = unk590_0 | unk590_1;

        if (flags == 0)
        {
            FieldClass153330::func_001DE3D0();
        }
        else
        {
            reinterpret_cast<FieldVec4B&>(unk190) =
                FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f) - reinterpret_cast<const FieldVec4B&>(unk180);
        }
    }
}

/**
 * @brief Set or clear one packed runtime flag.
 * @param values Runtime values holding the flags.
 * @param index Flag index.
 * @param value New flag state; any nonzero value sets it.
 */
static inline void set_packed_flag(FieldRuntimeValues* values, s32 index, u32 value)
{
    values->unk04[index / 8] = (values->unk04[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
}

/**
 * @brief Set the actor's runtime flag, if it has one, and send its packet word at offset 0x57C.
 * @param actor Actor to update.
 */
static inline void set_flag_and_notify(FieldClass153400* actor)
{
    if (actor->unk584 != -1)
    {
        FieldRuntimeValues* values =
            (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        set_packed_flag(values, actor->unk584, 1);
    }

    if (actor->unk57c != 0)
    {
        reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)
            ->func_0021DC60(actor->unk57c, (actor->unk70 << 16) | 0x203);
    }
}

/**
 * @brief Count down the timer at offset 0x570 and, once it runs out, enter mode 6 and drop the actor out of view.
 * @param actor Actor to update.
 */
static inline void count_down_drop(FieldClass153400* actor)
{
    if ((actor->unk570 -= g_frame_ticks) <= 0.0f)
    {
        actor->unk58d = 6;
        actor->func_00247940();
        actor->func_00249D40();
        actor->unk20.y += 100000.0f;
        actor->func_00249960();
    }
}

// TODO: Only level 4 builds the runtime flag's mask before its byte index like the game does.
#pragma push
#pragma optimization_level 4
/** @brief Run the base update, then the actor's blink, countdown, motion and attachment state. */
void FieldClass153400::update()
{
    FieldClass150F90::update();

    if (func_00204420())
    {
        u8 flags = unk590_0 | unk590_1;

        if (flags == 0)
        {
            FieldClass15AC40::update();
        }
        else
        {
            reinterpret_cast<FieldClass1502A0*>(&unkc4)->update_nodes();
        }

        unk56c += g_frame_ticks;

        if (unk590_7 && unk4b5_6 && !unk590_0 && !unk590_1)
        {
            bool all = true;

            for (s32 i = 0; i < 0x18; i++)
            {
                FieldClass153400* other = static_cast<FieldClass153400*>(unk500[i]);

                if (other && (other->unk4b5_0 || other->unk4b5_6))
                {
                    u8 other_flags = other->unk590_0 | other->unk590_1;

                    if (other_flags == 0)
                    {
                        all = false;
                        break;
                    }
                }
            }

            if (all)
            {
                func_0023D3C0(0);
                unk4b5_6 = 0;
            }
        }

        if (unk590_3)
        {
            u8 state = unk590_0 | unk590_1;

            if (state)
            {
                unk590_3 = 0;
            }
            else
            {
                const float blink = (s32)unk56c % 32 > 16 ? 1.0f : 0.5f;
                FieldVec4B color = FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f) * blink + FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f);
                apply_color_factor(reinterpret_cast<FieldObject24B6B0*>(this), &color);
            }
        }

        switch (unk58d)
        {
        case 4:
            if ((unk570 -= g_frame_ticks) <= 20.0f)
            {
                unk58d = 5;
                set_flag_and_notify(this);
            }

            break;
        case 5:
            count_down_drop(this);
            break;
        }

        if (unk574 > 0.0f)
        {
            if (unk591_1)
            {
                if ((unk574 -= g_frame_ticks) <= 0.0f)
                {
                    func_0024A750(this, 0);
                    set_flag_and_notify(this);
                }
            }
            else if (!unk4b5_0)
            {
                unk591_1 = 1;
            }
        }

        switch (unk58d)
        {
        case 7:
            count_down_drop(this);
            break;
        }

        if (unk590_2)
        {
            unk560 += g_frame_ticks;

            if (unk560 >= unk564)
            {
                unk590_2 = 0;
                reinterpret_cast<FieldVec4B&>(unk50) = unk4f0;

                if (unk568 != -1)
                {
                    unk88 = unk568;
                }
            }
            else
            {
                float t = unk560 / unk564;
                reinterpret_cast<FieldVec4B&>(unk50) = unk4e0 + (reinterpret_cast<const FieldVec4B&>(unk4f0) - unk4e0) * t;
                unk50.w = unk4e0.w + (unk4f0.w - unk4e0.w) * (unk560 / unk564);
            }
        }

        LibBlendTarget* model = static_cast<LibBlendTarget*>(func_0024B240(this, unk80));

        if (model)
        {
            FieldVec4A* scale = &model->unk570;

            if (scale->x != unk50.x || scale->y != unk50.y || scale->z != unk50.z || scale->w != unk50.w)
            {
                func_00204EC0((void*)-1);
            }
        }

        if (!unk4b5_0 && !unk590_6)
        {
            func_00249B90(unk80, 0, false);
            unk590_6 = 1;
        }

        if (!unk4b5_0 && !unk591_0)
        {
            unk591_0 = 1;
            func_00249600(unk80);
        }
    }
}
#pragma pop

// TODO: The search inlines these accessors and itself twice before calling them out of line, which only
// auto-inlining to depth two reproduces.
#pragma push
#pragma auto_inline on
void* func_0024B490(const FieldObject24B490* object)
{
    return object->target;
}

void* func_0024B4A0(const ResidentContext08* context)
{
    return context->current_object;
}

ResidentContext08* func_0024B4B0(ResidentContextRef* ref)
{
    return ref->context->unk08;
}

s32 func_0024B4C0(const FieldObject24B4C0* object)
{
    return object->value;
}

#pragma inline_depth(2)
/**
 * @brief Find the first scene node of type 0x100 at or below a node, depth first.
 * @param object Unused; passed down the search.
 * @param node Node to start from.
 * @return The node found, or null.
 */
void* func_0024B240(void* object, void* node)
{
    if (func_0024B4C0(static_cast<const FieldObject24B4C0*>(node)) == 0x100)
    {
        return node;
    }

    LibScene* scene = static_cast<LibScene*>(
        func_0024B490(static_cast<const FieldObject24B490*>(func_0024B4A0(func_0024B4B0(g_field_context_ref)))));
    s32 index = lib_find_entry_index(scene, node);
    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        void* found = func_0024B240(object, lib_get_entry_child(scene, index, i));

        if (found)
        {
            return found;
        }
    }

    return 0;
}
#pragma pop

void func_0024B4D0(FieldObject24B6B0* object, void* target)
{
    char name[32];
    FieldClass153400* actor = reinterpret_cast<FieldClass153400*>(object);
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->unk08->current_object->unk7c);
    s32 index = lib_find_entry_index(scene, target);

    if (scene->entries[index].unk00 == 0)
    {
        LibColorModel* model = static_cast<LibColorModel*>(target);

        if (model->type_id == 0x100 || ((u32)model->type_id >> 8) == 1)
        {
            model->set_blend_mode(object->value);
            lib_copy_entry_name(scene, lib_find_entry_index(scene, model), name);

            if (strncmp(name, D_31AA60, 6) == 0 || strncmp(name, D_31AA68, 6) == 0 || strncmp(name, D_31AA70, 5) == 0)
            {
                FieldVec4A inverse(1.0f / actor->unk50.x, 1.0f / actor->unk50.y, 1.0f / actor->unk50.z,
                                   1.0f / actor->unk50.w);

                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&inverse));
                model->update_combined_color_factor();
            }
            else
            {
                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&actor->unk50));
                model->update_combined_color_factor();
            }
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024B4D0(object, lib_get_entry_child(scene, index, i));
    }
}

void func_0024B6B0(FieldObject24B6B0* object, s32 value)
{
    if (value != -1)
    {
        object->value = value;
    }

    if (object->target != 0)
    {
        func_0024B4D0(object, object->target);
    }
}

/**
 * @brief Run slot 0x9C with flag 0x80 cleared, unless enabled is set and the actor's item at offset 0x584 is held.
 * @param actor Actor to update.
 * @param enabled Bit 0 allows flag 0x80 to stay.
 */
extern "C" void func_0024B6F0(FieldClass153400* actor, u8 enabled)
{
    u32 flags = actor->unk4c0;

    actor->unk4c0 = flags & ~0x80;

    if ((enabled & 1) && actor->unk584 != -1 && func_00217600(g_field_context_ref->context->unk38, actor->unk584))
    {
        actor->unk4c0 = flags;
    }

    actor->func_0023DE90(1);
    actor->unk4c0 = flags;
}

void FieldClass153400::func_0023DE90(s32 flag)
{
    if (flag)
    {
        reinterpret_cast<FieldClass1502A0*>(&unkc4)->func_001DD730();
    }

    if (unk4c0 & 0x80)
    {
        if (unk584 != -1 && func_00217600(g_field_context_ref->context->unk38, unk584))
        {
            func_0024A750(this, 1);
        }

        return;
    }

    FieldClass153330::func_0023DE90(1);
    unk574 = unk578;

    if (unk4c0 & 1)
    {
        unk4b5_2 = 0;
    }

    if (unk4c0 & 2)
    {
        unk4b5_0 = 0;
    }

    if (unk4c0 & 4)
    {
        unk4b5_5 = 1;
    }

    if (unk4c0 & 0x10)
    {
        unk4b5_6 = 1;
    }

    restart_motion(0.0f, FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f), 0);
    apply_color_factor(reinterpret_cast<FieldObject24B6B0*>(this), &FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f));
    set_pair_bytes(static_cast<FieldPairAt08*>(unk448), unk58e, unk58f);

    if (unk590_4)
    {
        if (unk588 != 0)
        {
            unk588->unk24_2 = 1;
        }

        unk588 = new FieldClass1533E0;
        unk588->attach(this, 0, unk80, &unk592);
        g_update_list->append_node(unk588, -1);
        unk590_4 = 0;
    }

    unk591_0 = 0;
    func_00249600(unk80);
    static_cast<LibTransformOwner*>(unk80)->update_transform_matrix();
    func_00433730(*reinterpret_cast<void**>(unk4a0), &unk44c[4], get_position());
    unk590_6 = 0;
    func_00249B90(unk80, 1, false);
}

void FieldClass153400::func_002485B0(void* arg0, void* arg1, void* arg2, float value)
{
    if (!unk591_2)
    {
        unk20 = static_cast<FieldClass150F90*>(arg0)->unk20;
        unk30 = static_cast<FieldClass150F90*>(arg0)->unk30;
    }

    FieldClass153330::func_002485B0(arg0, arg1, arg2, value);
    func_0020D4C0(
        reinterpret_cast<FieldClass151640*>(
            static_cast<FieldClass152430*>(g_field_context_ref->context->unk08->current_object)->unkA8),
        static_cast<FieldShapeOwner18*>(unk448));

    if (!unk591_2)
    {
        unk480 = unk20;
        unk490 = unk30;
        unk591_2 = 1;
    }
}

s32 FieldClass153400::func_00205140()
{
    FieldClass152430* current = current_field_object();

    if (current == 0)
    {
        return 0;
    }

    if (!(current->unk90 < 0.0f))
    {
        return 0;
    }

    FieldNamedTransform24BE00* entry =
        static_cast<FieldNamedTransform24BE00*>(lib_find_named_entry(static_cast<LibEntryManager*>(current->unk7c), unk4c4));
    FieldNameRecord24BE00* record = find_name_record(reinterpret_cast<FieldNameGroup24BE00**>(current->unkA8));

    if (entry == 0 || record == 0)
    {
        return 1;
    }

    func_002485B0(entry, record, *reinterpret_cast<void**>(current->unkA8), unk4a8);
    func_00204EC0((void*)-1);
    restart_motion(0.0f, unk50, -1);
    FieldClass153330::func_00205140();
    func_00249600(unk80);

    if (unk590_1)
    {
        unk20.y += 100000.0f;

        FieldPairAt08* pair = static_cast<FieldPairAt08*>(unk448);

        if (pair != 0)
        {
            pair->unk08 = 0;
            pair->unk09 = 0;
        }
    }

    if (unk588 != 0)
    {
        unk588->unk18 = unk80;
        g_update_list->append_node(unk588, -1);
    }

    return 1;
}

/** Word at offset 0x1E0 of the current field object, whose bit 7 adds 0x200 to an actor's setting mask. */
struct FieldObjectFlags1E0
{
    u8 unk00[0x1E0];
    u32 flags;
};

/**
 * @brief Find the named transform in the current field object's entries.
 * @param current Current field object.
 * @param name Entry name.
 * @return The transform, or null.
 */
static inline FieldNamedTransform24BE00* find_named_transform(FieldClass152430* current, const char* name)
{
    return static_cast<FieldNamedTransform24BE00*>(lib_find_named_entry(static_cast<LibEntryManager*>(current->unk7c), name));
}

/**
 * @brief Bind a named resident object and its settings.
 * @param name Object name.
 * @param first First scalar setting.
 * @param mask Setting mask.
 * @param duration Duration setting.
 * @return One when found, zero otherwise.
 */
s32 FieldClass153400::func_0024BE00(const char* name, float first, u32 mask, float duration)
{
    strncpy_guess(unk4c4, name, 0x10);
    unk4c4[16] = 0;
    FieldClass152430* current = current_field_object();
    FieldNamedTransform24BE00* entry = find_named_transform(current, unk4c4);
    FieldNameRecord24BE00* record = find_name_record(reinterpret_cast<FieldNameGroup24BE00**>(current->unkA8));

    if (entry == 0 || record == 0)
    {
        return 0;
    }

    unk20 = entry->unk20;
    unk30 = entry->unk30;
    unk40 = entry->unk40;
    func_002485B0(entry, record, *reinterpret_cast<void**>(current_field_object()->unkA8), first);
    unk578 = duration;
    unk574 = duration;
    mask |= (reinterpret_cast<FieldObjectFlags1E0*>(current)->flags & 0x80) ? 0x200 : 0;
    func_002CB100(reinterpret_cast<FieldStateCB100*>(this), mask);
    unk58e = static_cast<FieldNameRecord24BE00*>(unk448)->unk08;
    unk58f = static_cast<FieldNameRecord24BE00*>(unk448)->unk09;
    return 1;
}

/**
 * @brief Get the actor's bounding sphere in world space.
 * @param actor Actor to measure.
 * @return Sphere centre, with the radius in w.
 */
extern "C" FieldVec4B func_0024BFE0(FieldClass153400* actor)
{
    if (!static_cast<LibTransform*>(actor->unk80)->matrix_ready)
    {
        static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
    }

    LibTransform* transform = static_cast<LibTransform*>(actor->unk80);
    FieldVec4B sphere;
    sphere.x = transform->base_transform.m[0][3];
    sphere.y = transform->base_transform.m[1][3];
    sphere.z = transform->base_transform.m[2][3];
    sphere.w = 1.0f;
    sphere += static_cast<FieldObject24A950*>(actor->unk448)->sphere;
    sphere.w = static_cast<FieldObject24A950*>(actor->unk448)->sphere.w;
    return sphere;
}

FieldClass153400::FieldClass153400()
{
    func_00228DD0();
    unk574 = -1.0f;
    unk4c0 = 0;
    unk57c = 0;
    unk580 = 0;
    unk58c = 0;
    unk592 = 0;
    unk590_4 = 0;
    unk590_5 = 0;
    unk590_6 = 0;
    unk590_7 = 0;
    unk591_0 = 0;
    unk591_2 = 0;
    unk584 = -1;
    unk588 = 0;
    memset_guess(unk500, 0, sizeof(unk500));
    unk78 |= 0x800;
}

FieldClass15AC40::~FieldClass15AC40()
{
}

void FieldClass153400::func_00228DD0()
{
    FieldClass153330::func_00228DD0();
    unk590_0 = 0;
    unk590_1 = 0;
    unk590_2 = 0;
    unk590_3 = 0;
    unk591_1 = 0;
    unk58d = 0;
    unk56c = 0;
}

/** @brief Run the base handler while state bits 0 and 1 are clear. */
void FieldClass153400::func_00227CC0()
{
    u8 flags = unk590_0 | unk590_1;

    if (flags == 0)
    {
        FieldClass153330::func_00227CC0();
    }
}

/** @brief Run the base handler while state bits 0 and 1 are clear. */
void FieldClass153400::func_001DE3C0()
{
    u8 flags = unk590_0 | unk590_1;

    if (flags == 0)
    {
        FieldClass153330::func_001DE3C0();
    }
}

/**
 * @brief Return the list's bounding sphere.
 * @return The sphere at offset 0x120.
 */
const LibVector4* FieldClass1534B0::get_bounding_sphere()
{
    return &unk120;
}

/** @brief Remove every object from the list. */
FieldClass1534B0::~FieldClass1534B0()
{
    LibListNode* current;
    LibListNode* node = reinterpret_cast<LibListNode*>(LibUpdateList::sentinel.next);

    for (;;)
    {
        current = node;

        if (node == 0 || reinterpret_cast<LibListNode*>(&(LibUpdateList::sentinel)) == node)
        {
            break;
        }

        node = node->next;
        remove_node(current);
    }
}

/** @brief Centre the bounding sphere on the context object's position, then update the list. */
void FieldClass1534B0::update()
{
    copy_vector(&unk120, &static_cast<FieldContextObject14*>(g_field_context_ref->context->unk14)->unk260);
    unk120.w = 100000.0f;
    LibClass178FC0::update();
}

