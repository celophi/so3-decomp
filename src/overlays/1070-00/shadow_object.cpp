#include "include_asm.h"
#include "overlays/1067-00/shape_channel.h"
#include "types.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/bounds_sphere_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/field_duration.h"
#include "main/resident_data.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/system.h"
#include "main/object.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_marker.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "main/sound.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/lib/character.h"
#include "overlays/lib/marker.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/menu_controller.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/release_rings.h"
#include "main/release_queue.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/shadow_object.h"
#include "ee.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/ground.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "clamp.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/color_fade.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/lib/counted_list.h"

inline FieldGsRegisterTransform::~FieldGsRegisterTransform()
{
}

/**
 * @brief Set an actor's scale.
 * @param actor Actor to change.
 * @param scale New scale.
 */
static inline void set_scale(FieldNamedActor* actor, const FieldVec4A& scale)
{
    reinterpret_cast<FieldVec4B&>(actor->color) = scale;
}

extern const char g_reflect_character_cpp_name[];

/** type_id values of the reflection's model copies. */
enum
{
    REFLECTION_MODEL_TYPE = 0x4007,
    REFLECTION_SHADOW_MODEL_TYPE = 0x4008
};

/** Reflection's copy of a model, drawn only while the reflection is shown, with vtables D_1510F0 and D_1511A4 in main data. */
class FieldReflectionModel : public LibModel
{
public:
    /** @brief Mark the model as a reflection copy with no reflection yet. */
    FieldReflectionModel()
    {
        reflection = 0;
        type_id = REFLECTION_MODEL_TYPE;
    }

    /** @brief Destroy the model. */
    virtual ~FieldReflectionModel();

    /**
     * @brief Build the model's packet when the reflection is shown.
     * @param matrix Camera the model is drawn with.
     * @param context Draw context.
     */
    virtual void build_packet(const void* matrix, void* context);

    void* reflection;
    u8 unk824[0xC];
};

/**
 * Reflection's copy of a shadow model, drawn only while the reflection is shown, with vtables D_150FE0 and D_151094 in
 * main data.
 */
class FieldReflectionShadowModel : public LibShadowModelCopy
{
public:
    /** @brief Mark the model as a reflection copy with no reflection yet. */
    FieldReflectionShadowModel()
    {
        reflection = 0;
        mirror_matrix.set_identity();
        type_id = REFLECTION_SHADOW_MODEL_TYPE;
    }

    /** @brief Destroy the model. */
    virtual ~FieldReflectionShadowModel();

    /**
     * @brief Build the model's packet when the shared model has a resource and the reflection is shown.
     * @param matrix Camera the model is drawn with.
     * @param context Draw context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Set this shadow model up for one of the caster's lights: the shadow plane, the light's shadow matrix, the
     *        shadow's fade, then the packet.
     * @param index Light number in the caster's shadow light list.
     * @param matrix Camera.
     * @param context Packet building context.
     * @param scale Light weight scale.
     */
    virtual void build_light_shadow(s32 index, void* matrix, void* context, float scale);

    void* reflection;
    u8 unk874[0xC];
    LibMatrix44Value mirror_matrix;
};

// TODO: The original calls the LibShadowModelCopy destructor here instead of inlining it like Lib does.
#pragma push
#pragma dont_inline on
/** @brief Destroy the model. */
FieldReflectionShadowModel::~FieldReflectionShadowModel()
{
}
#pragma pop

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

/**
 * @brief Apply the source blend mode and copy its inherited transform state.
 * @param source Blend transform to copy.
 */
void LibBlendTransform::copy_blend_state(const LibBlendTransform* source)
{
    set_blend_mode(source->blend_mode);
    LibTransform::copy_offset_transform_state(source);
}

/**
 * @brief Read a transform's matrix as it stands, without updating it.
 * @param transform Transform to read.
 * @return The transform's matrix.
 */
const LibMatrix44Value* transform_get_transform_matrix(const LibTransform* transform)
{
    return &transform->transform;
}

/**
 * @brief Read a transform's additional local translation; the field transforms' vtables share this copy.
 * @param transform Transform to read.
 * @return Stored translation.
 */
const LibVector4* transform_offset_translation(const LibTransform* transform)
{
    return &transform->offset_translation;
}

/**
 * @brief Read a transform's additional local rotation; the field transforms' vtables share this copy.
 * @param transform Transform to read.
 * @return Stored quaternion in x, y, z, w order.
 */
