#include "angle.h"
#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/look_at_transform_inlines.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/height_grid.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "main/debug.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "vu0.h"
#include "ee.h"
#include "main/resident_data.h"

/** Number of A+D register writes that fill an object after its GIF tag. */
#define LIB_AD_WRITE_COUNT(type) ((sizeof(type) - sizeof(GsGifTag)) / sizeof(unsigned __int128))

/**
 * @brief Body of set_scale, which initialize also inlines.
 * @param unk3C77 Stored at 0x3C77.
 * @param scale_x Horizontal scale.
 * @param scale_y Vertical scale.
 * @param unk3C70 Stored at 0x3C70.
 */
inline void LibCameraContext::apply_scale(u8 unk3C77, float scale_x, float scale_y, s16 unk3C70)
{
    display_area.scale_x = scale_x;
    display_area.scale_y = scale_y;
    display_area.scaled = !(scale_x == 1.0f && scale_y == 1.0f);
    display_area.unk17 = unk3C77;
    unk3E65 = 0;
    unk3E66 = 0;
    unk3E68 = 0;
    display_area.unk10 = unk3C70;

    if (display_area.scaled)
    {
        lib_start_register_list(&buffers[1].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDrawEnvironment));
    }

    resize_display_area();
}

// TODO: The camera's destructor inlines its base's, which text_0046AE20 and other modules keep out of line, so the
// base destructor is only inline in this unit.
inline LibLookAtTransform::~LibLookAtTransform()
{
}

/**
 * @brief Sample the grid's height under a world position, filling holes from neighbouring corners.
 * @param object Grid transform.
 * @param position World position.
 * @return World height at the position, or the transform's height when the position is off the grid or on a hole.
 */
extern "C" float func_004E7250(LibClass175530* object, const LibVector4* position)
{
    s32 column;
    s32 row;
    LibVector4 local;
    LibVector4 translation;
    LibVector4 scales;

    object->out_of_range = 0;

    if (!object->matrix_ready)
    {
        object->update_transform_matrix();
        object->world_to_local = func_004CF0B0(*object->get_transform_matrix());
    }

    vu0_dot_matrix_rows(&object->world_to_local, position, &local);
    float min_x = object->grid->min_x;
    float min_z = object->grid->min_z;
    float max_x = object->grid->max_x;
    float max_z = object->grid->max_z;

    if (local.x < min_x || !(local.x < max_x) || local.z < min_z || !(local.z < max_z))
    {
        object->out_of_range = 1;
        return 0.0f;
    }

    const float* row0 = object->transform.m[0];
    const float* row1 = object->transform.m[1];
    const float* row2 = object->transform.m[2];
    translation.x = row0[3];
    translation.y = row1[3];
    translation.z = row2[3];
    translation.w = 1.0f;
    vu0_start_microprogram_7f0_rows(&object->transform);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);

    float cell_width = object->grid->cell_width;
    float cell_depth = object->grid->cell_depth;
    column = (local.x - min_x) / cell_width;
    row = (local.z - min_z) / cell_depth;
    s32 left = min_x + (float)(column * object->grid->cell_width);
    s32 top = min_z + (float)(row * object->grid->cell_depth);
    float dx = local.x - left;
    float dz = local.z - top;
    s16* heights = object->grid->heights;
    s16 near_left = heights[column + row * object->grid->stride];
    s16 near_right = heights[(column + 1) + row * object->grid->stride];
    s16 far_left = heights[column + (row + 1) * object->grid->stride];
    s16 far_right = heights[(column + 1) + (row + 1) * object->grid->stride];

    if (near_left == LIB_HEIGHT_GRID_HOLE)
    {
        if (near_right < LIB_HEIGHT_GRID_HOLE)
        {
            near_left = near_right;
        }
        else if (far_left < LIB_HEIGHT_GRID_HOLE)
        {
            near_left = far_left;
        }
    }

    if (near_right == LIB_HEIGHT_GRID_HOLE)
    {
        if (near_left < LIB_HEIGHT_GRID_HOLE)
        {
            near_right = near_left;
        }
        else if (far_right < LIB_HEIGHT_GRID_HOLE)
        {
            near_right = far_right;
        }
    }

    if (far_left == LIB_HEIGHT_GRID_HOLE)
    {
        if (near_left < LIB_HEIGHT_GRID_HOLE)
        {
            far_left = near_left;
        }
        else if (far_right < LIB_HEIGHT_GRID_HOLE)
        {
            far_left = far_right;
        }
    }

    if (far_right == LIB_HEIGHT_GRID_HOLE)
    {
        if (near_right < LIB_HEIGHT_GRID_HOLE)
        {
            far_right = near_right;
        }
        else if (far_left < LIB_HEIGHT_GRID_HOLE)
        {
            far_right = far_left;
        }
    }

    if (near_left == LIB_HEIGHT_GRID_HOLE || near_right == LIB_HEIGHT_GRID_HOLE || far_left == LIB_HEIGHT_GRID_HOLE ||
        far_right == LIB_HEIGHT_GRID_HOLE)
    {
        object->out_of_range = 1;
        return translation.y;
    }

    float near_left_height = near_left;
    float near_right_height = near_right;
    float far_left_height = far_left;
    float far_right_height = far_right;
    float height = (near_right_height * (dx * (cell_depth - dz)) +
                    near_left_height * ((cell_width - dx) * (cell_depth - dz)) + far_left_height * (dz * (cell_width - dx)) +
                    far_right_height * (dx * dz)) /
                   (cell_width * cell_depth);
    return translation.y + height * scales.y;
}

