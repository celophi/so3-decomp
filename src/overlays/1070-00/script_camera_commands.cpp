#include "include_asm.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_random.h"
#include "main/utility.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/field_change.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "clamp.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/pad_vibration.h"
#include "overlays/lib/character.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/script_camera_commands.h"
#include "overlays/1067-00/camera_commands.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"

extern const char g_default_camera_text[];

extern const char g_sce_camera_cpp_name[];

/**
 * @brief Return the motion a script camera command acts on.
 * @param command_word The script command word; a zero high half selects the camera motion, otherwise its focus.
 * @return The selected motion.
 */
static inline FieldTransformMotion* selected_motion(u32 command_word)
{
    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldTransformMotion* motion;

    if (((command_word >> 16) & 0xFFFF) == 0)
    {
        motion = &camera->motion;
    }
    else
    {
        motion = &camera->focus;
    }

    return motion;
}

/**
 * @brief Return the command list a script camera command queues on.
 * @param command_word The script command word; a zero high half selects the camera motion, otherwise its focus.
 * @return The selected motion's command list.
 */
static inline FieldMotionCommandList* selected_commands(u32 command_word)
{
    return selected_motion(command_word)->commands;
}

/**
 * @brief Set the depth range of the active camera, or of a named scene camera.
 * @param count Number of command operands; the second bound defaults to one million.
 * @return Always one.
 */
s32 FieldDisplayScript::set_camera_depth_range(u32 count)
{
    float first = *(const float*)current++;
    float second = 1000000.0f;
    const char* name = 0;

    if (count > 1)
    {
        second = *(const float*)current++;

        if (count > 2)
        {
            name = (const char*)current;
        }
    }

    set_depth_range(g_field_context_ref->context->camera, name, first, second);
    return 1;
}

/**
 * @brief Queue a zoom along a curve whose points stay in the script.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_zoom_curve(u32 count)
{
    u32 pair_count = (count - 2) >> 1;

    if (pair_count == 0)
    {
        return 1;
    }

    FieldZoomCurveCommand* command = new FieldZoomCurveCommand;

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    float first = *(float*)current++;
    float second = (float)*current++;
    FieldTimingPoint* pairs = (FieldTimingPoint*)current;
    command->point_count = pair_count;
    command->zoom = first;
    command->duration = second;
    command->points = pairs;
    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a near fog change.
 * @param count Argument count (unused).
 * @return Always one; allocation failure sets the cursor wait value to one.
 */
