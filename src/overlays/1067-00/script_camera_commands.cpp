#include "include_asm.h"
#include "main/sound.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/script_camera_commands.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_camera.h"

/** Script callback view over the current packed operand bytes. */
struct FieldScriptCursorBytes
{
    /**
     * @brief Retain the operand record and its optional trailing flag.
     * @param count Operand count supplied by the dispatcher.
     * @return Always one.
     */
    s32 func_001F1E10(u32 count);

    u8 unk00[0x548];
    u8* current;
};

struct FieldScriptCursorU32
{
    s32 func_001F0B40();

    /**
     * @brief Queue a command borrowing pairs from the script.
     * @param count Operand count.
     * @return Always one.
     */
    s32 func_001F0360(u32 count);

    /**
     * @brief Queue a command with a float value and duration.
     * @return Always one.
     */
    s32 func_001F04D0();

    /**
     * @brief Set the camera motion's two-bit mode; going from a nonzero mode to zero eases its angle to zero.
     * @return Always one.
     */
    s32 func_001F0670();

    /**
     * @brief Select a range mode and update its transition.
     * @param count Operand count.
     * @return One.
     */
    s32 func_001F06E0(u32 count);

    /**
     * @brief Allocate a packed-field callback and append it to the object list.
     * @return One.
     */
    s32 func_001F09C0();

    /**
     * @brief Set the current bound or its transition rate.
     * @param count Operand count.
     * @return One.
     */
    s32 func_001F0A80(u32 count);

    /**
     * @brief Wait while the selected command list is pending.
     * @return Zero while waiting, otherwise one.
     */
    s32 func_001F0B80();

    /**
     * @brief Queue a target and duration command.
     * @return One.
     */
    s32 func_001F0C00();

    /**
     * @brief Queue planar movement from the script duration and magnitude.
     * @return One.
     */
    s32 func_001F0D20();

    /**
     * @brief Test the default camera name and save motion state for other names.
     * @return Zero for the default name, otherwise one.
     */
    s32 func_001F0E80();

    /**
     * @brief Clear the selected command list and motion track.
     * @return One.
     */
    s32 func_001F0F00();

    /**
     * @brief Queue a command waiting to set the selected owner timer.
     * @return One.
     */
    s32 func_001F0FC0();

    /**
     * @brief Queue a command that waits for the owning motion.
     * @return One.
     */
    s32 func_001F10B0();

    /**
     * @brief Script command: set what the camera follows and how.
     * @param count Operand count.
     * @return Always one.
     */
    s32 func_001F1190(u32 count);

    /**
     * @brief Queue a motion callback after resident readiness.
     * @return One.
     */
    s32 func_001F1410();

    /**
     * @brief Queue a planar target and duration.
     * @return One.
     */
    s32 func_001F14F0();

    /**
     * @brief Queue a motion target on the selected owner.
     * @return One.
     */
    s32 func_001F1610();

    /**
     * @brief Queue an angular target converted from script degrees.
     * @return One.
     */
    s32 func_001F1730();

    /**
     * @brief Queue rotation from the script duration and target.
     * @return One.
     */
    s32 func_001F1880();

    /**
     * @brief Copy scripted record and pair buffers into a queued command.
     * @return Always one.
     */
    s32 func_001F19D0();

    /**
     * @brief Queue a motion vector and its command flags.
     * @return One.
     */
    s32 func_001F1CD0();

    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x408];
    u32 unk420;
    u8 unk424[0x124];
    u32* current;
};

/** Partial command holder and its containing context object. */
struct FieldCommandList8
{
    u8 unk00[4];
    LibUpdateList* list;
};

struct FieldContext14Commands
{
    u8 unk00[0x30];
    FieldCommandList8 unk30;
    u8 unk38[0x218];
    FieldCommandList8 unk250;
};

struct FieldState3D3
{
    u8 unk00[0x24C];
    float unk24c;
    u8 unk250[0x183];
    u8 unk3d3;
};