LibLightList::~LibLightList()
{
}

/**
 * @brief Return the list's kind.
 * @return Eight.
 */
s32 LibLightList::get_default_list_kind()
{
    return 8;
}

/**
 * @brief Give each enabled spotlight its own bit (8 up to 31) in its mask, then set that bit on every model in the
 * renderer that shares one of the light's groups and whose bounding sphere reaches into the light's cone.
 * @param renderer Renderer whose models are tested.
 */
void LibLightList::assign_spot_lights(LibRenderer* renderer)
{
    if (unk382 != 0)
    {
        u32 bit = 0x100;
        LibListSentinel* node = &sentinel;

        for (;;)
        {
            node = node->next;

            if (at_list_end(&sentinel, node))
            {
                break;
            }

            LibLight* light = static_cast<LibLight*>(node);

            if (light->enabled && light->kind == LIB_LIGHT_KIND_SPOT)
            {
                u32 groups = light->mask;
                LibVector4 frame[3];
                light->mask = bit | (groups & 0xFF);
                lib_spot_light_get_frame(light, frame);
                vu0_spot_light_load(frame);
                LibListSentinel* other = &renderer->sentinel;

                for (;;)
                {
                    other = other->next;

                    if (at_list_end(&renderer->sentinel, other))
                    {
                        break;
                    }

                    LibColorModel* model = static_cast<LibColorModel*>(other);

                    if (model->draw_flags & 0x59)
                    {
                        continue;
                    }

                    u32 type = model->type_id;

                    if ((type >> 8) != 1 && type != 0x400)
                    {
                        continue;
                    }

                    u32 old_lights = model->light_mask;
                    model->light_mask = ~bit & old_lights;

                    if (!(groups & model->light_mask))
                    {
                        continue;
                    }

                    LibVector4 terms[2];
                    vu0_spot_light_measure(model->get_bounding_sphere());
                    vu0_spot_light_store_distance(terms);

                    if (!(terms[0].x <= terms[0].w))
                    {
                        vu0_spot_light_axis_terms();
                        vu0_spot_light_store_axis_terms(terms);

                        if (terms[0].y < terms[1].x || terms[1].y < 0.0f)
                        {
                            vu0_spot_light_edge_terms();
                            vu0_spot_light_store_edge_terms(terms);

                            if (terms[0].y < 0.0f || terms[1].y < 0.0f)
                            {
                                continue;
                            }
                        }
                    }

                    u32 lights = model->light_mask;
                    model->light_mask = bit | lights;
                }

                bit <<= 1;

                if (!(bit & ~0xFF))
                {
                    break;
                }
            }
        }
    }
}

/**
 * @brief Work out how strongly a local light reaches a model: its range over the distance from the light to the
 *        surface of the model's bounding sphere.
 * @param light Light.
 * @param sphere Model's bounding sphere.
 * @param position Light position.
 * @return Attenuation; the distance is at least 0.01.
 */
static inline float lib_local_light_attenuation(LibLight* light, LibVector4* sphere, LibVector4* position)
{
    float range = light->unk268;
    float radius = sphere->w;
    LibVector4 squared;
    vu0_light_load_offset(sphere, position);
    vu0_light_store_offset_squared(&squared);
    return range / ee_max(ee_sqrt(squared.x + squared.y + squared.z) - radius, 0.01f);
}

/**
 * @brief Keep the position of the brightest shadow-casting local light.
 * @param lights Light list.
 * @param light Light.
 * @param position Light position.
 */
static inline void lib_light_list_track_brightest(LibLightList* lights, LibLight* light, const FieldVec4A* position)
{
    if (light->unk290)
    {
        float level = light->packed_intensity;

        if (lights->unk374 < level)
        {
            lights->unk374 = level;
            lights->unk350 = *reinterpret_cast<const unsigned __int128*>(position);
            lights->unk380 = 1;
            lights->unk381 = 1;
        }
    }
}

/**
 * @brief Keep the position of the brightest shadow-casting local light, read from the light.
 * @param lights Light list.
 * @param light Light.
 */
static inline void lib_light_list_track_brightest(LibLightList* lights, LibLight* light)
{
    const FieldVec4A* position = reinterpret_cast<const FieldVec4A*>(&light->position);
    lib_light_list_track_brightest(lights, light, position);
}

