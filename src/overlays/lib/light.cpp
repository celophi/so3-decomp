#include "angle.h"
#include "ee.h"
#include "gs.h"
#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/segment_vu0.h"
#include "overlays/lib/box_cull_vu0.h"
#include "overlays/lib/light.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/trig_vu0.h"
#include "overlays/lib/vector_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/scene.h"
#include "main/resident_data.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "clamp.h"
#include "overlays/lib/vector_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/counted_list_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/text_widget_inlines.h"
#include "overlays/lib/look_at_transform_inlines.h"

/** @brief Destroy the light and its look-at transform. */
LibLight::~LibLight()
{
}

/**
 * @brief Read a spotlight's position, direction, and the cosine and sine of its cone angle.
 * @param frame Receives the position (w 1), the direction, and the cosine and sine in x and y.
 */
void LibLight::lib_spot_light_get_frame(LibVector4* frame)
{
    LibVector4 value;

    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    value.x = transform.m[0][3];
    value.y = transform.m[1][3];
    value.z = transform.m[2][3];
    value.w = 1.0f;
    copy_vector(&frame[0], &value);
    value.x = transform.m[0][1];
    value.y = transform.m[1][1];
    value.z = transform.m[2][1];
    copy_vector(&frame[1], &value);
    lib_compute_sine_cosine_pair_degree9(DEGREES_TO_RADIANS * cone_angle, &value);
    frame[2].x = value.z;
    frame[2].y = value.w;
}

/**
 * @brief Copy another light's colour, frame, cone and flags.
 * @param source Light to copy.
 */
void LibLight::copy_light_state(const LibLight* source)
{
    copy_vector(&color, &source->color);
    copy_vector(&tinted_color, &source->tinted_color);
    copy_vector(&position, &source->position);
    copy_vector(&direction, &source->direction);
    cone_angle = source->cone_angle;
    packed_intensity = source->packed_intensity;
    range = source->range;
    unk26c = source->unk26c;
    unk270 = source->unk270;
    unk274 = source->unk274;
    outer_cone_angle = source->outer_cone_angle;
    cutoff_distance = source->cutoff_distance;
    cutoff_attenuation = source->cutoff_attenuation;
    unk284 = source->unk284;
    unk288 = source->unk288;
    unk289 = source->unk289;
    unk28a = source->unk28a;
    falloff = source->falloff;
    unk28c = source->unk28c;
    has_cutoff = source->has_cutoff;
    unk28e = source->unk28e;
    enabled = source->enabled;
    unk290 = source->unk290;
    unk291 = source->unk291;
    kind = source->kind;
    mask = source->mask;
}

/**
 * @brief Cache the spotlight's cone falloff terms from the cosines of its two half-angles.
 * @param light Spotlight to update.
 */
void lib_light_update_cone(LibLight* light)
{
    float outer = lib_cosine_degree9((DEGREES_TO_RADIANS / 2) * light->cone_angle);
    float inner = lib_cosine_degree9((DEGREES_TO_RADIANS / 2) * light->outer_cone_angle);
    outer *= outer;
    inner *= inner;
    float range = outer - inner;
    light->unk26c = inner;
    light->unk270 = 1.0f / range;
}

/** @brief Update the transform matrix if it isn't ready, then cache the position and direction from it. */
void LibLight::update_frame()
{
    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    position.x = transform.m[0][3];
    position.y = transform.m[1][3];
    position.z = transform.m[2][3];
    position.w = 1.0f;
    direction.x = transform.m[0][1];
    direction.y = transform.m[1][1];
    direction.z = transform.m[2][1];
    direction.w = 1.0f;
}

/** @brief Face the look-at target, if any, by turning the light's orientation towards it, then update the matrix. */
void LibLight::update_transform_matrix()
{
    transform_dirty = 1;

    if (look_at_target)
    {
        if (!look_at_target->matrix_ready)
        {
            look_at_target->update_transform_matrix();
        }

        LibTransform::update_transform_matrix();
        matrix_ready = 0;

        LibVector4 target;
        LibVector4 angles;
        LibVector4 orientation;
        const LibTransform* target_transform = look_at_target;
        target.x = target_transform->transform.m[0][3];
        target.y = target_transform->transform.m[1][3];
        target.z = target_transform->transform.m[2][3];
        target.w = 1.0f;
        angles.x = transform.m[0][3];
        angles.y = transform.m[1][3];
        angles.z = transform.m[2][3];
        angles.w = 1.0f;
        angles.lib_direction_angles_xy(&target, roll_angle);
        orientation.func_004CDBC0(&angles);
        copy_orientation(&orientation);
    }

    LibTransform::update_transform_matrix();
}

/**
 * @brief Return how strongly a spotlight lights a point: zero behind it, rising to one inside its inner cone.
 * @param point Point to light.
 * @return Falloff from zero to one.
 */
float LibLight::func_004C9D80(const LibVector4* point)
{
    LibVector4 offset;
    LibVector4 axis;
    offset.x = point->x - position.x;
    offset.y = point->y - position.y;
    offset.z = point->z - position.z;
    vu0_load_vf20(&offset);
    axis.x = direction.x;
    vu0_light_start_normalize_vf20();
    axis.y = direction.y;
    axis.z = direction.z;
    vu0_light_store_normalized_vf20(&offset);
    float cosine = offset.x * axis.x + offset.y * axis.y + offset.z * axis.z;

    if (cosine <= 0.0f)
    {
        return 0.0f;
    }

    float value = unk270 * (cosine * cosine - unk26c);
    value = ee_max(value, 0.0f);
    value = ee_min(value, 1.0f);
    return value;
}

/**
 * @brief Return one row of a light's transform.
 * @param light Light.
 * @param axis Row index.
 * @return The row's four values.
 */
static inline const float* light_row(const LibLight* light, s32 axis)
{
    return light->transform.m[axis];
}

/**
 * @brief Read one coordinate of a light's position.
 * @param light Light.
 * @param axis Axis index.
 * @return The translation along the axis.
 */
static inline float light_translation(const LibLight* light, s32 axis)
{
    return light_row(light, axis)[3];
}

/**
 * @brief Return the direction a light shines on a point: from the light's position for point and spot kinds when
 *        it has one, otherwise its own direction.
 * @param out Receives the unit direction.
 * @param point Point being lit.
 */
void LibLight::func_004C9E80(LibVector4* out, const LibVector4* point)
{
    if ((kind & 3) && unk288)
    {
        out->x = point->x - light_translation(this, 0);
        out->y = point->y - light_translation(this, 1);
        out->z = point->z - light_translation(this, 2);
        lib_normalize_vector3(&out->x);
    }
    else
    {
        copy_vector(out, &direction);
    }
}

/**
 * @brief Read a light's direction (its transform's y axis) from its current transform matrix.
 * @param light Light.
 */
void LibVector4::lib_light_get_direction(LibLight* light)
{
    const LibMatrix44Value* matrix = light->get_transform_matrix();
    LibVector4 axis;
    axis.x = matrix->m[0][1];
    axis.y = matrix->m[1][1];
    axis.z = matrix->m[2][1];
    axis.w = 1.0f;
    copy_vector(this, &axis);
}

void lib_compute_sine_cosine_pair_degree9(float angle, LibVector4* output);

float lib_cosine_degree9(float angle);