const LibVector4* transform_offset_rotation(const LibTransform* transform)
{
    return &transform->offset_rotation;
}

/**
 * @brief Read a transform's additional local scale; the field transforms' vtables share this copy.
 * @param transform Transform to read.
 * @return Stored scale vector.
 */
const LibVector4* transform_offset_scale(const LibTransform* transform)
{
    return &transform->offset_scale;
}

/**
 * @brief Copy the position and mark the transform dirty.
 * @param value New position.
 */
void FieldOrientedTransform::copy_translation(const FieldQword* value)
{
    transform_dirty = 1;
    translation.packed = *value;
}

/**
 * @brief Set the position with a w of one and mark the transform dirty.
 * @param x Position x.
 * @param y Position y.
 * @param z Position z.
 */
void FieldOrientedTransform::set_translation(float x, float y, float z)
{
    transform_dirty = 1;
    translation.floats[0] = x;
    translation.floats[1] = y;
    translation.floats[2] = z;
    translation.floats[3] = 1.0f;
}

/**
 * @brief Set all four rotation components and mark the transform dirty.
 * @param x Rotation x.
 * @param y Rotation y.
 * @param z Rotation z.
 * @param w Rotation w.
 */
void FieldOrientedTransform::set_orientation_components(float x, float y, float z, float w)
{
    transform_dirty = 1;
    orientation.floats[0] = x;
    orientation.floats[1] = y;
    orientation.floats[2] = z;
    orientation.floats[3] = w;
}

/**
 * @brief Copy the rotation and mark the transform dirty.
 * @param value New rotation.
 */
void FieldOrientedTransform::set_orientation(const FieldQword* value)
{
    transform_dirty = 1;
    orientation.packed = *value;
}

/**
 * @brief Copy the rotation and mark the transform dirty.
 * @param value New rotation.
 */
void FieldOrientedTransform::copy_orientation(const FieldQword* value)
{
    transform_dirty = 1;
    orientation.packed = *value;
}

/**
 * @brief Convert Euler angles into the rotation and mark the transform dirty.
 * @param angles Angles about x, y and z.
 */
void FieldOrientedTransform::convert_rotation(const float* angles)
{
    transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(orientation.floats), angles);
}

/**
 * @brief Convert Euler angles into the rotation and mark the transform dirty.
 * @param angles Angles about x, y and z.
 */
void FieldOrientedTransform::set_rotation_vector(const float* angles)
{
    transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(orientation.floats), angles);
}

/**
 * @brief Convert three Euler angles into the rotation and mark the transform dirty.
 * @param x Angle about x.
 * @param y Angle about y.
 * @param z Angle about z.
 */
void FieldOrientedTransform::set_rotation(float x, float y, float z)
{
    float value[4];
    transform_dirty = 1;
    value[0] = x;
    value[1] = y;
    value[2] = z;
    value[3] = 1.0f;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(orientation.floats), value);
}

/**
 * @brief Copy the scale and mark the transform dirty.
 * @param value New scale.
 */
void FieldOrientedTransform::set_scale_vector(const FieldQword* value)
{
    transform_dirty = 1;
    scale.packed = *value;
}

/**
 * @brief Copy the scale and mark the transform dirty.
 * @param value New scale.
 */
void FieldOrientedTransform::copy_scale(const FieldQword* value)
{
    transform_dirty = 1;
    scale.packed = *value;
}

/**
 * @brief Set the scale's x, y and z and mark the transform dirty.
 * @param x Scale along x.
 * @param y Scale along y.
 * @param z Scale along z.
 */
void FieldOrientedTransform::set_scale(float x, float y, float z)
{
    transform_dirty = 1;
    scale.floats[0] = x;
    scale.floats[1] = y;
    scale.floats[2] = z;
}


/**
 * @brief Return the shadow ground's height under a point, less an offset.
 * @param point Point to test.
 * @param model Model asking.
 * @param offset Amount to subtract.
 * @return Height less the offset.
 */
static inline float ground_height(FieldVec4B* point, LibModel* model, float offset)
{
    return g_shadow_model_ground->ground_height_at(point, model) - offset;
}

// TODO: The rate local and the helper order the fade product's operands and FPRs; check for a nicer shape.
/**
 * @brief Multiply a value by a scale.
 * @param scale Scale.
 * @param value Value.
 * @return Product.
 */
static inline float scaled(float scale, float value)
{
    return value * scale;
}