/**
 * @brief Append a light to a model's shadow light list, which holds four.
 * @param shadow Shadow light list, or null.
 * @param light Light.
 */
static inline void lib_shadow_light_add(LibShadowLightList* shadow, LibLight* light)
{
    if (shadow != 0 && shadow->count < 4)
    {
        shadow->lights[shadow->count] = light;
        reinterpret_cast<float*>(shadow->unk18)[shadow->count] = light->packed_intensity;
        float scale = light->unk284;
        shadow->weights[shadow->count] = light->packed_intensity * scale;
        shadow->unk04[shadow->count] = light->unk28c;
        shadow->count++;
    }
}

/**
 * @brief Light a model with the list's local lights.
 * @param lights Light list.
 * @param sphere Model's bounding sphere.
 * @param color Model colour, lit in place.
 * @param position Model position.
 * @param mask Model's light mask.
 * @param shadow_lights Model's shadow light list to fill, or null.
 */
extern "C" void func_004E7AA0(LibLightList* lights, LibVector4* sphere, LibVector4* color, FieldVec4B* position,
                              u32 mask, LibShadowLightList* shadow_lights)
{
    lights->unk37d = 0;
    lights->unk37c = 0;
    func_004CFF80(&lights->unk240);
    LibLight* points[3];
    LibLight* spots[3];
    float point_levels[3];
    LibLight* cones[2];
    LibLight* directionals[2];
    float cone_levels[2];
    points[0] = 0;
    points[1] = 0;
    points[2] = 0;
    point_levels[0] = 0.0f;
    point_levels[1] = 0.0f;
    point_levels[2] = 0.0f;
    cones[0] = 0;
    cones[1] = 0;
    cone_levels[0] = 0.0f;
    cone_levels[1] = 0.0f;
    LibListSentinel* node = &lights->sentinel;
    s32 spot_count = 0;
    s32 directional_count = 0;

    for (;;)
    {
        node = node->next;

        if (at_list_end(&lights->sentinel, node))
        {
            break;
        }

        LibLight* light = static_cast<LibLight*>(node);

        if (!light->enabled)
        {
            continue;
        }

        u32 groups = light->mask;

        if (!(mask & groups))
        {
            continue;
        }

        groups &= ~0xFF;

        if (groups != 0 && !(groups & mask))
        {
            continue;
        }

        if (!(light->kind & 4) || ((mask & 1) && light->unk28e))
        {
            continue;
        }

        if (light->unk28a)
        {
            if ((light->kind & 3) == 2)
            {
                if (directional_count < 2)
                {
                    directionals[directional_count++] = light;

                    if (spot_count == 3 && directional_count == 2)
                    {
                        break;
                    }
                }
            }
            else if ((light->kind & 3) == 1 && spot_count < 3)
            {
                spots[spot_count++] = light;

                if (spot_count == 3 && directional_count == 2)
                {
                    break;
                }
            }

            continue;
        }

        float level;
        float intensity = light->color.w;

        if ((light->kind & 3) == 2)
        {
            LibVector4* where = reinterpret_cast<LibVector4*>(&light->position);
            FieldVec4B axis;
            axis.x = light->transform.m[0][1];
            axis.y = light->transform.m[1][1];
            axis.z = light->transform.m[2][1];
            axis.w = 1.0f;

            if (sphere->w + lib_dot_point_offset(sphere, reinterpret_cast<LibVector4*>(&axis), where) < 0.0f)
            {
                continue;
            }

            float attenuation = lib_local_light_attenuation(light, sphere, where);
            level = intensity * attenuation;
            light->packed_intensity = level;

            if (light->unk28d && !(light->unk280 < attenuation))
            {
                continue;
            }

            level = ee_abs(level);

            if (!(cone_levels[1] < level) || level < light->unk274)
            {
                continue;
            }

            for (s32 i = 0; i < 2; i++)
            {
                if (cone_levels[i] < level)
                {
                    if (i == 0)
                    {
                        cone_levels[1] = cone_levels[0];
                        cones[1] = cones[0];
                    }

                    cone_levels[i] = level;
                    cones[i] = light;
                    break;
                }
            }
        }
        else
        {
            float attenuation = lib_local_light_attenuation(light, sphere, reinterpret_cast<LibVector4*>(&light->position));
            level = intensity * attenuation;

            if (light->unk28d && !(light->unk280 < attenuation))
            {
                continue;
            }

            light->packed_intensity = level;
            level = ee_abs(level);

            if (!(point_levels[2] < level) || level < light->unk274)
            {
                continue;
            }

            for (s32 i = 0; i < 3; i++)
            {
                if (point_levels[i] < level)
                {
                    for (s32 j = 2; j > i; j--)
                    {
                        point_levels[j] = point_levels[j - 1];
                        points[j] = points[j - 1];
                    }

                    point_levels[i] = level;
                    points[i] = light;
                    break;
                }
            }
        }
    }

    lights->unk37c = 0;
    s32 slot;

    for (slot = 0; slot < spot_count; slot++)
    {
        LibLight* light = spots[slot];
        lib_shadow_light_add(shadow_lights, light);
        FieldVec4A* where = reinterpret_cast<FieldVec4A*>(&light->position);
        // TODO: The game also stores the position to the stack and never reads it; a copy built from the
        // assignment is the only thing I've found that does that.
        FieldVec4A copy(*reinterpret_cast<FieldVec4A*>(&lights->unk210[slot]) = *where);
        float intensity = light->color.w;
        float* reds = lights->unk240.m[0];
        float* greens = lights->unk240.m[1];
        float* blues = lights->unk240.m[2];
        reds[slot] = light->tinted_color.x * intensity;
        greens[slot] = light->tinted_color.y * intensity;
        blues[slot] = light->tinted_color.z * intensity;
        lights->unk37c++;

        lib_light_list_track_brightest(lights, light, where);

        reinterpret_cast<float*>(&lights->unk280)[slot] = light->unk268;
    }

    s32 i;

    for (i = 0; slot < 3; slot++)
    {
        LibLight* light = points[i++];

        if (light != 0)
        {
            lib_shadow_light_add(shadow_lights, light);
            FieldVec4A* where = reinterpret_cast<FieldVec4A*>(&light->position);
            FieldVec4A copy(*reinterpret_cast<FieldVec4A*>(&lights->unk210[slot]) = *where);
            float intensity = light->color.w;
            float* reds = lights->unk240.m[0];
            float* greens = lights->unk240.m[1];
            float* blues = lights->unk240.m[2];
            reds[slot] = light->tinted_color.x * intensity;
            greens[slot] = light->tinted_color.y * intensity;
            blues[slot] = light->tinted_color.z * intensity;
            reinterpret_cast<float*>(&lights->unk280)[slot] = light->unk268;

            lib_light_list_track_brightest(lights, light, where);

            lights->unk37c++;
        }
    }

    lights->unk37d = 0;

    for (slot = 0; slot < directional_count; slot++)
    {
        LibLight* light = directionals[slot];
        lib_shadow_light_add(shadow_lights, light);
        *reinterpret_cast<FieldVec4B*>(&lights->unk2b0[slot]) = *reinterpret_cast<FieldVec4A*>(&light->position);
        float* direction = reinterpret_cast<float*>(&lights->unk290[slot]);
        direction[0] = light->transform.m[0][1];
        direction[1] = light->transform.m[1][1];
        direction[2] = light->transform.m[2][1];
        direction[3] = 1.0f;
        direction[0] = -direction[0];
        direction[1] = -direction[1];
        direction[2] = -direction[2];
        float intensity = light->color.w;
        float* scaled = reinterpret_cast<float*>(&lights->unk2d0[slot]);
        scaled[0] = color->x * (light->tinted_color.x * intensity);
        scaled[1] = color->y * (light->tinted_color.y * intensity);
        scaled[2] = color->z * (light->tinted_color.z * intensity);
        float* range = reinterpret_cast<float*>(&lights->unk2f0[slot]);
        range[0] = light->unk26c;
        range[1] = light->unk270;
        range[2] = light->unk268;

        lib_light_list_track_brightest(lights, light);

        lights->unk37d++;
    }

    for (i = 0; slot < 2; slot++)
    {
        LibLight* light = cones[i++];

        if (light != 0)
        {
            lib_shadow_light_add(shadow_lights, light);
            *reinterpret_cast<FieldVec4B*>(&lights->unk2b0[slot]) = *reinterpret_cast<FieldVec4A*>(&light->position);
            float* direction = reinterpret_cast<float*>(&lights->unk290[slot]);
            direction[0] = light->transform.m[0][1];
            direction[1] = light->transform.m[1][1];
            direction[2] = light->transform.m[2][1];
            direction[3] = 1.0f;
            direction[0] = -direction[0];
            direction[1] = -direction[1];
            direction[2] = -direction[2];
            float intensity = light->color.w;
            float* scaled = reinterpret_cast<float*>(&lights->unk2d0[slot]);
            scaled[0] = color->x * (light->tinted_color.x * intensity);
            scaled[1] = color->y * (light->tinted_color.y * intensity);
            scaled[2] = color->z * (light->tinted_color.z * intensity);
            float* range = reinterpret_cast<float*>(&lights->unk2f0[slot]);
            range[0] = light->unk26c;
            range[1] = light->unk270;
            range[2] = light->unk268;

            lib_light_list_track_brightest(lights, light);

            lights->unk37d++;
        }
    }

    if (lights->unk37c)
    {
        vu0_scale_matrix_rows(color, &lights->unk240, &lights->unk240);
    }
}

