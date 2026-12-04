#include "include_asm.h"
#include "vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "clamp.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "main/resident_data.h"
#include "overlays/lib/lights.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/occluder_vu0.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/light_random.h"
#include "sdk/main/libkernl_00121940.h"
#include "ee.h"
#include "sdk/main/libmc_0012BB10.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "main/sound_set.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/resource_queue.h"

/** @brief Leave the element uninitialized. */
inline LibClass173490Entry::LibClass173490Entry()
{
}

extern "C" {

/** @brief Destroy the light. */
LibClass173630::~LibClass173630()
{
}

/**
 * @brief Pick a random point in the light's box when the point is in front of the light and over its disc.
 * @param point Point being lit.
 * @param normal Unused.
 * @return The picked point (unk290), or zero when the point is behind the light or outside the disc.
 */
const LibVector4* LibClass173630::func_slot88(const LibVector4* point, const LibVector4* normal)
{
    LibVector4 measure;

    vu0_light_load_point(point, &view_position, &axis);
    vu0_disc_light_offset();
    *(unsigned __int128*)&unk290 = 0;
    vu0_disc_light_project(&measure);

    if (measure.x < 0.0f)
    {
        return &unk290;
    }

    vu0_disc_light_radial();
    float x = lib_light_random_fraction();
    vu0_disc_light_square();
    float y = lib_light_random_fraction();
    vu0_disc_light_sum();
    float z = lib_light_random_fraction();
    vu0_disc_light_subtract_radius();
    x *= unk270.x;
    y *= unk270.y;
    z *= unk270.z;
    vu0_disc_light_store_distance(&measure);

    if (!(measure.x <= 0.0f))
    {
        return &unk290;
    }

    unk290.x = unk280.x + (unk240.x + x);
    unk290.y = unk280.y + (unk240.y + y);
    unk290.z = unk280.z + (unk240.z + z);
    return &unk290;
}

/**
 * @brief Bring the position and both directions into the view's space.
 * @param matrix View matrix.
 * @param rotation View matrix with its rows normalised.
 */
void LibClass173630::func_slot84(const LibMatrix44Value* matrix, const LibMatrix44Value* rotation)
{
    LibVector4 direction;

    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    LibMatrix44Value world(*get_transposed_transform(this));
    vu0_normalize_rows_xyz(&world);
    LibVector4 position;
    position.x = matrix_row(&transform, 0)->w;
    position.y = matrix_row(&transform, 1)->w;
    position.z = matrix_row(&transform, 2)->w;
    position.w = 1.0f;
    vu0_transform_emission_point(matrix, &position, &view_position);
    vu0_light_transform_direction(&world, &unk230, &direction);
    vu0_light_transform_direction(rotation, &direction, &unk240);
    vu0_light_transform_direction(&world, &unk260, &direction);
    vu0_light_transform_direction(rotation, &direction, &unk270);
    vu0_load_vf1(&unk240);
    unk280.x = 0.5f * unk270.x;
    unk280.y = 0.5f * unk270.y;
    unk280.z = 0.5f * unk270.z;
    vu0_light_start_normalize_vf1();
    view_position.w = radius * radius;
    vu0_light_store_normalized_vf1(&axis);
}
}

/**
 * @brief Work out the vector from a point to the light, falling off with distance.
 * @param point Point being lit.
 * @param normal Unused.
 * @return Light vector at unk220.
 */
const LibVector4* LibClass173750::func_slot88(const LibVector4* point, const LibVector4* normal)
{
    vu0_light_load_point(point, &view_position, &unk230);
    vu0_light_point_vector(&unk220);
    return &unk220;
}

/**
 * @brief Transform the light's position into the view's space.
 * @param matrix View matrix.
 * @param rotation Unused.
 */
void LibClass173750::func_slot84(const LibMatrix44Value* matrix, const LibMatrix44Value* rotation)
{
    LibVector4 position;

    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    position.x = transform.m[0][3];
    position.y = transform.m[1][3];
    position.z = transform.m[2][3];
    position.w = 1.0f;
    vu0_transform_emission_point(matrix, &position, &view_position);
    unk230.w = 25.0f;
}

/**
 * @brief Scale a normal by the light's factors.
 * @param point Unused.
 * @param normal Normal at the point.
 * @return Light vector at unk220.
 */
