#include "include_asm.h"
#include "overlays/lib/colliders.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/counted_list.h"
#include "main/resident_data.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/row_fill.h"
#include "overlays/lib/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/particle_history.h"
#include "vu0.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/collider_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "ee.h"
#include "overlays/lib/model.h"
#include "main/utility.h"

extern "C" void func_0042D9B0(LibClass173490* entry, const LibVector4* position, const LibVector4* amount);

extern "C" {

/** @brief Destroy the transform. */
LibClass173B10::~LibClass173B10()
{
}

/**
 * @brief Copy a matrix four rows at a time, each as one 128-bit value.
 * @param destination Matrix receiving the copy.
 * @param source Matrix to copy.
 */
static inline void lib_copy_matrix(LibMatrix44Value* destination, const LibMatrix44Value* source)
{
    ((unsigned __int128*)destination)[0] = ((const unsigned __int128*)source)[0];
    ((unsigned __int128*)destination)[1] = ((const unsigned __int128*)source)[1];
    ((unsigned __int128*)destination)[2] = ((const unsigned __int128*)source)[2];
    ((unsigned __int128*)destination)[3] = ((const unsigned __int128*)source)[3];
}

/** @brief Track the velocity of the transform's position, scaled by one plus unk210, after the first update. */
void LibClass173B10::update()
{
    if (!started)
    {
        if (!matrix_ready)
        {
            update_transform_matrix();
        }

        started = 1;
        *(unsigned __int128*)&velocity = 0;
        lib_get_transform_translation(previous_position, *this);
        return;
    }

    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    FieldVec4B position;
    lib_get_transform_translation(position, *this);
    float scale = 60.0f * (1.0f / g_frame_ticks) * (1.0f + unk210);
    velocity.x = scale * (position.x - previous_position.x);
    velocity.y = scale * (position.y - previous_position.y);
    velocity.z = scale * (position.z - previous_position.z);
    previous_position.set(position);
}

/**
 * @brief Bounce a particle step off the sphere when it ends inside it: put it back on the surface and reflect its
 *        velocity relative to the sphere's own.
 * @param previous Previous particle position.
 * @param position Current particle position.
 * @param velocity Particle velocity.
 * @param out_velocity Receives the new velocity.
 * @param out_position Receives the corrected position.
 * @return Whether the particle hit the sphere.
 */
bool LibClass173B10::collide(const LibVector4* previous, const LibVector4* position, const LibVector4* velocity,
                             LibVector4* out_velocity, LibVector4* out_position)
{
    LibVector4 saved[4];
    LibVector4 distances;

    vu0_save_vf15_vf18(saved);
    vu0_sphere_step_load(previous, position, &centre);
    vu0_sphere_step_distances(&distances);

    if (!(distances.y <= radius_squared))
    {
        vu0_restore_vf15_vf18(saved);
        return false;
    }

    distances.x = radius;
    vu0_sphere_normal_start(&distances);
    vu0_sphere_load_bounce(&unk230, velocity, &this->velocity);
    vu0_sphere_bounce(&distances, out_position, out_velocity);
    vu0_restore_vf15_vf18(saved);
    return true;
}

/**
 * @brief Move the sphere's centre into the frame of a matrix and refresh the radius and plane terms the collision
 *        test uses.
 * @param matrix Matrix to move the centre by.
 * @param second Unused.
 * @param third Unused.
 */
void LibClass173B10::func_slot84(const LibMatrix44Value* matrix, const LibMatrix44Value* second,
                                 const LibMatrix44Value* third)
{
    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    LibVector4 position;
    position.x = transform.m[0][3];
    position.y = transform.m[1][3];
    position.z = transform.m[2][3];
    position.w = 1.0f;
    vu0_transform_emission_point(matrix, &position, &centre);
    radius_squared = radius * radius;
    centre.w = 0.5f;
    unk230 = -1.0f;
    unk234 = 1.0f + unk210;
    unk238 = -unk214;
}

/** @brief Load vf1-vf31 back. */
inline LibVu0StateGuard::~LibVu0StateGuard()
{
    vu0_restore_registers(registers);
}

/**
 * @brief Bounce a particle step off the plane when it crosses it inside the collider's rectangle, also accepting a
 *        crossing of the plane's previous position while it moves, and set off the splash and ripple effects.
 * @param previous Previous particle position.
 * @param position Current particle position.
 * @param velocity Particle velocity.
 * @param out_velocity Receives the new velocity.
 * @param out_position Receives the corrected position.
 * @return Whether the particle hit the plane.
 */
bool LibClass173C40::collide(const LibVector4* previous, const LibVector4* position, const LibVector4* velocity,
                             LibVector4* out_velocity, LibVector4* out_position)
{
    LibVector4 saved[4];
    LibVector4 distances;
    LibVector4 previous_distances;
    LibVector4 local;

    vu0_save_vf15_vf18(saved);
    vu0_plane_step_load(previous, position, &plane_point, &plane_normal);
    vu0_plane_step_distances(&distances);

    if (distances.x < -1.0f || !(distances.y <= 0.0f))
    {
        if (unk221)
        {
            vu0_plane_other_load(position, &previous_plane_point, &previous_plane_normal);
            vu0_plane_previous_distance(&previous_distances);

            if (previous_distances.x < -1.0f || !(previous_distances.y <= 0.0f))
            {
                vu0_restore_vf15_vf18(saved);
                return false;
            }

            vu0_plane_load(&plane_point, &plane_normal);
        }
        else
        {
            vu0_restore_vf15_vf18(saved);
            return false;
        }
    }

    vu0_plane_load_matrix(&world_to_local);
    vu0_plane_transform_hit(&local);

    if (local.x < -half_width || !(local.x <= half_width))
    {
        vu0_restore_vf15_vf18(saved);
        return false;
    }

    if (local.z < -half_depth || !(local.z <= half_depth))
    {
        vu0_restore_vf15_vf18(saved);
        return false;
    }

    vu0_plane_store_hit(out_position);
    vu0_plane_bounce(&bounce, velocity, &this->velocity, out_velocity);

    if (unk222[0])
    {
        LibVu0StateGuard guard;
        LibVector4 point;

        vu0_plane_transform_hit_with(&unk340, &point);
        point.w = 1.0f;

        if (splash)
        {
            func_00452270(splash, &point, velocity->y * radius);
        }

        if (ripple)
        {
            LibVector4 amount;
            float z = radius * (0.01f * (velocity->y * resident_random_fraction()));
            float x = radius * (0.01f * (velocity->y * resident_random_fraction()));
            amount.x = x;
            amount.y = 0.0f;
            amount.z = z;
            amount.w = 1.0f;
            LibVector4* spread = &amount;
            func_0042D9B0(ripple, &point, spread);
        }
    }

    vu0_restore_vf15_vf18(saved);
    return true;
}

/**
 * @brief Keep the last update's plane and transform matrix, then track the velocity of the transform's
 * position, scaled by one plus unk210, after the first update.
 */
void LibClass173C40::update()
{
    previous_plane_normal.set(plane_normal);
    previous_plane_point.set(plane_point);

    if (!started)
    {
        if (!matrix_ready)
        {
            update_transform_matrix();
        }

        lib_copy_matrix(&previous_transform, &transform);
        unk221 = 0;
        started = 1;
        *(unsigned __int128*)&velocity = 0;
        lib_get_transform_translation(previous_position, *this);
        return;
    }

    lib_copy_matrix(&previous_transform, &transform);

    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    FieldVec4B position;
    lib_get_transform_translation(position, *this);
    float scale = 60.0f * (1.0f / g_frame_ticks) * (1.0f + unk210);
    velocity.x = scale * (position.x - previous_position.x);
    velocity.y = scale * (position.y - previous_position.y);
    velocity.z = scale * (position.z - previous_position.z);
    previous_position.set(position);
}

/**
 * @brief Read one column of a matrix's first three rows, negated.
 * @param vector Destination; w is left alone.
 * @param matrix Source matrix.
 * @param column Column to read.
 */
static inline void lib_negated_matrix_column(LibVector4* vector, const LibMatrix44Value* matrix, s32 column)
{
    const float* row0 = matrix->m[0];
    const float* row1 = matrix->m[1];
    const float* row2 = matrix->m[2];
    vector->x = -row0[column];
    vector->y = -row1[column];
    vector->z = -row2[column];
}

/**
 * @brief Read one column of a matrix's first three rows and set w to one.
 * @param vector Destination.
 * @param matrix Source matrix.
 * @param column Column to read.
 * @return The destination.
 */
static inline LibVector4* lib_matrix_column_point(LibVector4* vector, const LibMatrix44Value* matrix, s32 column)
{
    const float* row0 = matrix->m[0];
    const float* row1 = matrix->m[1];
    const float* row2 = matrix->m[2];
    vector->x = row0[column];
    vector->y = row1[column];
    vector->z = row2[column];
    vector->w = 1.0f;
    return vector;
}

/**
 * @brief Move the plane into the frame of a matrix, keep its last position for crossing tests, and find the parent
 *        model's splash and ripple entries when the collider sets off effects.
 * @param matrix Matrix to move the plane point by.
 * @param second Matrix to turn the plane normal by.
 * @param third Matrix the rectangle test and the effects work in.
 */
void LibClass173C40::func_slot84(const LibMatrix44Value* matrix, const LibMatrix44Value* second,
                                 const LibMatrix44Value* third)
{
    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    LibVector4 vector;
    vector.x = transform.m[0][3];
    vector.y = transform.m[1][3];
    vector.z = transform.m[2][3];
    vector.w = 1.0f;
    vu0_transform_emission_point(matrix, &vector, &plane_point);

    const LibMatrix44Value* current = &transform;
    lib_negated_matrix_column(&vector, current, 1);
    bounce.x = -1.0f;
    bounce.y = 1.0f + unk210;
    bounce.z = -unk214;
    lib_normalize_vector3(&vector.x);
    vu0_transform_emission_direction(second, &vector, &plane_normal);

    LibMatrix44Value inverse = func_004CF0B0(*current);
    LibMatrix44Value product;
    LibMatrix44Value* out = &product;
    const LibMatrix44Value* left = &inverse;
    vu0_multiply_matrix(out, left, third);
    ee_transpose_matrix(&world_to_local, &product);
    unk221 = 0;

    if (started)
    {
        vu0_transform_emission_point(matrix, lib_matrix_column_point(&vector, &previous_transform, 3),
                                     &previous_plane_point);
        lib_negated_matrix_column(&vector, &previous_transform, 1);
        lib_normalize_vector3(&vector.x);
        vu0_transform_emission_direction(second, &vector, &previous_plane_normal);

        if (previous_plane_point.x != plane_point.x || previous_plane_point.y != plane_point.y ||
            previous_plane_point.z != plane_point.z)
        {
            unk221 = 1;
        }

        if (previous_plane_normal.x != plane_normal.x || previous_plane_normal.y != plane_normal.y ||
            previous_plane_normal.z != plane_normal.z)
        {
            unk221 = 1;
        }
    }

    ee_transpose_matrix(&unk340, third);

    if (unk222[0])
    {
        splash = 0;
        ripple = 0;
        LibListSentinel* end = &static_cast<LibModel*>(parent_transform)->children.sentinel;

        for (LibListSentinel* node = end->next; !at_list_end(end, node); node = node->next)
        {
            u8 kind = static_cast<LibClass1779F0*>(node)->unk0f;

            if (kind == 7)
            {
                splash = static_cast<LibClass174C20*>(node);
                return;
            }

            if (kind == 8)
            {
                ripple = reinterpret_cast<LibClass173490*>(node);
                return;
            }
        }
    }
}

/**
 * @brief Run a moving point through every collider in a list.
 * @param list Colliders to test.
 * @param previous Position before the step.
 * @param position Position after the step.
 * @param velocity Velocity over the step.
 * @param out_velocity Receives the velocity after the last bounce, or zero.
 * @param out_position Receives the corrected position.
 * @return Whether any collider was hit.
 */
bool func_0043CBF0(LibColliderList* list, const LibVector4* previous, const LibVector4* position,
                   const LibVector4* velocity, LibVector4* out_velocity, LibVector4* out_position)
{
    bool hit = false;

    clear_vector(out_velocity);
    copy_vector(out_position, position);
    list->hit = 0;

    s32 count = list->count;

    for (s32 i = 0; i < count; i++)
    {
        hit = hit | list->colliders[i]->collide(previous, out_position, velocity, out_velocity, out_position);
    }

    return hit;
}

/**
 * @brief Bring a transform's matrices up to date and run every collider in a list against it, passing a copy of its
 *        inverse with the rotation rows normalised.
 * @param list Colliders to run.
 * @param source Transform the colliders follow.
 */
extern "C" void func_0043CCE0(LibColliderList* list, LibTransform* source)
{
    if (!source->matrix_ready)
    {
        source->update_transform_matrix();
        source->unk20e_0 = true;
        source->unk20e_1 = 0;
        ee_transpose_matrix(&source->transposed_transform, &source->transform);
        func_004D9E70(source);
    }
    else if (!source->unk20e_0)
    {
        source->unk20e_0 = 1;
        source->unk20e_1 = 0;
        ee_transpose_matrix(&source->transposed_transform, &source->transform);
        func_004D9E70(source);
    }
    else if (!source->unk20e_2)
    {
        func_004D9E70(source);
    }

    const LibMatrix44Value* inverse = &source->inverse_transform;
    LibMatrix44Value normalized = *inverse;
    vu0_normalize_rows_xyz(&normalized);
    list->hit = 0;
    s32 count = list->count;

    for (s32 i = 0; i < count; i++)
    {
        const LibMatrix44Value* matrix = &source->transform;
        list->colliders[i]->func_slot84(inverse, &normalized, matrix);
        list->hit = 1;
    }
}

/** @brief Destroy the transform. */
LibClass173C40::~LibClass173C40()
{
}
}
