#include "angle.h"
#include "ee.h"
#include "gs.h"
#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/segment_vu0.h"
#include "overlays/lib/box_cull_vu0.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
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

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

// TODO: The container's destructor inlines LibCallbackTransform's, which text_0044ABE0 keeps out of line, so the base
// destructor is only inline in this unit.
inline LibCallbackTransform::~LibCallbackTransform()
{
}

/** @brief Delete the attached list object, then destroy the drawing widget. */
inline LibTextWidget::~LibTextWidget()
{
    if (unkfc != 0)
    {
        delete unkfc;
        unkfc = 0;
    }
}

// TODO: The light's destructor inlines its base's, which text_0046AE20 keeps out of line, so the base destructor is
// only inline in this unit.
/** @brief Destroy the look-at transform. */
inline LibLookAtTransform::~LibLookAtTransform()
{
}

/** @brief Destroy the light and its look-at transform. */
LibLight::~LibLight()
{
}

/**
 * @brief Read a spotlight's position, direction, and the cosine and sine of its cone angle.
 * @param light Spotlight; its transform matrix is updated first if it isn't ready.
 * @param frame Receives the position (w 1), the direction, and the cosine and sine in x and y.
 */
extern "C" void lib_spot_light_get_frame(LibLight* light, LibVector4* frame)
{
    LibVector4 value;

    if (!light->matrix_ready)
    {
        light->update_transform_matrix();
    }

    value.x = light->transform.m[0][3];
    value.y = light->transform.m[1][3];
    value.z = light->transform.m[2][3];
    value.w = 1.0f;
    copy_vector(&frame[0], &value);
    value.x = light->transform.m[0][1];
    value.y = light->transform.m[1][1];
    value.z = light->transform.m[2][1];
    copy_vector(&frame[1], &value);
    lib_compute_sine_cosine_pair_degree9(&value, DEGREES_TO_RADIANS * light->cone_angle);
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
    unk268 = source->unk268;
    unk26c = source->unk26c;
    unk270 = source->unk270;
    unk274 = source->unk274;
    unk278 = source->unk278;
    unk27c = source->unk27c;
    unk280 = source->unk280;
    unk284 = source->unk284;
    unk288 = source->unk288;
    unk289 = source->unk289;
    unk28a = source->unk28a;
    unk28b = source->unk28b;
    unk28c = source->unk28c;
    unk28d = source->unk28d;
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
extern "C" void func_004C9BA0(LibLight* light)
{
    float outer = lib_cosine_degree9((DEGREES_TO_RADIANS / 2) * light->cone_angle);
    float inner = lib_cosine_degree9((DEGREES_TO_RADIANS / 2) * light->unk278);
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
        lib_direction_angles_xy(&angles, &target, roll_angle);
        func_004CDBC0(&orientation, &angles);
        copy_orientation(&orientation);
    }

    LibTransform::update_transform_matrix();
}

/**
 * @brief Return how strongly a spotlight lights a point: zero behind it, rising to one inside its inner cone.
 * @param light Spotlight.
 * @param point Point to light.
 * @return Falloff from zero to one.
 */
extern "C" float func_004C9D80(LibLight* light, const LibVector4* point)
{
    LibVector4 offset;
    LibVector4 axis;
    offset.x = point->x - light->position.x;
    offset.y = point->y - light->position.y;
    offset.z = point->z - light->position.z;
    vu0_load_vf20(&offset);
    axis.x = light->direction.x;
    vu0_light_start_normalize_vf20();
    axis.y = light->direction.y;
    axis.z = light->direction.z;
    vu0_light_store_normalized_vf20(&offset);
    float cosine = offset.x * axis.x + offset.y * axis.y + offset.z * axis.z;

    if (cosine <= 0.0f)
    {
        return 0.0f;
    }

    float value = light->unk270 * (cosine * cosine - light->unk26c);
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
 * @param light Light.
 * @param out Receives the unit direction.
 * @param point Point being lit.
 */
extern "C" void func_004C9E80(LibLight* light, LibVector4* out, const LibVector4* point)
{
    if ((light->kind & 3) && light->unk288)
    {
        out->x = point->x - light_translation(light, 0);
        out->y = point->y - light_translation(light, 1);
        out->z = point->z - light_translation(light, 2);
        lib_normalize_vector3(&out->x);
    }
    else
    {
        copy_vector(out, &light->direction);
    }
}

/**
 * @brief Read a light's direction (its transform's y axis) from its current transform matrix.
 * @param out Receives the direction, w one.
 * @param light Light.
 */
extern "C" void lib_light_get_direction(LibVector4* out, LibLight* light)
{
    const LibMatrix44Value* matrix = light->get_transform_matrix();
    LibVector4 axis;
    axis.x = matrix->m[0][1];
    axis.y = matrix->m[1][1];
    axis.z = matrix->m[2][1];
    axis.w = 1.0f;
    copy_vector(out, &axis);
}
extern "C" void lib_compute_sine_cosine_pair_degree9(LibVector4* output, float angle);
extern "C" float lib_cosine_degree9(float angle);
