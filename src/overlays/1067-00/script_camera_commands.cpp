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
    u8 unk00[0x548];
    u8* current;
};

struct FieldScriptCursorU32
{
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

/** Partial motion state containing its saved vector and active index. */
struct FieldMotionCaptureAC
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    u8 unk20[0x50];
    u32 unk70;
    u8 unk74[0x1C];
    FieldVec4A unk90;
    u32 unkA0;
    s32 unkA4;
    s32 unkA8;
};

/** Partial context containing both motion states and its copied name. */
struct FieldContextName36E
{
    u8 unk00[0x30];
    FieldCopyState unk30;
    u8 unk190[0xC0];
    FieldMotionCaptureAC unk250;
    u8 unk300[0x5D];
    char unk35d[17];
};

extern "C" const char D_31A7E0[];

struct FieldContextMotionChannels
{
    u8 unk00[0x30];
    FieldClass151460 unk30;
    u8 unkC0[0x190];
    FieldClass151460 unk250;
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
extern "C" s32 func_001F02E0(FieldScriptCursorF32* cursor, u32 count)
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

    func_00225150(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14), name, first, second);
    return 1;
}

/**
 * @brief Queue a curve command borrowing the remaining pairs from the script.
 * @param cursor Script operands and channel-selection state.
 * @param count Number of operand words.
 * @return Always one.
 */
