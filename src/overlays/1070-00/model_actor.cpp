#include "include_asm.h"
#include "vu0.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/idle_command_list.h"
#include "angle.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/system.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/music_loader.h"
#include "ee.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/transform_list.h"
#include "main/archive.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "types.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "main/release_queue.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_map_object_character_cpp_name[];

/**
 * @brief Give the node back the parent of the actor's transform while the current object has a scene, then destroy the
 *        actor's transform.
 * @param object Actor holding the transform.
 */
static inline void field_release_bound(FieldProxyActor* object)
{
    LibTransform* bound = object->transform;

    if (bound)
    {
        FieldLoader* loader = g_field_context_ref->context->loader;

        if (loader)
        {
            FieldObject* current = loader->current_object;

            if (object->bound_node && current && current->scene)
            {
                object->bound_node->parent_transform = bound->parent_transform;
            }
        }

        if (object->transform)
        {
            object->transform->destroy();
            object->transform = 0;
        }
    }
}

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00206BD0(void* object)
{
}

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00206BE0(void* object)
{
}

/**
 * @brief Run the base handler.
 * @param other Other object.
 * @return Status result.
 */
s32 FieldActor::copy_from(void* other)
{
    return FieldShapedObject::copy_from(other);
}

/** @brief Give the node back its parent transform, destroy the actor's transform, then run the base. */
void FieldProxyActor::release()
{
    field_release_bound(this);
    FieldActor::release();
}

void set_entry_draw_layers(void* object, u32 flags, s32 index, void* scene);

/**
 * @brief Put the node and its descendants in a draw layer.
 * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 32.
 */
void FieldProxyActor::set_draw_layers(u32 flags)
{
    if (!bound_node || !node_scene)
    {
        return;
    }

    void* entries = node_scene;
    set_entry_draw_layers(this, flags, lib_find_entry_index(static_cast<const LibEntryManager*>(entries), bound_node), entries);
}

/**
 * @brief Run the base handler, then give the node back its parent, destroy the actor's transform and unbind the node.
 * @param value Release mode; the release ring passes zero.
 */
void FieldProxyActor::unload(s32 value)
{
    LibTransform* bound = transform;
    FieldActor::unload(value);
    transform = bound;
    field_release_bound(this);
    bound_node = 0;
    node_scene = 0;
    node_animation = 0;
}

/**
 * @brief Bind the named node of the current object's scene and take its position, rotation and scale.
 * @param name Node name.
 * @return One when found, zero otherwise.
 */
s32 FieldProxyActor::bind_named_node(const char* name)
{
    strcpy(node_name, name);
    FieldObject* current = g_field_context_ref->context->loader->current_object;
    node_scene = current->scene;
    node_animation = static_cast<FieldMapObject*>(current)->animations->animation;
    LibTransform* target = static_cast<LibTransform*>(lib_find_named_entry(node_scene, node_name));

    if (!target)
    {
        return 0;
    }

    bind_transform(target);
    node_origin = *reinterpret_cast<const FieldVec4A*>(&bound_node->translation);
    set_position(&node_origin);
    rotation = *reinterpret_cast<const FieldVec4A*>(bound_node->get_offset_rotation());
    scale = *reinterpret_cast<const FieldVec4A*>(bound_node->get_offset_scale());
    return 1;
}

/**
 * @brief Show or hide one node through its hidden draw flag.
 * @param node Node to update.
 * @param enable Nonzero clears the flag, zero sets it.
 */
static inline void field_show_node(LibTransformOwner* node, u8 enable)
{
    if (enable)
    {
        node->draw_flags &= ~1;
    }
    else
    {
        node->draw_flags |= 1;
    }
}

/**
 * @brief Show or hide a scene node and all its children.
 * @param node Node to update.
 * @param enable Nonzero clears the hidden draw flag, zero sets it.
 */
void FieldProxyActor::set_node_tree_visible(LibTransform* node, u8 enable)
{
    switch (node->type_id)
    {
        case 0x100:
            field_show_node(node, enable);
            break;

        case 0x500:
            field_show_node(static_cast<LibParticleEmitter*>(node)->source, enable);
            break;
    }

    if (!node_scene)
    {
        return;
    }

    s32 index = lib_find_entry_index(node_scene, node);
    s32 count = lib_get_entry_child_count(node_scene, index);

    for (s32 i = 0; i < count; i++)
    {
        set_node_tree_visible(static_cast<LibTransform*>(lib_get_entry_child(node_scene, index, i)), enable);
    }
}

/**
 * @brief Save the hidden state if asked, then show or hide the node.
 * @param enable Nonzero shows the node.
 * @param update Nonzero stores the hidden state.
 */
void FieldProxyActor::set_visible(u8 enable, s32 update)
{
    if (update)
    {
        is_hidden = !enable;
    }

    if (bound_node)
    {
        set_node_tree_visible(bound_node, enable);
    }
}

/**
 * @brief Start following the motion track, keeping the old state to return to.
 * @param setting Track options; bit 1 also turns the actor along the track.
 * @param value Unused.
 */
