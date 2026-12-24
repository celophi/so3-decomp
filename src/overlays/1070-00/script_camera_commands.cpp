#include "include_asm.h"
#include "overlays/1070-00/text_00223F90.h"
#include "overlays/1070-00/text_00284BF0.h"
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
#include "overlays/1067-00/buffer_slots.h"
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

extern const char D_334C80[];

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

extern FieldContextRef* D_001B64B0;

void func_0023BC00(void* object);

void func_001FE900(void* object);

/** Partial receiver with a word cursor at offset 0x540. */
struct FieldWordCursor540
{
    u8 unk00[0x540];
    u32* cursor;
};

/** Shared flag byte whose bit two reflects the receiver's cursor value. */
struct FieldSharedFlag230
{
    u8 unk00[0x230];
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bits3_7 : 5;
};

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
 * @brief Pass two float operands to the current resident field object.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::set_camera_sway(u32 count)
{
    float first = *(const float*)current++;
    float second = *(const float*)current;
    start_screen_offset(&g_field_context_ref->context->camera->motion, first, second);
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
        motion->set_roll_target(0.0f, 30.0f);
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
 * @brief Set the camera's range flag and copy it to the active scene camera.
 * @param object Context receiver.
 * @param value New flag value.
 */
static inline void field_range_flag(FieldCamera* object, u8 value)
{
    object->track_focus_distance = value;

    if (object->active_camera)
    {
        object->active_camera->track_focus_distance = value;
    }
}

/**
 * @brief Set the camera range: none (mode 0), the distance to an object plus a height (mode 1), or depth of field
 * (mode 2).
 * @param count Operand count.
 * @return Always one.
 */
s32 FieldDisplayScript::set_camera_range(u32 count)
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

        field_range_flag(object, 1);
        motion->set_range_target(0.0f, duration);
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
            func_002BB300(g_field_context_ref->context->debug_state, 0x41, key, 0);
            break;
        }

        FieldVec4B position = found->position;
        position.y += height;
        field_subtract(position, object->motion.current_position);
        field_range_flag(object, 0);
        motion->set_range_target(field_length_xyz(position), duration);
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

        field_range_flag(object, 1);
        motion->set_range_target(0.0f, duration);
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
        func_115C20(338, D_334C80, 0xA0F1, 0, 0, 0, 0);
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
 * @brief Copy the receiver's low bit into bit two of the shared flag byte.
 * @param object Receiver whose word cursor is at offset 0x540.
 * @return One after updating the shared flag.
 */
s32 func_00232550(const FieldWordCursor540* object)
{
    FieldSharedFlag230* flags = (FieldSharedFlag230*)D_001B64B0->context->unk14;
    flags->bit2 = (object->cursor[0] & 1) != 0;
    return 1;
}

/**
 * @brief Wait until the selected motion's command list is done.
 * @param count Argument count (unused).
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_camera_commands(u32 count)
{
    if (selected_commands(active_packet)->is_finished())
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
        func_115C20(294, D_334C80, 0xA0F1, 0, 0, 0, 0);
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
        func_115C20(278, D_334C80, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Refresh two embedded context objects and report success.
 * @param object Unused receiver retained by the callback signature.
 * @return One after refreshing both objects.
 */
s32 func_002328D0(void* object)
{
    u8* state = (u8*)D_001B64B0->context->unk14;
    func_0023BC00(state + 0x240);
    func_001FE900(state + 0x30);
    return 1;
}

extern const char D_31A7E0[];

/**
 * @brief Save the camera view and the focus position, waiting while the default camera is shown.
 * @param count Argument count (unused).
 * @return Zero when the default name is active, otherwise one.
 */
s32 FieldDisplayScript::save_camera_view(u32 count)
{
    FieldCamera* camera = g_field_context_ref->context->camera;

    if (strcmp(camera->camera_name, D_31A7E0) == 0)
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
    motion->interpolating = 0;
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
        func_115C20(229, D_334C80, 0xA0F1, 0, 0, 0, 0);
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
        func_115C20(214, D_334C80, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Set the object the focus follows and the camera mode (default, 1, or 3 with offsets behind the object).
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
        camera->mode = 1;
        break;
    case 4:
    {
        camera->mode = 3;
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
            resident_sound_set_listener(g_sound, camera->active_camera, 300.0f, 1000.0f);
        }

        break;
    }
    default:
        camera->mode = 0;
        resident_sound_set_listener(g_sound, motion->attached_transform, 300.0f, 1000.0f);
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
        func_115C20(147, D_334C80, 0xA0F1, 0, 0, 0, 0);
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
        func_115C20(132, D_334C80, 0xA0F1, 0, 0, 0, 0);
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
        func_115C20(116, D_334C80, 0xA0F1, 0, 0, 0, 0);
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
        func_115C20(100, D_334C80, 0xA0F1, 0, 0, 0, 0);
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
        func_115C20(84, D_334C80, 0xA0F1, 0, 0, 0, 0);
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
        func_115C20(59, D_334C80, 0xA0F1, 0, 0, 0, 0);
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
        command->record_count = word_count / 10;
    }

    current += word_count;
    const u32* pairs;
    s32 pair_byte_count;
    s32 pair_word_count = (s32)*current++;

    if (pair_word_count > 0)
    {
        pair_byte_count = pair_word_count * sizeof(u32);
        float first = *(const float*)current++;
        float second = *(const float*)current++;
        pairs = current;
        command->timing_pairs = g_field_context_ref->context->field_heap->allocate(pair_byte_count, 0);

        if (command->timing_pairs != 0)
        {
            memcpy(command->timing_pairs, pairs, pair_byte_count);
            command->timing_pair_count = pair_word_count / 2;
            command->timing_first = first;
            command->timing_second = second;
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
        func_115C20(44, D_334C80, 0xA0F1, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    selected_commands(active_packet)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a switch to the named scene camera; a fifth operand word sets switch option 1.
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

    u32 flags = (value != 0) | 0x2;
    queue_named_camera_switch(g_field_context_ref->context->camera, reinterpret_cast<const char*>(current), flags);
    return 1;
}
