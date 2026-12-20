#include "angle.h"
#include "ee.h"
#include "gs.h"
#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/segment_vu0.h"
#include "overlays/lib/box_cull_vu0.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/light_glare.h"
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

struct LibVectorField850View
{
    u8 pad00[0x850];
    LibVector4 value850;
};

/**
 * Extra shadow model a LibShadowModelCopy keeps for each light past its first (type LIB_SHADOW_COPY_LIGHT_MODEL_TYPE),
 * with vtables D_1787A0 and D_178854.
 */
class LibShadowCopyLightModel : public LibShadowModelCopy
{
public:
    /** @brief Create the shadow model with no light and no lifetime. */
    LibShadowCopyLightModel()
    {
        lifetime = 0;
        light_index = -1;
        type_id = LIB_SHADOW_COPY_LIGHT_MODEL_TYPE;
    }

    /** @brief Destroy the model. */
    virtual ~LibShadowCopyLightModel();

    /** @brief Draw the model the way a plain LibModel does. */
    virtual void render();

    /**
     * @brief Clear the packet-in-flight flag and mark the packet sent.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Set the light this shadow is drawn for.
     * @param index Light number in the caster's shadow light list.
     */
    void set_light_index(s8 index)
    {
        light_index = index;
    }

    /**
     * @brief Count one frame off the shadow's lifetime.
     * @return True when the lifetime ran out.
     */
    bool expire()
    {
        if (--lifetime == 0)
        {
            return true;
        }

        return false;
    }

    s8 light_index;
    s32 lifetime;
    u8 unk878[8];
};

/** @brief Destroy the model. */
LibShadowCopyLightModel::~LibShadowCopyLightModel()
{
}

/**
 * @brief Report no box-culling centre.
 * @param output Unused.
 * @return Zero.
 */
s32 LibShadowModelCopy::get_box_cull_center(void* output)
{
    return 0;
}

/**
 * @brief Return the before packet's size.
 * @return Eleven.
 */
s32 LibShadowModelCopy::get_before_packet_size()
{
    return 11;
}

/**
 * @brief Return the after packet's size.
 * @return One.
 */
s32 LibShadowModelCopy::get_after_packet_size()
{
    return 1;
}

extern LibMatrix44Value g_stepped_projection;
extern LibMatrix44Value g_stepped_clip;

/**
 * @brief Step the manager's current camera with Lib's two camera work buffers when the step is enabled.
 */
void LibDisplayManager::apply_screen_step()
{
    if (g_screen_step_enabled && current_display != 0)
    {
        static_cast<LibCamera*>(current_display)->build_stepped_matrices(g_screen_step, &g_stepped_projection, &g_stepped_clip);
    }
}

/**
 * @brief Chain the model's after block in with a DMA reference, unless the model has a display manager or g_screen_step_enabled
 *        is clear.
 * @param block Block address (uncached).
 * @param address Address of the model's draw packet.
 * @return End of what was written.
 */
s32 LibShadowModelCopy::build_after_packet(s32 block, s32 address)
{
    if (!g_screen_step_enabled)
    {
        return block;
    }

    if (display_manager)
    {
        return block;
    }

    *(u64*)block = DMA_TAG(10, DMA_TAG_ID_REF, address + 0x780);
    return block + 0x10;
}

/**
 * @brief Copy a matrix's four rows, each as one 128-bit value.
 * @param rows Destination rows.
 * @param matrix Matrix to copy.
 */
static inline void copy_matrix_rows(LibVector4* rows, const LibMatrix44Value* matrix)
{
    ((unsigned __int128*)rows)[0] = ((const unsigned __int128*)matrix)[0];
    ((unsigned __int128*)rows)[1] = ((const unsigned __int128*)matrix)[1];
    ((unsigned __int128*)rows)[2] = ((const unsigned __int128*)matrix)[2];
    ((unsigned __int128*)rows)[3] = ((const unsigned __int128*)matrix)[3];
}

/** One matrix and the VIF codes that unpack it into VU1 data memory. */
struct LibMatrixUpload
{
    union
    {
        u32 vif_codes[4];
        unsigned __int128 vif_qword;
    };

    LibVector4 rows[4];
};

/** Packet that uploads the two camera matrices ahead of a model's own packet. */
struct LibCameraMatrixPacket
{
    u64 dma_tag;
    u64 unk08;
    LibMatrixUpload first;
    LibMatrixUpload second;
};