void FieldProxyActor::set_motion_state(u8 setting, float value)
{
    previous_state = state;
    state = 3;
    track_finished = 0;
    track_options = setting;
}

/** @brief Apply the motion step, then move the bound transform to the actor's position, rotation and scale. */
void FieldProxyActor::apply_motion()
{
    reinterpret_cast<FieldVec4B&>(position) += displacement;
    reinterpret_cast<FieldVec4B&>(position) += correction;
    reinterpret_cast<FieldVec4B&>(displacement) =
        reinterpret_cast<const FieldVec4B&>(position) - reinterpret_cast<const FieldVec4B&>(previous_position);

    if (transform && bound_node)
    {
        FieldVec4B translation;
        translation = reinterpret_cast<const FieldVec4B&>(position) - reinterpret_cast<const FieldVec4B&>(node_origin);
        transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&translation));

        LibTransform* offset_transform = bound_node;
        reinterpret_cast<FieldVec4A&>(offset_transform->offset_rotation) = rotation;
        lib_rebuild_offset_transform(offset_transform);
        offset_transform->transform_dirty = 1;

        offset_transform = bound_node;
        reinterpret_cast<FieldVec4A&>(offset_transform->offset_scale) = scale;
        lib_rebuild_offset_transform(offset_transform);
        offset_transform->transform_dirty = 1;
    }
}

/**
 * @brief Bind the named object of the current object's scene again and re-apply the stored color and visibility.
 * @return One when bound, zero when the current object has no scene.
 */
s32 FieldProxyActor::reload()
{
    FieldObject* current = g_field_context_ref->context->loader->current_object;

    if (!current)
    {
        return 0;
    }

    LibScene* scene = current->scene;

    if (!scene)
    {
        return 0;
    }

    node_scene = scene;
    FieldMapAnimationList* shapes = static_cast<FieldMapObject*>(current)->animations;

    if (!shapes)
    {
        return 0;
    }

    node_animation = shapes->animation;
    bind_transform(static_cast<LibTransform*>(lib_find_named_entry(node_scene, node_name)));
    pose_node_tree(bound_node);
    apply_blend_mode((void*)blend_mode);
    set_visible(!is_hidden, 0);
    is_unloaded = 0;
    unload_pending = 0;
    return 1;
}

/**
 * @brief Bind a node: parent it to a new transform of this actor's own, reset that one, and create the motion track.
 * @param target Node to bind.
 */
void FieldProxyActor::bind_transform(LibTransform* target)
{
    if (transform)
    {
        lib_object_detach_owner(transform);
        resident_enqueue_object(g_resident_release_queues, transform);
    }

    bound_node = target;

    if (bound_node)
    {
        transform = new (177, g_map_object_character_cpp_name) LibTransform;
        transform->copy_offset_transform_state(bound_node);
        bound_node->parent_transform = transform;
        g_update_list->append_node(transform, -1);
        LibVector4 translation;
        set_vector(&translation, 0.0f, 0.0f, 0.0f, 0.0f);
        copy_vector(&transform->translation, &translation);
        LibTransform* bound = transform;
        clear_vector(&bound->orientation);
        bound->orientation.w = 1.0f;
        LibVector4 scale;
        set_vector(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
        copy_vector(&transform->scale, &scale);

        motion_track = ::new (187, g_map_object_character_cpp_name) FieldActorMotionTrack;

        if (!motion_track)
        {
            debug_report_error(190, g_map_object_character_cpp_name, 0xA0A8, 0, 0, 0, 0);
            return;
        }
    }
}

/**
 * @brief Apply the actor's blend mode and colour to one model.
 * @param object Actor holding the blend mode and colour.
 * @param model Model to update.
 */
static inline void field_apply_color(FieldProxyActor* object, LibColorModel* model)
{
    model->set_blend_mode(object->blend_mode);
    copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&object->color));
    vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
}

/**
 * @brief Apply the actor's blend mode and color to a scene node and all its children.
 * @param node Node to update.
 */
void FieldProxyActor::apply_node_tree_color(LibTransform* node)
{
    switch (node->type_id)
    {
        case 0x100:
            field_apply_color(this, static_cast<LibColorModel*>(static_cast<LibTransformOwner*>(node)));
            break;

        case 0x500:
        {
            LibImageModel* source = static_cast<LibParticleEmitter*>(node)->source;

            if (source)
            {
                field_apply_color(this, source);
            }

            break;
        }
    }

    s32 index = lib_find_entry_index(node_scene, node);
    s32 count = lib_get_entry_child_count(node_scene, index);

    for (s32 i = 0; i < count; i++)
    {
        apply_node_tree_color(static_cast<LibTransform*>(lib_get_entry_child(node_scene, index, i)));
    }
}

/**
 * @brief Store a new blend mode unless it is -1, then apply the blend mode and colour to the node.
 * @param arg New blend mode, or -1 to keep the current one.
 */
