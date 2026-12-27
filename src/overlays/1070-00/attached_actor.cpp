#include "include_asm.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/actor_base.h"
#include "angle.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "main/archive.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_frame.h"
#include "main/object_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_light_character_cpp_name[];

/**
 * @brief Give the light back its saved look-at target and destroy the follow transform.
 * @param actor Actor holding the follow transform.
 */
static inline void field_release_attached_transform(FieldLightActor* actor)
{
    if (actor->follow_transform)
    {
        if (actor->bound_node)
        {
            static_cast<LibLight*>(actor->bound_node)->look_at_target = actor->saved_look_at_target;
        }

        if (actor->follow_transform)
        {
            actor->follow_transform->destroy();
            actor->follow_transform = 0;
        }

        actor->saved_look_at_target = 0;
    }
}

FieldLightActor::~FieldLightActor()
{
}

/** @brief Release through the base, give the light back its look-at target, then destroy the follow transform and the light. */
void FieldLightActor::release()
{
    FieldProxyActor::release();
    field_release_attached_transform(this);

    if (light)
    {
        light->destroy();
        light = 0;
    }
}

/**
 * @brief Restore the light actor's first position, rotation, intensity or colour.
 * @param mask Bit 0 restores the position, bit 1 the rotation, bit 2 the intensity and bit 3 the colour.
 */
void FieldActor::restore_saved_transform(u8 mask)
{
    FieldLightActor* light_actor = static_cast<FieldLightActor*>(this);

    if (mask & 1)
    {
        light_actor->position = light_actor->initial_position;
    }

    if (mask & 2)
    {
        light_actor->rotation = light_actor->initial_rotation;
    }

    if (mask & 4)
    {
        light_actor->intensity = light_actor->intensity_target = light_actor->initial_intensity;
    }

    if (mask & 8)
    {
        light_actor->color = reinterpret_cast<const FieldVec4A&>(light_actor->initial_red);
        light_actor->apply_blend_mode(0);
    }
}

/**
 * @brief Reattach the light when flagged, run the base handler, then follow the followed object again.
 * @return Zero when the base handler fails, otherwise one.
 */
s32 FieldLightActor::reload()
{
    LibTransform* current_light = light;

    if (current_light)
    {
        if (light_detached)
        {
            g_light_list->append_node(current_light, -1);
            light = current_light;
            bind_transform(current_light);
            light_detached = 0;
        }

        if (!FieldActor::reload())
        {
            return 0;
        }
    }
    else if (!FieldProxyActor::reload())
    {
        return 0;
    }

    if (followed_object)
    {
        light_look_at_object(this, followed_object, &follow_offset);
    }

    return 1;
}

/**
 * @brief Run the base handler, detach the light, release the follow transform and flag the light for reattaching.
 * @param value Release mode; the release ring passes zero.
 */
void FieldLightActor::unload(s32 value)
{
    FieldProxyActor::unload(value);

    if (light)
    {
        lib_object_detach_owner(light);
        light->parent_transform = 0;
    }

    field_release_attached_transform(this);
    light_detached = 1;
}

/**
 * @brief Make the light look at a new follow transform of the actor's own, saving its previous look-at target.
 * @param actor Light actor.
 */
static inline void field_attach_transform(FieldLightActor* actor)
{
    if (actor->follow_transform == 0)
    {
        LibLight* light = static_cast<LibLight*>(actor->bound_node);
        LibTransform* previous_target = light->look_at_target;
        actor->follow_transform = new (116, g_light_character_cpp_name) LibTransform;

        if (!actor->follow_transform)
        {
            debug_report_error(119, g_light_character_cpp_name, 0xA0CC, 0, 0, 0, 0);
            return;
        }

        actor->saved_look_at_target = previous_target;
        light->look_at_target = actor->follow_transform;
    }
}

/**
 * @brief Make the actor's light look at an object, or stop it.
 * @param actor Light actor.
 * @param node Object to look at, or null to stop.
 * @param offset Offset from the object.
 */
void light_look_at_object(FieldLightActor* actor, FieldObject* node, const FieldVec4A* offset)
{
    if (node)
    {
        field_attach_transform(actor);
        LibTransform* transform = actor->follow_transform;
        reinterpret_cast<FieldVec4A&>(transform->offset_translation) = *offset;
        lib_rebuild_offset_transform(transform);
        transform->transform_dirty = 1;
        actor->follow_transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&node->position));
    }
    else
    {
        field_release_attached_transform(actor);
    }

    actor->followed_object = node;
    actor->follow_offset = *offset;
}

/**
 * @brief Copy the actor's colour to the light.
 * @param arg Unused.
 */
void FieldLightActor::apply_blend_mode(void* arg)
{
    // TODO: The game copies the colour through a FieldVec4B temporary on the stack; a plain LibVectorEntry copy
    // drops it, and I haven't found another way to write it.
    reinterpret_cast<FieldVec4B&>(static_cast<LibLight*>(bound_node)->color) = color;
}

/**
 * @brief Set the light's intensity at once, or fade it there over a duration.
 * @param target Intensity to reach.
 * @param duration Fade duration in ticks; zero sets it at once.
 */
void FieldLightActor::set_intensity(float target, float duration)
{
    if (duration == 0.0f)
    {
        intensity = target;
    }
    else
    {
        intensity_target = target;
        intensity_time = duration;
        intensity_step = (target - intensity) / duration;
    }
}

/** @brief Run the base update, keep the follow transform on the followed object and step the intensity fade. */
void FieldLightActor::update()
{
    FieldProxyActor::update();

    if (!node_scene)
    {
        reinterpret_cast<FieldUpdateList*>(&commands)->update_nodes();
    }

    if (follow_transform)
    {
        follow_transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&followed_object->position));
        follow_transform->update_transform_matrix();
    }

    if (intensity_time > 0.0f)
    {
        intensity_time -= g_frame_ticks;

        if (intensity_time <= 0.0f)
        {
            intensity_time = 0.0f;
            intensity = intensity_target;
        }
        else
        {
            intensity += intensity_step * g_frame_ticks;
        }
    }
}

/** @brief Copy the intensity to the light's colour, then run the base handler. */
void FieldLightActor::apply_motion()
{
    if (bound_node)
    {
        static_cast<LibLight*>(bound_node)->color.w = intensity;
    }

    FieldProxyActor::apply_motion();
}

/**
 * @brief Bind a light through the base, save its first position, rotation and colour, then take its colour.
 * @param target Light to drive.
 */
void FieldLightActor::bind_transform(LibTransform* target)
{
    FieldProxyActor::bind_transform(target);

    if (!initial_pose_saved)
    {
        initial_pose_saved = 1;

        if (bound_node)
        {
            node_origin = *reinterpret_cast<const FieldVec4A*>(&bound_node->translation);
            set_position(&node_origin);
            LibTransform* bound = bound_node;
            LibLight* bound_light = static_cast<LibLight*>(bound);
            initial_intensity = bound_light->color.w;
            initial_red = bound_light->color.x;
            initial_green = bound_light->color.y;
            initial_blue = bound_light->color.z;
            initial_position = *reinterpret_cast<const FieldVec4A*>(&bound->translation);
            initial_rotation = *reinterpret_cast<const FieldVec4A*>(&bound->orientation);
        }
    }

    LibLight* bound_light = static_cast<LibLight*>(bound_node);

    if (bound_light)
    {
        intensity = initial_intensity;
        intensity_target = initial_intensity;
        color.x = bound_light->color.x;
        color.y = bound_light->color.y;
        color.z = bound_light->color.z;
    }
}