const LibVector4* LibClass1737E0::func_slot88(const LibVector4* point, const LibVector4* normal)
{
    vu0_light_load_normal(normal, &unk230);
    vu0_light_scale_normal(&unk220);
    return &unk220;
}

extern "C" {

/**
 * @brief Pick a random point: unk260 plus unk230 plus a random fraction of axis, per component.
 * @param light Light whose unk270 receives the point.
 * @return The point (unk270).
 */
extern "C" LibVector4* func_00434330(LibClass173630* light)
{
    light->unk270.x = light->unk260.x + (light->unk230.x + light->axis.x * lib_light_random_fraction());
    light->unk270.y = light->unk260.y + (light->unk230.y + light->axis.y * lib_light_random_fraction());
    light->unk270.z = light->unk260.z + (light->unk230.z + light->axis.z * lib_light_random_fraction());
    return &light->unk270;
}
}

/**
 * @brief Turn both directions into the view's space and halve the second.
 * @param matrix Unused.
 * @param rotation View matrix with its rows normalised.
 */
void LibClass173870::func_slot84(const LibMatrix44Value* matrix, const LibMatrix44Value* rotation)
{
    LibVector4 direction;

    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    LibMatrix44Value world(*get_transposed_transform(this));
    vu0_normalize_rows_xyz(&world);
    vu0_light_transform_direction(&world, &unk220, &direction);
    vu0_light_transform_direction(rotation, &direction, &unk230);
    vu0_light_transform_direction(&world, &unk240, &direction);
    vu0_light_transform_direction(rotation, &direction, &unk250);
    unk260.x = 0.5f * unk250.x;
    unk260.y = 0.5f * unk250.y;
    unk260.z = 0.5f * unk250.z;
}

/**
 * @brief Turn the direction into the view's space.
 * @param matrix Unused.
 * @param rotation View matrix with its rows normalised.
 */
void LibClass173900::func_slot84(const LibMatrix44Value* matrix, const LibMatrix44Value* rotation)
{
    LibVector4 direction;

    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    LibMatrix44Value world(*get_transposed_transform(this));
    vu0_normalize_rows_xyz(&world);
    vu0_light_transform_direction(&world, &unk220, &direction);
    vu0_light_transform_direction(rotation, &direction, &unk230);
}

extern "C" {

/** Partial pointer list of lights; its data comes before the vptr. */
typedef struct LibLightPointerList
{
    s16 capacity;
    s16 count;
    LibClass1736C0** lights;
    u8 unk08[8];
    LibVector4 ambient;
    u8 has_positional;
} LibLightPointerList;

/**
 * @brief Add up the light vectors the list's switched-on lights give at a point.
 * @param list Lights.
 * @param point Point being lit.
 * @param normal Normal at the point.
 * @param result Receives the sum.
 */
void func_004348E0(LibLightPointerList* list, const LibVector4* point, const LibVector4* normal, LibVector4* result)
{
    clear_vector(result);
    s32 count = list->count;

    for (s32 i = 0; i < count; i++)
    {
        LibClass1736C0* light = list->lights[i];

        if (light->kind)
        {
            const LibVector4* vector = light->func_slot88(point, normal);
            result->x += vector->x;
            result->y += vector->y;
            result->z += vector->z;
        }
    }
}

/**
 * @brief Bring a transform's matrices up to date, put every light in the list into its space, and sum the lights of
 *        kind zero, which don't depend on the point, into the list's ambient vector.
 * @param list Lights.
 * @param source Transform the lights are brought into.
 */
void func_004349D0(LibLightPointerList* list, LibTransform* source)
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
    const FieldVec4A& zero = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    copy_vector(&list->ambient, (const LibVector4*)&zero);
    list->has_positional = 0;
    s32 count = list->count;

    for (s32 i = 0; i < count; i++)
    {
        LibClass1736C0* light = list->lights[i];
        light->func_slot84(inverse, &normalized);

        if (!light->kind)
        {
            const LibVector4* vector = light->func_slot88(0, 0);
            list->ambient.x += vector->x;
            list->ambient.y += vector->y;
            list->ambient.z += vector->z;
        }
        else
        {
            list->has_positional = 1;
        }
    }
}

s32 func_00434F20(void* object)
{
    return 6;
}
}