void FieldProxyActor::apply_blend_mode(void* arg)
{
    if (arg != (void*)-1)
    {
        blend_mode = (u32)arg;
    }

    if (bound_node)
    {
        apply_node_tree_color(bound_node);
    }
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
/**
 * @brief Pose a scene node and all its children at the actor's animation frame.
 * @param node Node to pose.
 */
void FieldProxyActor::pose_node_tree(LibTransform* node)
{
    node_animation->set_target_skipped(node, 0);
    lib_animation_apply_target(node_animation, reinterpret_cast<LibAnimationTarget*>(node), animation_time, 0);
    node_animation->set_target_skipped(node, 1);
    s32 index = lib_find_entry_index(node_scene, node);
    s32 count = lib_get_entry_child_count(node_scene, index);

    for (s32 i = 0; i < count; i++)
    {
        pose_node_tree(static_cast<LibTransform*>(lib_get_entry_child(node_scene, index, i)));
    }
}
#pragma pop

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma auto_inline on
#pragma inline_depth(3)
#pragma optimization_level 4
/**
 * @brief Skip a scene node and all its children in the actor's animation, or stop skipping them.
 * @param node Node to change.
 * @param stop Nonzero to skip the nodes.
 */
void FieldProxyActor::set_node_tree_skipped(LibTransform* node, bool stop)
{
    bool enabled = !stop;
    s32 skipped = !enabled;
    node_animation->set_target_skipped(node, skipped & 1);
    s32 index = lib_find_entry_index(node_scene, node);
    s32 count = lib_get_entry_child_count(node_scene, index);

    for (s32 i = 0; i < count; i++)
    {
        set_node_tree_skipped(static_cast<LibTransform*>(lib_get_entry_child(node_scene, index, i)), stop);
    }
}
#pragma pop

#pragma push
#pragma dont_inline on
/**
 * @brief Start or stop the actor's animation over a duration, then refresh its nodes unless it was started.
 * @param actor Actor to update.
 * @param enabled Nonzero to start the animation.
 * @param duration Animation duration.
 */
void set_animation_running(FieldProxyActor* actor, u8 enabled, float duration)
{
    if (!actor->node_animation)
    {
        return;
    }

    actor->animation_time = duration;
    actor->animation_running = enabled;
    actor->set_node_tree_skipped(actor->bound_node, !enabled);

    if (actor->animation_running)
    {
        return;
    }

    actor->pose_node_tree(actor->bound_node);
}
#pragma pop

/** @brief Test whether the actor follows its track vertically. */
static inline u8 moves_vertically(const FieldProxyActor* actor)
{
    return (actor->actor_flags & ACTOR_FLAG_FLYING) ? 1 : 0;
}

/** @brief Keep the current position as the previous one and reset the correction through a copied constant. */
static inline void start_motion_step(FieldProxyActor* actor)
{
    actor->previous_position = actor->position;
    field_copy_vector(reinterpret_cast<FieldVec4B*>(&actor->correction), FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
}

/** @brief Step the actor's motion toward its target and apply it. */
void FieldProxyActor::step_motion()
{
    start_motion_step(this);
    FieldVec4B step(0.0f, 0.0f, 0.0f, 0.0f);

    switch (state)
    {
    case 3:
        if (track_finished)
        {
            state = previous_state;
            return;
        }

        step.set(position);
        track_finished = motion_track->advance(&step, moves_vertically(this));

        if (track_finished)
        {
            field_copy_vector(&step, FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
        }

        step *= 138.8889f * g_frame_seconds;
        reinterpret_cast<FieldVec4B&>(velocity).set(step);

        if (track_options & 2)
        {
            face_direction(&step, 0.25f);
        }

        reinterpret_cast<FieldVec4B&>(correction) = step - reinterpret_cast<FieldVec4B&>(displacement);
        break;
    }
}

/**
 * @brief Report whether the actor can be shown: the scene has a current object with a model and the actor has its
 *        entries and target.
 * @return True when all four are present.
 */
bool FieldProxyActor::is_active()
{
    FieldObject* current = g_field_context_ref->context->loader->current_object;

    if (!current)
    {
        return false;
    }

    if (!current->scene)
    {
        return false;
    }

    if (!node_scene)
    {
        return false;
    }

    return true;
}

#pragma push
#pragma dont_inline on
/** @brief Update as a plain object until a scene node is set, then as an actor, posing the node unless that is off. */
void FieldProxyActor::update()
{
    if (!bound_node)
    {
        FieldObject::update();
        return;
    }

    if (!is_active())
    {
        FieldShapedObject::update();
        return;
    }

    FieldActor::update();

    if (animation_running)
    {
        animation_time += g_frame_ticks;
        pose_node_tree(bound_node);
    }
}
#pragma pop

/** @brief Destroy the object. */
FieldProxyActor::~FieldProxyActor()
{
}

/** @brief Start flying, with no node bound and the motion and animation stopped. */
FieldProxyActor::FieldProxyActor()
{
    set_type_bits(FIELD_TYPE_PROXY);
    actor_flags |= ACTOR_FLAG_FLYING;
    node_scene = 0;
    node_animation = 0;
    memset(node_name, 0, sizeof(node_name));
    state = 0;
    previous_state = 0;
    track_finished = 0;
    animation_time = 0.0f;
    animation_running = 0;
    shown_on_map = 0;
    node_origin = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}