/**
 * @brief Project the model onto its shadow plane for one light and fade it by weight and distance.
 * @param index Light index.
 * @param matrix Matrix.
 * @param context Context.
 * @param scale Light weight scale.
 */
void FieldReflectionShadowModel::build_light_shadow(s32 index, void* matrix, void* context, float scale)
{
    LibModel* caster = this->caster;
    LibShadowLightList* lights = &caster->shadow_lights;
    FieldVec4B plane;

    switch (plane_mode)
    {
    case 1:
    {
        FieldVec4B origin;
        origin.x = caster->base_transform.m[0][3];
        origin.y = caster->base_transform.m[1][3];
        origin.z = caster->base_transform.m[2][3];
        origin.w = 1.0f;
        plane.x = 0.0f;
        plane.y = 1.0f;
        plane.z = 0.0f;
        float height = plane_offset;
        plane.w = -origin.y + height;
        break;
    }
    case 2:
    {
        if (g_shadow_model_ground == 0)
        {
            debug_report_error(546, g_reflect_character_cpp_name, 0x33, 0, 0, 0, 0);
            break;
        }

        float spread = probe_spread;
        float drop = probe_depth;

        FieldVec4B origin;
        FieldVec4B lowered;
        FieldVec4B first;
        FieldVec4B second;
        FieldVec4B third;
        LibMatrix44Value shadow;
        FieldVec4B direction;
        origin.x = caster->base_transform.m[0][3];
        origin.y = caster->base_transform.m[1][3];
        origin.z = caster->base_transform.m[2][3];
        origin.w = 1.0f;
        lowered.x = origin.x;
        lowered.y = origin.y - drop;
        lowered.z = origin.z;
        lowered.w = origin.w;
        plane.x = 0.0f;
        plane.y = -1.0f;
        plane.z = 0.0f;
        plane.w = g_shadow_model_ground->ground_height_at(&origin, this);
        LibLight* light = lights->lights[index];

        if (light->kind & 3)
        {
            const FieldVec4B* position = reinterpret_cast<const FieldVec4B*>(&light->position);
            lib_build_projective_shadow_matrix(&shadow, (const FieldVec4A*)position, (const FieldVec4A*)&plane);
            direction = origin - *position;
            lib_normalize_vector3(&direction.x);
        }
        else
        {
            const FieldVec4B* position = reinterpret_cast<const FieldVec4B*>(&light->direction);
            lib_build_directional_shadow_matrix(&shadow, (const FieldVec4A*)position, (const FieldVec4A*)&plane);
            direction = *position;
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
            third.x = first.x + spread;
            third.y = 0.0f;
            third.z = first.z;
        }
        else
        {
            third.x = first.x + direction.z * spread;
            third.y = 0.0f;
            third.z = first.z - direction.x * spread;
        }

        first.y = ground_height(&first, this, plane_offset);
        second.y = ground_height(&second, this, plane_offset);
        third.y = ground_height(&third, this, plane_offset);
        lib_plane_from_points(&plane.x, &first.x, &second.x, &third.x);

        if (plane.y < 0.0f)
        {
            plane *= -1.0f;
        }

        break;
    }
    }

    LibMatrix44Value projection;
    LibLight* light = lights->lights[index];

    if (light->kind & 3)
    {
        FieldVec4B position = *reinterpret_cast<const FieldVec4B*>(&light->position);
        position = lib_multiply_matrix_vector(mirror_matrix, reinterpret_cast<const FieldVec4A&>(position));
        lib_build_projective_shadow_matrix(&projection, (const FieldVec4A*)&position, (const FieldVec4A*)&plane);
    }
    else
    {
        FieldVec4B direction = *reinterpret_cast<const FieldVec4B*>(&light->direction);
        direction = lib_multiply_matrix_vector(mirror_matrix, reinterpret_cast<const FieldVec4A&>(direction));
        lib_build_directional_shadow_matrix(&projection, (const FieldVec4A*)&direction, (const FieldVec4A*)&plane);
    }

    lib_shadow_copy_set_plane(this, reinterpret_cast<const unsigned __int128*>(&plane));

    if (fades_with_weight || fades_with_distance)
    {
        LibVector4 color;
        *reinterpret_cast<unsigned __int128*>(&color) = *reinterpret_cast<const unsigned __int128*>(&base_color_factor);
        float alpha = 1.0f;

        if (fades_with_weight)
        {
            float weight = lights->weights[index] * scale;
            float strength = this->strength;
            alpha = 0.01f * (weight * strength);

            if (alpha <= 0.0f)
            {
                return;
            }
        }

        if (fades_with_distance)
        {
            FieldVec4B position;
            position.x = base_transform.m[0][3];
            position.y = base_transform.m[1][3];
            position.z = base_transform.m[2][3];
            position.w = 1.0f;
            float distance = plane.w + (plane.x * position.x + plane.y * position.y + plane.z * position.z);
            float length_squared = plane.x * plane.x + plane.y * plane.y + plane.z * plane.z;

            if (!(distance <= 0.0f) && plane_mode != 1)
            {
                alpha = 0.0f;
            }
            else
            {
                float rate = ee_rsqrt_in_place(length_squared, 1.0f);
                distance = 0.001f * scaled(distance_fade, -distance * rate);

                if (!(distance <= 1.0f))
                {
                    alpha /= distance;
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
        vu0_multiply_xyzw(&combined_color_factor, &base_color_factor, &color_modulation);
    }

    vu0_multiply_matrix_output_first(&transform, &projection, &transform);
    transform_dirty = 1;
    needs_clipping = 1;
    LibModel::build_packet(matrix, context);
}

/** What a reflection part copies and how. */
struct FieldReflectionPartState {
    s8 copy_kind : 2;
    u8 is_model : 1;
    u8 is_physique : 1;
    u8 unk4_7 : 4;

    /**
     * @brief Read the signed two-bit mode.
     * @return The mode.
     */
    s32 mode() const
    {
        return copy_kind;
    }
};

/** One part of a reflection: the source scene entry and its copy. */
struct FieldReflectionPart {
    LibTransform* target;
    void* handle;
    s32 index;
    FieldReflectionPartState state;
    u8 pad0d[3];
};

/**
 * @brief Build the model's packet when the shared model has a resource and the reflection is shown.
 * @param matrix Camera the model is drawn with.
 * @param context Draw context.
 */
void FieldReflectionShadowModel::build_packet(const void* matrix, void* context)
{
    if (caster->resource && static_cast<FieldReflectionObject*>(reflection)->update_reflection())
    {
        LibShadowModelCopy::build_packet(matrix, context);
    }
}

/**
 * @brief Set the blend mode, then apply it and the object's color to every model part.
 * @param mode New blend mode, or BLEND_MODE_KEEP to keep the current one.
 */
void FieldReflectionObject::apply_blend_mode(s32 mode)
{
    if (mode != BLEND_MODE_KEEP)
    {
        blend_mode = mode;
    }

    for (int i = 0; i < count; i++)
    {
        if (items[i].state.is_model)
        {
            LibColorModel* model = static_cast<LibColorModel*>(items[i].target);

            if (model->type_id == REFLECTION_SHADOW_MODEL_TYPE)
            {
                static_cast<LibShadowModelCopy*>(model)->opacity = color.w;
            }
            else
            {
                model->set_blend_mode(blend_mode);
                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&color));
                vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
            }
        }
    }
}

/**
 * @brief Show or hide the model parts that copy shadow models.
 * @param enable Nonzero to show.
 */
void FieldReflectionObject::set_models_visible(u8 enable)
{
    for (int i = 0; i < count; i++)
    {
        if (items[i].state.is_model && items[i].state.mode())
        {
            LibTransform* target = items[i].target;

            if (enable)
            {
                target->draw_flags &= ~LIB_DRAW_HIDDEN;
            }
            else
            {
                target->draw_flags |= LIB_DRAW_HIDDEN;
            }
        }
    }
}

/**
 * @brief Show or hide every model part of a reflection.
 * @param object Reflection.
 * @param value Nonzero to show.
 */
void set_reflection_visible(FieldReflectionObject* object, u8 value)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldReflectionPart* item = &object->items[i];

        if (item->state.is_model)
        {
            if (value)
            {
                item->target->draw_flags &= ~LIB_DRAW_HIDDEN;
            }
            else
            {
                item->target->draw_flags |= LIB_DRAW_HIDDEN;
            }
        }
    }
}

