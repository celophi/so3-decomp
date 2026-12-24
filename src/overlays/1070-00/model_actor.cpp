#include "include_asm.h"
#include "vu0.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00284BF0.h"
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

void func_002074B0(void* receiver, void* child);

/** Partial receiver with an optional child pointer at offset 0x300. */
struct FieldOptionalChild300
{
    u8 unk00[0x88];
    s32 unk88;
    u8 unk8c[0x274];
    void* unk300;
};

void func_00206BD0(void* object)
{
}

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/model_actor", func_00206DC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/model_actor", func_00206EA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/model_actor", func_00206FC0);

/**
 * @brief Preserve the prior state, select state three, and update the adjacent flags.
 * @param object Receiver whose state and flags are updated.
 * @param value Value whose low byte is stored at offset 0x323.
 */
void func_00207020(FieldStateBytes321* object, u32 value)
{
    object->unk322 = object->unk321;
    object->unk321 = 3;
    object->unk324_0 = 0;
    object->unk323 = value;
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/model_actor", func_00207310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/model_actor", func_002074B0);

/** Store a supplied word unless it is the sentinel, then update the child. */
void func_002075F0(void* object, s32 value)
{
    FieldOptionalChild300* state = (FieldOptionalChild300*)object;

    if (value != -1)
    {
        state->unk88 = value;
    }

    if (state->unk300 != 0)
    {
        func_002074B0(object, state->unk300);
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/model_actor", func_00207A60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/model_actor", func_00207AE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/model_actor", func_00207CC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/model_actor", func_00207D10);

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