/**
 * @brief Upload the two camera work matrices before the model's packet when it has no display manager of its own.
 * @param block Packet to write.
 * @param address Unused.
 * @return The end of the written packet.
 */
s32 LibShadowModelCopy::build_before_packet(s32 block, s32 address)
{
    if (!g_screen_step_enabled)
    {
        return block;
    }

    if (display_manager)
    {
        return block;
    }

    LibCameraMatrixPacket* packet = reinterpret_cast<LibCameraMatrixPacket*>(block);
    packet->dma_tag = DMA_TAG(10, DMA_TAG_ID_CNT, 0);
    packet->first.vif_qword = 0;
    packet->first.vif_codes[3] = VIF_UNPACK(VIF_UNPACK_V4_32, 4, 0x34);
    copy_matrix_rows(packet->first.rows, &g_stepped_projection);
    packet->second.vif_qword = 0;
    packet->second.vif_codes[3] = VIF_UNPACK(VIF_UNPACK_V4_32, 4, 0x3D);
    copy_matrix_rows(packet->second.rows, &g_stepped_clip);
    return block + sizeof(LibCameraMatrixPacket);
}

/** @brief Draw the model the way a plain LibModel does. */
void LibShadowCopyLightModel::render()
{
    LibModel::render();
}

/**
 * @brief Clear the packet-in-flight flag and mark the packet sent.
 * @param channel DMA channel; unused.
 */
void LibShadowCopyLightModel::complete_dma(u32 channel)
{
    dma_pending = 0;
    packet_done = 1;
}

/** @brief Draw the attached objects whose packets are built, then the model, or finish at once when it's hidden. */
void LibShadowModelCopy::render()
{
    for (s32 i = 2; i >= 0; i--)
    {
        LibTransformOwner* child = light_shadows[i];

        if (child && child->packet_built)
        {
            child->render();
        }
    }

    if (unk826)
    {
        LibModel::complete_dma(0);
    }
    else
    {
        LibModel::render();
    }
}

/**
 * @brief Make a copy of the model built from this one and linked to it.
 * @return The copy, or null when it couldn't be built.
 */
LibTransformOwner* LibShadowModelCopy::clone()
{
    LibShadowModelCopy* copy = new (0) LibShadowModelCopy;

    if (copy == 0)
    {
        return 0;
    }

    if (!copy->build_from(0, this))
    {
        return 0;
    }

    add_clone(copy);
    lib_object_set_list_kind(this, LIB_LIST_KIND_LATE_MODEL);
    return copy;
}

/**
 * @brief Build from a model of the source class, sharing its owner.
 * @param links Update list for the new model.
 * @param source Model to copy.
 * @return Nonzero on success.
 */
s32 LibShadowModelCopy::build_from_shadow(LibUpdateList* links, LibShadowModel* source)
{
    if (!LibModel::build_from(links, source))
    {
        return 0;
    }

    LibModel* owner = source->caster;
    caster = owner;
    owner->shadow_count++;
    fades_with_weight = source->fades_with_weight;
    fades_with_distance = source->fades_with_distance;
    max_lights = source->max_lights;
    plane_mode = source->plane_mode;
    sphere_radius_scale = source->sphere_radius_scale;
    copy_vector(&shadow_plane, &source->shadow_plane);
    strength = source->strength;
    distance_fade = source->distance_fade;
    return 1;
}

/**
 * @brief Build from another model of this class, sharing its owner.
 * @param links Update list for the new model.
 * @param source Model to copy.
 * @return Nonzero on success.
 */
s32 LibShadowModelCopy::build_from(LibUpdateList* links, LibShadowModelCopy* source)
{
    if (!LibModel::build_from(links, source))
    {
        return 0;
    }

    LibModel* owner = source->caster;
    caster = owner;
    owner->shadow_count++;
    dest_alpha_masked = source->dest_alpha_masked;
    dest_alpha_test = dest_alpha_masked ? 2 : 0;
    header_dirty = 1;
    fades_with_weight = source->fades_with_weight;
    fades_with_distance = source->fades_with_distance;
    max_lights = source->max_lights;
    plane_mode = source->plane_mode;
    sphere_radius_scale = source->sphere_radius_scale;
    shadow_plane.set(source->shadow_plane);
    strength = source->strength;
    distance_fade = source->distance_fade;
    plane_offset = source->plane_offset;
    set_ground_probe(source->probe_spread, source->probe_depth);
    return 1;
}