/**
 * @brief Test whether a shape query found nothing.
 * @param query Query whose w the shape test sets.
 * @return Whether w is still zero.
 */
static inline bool query_missed(const FieldVec4B* query)
{
    return !query->w;
}

/**
 * @brief Once per frame, find the mirror shape the source stands on or in and follow it: on a floor stand on the
 *        floor upside down, in a wall copy the wall's mirror matrix and mirror the position in its plane; then copy
 *        the source's transforms to the parts. Without a mirror, hide the model parts again.
 * @return Whether the reflection is shown.
 */
s32 FieldReflectionObject::update_reflection()
{
    if (updated)
    {
        return show_state != 0;
    }

    updated = 1;
    FieldMapObject* focus = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (focus && focus->shape_channel)
    {
        FieldUpdateList* list = &static_cast<FieldMapShapeChannel*>(focus->shape_channel)->mirror_nodes;
        FieldPlaneShapeNode* node = reinterpret_cast<FieldPlaneShapeNode*>(list);
        LibTransform* source = source_object->transform;

        if (!source)
        {
            return 0;
        }

        FieldPlaneShapeNode* hit;
        FieldVec4B query;

        do
        {
            node = static_cast<FieldPlaneShapeNode*>(node->next);

            if (reinterpret_cast<FieldPlaneShapeNode*>(list) == node)
            {
                break;
            }

            hit = node;
            query.x = matrix_row_vector(source->base_transform, 0).w;
            query.y = matrix_row_vector(source->base_transform, 1).w;
            query.z = matrix_row_vector(source->base_transform, 2).w;
            query.w = 1.0f;
            node->is_point_in_cylinder(&query);
        } while (query_missed(&query));

        if (query.w)
        {
            switch (show_state)
            {
            case 0:
                show_state++;
                break;
            case 1:
                for (s32 i = 0; i < count; i++)
                {
                    if (items[i].state.is_model)
                    {
                        items[i].target->draw_flags &= ~LIB_DRAW_HIDDEN;
                    }
                }

                show_state = 2;
                break;
            }

            FieldObject* object = source_object;

            if (object)
            {
                rotation = object->rotation;
                scale = source_object->scale;
                scale_changed = 1;

                switch ((s32)query.w)
                {
                case 1:
                    position.x = matrix_row_vector(source->base_transform, 0).w;
                    position.y = matrix_row_vector(source->base_transform, 1).w;
                    position.z = matrix_row_vector(source->base_transform, 2).w;
                    position.w = 1.0f;
                    position.y += query.y - position.y;
                    scale.y *= -1.0f;
                    break;
                case 2:
                    FieldExtraMatrixTransform* bound = static_cast<FieldExtraMatrixTransform*>(transform);

                    if (bound)
                    {
                        bound->mirror_matrix.set(hit->mirror_matrix);
                        bound->mirror_enabled = 1;
                        rotation.y *= -1.0f;
                        reinterpret_cast<FieldVec4B&>(position) =
                            hit->mirror_point(source_object->position);
                    }

                    break;
                }

                transform->set_orientation(
                    reinterpret_cast<const LibVector4*>(&rotation));
                transform->set_translation_vector(
                    reinterpret_cast<const LibVector4*>(&position));
                transform->set_scale_vector(
                    reinterpret_cast<const LibVector4*>(&scale));
            }

            for (s32 i = 1; i < count; i++)
            {
                FieldReflectionPart* item = &items[i];
                FieldReflectionPartState* state = &item->state;

                if (state->is_model)
                {
                    s32 mode = state->mode();

                    switch (mode)
                    {
                    case 1:
                        const LibMatrix44Value& matrix = hit->mirror_matrix;
                        static_cast<FieldReflectionShadowModel*>(item->target)->mirror_matrix.set(matrix);
                        break;
                    }
                }
                else
                {
                    FieldExtraMatrixTransform* copy;
                    FieldExtraMatrixTransform* target = static_cast<FieldExtraMatrixTransform*>(item->target);

                    if (target)
                    {
                        copy = static_cast<FieldExtraMatrixTransform*>(item->handle);

                        if (copy && !item->state.is_physique)
                        {
                            target->unk20c = copy->unk20c;
                            lib_transform_set_visibility(target, copy->unk200);
                            target->set_translation_vector(&copy->translation);
                            target->set_orientation(&copy->orientation);
                            target->set_scale_vector(&copy->scale);
                            target->look_rotation.set(copy->look_rotation);
                            target->look_enabled = 1;
                            target->transform_dirty = 1;
                        }
                    }
                }
            }

            return show_state != 0;
        }
    }

    if (show_state)
    {
        for (s32 i = 0; i < count; i++)
        {
            if (items[i].state.is_model)
            {
                items[i].target->draw_flags |= LIB_DRAW_HIDDEN;
            }
        }

        show_state = 0;
    }

    return show_state != 0;
}

