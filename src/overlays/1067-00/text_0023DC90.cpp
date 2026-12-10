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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_0023DE90__16FieldClass153330Fi);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_0023E610);

/**
 * @brief Project a vector onto a plane and scale it to length -amount * scale against the vector; a vector along
 * the normal leaves the normalized (x, y, z, 1) scaled by the same factor instead.
 * @param object Unused.
 * @param vector Vector to project.
 * @param normal Plane normal.
 * @param output Receives the scaled projection.
 * @param scale Scale factor.
 * @param amount Length before scaling.
 */
extern "C" void func_0023E9E0(void* object, const FieldVec4A* vector, const FieldVec4A* normal, FieldVec4A* output,
                              float scale, float amount)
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_0023EAE0);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_0023EF20);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00243B30);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00243FD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_002447E0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00245360);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00245650);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00245860);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00245B20);

extern "C" void func_002447E0(FieldClass153330* body, FieldShapeOwner18* shape, void* owner, s32 flag);

extern "C" u8 D_001B6288;

extern "C" u8 D_001B628C;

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00246360);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00227CC0__16FieldClass153330Fv);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00247F20);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_002485B0__16FieldClass153330FPvPvPvf);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_00228DD0__16FieldClass153330Fv);

FieldClass153330::~FieldClass153330()
{
    unk3d0.func_001DD730();
    delete contacts;
    contacts = 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", __ct__16FieldClass153330Fv);

extern "C" void func_0027E580(FieldHeldObject20* object);

extern "C" void func_0024A470(FieldClass153400* actor, float duration);

extern "C" void func_0023D830(void* object);

extern "C" void* D_001B6454;

extern "C" void func_0027EE30(void* object, const FieldVec4A* position);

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
        func_0027EE30(D_001B6454, position);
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_0024AA10);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_0024B240);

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

u16 func_0024B4C0(const FieldObject24B4C0* object)
{
    return object->value;
}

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0023DC90", func_0024BE00__16FieldClass153400FPCcfUif);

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