/**
 * @brief Return the model's bounding sphere with its radius scaled.
 * @return Bounding sphere.
 */
const LibVector4* LibShadowModelCopy::get_bounding_sphere()
{
    LibVector4 sphere;
    copy_vector(&sphere, LibModel::get_bounding_sphere());
    sphere.w *= sphere_radius_scale;
    copy_vector(&bounding_sphere, &sphere);
    return &bounding_sphere;
}

/** Ground the second kind of shadow model is cast on, or null for none. */
extern LibShadowGround* g_floor_query;

/**
 * @brief Set this shadow model up for one of the caster's lights: the shadow plane (case 1: a flat plane through the
 *        caster; case 2: the ground under three projected points), the light's shadow matrix, the shadow's fade, then
 *        the packet.
 * @param index Light number in the caster's shadow light list.
 * @param matrix Camera.
 * @param context Packet building context.
 * @param scale Light weight scale.
 */
void LibShadowModelCopy::build_light_shadow(s32 index, void* matrix, void* context, float scale)
{
    LibModel* caster = this->caster;
    LibShadowLightList* lights = &caster->shadow_lights;

    switch (plane_mode)
    {
    case 1:
    {
        FieldVec4B origin;
        origin.x = caster->transform.m[0][3];
        origin.y = caster->transform.m[1][3];
        origin.z = caster->transform.m[2][3];
        origin.w = 1.0f;
        shadow_plane.x = 0.0f;
        shadow_plane.y = 1.0f;
        shadow_plane.z = 0.0f;
        shadow_plane.w = -origin.y + plane_offset;
        break;
    }
    case 2:
    {
        if (g_floor_query == 0)
        {
            break;
        }

        FieldVec4B origin;
        FieldVec4B lowered;
        FieldVec4B first;
        FieldVec4B second;
        FieldVec4B third;
        LibMatrix44Value shadow;
        FieldVec4B direction;
        origin.x = caster->transform.m[0][3];
        origin.y = caster->transform.m[1][3];
        origin.z = caster->transform.m[2][3];
        origin.w = 1.0f;
        lowered.x = origin.x;
        lowered.y = origin.y - probe_depth;
        lowered.z = origin.z;
        lowered.w = origin.w;
        shadow_plane.x = 0.0f;
        shadow_plane.y = -1.0f;
        shadow_plane.z = 0.0f;
        shadow_plane.w = g_floor_query->get_height(&origin, this);
        LibLight* light = lights->lights[index];

        if (light->kind & 3)
        {
            const FieldVec4B* position = reinterpret_cast<const FieldVec4B*>(&light->position);
            lib_build_projective_shadow_matrix(&shadow, (const FieldVec4A*)position, (const FieldVec4A*)&shadow_plane);
            direction = origin - *position;
            lib_normalize_vector3(&direction.x);
        }
        else
        {
            const FieldVec4B* position = reinterpret_cast<const FieldVec4B*>(&light->direction);
            lib_build_directional_shadow_matrix(&shadow, (const FieldVec4A*)position, (const FieldVec4A*)&shadow_plane);
            direction.set(*position);
        }

        vu0_dot_matrix_rows(&shadow, &origin, &first);
        // TODO: The game divides by w here and never uses the result.
        float inverse = 1.0f / first.w;
        vu0_divide_by_w(&first, &first);
        vu0_dot_matrix_rows(&shadow, &lowered, &second);
        inverse = 1.0f / second.w;
        vu0_divide_by_w(&second, &second);
        float abs_x = ee_abs(direction.x);
        third.w = 1.0f;
        float abs_z = ee_abs(direction.z);

        if (abs_x < 0.000001f && abs_z < 0.000001f)
        {
            third.x = first.x + probe_spread;
            third.y = 0.0f;
            third.z = first.z;
        }
        else
        {
            third.x = first.x + direction.z * probe_spread;
            third.y = 0.0f;
            third.z = first.z - direction.x * probe_spread;
        }

        first.y = g_floor_query->get_height(&first, this) - plane_offset;
        second.y = g_floor_query->get_height(&second, this) - plane_offset;
        third.y = g_floor_query->get_height(&third, this) - plane_offset;
        lib_plane_from_points(&shadow_plane.x, &first.x, &second.x, &third.x);

        if (shadow_plane.y < 0.0f)
        {
            shadow_plane *= -1.0f;
        }

        break;
    }
    }

    LibMatrix44Value projection;
    LibLight* light = lights->lights[index];

    if (light->kind & 3)
    {
        lib_build_projective_shadow_matrix(&projection, (const FieldVec4A*)&light->position, (const FieldVec4A*)&shadow_plane);
    }
    else
    {
        lib_build_directional_shadow_matrix(&projection, (const FieldVec4A*)&light->direction, (const FieldVec4A*)&shadow_plane);
    }

    if (fades_with_weight || fades_with_distance)
    {
        LibVector4 color;
        *reinterpret_cast<unsigned __int128*>(&color) = *reinterpret_cast<const unsigned __int128*>(&base_color_factor);
        float alpha = 1.0f;

        if (fades_with_weight)
        {
            alpha = 0.01f * (strength * (lights->weights[index] * scale));

            if (alpha <= 0.0f)
            {
                return;
            }
        }

        if (fades_with_distance)
        {
            FieldVec4B position;
            position.x = transform.m[0][3];
            position.y = transform.m[1][3];
            position.z = transform.m[2][3];
            position.w = 1.0f;
            float distance = shadow_plane.w + (shadow_plane.x * position.x + shadow_plane.y * position.y + shadow_plane.z * position.z);
            float length_squared = shadow_plane.x * shadow_plane.x + shadow_plane.y * shadow_plane.y + shadow_plane.z * shadow_plane.z;

            if (!(distance <= 0.0f) && plane_mode != 1)
            {
                alpha = 0.0f;
            }
            else
            {
                float fade = 0.001f * (distance_fade * (-distance * ee_rsqrt_in_place(length_squared, 1.0f)));

                if (!(fade <= 1.0f))
                {
                    alpha /= fade;
                }
            }
        }

        if (alpha <= 0.001f)
        {
            return;
        }

        alpha = ee_min(alpha, 1.0f);
        color.w = alpha;
        *reinterpret_cast<unsigned __int128*>(&base_color_factor) = *reinterpret_cast<const unsigned __int128*>(&color);
        update_combined_color_factor();
    }

    vu0_multiply_matrix_output_first(&transform, &projection, &transform);
    transform_dirty = 1;
    needs_clipping = 1;
    LibModel::build_packet(matrix, context);
}

