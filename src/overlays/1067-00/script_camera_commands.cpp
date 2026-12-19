#include "include_asm.h"
#include "main/sound.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/script_camera_commands.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/depth_of_field.h"

/** Script callback view over the current packed operand bytes. */
struct FieldScriptCursorBytes
{
    /**
     * @brief Queue a switch to the named scene camera; a fifth operand word sets switch option 1.
     * @param count Operand count supplied by the dispatcher.
     * @return Always one.
     */
    s32 switch_named_camera(u32 count);

    u8 unk00[0x548];
    u8* current;
};

struct FieldScriptCursorU32
{
    s32 func_001F0B40();

    /**
     * @brief Queue a zoom along a curve whose points stay in the script.
     * @param count Operand count.
     * @return Always one.
     */
    s32 queue_zoom_curve(u32 count);

    /**
     * @brief Queue a near fog change.
     * @return Always one.
     */
    s32 queue_near_fog();

    /**
     * @brief Set the camera's lean mode; turning leaning off eases the roll back to zero.
     * @return Always one.
     */
    s32 set_camera_lean();

    /**
     * @brief Set the camera range: none (mode 0), the distance to an object plus a height (mode 1), or depth of field
     * (mode 2).
     * @param count Operand count.
     * @return One.
     */
    s32 set_camera_range(u32 count);

    /**
     * @brief Allocate a packed-field callback and append it to the object list.
     * @return One.
     */
    s32 func_001F09C0();

    /**
     * @brief Set the view setting FieldCamera eases on the active camera (clamped to 1..44) at once, or over a number
     * of frames.
     * @param count Operand count.
     * @return One.
     */
    s32 func_001F0A80(u32 count);

    /**
     * @brief Wait until the selected motion's command list is done.
     * @return Zero while waiting, otherwise one.
     */
    s32 wait_camera_commands();

    /**
     * @brief Queue a zoom change on the selected motion's list.
     * @return One.
     */
    s32 queue_camera_zoom();

    /**
     * @brief Queue a change of the camera offset's length.
     * @return One.
     */
    s32 queue_camera_offset_length();

    /**
     * @brief Save the camera view and the focus position, waiting while the default camera is shown.
     * @return Zero for the default name, otherwise one.
     */
    s32 save_camera_view();

    /**
     * @brief Drop the selected motion's queued commands and its track.
     * @return One.
     */
    s32 clear_camera_commands();

    /**
     * @brief Queue a delay that starts once an event runs.
     * @return One.
     */
    s32 queue_camera_delay();

    /**
     * @brief Queue a wait until the selected motion stops moving.
     * @return One.
     */
    s32 queue_wait_camera_motion();

    /**
     * @brief Set the object the focus follows and the camera mode (default, 1, or 3 with offsets behind the object).
     * @param count Operand count.
     * @return Always one.
     */
    s32 set_camera_follow_target(u32 count);

    /**
     * @brief Queue the start of the selected motion's track, once an event runs.
     * @return One.
     */
    s32 queue_start_camera_track();

    /**
     * @brief Queue a ground distance change on the selected motion's list.
     * @return One.
     */
    s32 queue_camera_distance();

    /**
     * @brief Queue a height change for the selected motion.
     * @return One.
     */
    s32 queue_camera_height();

    /**
     * @brief Queue a roll change, converted from script degrees.
     * @return One.
     */
    s32 queue_camera_roll();

    /**
     * @brief Queue a yaw turn, converted from script degrees.
     * @return One.
     */
    s32 queue_camera_turn();

    /**
     * @brief Queue a new track for the selected motion, copying its keys and optional timing pairs from the script.
     * @return Always one.
     */
    s32 queue_camera_track();

    /**
     * @brief Queue a target position for the selected motion; option bit 0 eases toward it instead of jumping.
     * @return One.
     */
    s32 queue_camera_position();

    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x408];
    u32 unk420;
    u8 unk424[0x124];
    u32* current;
};

struct FieldPosition30 { u8 unk00[0x20]; FieldVec4A position; };
extern const char D_31A7E0[];

/**
 * @brief Set the camera's range flag and copy it to the active scene camera.
 * @param object Context receiver.
 * @param value New flag value.
 */