struct FieldPosition30 { u8 unk00[0x20]; FieldVec4A position; };
struct FieldRangeContext371
{
    u8 unk00[0x30];
    FieldMotionRange motion;
    u8 unk1d0[0x130];
    FieldListObject* unk300;
    u8 unk304[4];
    FieldState3D3* unk308;
    u8 unk30c[0x28];
    float current;
    float target;
    float change;
    float duration;
    u8 unk344[0x2C];
    u8 unk370_0 : 1;
    u8 unk370_1_7 : 7;
};

extern const char D_31A7E0[];

struct FieldContextMotionChannels
{
    u8 unk00[0x30];
    FieldTransformMotion unk30;
    u8 unkC0[0x190];
    FieldTransformMotion unk250;
};

struct FieldContext14F0E40 { u8 unk00[0x14]; u8* object; };
struct FieldObjectBit240
{
    u8 pad[0x240];
    u8 unk240_0_1 : 2;
    u8 unk240_2 : 1;
    u8 unk240_3_7 : 5;
};

/**
 * @brief Update the context flag and its linked receiver.
 * @param object Context receiver.
 * @param value New flag value.
 */
static inline void field_range_flag(FieldRangeContext371* object, u8 value)
{
    object->unk370_0 = value;

    if (object->unk308)
    {
        object->unk308->unk3d3 = value;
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
 * @brief Set two float bounds for the context object, optionally selecting a named entry.
 * @param cursor Float operand cursor followed by the optional entry name.
 * @param count Number of command operands; the second bound defaults to one million.
 * @return Always one.
 */
s32 set_context_bounds(FieldScriptCursorF32* cursor, u32 count)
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
 * @brief Queue a curve command borrowing the remaining pairs from the script.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F0360(u32 count)
{
    u32 pair_count = (count - 2) >> 1;

    if (pair_count == 0)
    {
        return 1;
    }

    FieldFloatPairsCommand* command = new FieldFloatPairsCommand;

    if (command == 0)
    {
        unk14 = 1.0f;
        return 1;
    }

    float first = *(float*)current++;
    float second = (float)*current++;
    FieldFloatPair8* pairs = (FieldFloatPair8*)current;
    command->unk1c = pair_count;
    command->unk20 = first;
    command->unk24 = second;
    command->unk28 = pairs;
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a command with a float value and an unsigned duration.
 * @return Always one; allocation failure sets the cursor wait value to one.
 */
s32 FieldScriptCursorU32::func_001F04D0()
{
    float first = *(float*)current++;
    float second = (float)*current;
    FieldFloatDurationCommand* command = new FieldFloatDurationCommand(first, second);

    if (command == 0)
    {
        unk14 = 1.0f;
        return 1;
    }

    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

s32 func_001F0620(FieldScriptCursorF32* cursor)
{
    float first = *cursor->current++;
    float second = *cursor->current;
    FieldContext14F0E40* context = (FieldContext14F0E40*)g_field_context_ref->context;
    start_screen_offset(reinterpret_cast<FieldCameraMotion*>(context->object + 0x30), first, second);
    return 1;
}

/**
 * @brief Set the camera motion's two-bit mode; going from a nonzero mode to zero eases its angle to zero.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F0670()
{
    u8 mode = *current;
    FieldCameraMotion* motion = &static_cast<FieldCamera*>(g_field_context_ref->context->camera)->unk30;
    u8 previous = motion->unk210_0_1;

    motion->unk210_0_1 = mode;

    if (previous != 0 && mode == 0)
    {
        reinterpret_cast<FieldMotionAngle*>(motion)->set_angle_target(0.0f, 30.0f);
    }

    return 1;
}

/**
 * @brief Select a range mode and update its transition.
 * @param count Operand count.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F06E0(u32 count)
{
    float duration = 0.0f;
    FieldRangeContext371* object = (FieldRangeContext371*)g_field_context_ref->context->camera;
    FieldMotionRange* motion;
    u32 mode = *current++;
    motion = &object->motion;

    if (mode != 2 && object->unk300)
    {
        lib_object_detach_owner(object->unk300);
        object->unk300->release();
        object->unk300 = 0;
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
            field_subtract(position, object->motion.position);
            field_range_flag(object, 0);
            motion->set_range_target(field_length_xyz(position), duration);
        }

        break;
    }
    case 2:
    {
        float first = *(float*)current++;
        u32 value = *current;
        reinterpret_cast<FieldCamera*>(object)->setup_depth_of_field(value, first);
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
    FieldClass150630* command = new FieldClass150630;
    command->unk18 = 1;
    command->unk19 = 1;
    command->unk1a = mode;
    command->unk1c = value;
    g_update_list->append_node(command, -1);
    return 1;
}

/**
 * @brief Set a range bound or its transition rate.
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

    FieldRangeContext371* object = (FieldRangeContext371*)g_field_context_ref->context->camera;

    if ((float)steps == 0.0f)
    {
        object->current = target;

        if (object->unk308)
        {
            float value = object->current;

            if (value < 1.0f)
            {
                value = 1.0f;
            }

            if (!(value <= 44.0f))
            {
                value = 44.0f;
            }

            object->unk308->unk24c = value;
        }
    }
    else
    {
        object->target = target;
        object->change = (target - object->current) / (float)steps;
        object->duration = (float)steps;
    }

    return 1;
}

s32 FieldScriptCursorU32::func_001F0B40()
{
    FieldContext14F0E40* context = (FieldContext14F0E40*)g_field_context_ref->context;
    FieldObjectBit240* object = (FieldObjectBit240*)context->object;
    object->unk240_2 = (*current & 1) != 0;
    return 1;
}

/**
 * @brief Wait while the selected command list has a timer or queued nodes.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldScriptCursorU32::func_001F0B80()
{
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    if (static_cast<FieldMotionCommandList*>(channel->list)->is_finished())
    {
        unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Queue a motion target with the script duration.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F0C00()
{
    float target = ((float*)current)[1];
    FieldTargetDurationCommand* command = new FieldTargetDurationCommand((float)*current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue planar movement from the script duration and magnitude.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F0D20()
{
    float magnitude = ((float*)current)[1];
    FieldPlanarMagnitudeCommand* command = new FieldPlanarMagnitudeCommand((float)*current, magnitude);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

s32 func_001F0E40(void* unused)
{
    FieldContext14F0E40* context = (FieldContext14F0E40*)g_field_context_ref->context;
    FieldCamera* camera = reinterpret_cast<FieldCamera*>(context->object);
    camera->unk250.restore_saved_position();
    camera->unk30.restore_saved_view();
    return 1;
}

/**
 * @brief Test the default camera name and save motion state for other names.
 * @return Zero when the default name is active, otherwise one.
 */
s32 FieldScriptCursorU32::func_001F0E80()
{
    FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);

    if (strcmp(camera->camera_name, D_31A7E0) == 0)
    {
        unk14 = 1.0f;
        return 0;
    }

    camera->unk30.save_view();
    camera->unk250.save_position();
    return 1;
}

/**
 * @brief Clear the selected command list and motion track.
 * @return One.
 */
s32 FieldScriptCursorU32::func_001F0F00()
{
    FieldContextMotionChannels* context = (FieldContextMotionChannels*)g_field_context_ref->context->camera;
    FieldTransformMotion* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &context->unk30;
    }
    else
    {
        channel = &context->unk250;
    }

    channel->unk04->release_nodes();
    channel->unk04->unk78 = 0.0f;
    channel->unk81_0 = 0;
    channel->unk08->clear();
    return 1;
}

void FieldCameraMotionTrack::clear()
{
    FieldMotionTrack::clear();
    release_timing();
}

/**
 * @brief Queue a command waiting to set the selected owner timer.
 * @return One.
 */
s32 FieldScriptCursorU32::func_001F0FC0()
{
    FieldReadyTimerCommand* command = new FieldReadyTimerCommand(*current);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a command waiting for the selected motion receiver.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F10B0()
{
    FieldWaitMotionCommand* command = new FieldWaitMotionCommand;
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Script command: set what the camera follows and how.
 * @param count Operand count.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F1190(u32 count)
{
    u32 key = *current++;
    u32 flags = *current++;
    FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
    FieldCameraMotion* motion = &camera->unk30;
    FieldFollowMotion* follow = &camera->unk250;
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

        motion->unk50 = motion_offset;
        follow->unk50 = follow_offset;

        if (snap)
        {
            FieldActor* target = follow->unka0;
            FieldVec4B position;
            follow->get_followed_position(target, &position);
            follow->add_rotated_offset(target, &position);
            follow->unk30 = reinterpret_cast<const FieldVec4A&>(position);
            follow->unk10 = reinterpret_cast<const FieldVec4A&>(position);
            motion->move_behind_target(target, &position);
            motion->unk30 = reinterpret_cast<const FieldVec4A&>(position);
            motion->unk10 = reinterpret_cast<const FieldVec4A&>(position);
            const FieldVec4B* base = reinterpret_cast<const FieldVec4B*>(&follow->unk10);
            FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(motion->unk10) - *base;
            resident_sound_set_listener(g_sound, camera->unk308, 300.0f, 1000.0f);
        }

        break;
    }
    default:
        camera->mode = 0;
        resident_sound_set_listener(g_sound, motion->unk00, 300.0f, 1000.0f);
        break;
    }

    return 1;
}

/**
 * @brief Queue a command waiting to invoke the selected motion callback.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F1410()
{
    FieldReadyInvokeCommand* command = new FieldReadyInvokeCommand;
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue scalar motion from the script duration and target.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F14F0()
{
    float target = ((float*)current)[1];
    FieldClass151360* command = new FieldClass151360((float)*current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue scalar motion from the script duration and target.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F1610()
{
    float target = ((float*)current)[1];
    FieldClass151380* command = new FieldClass151380((float)*current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue angular motion from the script duration and target.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F1730()
{
    float target = 6.2831854820251465f * ((float)(s32)current[1] / 360.0f);
    FieldClass1513A0* command = new FieldClass1513A0((float)*current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue rotation from the script duration and target.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F1880()
{
    float target = 6.2831854820251465f * ((float)(s32)current[1] / 360.0f);
    FieldClass1513C0* command = new FieldClass1513C0((float)*current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Copy scripted record and pair buffers into a queued command.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F19D0()
{
    FieldSecondBufferCommand* command = new FieldSecondBufferCommand;
    s32 word_count = (s32)*current++;
    u32* source = current;
    s32 byte_count = word_count * sizeof(u32);
    command->unk1c = resident_heap_allocate(g_field_context_ref->context->field_heap, byte_count);

    if (command->unk1c != 0)
    {
        memcpy_guess(command->unk1c, source, byte_count);
        command->unk20 = word_count / 10;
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
        command->unk24 = resident_heap_allocate(g_field_context_ref->context->field_heap, pair_byte_count);

        if (command->unk24 != 0)
        {
            memcpy_guess(command->unk24, pairs, pair_byte_count);
            command->unk30 = pair_word_count / 2;
            command->unk28 = first;
            command->unk2c = second;
        }
    }

    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a motion vector and its command flags.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001F1CD0()
{
    u8 flags = *(u8*)current++;
    FieldVec4A value;
    value.x = (float)*(s32*)current++;
    value.y = (float)*(s32*)current++;
    value.z = (float)*(s32*)current;
    FieldMotionVectorCommand* command = new FieldMotionVectorCommand(flags, value);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->camera;
    FieldCommandList8* channel;

    if (((unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    channel->list->append_node(command, -1);
    return 1;
}

/**
 * @brief Retain the operand record and its optional trailing flag.
 * @param count Operand count supplied by the dispatcher.
 * @return Always one.
 */
s32 FieldScriptCursorBytes::func_001F1E10(u32 count)
{
    u32 value = 0;

    if (count > 4)
    {
        value = current[16];
    }

    u32 flags = (value != 0) | 0x2;
    func_00225790(g_field_context_ref->context->camera, current, flags);
    return 1;
}