/** @brief Destroy the three held objects, then destroy the model. */
void LibShadowModelCopy::destroy()
{
    for (s32 i = 0; i < 3; i++)
    {
        if (light_shadows[i] != 0)
        {
            light_shadows[i]->destroy();
            light_shadows[i] = 0;
        }
    }

    LibModel::destroy();
}

/** Most lights a LibShadowModelCopy shadow draws shadows for. */
extern u8 g_shadow_model_light_limit;

/** Frames a LibShadowModelCopy shadow's extra child lives without being chosen again. */
extern s32 D_001B6298;

/**
 * @brief Pick the caster's strongest lights (up to max_lights), keep one child shadow model per extra light, and build the
 *        shadows of the children and this model.
 * @param matrix Camera.
 * @param context Packet building context.
 */
void LibShadowModelCopy::build_packet(const void* matrix, void* context)
{
    if (caster == 0)
    {
        return;
    }

    if (caster->type_id == 2)
    {
        return;
    }

    if (!caster->packet_built)
    {
        caster->func_004A59D0(context);
    }

    LibModel* caster = this->caster;
    s32 count = caster->shadow_lights.count;
    LibShadowLightList* lights = &caster->shadow_lights;

    if (count == 0)
    {
        return;
    }

    s32 limit = max_lights;

    if (g_shadow_model_light_limit < limit)
    {
        limit = g_shadow_model_light_limit;
    }

    s32 visible = 0;
    float total = opacity;
    s8 order[4];

    for (s32 i = 0; i < count; i++)
    {
        if (!lights->unk04[i])
        {
            continue;
        }

        if (lights->lights[i]->unk291)
        {
            FieldVec4B position;
            position.x = transform.m[0][3];
            position.y = transform.m[1][3];
            position.z = transform.m[2][3];
            position.w = 1.0f;

            if (!(lights->lights[i]->position.y <= position.y))
            {
                continue;
            }
        }

        float weight = lights->weights[i];

        if (!(weight <= 0.0f))
        {
            order[visible++] = i;
        }

        if (weight < 0.0f)
        {
            total += weight;
            total = ee_max(0.0f, total);
        }
    }

    if (visible == 0)
    {
        return;
    }

    if (total == 0.0f)
    {
        return;
    }

    for (s32 i = 0; i < 3; i++)
    {
        if (light_shadows[i])
        {
            static_cast<LibShadowCopyLightModel*>(light_shadows[i])->light_index = -1;

            if (static_cast<LibShadowCopyLightModel*>(light_shadows[i])->expire())
            {
                LibShadowModelCopy* child = static_cast<LibShadowModelCopy*>(light_shadows[i]);

                if (child->caster)
                {
                    if (child->caster->shadow_count)
                    {
                        child->caster->shadow_count--;
                    }

                    child->caster = 0;
                }

                light_shadows[i]->destroy();
                light_shadows[i] = 0;
            }
        }
    }

    if (1 < visible)
    {
        for (s32 i = 0; i < visible; i++)
        {
            for (s32 j = i + 1; j < visible; j++)
            {
                if (lights->weights[order[i]] < lights->weights[order[j]])
                {
                    s8 swap = order[i];
                    order[i] = order[j];
                    order[j] = swap;
                }
            }
        }

        if (limit < visible)
        {
            visible = limit;
        }

        for (s32 i = 1; i < visible; i++)
        {
            if (light_shadows[i - 1] == 0)
            {
                LibShadowCopyLightModel* child = new (0) LibShadowCopyLightModel;

                if (child)
                {
                    if (child->build_from(0, this))
                    {
                        light_shadows[i - 1] = child;
                    }
                    else
                    {
                        child->destroy();
                    }
                }
            }

            if (light_shadows[i - 1])
            {
                static_cast<LibShadowCopyLightModel*>(light_shadows[i - 1])->lifetime = D_001B6298;
                static_cast<LibShadowCopyLightModel*>(light_shadows[i - 1])->set_light_index(order[i]);
            }
        }
    }

    bool drawn = false;

    for (s32 i = 2; i >= 0; i--)
    {
        if (light_shadows[i] == 0)
        {
            continue;
        }

        s32 index = static_cast<LibShadowCopyLightModel*>(light_shadows[i])->light_index;
        light_shadows[i]->packet_built = 0;

        if (index >= 0)
        {
            light_shadows[i]->packet_done = 0;
            light_shadows[i]->update_transform_matrix();
            static_cast<LibShadowModelCopy*>(light_shadows[i])->build_light_shadow(index, const_cast<void*>(matrix), context, total);

            if (light_shadows[i]->packet_built)
            {
                drawn = true;
            }
        }
    }

    unk826 = 0;
    build_light_shadow(order[0], const_cast<void*>(matrix), context, total);

    if (drawn && !packet_built)
    {
        packet_built = 1;
        unk826 = 1;
    }
}