static inline void field_range_flag(FieldCamera* object, u8 value)
{
    object->unk370_0 = value;

    if (object->active_camera)
    {
        object->active_camera->unk3d3 = value;
    }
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
 * @brief Return the motion a script camera command acts on.
 * @param command_word The script command word; a zero high half selects the camera motion, otherwise its focus.
 * @return The selected motion.
 */
static inline FieldTransformMotion* selected_motion(u32 command_word)
{
    FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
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
 * @param cursor Float operand cursor followed by the optional entry name.
 * @param count Number of command operands; the second bound defaults to one million.
 * @return Always one.
 */
s32 set_camera_depth_range(FieldScriptCursorF32* cursor, u32 count)
{
    float first = *cursor->current++;
    float second = 1000000.0f;
    const char* name = 0;

    if (count > 1)
    {
        second = *cursor->current++;

        if (count > 2)
        {
            name = (const char*)cursor->current;
        }
    }

    set_depth_range(static_cast<FieldCamera*>(g_field_context_ref->context->camera), name, first, second);
    return 1;
}

/**
 * @brief Queue a zoom along a curve whose points stay in the script.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_zoom_curve(u32 count)
{
    u32 pair_count = (count - 2) >> 1;

    if (pair_count == 0)
    {
        return 1;
    }

    FieldZoomCurveCommand* command = new FieldZoomCurveCommand;

    if (command == 0)
    {
        unk14 = 1.0f;
        return 1;
    }

    float first = *(float*)current++;
    float second = (float)*current++;
    FieldTimingPoint* pairs = (FieldTimingPoint*)current;
    command->point_count = pair_count;
    command->zoom = first;
    command->duration = second;
    command->points = pairs;
    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a near fog change.
 * @return Always one; allocation failure sets the cursor wait value to one.
 */
s32 FieldScriptCursorU32::queue_near_fog()
{
    float first = *(float*)current++;
    float second = (float)*current;
    FieldSetNearFogCommand* command = new FieldSetNearFogCommand(first, second);

    if (command == 0)
    {
        unk14 = 1.0f;
        return 1;
    }

    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

s32 set_camera_sway(FieldScriptCursorF32* cursor)
{
    float first = *cursor->current++;
    float second = *cursor->current;
    start_screen_offset(&static_cast<FieldCamera*>(g_field_context_ref->context->camera)->motion, first, second);
    return 1;
}

/**
 * @brief Set the camera's lean mode; turning leaning off eases the roll back to zero.
 * @return Always one.
 */
s32 FieldScriptCursorU32::set_camera_lean()
{
    u8 mode = *current;
    FieldCameraMotion* motion = &static_cast<FieldCamera*>(g_field_context_ref->context->camera)->motion;
    u8 previous = motion->lean_mode;

    motion->lean_mode = mode;

    if (previous != 0 && mode == 0)
    {
        reinterpret_cast<FieldMotionAngle*>(motion)->set_angle_target(0.0f, 30.0f);
    }

    return 1;
}

/**
 * @brief Set the camera range: none (mode 0), the distance to an object plus a height (mode 1), or depth of field
 * (mode 2).
 * @param count Operand count.
 * @return Always one.
 */
s32 FieldScriptCursorU32::set_camera_range(u32 count)
{
    float duration = 0.0f;
    FieldCamera* object = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
    FieldMotionRange* motion;
    u32 mode = *current++;
    motion = reinterpret_cast<FieldMotionRange*>(&object->motion);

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

        FieldObject* found = static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(key, 0xFFFFFFFF);

        if (found)
        {
            FieldVec4B position = ((FieldPosition30*)found)->position;
            position.y += height;
            field_subtract(position, reinterpret_cast<FieldMotionRange*>(&object->motion)->position);
            field_range_flag(object, 0);
            motion->set_range_target(field_length_xyz(position), duration);
        }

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
 * @brief Queue a callback using the packed script word.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F09C0()
{
    u32 operand = *current;
    u32 value = operand & 0xFF;
    bool mode = (operand & 0x100) != 0;
    FieldDisplayEffectRequest* command = new FieldDisplayEffectRequest;
    command->enabled = 1;
    command->unk19 = 1;
    command->unk1a = mode;
    command->level = value;
    g_update_list->append_node(command, -1);
    return 1;
}

/**
 * @brief Set the view setting FieldCamera eases on the active camera (clamped to 1..44) at once, or over a number of
 * frames.
 * @param count Operand count.
 * @return One.
 */
s32 FieldScriptCursorU32::func_001F0A80(u32 count)
{
    float target = *(float*)current++;
    s32 steps = 15;

    if (count > 1)
    {
        steps = (s32)*current;
    }

    FieldCamera* object = static_cast<FieldCamera*>(g_field_context_ref->context->camera);

    if ((float)steps == 0.0f)
    {
        object->unk334 = target;

        if (object->active_camera)
        {
            float value = object->unk334;

            if (value < 1.0f)
            {
                value = 1.0f;
            }

            if (!(value <= 44.0f))
            {
                value = 44.0f;
            }

            object->active_camera->unk24c = value;
        }
    }
    else
    {
        object->unk338 = target;
        object->unk33c = (target - object->unk334) / (float)steps;
        object->unk340 = (float)steps;
    }

    return 1;
}

s32 FieldScriptCursorU32::func_001F0B40()
{
    static_cast<FieldCamera*>(g_field_context_ref->context->camera)->motion.unk210_2 = (*current & 1) != 0;
    return 1;
}

/**
 * @brief Wait until the selected motion's command list is done.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldScriptCursorU32::wait_camera_commands()
{
    if (selected_commands(unk420)->is_finished())
    {
        unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Queue a zoom change on the selected motion's list.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_camera_zoom()
{
    float target = ((float*)current)[1];
    FieldSetZoomCommand* command = new FieldSetZoomCommand((float)*current, target);
    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a change of the camera offset's length.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_camera_offset_length()
{
    float magnitude = ((float*)current)[1];
    FieldSetOffsetLengthCommand* command = new FieldSetOffsetLengthCommand((float)*current, magnitude);
    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

s32 restore_camera_view(void* unused)
{
    FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
    camera->focus.restore_saved_position();
    camera->motion.restore_saved_view();
    return 1;
}

/**
 * @brief Save the camera view and the focus position, waiting while the default camera is shown.
 * @return Zero when the default name is active, otherwise one.
 */
s32 FieldScriptCursorU32::save_camera_view()
{
    FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);

    if (strcmp(camera->camera_name, D_31A7E0) == 0)
    {
        unk14 = 1.0f;
        return 0;
    }

    camera->motion.save_view();
    camera->focus.save_position();
    return 1;
}

/**
 * @brief Drop the selected motion's queued commands and its track.
 * @return One.
 */
s32 FieldScriptCursorU32::clear_camera_commands()
{
    FieldTransformMotion* motion = selected_motion(unk420);
    motion->commands->release_nodes();
    motion->commands->delay = 0.0f;
    motion->interpolating = 0;
    motion->track->clear();
    return 1;
}

void FieldCameraMotionTrack::clear()
{
    FieldMotionTrack::clear();
    release_timing();
}

/**
 * @brief Queue a delay that starts once an event runs.
 * @return One.
 */
s32 FieldScriptCursorU32::queue_camera_delay()
{
    FieldEventDelayCommand* command = new FieldEventDelayCommand(*current);
    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a wait until the selected motion stops moving.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_wait_camera_motion()
{
    FieldWaitMotionCommand* command = new FieldWaitMotionCommand;
    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

/**
 * @brief Set the object the focus follows and the camera mode (default, 1, or 3 with offsets behind the object).
 * @param count Operand count.
 * @return Always one.
 */
s32 FieldScriptCursorU32::set_camera_follow_target(u32 count)
{
    u32 key = *current++;
    u32 flags = *current++;
    FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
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
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_start_camera_track()
{
    FieldStartMotionTrackCommand* command = new FieldStartMotionTrackCommand;
    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a ground distance change on the selected motion's list.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_camera_distance()
{
    float target = ((float*)current)[1];
    FieldSetDistanceCommand* command = new FieldSetDistanceCommand((float)*current, target);
    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a height change for the selected motion.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_camera_height()
{
    float target = ((float*)current)[1];
    FieldSetHeightCommand* command = new FieldSetHeightCommand((float)*current, target);
    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a roll change, converted from script degrees.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_camera_roll()
{
    float target = 6.2831854820251465f * ((float)(s32)current[1] / 360.0f);
    FieldSetRollCommand* command = new FieldSetRollCommand((float)*current, target);
    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a yaw turn, converted from script degrees.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_camera_turn()
{
    float target = 6.2831854820251465f * ((float)(s32)current[1] / 360.0f);
    FieldTurnYawCommand* command = new FieldTurnYawCommand((float)*current, target);
    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a new track for the selected motion, copying its keys and optional timing pairs from the script.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_camera_track()
{
    FieldSetMotionTrackCommand* command = new FieldSetMotionTrackCommand;
    s32 word_count = (s32)*current++;
    u32* source = current;
    s32 byte_count = word_count * sizeof(u32);
    command->records = resident_heap_allocate(g_field_context_ref->context->field_heap, byte_count);

    if (command->records != 0)
    {
        memcpy_guess(command->records, source, byte_count);
        command->record_count = word_count / 10;
    }

    current += word_count;
    u32* pairs;
    s32 pair_byte_count;
    s32 pair_word_count = (s32)*current++;

    if (pair_word_count > 0)
    {
        pair_byte_count = pair_word_count * sizeof(u32);
        float first = *(float*)current++;
        float second = *(float*)current++;
        pairs = current;
        command->timing_pairs = resident_heap_allocate(g_field_context_ref->context->field_heap, pair_byte_count);

        if (command->timing_pairs != 0)
        {
            memcpy_guess(command->timing_pairs, pairs, pair_byte_count);
            command->timing_pair_count = pair_word_count / 2;
            command->timing_first = first;
            command->timing_second = second;
        }
    }

    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a target position for the selected motion; option bit 0 eases toward it instead of jumping.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_camera_position()
{
    u8 flags = *(u8*)current++;
    FieldVec4A value;
    value.x = (float)*(s32*)current++;
    value.y = (float)*(s32*)current++;
    value.z = (float)*(s32*)current;
    FieldSetTargetPositionCommand* command = new FieldSetTargetPositionCommand(flags, value);
    selected_commands(unk420)->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a switch to the named scene camera; a fifth operand word sets switch option 1.
 * @param count Operand count supplied by the dispatcher.
 * @return Always one.
 */
s32 FieldScriptCursorBytes::switch_named_camera(u32 count)
{
    u32 value = 0;

    if (count > 4)
    {
        value = current[16];
    }

    u32 flags = (value != 0) | 0x2;
    queue_named_camera_switch(g_field_context_ref->context->camera, current, flags);
    return 1;
}
