#include "overlays/1067-00/light_actor.h"
#include "main/resident_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/light_inlines.h"
#include "overlays/1070-00/debug_build.h"

#define ERROR_NO_AIM_TARGET_MEMORY 0xA0CC

extern const char g_light_character_cpp_name[];

/** @brief Give the light back its own look-at target and destroy the actor's. */
inline void FieldLightActor::stop_aiming()
{
    if (aim_target)
    {
        LibLight* light = bound_light();

        if (light)
        {
            light->look_at_target = saved_look_at_target;
        }

        if (aim_target)
        {
            aim_target->destroy();
            aim_target = 0;
        }

        saved_look_at_target = 0;
    }
}

FieldLightActor::~FieldLightActor()
{
}

/** @brief Stop aiming, then destroy the light if the actor owns it. */
void FieldLightActor::release()
{
    FieldProxyActor::release();
    stop_aiming();

    if (owned_light)
    {
        owned_light->destroy();
        owned_light = 0;
    }
}

/**
 * @brief Put parts of the light back to their first values.
 * @param parts FieldLightParts to restore.
 */
void FieldLightActor::restore_initial_light(u8 parts)
{
    if (parts & LIGHT_PART_POSITION)
    {
        position = initial.position;
    }

    if (parts & LIGHT_PART_ROTATION)
    {
        // The game adds the actor's rotation to the light's own, so this turns the light by its first rotation once more.
        rotation = initial.rotation;
    }

    if (parts & LIGHT_PART_INTENSITY)
    {
        intensity = intensity_target = initial.intensity;
    }

    if (parts & LIGHT_PART_COLOR)
    {
        color = initial.color;
        apply_blend_mode(0);
    }
}

/**
 * @brief Take the light over again after an unload, and aim it again if it was aimed.
 * @return False when the actor isn't ready to reload yet.
 */
bool FieldLightActor::reload()
{
    LibLight* light = owned_light;

    if (light)
    {
        if (light_detached)
        {
            g_light_list->append_node(light, LibUpdateList::DEFAULT_NODE_KIND);
            own_light(light);
            light_detached = 0;
        }

        if (!FieldActor::reload())
        {
            return false;
        }
    }
    else if (!FieldProxyActor::reload())
    {
        return false;
    }

    if (aim_object)
    {
        aim_at(aim_object, aim_offset);
    }

    return true;
}

/**
 * @brief Let go of the light and stop aiming it until the reload.
 * @param value Release mode; the release ring passes zero.
 */
void FieldLightActor::unload(s32 value)
{
    FieldProxyActor::unload(value);

    if (owned_light)
    {
        lib_object_detach_owner(owned_light);
        owned_light->parent_transform = 0;
    }

    stop_aiming();
    light_detached = 1;
}

/**
 * @brief Set a transform's offset translation and rebuild its offset matrix.
 * @param target Transform to change.
 * @param offset New offset.
 */
static inline void set_offset_translation(LibTransform* target, const FieldVec4A& offset)
{
    reinterpret_cast<FieldVec4A&>(target->offset_translation) = offset;
    lib_rebuild_offset_transform(target);
    target->transform_dirty = 1;
}

/** @brief Give the light a look-at target of the actor's own, saving the one it had. */
inline void FieldLightActor::start_aiming()
{
    if (!aim_target)
    {
        LibLight* light = static_cast<LibLight*>(bound_node);
        LibTransform* previous_target = light->look_at_target;
        aim_target = new (116, g_light_character_cpp_name) LibTransform;

        if (!aim_target)
        {
            debug_report_error(119, g_light_character_cpp_name, ERROR_NO_AIM_TARGET_MEMORY, 0, 0, 0, 0);
            return;
        }

        saved_look_at_target = previous_target;
        light->look_at_target = aim_target;
    }
}

/**
 * @brief Aim the light at an object, or stop aiming it.
 * @param object Object to aim at, or null to stop.
 * @param offset Offset from the object.
 */
void FieldLightActor::aim_at(FieldObject* object, const FieldVec4A& offset)
{
    if (object)
    {
        start_aiming();
        set_offset_translation(aim_target, offset);
        aim_target->set_translation_vector(reinterpret_cast<const LibVector4*>(&object->position));
    }
    else
    {
        stop_aiming();
    }

    aim_object = object;
    aim_offset = offset;
}

/**
 * @brief Give the light the actor's colour.
 * @param mode Unused; a light has no blend mode.
 */
void FieldLightActor::apply_blend_mode(s32 mode)
{
    set_light_color(bound_light(), color);
}

/**
 * @brief Set the intensity at once, or fade to it.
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

/** @brief Update the actor, keep the light aimed at its object and step the intensity fade. */
void FieldLightActor::update()
{
    FieldProxyActor::update();

    // The base only runs the queued commands of a node in the map's scene.
    if (!node_scene)
    {
        commands.update_nodes();
    }

    if (aim_target)
    {
        aim_target->set_translation_vector(reinterpret_cast<const LibVector4*>(&aim_object->position));
        aim_target->update_transform_matrix();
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

/** @brief Give the light the actor's intensity, then move it. */
void FieldLightActor::apply_motion()
{
    LibLight* light = bound_light();

    if (light)
    {
        light->color.w = intensity;
    }

    FieldProxyActor::apply_motion();
}

/** @brief Remember the light's placement, colour and intensity. */
inline void FieldLightActor::save_initial_state()
{
    LibLight* light = bound_light();
    initial.intensity = light->color.w;
    initial.color.x = light->color.x;
    initial.color.y = light->color.y;
    initial.color.z = light->color.z;
    initial.position = reinterpret_cast<const FieldVec4A&>(light->translation);
    initial.rotation = reinterpret_cast<const FieldVec4A&>(light->orientation);
}

/**
 * @brief Take over a light, remembering its first state the first time.
 * @param target Light to drive.
 */
void FieldLightActor::bind_transform(LibTransform* target)
{
    FieldProxyActor::bind_transform(target);

    if (!initial_saved)
    {
        initial_saved = 1;

        if (bound_node)
        {
            node_origin = reinterpret_cast<const FieldVec4A&>(bound_node->translation);
            set_position(&node_origin);
            save_initial_state();
        }
    }

    LibLight* light = bound_light();

    if (light)
    {
        intensity = initial.intensity;
        intensity_target = initial.intensity;
        color.x = light->color.x;
        color.y = light->color.y;
        color.z = light->color.z;
    }
}