/**
 * @brief Return how far a light is from a point along an axis: (light position - point) . axis.
 * @param point Point being lit.
 * @param origin Light position.
 * @param axis Axis to measure along.
 * @return The distance along the axis.
 */
static inline float lib_light_axis_distance(const LibVector4* point, const LibVector4* origin, const LibVector4* axis)
{
    LibVector4 projected;
    vu0_light_load_axis(point, origin, axis);
    vu0_light_store_axis_distance(&projected);
    return projected.x;
}

/**
 * @brief Return the squared distance from a point to a light.
 * @param point Point being lit.
 * @param origin Light position.
 * @return The squared distance.
 */
static inline float lib_light_distance_squared(const LibVector4* point, const LibVector4* origin)
{
    LibVector4 squared;
    vu0_light_load_offset(point, origin);
    vu0_light_store_offset_squared(&squared);
    return squared.x + squared.y + squared.z;
}

/**
 * @brief Return a light's range over its range plus its distance along an axis.
 * @param light Light; unk268 is the range.
 * @param point Point being lit.
 * @param origin Light position.
 * @param axis Axis to measure along.
 * @return The attenuation.
 */
static inline float lib_light_axis_attenuation(const LibLight* light, const LibVector4* point, const LibVector4* origin,
                                              const LibVector4* axis)
{
    float range = light->unk268;
    LibVector4 projected;
    vu0_light_load_axis(point, origin, axis);
    vu0_light_store_axis_distance(&projected);
    return range / (projected.x + range);
}