void lib_shadow_copy_set_plane(void* object, const unsigned __int128* value)
{
    LibVectorField850View* state = (LibVectorField850View*)object;
    copy_vector(&state->value850, (const LibVector4*)value);
}

/** @brief Construct the model with its defaults. */
LibShadowModelCopy::LibShadowModelCopy()
{
    type_id = LIB_SHADOW_MODEL_COPY_TYPE;
    unk826 = 0;
    dest_alpha_masked = 0;
    plane_mode = 0;
    unk824 = 0;
    caster = 0;
    shadow_plane = FieldVec4A(0.0f, 1.0f, 0.0f, 1.0f);
    fades_with_weight = 0;
    fades_with_distance = 0;
    strength = 100.0f;
    distance_fade = 50.0f;
    opacity = 1.0f;
    max_lights = 4;
    in_fog = 0;

    for (s32 i = 0; i < 3; i++)
    {
        light_shadows[i] = 0;
    }
}

void lib_plane_from_points(float* plane, const float* origin, const float* first, const float* second);

void lib_build_directional_shadow_matrix(LibMatrix44Value* output, const FieldVec4A* direction, const FieldVec4A* plane);

void lib_build_projective_shadow_matrix(LibMatrix44Value* output, const FieldVec4A* light, const FieldVec4A* plane);