extern "C" s32 func_001F0360(FieldScriptCursorU32* cursor, u32 count)
{
    u32 pair_count = (count - 2) >> 1;

    if (pair_count == 0)
    {
        return 1;
    }

    FieldClass1512C0* command = new FieldClass1512C0;

    if (command == 0)
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    float first = *(float*)cursor->current++;
    float second = (float)*cursor->current++;
    FieldFloatPair8* pairs = (FieldFloatPair8*)cursor->current;
    command->unk1c = pair_count;
    command->unk20 = first;
    command->unk24 = second;
    command->unk28 = pairs;
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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
 * @param cursor Script operands and channel-selection state.
 * @return Always one; allocation failure sets the cursor wait value to one.
 */
extern "C" s32 func_001F04D0(FieldScriptCursorU32* cursor)
{
    float first = *(float*)cursor->current++;
    float second = (float)*cursor->current;
    FieldClass1512E0* command = new FieldClass1512E0(first, second);

    if (command == 0)
    {
        cursor->unk14 = 1.0f;
        return 1;
    }

    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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

extern "C" s32 func_001F0620(FieldScriptCursorF32* cursor)
{
    float first = *cursor->current++;
    float second = *cursor->current;
    FieldContext14F0E40* context = (FieldContext14F0E40*)g_field_context_ref->context;
    func_002097F0(reinterpret_cast<FieldClass1514D0*>(context->object + 0x30), first, second);
    return 1;
}

/**
 * @brief Set the camera motion's two-bit mode; going from a nonzero mode to zero eases its angle to zero.
 * @param cursor Script operands.
 * @return Always one.
 */
extern "C" s32 func_001F0670(FieldScriptCursorU32* cursor)
{
    u8 mode = *cursor->current;
    FieldClass1514D0* motion = &static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk30;
    u8 previous = motion->unk210_0_1;

    motion->unk210_0_1 = mode;

    if (previous != 0 && mode == 0)
    {
        func_00209CF0(reinterpret_cast<FieldMotionAngle*>(motion), 0.0f, 30.0f);
    }

    return 1;
}

/**
 * @brief Select a range mode and update its transition.
 * @param cursor Script operands.
 * @param count Operand count.
 * @return Always one.
 */
extern "C" s32 func_001F06E0(FieldScriptCursorU32* cursor, u32 count)
{
    float duration = 0.0f;
    FieldRangeContext371* object = (FieldRangeContext371*)g_field_context_ref->context->unk14;
    FieldMotionRange* motion;
    u32 mode = *cursor->current++;
    motion = &object->motion;

    if (mode != 2 && object->unk300)
    {
        lib_object_detach_owner(object->unk300);
        object->unk300->func_001DD7B0();
        object->unk300 = 0;
    }

    switch (mode)
    {
    case 0:
        if (count > 1)
        {
            duration = *(float*)cursor->current++;
        }

        field_range_flag(object, 1);
        func_002098C0(motion, 0.0f, duration);
        break;
    case 1:
    {
        s32 key = *cursor->current++;
        float height = *(float*)cursor->current++;

        if (count > 3)
        {
            duration = *(float*)cursor->current++;
        }

        FieldFlaggedListObject* found = func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04, key, 0xFFFFFFFF);

        if (found)
        {
            FieldVec4B position = ((FieldPosition30*)found)->position;
            position.y += height;
            field_subtract(position, object->motion.position);
            field_range_flag(object, 0);
            func_002098C0(motion, field_length_xyz(position), duration);
        }

        break;
    }
    case 2:
    {
        float first = *(float*)cursor->current++;
        u32 value = *cursor->current;
        func_00225550(reinterpret_cast<FieldClass152410*>(object), value, first);
        break;
    }
    default:
        if (count > 1)
        {
            duration = *(float*)cursor->current++;
        }

        field_range_flag(object, 1);
        func_002098C0(motion, 0.0f, duration);
        break;
    }

    return 1;
}

/**
 * @brief Queue a callback using the packed script word.
 * @param cursor Script operand cursor.
 * @return Always one.
 */
extern "C" s32 func_001F09C0(FieldScriptCursorU32* cursor)
{
    u32 operand = *cursor->current;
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
 * @param cursor Script operands.
 * @param count Operand count.
 * @return One.
 */
extern "C" s32 func_001F0A80(FieldScriptCursorU32* cursor, u32 count)
{
    float target = *(float*)cursor->current++;
    s32 steps = 15;

    if (count > 1)
    {
        steps = (s32)*cursor->current;
    }

    FieldRangeContext371* object = (FieldRangeContext371*)g_field_context_ref->context->unk14;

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

s32 func_001F0B40(FieldScriptCursorU32* cursor)
{
    FieldContext14F0E40* context = (FieldContext14F0E40*)g_field_context_ref->context;
    FieldObjectBit240* object = (FieldObjectBit240*)context->object;
    object->unk240_2 = (*cursor->current & 1) != 0;
    return 1;
}

/**
 * @brief Wait while the selected command list has a timer or queued nodes.
 * @param cursor Script channel-selection and wait state.
 * @return Zero while waiting, otherwise one.
 */
extern "C" s32 func_001F0B80(FieldScriptCursorU32* cursor)
{
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &object->unk30;
    }
    else
    {
        channel = &object->unk250;
    }

    if (static_cast<FieldClass151490*>(channel->list)->func_00239880())
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Queue a motion target with the script duration.
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F0C00(FieldScriptCursorU32* cursor)
{
    float target = ((float*)cursor->current)[1];
    FieldClass151300* command = new FieldClass151300((float)*cursor->current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F0D20(FieldScriptCursorU32* cursor)
{
    float magnitude = ((float*)cursor->current)[1];
    FieldClass151320* command = new FieldClass151320((float)*cursor->current, magnitude);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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
    u8* object = context->object;
    func_001FF400(object + 0x250);
    func_002099B0(reinterpret_cast<FieldClass1514D0*>(object + 0x30));
    return 1;
}

/**
 * @brief Test the default camera name and save motion state for other names.
 * @param cursor Script wait state.
 * @return Zero when the default name is active, otherwise one.
 */
extern "C" s32 func_001F0E80(FieldScriptCursorU32* cursor)
{
    FieldContextName36E* object = (FieldContextName36E*)g_field_context_ref->context->unk14;

    if (strcmp(object->unk35d, D_31A7E0) == 0)
    {
        cursor->unk14 = 1.0f;
        return 0;
    }

    func_00209B30(&object->unk30);
    func_001FF460((u8*)&object->unk250);
    return 1;
}

/**
 * @brief Clear the selected command list and motion track.
 * @param cursor Channel selection.
 * @return One.
 */
extern "C" s32 func_001F0F00(FieldScriptCursorU32* cursor)
{
    FieldContextMotionChannels* context = (FieldContextMotionChannels*)g_field_context_ref->context->unk14;
    FieldClass151460* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
    {
        channel = &context->unk30;
    }
    else
    {
        channel = &context->unk250;
    }

    channel->unk04->func_001DD730();
    channel->unk04->unk78 = 0.0f;
    channel->unk81_0 = 0;
    channel->unk08->func_002DDA70();
    return 1;
}

void FieldClass15B900::func_002DDA70()
{
    FieldClass15B950::func_002DDA70();
    func_002DCD20();
}

/**
 * @brief Queue a command waiting to set the selected owner timer.
 * @param cursor Duration and channel selection.
 * @return One.
 */
extern "C" s32 func_001F0FC0(FieldScriptCursorU32* cursor)
{
    FieldClass1513E0* command = new FieldClass1513E0(*cursor->current);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F10B0(FieldScriptCursorU32* cursor)
{
    FieldClass151340* command = new FieldClass151340;
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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

extern "C" void func_001FF5A0(void* object, u32 key, u32 option);

extern "C" void func_001FF740(FieldClass150D00* object, FieldClass152430* target, FieldVec4B* position);

extern "C" void func_001FF680(FieldClass150D00* object, FieldClass152430* target, FieldVec4B* position);

/**
 * @brief Script command: set what the camera follows and how.
 * @param cursor Script operands.
 * @param count Operand count.
 * @return Always one.
 */
extern "C" s32 func_001F1190(FieldScriptCursorU32* cursor, u32 count)
{
    u32 key = *cursor->current++;
    u32 flags = *cursor->current++;
    FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
    FieldClass1514D0* motion = &camera->unk30;
    FieldClass150D00* follow = &camera->unk250;
    u32 snap = flags & 2;

    func_001FF5A0(follow, key, snap != 0);

    switch (flags & 5)
    {
    case 1:
        camera->unk36e = 1;
        break;
    case 4:
    {
        camera->unk36e = 3;
        FieldVec4A motion_offset(0.0f, 0.0f, 0.0f, 0.0f);
        FieldVec4A follow_offset(0.0f, 0.0f, 0.0f, 0.0f);

        if (count > 2)
        {
            motion_offset.x = (float)(s32)*cursor->current++;
            motion_offset.y = (float)(s32)*cursor->current++;
            motion_offset.z = (float)(s32)*cursor->current++;
            follow_offset.x = (float)(s32)*cursor->current++;
            follow_offset.y = (float)(s32)*cursor->current++;
            follow_offset.z = (float)(s32)*cursor->current++;
        }

        motion->unk50 = motion_offset;
        follow->unk50 = follow_offset;

        if (snap)
        {
            FieldClass152430* target = follow->unka0;
            FieldVec4B position;
            func_001FF740(follow, target, &position);
            func_001FF680(follow, target, &position);
            follow->unk30 = reinterpret_cast<const FieldVec4A&>(position);
            follow->unk10 = reinterpret_cast<const FieldVec4A&>(position);
            func_0020A790(motion, target, &position);
            motion->unk30 = reinterpret_cast<const FieldVec4A&>(position);
            motion->unk10 = reinterpret_cast<const FieldVec4A&>(position);
            const FieldVec4B* base = reinterpret_cast<const FieldVec4B*>(&follow->unk10);
            FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(motion->unk10) - *base;
            resident_sound_set_listener(g_sound, camera->unk308, 300.0f, 1000.0f);
        }

        break;
    }
    default:
        camera->unk36e = 0;
        resident_sound_set_listener(g_sound, motion->unk00, 300.0f, 1000.0f);
        break;
    }

    return 1;
}

/**
 * @brief Queue a command waiting to invoke the selected motion callback.
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F1410(FieldScriptCursorU32* cursor)
{
    FieldClass151400* command = new FieldClass151400;
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F14F0(FieldScriptCursorU32* cursor)
{
    float target = ((float*)cursor->current)[1];
    FieldClass151360* command = new FieldClass151360((float)*cursor->current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F1610(FieldScriptCursorU32* cursor)
{
    float target = ((float*)cursor->current)[1];
    FieldClass151380* command = new FieldClass151380((float)*cursor->current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F1730(FieldScriptCursorU32* cursor)
{
    float target = 6.2831854820251465f * ((float)(s32)cursor->current[1] / 360.0f);
    FieldClass1513A0* command = new FieldClass1513A0((float)*cursor->current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F1880(FieldScriptCursorU32* cursor)
{
    float target = 6.2831854820251465f * ((float)(s32)cursor->current[1] / 360.0f);
    FieldClass1513C0* command = new FieldClass1513C0((float)*cursor->current, target);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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
 * @param cursor Script operands and channel-selection state.
 * @return Always one.
 */
extern "C" s32 func_001F19D0(FieldScriptCursorU32* cursor)
{
    FieldClass151420* command = new FieldClass151420;
    s32 word_count = (s32)*cursor->current++;
    u32* source = cursor->current;
    s32 byte_count = word_count * sizeof(u32);
    command->unk1c = resident_heap_allocate(g_field_context_ref->context->unk6c, byte_count);

    if (command->unk1c != 0)
    {
        memcpy_guess(command->unk1c, source, byte_count);
        command->unk20 = word_count / 10;
    }

    cursor->current += word_count;
    u32* pairs;
    s32 pair_byte_count;
    s32 pair_word_count = (s32)*cursor->current++;

    if (pair_word_count > 0)
    {
        pair_byte_count = pair_word_count * sizeof(u32);
        float first = *(float*)cursor->current++;
        float second = *(float*)cursor->current++;
        pairs = cursor->current;
        command->unk24 = resident_heap_allocate(g_field_context_ref->context->unk6c, pair_byte_count);

        if (command->unk24 != 0)
        {
            memcpy_guess(command->unk24, pairs, pair_byte_count);
            command->unk30 = pair_word_count / 2;
            command->unk28 = first;
            command->unk2c = second;
        }
    }

    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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
 * @param cursor Script coordinates, flags, and channel selection.
 * @return Always one.
 */
extern "C" s32 func_001F1CD0(FieldScriptCursorU32* cursor)
{
    u8 flags = *(u8*)cursor->current++;
    FieldVec4A value;
    value.x = (float)*(s32*)cursor->current++;
    value.y = (float)*(s32*)cursor->current++;
    value.z = (float)*(s32*)cursor->current;
    FieldClass151440* command = new FieldClass151440(flags, value);
    FieldContext14Commands* object = (FieldContext14Commands*)g_field_context_ref->context->unk14;
    FieldCommandList8* channel;

    if (((cursor->unk420 >> 16) & 0xFFFF) == 0)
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
 * @param cursor Current packed operand record.
 * @param count Operand count supplied by the dispatcher.
 * @return Always one.
 */
extern "C" s32 func_001F1E10(FieldScriptCursorBytes* cursor, u32 count)
{
    u32 value = 0;

    if (count > 4)
    {
        value = cursor->current[16];
    }

    u32 flags = (value != 0) | 0x2;
    func_00225790(g_field_context_ref->context->unk14, cursor->current, flags);
    return 1;
}