/**
 * @brief Return a light's squared range over its squared range plus its squared distance along an axis.
 * @param light Light; unk268 is the range.
 * @param point Point being lit.
 * @param origin Light position.
 * @param axis Axis to measure along.
 * @return The attenuation.
 */
static inline float lib_light_axis_attenuation_squared(const LibLight* light, const LibVector4* point,
                                                      const LibVector4* origin, const LibVector4* axis)
{
    float range = light->unk268;
    LibVector4 projected;
    vu0_light_load_axis(point, origin, axis);
    range = range * range;
    vu0_light_store_axis_distance(&projected);
    return range / (range + projected.x * projected.x);
}

/**
 * @brief Return a light's range over the square root of its range plus the squared distance to a point.
 * @param light Light; unk268 is the range.
 * @param point Point being lit.
 * @param origin Light position.
 * @return The attenuation.
 */
static inline float lib_light_point_attenuation(const LibLight* light, const LibVector4* point, const LibVector4* origin)
{
    float range = light->unk268;
    LibVector4 squared;
    vu0_light_load_offset(point, origin);
    vu0_light_store_offset_squared(&squared);
    return ee_rsqrt(range, range + (squared.x + squared.y + squared.z));
}

/**
 * @brief Return a light's squared range over its squared range plus the squared distance to a point.
 * @param light Light; unk268 is the range.
 * @param point Point being lit.
 * @param origin Light position.
 * @return The attenuation.
 */
static inline float lib_light_point_attenuation_squared(const LibLight* light, const LibVector4* point,
                                                       const LibVector4* origin)
{
    float range = light->unk268;
    LibVector4 squared;
    vu0_light_subtract_offset(point, origin);
    range = range * range;
    vu0_light_store_squared(&squared);
    return range / (range + (squared.x + squared.y + squared.z));
}

/**
 * @brief Fill one entry of a model's shadow light list from a light.
 * @param shadow Shadow light list.
 * @param index Entry to fill.
 * @param light Light.
 */
static inline void lib_shadow_light_set(LibShadowLightList* shadow, s32 index, LibLight* light)
{
    shadow->lights[index] = light;
    reinterpret_cast<float*>(shadow->unk18)[index] = light->packed_intensity;
    float scale = light->unk284;
    shadow->weights[index] = light->packed_intensity * scale;
    shadow->unk04[index] = light->unk28c;
}

/**
 * @brief Write one light into the list's direction and colour matrices, and keep the brightest shadow-casting
 * light's direction.
 * @param lights Light list.
 * @param index Column (and direction row) to write.
 * @param light Light.
 * @param direction Direction the light shines on the model.
 */
static inline void lib_light_list_set_column(LibLightList* lights, s32 index, LibLight* light, LibVector4* direction)
{
    lights->unk90.m[index][0] = -direction->x;
    lights->unk90.m[index][1] = -direction->y;
    lights->unk90.m[index][2] = -direction->z;

    if (light->unk290)
    {
        float level = light->packed_intensity;

        if (lights->unk374 < level)
        {
            lights->unk374 = level;
            lights->unk350 = *reinterpret_cast<unsigned __int128*>(direction);
            lights->unk380 = 0;
            lights->unk381 = 1;
        }
    }

    float level = light->packed_intensity;
    float* reds = lights->unkd0.m[0];
    float* greens = lights->unkd0.m[1];
    float* blues = lights->unkd0.m[2];
    reds[index] = light->tinted_color.x * level;
    greens[index] = light->tinted_color.y * level;
    blues[index] = light->tinted_color.z * level;
}