s32 FieldDisplayScript::queue_near_fog(u32 count)
{
    float first = *(float*)current++;
    float second = (float)*current;
    FieldSetNearFogCommand* command = new FieldSetNearFogCommand(first, second);

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Start or stop the camera's sway.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::set_camera_sway(u32 count)
{
    float amplitude = *(const float*)current++;
    float speed = *(const float*)current;
    g_field_context_ref->context->camera->motion.set_sway(amplitude, speed);
    return 1;
}

/**
 * @brief Set the camera's lean mode; turning leaning off eases the roll back to zero.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_camera_lean(u32 count)
{
    u8 mode = *current;
    FieldCameraMotion* motion = &g_field_context_ref->context->camera->motion;
    u8 previous = motion->lean_mode;

    motion->lean_mode = mode;

    if (previous != 0 && mode == 0)
    {
        motion->set_roll_target(0.0f, CAMERA_LEAN_TIME);
    }

    return 1;
}

/**
 * @brief Subtract xyz coordinates and return the updated copy.
 * @param value Vector to update.
 * @param other Coordinates to subtract.
 * @return Updated vector.
 */
static inline FieldVec4B field_subtract(FieldVec4B& value, const FieldVec4A& other)
{
    float x = value.x;
    value.x = x - other.x;
    value.y -= other.y;
    value.z -= other.z;
    FieldVec4B updated(value);
    return updated;
}

/**
 * @brief Choose whether the camera and its scene camera keep focusing at the look-at distance.
 * @param object Context receiver.
 * @param value New flag value.
 */
static inline void track_look_at_distance(FieldCamera* object, u8 value)
{
    object->track_focus_distance = value;

    if (object->active_camera)
    {
        object->active_camera->track_focus_distance = value;
    }
}

/**
 * @brief Focus the camera at its look-at point (mode 0), at an object (mode 1), or with depth of field (mode 2).
 * @param count Operand count.
 * @return Always one.
 */
s32 FieldDisplayScript::set_camera_focus_distance(u32 count)
{
    float duration = 0.0f;
    FieldCamera* object = g_field_context_ref->context->camera;
    FieldCameraMotion* motion;
    u32 mode = *current++;
    motion = &object->motion;

    if (mode != 2 && object->depth_of_field)
    {
        lib_object_detach_owner(object->depth_of_field);
        object->depth_of_field->destroy();
        object->depth_of_field = 0;
    }

    switch (mode)
    {
    case 0:
        if (count > 1)
        {
            duration = *(float*)current++;
        }

        track_look_at_distance(object, 1);
        motion->set_focus_distance(0.0f, duration);
        break;
    case 1:
    {
        s32 key = *current++;
        float height = *(float*)current++;

        if (count > 3)
        {
            duration = *(float*)current++;
        }

        FieldObject* found = g_field_context_ref->context->object_manager->find_object_by_id(key, 0xFFFFFFFF);

        if (!found)
        {
            debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_CAMERA_RANGE_TARGET_NOT_FOUND, key, 0);
            break;
        }

        FieldVec4B position = found->position;
        position.y += height;
        field_subtract(position, object->motion.current_position);
        track_look_at_distance(object, 0);
        motion->set_focus_distance(field_length_xyz(position), duration);
        break;
    }
    case 2:
    {
        float first = *(float*)current++;
        u32 value = *current;
        object->setup_depth_of_field(value, first);
        break;
    }
    default:
        if (count > 1)
        {
            duration = *(float*)current++;
        }

        track_look_at_distance(object, 1);
        motion->set_focus_distance(0.0f, duration);
        break;
    }

    return 1;
}

/**
 * @brief Queue a display effect request: the operand's low byte is its level and bit 8 its mode.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_display_effect(u32 count)
{
    u32 operand = *current;
    u32 value = operand & 0xFF;
    bool mode = (operand & 0x100) != 0;
    FieldDisplayEffectRequest* command = new FieldDisplayEffectRequest;

    if (!command)
    {
        debug_report_error(338, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    command->enabled = 1;
    command->unk19 = 1;
    command->unk1a = mode;
    command->level = value;
    g_update_list->append_node(command, -1);
    return 1;
}

/**
 * @brief Set the camera's depth-of-field aperture (an f-number) at once, the active camera's copy clamped to
 *        1..44, or ease it there over a number of frames, 15 unless the second operand gives one.
 * @param count Operand count.
 * @return One.
 */
s32 FieldDisplayScript::set_aperture(u32 count)
{
    float target = *(const float*)current++;
    s32 steps = 15;

    if (count > 1)
    {
        steps = (s32)*current;
    }

    FieldCamera* object = g_field_context_ref->context->camera;

    if ((float)steps == 0.0f)
    {
        object->aperture = target;

        if (object->active_camera)
        {
            float value = object->aperture;

            if (value < 1.0f)
            {
                value = 1.0f;
            }

            if (!(value <= 44.0f))
            {
                value = 44.0f;
            }

            object->active_camera->aperture = value;
        }
    }
    else
    {
        object->aperture_goal = target;
        object->aperture_step = (target - object->aperture) / (float)steps;
        object->aperture_ticks = (float)steps;
    }

    return 1;
}

