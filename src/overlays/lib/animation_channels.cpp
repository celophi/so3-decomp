#include "include_asm.h"
#include "main/dma_queue.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/light_glare.h"
#include "main/resident_data.h"
#include "overlays/lib/model.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/vector_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/skin_vu0.h"
#include "ee.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/emission.h"

extern "C" {

s32 func_004B3D60(void* object)
{
    return 0;
}

s32 func_004B3D70(void* object)
{
    return 0;
}

/**
 * @brief Clear the populated entries bound to a target, when the animation has entries.
 * @param object Animation object.
 * @param target Bound target to remove.
 */
extern "C" void func_004B3D80(LibAnimation* object, const void* target)
{
    if (object->entries)
    {
        s32 count = object->entry_count;

        for (s32 index = 0; index < count; index++)
        {
            LibAnimationEntry14* entry = &object->entries[index];

            if (entry->channel && entry->target == target)
            {
                entry->target = 0;
            }
        }
    }
}

/**
 * @brief Read a target's translation, rotation and scale from its animation channels.
 *
 * A whole-vector channel wins; otherwise up to three per-axis channels fill the components in order, and
 * per-axis rotation angles are converted to a quaternion.
 * @param object Animation object.
 * @param target Bound target to update.
 */
extern "C" void lib_animation_read_channel_pose(LibAnimation* object, LibAnimationTarget* target)
{
    LibClass173180* channel = lib_animation_find_channel_inline(object, target, LIB_ANIMATION_KIND_TRANSLATION, 0);

    if (channel)
    {
        LibVector4 value;
        channel->get_end_delta(&value);
        copy_vector(&target->channel_translation, &value);
    }
    else
    {
        LibVector4 value;
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        value.w = 0.0f;
        u8 found = 0;

        for (s32 i = 0; i < LIB_ANIMATION_AXIS_COUNT; i++)
        {
            channel = lib_animation_find_channel_inline(object, target, LIB_ANIMATION_KIND_TRANSLATION_AXIS, i);

            if (!channel)
            {
                break;
            }

            float component;
            channel->get_end_delta(&component);
            (&value.x)[i] = component;
            found = 1;
        }

        if (found)
        {
            copy_vector(&target->channel_translation, &value);
        }
    }

    channel = lib_animation_find_channel_inline(object, target, LIB_ANIMATION_KIND_ROTATION, 0);

    if (channel)
    {
        LibVector4 value;
        channel->get_end_delta(&value);
        copy_vector(&target->channel_rotation, &value);
    }
    else
    {
        LibVector4 angles;
        angles.x = 0.0f;
        angles.y = 0.0f;
        angles.z = 0.0f;
        angles.w = 0.0f;
        u8 found = 0;

        for (s32 i = 0; i < LIB_ANIMATION_AXIS_COUNT; i++)
        {
            channel = lib_animation_find_channel_inline(object, target, LIB_ANIMATION_KIND_ROTATION_AXIS, i);

            if (!channel)
            {
                break;
            }

            float angle;
            channel->get_end_delta(&angle);
            (&angles.x)[i] = angle;
            found = 1;
        }

        if (found)
        {
            LibVector4 rotation;
            func_004CE040(&rotation, &angles);
            copy_vector(&target->channel_rotation, &rotation);
        }
    }

    channel = lib_animation_find_channel_inline(object, target, LIB_ANIMATION_KIND_SCALE, 0);

    if (channel)
    {
        LibVector4 value;
        channel->get_end_delta(&value);
        copy_vector(&target->channel_scale, &value);
    }
    else
    {
        LibVector4 value;
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        value.w = 0.0f;
        u8 found = 0;

        for (s32 i = 0; i < LIB_ANIMATION_AXIS_COUNT; i++)
        {
            channel = lib_animation_find_channel_inline(object, target, LIB_ANIMATION_KIND_SCALE_AXIS, i);

            if (!channel)
            {
                break;
            }

            float component;
            channel->get_end_delta(&component);
            (&value.x)[i] = component;
            found = 1;
        }

        if (found)
        {
            copy_vector(&target->channel_scale, &value);
        }
    }
}

/**
 * @brief Apply one animation entry at a frame (func_004B4840's counterpart for func_004B43C0).
 * @param object Animation object.
 * @param entry Entry to apply.
 * @param frame Frame.
 * @param mode Mode passed through.
 * @param status Status so far.
 * @return The entry's status.
 */
extern "C" s32 func_004BD4F0(LibAnimation* object, LibAnimationEntry14* entry, float frame, s32 mode, s32 status);

/**
 * @brief Apply every eligible animation entry at a frame through func_004BD4F0.
 * @param object Animation object.
 * @param frame Requested frame; a negative frame leaves the animation marked as restarting.
 * @param mode Nonzero to stop at the first entry that returns a nonzero status.
 * @return Status of the last applied entry, or 0 when the animation has no entries.
 */
extern "C" s32 func_004B43C0(LibAnimation* object, float frame, s32 mode)
{
    s32 status;
    u8 restarting;
    s32 count;
    s32 index;

    if (object->entries == 0)
    {
        return 0;
    }

    object->longest_channel = 0;
    object->unk60 = 0;
    status = 0;
    restarting = !object->started;
    count = object->entry_count;

    for (index = 0; index < count; index++)
    {
        LibAnimationEntry14* entry = &object->entries[index];

        if (entry->channel != 0)
        {
            if (entry->target != 0 || (entry->kind >= LIB_ANIMATION_KIND_UNBOUND_FIRST && entry->kind < LIB_ANIMATION_KIND_SLOT))
            {
                if (entry->flags & LIB_ANIMATION_ENTRY_SKIP)
                {
                    continue;
                }

                if (!(entry->flags & LIB_ANIMATION_ENTRY_RESTART_ONLY) || restarting)
                {
                    if (object->unk60 == entry->target)
                    {
                        status = func_004BD4F0(object, entry, (float)(s32)frame, mode, status);
                    }
                    else
                    {
                        object->unk60 = 0;
                        status = func_004BD4F0(object, entry, frame, mode, status);
                    }
                }
            }
        }

        if (mode != 0 && status != 0)
        {
            break;
        }
    }

    if (!(frame < 0.0f))
    {
        object->started = 1;
    }

    return status;
}

/**
 * @brief Apply every eligible animation entry at a frame.
 * @param object Animation object.
 * @param frame Requested frame; a negative frame leaves the animation marked as restarting.
 * @param mode Nonzero to stop at the first entry that returns a nonzero status.
 * @return Status of the last applied entry, or 0 when the animation has no entries.
 */
s32 lib_animation_apply_frame(LibAnimation* object, float frame, s32 mode)
{
    s32 status;
    s32 count;
    u8 restarting;
    s32 index;

    if (object->entries == 0)
    {
        return 0;
    }

    object->unk60 = 0;
    object->longest_channel = 0;
    status = 0;
    restarting = !object->started;
    count = object->entry_count;

    for (index = 0; index < count; index++)
    {
        LibAnimationEntry14* entry = &object->entries[index];

        if (entry->channel != 0)
        {
            if (entry->target != 0 || (entry->kind >= LIB_ANIMATION_KIND_UNBOUND_FIRST && entry->kind < LIB_ANIMATION_KIND_SLOT))
            {
                if (entry->flags & LIB_ANIMATION_ENTRY_SKIP)
                {
                    continue;
                }

                if (!(entry->flags & LIB_ANIMATION_ENTRY_RESTART_ONLY) || restarting)
                {
                    if (object->unk60 == entry->target)
                    {
                        status = func_004B4840(object, entry, (float)(s32)frame, mode, status);
                    }
                    else
                    {
                        object->unk60 = 0;
                        status = func_004B4840(object, entry, frame, mode, status);
                    }
                }
            }
        }

        if (mode != 0 && status != 0)
        {
            break;
        }
    }

    if (!(frame < 0.0f))
    {
        object->started = 1;
    }

    return status;
}

/** Partial view of the object at D_001B664C: the scene number animations can be tied to. */
struct LibAnimationScene
{
    u8 unk00[0x14];
    s32 scene;
};

extern "C" LibAnimationScene* D_001B664C;

/**
 * @brief Apply every entry of one target at a frame, when the animation belongs to the current scene.
 * @param object Animation object.
 * @param target Target whose entries to apply.
 * @param frame Requested frame; a negative frame leaves the animation marked as restarting.
 * @param mode Nonzero to stop at the first entry that returns a nonzero status.
 * @return Status of the last applied entry, or 0 when nothing was applied.
 */
extern "C" s32 func_004B46E0(LibAnimation* object, LibAnimationTarget* target, float frame, s32 mode)
{
    if (object->entries == 0)
    {
        return 0;
    }

    if (object->unk6b && object->unk6b - 1 != D_001B664C->scene)
    {
        return 0;
    }

    object->longest_channel = 0;
    s32 status = 0;
    s32 count = object->entry_count;

    for (s32 index = 0; index < count; index++)
    {
        LibAnimationEntry14* entry = &object->entries[index];

        if (entry->target == target)
        {
            if (entry->channel != 0 && entry->target != 0)
            {
                if (!(entry->flags & LIB_ANIMATION_ENTRY_RESTART_ONLY) || !object->started)
                {
                    status = func_004B4840(object, entry, frame, mode, status);
                }
            }

            if (mode != 0 && status != 0)
            {
                break;
            }
        }
    }

    if (!(frame < 0.0f))
    {
        object->started = 1;
    }

    return status;
}

// TODO: These two are the out-of-line copies of FieldVec4B's and LibMatrix44Value's copy constructors that the
// inline assignment operators call here for their returned copies; the copies are plain functions in
// text_004BD360.cpp, so the calls are written out with a by-value return to get the same temporaries.
extern "C" FieldVec4B func_004BD4C0(const FieldVec4B* value);

extern "C" LibMatrix44Value func_004BD3F0(const LibMatrix44Value* source);

/**
 * @brief Assign a vector the way the inlined FieldVec4B operator= does here, with its returned copy.
 * @param value Vector to set.
 * @param other Value to copy.
 * @return The returned copy.
 */
static inline FieldVec4B lib_assign_vector(FieldVec4B* value, const FieldVec4A& other)
{
    value->set(other);
    return func_004BD4C0(value);
}

/**
 * @brief Assign a matrix the way the inlined LibMatrix44Value operator= does here, with its returned copy.
 * @param matrix Matrix to set.
 * @param source Matrix to copy.
 * @return The returned copy.
 */
static inline LibMatrix44Value lib_assign_matrix(LibMatrix44Value* matrix, const LibMatrix44Value* source)
{
    reinterpret_cast<unsigned __int128*>(matrix)[0] = reinterpret_cast<const unsigned __int128*>(source)[0];
    reinterpret_cast<unsigned __int128*>(matrix)[1] = reinterpret_cast<const unsigned __int128*>(source)[1];
    reinterpret_cast<unsigned __int128*>(matrix)[2] = reinterpret_cast<const unsigned __int128*>(source)[2];
    reinterpret_cast<unsigned __int128*>(matrix)[3] = reinterpret_cast<const unsigned __int128*>(source)[3];
    return func_004BD3F0(matrix);
}

/**
 * @brief Copy a rotation into a transform.
 * @param transform Transform.
 * @param value Rotation quaternion.
 */
static inline void lib_copy_orientation(LibOrientedTransform* transform, const FieldVec4A& value)
{
    transform->copy_orientation(reinterpret_cast<const LibVector4*>(&value));
}

/**
 * @brief Set three consecutive floats.
 * @param output First float.
 * @param x First value.
 * @param y Second value.
 * @param z Third value.
 */
static inline void lib_set_float3(float* output, float x, float y, float z)
{
    output[0] = x;
    output[1] = y;
    output[2] = z;
}

/**
 * @brief Change the y of the vector an object keeps at 0x10, through its out-of-line getter and setter.
 * @param object Object holding the vector.
 * @param y New y.
 */
static inline void lib_set_entry_y(void* object, float y)
{
    LibClass173490Entry vector;
    func_00479090(&vector, func_004BD370(object));
    vector.y = y;
    func_004BD360(object, reinterpret_cast<const unsigned __int128*>(&vector));
}

/**
 * @brief Set one channel of a light list's ambient colour, clamping a negative value to zero.
 * @param lights Light list.
 * @param channel Channel, 0 to 2.
 * @param value New value.
 */
static inline void lib_light_list_set_ambient_channel(LibLightList* lights, s32 channel, float value)
{
    if (value < 0.0f)
    {
        value = 0.0f;
    }

    func_004BD3C0(&lights->unk310.x, channel, value);
}

/**
 * @brief Set a camera's fog colour from three channels, each limited to 0 through 1.
 * @param camera Camera.
 * @param red Red.
 * @param green Green.
 * @param blue Blue.
 */
static inline void lib_camera_set_fog_color(LibCamera* camera, float red, float green, float blue)
{
    if (red < 0.0f)
    {
        red = 0.0f;
    }

    if (green < 0.0f)
    {
        green = 0.0f;
    }

    if (blue < 0.0f)
    {
        blue = 0.0f;
    }

    if (!(red <= 1.0f))
    {
        red = 1.0f;
    }

    if (!(green <= 1.0f))
    {
        green = 1.0f;
    }

    if (!(blue <= 1.0f))
    {
        blue = 1.0f;
    }

    red *= 255.0f;
    green *= 255.0f;
    blue *= 255.0f;
    camera->fog_color = (s32)red | ((s32)green << 8) | ((s32)blue << 16);
}

/**
 * @brief Apply one animation entry at a frame: sample its channel and write the value to the entry's target (or
 *        sub-target) the way the entry type says, keeping the channel with the most cycles as the longest.
 * @param object Animation object.
 * @param entry Entry to apply.
 * @param frame Frame.
 * @param mode Nonzero to stop once a channel has more cycles than the status so far; 2 skips the cycle check.
 * @param status Status so far (the most cycles seen).
 * @return The new status.
 */
extern "C" s32 func_004B4840(LibAnimation* object, LibAnimationEntry14* entry, float frame, s32 mode, s32 status)
{
    void* target = entry->target;

    switch (entry->type)
    {
    case 0:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        value.w = 1.0f;
        static_cast<LibOrientedTransform*>(target)->set_translation_vector(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 1:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = 1.0f;
        static_cast<LibOrientedTransform*>(target)->set_translation_vector(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 2:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = 1.0f;
        static_cast<LibOrientedTransform*>(target)->set_translation_vector(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 7:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        value.w = 1.0f;
        static_cast<LibOrientedTransform*>(target)->set_scale_vector(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 8:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = 1.0f;
        static_cast<LibOrientedTransform*>(target)->set_scale_vector(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 9:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = 1.0f;
        static_cast<LibOrientedTransform*>(target)->set_scale_vector(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 3:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        lib_copy_orientation(static_cast<LibOrientedTransform*>(target), track->sample(frame));
        break;
    }
    case 4:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4B value;
        lib_assign_vector(&value, track->sample(frame));
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        static_cast<LibOrientedTransform*>(target)->set_orientation(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 5:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        static_cast<LibOrientedTransform*>(target)->set_orientation(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 6:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        static_cast<LibOrientedTransform*>(target)->set_orientation(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 10:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        FieldVec4A vector = *static_cast<const FieldVec4A*>(func_004BD4B0(target));
        (&vector.x)[entry->flags & 0xF] = value;
        static_cast<LibOrientedTransform*>(target)->set_translation_vector(reinterpret_cast<const LibVector4*>(&vector));
        break;
    }
    case 11:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        FieldVec4A vector = *static_cast<const FieldVec4A*>(func_004BD4B0(target));
        (&vector.x)[entry->flags & 0xF] = value;
        static_cast<LibOrientedTransform*>(target)->set_translation_vector(reinterpret_cast<const LibVector4*>(&vector));
        break;
    }
    case 12:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        object->unk20[entry->flags & 0xF] = value;

        if ((entry->flags & 0xF) == 2)
        {
            LibVector4 orientation;
            func_004CE040(&orientation, reinterpret_cast<const LibVector4*>(object->unk20));
            static_cast<LibOrientedTransform*>(target)->set_orientation(&orientation);
        }

        break;
    }
    case 13:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        object->unk20[entry->flags & 0xF] = value;

        if ((entry->flags & 0xF) == 2)
        {
            LibVector4 orientation;
            func_004CE040(&orientation, reinterpret_cast<const LibVector4*>(object->unk20));
            static_cast<LibOrientedTransform*>(target)->set_orientation(&orientation);
        }

        break;
    }
    case 14:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        FieldVec4A vector = *static_cast<const FieldVec4A*>(func_004BD4A0(target));
        (&vector.x)[entry->flags & 0xF] = value;
        static_cast<LibOrientedTransform*>(target)->set_scale_vector(reinterpret_cast<const LibVector4*>(&vector));
        break;
    }
    case 15:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        FieldVec4A vector = *static_cast<const FieldVec4A*>(func_004BD4A0(target));
        (&vector.x)[entry->flags & 0xF] = value;
        static_cast<LibOrientedTransform*>(target)->set_scale_vector(reinterpret_cast<const LibVector4*>(&vector));
        break;
    }
    case 16:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        bound->unk214 = value;
        break;
    }
    case 17:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 18:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 19:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        object->unk4c = value;
        break;
    }
    case 20:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        object->unk4c = value;
        break;
    }
    case 21:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        object->unk4c = value;
        break;
    }
    case 22:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        func_004DA050(static_cast<LibTransform*>(target), value);
        break;
    }
    case 23:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_004DA050(static_cast<LibTransform*>(target), value);
        break;
    }
    case 24:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_004DA050(static_cast<LibTransform*>(target), value);
        break;
    }
    case 25:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibWordTrackBase* track = static_cast<LibWordTrackBase*>(entry->channel);
        u32 value = track->sample(frame);

        if (value)
        {
            bound->unk208 = value;
        }

        break;
    }
    case 26:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibWordTrackBase* track = static_cast<LibWordTrackBase*>(entry->channel);
        u32 value = track->sample(frame);
        u32 next = track->sample(1.0f + frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (bound->unk208 != next)
        {
            object->unk60 = target;
        }

        if (value)
        {
            bound->unk208 = value;
        }

        break;
    }
    case 27:
    {
        LibClass173180* channel = entry->channel;
        LibAimRecord* record = reinterpret_cast<LibAimRecord*>(channel);

        if (!record->target)
        {
            break;
        }

        LibMatrix44Value matrix;

        if (static_cast<LibTransform*>(target)->parent_transform)
        {
            lib_assign_matrix(&matrix, func_004BD420(static_cast<LibTransform*>(target)));
        }
        else
        {
            matrix.set_identity();
        }

        const FieldVec4B* origin = reinterpret_cast<const FieldVec4B*>(&static_cast<LibTransform*>(target)->translation);
        record->roll = object->unk4c;
        FieldVec4B orientation = func_004C3590(record, frame, &matrix, origin);
        s32 cycles = channel->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            status = cycles;
            object->longest_channel = channel;

            if (mode == 1)
            {
                break;
            }
        }

        static_cast<LibOrientedTransform*>(target)->set_orientation(reinterpret_cast<const LibVector4*>(&orientation));
        break;
    }
    case 30:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 rounded = value >= 0.0f ? (s32)(0.5f + value) : (s32)(value - 0.5f);
        LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

        if (!sub)
        {
            break;
        }

        if ((entry->flags & 0xF) == 0)
        {
            sub->unk2f0 = rounded;
            break;
        }

        sub->unk2f4 = rounded;
        break;
    }
    case 31:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 rounded = value >= 0.0f ? (s32)(0.5f + value) : (s32)(value - 0.5f);

        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

        if (!sub)
        {
            break;
        }

        if ((entry->flags & 0xF) == 0)
        {
            sub->unk2f0 = rounded;
            break;
        }

        sub->unk2f4 = rounded;
        break;
    }
    case 32:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 rounded = value >= 0.0f ? (s32)(0.5f + value) : (s32)(value - 0.5f);

        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

        if (!sub)
        {
            break;
        }

        if ((entry->flags & 0xF) == 0)
        {
            sub->unk2f0 = rounded;
            break;
        }

        sub->unk2f4 = rounded;
        break;
    }
    case 33:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 rounded = value >= 0.0f ? (s32)(0.5f + value) : (s32)(value - 0.5f);
        LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

        if (sub)
        {
            sub->unk48 = rounded;
        }

        break;
    }
    case 34:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 rounded = value >= 0.0f ? (s32)(0.5f + value) : (s32)(value - 0.5f);

        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

        if (sub)
        {
            sub->unk48 = rounded;
        }

        break;
    }
    case 35:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 rounded = value >= 0.0f ? (s32)(0.5f + value) : (s32)(value - 0.5f);

        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

        if (sub)
        {
            sub->unk48 = rounded;
        }

        break;
    }
    case 36:
    {
        LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

        if (sub)
        {
            sub->unk48 = (s32)frame;
        }

        break;
    }
    case 37:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);

        if (static_cast<LibTransform*>(target)->type_id == 0x500)
        {
            LibColorModel* model = static_cast<LibClass173990*>(target)->source;
            value.w = model->color_modulation.w;
            func_00479090(&model->color_modulation, &value);
            model->update_combined_color_factor();
            break;
        }

        {
            LibColorModel* model = static_cast<LibColorModel*>(target);
            value.w = model->color_modulation.w;
            func_00479090(&model->color_modulation, &value);
            model->update_combined_color_factor();
        }

        break;
    }
    case 38:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (static_cast<LibTransform*>(target)->type_id == 0x500)
        {
            LibColorModel* model = static_cast<LibClass173990*>(target)->source;
            value.w = model->color_modulation.w;
            func_00479090(&model->color_modulation, &value);
            model->update_combined_color_factor();
            break;
        }

        {
            LibColorModel* model = static_cast<LibColorModel*>(target);
            value.w = model->color_modulation.w;
            func_00479090(&model->color_modulation, &value);
            model->update_combined_color_factor();
        }

        break;
    }
    case 39:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (static_cast<LibTransform*>(target)->type_id == 0x500)
        {
            LibColorModel* model = static_cast<LibClass173990*>(target)->source;
            value.w = model->color_modulation.w;
            func_00479090(&model->color_modulation, &value);
            model->update_combined_color_factor();
            break;
        }

        {
            LibColorModel* model = static_cast<LibColorModel*>(target);
            value.w = model->color_modulation.w;
            func_00479090(&model->color_modulation, &value);
            model->update_combined_color_factor();
        }

        break;
    }
    case 40:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        FieldVec4A color;

        if (static_cast<LibTransform*>(target)->type_id == 0x500)
        {
            LibColorModel* model = static_cast<LibClass173990*>(target)->source;
            color = *static_cast<const FieldVec4A*>(func_004BD3D0(model));
            (&color.x)[entry->flags & 0xF] = value;
            func_00479090(&model->color_modulation, &color);
            model->update_combined_color_factor();
            break;
        }

        {
            LibColorModel* model = static_cast<LibColorModel*>(target);
            color = *static_cast<const FieldVec4A*>(func_004BD3D0(model));
            (&color.x)[entry->flags & 0xF] = value;
            func_00479090(&model->color_modulation, &color);
            model->update_combined_color_factor();
        }

        break;
    }
    case 41:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        FieldVec4A color;

        if (static_cast<LibTransform*>(target)->type_id == 0x500)
        {
            LibColorModel* model = static_cast<LibClass173990*>(target)->source;
            color = *static_cast<const FieldVec4A*>(func_004BD3D0(model));
            (&color.x)[entry->flags & 0xF] = value;
            func_00479090(&model->color_modulation, &color);
            model->update_combined_color_factor();
            break;
        }

        {
            LibColorModel* model = static_cast<LibColorModel*>(target);
            color = *static_cast<const FieldVec4A*>(func_004BD3D0(model));
            (&color.x)[entry->flags & 0xF] = value;
            func_00479090(&model->color_modulation, &color);
            model->update_combined_color_factor();
        }

        break;
    }
    case 42:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        FieldVec4A color;

        if (static_cast<LibTransform*>(target)->type_id == 0x500)
        {
            LibColorModel* model = static_cast<LibClass173990*>(target)->source;
            color = *static_cast<const FieldVec4A*>(func_004BD3D0(model));
            color.w = value;
            func_00479090(&model->color_modulation, &color);
            model->update_combined_color_factor();
            break;
        }

        {
            LibColorModel* model = static_cast<LibColorModel*>(target);
            color = *static_cast<const FieldVec4A*>(func_004BD3D0(model));
            color.w = value;
            func_00479090(&model->color_modulation, &color);
            model->update_combined_color_factor();
        }

        break;
    }
    case 43:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        FieldVec4A color;

        if (static_cast<LibTransform*>(target)->type_id == 0x500)
        {
            LibColorModel* model = static_cast<LibClass173990*>(target)->source;
            color = *static_cast<const FieldVec4A*>(func_004BD3D0(model));
            color.w = value;
            func_00479090(&model->color_modulation, &color);
            model->update_combined_color_factor();
            break;
        }

        {
            LibColorModel* model = static_cast<LibColorModel*>(target);
            color = *static_cast<const FieldVec4A*>(func_004BD3D0(model));
            color.w = value;
            func_00479090(&model->color_modulation, &color);
            model->update_combined_color_factor();
        }

        break;
    }
    case 44:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        FieldVec4A color;

        if (static_cast<LibTransform*>(target)->type_id == 0x500)
        {
            LibColorModel* model = static_cast<LibClass173990*>(target)->source;
            color = *static_cast<const FieldVec4A*>(func_004BD3D0(model));
            color.w = value;
            func_00479090(&model->color_modulation, &color);
            model->update_combined_color_factor();
            break;
        }

        {
            LibColorModel* model = static_cast<LibColorModel*>(target);
            color = *static_cast<const FieldVec4A*>(func_004BD3D0(model));
            color.w = value;
            func_00479090(&model->color_modulation, &color);
            model->update_combined_color_factor();
        }

        break;
    }
    case 79:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        lib_light_list_set_ambient(g_light_list, value.x, value.y, value.z);
        break;
    }
    case 80:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        lib_light_list_set_ambient_channel(g_light_list, entry->flags & 0xF, value);
        break;
    }
    case 81:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        lib_light_list_set_ambient_channel(g_light_list, entry->flags & 0xF, value);
        break;
    }
    case 82:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibCamera* camera = static_cast<LibCamera*>(g_display_manager->current_display);

        if (camera)
        {
            lib_camera_set_fog_color(camera, value.x, value.y, value.z);
        }

        break;
    }
    case 83:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibCamera* camera = static_cast<LibCamera*>(g_display_manager->current_display);

        if (!camera)
        {
            break;
        }

        u32 axis = entry->flags & 0xF;

        if (value < 0.0f)
        {
            value = 0.0f;
        }

        if (!(value <= 1.0f))
        {
            value = 1.0f;
        }

        value *= 255.0f;

        switch (axis)
        {
        case 0:
            camera->fog_color = (camera->fog_color & 0xFFFF00) | (s32)value;
            break;
        case 1:
            camera->fog_color = (camera->fog_color & 0xFF00FF) | ((s32)value << 8);
            break;
        case 2:
            camera->fog_color = (camera->fog_color & 0xFFFF) | ((s32)value << 16);
            break;
        }

        break;
    }
    case 84:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibCamera* camera = static_cast<LibCamera*>(g_display_manager->current_display);

        if (!camera)
        {
            break;
        }

        u32 axis = entry->flags & 0xF;

        if (value < 0.0f)
        {
            value = 0.0f;
        }

        if (!(value <= 1.0f))
        {
            value = 1.0f;
        }

        value *= 255.0f;

        switch (axis)
        {
        case 0:
            camera->fog_color = (camera->fog_color & 0xFFFF00) | (s32)value;
            break;
        case 1:
            camera->fog_color = (camera->fog_color & 0xFF00FF) | ((s32)value << 8);
            break;
        case 2:
            camera->fog_color = (camera->fog_color & 0xFFFF) | ((s32)value << 16);
            break;
        }

        break;
    }
    case 85:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibCamera* camera = static_cast<LibCamera*>(g_display_manager->current_display);

        if (camera)
        {
            camera->set_far_fog_fraction(value);
        }

        break;
    }
    case 86:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibCamera* camera = static_cast<LibCamera*>(g_display_manager->current_display);

        if (camera)
        {
            camera->set_far_fog_fraction(value);
        }

        break;
    }
    case 87:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibCamera* camera = static_cast<LibCamera*>(g_display_manager->current_display);

        if (camera)
        {
            camera->set_near_fog_fraction(value);
        }

        break;
    }
    case 88:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibCamera* camera = static_cast<LibCamera*>(g_display_manager->current_display);

        if (camera)
        {
            camera->set_near_fog_fraction(value);
        }

        break;
    }
    case 45:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        light->direction.w = value;
        break;
    }
    case 46:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        light->direction.w = value;
        break;
    }
    case 47:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        light->direction.w = value;
        break;
    }
    case 48:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        light->color.w = value;
        break;
    }
    case 49:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        light->color.w = value;
        break;
    }
    case 50:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        light->color.w = value;
        break;
    }
    case 51:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        lib_set_float3(&light->color.x, value.x, value.y, value.z);
        break;
    }
    case 52:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        lib_set_float3(&light->color.x, value.x, value.y, value.z);
        break;
    }
    case 53:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        lib_set_float3(&light->color.x, value.x, value.y, value.z);
        break;
    }
    case 54:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_004BD3C0(&light->color.x, entry->flags & 0xF, value);
        break;
    }
    case 55:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_004BD3C0(&light->color.x, entry->flags & 0xF, value);
        break;
    }
    case 56:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        light->cone_angle = value;
        func_004C9BA0(light);
        break;
    }
    case 57:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        light->cone_angle = value;
        func_004C9BA0(light);
        break;
    }
    case 58:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        light->cone_angle = value;
        func_004C9BA0(light);
        break;
    }
    case 59:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        light->unk278 = value;
        func_004C9BA0(light);
        break;
    }
    case 60:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        light->unk278 = value;
        func_004C9BA0(light);
        break;
    }
    case 61:
    {
        LibLight* light = static_cast<LibLight*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        light->unk278 = value;
        func_004C9BA0(light);
        break;
    }
    case 62:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        LibMorphTarget* morph = static_cast<LibMorphTarget*>(entry->sub_target);

        if (morph)
        {
            lib_morph_target_set_weight(morph, value);
        }

        break;
    }
    case 63:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibMorphTarget* morph = static_cast<LibMorphTarget*>(entry->sub_target);

        if (morph)
        {
            lib_morph_target_set_weight(morph, value);
        }

        break;
    }
    case 64:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibMorphTarget* morph = static_cast<LibMorphTarget*>(entry->sub_target);

        if (morph)
        {
            lib_morph_target_set_weight(morph, value);
        }

        break;
    }
    case 65:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        LibBlendChannelWeights* sub = static_cast<LibBlendChannelWeights*>(entry->sub_target);

        if (!sub)
        {
            break;
        }

        func_004BD3C0(&sub->weights.x, entry->flags & 0xF, value);

        if (sub->weights.x != 0.0f || sub->weights.y != 0.0f)
        {
            if (!sub->state)
            {
                func_004BD380(reinterpret_cast<LibClass1779F0*>(sub), 1);
                sub->state = 0;
            }
        }
        else if (sub->unk18)
        {
            sub->state = 2;
        }

        break;
    }
    case 66:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibBlendChannelWeights* sub = static_cast<LibBlendChannelWeights*>(entry->sub_target);

        if (!sub)
        {
            break;
        }

        func_004BD3C0(&sub->weights.x, entry->flags & 0xF, value);

        if (sub->weights.x != 0.0f || sub->weights.y != 0.0f)
        {
            if (!sub->state)
            {
                func_004BD380(reinterpret_cast<LibClass1779F0*>(sub), 1);
                sub->state = 0;
            }
        }
        else if (sub->unk18)
        {
            sub->state = 2;
        }

        break;
    }
    case 67:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibBlendChannelWeights* sub = static_cast<LibBlendChannelWeights*>(entry->sub_target);

        if (!sub)
        {
            break;
        }

        func_004BD3C0(&sub->weights.x, entry->flags & 0xF, value);

        if (sub->weights.x != 0.0f || sub->weights.y != 0.0f)
        {
            if (!sub->state)
            {
                func_004BD380(reinterpret_cast<LibClass1779F0*>(sub), 1);
                sub->state = 0;
            }
        }
        else if (sub->unk18)
        {
            sub->state = 2;
        }

        break;
    }
    case 68:
    {
        if (!entry->sub_target)
        {
            break;
        }

        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        value.w = static_cast<LibBlendChannelWeights*>(entry->sub_target)->weights.w;
        LibBlendChannelWeights* sub = static_cast<LibBlendChannelWeights*>(entry->sub_target);
        func_004790D0(reinterpret_cast<LibQuadword*>(&sub->weights), reinterpret_cast<const LibQuadword*>(&value));

        if (sub->weights.x != 1.0f || sub->weights.y != 1.0f || sub->weights.z != 1.0f ||
            sub->weights.w != 1.0f)
        {
            func_004BD380(reinterpret_cast<LibClass1779F0*>(sub), 1);
            sub->state = 0;
        }
        else
        {
            sub->state = 2;
        }

        break;
    }
    case 69:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (!entry->sub_target)
        {
            break;
        }

        value.w = static_cast<LibBlendChannelWeights*>(entry->sub_target)->weights.w;
        LibBlendChannelWeights* sub = static_cast<LibBlendChannelWeights*>(entry->sub_target);
        func_004790D0(reinterpret_cast<LibQuadword*>(&sub->weights), reinterpret_cast<const LibQuadword*>(&value));

        if (sub->weights.x != 1.0f || sub->weights.y != 1.0f || sub->weights.z != 1.0f ||
            sub->weights.w != 1.0f)
        {
            func_004BD380(reinterpret_cast<LibClass1779F0*>(sub), 1);
            sub->state = 0;
        }
        else
        {
            sub->state = 2;
        }

        break;
    }
    case 70:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (!entry->sub_target)
        {
            break;
        }

        value.w = static_cast<LibBlendChannelWeights*>(entry->sub_target)->weights.w;
        LibBlendChannelWeights* sub = static_cast<LibBlendChannelWeights*>(entry->sub_target);
        func_004790D0(reinterpret_cast<LibQuadword*>(&sub->weights), reinterpret_cast<const LibQuadword*>(&value));

        if (sub->weights.x != 1.0f || sub->weights.y != 1.0f || sub->weights.z != 1.0f ||
            sub->weights.w != 1.0f)
        {
            func_004BD380(reinterpret_cast<LibClass1779F0*>(sub), 1);
            sub->state = 0;
        }
        else
        {
            sub->state = 2;
        }

        break;
    }
    case 71:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (!entry->sub_target)
        {
            break;
        }

        FieldVec4A weights = static_cast<LibBlendChannelWeights*>(entry->sub_target)->weights;
        (&weights.x)[entry->flags & 0xF] = value;
        LibBlendChannelWeights* sub = static_cast<LibBlendChannelWeights*>(entry->sub_target);
        func_004790D0(reinterpret_cast<LibQuadword*>(&sub->weights), reinterpret_cast<const LibQuadword*>(&weights));

        if (sub->weights.x != 1.0f || sub->weights.y != 1.0f || sub->weights.z != 1.0f ||
            sub->weights.w != 1.0f)
        {
            func_004BD380(reinterpret_cast<LibClass1779F0*>(sub), 1);
            sub->state = 0;
        }
        else
        {
            sub->state = 2;
        }

        break;
    }
    case 72:
    {
        if (!entry->sub_target)
        {
            break;
        }

        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        FieldVec4A weights = static_cast<LibBlendChannelWeights*>(entry->sub_target)->weights;
        (&weights.x)[entry->flags & 0xF] = value;
        LibBlendChannelWeights* sub = static_cast<LibBlendChannelWeights*>(entry->sub_target);
        func_004790D0(reinterpret_cast<LibQuadword*>(&sub->weights), reinterpret_cast<const LibQuadword*>(&weights));

        if (sub->weights.x != 1.0f || sub->weights.y != 1.0f || sub->weights.z != 1.0f ||
            sub->weights.w != 1.0f)
        {
            func_004BD380(reinterpret_cast<LibClass1779F0*>(sub), 1);
            sub->state = 0;
        }
        else
        {
            sub->state = 2;
        }

        break;
    }
    case 73:
    {
        if (!entry->sub_target)
        {
            break;
        }

        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        FieldVec4A weights = static_cast<LibBlendChannelWeights*>(entry->sub_target)->weights;
        weights.w = value;
        LibBlendChannelWeights* sub = static_cast<LibBlendChannelWeights*>(entry->sub_target);
        func_004790D0(reinterpret_cast<LibQuadword*>(&sub->weights), reinterpret_cast<const LibQuadword*>(&weights));

        if (sub->weights.x != 1.0f || sub->weights.y != 1.0f || sub->weights.z != 1.0f ||
            sub->weights.w != 1.0f)
        {
            func_004BD380(reinterpret_cast<LibClass1779F0*>(sub), 1);
            sub->state = 0;
        }
        else
        {
            sub->state = 2;
        }

        break;
    }
    case 74:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (!entry->sub_target)
        {
            break;
        }

        FieldVec4A weights = static_cast<LibBlendChannelWeights*>(entry->sub_target)->weights;
        weights.w = value;
        LibBlendChannelWeights* sub = static_cast<LibBlendChannelWeights*>(entry->sub_target);
        func_004790D0(reinterpret_cast<LibQuadword*>(&sub->weights), reinterpret_cast<const LibQuadword*>(&weights));

        if (sub->weights.x != 1.0f || sub->weights.y != 1.0f || sub->weights.z != 1.0f ||
            sub->weights.w != 1.0f)
        {
            func_004BD380(reinterpret_cast<LibClass1779F0*>(sub), 1);
            sub->state = 0;
        }
        else
        {
            sub->state = 2;
        }

        break;
    }
    case 75:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (!entry->sub_target)
        {
            break;
        }

        FieldVec4A weights = static_cast<LibBlendChannelWeights*>(entry->sub_target)->weights;
        weights.w = value;
        LibBlendChannelWeights* sub = static_cast<LibBlendChannelWeights*>(entry->sub_target);
        func_004790D0(reinterpret_cast<LibQuadword*>(&sub->weights), reinterpret_cast<const LibQuadword*>(&weights));

        if (sub->weights.x != 1.0f || sub->weights.y != 1.0f || sub->weights.z != 1.0f ||
            sub->weights.w != 1.0f)
        {
            func_004BD380(reinterpret_cast<LibClass1779F0*>(sub), 1);
            sub->state = 0;
        }
        else
        {
            sub->state = 2;
        }

        break;
    }
    case 76:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

        if (sub)
        {
            sub->unk5c = 0.01f * value;
        }

        break;
    }
    case 77:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

        if (sub)
        {
            sub->unk5c = 0.01f * value;
        }

        break;
    }
    case 78:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

        if (sub)
        {
            sub->unk5c = 0.01f * value;
        }

        break;
    }
    case 89:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibGridBase* reference = static_cast<LibClass173990*>(target)->source->reference;

        if (reference)
        {
            reference->func_slotb8(value);
        }

        break;
    }
    case 90:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        LibGridBase* reference = static_cast<LibClass173990*>(target)->source->reference;

        if (reference)
        {
            reference->func_slotb8(value);
        }

        break;
    }
    case 91:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3e0.w = value;
        break;
    }
    case 92:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3e0.w = value;
        break;
    }
    case 93:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3f0.x = value;
        break;
    }
    case 94:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3f0.x = value;
        break;
    }
    case 95:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk220, &value);
        break;
    }
    case 96:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk220, &value);
        break;
    }
    case 97:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3f0.z = value;
        break;
    }
    case 98:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3f0.z = value;
        break;
    }
    case 99:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2c0.x = value;
        break;
    }
    case 100:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2c0.x = value;
        break;
    }
    case 101:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2c0.y = value;
        break;
    }
    case 102:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2c0.y = value;
        break;
    }
    case 103:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2d0.x = value;
        break;
    }
    case 104:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2d0.x = value;
        break;
    }
    case 105:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2d0.y = value;
        break;
    }
    case 106:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2d0.y = value;
        break;
    }
    case 107:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk2e0, &value);
        break;
    }
    case 108:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk2e0, &value);
        break;
    }
    case 109:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk2f0, &value);
        break;
    }
    case 110:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk2f0, &value);
        break;
    }
    case 111:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (bound->unk481 == 7)
        {
            bound->unk230.y = value.y;
            break;
        }

        func_00479090(&bound->unk230, &value);
        break;
    }
    case 112:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (bound->unk481 == 7)
        {
            bound->unk230.y = value.y;
            break;
        }

        func_00479090(&bound->unk230, &value);
        break;
    }
    case 113:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (bound->unk481 == 7)
        {
            bound->unk240.y = value.y;
            break;
        }

        func_00479090(&bound->unk240, &value);
        break;
    }
    case 114:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        if (bound->unk481 == 7)
        {
            bound->unk240.y = value.y;
            break;
        }

        func_00479090(&bound->unk240, &value);
        break;
    }
    case 115:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk230.x = value;
        break;
    }
    case 116:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk230.x = value;
        break;
    }
    case 117:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk240.x = value;
        break;
    }
    case 118:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk240.x = value;
        break;
    }
    case 119:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk230.z = value;
        break;
    }
    case 120:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk230.z = value;
        break;
    }
    case 121:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk300.x = value;
        break;
    }
    case 122:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk300.x = value;
        break;
    }
    case 123:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk300.y = value;
        break;
    }
    case 124:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk300.y = value;
        break;
    }
    case 125:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk310.x = value;
        break;
    }
    case 126:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk310.x = value;
        break;
    }
    case 127:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk310.y = value;
        break;
    }
    case 128:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk310.y = value;
        break;
    }
    case 129:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk320, &value);
        break;
    }
    case 130:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk320, &value);
        break;
    }
    case 131:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk330, &value);
        break;
    }
    case 132:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk330, &value);
        break;
    }
    case 133:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3f0.w = value;
        break;
    }
    case 134:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3f0.w = value;
        break;
    }
    case 135:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk250, &value);
        break;
    }
    case 136:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk250, &value);
        break;
    }
    case 137:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk260, &value);
        break;
    }
    case 138:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk260, &value);
        break;
    }
    case 139:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk250.x = value;
        bound->unk250.y = value;
        bound->unk250.z = value;
        break;
    }
    case 140:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk250.x = value;
        bound->unk250.y = value;
        bound->unk250.z = value;
        break;
    }
    case 141:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk340.x = value;
        break;
    }
    case 142:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk340.x = value;
        break;
    }
    case 143:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk340.y = value;
        break;
    }
    case 144:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk340.y = value;
        break;
    }
    case 145:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk350.x = value;
        break;
    }
    case 146:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk350.x = value;
        break;
    }
    case 147:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk350.y = value;
        break;
    }
    case 148:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk350.y = value;
        break;
    }
    case 149:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk360, &value);
        break;
    }
    case 150:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk360, &value);
        break;
    }
    case 151:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk370, &value);
        break;
    }
    case 152:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk370, &value);
        break;
    }
    case 153:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = bound->unk270.w;
        func_00479090(&bound->unk270, &value);
        break;
    }
    case 154:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = bound->unk270.w;
        func_00479090(&bound->unk270, &value);
        break;
    }
    case 155:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk270.w = value;
        break;
    }
    case 156:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk270.w = value;
        break;
    }
    case 157:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = bound->unk270.w;
        func_00479090(&bound->unk280, &value);
        break;
    }
    case 158:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = bound->unk270.w;
        func_00479090(&bound->unk280, &value);
        break;
    }
    case 159:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk280.w = value;
        break;
    }
    case 160:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk280.w = value;
        break;
    }
    case 161:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3c0.x = value;
        break;
    }
    case 162:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3c0.x = value;
        break;
    }
    case 163:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3c0.y = value;
        break;
    }
    case 164:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3c0.y = value;
        break;
    }
    case 165:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3c0.z = value;
        break;
    }
    case 166:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3c0.z = value;
        break;
    }
    case 167:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3c0.w = value;
        break;
    }
    case 168:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3c0.w = value;
        break;
    }
    case 169:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk380.x = value;
        bound->unk380.y = value;
        break;
    }
    case 170:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk380.x = value;
        bound->unk380.y = value;
        break;
    }
    case 171:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk390.x = value;
        bound->unk390.y = value;
        break;
    }
    case 172:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk390.x = value;
        bound->unk390.y = value;
        break;
    }
    case 173:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3a0.x = value;
        bound->unk3a0.y = value;
        break;
    }
    case 174:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3a0.x = value;
        bound->unk3a0.y = value;
        break;
    }
    case 175:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3b0.x = value;
        bound->unk3b0.y = value;
        break;
    }
    case 176:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3b0.x = value;
        bound->unk3b0.y = value;
        break;
    }
    case 177:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = bound->unk290.w;
        func_00479090(&bound->unk290, &value);
        break;
    }
    case 178:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = bound->unk290.w;
        func_00479090(&bound->unk290, &value);
        break;
    }
    case 179:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk290.w = value;
        break;
    }
    case 180:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk290.w = value;
        break;
    }
    case 181:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = bound->unk2a0.w;
        func_00479090(&bound->unk2a0, &value);
        break;
    }
    case 182:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = bound->unk2a0.w;
        func_00479090(&bound->unk2a0, &value);
        break;
    }
    case 183:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2a0.w = value;
        break;
    }
    case 184:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2a0.w = value;
        break;
    }
    case 185:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = bound->unk2b0.w;
        func_00479090(&bound->unk2b0, &value);
        break;
    }
    case 186:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.w = bound->unk2b0.w;
        func_00479090(&bound->unk2b0, &value);
        break;
    }
    case 187:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2b0.w = value;
        break;
    }
    case 188:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2b0.w = value;
        break;
    }
    case 189:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        FieldVec4A value;
        value.x = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.z = bound->unk230.z;
        func_00479090(&bound->unk230, &value);
        break;
    }
    case 190:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        FieldVec4A value;
        value.x = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.z = bound->unk230.z;
        func_00479090(&bound->unk230, &value);
        break;
    }
    case 191:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        FieldVec4A value;
        value.z = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.x = bound->unk230.z;
        func_00479090(&bound->unk230, &value);
        break;
    }
    case 192:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        FieldVec4A value;
        value.z = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        value.x = bound->unk230.z;
        func_00479090(&bound->unk230, &value);
        break;
    }
    case 193:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 194:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 195:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk210 = value;
        break;
    }
    case 196:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk210 = value;
        break;
    }
    case 197:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.y = value;
        break;
    }
    case 198:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.y = value;
        break;
    }
    case 199:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk230.x = value;
        break;
    }
    case 200:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk230.x = value;
        break;
    }
    case 201:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk230.y = value;
        break;
    }
    case 202:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk230.y = value;
        break;
    }
    case 203:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk230.x = 6.6725903e-07f * value;
        break;
    }
    case 204:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk230.x = 6.6725903e-07f * value;
        break;
    }
    case 205:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk220, &value);
        break;
    }
    case 206:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk220, &value);
        break;
    }
    case 207:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk220, &value);
        break;
    }
    case 208:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk220, &value);
        break;
    }
    case 209:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk240, &value);
        break;
    }
    case 210:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk240, &value);
        break;
    }
    case 211:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk230, &value);
        break;
    }
    case 212:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk230, &value);
        break;
    }
    case 213:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk260, &value);
        break;
    }
    case 214:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk260, &value);
        break;
    }
    case 215:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2a0.x = value;
        break;
    }
    case 216:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk2a0.x = value;
        break;
    }
    case 217:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        static_cast<LibGridBase*>(target)->func_slota0(&value);
        break;
    }
    case 218:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        static_cast<LibGridBase*>(target)->func_slota0(&value);
        break;
    }
    case 219:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        static_cast<LibGridBase*>(target)->func_slota4(&value);
        break;
    }
    case 220:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        static_cast<LibGridBase*>(target)->func_slota4(&value);
        break;
    }
    case 221:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk280.y = value;
        break;
    }
    case 222:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk280.y = value;
        break;
    }
    case 223:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk280.z = value;
        bound->unk240.z = value;
        break;
    }
    case 224:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk280.z = value;
        bound->unk240.z = value;
        break;
    }
    case 225:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk28c = (bound->unk28c & 0xFF000000) |
            ((s32)(128.0f * value.x) | ((s32)(128.0f * value.y) << 8) | ((s32)(128.0f * value.z) << 16));
        break;
    }
    case 226:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk28c = (bound->unk28c & 0xFF000000) |
            ((s32)(128.0f * value.x) | ((s32)(128.0f * value.y) << 8) | ((s32)(128.0f * value.z) << 16));
        break;
    }
    case 227:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        s32 alpha = (s32)(128.0f * value) << 24;
        bound->unk28c = (bound->unk28c & 0xFFFFFF) | alpha;
        break;
    }
    case 228:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        s32 alpha = (s32)(128.0f * value) << 24;
        bound->unk28c = (bound->unk28c & 0xFFFFFF) | alpha;
        break;
    }
    case 229:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk290 = (bound->unk290 & 0xFF000000) |
            ((s32)(128.0f * value.x) | ((s32)(128.0f * value.y) << 8) | ((s32)(128.0f * value.z) << 16));
        break;
    }
    case 230:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk290 = (bound->unk290 & 0xFF000000) |
            ((s32)(128.0f * value.x) | ((s32)(128.0f * value.y) << 8) | ((s32)(128.0f * value.z) << 16));
        break;
    }
    case 231:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        s32 alpha = (s32)(128.0f * value) << 24;
        bound->unk290 = (bound->unk290 & 0xFFFFFF) | alpha;
        break;
    }
    case 232:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        s32 alpha = (s32)(128.0f * value) << 24;
        bound->unk290 = (bound->unk290 & 0xFFFFFF) | alpha;
        break;
    }
    case 233:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk260.x = value.x;
        bound->unk260.y = value.y;
        bound->unk260.z = 3.1415927f * (2.0f * value.z);
        break;
    }
    case 234:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk260.x = value.x;
        bound->unk260.y = value.y;
        bound->unk260.z = 3.1415927f * (2.0f * value.z);
        break;
    }
    case 235:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk270.x = value.x;
        bound->unk270.y = value.y;
        bound->unk270.z = 3.1415927f * (2.0f * value.z);
        break;
    }
    case 236:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk270.x = value.x;
        bound->unk270.y = value.y;
        bound->unk270.z = 3.1415927f * (2.0f * value.z);
        break;
    }
    case 237:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk280.z = -value;
        float width = 2.0f * value;
        bound->unk290.x = width;
        float height = bound->unk290.y;
        bound->unk240.z = 1.1f * ee_sqrt_in_place(width * width + height * height);
        break;
    }
    case 238:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk280.z = -value;
        bound->unk290.x = 2.0f * value;
        bound->unk240.z = 1.1f * ee_sqrt_in_place(bound->unk290.x * bound->unk290.x + bound->unk290.y * bound->unk290.y);
        break;
    }
    case 239:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk280.w = -value;
        bound->unk290.y = 2.0f * value;
        bound->unk240.z = 1.1f * ee_sqrt_in_place(bound->unk290.x * bound->unk290.x + bound->unk290.y * bound->unk290.y);
        break;
    }
    case 240:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk280.w = -value;
        bound->unk290.y = 2.0f * value;
        bound->unk240.z = 1.1f * ee_sqrt_in_place(bound->unk290.x * bound->unk290.x + bound->unk290.y * bound->unk290.y);
        break;
    }
    case 241:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk298 = (bound->unk298 & 0xFF000000) |
            ((s32)(128.0f * value.x) | ((s32)(128.0f * value.y) << 8) | ((s32)(128.0f * value.z) << 16));
        break;
    }
    case 242:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk298 = (bound->unk298 & 0xFF000000) |
            ((s32)(128.0f * value.x) | ((s32)(128.0f * value.y) << 8) | ((s32)(128.0f * value.z) << 16));
        break;
    }
    case 243:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        s32 alpha = (s32)(128.0f * value) << 24;
        bound->unk298 = (bound->unk298 & 0xFFFFFF) | alpha;
        break;
    }
    case 244:
    {
        LibBlendColorTarget* bound = static_cast<LibBlendColorTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        s32 alpha = (s32)(128.0f * value) << 24;
        bound->unk298 = (bound->unk298 & 0xFFFFFF) | alpha;
        break;
    }
    case 245:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.x = 0.5f + value;
        lib_transform_set_dirty(target, 1);
        break;
    }
    case 246:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.x = 0.5f + value;
        lib_transform_set_dirty(target, 1);
        break;
    }
    case 247:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.y = 0.5f + value;
        lib_transform_set_dirty(target, 1);
        break;
    }
    case 248:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.y = 0.5f + value;
        lib_transform_set_dirty(target, 1);
        break;
    }
    case 249:
    case 250:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk7d0.x = value;
        break;
    }
    case 251:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk7d0.x = value;
        break;
    }
    case 252:
    case 253:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk7d0.y = value;
        break;
    }
    case 254:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk7d0.y = value;
        break;
    }
    case 255:
    case 256:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk7d0.z = value;
        break;
    }
    case 257:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk7d0.z = value;
        break;
    }
    case 258:
    case 259:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk7d0.w = value;
        break;
    }
    case 260:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk7d0.w = value;
        break;
    }
    case 261:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk430.w = value;
        break;
    }
    case 262:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk430.w = value;
        break;
    }
    case 263:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk440.x = value;
        break;
    }
    case 264:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk440.x = value;
    }
    case 265:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk494 = (s32)(0.5f + value);
        break;
    }
    case 266:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk494 = (s32)(0.5f + value);
        break;
    }
    case 267:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk495 = (s32)(0.5f + value);
        break;
    }
    case 268:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk495 = (s32)(0.5f + value);
        break;
    }
    case 269:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk496 = (s32)(0.5f + value);
        break;
    }
    case 270:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk496 = (s32)(0.5f + value);
        break;
    }
    case 271:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3d0.x = value;
        break;
    }
    case 272:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3d0.x = value;
        break;
    }
    case 273:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3d0.y = value;
        break;
    }
    case 274:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3d0.y = value;
        break;
    }
    case 275:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3d0.z = value;
        break;
    }
    case 276:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3d0.z = value;
        break;
    }
    case 277:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3d0.w = value;
        break;
    }
    case 278:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk3d0.w = value;
        break;
    }
    case 279:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->translation.x = value;
        break;
    }
    case 280:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->translation.x = value;
        break;
    }
    case 281:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.x = value;
        break;
    }
    case 282:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.x = value;
        break;
    }
    case 283:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        lib_set_entry_y(&bound->unk230, value);
        lib_transform_set_dirty(target, 1);
        break;
    }
    case 284:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        lib_set_entry_y(&bound->unk230, value);
        lib_transform_set_dirty(target, 1);
        break;
    }
    case 285:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 286:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 287:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.x = value;
        break;
    }
    case 288:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.x = value;
        break;
    }
    case 289:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 290:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 291:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk270.x = value;
        break;
    }
    case 292:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk270.x = value;
        break;
    }
    case 293:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk270.y = value;
        break;
    }
    case 294:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk270.y = value;
        break;
    }
    case 295:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk270.z = value;
        break;
    }
    case 296:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk270.z = value;
        break;
    }
    case 297:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.x = value;
        break;
    }
    case 298:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.x = value;
        break;
    }
    case 299:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.y = value;
        break;
    }
    case 300:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.y = value;
        break;
    }
    case 301:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.x = value;
        break;
    }
    case 302:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.x = value;
        break;
    }
    case 303:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.y = value;
        break;
    }
    case 304:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk220.y = value;
        break;
    }
    case 305:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        float y = value.y;
        value.x *= 0.5f;
        value.y = 0.5f * value.z;
        value.z = 0.5f * y;
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk220, &value);
        break;
    }
    case 306:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        float y = value.y;
        value.x *= 0.5f;
        value.y = 0.5f * value.z;
        value.z = 0.5f * y;
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->unk220, &value);
        break;
    }
    case 307:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->scale, &value);
        break;
    }
    case 308:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        func_00479090(&bound->scale, &value);
        break;
    }
    case 309:
    {
        LibVectorTrackBase* track = static_cast<LibVectorTrackBase*>(entry->channel);
        FieldVec4A value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        static_cast<LibOrientedTransform*>(target)->set_orientation(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 310:
    {
        LibClass1734D0* occluder = static_cast<LibClass1734D0*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        occluder->half_width = value;
        func_00431020(occluder);
        break;
    }
    case 311:
    {
        LibClass1734D0* occluder = static_cast<LibClass1734D0*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        occluder->half_width = value;
        func_00431020(occluder);
        break;
    }
    case 312:
    {
        LibClass1734D0* occluder = static_cast<LibClass1734D0*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        occluder->half_depth = value;
        func_00431020(occluder);
        break;
    }
    case 313:
    {
        LibClass1734D0* occluder = static_cast<LibClass1734D0*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        occluder->half_depth = value;
        func_00431020(occluder);
        break;
    }
    case 314:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 315:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 316:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 317:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 318:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk240.x = value;
        break;
    }
    case 319:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk240.x = value;
        break;
    }
    case 320:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk240.y = value;
        break;
    }
    case 321:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk240.y = value;
        break;
    }
    case 322:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 323:
    {
        LibBlendTarget* bound = static_cast<LibBlendTarget*>(target);
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        bound->unk214 = value;
        break;
    }
    case 324:
    case 326:
    case 328:
    case 330:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        *static_cast<float*>(target) = value;
        break;
    }
    case 325:
    case 327:
    case 329:
    case 331:
    {
        LibFloatTrackBase* track = static_cast<LibFloatTrackBase*>(entry->channel);
        float value = track->sample(frame);
        s32 cycles = track->get_cycle_count();

        if (mode != 2 && status < cycles)
        {
            object->longest_channel = track;
            status = cycles;

            if (mode)
            {
                break;
            }
        }

        *static_cast<float*>(target) = value;
        break;
    }
    }

    return status;
}
}
