#include "include_asm.h"
#include "overlays/1067-00/attached_actor.h"
#include "main/resident_data.h"
#include "overlays/lib/animation_channels.h"

typedef struct FieldFloatState28F00
{
    u8 unk00[0x340];
    float unk340;
    float unk344;
    float unk348;
    float unk34c;
} FieldFloatState28F00;

FieldLightActor::~FieldLightActor()
{
}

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
            reinterpret_cast<FieldLightView*>(actor->bound_node)->look_at_target = actor->saved_look_at_target;
        }

        if (actor->follow_transform)
        {
            actor->follow_transform->destroy();
            actor->follow_transform = 0;
        }

        actor->saved_look_at_target = 0;
    }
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
        light_look_at_object(this, reinterpret_cast<FieldObject*>(followed_object), &follow_offset);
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
 * @return False when the actor has no light, otherwise true.
 */
static inline bool field_attach_transform(FieldLightActor* actor)
{
    if (actor->follow_transform == 0)
    {
        FieldLightView* light = reinterpret_cast<FieldLightView*>(actor->bound_node);

        if (!light)
        {
            return false;
        }

        void* previous_target = light->look_at_target;
        actor->follow_transform = new (0) LibTransform;
        actor->saved_look_at_target = previous_target;
        light->look_at_target = actor->follow_transform;
    }

    return true;
}

/**
 * @brief Make the actor's light look at an object, or stop it.
 * @param actor Light actor.
 * @param node Object to look at, or null to stop.
 * @param data Offset from the object, as a FieldVec4A.
 * @return Zero when the actor has no light to aim, otherwise one.
 */
s32 light_look_at_object(FieldLightActor* actor, FieldObject* node, const void* data)
{
    if (node)
    {
        if (!field_attach_transform(actor))
        {
            return 0;
        }

        LibTransform* transform = actor->follow_transform;
        reinterpret_cast<FieldVec4A&>(transform->offset_translation) = *static_cast<const FieldVec4A*>(data);
        lib_rebuild_offset_transform(transform);
        transform->transform_dirty = 1;
        actor->follow_transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&reinterpret_cast<FieldObject*>(node)->position));
    }
    else
    {
        field_release_attached_transform(actor);
    }

    actor->followed_object = reinterpret_cast<FieldObject*>(node);
    actor->follow_offset = *static_cast<const FieldVec4A*>(data);
    return 1;
}

/**
 * @brief Copy the actor's colour to the light.
 * @param arg Unused.
 */
void FieldLightActor::apply_blend_mode(void* arg)
{
    reinterpret_cast<FieldLightView*>(bound_node)->color = color;
}

/**
 * @brief Set the light actor's intensity at once, or fade it there over a duration.
 * @param object Light actor.
 * @param target Intensity to reach.
 * @param duration Fade duration in ticks; zero sets it at once.
 */
void set_light_intensity(FieldFloatState28F00* object, float target, float duration)
{
    if (duration == 0.0f)
    {
        object->unk340 = target;
    }
    else
    {
        object->unk34c = target;
        object->unk348 = duration;
        object->unk344 = (target - object->unk340) / duration;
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
        reinterpret_cast<FieldLightView*>(bound_node)->color.w = intensity;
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
            FieldLightView* bound_light = reinterpret_cast<FieldLightView*>(bound);
            initial_intensity = bound_light->color.w;
            initial_red = bound_light->color.x;
            initial_green = bound_light->color.y;
            initial_blue = bound_light->color.z;
            initial_position = *reinterpret_cast<const FieldVec4A*>(&bound->translation);
            initial_rotation = *reinterpret_cast<const FieldVec4A*>(&bound->orientation);
        }
    }

    FieldLightView* bound_light = reinterpret_cast<FieldLightView*>(bound_node);

    if (bound_light)
    {
        intensity = initial_intensity;
        intensity_target = initial_intensity;
        color.x = bound_light->color.x;
        color.y = bound_light->color.y;
        color.z = bound_light->color.z;
    }
}