/**
 * @brief Set the camera motion's script flag from the operand's bit 0; the field code never reads it.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::set_camera_script_flag(u32 count)
{
    g_field_context_ref->context->camera->motion.script_flag = (*current & 1) != 0;
    return 1;
}

/**
 * @brief Wait until the selected motion's command list is done.
 * @param count Argument count (unused).
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_camera_commands(u32 count)
{
    if (selected_commands(active_packet)->is_busy())
    {
        delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Queue a zoom change on the selected motion's list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_camera_zoom(u32 count)
{
    float target = ((float*)current)[1];
    FieldSetZoomCommand* command = new FieldSetZoomCommand((float)*current, target);

    if (!command)
    {
        debug_report_error(294, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a change of the camera offset's length.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_camera_offset_length(u32 count)
{
    float magnitude = ((float*)current)[1];
    FieldSetOffsetLengthCommand* command = new FieldSetOffsetLengthCommand((float)*current, magnitude);

    if (!command)
    {
        debug_report_error(278, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Return the focus and the camera to the saved view.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::restore_camera_view(u32 count)
{
    FieldCamera* camera = g_field_context_ref->context->camera;
    camera->focus.restore_saved_position();
    camera->motion.restore_saved_view();
    return 1;
}

/**
 * @brief Save the camera view and the focus position, waiting while the default camera is shown.
 * @param count Argument count (unused).
 * @return Zero when the default name is active, otherwise one.
 */
s32 FieldDisplayScript::save_camera_view(u32 count)
{
    FieldCamera* camera = g_field_context_ref->context->camera;

    if (strcmp(camera->camera_name, g_default_camera_text) == 0)
    {
        delay = 1.0f;
        return 0;
    }

    camera->motion.save_view();
    camera->focus.save_position();
    return 1;
}

/**
 * @brief Drop the selected motion's queued commands and its track.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::clear_camera_commands(u32 count)
{
    FieldTransformMotion* motion = selected_motion(active_packet);
    motion->commands->release_nodes();
    motion->commands->delay = 0.0f;
    motion->on_track = 0;
    motion->track->clear();
    return 1;
}

/**
 * @brief Queue a delay that starts once an event runs.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::queue_camera_delay(u32 count)
{
    FieldEventDelayCommand* command = new FieldEventDelayCommand(*current);

    if (!command)
    {
        debug_report_error(229, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a wait until the selected motion stops moving.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_wait_camera_motion(u32 count)
{
    FieldWaitMotionCommand* command = new FieldWaitMotionCommand;

    if (!command)
    {
        debug_report_error(214, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Set the object the focus follows and the camera mode (orbit, free, or behind the object at given offsets).
 * @param count Operand count.
 * @return Always one.
 */
s32 FieldDisplayScript::set_camera_follow_target(u32 count)
{
    u32 key = *current++;
    u32 flags = *current++;
    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldCameraMotion* motion = &camera->motion;
    FieldFollowMotion* follow = &camera->focus;
    u32 snap = flags & 2;

    follow->select_target(key, snap != 0);

    switch (flags & 5)
    {
    case 1:
        camera->mode = CAMERA_MODE_FREE;
        break;
    case 4:
    {
        camera->mode = CAMERA_MODE_BEHIND_TARGET;
        FieldVec4A motion_offset(0.0f, 0.0f, 0.0f, 0.0f);
        FieldVec4A follow_offset(0.0f, 0.0f, 0.0f, 0.0f);

        if (count > 2)
        {
            motion_offset.x = (float)(s32)*current++;
            motion_offset.y = (float)(s32)*current++;
            motion_offset.z = (float)(s32)*current++;
            follow_offset.x = (float)(s32)*current++;
            follow_offset.y = (float)(s32)*current++;
            follow_offset.z = (float)(s32)*current++;
        }

        motion->target_offset = motion_offset;
        follow->target_offset = follow_offset;

        if (snap)
        {
            FieldActor* target = follow->followed_actor;
            FieldVec4B position;
            follow->get_followed_position(target, &position);
            follow->add_rotated_offset(target, &position);
            follow->target_position = reinterpret_cast<const FieldVec4A&>(position);
            follow->current_position = reinterpret_cast<const FieldVec4A&>(position);
            motion->move_behind_target(target, &position);
            motion->target_position = reinterpret_cast<const FieldVec4A&>(position);
            motion->current_position = reinterpret_cast<const FieldVec4A&>(position);
            const FieldVec4B* base = reinterpret_cast<const FieldVec4B*>(&follow->current_position);
            FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(motion->current_position) - *base;
            resident_sound_set_listener(g_sound, camera->active_camera, LISTENER_OFFSET, LISTENER_RANGE);
        }

        break;
    }
    default:
        camera->mode = CAMERA_MODE_ORBIT;
        resident_sound_set_listener(g_sound, motion->attached_transform, LISTENER_OFFSET, LISTENER_RANGE);
        break;
    }

    return 1;
}