/** @brief Follow the source object once this frame, then allow the next frame's update. */
void FieldReflectionObject::update()
{
    if (source_object)
    {
        update_reflection();
        updated = 0;
    }
}

/**
 * @brief Add a scene entry and its children to the parts, depth first, skipping unnamed entries and kinds
 * 0x17-0x1E.
 * @param manager Scene whose entries to walk.
 * @param handle Entry to add, or null.
 * @param count Parts already added.
 * @return Parts added afterwards.
 */
s32 FieldReflectionObject::add_entry_tree(LibEntryManager* manager, void* handle, s32 count)
{
    if (!handle)
    {
        return count;
    }

    s32 index = lib_find_entry_index(manager, handle);

    if (index < 0)
    {
        return count;
    }

    char name[0x11];
    lib_copy_handle_entry_name(manager, handle, name);

    if (name[0] == 0)
    {
        return count;
    }

    u8 kind = manager->entries[index].metadata->kind;

    if (kind >= 0x17 && kind < 0x1F)
    {
        return count;
    }

    items[count].handle = handle;
    items[count].target = new (206, g_reflect_character_cpp_name) FieldExtraMatrixTransform;

    if (!items[count].target)
    {
        debug_report_error(209, g_reflect_character_cpp_name, 0xA0EE, 0, 0, 0, 0);
        return count;
    }

    items[count].index = index;
    s32 children = lib_get_entry_child_count(manager, items[count].index);
    count++;

    for (s32 i = 0; i < children; i++)
    {
        count = add_entry_tree(manager, lib_get_entry_child(manager, index, i), count);
    }

    return count;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
#pragma auto_inline on
/**
 * @brief Count an entry's descendants.
 * @param object Unused; passed down the recursion.
 * @param manager Entry table.
 * @param entry Entry whose descendants are counted.
 * @return Number of entries below the entry.
 */
s32 count_entry_descendants(void* object, LibEntryManager* manager, s32 entry)
{
    s32 total = lib_get_entry_child_count(manager, entry);
    s32 count = total;

    for (s32 i = 0; i < count; i++)
    {
        total += count_entry_descendants(object, manager, lib_get_entry_child_index(manager, entry, i));
    }

    return total;
}
#pragma pop

extern const char g_physique_name[];

/**
 * @brief Build the parts from a source object's scene: one part per named entry, then a model copy of each
 * renderable entry, linked to its parent's copy. 'Physique' entries keep no copy.
 * @param source Object to reflect.
 */
void FieldReflectionObject::build_items(FieldObject* source)
{
    s32 count_entry_descendants(void* object, LibEntryManager* manager, s32 entry);

    source_object = source;
    LibEntryManager* manager = source_object->scene;
    count = count_entry_descendants(this, manager, 0) + 1;

    if (count == 0)
    {
        return;
    }

    void* heap = resident_exchange_allocation_heap(0);
    items = new (26, g_reflect_character_cpp_name) FieldReflectionPart[count];
    resident_exchange_allocation_heap(heap);

    if (!items)
    {
        debug_report_error(29, g_reflect_character_cpp_name, 0xA0EB, 0, 0, 0, 0);
        return;
    }

    for (s32 i = 0; i < count; i++)
    {
        items[i].target = 0;
        items[i].handle = 0;
        items[i].state.is_model = 0;
        items[i].state.copy_kind = 0;
        items[i].state.is_physique = 0;
        items[i].index = -1;
    }

    add_entry_tree(manager, source->transform, 0);
    transform = items[0].target;

    for (LibModel* entry = static_cast<LibModel*>(lib_find_renderable_entry(manager, 0)); entry;
         entry = static_cast<LibModel*>(lib_find_next_renderable_entry(manager, entry)))
    {
        s32 index = lib_find_entry_index(manager, entry);

        for (s32 i = 0; i < count; i++)
        {
            if (items[i].handle && items[i].target && index == items[i].index)
            {
                if (items[i].target)
                {
                    items[i].target->destroy();
                    items[i].target = 0;
                }

                LibModel* model;

                switch (entry->type_id)
                {
                case 0x110:
                {
                    FieldReflectionShadowModel* copy = new (58, g_reflect_character_cpp_name) FieldReflectionShadowModel;

                    if (!copy)
                    {
                        return;
                    }

                    copy->build_from(static_cast<LibUpdateList*>(g_renderer), static_cast<LibShadowModelCopy*>(entry));
                    copy->reflection = this;
                    items[i].state.copy_kind = 1;
                    model = copy;
                    break;
                }
                case 0x120:
                case 0x111:
                case 0x121:
                    continue;
                default:
                {
                    FieldReflectionModel* copy = new (89, g_reflect_character_cpp_name) FieldReflectionModel;

                    if (!copy)
                    {
                        debug_report_error(92, g_reflect_character_cpp_name, 0xA0ED, 0, 0, 0, 0);
                        return;
                    }

                    copy->build_from(static_cast<LibUpdateList*>(g_renderer), entry);
                    copy->reflection = this;
                    model = copy;
                    break;
                }
                }

                model->unk797_0 = 1;
                model->header_dirty = 1;
                items[i].target = model;
                items[i].state.is_model = 1;
                break;
            }
        }
    }

    for (s32 i = 0; i < count; i++)
    {
        if (items[i].handle && items[i].target)
        {
            char name[0x11];
            lib_copy_handle_entry_name(manager, items[i].handle, name);

            if (strcmp(name, g_physique_name) == 0)
            {
                items[i].state.is_physique = 1;

                if (items[i].target)
                {
                    items[i].target->destroy();
                    items[i].target = 0;
                }
            }
        }
    }

    for (s32 i = 0; i < count; i++)
    {
        if (items[i].handle && items[i].target)
        {
            LibModel* model = static_cast<LibModel*>(items[i].target);
            model->transform_dirty = 1;
            model->matrix_ready = 0;
            model->matrix_changed = 0;

            if (i == 0)
            {
                static_cast<LibModel*>(items[0].target)->parent_transform = 0;
            }
            else
            {
                static_cast<LibModel*>(items[i].target)->parent_transform =
                    transform;
                s32 j;
                LibTransform* parent = static_cast<LibModel*>(items[i].handle)->parent_transform;

                if (parent)
                {
                    for (j = 0; j < count; j++)
                    {
                        if (parent == items[j].handle)
                        {
                            static_cast<LibModel*>(items[i].target)->parent_transform =
                                static_cast<LibModel*>(items[j].target);
                            break;
                        }
                    }
                }
            }

            FieldReflectionPartState* state = &items[i].state;

            if (state->is_model)
            {
                s32 mode = state->mode();

                switch (mode)
                {
                case 1:
                    for (s32 j = 0; j < count; j++)
                    {
                        if (items[j].handle && items[j].target &&
                            items[j].handle == static_cast<LibShadowModelCopy*>(items[i].handle)->caster)
                        {
                            LibModel* linked = static_cast<LibModel*>(items[j].target);
                            static_cast<LibShadowModelCopy*>(items[i].target)->caster = linked;
                            linked->shadow_count++;
                            break;
                        }
                    }

                    break;
                case 2:
                    for (s32 j = 0; j < count; j++)
                    {
                        if (items[j].handle && items[j].target &&
                            items[j].handle == static_cast<LibShadowModel*>(items[i].handle)->caster)
                        {
                            LibModel* linked = static_cast<LibModel*>(items[j].target);
                            static_cast<LibShadowModel*>(items[i].target)->caster = linked;
                            linked->shadow_count++;
                            break;
                        }
                    }

                    break;
                }
            }
            else
            {
                g_update_list->insert_node_after(g_update_list, items[i].target, -1);
            }
        }
    }
}

/** @brief Destroy the model. */
FieldReflectionModel::~FieldReflectionModel()
{
}

/**
 * @brief Build the model's packet when the reflection is shown.
 * @param matrix Camera the model is drawn with.
 * @param context Draw context.
 */
void FieldReflectionModel::build_packet(const void* matrix, void* context)
{
    if (static_cast<FieldReflectionObject*>(reflection)->update_reflection())
    {
        LibModel::build_packet(matrix, context);
    }
}

/** @brief Destroy the model. */
FieldReflectionObject::~FieldReflectionObject()
{
}

/** @brief Release the base object, then release every part's copy and free the parts. */
void FieldReflectionObject::release()
{
    FieldObject::release();

    for (int i = 0; i < count; i++)
    {
        if (items[i].target)
        {
            items[i].target->destroy();
            items[i].target = 0;
        }
    }

    if (items)
    {
        delete[] items;
        items = 0;
    }
}
