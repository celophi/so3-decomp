#include "include_asm.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/1067-00/animation_entries.h"
#include "vu0.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation.h"
#include "main/entry_table.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/character.h"
#include "overlays/lib/save_data.h"
#include "main/system.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/model.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/lib/shape.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "main/decode.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/animation_channels.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "main/object_list.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/heap.h"
#include "main/resource_queue.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

/**
 * @brief Put the actor back in its walking state: pick its idle key table and loop its idle animation with no
 * callback.
 * @param list Command list whose actor to reset.
 */
static inline void field_restart_idle(FieldIdleCommandList* list)
{
    list->actor->set_move_state(0);
    FieldAnimatedActor* actor = list->actor;
    actor->key_table = actor->uses_alternate_idle ? g_alternate_key_table : g_default_key_table;
    actor = list->actor;
    FieldMotionList* restart = actor->motion_list;
    restart->set_parameters(actor->motion_set | ((actor->uses_alternate_idle ? MOTION_ALTERNATE_IDLE : 0) << 16), MOTION_FLAG_8 | MOTION_REPEAT, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
    restart->loop_count = -1;
    restart->callback = 0;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(5)
/** @brief Destroy the command node. */
FieldStartAnimationCommand::~FieldStartAnimationCommand()
{
}
#pragma pop

/**
 * @brief Read the callback of the player's current animation.
 * @param player Animation player.
 * @return The callback, or null when nothing is playing.
 */
static inline FieldCallback* field_current_callback(FieldMotionList* player)
{
    if (player->current)
    {
        return player->current->callback;
    }

    return 0;
}

/**
 * @brief Start the animation once the actor's current one has no callback; an animation that can't be found ends the
 * list's commands instead.
 * @return Zero while the actor is busy, otherwise one.
 */
s32 FieldStartAnimationCommand::execute()
{
    FieldIdleCommandList* list = reinterpret_cast<FieldIdleCommandList*>(owner);
    u32 motion_key;
    FieldAnimatedActor* actor = list->actor;
    FieldMotionList* player = actor->motion_list;

    if (!player || field_current_callback(player) || player->callback)
    {
        list->delay = 1.0f;
        return 0;
    }

    motion_key = key;
    motion_key = (motion_key & 0xFFFF) == 0xFFFF ? (motion_key & 0xFFFF0000) | actor->motion_set : motion_key;

    list->current_key = motion_key;
    list->move_flags = move_flags;

    if (!player->find_by_key(motion_key)
        && !g_field_context_ref->context->archives->find_entry_data('ANIM', motion_key, 0))
    {
        refresh_command_list_state(list);
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_ANIMATION_NOT_FOUND, motion_key, 0);
        return 1;
    }

    float start;
    float blend;

    if (!(start_frame < 0.0f))
    {
        start = start_frame;
        blend = blend_time;
    }
    else
    {
        start = 0.0f;
        blend = -start_frame;
    }

    u16 flags = MOTION_FLAG_8;

    if (loop_count != -2)
    {
        flags |= MOTION_REPEAT;
    }

    player->set_parameters(motion_key, flags, start, start, blend, speed, end_frame);

    if (reinterpret_cast<FieldListLinks*>(owner) == next)
    {
        field_set_finish(player, list, loop_count);
    }
    else if (loop_count)
    {
        field_set_finish(player, list, loop_count);
    }

    FieldMotionNode* node = player->current;

    if (node && node->loop_count < 0)
    {
        node->loop_count = 0;
    }

    reinterpret_cast<FieldIdleCommandList*>(owner)->delay = 1.0f;
    return 1;
}

/**
 * @brief After the wait frames, take over the finished animation's root rotation or translation when asked, then run
 * the queued commands until the last one's animation ends.
 */
void FieldIdleCommandList::update_nodes()
{
    if (wait_frames != 0)
    {
        wait_frames--;
    }
    else
    {
        if (root_rotation_pending)
        {
            root_rotation_pending = 0;
            apply_root_rotation();
        }

        if (root_translation_pending)
        {
            FieldVec4A position = *reinterpret_cast<const FieldVec4A*>(&actor->motion_list->current->animation_target->translation);
            position.y = 0.0f;
            lib_transform_vector(static_cast<LibTransformOwner*>(actor->transform)->get_transform_matrix(), &position, &position);
            actor->set_position(&position);
            root_translation_pending = 0;
        }
    }

    if (running)
    {
        FieldCommandList::update_nodes();
        FieldMotionList* animation = actor->motion_list;

        if (animation && animation->current && animation->current->loop_count < 0 && animation->current->flags.completed)
        {
            if (use_root_rotation)
            {
                root_rotation_pending = 1;
            }

            if (node_count == 0)
            {
                running = 0;
            }
        }
    }
}

/**
 * @brief Restart the actor's idle animation.
 */
void FieldIdleCommandList::restart_idle_animation()
{
    field_restart_idle(this);
}

/**
 * @brief Set the movement state.
 * @param value Movement state (MOVE_STATE_SCRIPTED hands the actor to its current animation).
 */
void FieldAnimatedActor::set_move_state(u32 value)
{
    move_state = value;
}

/**
 * @brief Take over the current animation's root rotation: combine it, turned a quarter turn about y, with the actor's
 * rotation and face that way.
 */
void FieldIdleCommandList::apply_root_rotation()
{
    FieldVec4B rotation = reinterpret_cast<const FieldVec4B&>(actor->motion_list->current->animation_target->orientation);
    rotation = multiply_rotations(
        multiply_rotations(rotation, FieldVec4B(0.0f, -lib_sine(0.7853982f), 0.0f, lib_cosine(0.7853982f))),
        reinterpret_cast<const FieldVec4B&>(actor->rotation));
    actor->set_rotation_and_facing(reinterpret_cast<const FieldVec4A*>(&rotation), 0.0f);
    actor->facing = FieldVec4A(0.0f);
}

/**
 * @brief Once the list is empty, finish its commands: restart the actor's idle animation (or let the current one run
 * out), flag the root motion to take over and wait a frame.
 * @param list Command list to refresh.
 */
void refresh_command_list_state(FieldIdleCommandList* list)
{
    if (list->node_count == 0)
    {
        FieldMotionList* animation = list->actor->motion_list;

        if (list->restart_idle)
        {
            field_restart_idle(list);
        }
        else
        {
            animation->loop_count = 1;
            animation->callback = 0;
        }

        if (list->use_root_rotation)
        {
            list->root_rotation_pending = 1;
        }

        if (list->use_root_translation)
        {
            list->root_translation_pending = 1;
        }

        list->wait_frames = 1;
        animation->restart_current(0);

        animation->flags |= MOTION_ROOT_MOTION;
        list->running = 0;
        return;
    }
}

/**
 * @brief Refresh the state, then run the queued commands.
 * @param arg Unused.
 */
void FieldIdleCommandList::on_notify(void* arg)
{
    refresh_command_list_state(this);
    update_nodes();
}

/**
 * @brief Start running the queued commands with the given options.
 * @param list Command list to start.
 * @param flags FieldIdleCommandStartFlags.
 */
void start_queued_commands(FieldIdleCommandList* list, u32 flags)
{
    if (list->node_count != 0)
    {
        list->running = 1;
        list->restart_idle = !(flags & IDLE_START_KEEP_MOTION);
        list->use_root_rotation = (flags & IDLE_START_ROOT_ROTATION) != 0;
        list->use_root_translation = (flags & IDLE_START_ROOT_TRANSLATION) != 0;
        list->actor->set_move_state(MOVE_STATE_SCRIPTED);
        FieldMotionList* animation = list->actor->motion_list;

        if (flags & IDLE_START_ROOT_MOTION)
        {
            animation->flags |= MOTION_ROOT_MOTION;
        }
        else
        {
            animation->flags &= ~MOTION_ROOT_MOTION;
        }

        if (flags & IDLE_START_NOTIFY_LIST)
        {
            animation->restart_current(list);
        }
        else
        {
            animation->restart_current(0);

            animation->loop_count = 1;
            animation->callback = 0;

            if (animation->current)
            {
                animation->current->flags.repeat = 0;
            }
        }
    }
}

/** @brief Delete the listed objects and destroy the command list. */
FieldIdleCommandList::~FieldIdleCommandList()
{
    release_nodes();
}

/**
 * @brief Test whether nodes remain.
 * @return One when the list holds nodes.
 */
s32 FieldIdleCommandList::is_busy()
{
    return node_count != 0;
}

/**
 * @brief Report the key of the animation the last start-animation command played.
 * @return Animation key.
 */
u32 FieldIdleCommandList::animation_key()
{
    return current_key;
}