/**
 * @brief Queue the start of the selected motion's track, once an event runs.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_start_camera_track(u32 count)
{
    FieldStartMotionTrackCommand* command = new FieldStartMotionTrackCommand;

    if (!command)
    {
        debug_report_error(147, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a ground distance change on the selected motion's list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_camera_distance(u32 count)
{
    float target = ((float*)current)[1];
    FieldSetDistanceCommand* command = new FieldSetDistanceCommand((float)*current, target);

    if (!command)
    {
        debug_report_error(132, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a height change for the selected motion.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_camera_height(u32 count)
{
    float target = ((float*)current)[1];
    FieldSetHeightCommand* command = new FieldSetHeightCommand((float)*current, target);

    if (!command)
    {
        debug_report_error(116, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a roll change, converted from script degrees.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_camera_roll(u32 count)
{
    float target = 6.2831854820251465f * ((float)(s32)current[1] / 360.0f);
    FieldSetRollCommand* command = new FieldSetRollCommand((float)*current, target);

    if (!command)
    {
        debug_report_error(100, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a yaw turn, converted from script degrees.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_camera_turn(u32 count)
{
    float target = 6.2831854820251465f * ((float)(s32)current[1] / 360.0f);
    FieldTurnYawCommand* command = new FieldTurnYawCommand((float)*current, target);

    if (!command)
    {
        debug_report_error(84, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a new track for the selected motion, copying its keys and optional timing pairs from the script.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_camera_track(u32 count)
{
    FieldSetMotionTrackCommand* command = new FieldSetMotionTrackCommand;

    if (!command)
    {
        debug_report_error(59, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    s32 word_count = (s32)*current++;
    const u32* source = current;
    s32 byte_count = word_count * sizeof(u32);
    command->records = g_field_context_ref->context->field_heap->allocate(byte_count, 0);

    if (command->records != 0)
    {
        memcpy(command->records, source, byte_count);
        command->record_count = word_count / (s32)(sizeof(FieldCameraTrackKey) / sizeof(u32));
    }

    current += word_count;
    const u32* pairs;
    s32 pair_byte_count;
    s32 pair_word_count = (s32)*current++;

    if (pair_word_count > 0)
    {
        pair_byte_count = pair_word_count * sizeof(u32);
        float duration = *(const float*)current++;
        float length = *(const float*)current++;
        pairs = current;
        command->timing_points = static_cast<FieldTimingPoint*>(g_field_context_ref->context->field_heap->allocate(pair_byte_count, 0));

        if (command->timing_points != 0)
        {
            memcpy(command->timing_points, pairs, pair_byte_count);
            command->timing_point_count = pair_word_count / (s32)(sizeof(FieldTimingPoint) / sizeof(u32));
            command->timing_duration = duration;
            command->timing_length = length;
        }
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a target position for the selected motion; option bit 0 eases toward it instead of jumping.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_camera_position(u32 count)
{
    u8 flags = *(u8*)current++;
    FieldVec4A value;
    value.x = (float)*(s32*)current++;
    value.y = (float)*(s32*)current++;
    value.z = (float)*(s32*)current;
    FieldSetTargetPositionCommand* command = new FieldSetTargetPositionCommand(flags, value);

    if (!command)
    {
        debug_report_error(44, g_sce_camera_cpp_name, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a switch to the named scene camera; a nonzero byte after the name also places the camera.
 * @param count Operand count supplied by the dispatcher.
 * @return Always one.
 */
s32 FieldDisplayScript::switch_named_camera(u32 count)
{
    u32 value = 0;

    if (count > 4)
    {
        value = ((const u8*)current)[16];
    }

    u32 flags = (value != 0) | ATTACH_EASE_TURN;
    queue_named_camera_switch(g_field_context_ref->context->camera, reinterpret_cast<const char*>(current), flags);
    return 1;
}