/**
 * @brief Light a model with the list's directional lights.
 * @param lights Light list.
 * @param color Model colour, lit in place.
 * @param position Model position.
 * @param mask Model's light mask.
 * @param shadow_lights Model's shadow light list to fill, or null.
 */
extern "C" void func_004E8510(LibLightList* lights, LibVector4* color, FieldVec4B* position, u32 mask,
                              LibShadowLightList* shadow_lights)
{
    if (lights->unk37e || !(mask & lights->mask))
    {
        func_004CFF80(&lights->unkd0);
        lights->unk374 = 0.0f;
        LibLight* best[4];
        LibLight* list[4];
        float levels[4];
        LibListSentinel* node = &lights->sentinel;
        s32 count = 0;
        bool sorting = false;
        const LibVector4* point = reinterpret_cast<const LibVector4*>(position);

        if (lights->light_count > 4)
        {
            best[0] = 0;
            best[1] = 0;
            best[2] = 0;
            best[3] = 0;
            levels[0] = 0.0f;
            levels[1] = 0.0f;
            levels[2] = 0.0f;
            levels[3] = 0.0f;
            sorting = true;
        }

        for (;;)
        {
            node = node->next;

            if (at_list_end(&lights->sentinel, node))
            {
                break;
            }

            LibLight* light = static_cast<LibLight*>(node);

            if (!light->enabled || !(mask & light->mask))
            {
                continue;
            }

            if (!((mask & 1) && light->unk28e) && (light->kind & 4))
            {
                continue;
            }

            if (light->unk28a)
            {
                float falloff = 1.0f;

                if ((light->kind & 3) == 2)
                {
                    falloff = func_004C9D80(light, point);

                    if (falloff == 0.0f)
                    {
                        continue;
                    }
                }

                float intensity = light->color.w;

                if (light->unk289)
                {
                    u8 kind = light->unk28b;
                    const LibVector4* origin = reinterpret_cast<const LibVector4*>(&light->position);

                    if ((light->kind & 3) == 0)
                    {
                        LibVector4 axis;
                        axis.x = light->transform.m[0][1];
                        axis.y = light->transform.m[1][1];
                        axis.z = light->transform.m[2][1];
                        axis.w = 1.0f;
                        vu0_negate_xyz(&axis);

                        switch (kind)
                        {
                        case 0:
                            if (light->unk28d)
                            {
                                float range = light->unk268;
                                float projected = lib_light_axis_distance(point, origin, &axis);

                                if (!(light->unk280 < range / (projected + range)))
                                {
                                    continue;
                                }
                            }

                            light->packed_intensity = intensity * falloff;
                            break;
                        case 1:
                        {
                            float attenuation = lib_light_axis_attenuation(light, point, origin, &axis);

                            if (light->unk28d && !(light->unk280 < attenuation))
                            {
                                continue;
                            }

                            light->packed_intensity = attenuation * (intensity * falloff);
                            break;
                        }
                        case 2:
                        {
                            float attenuation = lib_light_axis_attenuation_squared(light, point, origin, &axis);

                            if (light->unk28d && !(light->unk280 < attenuation))
                            {
                                continue;
                            }

                            light->packed_intensity = attenuation * (intensity * falloff);
                            break;
                        }
                        default:
                            light->packed_intensity = intensity * falloff;
                            break;
                        }
                    }
                    else
                    {
                        switch (kind)
                        {
                        case 0:
                            if (light->unk28d)
                            {
                                float range = light->unk268;
                                float distance = lib_light_distance_squared(point, origin);
                                float threshold = light->unk280;

                                if (!(threshold < ee_rsqrt(range, range + distance)))
                                {
                                    continue;
                                }
                            }

                            light->packed_intensity = intensity * falloff;
                            break;
                        case 1:
                        {
                            float attenuation = lib_light_point_attenuation(light, point, origin);

                            if (light->unk28d && !(light->unk280 < attenuation))
                            {
                                continue;
                            }

                            light->packed_intensity = attenuation * (intensity * falloff);
                            break;
                        }
                        case 2:
                        {
                            float attenuation = lib_light_point_attenuation_squared(light, point, origin);

                            if (light->unk28d && !(light->unk280 < attenuation))
                            {
                                continue;
                            }

                            light->packed_intensity = attenuation * (intensity * falloff);
                            break;
                        }
                        default:
                            light->packed_intensity = intensity * falloff;
                            break;
                        }
                    }
                }
                else
                {
                    light->packed_intensity = intensity * falloff;
                }

                list[count++] = light;

                if (count >= 4)
                {
                    break;
                }

                continue;
            }

            float level;
            float falloff = 1.0f;
            float intensity = light->color.w;

            if ((light->kind & 3) == 2)
            {
                falloff = func_004C9D80(light, point);

                if (falloff < light->unk274)
                {
                    continue;
                }
            }

            u8 kind = light->unk28b;
            const LibVector4* origin = reinterpret_cast<const LibVector4*>(&light->position);

            if ((light->kind & 3) == 0)
            {
                const LibMatrix44Value* matrix = &light->transform;
                LibVector4 axis;
                axis.x = matrix_row(matrix, 0)->y;
                axis.y = matrix_row(matrix, 1)->y;
                axis.z = matrix_row(matrix, 2)->y;
                axis.w = 1.0f;
                vu0_negate_xyz_to(&axis, &axis);

                switch (kind)
                {
                case 0:
                {
                    float attenuation = lib_light_axis_attenuation(light, point, origin, &axis);

                    if (sorting)
                    {
                        level = attenuation * (falloff * intensity);
                    }

                    light->packed_intensity = falloff * intensity;

                    if (light->unk28d && !(light->unk280 < attenuation))
                    {
                        continue;
                    }

                    break;
                }
                case 1:
                {
                    float attenuation = lib_light_axis_attenuation(light, point, origin, &axis);
                    level = attenuation * (falloff * intensity);

                    if (light->unk289)
                    {
                        light->packed_intensity = level;
                    }
                    else
                    {
                        light->packed_intensity = falloff * intensity;
                    }

                    if (light->unk28d && !(light->unk280 < attenuation))
                    {
                        continue;
                    }

                    break;
                }
                case 2:
                {
                    float attenuation = lib_light_axis_attenuation_squared(light, point, origin, &axis);
                    level = attenuation * (falloff * intensity);

                    if (light->unk289)
                    {
                        light->packed_intensity = level;
                    }
                    else
                    {
                        light->packed_intensity = falloff * intensity;
                    }

                    if (light->unk28d && !(light->unk280 < attenuation))
                    {
                        continue;
                    }

                    break;
                }
                }
            }
            else
            {
                switch (kind)
                {
                case 0:
                {
                    float attenuation = lib_light_point_attenuation(light, point, origin);

                    if (sorting)
                    {
                        level = attenuation * (falloff * intensity);
                    }

                    light->packed_intensity = falloff * intensity;

                    if (light->unk28d && !(light->unk280 < attenuation))
                    {
                        continue;
                    }

                    break;
                }
                case 1:
                {
                    float attenuation = lib_light_point_attenuation(light, point, origin);
                    level = attenuation * (falloff * intensity);

                    if (light->unk289)
                    {
                        light->packed_intensity = level;
                    }
                    else
                    {
                        light->packed_intensity = falloff * intensity;
                    }

                    if (light->unk28d && !(light->unk280 < attenuation))
                    {
                        continue;
                    }

                    break;
                }
                case 2:
                {
                    float attenuation = lib_light_point_attenuation_squared(light, point, origin);
                    level = attenuation * (falloff * intensity);

                    if (light->unk289)
                    {
                        light->packed_intensity = level;
                    }
                    else
                    {
                        light->packed_intensity = falloff * intensity;
                    }

                    if (light->unk28d && !(light->unk280 < attenuation))
                    {
                        continue;
                    }

                    break;
                }
                }
            }

            if (sorting)
            {
                level = ee_abs(level);

                if (levels[3] < level && !(level < light->unk274))
                {
                    for (s32 i = 0; i < 4; i++)
                    {
                        if (levels[i] < level)
                        {
                            for (s32 j = 3; j > i; j--)
                            {
                                levels[j] = levels[j - 1];
                                best[j] = best[j - 1];
                            }

                            levels[i] = level;
                            best[i] = light;
                            break;
                        }
                    }
                }

                if (!(levels[3] < 1.0f))
                {
                    break;
                }
            }
            else
            {
                list[count++] = light;
            }
        }

        s32 slot;

        for (slot = 0; slot < count; slot++)
        {
            LibLight* light = list[slot];

            if (shadow_lights != 0)
            {
                lib_shadow_light_set(shadow_lights, slot, light);
            }

            LibVector4 direction;
            func_004C9E80(light, &direction, point);
            lib_light_list_set_column(lights, slot, light, &direction);
        }

        if (shadow_lights != 0)
        {
            shadow_lights->count = count;
        }

        if (sorting)
        {
            for (s32 i = 0; slot < 4; slot++)
            {
                LibLight* light = best[i++];

                if (light != 0)
                {
                    if (shadow_lights != 0)
                    {
                        lib_shadow_light_set(shadow_lights, slot, light);
                        shadow_lights->count++;
                    }

                    LibVector4 direction;
                    func_004C9E80(light, &direction, point);
                    lib_light_list_set_column(lights, slot, light, &direction);
                }
            }
        }

        vu0_scale_matrix_rows(color, &lights->unkd0, &lights->unk1d0);
    }
    else
    {
        vu0_scale_matrix_rows(color, lights->colors, &lights->unk1d0);
        copy_vector(reinterpret_cast<LibVector4*>(lights->unk90.m[0]), &lights->directions[0]);
        copy_vector(reinterpret_cast<LibVector4*>(lights->unk90.m[1]), &lights->directions[1]);
        copy_vector(reinterpret_cast<LibVector4*>(lights->unk90.m[2]), &lights->directions[2]);
        copy_vector(reinterpret_cast<LibVector4*>(lights->unk90.m[3]), &lights->directions[3]);

        if (shadow_lights != 0)
        {
            s32 count = lights->unk364_count;

            for (s32 i = 0; i < count; i++)
            {
                shadow_lights->lights[i] = lights->unk364[i];
                reinterpret_cast<float*>(shadow_lights->unk18)[i] = lights->unk364[i]->packed_intensity;
                shadow_lights->unk04[i] = lights->unk364[i]->unk28c;
                float scale = lights->unk364[i]->unk284;
                shadow_lights->weights[i] = lights->unk364[i]->packed_intensity * scale;
            }

            shadow_lights->count = lights->unk364_count;
        }
    }
}

/** @brief Update the listed nodes. */
void LibLightList::update()
{
    update_nodes();
}

// LibLightList's per-frame light update; the intensity test's abs.s is still coloured differently.
/**
 * @brief Light step run before the renderer tests its models: refresh the list's light matrices and sort its lights.
 * @param lights Light list.
 */
extern "C" void func_004E9290(LibLightList* lights)
{
    func_004CFF80(&lights->unk90);
    func_004CFF80(&lights->unkd0);
    LibCamera* camera = static_cast<LibCamera*>(lights->manager->current_display);

    if (camera == 0)
    {
        return;
    }

    float scale = 1.0f;
    float red = camera->unk260 * scale;
    float green = camera->unk264 * scale;
    float blue = camera->unk268 * scale;
    LibListSentinel* node = &lights->sentinel;
    bool dirty = false;
    lights->unk37e = 1;
    lights->has_local_lights = 0;
    lights->light_count = 0;
    lights->unk364_count = 0;

    for (;;)
    {
        node = node->next;

        if (at_list_end(&lights->sentinel, node))
        {
            break;
        }

        LibLight* light = static_cast<LibLight*>(node);

        float brightness = light->color.w;

        if (ee_abs(brightness) < 0.0001f)
        {
            light->enabled = 0;
            continue;
        }

        light->enabled = 1;
        light->update_frame();
        LibVector4 tinted;
        tinted.x = red * light->color.x;
        tinted.y = green * light->color.y;
        tinted.z = blue * light->color.z;
        copy_vector(&light->tinted_color, &tinted);

        if (light->kind & LIB_LIGHT_LOCAL)
        {
            lights->has_local_lights = 1;

            if (!light->unk28e)
            {
                continue;
            }
        }

        lights->light_count++;

        if (dirty)
        {
            continue;
        }

        if ((light->unk28b && light->unk289) || light->unk288)
        {
            dirty = true;
        }

        if (light->unk28e)
        {
            dirty = true;
        }

        if (light->unk290)
        {
            dirty = true;
        }
    }

    if (!dirty && lights->light_count <= 4)
    {
        func_004CFF80((LibMatrix44Value*)lights->directions);
        func_004CFF80((LibMatrix44Value*)lights->colors);
        lights->unk37e = 0;
        lights->mask = -1;
        s32 count = 0;
        LibListSentinel* packed = &lights->sentinel;

        for (;;)
        {
            packed = packed->next;

            if (at_list_end(&lights->sentinel, packed))
            {
                break;
            }

            LibLight* light = static_cast<LibLight*>(packed);

            if (!light->enabled || (light->kind & LIB_LIGHT_LOCAL))
            {
                continue;
            }

            LibVector4 direction;
            lib_light_get_direction(&direction, light);
            lights->directions[count].x = -direction.x;
            lights->directions[count].y = -direction.y;
            lights->directions[count].z = -direction.z;
            float intensity = light->color.w;
            float* reds = lights->colors[0];
            float* greens = lights->colors[1];
            float* blues = lights->colors[2];
            reds[count] = light->tinted_color.x * intensity;
            greens[count] = light->tinted_color.y * intensity;
            blues[count] = light->tinted_color.z * intensity;

            if (light->unk28c)
            {
                lights->unk364[lights->unk364_count++] = light;
            }

            u32 light_mask = light->mask;
            lights->mask &= light_mask;
            count++;
            light->packed_intensity = intensity;

            if (count == 4)
            {
                break;
            }
        }
    }

    vu0_multiply_xyzw(&lights->unk340, &lights->unk320, &lights->unk330);
}

/** @brief Start with no lights, a (0, 0, 0, 1) ambient colour and white light scales. */
LibLightList::LibLightList()
{
    unk310 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk320 = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    unk330 = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    unk382 = 1;
}
