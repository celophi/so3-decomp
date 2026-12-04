#include "angle.h"
#include "ee.h"
#include "gs.h"
#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/segment_vu0.h"
#include "overlays/lib/box_cull_vu0.h"
#include "overlays/lib/model_base.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/trig_vu0.h"
#include "overlays/lib/vector_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/scene.h"
#include "main/resident_data.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "clamp.h"
#include "overlays/lib/vector_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/counted_list_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/text_widget_inlines.h"
#include "overlays/lib/look_at_transform_inlines.h"

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B vector_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/**
 * @brief Add the first three components of two vectors.
 * @param left First vector.
 * @param right Vector to add.
 * @return left plus right, keeping left's fourth component.
 */
static inline FieldVec4B vector_sum(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x += right.x;
    value.y += right.y;
    value.z += right.z;
    return value;
}

/**
 * @brief Return a vector curve track's last keyframe.
 * @param track Track with at least one keyframe.
 * @return The last keyframe.
 */
static inline LibVectorCurveTrackKey& last_entry(LibVectorCurveTrackBase* track)
{
    return static_cast<LibVectorCurveTrackKey*>(track->key_array)[track->state.key_count - 1];
}

/**
 * @brief Return a keyframe's key.
 * @param entry Keyframe.
 * @return The key, stored in the value's fourth component.
 */
static inline float key_of(const LibVectorCurveTrackKey* entry)
{
    return entry->value.w;
}

/**
 * @brief Scale all four components of a vector.
 * @param scale Factor to multiply by.
 * @param vector Vector to scale.
 * @return The scaled vector.
 */
static inline FieldVec4B vector_scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

struct LibVectorField10View
{
    u8 pad00[0x10];
    LibVector4 value10;
};

extern "C" void func_004BD360(void* object, const unsigned __int128* value)
{
    LibVectorField10View* state = (LibVectorField10View*)object;
    copy_vector(&state->value10, (const LibVector4*)value);
}

const void* func_004BD370(const void* object)
{
    return (const u8*)object + 0x10;
}

/**
 * @brief Set an entry's unk18 byte; when it changes, flag the entry's list (unk8d_1).
 * @param entry List entry.
 * @param value New value.
 */
extern "C" void func_004BD380(LibClass1779F0* entry, u8 value)
{
    if (entry->unk18 != value && entry->list != 0)
    {
        entry->list->unk8d_1 = 1;
    }

    entry->unk18 = value;
}

/**
 * @brief Store a float in an indexed array slot.
 * @param values Float array.
 * @param index Slot index.
 * @param value Value to store.
 */
extern "C" void func_004BD3C0(float* values, s32 index, float value)
{
    values[index] = value;
}

const void* func_004BD3D0(const void* object)
{
    return (const u8*)object + 0x570;
}

/**
 * @brief Return how many key spans the last wrapped key was past the first key.
 * @return Signed cycle count.
 */
s32 LibClass1784E0::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Copy four quadwords.
 * @param destination Destination of the copy.
 * @param source Quadwords to copy.
 * @return The destination.
 */
extern "C" void* func_004BD3F0(void* destination, const void* source)
{
    unsigned __int128* destination_words = (unsigned __int128*)destination;
    const unsigned __int128* source_words = (const unsigned __int128*)source;
    destination_words[0] = source_words[0];
    destination_words[1] = source_words[1];
    destination_words[2] = source_words[2];
    destination_words[3] = source_words[3];
    return destination;
}

/**
 * @brief Return the parent transform's base matrix, updating it first if it isn't ready.
 *
 * When that update changed the parent, the transform is marked dirty too.
 * @param transform Transform whose parent to read.
 * @return The parent's base matrix, or null without a parent.
 */
extern "C" const LibMatrix44Value* func_004BD420(LibTransform* transform)
{
    if (transform->parent_transform == 0)
    {
        return 0;
    }

    if (!transform->parent_transform->matrix_ready)
    {
        transform->parent_transform->update_transform_matrix();

        if (transform->parent_transform->unk51)
        {
            transform->transform_dirty = 1;
        }
    }

    return &transform->parent_transform->base_transform;
}

/**
 * @brief Return how many key spans the last wrapped key was past the first key.
 * @return Signed cycle count.
 */
s32 LibWordTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

const void* func_004BD4A0(const void* object)
{
    return (const u8*)object + 0x40;
}

const void* func_004BD4B0(const void* object)
{
    return (const u8*)object + 0x20;
}

extern "C" void* func_004BD4C0(void* object, const unsigned __int128* value)
{
    LibVector4* vector = (LibVector4*)object;
    copy_vector(vector, (const LibVector4*)value);
    return object;
}

/**
 * @brief Return how many key spans the last wrapped key was past the first key.
 * @return Signed cycle count.
 */
s32 LibVectorCurveTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Return how many key spans the last wrapped key was past the first key.
 * @return Signed cycle count.
 */
s32 LibVectorTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Apply one transform entry at a frame: sample its channel and hand the value to the target's translation,
 *        orientation or scale. Other entry types go to func_004B4840.
 * @param object Animation object.
 * @param entry Entry to apply.
 * @param frame Frame.
 * @param mode Nonzero to return as soon as a channel runs longer than the status so far.
 * @param status Longest cycle count so far.
 * @return The longest cycle count, including this entry's.
 */
extern "C" s32 func_004BD4F0(LibAnimation* object, LibAnimationEntry14* entry, float frame, s32 mode, s32 status)
{
    LibAnimationTarget* target = static_cast<LibAnimationTarget*>(entry->target);

    switch (entry->type)
    {
    case 1:
    {
        LibPooledVectorTrack* track = static_cast<LibPooledVectorTrack*>(entry->channel);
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
        target->set_translation_vector(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 2:
    {
        LibPooledVectorCurveTrack* track = static_cast<LibPooledVectorCurveTrack*>(entry->channel);
        FieldVec4A value = track->sample_once(frame);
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
        target->set_translation_vector(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 4:
    {
        LibPooledSlerpQuaternionTrack* track = static_cast<LibPooledSlerpQuaternionTrack*>(entry->channel);
        FieldVec4B value;
        value = track->sample(frame);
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

        target->set_orientation(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 5:
    {
        LibPooledFloatQuaternionTrack* track = static_cast<LibPooledFloatQuaternionTrack*>(entry->channel);
        FieldVec4A value = track->sample_once(frame);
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

        target->set_orientation(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 8:
    {
        LibPooledVectorTrack* track = static_cast<LibPooledVectorTrack*>(entry->channel);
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
        target->set_scale_vector(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 9:
    {
        LibPooledVectorCurveTrack* track = static_cast<LibPooledVectorCurveTrack*>(entry->channel);
        FieldVec4A value = track->sample_once(frame);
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
        target->set_scale_vector(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    case 6:
    {
        LibPooledQuaternionCurveTrack* track = static_cast<LibPooledQuaternionCurveTrack*>(entry->channel);
        FieldVec4A value = track->sample_once(frame);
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

        target->set_orientation(reinterpret_cast<const LibVector4*>(&value));
        break;
    }
    default:
        if (entry->type == 0x135)
        {
            LibPooledQuaternionTrack* track = static_cast<LibPooledQuaternionTrack*>(entry->channel);
            FieldVec4A value = track->sample_once(frame);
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

            target->set_orientation(reinterpret_cast<const LibVector4*>(&value));
        }
        else
        {
            status = func_004B4840(object, entry, frame, mode, status);
        }

        break;
    }

    return status;
}

/** @brief Apply the frame the animation follows, once a frame has elapsed. */
void LibAnimation::update()
{
    if (g_frame_seconds != 0.0f && frame)
    {
        unk6c = lib_animation_apply_frame(this, *frame, 0) != 0;
    }
}

/**
 * @brief Mark or clear the skip flag of every populated entry bound to a target.
 * @param target Bound target to match.
 * @param skip Nonzero to skip the target's entries, zero to apply them again.
 */
void LibAnimation::set_target_skipped(const void* target, s32 skip)
{
    s32 count = entry_count;

    for (s32 i = 0; i < count; i++)
    {
        if (entries[i].channel && entries[i].target == target)
        {
            if (skip)
            {
                entries[i].flags |= LIB_ANIMATION_ENTRY_SKIP;
            }
            else
            {
                entries[i].flags &= ~LIB_ANIMATION_ENTRY_SKIP;
            }
        }
    }
}

/** @brief Stop following a frame and leave the update list. */
void LibAnimation::stop()
{
    playing = 0;
    frame = 0;
    lib_object_detach_owner(this);
}

/**
 * @brief Follow a frame and join an update list.
 * @param list Update list to join.
 * @param frame Frame to apply on each update.
 */
void LibAnimation::play(LibUpdateList* list, float* frame)
{
    playing = 1;
    this->frame = frame;
    list->append_node(this, LibUpdateList::DEFAULT_NODE_KIND);
}

/**
 * @brief Replace an animation entry's channel and descriptor when its index is below the entry count.
 * @param object Animation object.
 * @param index Entry index; only the upper bound is checked.
 * @param channel Replacement channel.
 * @param kind Entry kind.
 * @param type Entry type.
 * @param flags Entry flags.
 */
extern "C" void lib_animation_set_entry_channel(LibAnimation* object, s32 index, LibClass173180* channel, u8 kind, s16 type, u8 flags)
{
    if (index < object->entry_count)
    {
        object->entries[index].channel = channel;
        object->entries[index].kind = kind;
        object->entries[index].type = type;
        object->entries[index].flags = flags;
    }
}

/**
 * @brief Read and cache an indexed animation channel matching the entry's low flag nibble.
 * @param object Animation object.
 * @param index Entry index; the caller supplies a valid array index.
 * @param nibble Flag value to match against the entry's low nibble.
 * @return Matching channel, or null.
 */
extern "C" LibClass173180* lib_animation_channel_at(LibAnimation* object, s32 index, u8 nibble)
{
    if (!object->entries)
    {
        return 0;
    }

    if (object->entries[index].channel && nibble == (object->entries[index].flags & 0xF))
    {
        object->cached_entry = &object->entries[index];
        return object->cached_entry->channel;
    }

    object->cached_entry = 0;
    return 0;
}

/**
 * @brief Find the channel bound to a target with the requested kind and axis, and cache its entry.
 * @param object Animation object.
 * @param target Bound target to match.
 * @param kind Entry kind.
 * @param axis Axis to match against the entry flags' low nibble.
 * @return Matching channel, or null.
 */
extern "C" LibClass173180* lib_animation_find_channel(LibAnimation* object, const void* target, u8 kind, u8 axis)
{
    return lib_animation_find_channel_inline(object, target, kind, axis);
}

/**
 * @brief Bind populated animation entries whose state names match over up to sixteen characters.
 * @param object Animation object.
 * @param target Vector state to bind.
 * @param name State name to match.
 */
extern "C" void lib_animation_bind_state(LibAnimation* object, LibAnimationTarget* target, const char* name)
{
    s32 count = object->entry_count;

    for (s32 index = 0; index < count; index++)
    {
        LibAnimationEntry14* entry = &object->entries[index];

        if (entry->channel && lib_compare_bounded_strings(entry->state_name, name, 16) == 0)
        {
            object->entries[index].target = target;
        }
    }
}

/**
 * @brief Clear populated animation entries' targets and mark their bindings incomplete.
 * @param object Animation object.
 */
extern "C" void lib_animation_clear_targets(LibAnimation* object)
{
    s32 count = object->entry_count;

    for (s32 index = 0; index < count; index++)
    {
        if (object->entries[index].channel)
        {
            object->entries[index].target = 0;
        }
    }

    object->targets_bound = 0;
}

/**
 * @brief Clear targets for populated animation entries of the requested kind.
 * @param object Animation object.
 * @param kind Entry kind to clear.
 */
extern "C" void lib_animation_clear_targets_by_kind(LibAnimation* object, u8 kind)
{
    s32 count = object->entry_count;

    for (s32 index = 0; index < count; index++)
    {
        if (object->entries[index].channel && kind == object->entries[index].kind)
        {
            object->entries[index].target = 0;
        }
    }
}

/**
 * @brief Clear populated animation entries referencing a particular target.
 * @param object Animation object.
 * @param target Bound target to remove.
 */
extern "C" void lib_animation_clear_matching_target(LibAnimation* object, const void* target)
{
    s32 count = object->entry_count;

    for (s32 index = 0; index < count; index++)
    {
        if (object->entries[index].channel && object->entries[index].target == target)
        {
            object->entries[index].target = 0;
        }
    }
}

/**
 * @brief Delete populated channels and unregister their binding-owner links.
 * @param object Animation object.
 */
extern "C" void lib_animation_release_channels(LibAnimation* object)
{
    if (object->entries)
    {
        s32 count = object->entry_count;

        for (s32 index = 0; index < count; index++)
        {
            if (object->entries[index].channel)
            {
                object->entries[index].channel->release();
                object->entries[index].channel = 0;
            }
        }

        if (object->primary_binding_owner)
        {
            lib_animation_register_binding(object->primary_binding_owner, 0, 0);
            object->primary_binding_owner = 0;
        }

        s32 slot;
        LibAnimationBindingOwner* owner = object->secondary_binding_owner;

        if (owner)
        {
            for (slot = 0; slot < LIB_ANIMATION_BINDING_CAPACITY; slot++)
            {
                if (owner->animation_slots[slot] == object)
                {
                    owner->animation_slots[slot] = 0;
                }
            }

            object->secondary_binding_owner = 0;
        }
    }
}

#define LIB_ANIMATION_TAG_SAFH 0x53414648

/** Chunk of an animation resource: a tag and the offset of the next chunk. */
struct LibAnimationChunk
{
    u32 tag;
    u8 unk04[8];
    s32 next;
    s32 node_count;
    s32 entry_count;
    s32 version;
    float unk1c;
    u32 node_offsets[1];
};

/** Track record inside an animation node, followed by its data; size is the offset of the next one. */
struct LibAnimationTrack
{
    u8 before_mode;
    u8 after_mode;
    u8 flags;
    u8 kind;
    s16 type;
    s16 key_count;
    s32 size;
    u8 looped;
    u8 data_mode;
    u8 unk0e[2];
    u8 data[1];
};

/** Node record of an animation resource: its name, track count and name checksum, then its tracks. */
struct LibAnimationNode
{
    char name[0x10];
    u32 flags;
    s16 track_count;
    u8 unk16[2];
    s32 checksum;
    u8 unk1c[4];
    LibAnimationTrack tracks[1];
};

/**
 * @brief Find the channel bound to a target with the requested entry type and axis, and cache its entry.
 * @param object Animation object; its entries must exist.
 * @param target Bound target to match.
 * @param type Entry type.
 * @param axis Axis to match against the entry flags' low nibble.
 * @return Matching channel, or null.
 */
static inline LibClass173180* lib_animation_find_typed_channel(LibAnimation* object, const void* target, s16 type, u8 axis)
{
    s32 count = object->entry_count;

    for (s32 i = 0; i < count; i++)
    {
        if (object->entries[i].channel && object->entries[i].target == target && type == object->entries[i].type &&
            axis == (object->entries[i].flags & LIB_ANIMATION_ENTRY_AXIS_MASK))
        {
            object->cached_entry = &object->entries[i];
            return object->cached_entry->channel;
        }
    }

    object->cached_entry = 0;
    return 0;
}

/**
 * @brief Prepare a transition between animation objects: give each of the animation's channels a single key at
 *        -duration holding its target's current value, with the rate and tangent of the previous animation's
 *        matching channel where there is one.
 * @param object Destination animation.
 * @param target Scene the entries' targets are looked up in.
 * @param previous Previous animation, or null.
 * @param duration Transition duration.
 * @return The key the channels start from, -duration.
 */
extern "C" float func_004BDE00(LibAnimation* object, void* target, LibAnimation* previous, float duration)
{
    if (!object->entries)
    {
        return 0.0f;
    }

    void* last_target = 0;
    LibBlendTarget* bound = 0;
    s32 count = object->entry_count;

    for (s32 i = 0; i < count; i++)
    {
        LibAnimationEntry14* entry = &object->entries[i];
        LibClass173180* channel = entry->channel;

        if (!channel)
        {
            continue;
        }

        if (last_target != entry->target)
        {
            last_target = entry->target;
            bound = static_cast<LibBlendTarget*>(lib_find_named_entry_cached(static_cast<LibEntryManager*>(target), entry->state_name,
                                                                           reinterpret_cast<const LibAnimationNode*>(entry->state_name)->checksum));
        }

        if (!bound)
        {
            continue;
        }

        switch (entry->type)
        {
        case 0:
        case 1:
            channel->set_single_key(&bound->translation, 0, 0, -duration);
            break;
        case 2:
        {
            if (!previous)
            {
                channel->set_single_key(&bound->translation, 0, 0, -duration);
                break;
            }

            LibClass173180* source = lib_animation_find_channel_inline(previous, bound, 0, 0);
            FieldVec4B rate(0.0f, 0.0f, 0.0f, 0.0f);
            bool found = false;

            if (source)
            {
                source->get_value_rate(&rate);
                found = true;
            }
            else
            {
                for (s32 axis = 0; axis < 3; axis++)
                {
                    source = lib_animation_find_channel_inline(previous, bound, 3, axis);

                    if (!source)
                    {
                        break;
                    }

                    float value;
                    source->get_value_rate(&value);
                    (&rate.x)[axis] = value;
                    found = true;
                }
            }

            if (found)
            {
                rate *= duration / 3.0f;
                FieldVec4B tangent;
                float first;
                float second;

                if (channel->read_key(0, &first, 0, 0, &tangent) && channel->read_key(1, &second, 0, 0, 0))
                {
                    // TODO: A copy divided in place; writing duration / 3.0f again shares the rate's division.
                    float scale = duration;
                    scale /= 3.0f;
                    tangent *= scale / (second - first);
                }
                else
                {
                    tangent = FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
                }

                channel->set_single_key(&bound->translation, &rate, &tangent, -duration);
            }
            else
            {
                channel->set_single_key(&bound->translation, 0, 0, -duration);
            }

            break;
        }
        case 3:
        case 4:
            channel->set_single_key(&bound->orientation, 0, 0, -duration);
            break;
        case 5:
        {
            if (!previous)
            {
                channel->set_single_key(&bound->orientation, 0, 0, -duration);
                break;
            }

            LibClass173180* source = lib_animation_find_channel_inline(previous, bound, 1, 0);

            if (source)
            {
                float rate;
                float tangent;
                float first;
                float second;
                source->get_value_rate(&rate);
                float scale = duration / 3.0f;
                rate *= scale;

                if (channel->read_key(0, &first, 0, 0, &tangent) && channel->read_key(1, &second, 0, 0, 0))
                {
                    tangent *= scale / (second - first);
                }
                else
                {
                    tangent = 0.0f;
                }

                channel->set_single_key(&bound->orientation, &rate, &tangent, -duration);
            }
            else
            {
                channel->set_single_key(&bound->orientation, 0, 0, -duration);
            }

            break;
        }
        case 6:
        {
            if (!previous)
            {
                channel->set_single_key(&bound->orientation, 0, 0, -duration);
                break;
            }

            LibClass173180* source = lib_animation_find_typed_channel(previous, bound, 6, 0);

            if (source)
            {
                LibQuaternionCurveTrackKey* before = static_cast<LibPooledQuaternionCurveTrack*>(source)->find_key_before(duration);

                if (before)
                {
                    channel->set_single_key(&bound->orientation, &before->control, 0, -duration);
                }
                else
                {
                    FieldVec4B identity(0.0f, 0.0f, 0.0f, 1.0f);
                    channel->set_single_key(&bound->orientation, &identity, 0, -duration);
                }
            }
            else
            {
                FieldVec4B identity(0.0f, 0.0f, 0.0f, 1.0f);
                channel->set_single_key(&bound->orientation, &identity, 0, -duration);
            }

            break;
        }
        case 7:
        case 8:
            channel->set_single_key(&bound->scale, 0, 0, -duration);
            break;
        case 9:
        {
            if (!previous)
            {
                channel->set_single_key(&bound->scale, 0, 0, -duration);
                break;
            }

            LibClass173180* source = lib_animation_find_channel_inline(previous, bound, 2, 0);

            if (source)
            {
                FieldVec4B rate;
                source->get_value_rate(&rate);
                rate *= duration / 3.0f;
                FieldVec4B tangent;
                float first;
                float second;

                if (channel->read_key(0, &first, 0, 0, &tangent) && channel->read_key(1, &second, 0, 0, 0))
                {
                    // TODO: A copy divided in place; writing duration / 3.0f again shares the rate's division.
                    float scale = duration;
                    scale /= 3.0f;
                    tangent *= scale / (second - first);
                }
                else
                {
                    tangent = FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
                }

                channel->set_single_key(&bound->scale, &rate, &tangent, -duration);
            }
            else
            {
                channel->set_single_key(&bound->scale, 0, 0, -duration);
            }

            break;
        }
        case 10:
        {
            float value = ((float*)&bound->translation)[entry->flags & LIB_ANIMATION_ENTRY_AXIS_MASK];
            channel->set_single_key(&value, 0, 0, -duration);
            break;
        }
        case 11:
        {
            float value = ((float*)&bound->translation)[entry->flags & LIB_ANIMATION_ENTRY_AXIS_MASK];

            if (!previous)
            {
                channel->set_single_key(&value, 0, 0, -duration);
                break;
            }

            LibClass173180* source = lib_animation_find_channel_inline(previous, bound, 0, 0);
            FieldVec4B rates(0.0f, 0.0f, 0.0f, 0.0f);
            bool found = false;
            float rate;
            float tangent;
            float first;
            float second;

            if (source)
            {
                source->get_value_rate(&rates);
                rate = (&rates.x)[entry->flags & LIB_ANIMATION_ENTRY_AXIS_MASK];
                found = true;
            }
            else
            {
                source = lib_animation_find_channel_inline(previous, bound, 3, entry->flags & LIB_ANIMATION_ENTRY_AXIS_MASK);

                if (source)
                {
                    source->get_value_rate(&rate);
                    found = true;
                }
            }

            if (found)
            {
                float scale = duration / 3.0f;
                rate *= scale;

                if (channel->read_key(0, &first, 0, 0, &tangent) && channel->read_key(1, &second, 0, 0, 0))
                {
                    tangent *= scale / (second - first);
                }
                else
                {
                    tangent = 0.0f;
                }

                channel->set_single_key(&value, &rate, &tangent, -duration);
            }
            else
            {
                channel->set_single_key(&value, 0, 0, -duration);
            }

            break;
        }
        case 12:
        case 13:
        {
            LibVector4 angles;
            func_004CD8C0(&angles, &bound->orientation);
            float value = (&angles.x)[entry->flags & LIB_ANIMATION_ENTRY_AXIS_MASK];
            channel->set_single_key(&value, 0, 0, -duration);
            // TODO: No break here in the original either, so these types also get the next two keys.
        }

        case 14:
        case 15:
        {
            float value = ((float*)&bound->scale)[entry->flags & LIB_ANIMATION_ENTRY_AXIS_MASK];
            channel->set_single_key(&value, 0, 0, -duration);
        }
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        {
            float value = bound->unk214;
            channel->set_single_key(&value, 0, 0, -duration);
            break;
        }
        case 22:
        case 23:
        case 24:
        {
            float value = bound->unk200;
            channel->set_single_key(&value, 0, 0, -duration);
            break;
        }
        case 30:
        case 31:
        case 32:
        {
            float value = 0.0f;
            LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

            if (sub)
            {
                value = (entry->flags & LIB_ANIMATION_ENTRY_AXIS_MASK) == 0 ? sub->unk2f0 : sub->unk2f4;
            }

            channel->set_single_key(&value, 0, 0, -duration);
            break;
        }
        case 33:
        case 34:
        case 35:
        {
            float value = 0.0f;
            LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

            if (sub)
            {
                value = sub->unk48;
            }

            channel->set_single_key(&value, 0, 0, -duration);
            break;
        }
        case 37:
        case 38:
        case 39:
            if (bound->unk6c != 0x500)
            {
                channel->set_single_key(&bound->unk570, 0, 0, -duration);
            }

            break;
        case 40:
        case 41:
            if (bound->unk6c != 0x500)
            {
                float value = ((float*)&bound->unk570)[entry->flags & LIB_ANIMATION_ENTRY_AXIS_MASK];
                channel->set_single_key(&value, 0, 0, -duration);
            }

            break;
        case 42:
        case 43:
        case 44:
            if (bound->unk6c != 0x500)
            {
                channel->set_single_key(&bound->unk570.w, 0, 0, -duration);
            }

            break;
        case 45:
        case 46:
        case 47:
        {
            float value = bound->unk250.w;
            channel->set_single_key(&value, 0, 0, -duration);
            break;
        }
        case 62:
        case 63:
        case 64:
        {
            float value = 0.0f;
            LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

            if (sub)
            {
                value = sub->unk50;
            }

            channel->set_single_key(&value, 0, 0, -duration);
            break;
        }
        case 65:
        case 66:
        case 67:
        {
            float value = 0.0f;
            LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

            if (sub)
            {
                value = ((float*)sub->unk40)[entry->flags & LIB_ANIMATION_ENTRY_AXIS_MASK];
            }

            channel->set_single_key(&value, 0, 0, -duration);
            break;
        }
        case 68:
        case 69:
        case 70:
        {
            LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

            if (sub)
            {
                channel->set_single_key(sub->unk40, 0, 0, -duration);
            }

            break;
        }
        case 71:
        case 72:
        {
            LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

            if (sub)
            {
                float value = ((float*)sub->unk40)[entry->flags & LIB_ANIMATION_ENTRY_AXIS_MASK];
                channel->set_single_key(&value, 0, 0, -duration);
            }

            break;
        }
        case 76:
        case 77:
        case 78:
        {
            float value = 0.0f;
            LibBlendSubTarget* sub = static_cast<LibBlendSubTarget*>(entry->sub_target);

            if (sub)
            {
                value = sub->unk5c;
            }

            channel->set_single_key(&value, 0, 0, -duration);
            break;
        }
    case 189:
    case 190:
    case 191:
    case 192:
    case 193:
    case 194:
    case 195:
    case 196:
    case 197:
    case 198:
    case 199:
    case 200:
    case 201:
    case 202:
    case 203:
    case 204:
    case 205:
    case 206:
    case 207:
    case 208:
    case 209:
    case 210:
    case 211:
    case 212:
    case 213:
    case 214:
    case 215:
    case 216:
    case 217:
    case 218:
    case 219:
    case 220:
    case 221:
    case 222:
    case 223:
    case 224:
    case 225:
    case 226:
    case 227:
    case 228:
    case 229:
    case 230:
    case 231:
    case 232:
    case 233:
    case 234:
    case 235:
    case 236:
    case 237:
    case 238:
    case 239:
    case 240:
    case 241:
    case 242:
    case 243:
    case 244:
    case 245:
    case 246:
    case 247:
    case 248:
    case 249:
    case 250:
    case 251:
    case 252:
    case 253:
    case 254:
    case 255:
    case 256:
    case 257:
    case 258:
    case 259:
    case 260:
    case 261:
    case 262:
    case 263:
    case 264:
    case 265:
    case 266:
    case 267:
    case 268:
    case 269:
    case 270:
    case 271:
    case 272:
    case 273:
    case 274:
    case 275:
    case 276:
    case 277:
    case 278:
    case 279:
    case 280:
    case 281:
    case 282:
    case 283:
    case 284:
    case 285:
    case 286:
    case 287:
    case 288:
    case 289:
    case 290:
    case 291:
    case 292:
    case 293:
    case 294:
    case 295:
    case 296:
    case 297:
    case 298:
    case 299:
    case 300:
    case 301:
    case 302:
    case 303:
    case 304:
    case 305:
    case 306:
    case 307:
    case 308:
    case 310:
    case 311:
    case 312:
    case 313:
    case 314:
    case 315:
    case 316:
    case 317:
    case 318:
    case 319:
    case 320:
    case 321:
    case 322:
    case 323:
        {
            channel->reset_keys();
            FieldVec4B value;
            FieldVec4B zero(0.0f, 0.0f, 0.0f, 0.0f);
            float first;
            channel->read_key(0, &first, &value, 0, 0);
            channel->set_single_key(&value, &zero, &zero, -duration);
            break;
        }
        case 309:
            channel->set_single_key(&bound->orientation, 0, 0, -duration);
            break;
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 36:
        case 48:
        case 49:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
        case 58:
        case 59:
        case 60:
        case 61:
        case 73:
        case 74:
        case 75:
        case 79:
        case 80:
        case 81:
        case 82:
        case 83:
        case 84:
        case 85:
        case 86:
        case 87:
        case 88:
        case 89:
        case 90:
        case 91:
        case 92:
        case 93:
        case 94:
        case 95:
        case 96:
        case 97:
        case 98:
        case 99:
        case 100:
        case 101:
        case 102:
        case 103:
        case 104:
        case 105:
        case 106:
        case 107:
        case 108:
        case 109:
        case 110:
        case 111:
        case 112:
        case 113:
        case 114:
        case 115:
        case 116:
        case 117:
        case 118:
        case 119:
        case 120:
        case 121:
        case 122:
        case 123:
        case 124:
        case 125:
        case 126:
        case 127:
        case 128:
        case 129:
        case 130:
        case 131:
        case 132:
        case 133:
        case 134:
        case 135:
        case 136:
        case 137:
        case 138:
        case 139:
        case 140:
        case 141:
        case 142:
        case 143:
        case 144:
        case 145:
        case 146:
        case 147:
        case 148:
        case 149:
        case 150:
        case 151:
        case 152:
        case 153:
        case 154:
        case 155:
        case 156:
        case 157:
        case 158:
        case 159:
        case 160:
        case 161:
        case 162:
        case 163:
        case 164:
        case 165:
        case 166:
        case 167:
        case 168:
        case 169:
        case 170:
        case 171:
        case 172:
        case 173:
        case 174:
        case 175:
        case 176:
        case 177:
        case 178:
        case 179:
        case 180:
        case 181:
        case 182:
        case 183:
        case 184:
        case 185:
        case 186:
        case 187:
        case 188:
        case 324:
        case 325:
        case 326:
        case 327:
        case 328:
        case 329:
        case 330:
        case 331:
            break;
        }
    }

    object->started = 0;
    return -duration;
}

/** Identifiers that pick a render channel or child for a track. */
struct LibChannelBinding
{
    s32 first;
    s32 second;
    u8 unk08[8];
};

/** Key of a track of bound objects. */
struct LibChannelNamedKey
{
    float key;
    char name[0x10];
};

/** Bound object name and the two values of a two-key track. */
struct LibChannelRange
{
    char name[0x10];
    u32 start;
    u32 end;
};

extern LibTrackPool<LibPooledFloatTrack>* g_float_track_pool;
extern LibTrackPool<LibPooledVectorTrack>* g_vector_track_pool;
extern LibTrackPool<LibPooledSlerpQuaternionTrack>* g_slerp_quaternion_track_pool;
extern LibTrackPool<LibPooledFloatCurveTrack>* g_float_curve_track_pool;
extern LibTrackPool<LibPooledVectorCurveTrack>* g_vector_curve_track_pool;
extern LibTrackPool<LibPooledFloatQuaternionTrack>* g_float_quaternion_track_pool;
extern LibTrackPool<LibPooledQuaternionCurveTrack>* g_quaternion_curve_track_pool;
extern LibTrackPool<LibPooledQuaternionTrack>* g_quaternion_track_pool;

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledFloatTrack* float_track_pool_allocate(LibTrackPool<LibPooledFloatTrack>* pool);

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledVectorTrack* vector_track_pool_allocate(LibTrackPool<LibPooledVectorTrack>* pool);

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledSlerpQuaternionTrack* slerp_quaternion_track_pool_allocate(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool);

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledFloatCurveTrack* float_curve_track_pool_allocate(LibTrackPool<LibPooledFloatCurveTrack>* pool);

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledVectorCurveTrack* vector_curve_track_pool_allocate(LibTrackPool<LibPooledVectorCurveTrack>* pool);

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledFloatQuaternionTrack* float_quaternion_track_pool_allocate(LibTrackPool<LibPooledFloatQuaternionTrack>* pool);

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledQuaternionCurveTrack* quaternion_curve_track_pool_allocate(LibTrackPool<LibPooledQuaternionCurveTrack>* pool);

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledQuaternionTrack* quaternion_track_pool_allocate(LibTrackPool<LibPooledQuaternionTrack>* pool);

// TODO: The game inlines LibWordTrack's constructor into the binder but this unit's bottom-up inlining calls it, so
// I think the binder was built without it.
#pragma push
#pragma inline_bottom_up off

/**
 * @brief Test whether a list walk has come back to the list.
 * @param list List sentinel.
 * @param node Current node.
 * @return Whether node is the sentinel.
 */
static inline bool at_end(const LibListSentinel* list, const LibListSentinel* node)
{
    if (list == node)
    {
        return true;
    }

    return false;
}

/**
 * @brief Take a new channel of an animation channel type.
 * @param type Channel type.
 * @return Channel, or null for an unknown type or an empty pool.
 */
static inline LibClass173180* create_channel(s16 type)
{
    LibClass173180* channel = 0;

    switch (type)
    {
    case 0x1:
    case 0x8:
    case 0x25:
    case 0x26:
    case 0x33:
    case 0x34:
    case 0x44:
    case 0x45:
    case 0x5F:
    case 0x6B:
    case 0x6D:
    case 0x6F:
    case 0x71:
    case 0x81:
    case 0x83:
    case 0x87:
    case 0x89:
    case 0x95:
    case 0x97:
    case 0x99:
    case 0x9D:
    case 0xB1:
    case 0xB5:
    case 0xB9:
    case 0xCD:
    case 0xCF:
    case 0xD1:
    case 0xD3:
    case 0xD5:
    case 0xD9:
    case 0xDB:
    case 0xE1:
    case 0xE5:
    case 0xE9:
    case 0xEB:
    case 0xF1:
    case 0x131:
    case 0x133:
        channel = vector_track_pool_allocate(g_vector_track_pool);
        break;
    case 0x0:
    case 0x2:
    case 0x7:
    case 0x9:
    case 0x27:
    case 0x35:
    case 0x46:
    case 0x4F:
    case 0x52:
    case 0x60:
    case 0x6C:
    case 0x6E:
    case 0x70:
    case 0x72:
    case 0x82:
    case 0x84:
    case 0x88:
    case 0x8A:
    case 0x96:
    case 0x98:
    case 0x9A:
    case 0x9E:
    case 0xB2:
    case 0xB6:
    case 0xBA:
    case 0xCE:
    case 0xD0:
    case 0xD2:
    case 0xD4:
    case 0xD6:
    case 0xDA:
    case 0xDC:
    case 0xE2:
    case 0xE6:
    case 0xEA:
    case 0xEC:
    case 0xF2:
    case 0x132:
    case 0x134:
        channel = vector_curve_track_pool_allocate(g_vector_curve_track_pool);
        break;
    case 0x3:
    case 0x5:
        channel = float_quaternion_track_pool_allocate(g_float_quaternion_track_pool);
        break;
    case 0x6:
        channel = quaternion_curve_track_pool_allocate(g_quaternion_curve_track_pool);
        break;
    case 0x4:
        channel = slerp_quaternion_track_pool_allocate(g_slerp_quaternion_track_pool);
        break;
    case 0xA:
    case 0xC:
    case 0xE:
    case 0x11:
    case 0x14:
    case 0x17:
    case 0x1C:
    case 0x1F:
    case 0x22:
    case 0x24:
    case 0x28:
    case 0x2A:
    case 0x2B:
    case 0x2D:
    case 0x2E:
    case 0x30:
    case 0x31:
    case 0x36:
    case 0x38:
    case 0x39:
    case 0x3B:
    case 0x3C:
    case 0x3E:
    case 0x3F:
    case 0x41:
    case 0x42:
    case 0x47:
    case 0x49:
    case 0x4A:
    case 0x4C:
    case 0x4D:
    case 0x50:
    case 0x53:
    case 0x55:
    case 0x57:
    case 0x59:
    case 0x5B:
    case 0x5D:
    case 0x61:
    case 0x63:
    case 0x65:
    case 0x67:
    case 0x69:
    case 0x73:
    case 0x75:
    case 0x77:
    case 0x79:
    case 0x7B:
    case 0x7D:
    case 0x7F:
    case 0x85:
    case 0x8B:
    case 0x8D:
    case 0x8F:
    case 0x91:
    case 0x93:
    case 0x9B:
    case 0x9F:
    case 0xA1:
    case 0xA3:
    case 0xA5:
    case 0xA7:
    case 0xA9:
    case 0xAB:
    case 0xAD:
    case 0xAF:
    case 0xB3:
    case 0xB7:
    case 0xBB:
    case 0xBD:
    case 0xBF:
    case 0xC1:
    case 0xC3:
    case 0xC5:
    case 0xC7:
    case 0xC9:
    case 0xCB:
    case 0xD7:
    case 0xDD:
    case 0xDF:
    case 0xE3:
    case 0xE7:
    case 0xED:
    case 0xEF:
    case 0xF3:
    case 0xF5:
    case 0xF7:
    case 0xF9:
    case 0xFA:
    case 0xFC:
    case 0xFD:
    case 0xFF:
    case 0x100:
    case 0x102:
    case 0x103:
    case 0x105:
    case 0x107:
    case 0x109:
    case 0x10B:
    case 0x10D:
    case 0x10F:
    case 0x111:
    case 0x113:
    case 0x115:
    case 0x117:
    case 0x119:
    case 0x11B:
    case 0x11D:
    case 0x11F:
    case 0x121:
    case 0x123:
    case 0x125:
    case 0x127:
    case 0x129:
    case 0x12B:
    case 0x12D:
    case 0x12F:
    case 0x136:
    case 0x138:
    case 0x13A:
    case 0x13C:
    case 0x13E:
    case 0x140:
    case 0x142:
    case 0x144:
    case 0x146:
    case 0x148:
    case 0x14A:
        channel = float_track_pool_allocate(g_float_track_pool);
        break;
    case 0xB:
    case 0xD:
    case 0xF:
    case 0x10:
    case 0x12:
    case 0x13:
    case 0x15:
    case 0x16:
    case 0x18:
    case 0x1D:
    case 0x1E:
    case 0x20:
    case 0x21:
    case 0x23:
    case 0x29:
    case 0x2C:
    case 0x2F:
    case 0x32:
    case 0x37:
    case 0x3A:
    case 0x3D:
    case 0x40:
    case 0x43:
    case 0x48:
    case 0x4B:
    case 0x4E:
    case 0x51:
    case 0x56:
    case 0x58:
    case 0x5A:
    case 0x5C:
    case 0x5E:
    case 0x62:
    case 0x64:
    case 0x66:
    case 0x68:
    case 0x6A:
    case 0x74:
    case 0x76:
    case 0x78:
    case 0x7A:
    case 0x7C:
    case 0x7E:
    case 0x80:
    case 0x86:
    case 0x8C:
    case 0x8E:
    case 0x90:
    case 0x92:
    case 0x94:
    case 0x9C:
    case 0xA0:
    case 0xA2:
    case 0xA4:
    case 0xA6:
    case 0xA8:
    case 0xAA:
    case 0xAC:
    case 0xAE:
    case 0xB0:
    case 0xB4:
    case 0xB8:
    case 0xBC:
    case 0xBE:
    case 0xC0:
    case 0xC2:
    case 0xC4:
    case 0xC6:
    case 0xC8:
    case 0xCA:
    case 0xCC:
    case 0xD8:
    case 0xDE:
    case 0xE0:
    case 0xE4:
    case 0xE8:
    case 0xEE:
    case 0xF0:
    case 0xF4:
    case 0xF6:
    case 0xF8:
    case 0xFB:
    case 0xFE:
    case 0x101:
    case 0x104:
    case 0x106:
    case 0x108:
    case 0x10A:
    case 0x10C:
    case 0x10E:
    case 0x110:
    case 0x112:
    case 0x114:
    case 0x116:
    case 0x118:
    case 0x11A:
    case 0x11C:
    case 0x11E:
    case 0x120:
    case 0x122:
    case 0x124:
    case 0x126:
    case 0x128:
    case 0x12A:
    case 0x12C:
    case 0x12E:
    case 0x130:
    case 0x137:
    case 0x139:
    case 0x13B:
    case 0x13D:
    case 0x13F:
    case 0x141:
    case 0x143:
    case 0x145:
    case 0x147:
    case 0x149:
    case 0x14B:
        channel = float_curve_track_pool_allocate(g_float_curve_track_pool);
        break;
    case 0x19:
    case 0x1A:
        channel = new (0) LibWordTrack;
        break;
    case 0x1B:
        channel = new (0) LibClass1783C0;
        break;
    case 0x135:
        channel = quaternion_track_pool_allocate(g_quaternion_track_pool);
        break;
    }

    return channel;
}

/**
 * @brief Find a named object in the scene, or else in its linked scene and bind the animation to that scene.
 * @param object Animation object.
 * @param scene Scene to search first.
 * @param name Object name.
 * @param entry Receives the object, or null.
 */
static inline void find_bound_entry(LibAnimation* object, LibEntryManager* scene, const char* name, void** entry)
{
    *entry = lib_find_named_entry(scene, name);

    if (!*entry)
    {
        LibEntryManager* linked = scene->linked;

        if (linked)
        {
            *entry = lib_find_named_entry(linked, name);
            lib_animation_register_binding(reinterpret_cast<LibAnimationBindingOwner*>(linked), object, 1);
            object->secondary_binding_owner = reinterpret_cast<LibAnimationBindingOwner*>(linked);
        }
    }
}

/**
 * @brief Build the animation's channels from its 'SAFH' chunk and bind them to the scene's objects.
 *
 * The first call creates the entry table and finds each record's target; later calls keep the
 * targets and only rebuild the channels.
 * @param object Animation object.
 * @param scene Scene the targets are looked up in, or null.
 * @param slots Source of the slots that kinds 0xF0 to 0xF3 bind to, or null.
 * @return One on success, or zero when the resource is missing or invalid or a channel can't be made.
 */
extern "C" s32 lib_animation_bind_channels(LibAnimation* object, void* scene, void* slots)
{
    LibEntryManager* manager = static_cast<LibEntryManager*>(scene);
    LibAnimationChunk* chunk = static_cast<LibAnimationChunk*>(object->resource_data);

    if (!chunk)
    {
        return 0;
    }

    if (!object->targets_bound)
    {
        for (;;)
        {
            if (chunk->tag == LIB_ANIMATION_TAG_SAFH)
            {
                break;
            }

            chunk = chunk->next == 0 ? 0 : reinterpret_cast<LibAnimationChunk*>(reinterpret_cast<u8*>(chunk) + chunk->next);

            if (!chunk)
            {
                return 0;
            }
        }

        if (chunk->version != 8)
        {
            return 0;
        }

        object->node_count = chunk->node_count;
        object->entry_count = chunk->entry_count;
        object->unk64 = chunk->unk1c;
        object->node_offsets = chunk->node_offsets;

        if (object->entries && !object->unk6d)
        {
            lib_animation_release_channels(object);
        }

        delete[] object->entries;
        object->entries = new (0) LibAnimationEntry14[object->entry_count];

        if (!object->entries)
        {
            return 0;
        }

        s32 count = object->entry_count;

        for (s32 i = 0; i < count; i++)
        {
            object->entries[i].channel = 0;
        }
    }

    s32 entry_index = 0;

    if (manager)
    {
        lib_animation_register_binding(reinterpret_cast<LibAnimationBindingOwner*>(manager), object, 0);
        object->primary_binding_owner = reinterpret_cast<LibAnimationBindingOwner*>(manager);
    }

    s32 node_count = object->node_count;

    for (s32 i = 0; i < node_count; i++)
    {
        LibAnimationNode* record = reinterpret_cast<LibAnimationNode*>(static_cast<u8*>(object->resource_data) + object->node_offsets[i]);
        LibModel* target = 0;
        LibAnimationTrack* track = record->tracks;

        if (track->kind < LIB_ANIMATION_KIND_SLOT)
        {
            if (!object->targets_bound)
            {
                if (manager)
                {
                    target = static_cast<LibModel*>(lib_find_named_entry_cached(manager, record->name, record->checksum));

                    if (!target && track->kind < LIB_ANIMATION_KIND_UNBOUND_FIRST)
                    {
                        continue;
                    }
                }
            }
            else if (!object->entries[entry_index].target)
            {
                entry_index += record->track_count;
                continue;
            }
        }

        for (s32 j = 0; j < record->track_count; j++)
        {
            u8* data = track->data;
            LibClass173180* channel = create_channel(track->type);

            if (!channel)
            {
                return 0;
            }

            if (!object->targets_bound)
            {
                object->entries[entry_index].type = track->type;
                object->entries[entry_index].kind = track->kind;
                object->entries[entry_index].flags = track->flags |
                                                     ((record->flags & LIB_ANIMATION_ENTRY_SKIP) ? LIB_ANIMATION_ENTRY_SKIP : 0) |
                                                     (track->looped ? LIB_ANIMATION_ENTRY_RESTART_ONLY : 0);
                object->entries[entry_index].target = target;
                object->entries[entry_index].sub_target = 0;
                object->entries[entry_index].state_name = record->name;
            }

            object->entries[entry_index].channel = channel;
            channel->set_before_mode(track->before_mode);
            channel->set_after_mode(track->after_mode);

            if (track->data_mode == 2)
            {
                target = static_cast<LibModel*>(object->entries[entry_index].target);

                switch (track->type)
                {
                case 0x1E:
                case 0x1F:
                case 0x20:
                {
                    s32 first = (reinterpret_cast<LibChannelBinding*>(data))->first;
                    s32 second = (reinterpret_cast<LibChannelBinding*>(data))->second;
                    data += sizeof(LibChannelBinding);

                    if (target)
                    {
                        LibListSentinel* channel_node = target->get_render_channels()->sentinel.next;

                        for (;;)
                        {
                            if (&target->get_render_channels()->sentinel == channel_node)
                            {
                                break;
                            }

                            if (static_cast<LibRenderChannel*>(channel_node)->unk40 == 0)
                            {
                                u32 node_first;
                                u32 node_second;
                                func_004D5E10(target, static_cast<LibRenderChannel*>(channel_node)->unk38, &node_first, &node_second);

                                if (node_first == first && node_second == second)
                                {
                                    object->entries[entry_index].sub_target = channel_node;
                                    break;
                                }
                            }

                            channel_node = channel_node->next;
                        }
                    }

                    break;
                }
                case 0x21:
                case 0x22:
                case 0x23:
                case 0x24:
                {
                    s32 first = (reinterpret_cast<LibChannelBinding*>(data))->first;
                    s32 second = (reinterpret_cast<LibChannelBinding*>(data))->second;
                    data += sizeof(LibChannelBinding);

                    if (target)
                    {
                        LibListSentinel* channel_node = target->get_render_channels()->sentinel.next;

                        for (;;)
                        {
                            if (&target->get_render_channels()->sentinel == channel_node)
                            {
                                break;
                            }

                            if (static_cast<LibRenderChannel*>(channel_node)->unk40 == 1)
                            {
                                u32 node_first;
                                u32 node_second;
                                func_004D5E10(target, static_cast<LibRenderChannel*>(channel_node)->unk38, &node_first, &node_second);

                                if (node_first == first && node_second == second)
                                {
                                    object->entries[entry_index].sub_target = channel_node;
                                    break;
                                }
                            }

                            channel_node = channel_node->next;
                        }
                    }

                    break;
                }
                case 0x3E:
                case 0x3F:
                case 0x40:
                {
                    s32 shape = (reinterpret_cast<LibChannelBinding*>(data))->first;
                    data += sizeof(LibChannelBinding);

                    if (target)
                    {
                        LibListSentinel* node = target->children.sentinel.next;
                        LibListSentinel* end = &target->children.sentinel;

                        for (; !at_end(end, node); node = node->next)
                        {
                            LibMorphTarget* morph = static_cast<LibMorphTarget*>(node);

                            if (morph->object_kind == 2 && shape == morph->shape->id)
                            {
                                object->entries[entry_index].sub_target = node;
                                break;
                            }
                        }
                    }

                    break;
                }
                case 0x41:
                case 0x42:
                case 0x43:
                    if (target)
                    {
                        LibListSentinel* end = &target->children.sentinel;
                        LibListSentinel* node = end->next;

                        for (; !at_end(end, node); node = node->next)
                        {
                            if (static_cast<LibListObject*>(node)->object_kind == 5)
                            {
                                object->entries[entry_index].sub_target = node;
                                break;
                            }
                        }
                    }

                    break;
                case 0x44:
                case 0x45:
                case 0x46:
                case 0x47:
                case 0x48:
                case 0x49:
                case 0x4A:
                case 0x4B:
                    if (target)
                    {
                        LibListSentinel* end = &target->children.sentinel;
                        LibListSentinel* node = end->next;

                        for (; !at_end(end, node); node = node->next)
                        {
                            if (static_cast<LibListObject*>(node)->object_kind == 6)
                            {
                                object->entries[entry_index].sub_target = node;
                                break;
                            }
                        }
                    }

                    break;
                case 0x4C:
                case 0x4D:
                case 0x4E:
                {
                    s32 first = (reinterpret_cast<LibChannelBinding*>(data))->first;
                    s32 second = (reinterpret_cast<LibChannelBinding*>(data))->second;
                    data += sizeof(LibChannelBinding);

                    if (target)
                    {
                        LibListSentinel* channel_node = target->get_render_channels()->sentinel.next;

                        for (;;)
                        {
                            if (&target->get_render_channels()->sentinel == channel_node)
                            {
                                break;
                            }

                            if (static_cast<LibRenderChannel*>(channel_node)->unk40 == 2)
                            {
                                u32 node_first;
                                u32 node_second;
                                func_004D5E10(target, static_cast<LibRenderChannel*>(channel_node)->unk38, &node_first, &node_second);

                                if (node_first == first && node_second == second)
                                {
                                    object->entries[entry_index].sub_target = channel_node;
                                    break;
                                }
                            }

                            channel_node = channel_node->next;
                        }
                    }

                    break;
                }
                }
            }
            else if (track->kind >= LIB_ANIMATION_KIND_SLOT)
            {
                s32 index = (reinterpret_cast<LibChannelBinding*>(data))->first;
                data += sizeof(LibChannelBinding);

                if (slots)
                {
                    u8* slot = reinterpret_cast<u8*>(func_0045AE10(static_cast<FieldClass1515D0*>(slots), record->name, index));

                    switch (track->kind)
                    {
                    case LIB_ANIMATION_KIND_SLOT:
                        object->entries[entry_index].target = slot;
                        break;
                    case 0xF1:
                        object->entries[entry_index].target = slot + 4;
                        break;
                    case 0xF2:
                        object->entries[entry_index].target = slot + 8;
                        break;
                    case 0xF3:
                        object->entries[entry_index].target = slot + 0x1C;
                        break;
                    }
                }
                else
                {
                    object->entries[entry_index].target = 0;
                }
            }

            if (track->data_mode != 1)
            {
                channel->bind_keys(track->key_count, data);
            }
            else
            {
                switch (track->type)
                {
                case 0x19:
                    channel->allocate_keys(track->key_count);

                    if (manager)
                    {
                        void* value;
                        find_bound_entry(object, manager, reinterpret_cast<const char*>(data), &value);
                        channel->append_key(&value, 0, 0, 0.0f);
                    }

                    break;
                case 0x1A:
                    channel->allocate_keys(track->key_count);

                    for (s32 k = 0; k < track->key_count; k++)
                    {
                        const char* name = (reinterpret_cast<LibChannelNamedKey*>(data))->name;
                        float key = (reinterpret_cast<LibChannelNamedKey*>(data))->key;
                        data += sizeof(LibChannelNamedKey);

                        if (manager)
                        {
                            void* value;
                            find_bound_entry(object, manager, name, &value);
                            channel->append_key(&value, 0, 0, key);
                        }
                    }

                    break;
                case 0x1B:
                {
                    channel->allocate_keys(track->key_count + 1);

                    if (manager)
                    {
                        static_cast<LibClass1783C0*>(channel)->unk28 = (u32)lib_find_named_entry(manager, reinterpret_cast<const char*>(data));
                    }

                    u32 start = (reinterpret_cast<LibChannelRange*>(data))->start;
                    u32 end = (reinterpret_cast<LibChannelRange*>(data))->end;
                    channel->append_key(&start, 0, 0, 0.0f);
                    channel->append_key(&end, 0, 0, 1.0f);
                    break;
                }
                }
            }

            track = reinterpret_cast<LibAnimationTrack*>(reinterpret_cast<u8*>(track) + track->size);
            entry_index++;
        }
    }

    object->targets_bound = 1;
    return 1;
}
#pragma pop

/**
 * @brief Bind an animation's tracks to the parts of a target, by part name.
 * @param object Animation object.
 * @param target Scene whose named entries the tracks drive; also registered as the animation's binding owner.
 * @return 1 when bound (or already bound), 0 when the resource has no usable track chunk.
 */
s32 func_004BFE10(void* object, void* target)
{
    LibAnimation* animation = static_cast<LibAnimation*>(object);
    LibAnimationBindingOwner* owner = static_cast<LibAnimationBindingOwner*>(target);
    LibAnimationChunk* chunk = static_cast<LibAnimationChunk*>(animation->resource_data);

    if (!chunk)
    {
        return 0;
    }

    if (animation->targets_bound)
    {
        return 1;
    }

    LibAnimationChunk* cursor = chunk;

    for (;;)
    {
        if (cursor->tag == LIB_ANIMATION_TAG_SAFH)
        {
            break;
        }

        cursor = cursor->next == 0 ? 0 : reinterpret_cast<LibAnimationChunk*>(reinterpret_cast<u8*>(cursor) + cursor->next);

        if (cursor == 0)
        {
            return 0;
        }
    }

    chunk = cursor;

    animation->header = chunk;

    if (chunk->version != 8)
    {
        return 0;
    }

    animation->node_count = chunk->node_count;
    animation->entry_count = chunk->entry_count;
    animation->unk64 = chunk->unk1c;
    animation->node_offsets = chunk->node_offsets;

    if (animation->entries && !animation->unk6d)
    {
        lib_animation_release_channels(animation);
    }

    delete[] animation->entries;
    animation->entries = new (0) LibAnimationEntry14[animation->entry_count];

    if (!animation->entries)
    {
        return 0;
    }

    s32 count = animation->entry_count;

    for (s32 index = 0; index < count; index++)
    {
        animation->entries[index].channel = 0;
    }

    s32 slot = 0;
    count = animation->node_count;

    if (owner)
    {
        lib_animation_register_binding(owner, animation, 0);
        animation->primary_binding_owner = owner;
    }

    for (s32 n = 0; n < count; n++)
    {
        LibAnimationNode* node = reinterpret_cast<LibAnimationNode*>(
            static_cast<u8*>(animation->resource_data) + animation->node_offsets[n]);
        LibAnimationTrack* track = node->tracks;
        s32 track_count = node->track_count;
        void* part = 0;

        if (track->kind < 0xE0 &&
            !(part = lib_find_named_entry_cached(static_cast<LibEntryManager*>(target), node->name, node->checksum)))
        {
            for (s32 index = 0; index < track_count; index++)
            {
                animation->entries[slot++].target = 0;
            }
        }
        else
        {
            for (s32 index = 0; index < track_count; index++, slot++)
            {
                animation->entries[slot].type = track->type;
                animation->entries[slot].kind = track->kind;
                animation->entries[slot].flags = track->flags | ((node->flags & 0x10) ? 0x10 : 0) | (track->looped ? 0x20 : 0);
                animation->entries[slot].target = part;
                animation->entries[slot].sub_target = 0;
                animation->entries[slot].state_name = node->name;
                track = reinterpret_cast<LibAnimationTrack*>(reinterpret_cast<u8*>(track) + track->size);
            }
        }
    }

    animation->targets_bound = 1;
    return 1;
}

/**
 * @brief Replace the animation data with a decoded resource buffer.
 * @param object Animation object.
 * @param source Resource header to decode.
 */
extern "C" void lib_animation_load_resource(LibAnimation* object, ResidentResourceHeader* source)
{
    if (object->entries)
    {
        lib_animation_release_channels(object);
        delete[] object->entries;
    }

    if (!object->resource_is_borrowed)
    {
        delete (u8*)object->resource_data;
    }

    object->targets_bound = 0;
    object->resource_is_borrowed = 0;
    u8* data = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 0);

    if (data)
    {
        resident_decode_resource_block(g_resident_resource_decoder, source, data, 0);
        object->resource_data = data;
    }
}

/** @brief Leave the update list, free an owned resource, and release the channels and bindings. */
LibAnimation::~LibAnimation()
{
    if (playing)
    {
        lib_object_detach_owner(this);
    }

    if (!resource_is_borrowed)
    {
        operator delete(resource_data);
    }

    if (entries && !unk6d)
    {
        lib_animation_release_channels(this);
    }

    delete[] entries;
    entries = 0;

    if (primary_binding_owner)
    {
        lib_animation_register_binding(primary_binding_owner, 0, 0);
    }

    s32 slot;
    LibAnimationBindingOwner* owner = secondary_binding_owner;

    if (owner)
    {
        for (slot = 0; slot < LIB_ANIMATION_BINDING_CAPACITY; slot++)
        {
            if (owner->animation_slots[slot] == this)
            {
                owner->animation_slots[slot] = 0;
            }
        }
    }
}

/** @brief Start with no resource, entries or bindings. */
LibAnimation::LibAnimation()
{
    resource_data = 0;
    resource_is_borrowed = 0;
    playing = 0;
    entries = 0;
    frame = 0;
    longest_channel = 0;
    started = 0;
    unk6d = 0;
    unk6b = 0;
    cached_entry = 0;
    targets_bound = 0;
    primary_binding_owner = 0;
    secondary_binding_owner = 0;
    object_kind |= LIB_OBJECT_KIND_ANIMATION;
}

// TODO: this one only matches at level 3 while the rest of the file is level 4. I think the two key reads
// in the extrapolation went through a helper I haven't worked out yet.
#pragma push
#pragma optimization_level 3

/**
 * @brief Evaluate the track at a key, extrapolating past either end, and cache the value and its change per frame.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A LibVectorCurveTrack::sample(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    FieldVec4B result;

    if (!key_array || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[0].value);
    }

    extrapolate = 0;

    if (key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.cycle_count)
        {
            if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[0].value);
            }

            if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value);
            }
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (state.segment_lower != lower || state.segment_upper != upper)
        {
            state.segment_lower = lower;
            state.segment_upper = upper;
            LibVectorCurveTrackKey* first = lower >= 0 ? static_cast<LibVectorCurveTrackKey*>(key_array) + lower : &single_key;
            s32 last = state.key_count - 1;

            if (upper == last && ((!(key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                                  (key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
            {
                LibVectorCurveTrackKey* entries = static_cast<LibVectorCurveTrackKey*>(key_array);
                LibVectorCurveTrackKey* second = entries + upper;
                curve_segment.set_endpoints(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                            reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&entries[0].value),
                                            reinterpret_cast<const FieldVec4A*>(&entries[0].in_tangent));
            }
            else if (lower < upper)
            {
                LibVectorCurveTrackKey* second = static_cast<LibVectorCurveTrackKey*>(key_array) + upper;
                curve_segment.set_endpoints(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                            reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                            reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
            else
            {
                LibVectorCurveTrackKey* second = static_cast<LibVectorCurveTrackKey*>(key_array) + last;
                curve_segment.set_endpoints(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                            reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                            reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
        }

        result = curve_segment.interpolate(wrapped_key);

        if (state.cycle_count && ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0)))
        {
            FieldVec4B delta = vector_difference(static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value,
                                          static_cast<LibVectorCurveTrackKey*>(key_array)[0].value);
            result += vector_scaled((float)state.cycle_count, delta);
        }
    }
    else
    {
        FieldVec4B slope;

        if (wrapped_key < key)
        {
            slope = vector_scaled(1.0f / (last_entry(this).value.w - key_of(static_cast<LibVectorCurveTrackKey*>(key_array) + (state.key_count - 2))),
                           static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].in_tangent);
            result = vector_sum(static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value, vector_scaled(key - last_entry(this).value.w, slope));
        }
        else
        {
            slope = vector_scaled(1.0f / (key_of(static_cast<LibVectorCurveTrackKey*>(key_array) + 1) - key_of(static_cast<LibVectorCurveTrackKey*>(key_array))),
                           static_cast<LibVectorCurveTrackKey*>(key_array)[0].out_tangent);
            result = vector_sum(static_cast<LibVectorCurveTrackKey*>(key_array)[0].value,
                         vector_scaled(key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w, slope));
        }
    }

    value_rate = vector_scaled(g_inverse_frame_ticks, vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}
#pragma pop

/**
 * @brief Evaluate the track at a key without wrapping or extrapolating, and cache the value and its change per frame.
 * @param key Evaluation key.
 * @return Evaluated vector; the last key's value at or past the last key.
 */
FieldVec4A LibVectorCurveTrack::sample_once(float key)
{
    FieldVec4B result;

    if (!key_array)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.key_count == 1)
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[0].value);
    }

    if (!(key < key_at(state.key_count - 1)))
    {
        state.cycle_count = 1;
        state.search_index = 0;
        return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value);
    }

    state.cycle_count = 0;

    while (state.search_index > 0 && key < key_at(state.search_index))
    {
        state.search_index--;
    }

    if (state.search_index < 0)
    {
        state.search_index = 0;
    }

    while (state.search_index + 1 < state.key_count && !(key < key_at(state.search_index + 1)))
    {
        state.search_index++;
    }

    if (state.search_index >= state.key_count - 1)
    {
        state.search_index = state.key_count - 2;
    }

    if (state.segment_lower != state.search_index)
    {
        state.segment_lower = state.search_index;
        LibVectorCurveTrackKey* first = static_cast<LibVectorCurveTrackKey*>(key_array) + state.search_index;
        LibVectorCurveTrackKey* second = static_cast<LibVectorCurveTrackKey*>(key_array) + (state.search_index + 1);
        curve_segment.set_endpoints(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                    reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                    reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
    }

    result = curve_segment.interpolate(key);
    value_rate = vector_scaled(g_inverse_frame_ticks, vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}

/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A LibVectorTrack::sample(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;

    if (!key_array || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < key_array[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&key_array[0].value);
    }

    if (key < key_array[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&key_array[0].value);
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&key_array[state.key_count - 1].value);
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        LibVectorTrackKey* first = lower >= 0 ? key_array + lower : &single_key;
        sample_history.reset();
        sample_history.push_sample(first->value.w, reinterpret_cast<const FieldVec4A*>(&first->value));
        s32 last = state.key_count - 1;
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < key_array[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < key_array[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            LibVectorTrackKey* entries = key_array;
            LibVectorTrackKey* second = entries + upper_index;
            sample_history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&entries[0].value));
        }
        else if (lower < upper_index)
        {
            LibVectorTrackKey* second = key_array + upper_index;
            sample_history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&second->value));
        }
        else
        {
            LibVectorTrackKey* second = key_array + last;
            sample_history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&key_array[upper_index].value));
        }
    }

    FieldVec4B result = sample_history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
        (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        FieldVec4B delta = vector_difference(key_array[state.key_count - 1].value, key_array[0].value);
        result += vector_scaled((float)state.cycle_count, delta);
    }

    value_rate = vector_scaled(1.0f / g_frame_ticks, vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}

/** @brief Forget the stored samples. */
void LibLinearVectorHistory::reset()
{
    sample_count = 0;
    next_index = 0;
    unk14 = 0;
    unk18 = 0;
}

/** @brief Free the keys. */
LibWordTrackBase::~LibWordTrackBase()
{
    free_keys();
}

/** @brief Reset the keys, counts, modes and cached indices. */
void LibWordTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate key storage.
 * @param count Key count.
 */
void LibWordTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] key_array;
    key_array = new (0) LibWordTrackKey[count];
    state.key_capacity = count;

    if (!key_array)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Set the end mode used before the first key, and note whether either end extends its segment.
 * @param mode LIB_TRACK_END_* mode.
 */
void LibWordTrackBase::set_before_mode(u32 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Set the end mode used after the last key, and note whether either end extends its segment.
 * @param mode LIB_TRACK_END_* mode.
 */
void LibWordTrackBase::set_after_mode(u32 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Return the number of stored keys.
 * @return Key count.
 */
s16 LibWordTrackBase::get_key_count() const
{
    return state.key_count;
}

/**
 * @brief Return the number of keys the storage can hold.
 * @return Key capacity.
 */
s16 LibWordTrackBase::get_key_capacity()
{
    return state.key_capacity;
}

/**
 * @brief Return the last sampled value; the base has none.
 * @return Zero.
 */
u32 LibWordTrackBase::get_last_value()
{
    return 0;
}

/**
 * @brief Evaluate the track.
 * @param key Key position.
 * @param output Receives the word.
 */
void LibWordTrackBase::evaluate(float key, void* output)
{
    *(u32*)output = sample(key);
}

/**
 * @brief Return the key storage.
 * @return Key array, or null.
 */
void* LibWordTrackBase::get_keys()
{
    return key_array;
}

/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibWordTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}

/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibVectorCurveTrackBase::update_cycle_count(float key)
{
    float first = static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorCurveTrackKey* last_entry = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorCurveTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float LibVectorTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorTrackKey* last_entry = key_array + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a key, starting from the cached search index.
 * @param key Key to place.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledFloatTrack* float_track_pool_allocate(LibTrackPool<LibPooledFloatTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledVectorTrack* vector_track_pool_allocate(LibTrackPool<LibPooledVectorTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledSlerpQuaternionTrack* slerp_quaternion_track_pool_allocate(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledFloatCurveTrack* float_curve_track_pool_allocate(LibTrackPool<LibPooledFloatCurveTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledVectorCurveTrack* vector_curve_track_pool_allocate(LibTrackPool<LibPooledVectorCurveTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledFloatQuaternionTrack* float_quaternion_track_pool_allocate(LibTrackPool<LibPooledFloatQuaternionTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledQuaternionCurveTrack* quaternion_curve_track_pool_allocate(LibTrackPool<LibPooledQuaternionCurveTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledQuaternionTrack* quaternion_track_pool_allocate(LibTrackPool<LibPooledQuaternionTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibWordTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    float first = key_array[0].key;
    float span = key_array[last_index].key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Return the value of the key at a position.
 * @param key Key position.
 * @return Key value, or zero when no key is there.
 */
u32 LibWordTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibWordTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0;
}

/**
 * @brief Return the last key minus the first, or zero below two keys.
 * @return Key span.
 */
float LibWordTrackBase::get_key_span() const
{
    s32 last_index;
    LibWordTrackKey* last_entry;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last_entry = key_array + last_index;
    return last_entry->key - key_array[0].key;
}

/**
 * @brief Test whether a key is stored exactly.
 * @param key Key to find.
 * @return One when a key equals it, otherwise zero.
 */
s32 LibWordTrackBase::has_key(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == key_array[index].key)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Store the single key used before key storage exists.
 * @param value Key value.
 * @param key Key position.
 */
void LibWordTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(value, key);
}

/**
 * @brief Store the single key; the base ignores it.
 * @param value Key value.
 * @param key Key position.
 */
void LibWordTrackBase::on_set_single_key(const void* value, float key)
{
}

/**
 * @brief Insert a key before an index.
 * @param index Key index.
 * @param key Key position.
 * @param value Key value.
 * @return Nonzero when the key was stored.
 */
s32 LibWordTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, value);
}

/**
 * @brief Insert a key; the base ignores it.
 * @param index Key index.
 * @param key Key position.
 * @param value Key value.
 * @return Zero.
 */
s32 LibWordTrackBase::on_insert_key(s32 index, float key, const void* value)
{
    return 0;
}

/**
 * @brief Replace an indexed key.
 * @param index Key index.
 * @param key Key position.
 * @param value Key value.
 * @return Nonzero when the key was stored.
 */
bool LibWordTrackBase::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_replace_key(index, key, value);
}

/**
 * @brief Replace a key; the base ignores it.
 * @param index Key index.
 * @param key Key position.
 * @param value Key value.
 * @return Zero.
 */
bool LibWordTrackBase::on_replace_key(s32 index, float key, const void* value)
{
    return 0;
}

/**
 * @brief Append a key.
 * @param value Key value.
 * @param in_tangent Optional incoming tangent.
 * @param out_tangent Optional outgoing tangent.
 * @param key Key position.
 * @return Nonzero when the key was stored.
 */
bool LibWordTrackBase::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return on_append_key(value, in_tangent, out_tangent, key);
}

/**
 * @brief Append a key; the base ignores it.
 * @param value Key value.
 * @param in_tangent Incoming tangent.
 * @param out_tangent Outgoing tangent.
 * @param key Key position.
 * @return Zero.
 */
bool LibWordTrackBase::on_append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return 0;
}

/**
 * @brief Use external key storage and cache its key span.
 * @param count Key count.
 * @param keys External keys.
 */
void LibWordTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    state.external_keys = 1;
    key_array = (LibWordTrackKey*)keys;
    state.key_capacity = count;
    state.key_count = count;
    state.span = key_array[last_index].key - key_array[0].key;
}

/** @brief Start with internal key storage and reset the state. */
LibWordTrackBase::LibWordTrackBase()
{
    state.pooled = false;
    reset_state();
}

/**
 * @brief Store the single key and evaluate it before the first array key.
 * @param value Key value.
 * @param key Key position.
 */
void LibWordKeyTrack::on_set_single_key(const void* value, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *(const u32*)value;
    single_key.key = key;
}

/**
 * @brief Read an indexed key.
 * @param index Key index, checked against the capacity.
 * @param key Optionally receives the key position.
 * @param value Optionally receives the key value.
 * @return One when the key is available, otherwise zero.
 */
s32 LibWordKeyTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key != 0)
    {
        *key = key_array[index].key;
    }

    if (value != 0)
    {
        *(u32*)value = key_array[index].value;
    }

    return 1;
}

/**
 * @brief Insert a key before an index and shift the following keys.
 * @param index Key index below the key count.
 * @param key Key position.
 * @param value Key value.
 * @return One when inserted, or zero when storage is absent, full, or the index is too large.
 */
s32 LibWordKeyTrack::on_insert_key(s32 index, float key, const void* value)
{
    s32 cursor;

    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_count)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    for (cursor = state.key_count; cursor > index; cursor--)
    {
        LibWordTrackKey* destination = &key_array[cursor];
        LibWordTrackKey* source = &key_array[cursor - 1];
        destination->key = source->key;
        destination->value = source->value;
    }

    key_array[index].value = *(const u32*)value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

/**
 * @brief Replace an indexed key and update the span when it is the last key.
 * @param index Key index, checked against the capacity.
 * @param key Key position.
 * @param value Key value.
 * @return One when stored, or zero when storage is absent or the index is too large.
 */
bool LibWordKeyTrack::on_replace_key(s32 index, float key, const void* value)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *(const u32*)value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

/**
 * @brief Append a key and update the key span.
 * @param value Key value.
 * @param in_tangent Unused incoming tangent.
 * @param out_tangent Unused outgoing tangent.
 * @param key Key position.
 * @return One when appended, or zero when storage is absent or full.
 */
bool LibWordKeyTrack::on_append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *(const u32*)value;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

/** @brief Clear the last sampled value, then reset the key state. */
void LibVectorCurveTrack::reset_state()
{
    last_value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    LibVectorCurveTrackBase::reset_state();
}

/** @brief Clear the last sampled value, then reset the key state. */
void LibVectorTrack::reset_state()
{
    last_value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    LibVectorTrackBase::reset_state();
}

/**
 * @brief Reset 48-byte record storage, counts, packed controls, and cached indices.
 */
void LibVectorCurveTrackBase::reset_state()
{
    static_cast<LibVectorCurveTrackKey*>(key_array) = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/** @brief Reset the keys, counts, modes and cached indices. */
void LibVectorTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Multiply two quaternions.
 * @param first Left factor.
 * @param second Right factor.
 * @return first * second.
 */
static inline FieldVec4B quaternion_product(const FieldVec4B& first, const FieldVec4B& second)
{
    FieldVec4B result;
    result.x = first.w * second.x + second.w * first.x + first.y * second.z - first.z * second.y;
    result.y = first.w * second.y + second.w * first.y + first.z * second.x - first.x * second.z;
    result.z = first.w * second.z + second.w * first.z + first.x * second.y - first.y * second.x;
    result.w = first.w * second.w - first.x * second.x - first.y * second.y - first.z * second.z;
    return result;
}

/**
 * @brief Add the channel pose to the changes kept at the last update and renormalize the rotation change.
 * @param object Animation target.
 */
void func_004C2CD0(LibAnimationTarget* object)
{
    object->translation_delta += object->channel_translation;
    object->scale_delta += object->channel_scale;
    object->orientation_delta = quaternion_product(object->channel_rotation, object->orientation_delta);
    lib_normalize_quaternion(&object->orientation_delta);
}

/** @brief Start with identity deltas and channels and no channel flags. */
LibAnimationTarget::LibAnimationTarget()
{
    translation_delta = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    orientation_delta = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    scale_delta = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    channel_translation = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    channel_rotation = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    channel_scale = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    has_translation = 0;
    has_orientation = 0;
    has_scale = 0;
}

/** @brief Destroy the target. */
LibAnimationTarget::~LibAnimationTarget()
{
}

/**
 * @brief Copy the position and keep its change from the previous position.
 * @param value New position.
 */
void LibAnimationTarget::copy_translation(const LibVector4* value)
{
    LibVector4* previous = &translation;

    if (has_translation)
    {
        translation_delta.x = value->x - previous->x;
        translation_delta.y = value->y - previous->y;
        translation_delta.z = value->z - previous->z;
    }
    else
    {
        has_translation = 1;
    }

    transform_dirty = 1;
    copy_vector(&translation, value);
}

/**
 * @brief Copy the position and keep its change from the previous position.
 * @param value New position.
 */
void LibAnimationTarget::set_translation_vector(const LibVector4* value)
{
    LibVector4* previous = &translation;

    if (has_translation)
    {
        translation_delta.x = value->x - previous->x;
        translation_delta.y = value->y - previous->y;
        translation_delta.z = value->z - previous->z;
    }
    else
    {
        has_translation = 1;
    }

    transform_dirty = 1;
    copy_vector(&translation, value);
}

/**
 * @brief Set the position, w of one, and keep its change from the previous position.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
void LibAnimationTarget::set_translation(float x, float y, float z)
{
    LibVector4* previous = &translation;

    if (has_translation)
    {
        translation_delta.x = x - previous->x;
        translation_delta.y = y - previous->y;
        translation_delta.z = z - previous->z;
    }
    else
    {
        has_translation = 1;
    }

    transform_dirty = 1;
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
}

/**
 * @brief Copy the rotation and keep the rotation from the previous one.
 * @param value New rotation quaternion.
 */
void LibAnimationTarget::copy_orientation(const LibVector4* value)
{
    LibVector4* previous = &orientation;

    if (has_orientation)
    {
        orientation_delta = quaternion_product(lib_quaternion_inverse(*reinterpret_cast<const FieldVec4B*>(previous)),
                                               *reinterpret_cast<const FieldVec4B*>(value));
    }
    else
    {
        has_orientation = 1;
    }

    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Copy the rotation and keep the rotation from the previous one.
 * @param value New rotation quaternion.
 */
void LibAnimationTarget::set_orientation(const LibVector4* value)
{
    LibVector4* previous = &orientation;

    if (has_orientation)
    {
        orientation_delta = quaternion_product(lib_quaternion_inverse(*reinterpret_cast<const FieldVec4B*>(previous)),
                                               *reinterpret_cast<const FieldVec4B*>(value));
    }
    else
    {
        has_orientation = 1;
    }

    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Set the rotation and keep the rotation from the previous one.
 * @param x First quaternion component.
 * @param y Second quaternion component.
 * @param z Third quaternion component.
 * @param w Fourth quaternion component.
 */
void LibAnimationTarget::set_orientation_components(float x, float y, float z, float w)
{
    LibVector4* previous = &orientation;

    if (has_orientation)
    {
        orientation_delta = quaternion_product(lib_quaternion_inverse(*reinterpret_cast<const FieldVec4B*>(previous)), FieldVec4B(x, y, z, w));
    }
    else
    {
        has_orientation = 1;
    }

    transform_dirty = 1;
    orientation.x = x;
    orientation.y = y;
    orientation.z = z;
    orientation.w = w;
}

/**
 * @brief Copy the scale and keep its change from the previous scale.
 * @param value New scale.
 */
void LibAnimationTarget::copy_scale(const LibVector4* value)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = value->x - previous->x;
        scale_delta.y = value->y - previous->y;
        scale_delta.z = value->z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    copy_vector(&scale, value);
}

/**
 * @brief Copy the scale and keep its change from the previous scale.
 * @param value New scale.
 */
void LibAnimationTarget::set_scale_vector(const LibVector4* value)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = value->x - previous->x;
        scale_delta.y = value->y - previous->y;
        scale_delta.z = value->z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    copy_vector(&scale, value);
}

/**
 * @brief Set the scale's xyz and keep its change from the previous scale.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
void LibAnimationTarget::set_scale(float x, float y, float z)
{
    LibVector4* previous = &scale;

    if (has_scale)
    {
        scale_delta.x = x - previous->x;
        scale_delta.y = y - previous->y;
        scale_delta.z = z - previous->z;
    }
    else
    {
        has_scale = 1;
    }

    transform_dirty = 1;
    scale.x = x;
    scale.y = y;
    scale.z = z;
}

/**
 * @brief Dot product of the x, y and z components.
 * @param first First vector.
 * @param second Second vector.
 * @return Dot product.
 */
static inline float lib_dot3(const LibVector4* first, const FieldVec4B* second)
{
    return first->x * second->x + first->y * second->y + first->z * second->z;
}

/**
 * @brief Cross product of the x, y and z components; w is left alone.
 * @param output Receives first cross second.
 * @param first First vector.
 * @param second Second vector.
 */
static inline void lib_cross3(LibVector4* output, const FieldVec4B* first, const LibVector4* second)
{
    output->x = first->y * second->z - first->z * second->y;
    output->y = first->z * second->x - first->x * second->z;
    output->z = first->x * second->y - first->y * second->x;
}

/**
 * @brief Build the rotation that turns a record's aim axis towards its target, seen from an origin in a matrix's
 * space, then rolls it about that axis.
 * @param record Record with the aim settings, roll angle and target transform.
 * @param key Unused; the animation passes its frame.
 * @param matrix Matrix whose inverse takes the target's position into the origin's space.
 * @param origin Position the axis turns from.
 * @return Quaternion roll, then flip, then turn; the identity when the axis already points at the target.
 */
extern "C" FieldVec4B func_004C3590(LibAimRecord* record, float key, const LibMatrix44Value* matrix, const FieldVec4B* origin)
{
    LibVector4 axis_angle;
    axis_angle.x = 0.0f;
    axis_angle.y = 0.0f;
    axis_angle.z = 0.0f;
    axis_angle.w = 0.0f;
    s32 axis = record->settings->axis;
    axis_angle.w = 1.0f;
    LibVector4 flip;
    flip.x = 0.0f;
    flip.y = 0.0f;
    flip.z = 0.0f;
    flip.w = 0.0f;
    float sign = 1.0f;

    if (record->settings->positive == 0)
    {
        sign = -1.0f;
    }

    float offset = 0.0f;

    switch (axis)
    {
    case 0:
        axis_angle.x = sign;

        if (sign < 0.0f)
        {
            axis_angle.x = 1.0f;
            flip.y = 1.0f;
            flip.w = PI;
        }

        offset = -PI / 2;
        break;

    case 1:
        axis_angle.y = sign;
        break;

    case 2:
        axis_angle.z = sign;

        if (sign < 0.0f)
        {
            axis_angle.z = 1.0f;
            flip.x = 1.0f;
            flip.w = PI;
        }

        break;
    }

    LibMatrix44Value inverse = func_004CF0B0(*matrix);
    LibTransform* target = record->target;

    if (!target->matrix_ready)
    {
        target->update_transform_matrix();
    }

    target = record->target;
    FieldVec4B direction;
    direction.x = target->transform.m[0][3];
    direction.y = target->transform.m[1][3];
    direction.z = target->transform.m[2][3];
    direction.w = 1.0f;
    direction = func_004CF6C0(inverse, reinterpret_cast<const FieldVec4A&>(direction));
    direction -= *origin;
    lib_normalize_vector3(&direction.x);
    float dot = lib_dot3(&axis_angle, &direction);

    if (dot < 0.9999999f)
    {
        LibVector4 turn;
        lib_cross3(&turn, &direction, &axis_angle);
        turn.w = 1.0f;
        lib_normalize_vector3(&turn.x);
        turn.w = func_00141F48(dot);
        FieldVec4B turn_rotation;
        FieldVec4B roll_rotation;
        FieldVec4B flip_rotation;
        lib_quaternion_from_axis_angle(&turn_rotation, &turn);
        lib_quaternion_from_axis_angle(&flip_rotation, &flip);
        axis_angle.w = record->roll + offset;
        lib_quaternion_from_axis_angle(&roll_rotation, &axis_angle);
        return multiply_rotations(multiply_rotations(roll_rotation, flip_rotation), turn_rotation);
    }

    return FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
}

/** @brief Construct the track with both trailing words cleared. */
LibClass1783C0::LibClass1783C0()
{
    unk24 = 0;
    unk28 = 0;
}

/** @brief Destroy the track. */
LibClass1783C0::~LibClass1783C0()
{
}

s32 func_004C3AC0(void* object)
{
    return 0;
}

s32 func_004C3AD0(void* object)
{
    return 0;
}

void func_004C3AE0(void* object)
{
}

void func_004C3AF0(void* object)
{
}

/** @brief Free the keys. */
LibClass1784E0::~LibClass1784E0()
{
    free_keys();
}

/** @brief Reset the keys, counts, modes and cached indices. */
void LibClass1784E0::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate key storage.
 * @param count Key count.
 */
void LibClass1784E0::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] key_array;
    key_array = new (0) LibWordTrackKey[count];
    state.key_capacity = count;

    if (!key_array)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Set the end mode used before the first key, and note whether either end extends its segment.
 * @param mode LIB_TRACK_END_* mode.
 */
void LibClass1784E0::set_before_mode(u32 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Set the end mode used after the last key, and note whether either end extends its segment.
 * @param mode LIB_TRACK_END_* mode.
 */
void LibClass1784E0::set_after_mode(u32 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Return the number of stored keys.
 * @return Key count.
 */
s16 LibClass1784E0::get_key_count() const
{
    return state.key_count;
}

/**
 * @brief Return the number of keys the storage can hold.
 * @return Key capacity.
 */
s16 LibClass1784E0::get_key_capacity()
{
    return state.key_capacity;
}

/**
 * @brief Return the last sampled value; the base has none.
 * @return Zero.
 */
u32 LibClass1784E0::get_last_value()
{
    return 0;
}

/**
 * @brief Evaluate the track.
 * @param key Key position.
 * @param output Receives the word.
 */
void LibClass1784E0::evaluate(float key, void* output)
{
    *(u32*)output = sample(key);
}

/**
 * @brief Return the key storage.
 * @return Key array, or null.
 */
void* LibClass1784E0::get_keys()
{
    return key_array;
}

/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibClass1784E0::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibClass1784E0::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    float first = key_array[0].key;
    float span = key_array[last_index].key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Return the value of the key at a position.
 * @param key Key position.
 * @return Key value, or zero when no key is there.
 */
u32 LibClass1784E0::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibWordTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0;
}

/**
 * @brief Return the last key minus the first, or zero below two keys.
 * @return Key span.
 */
float LibClass1784E0::get_key_span() const
{
    s32 last_index;
    LibWordTrackKey* last_entry;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last_entry = key_array + last_index;
    return last_entry->key - key_array[0].key;
}

/**
 * @brief Test whether a key is stored exactly.
 * @param key Key to find.
 * @return One when a key equals it, otherwise zero.
 */
s32 LibClass1784E0::has_key(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == key_array[index].key)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Store the single key used before key storage exists.
 * @param value Key value.
 * @param key Key position.
 */
void LibClass1784E0::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(value, key);
}

/**
 * @brief Store the single key; the base ignores it.
 * @param value Key value.
 * @param key Key position.
 */
void LibClass1784E0::on_set_single_key(const void* value, float key)
{
}

/**
 * @brief Insert a key before an index.
 * @param index Key index.
 * @param key Key position.
 * @param value Key value.
 * @return Nonzero when the key was stored.
 */
s32 LibClass1784E0::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, value);
}

/**
 * @brief Insert a key; the base ignores it.
 * @param index Key index.
 * @param key Key position.
 * @param value Key value.
 * @return Zero.
 */
s32 LibClass1784E0::on_insert_key(s32 index, float key, const void* value)
{
    return 0;
}

/**
 * @brief Replace an indexed key.
 * @param index Key index.
 * @param key Key position.
 * @param value Key value.
 * @return Nonzero when the key was stored.
 */
bool LibClass1784E0::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_replace_key(index, key, value);
}

/**
 * @brief Replace a key; the base ignores it.
 * @param index Key index.
 * @param key Key position.
 * @param value Key value.
 * @return Zero.
 */
bool LibClass1784E0::on_replace_key(s32 index, float key, const void* value)
{
    return 0;
}

/**
 * @brief Append a key.
 * @param value Key value.
 * @param in_tangent Optional incoming tangent.
 * @param out_tangent Optional outgoing tangent.
 * @param key Key position.
 * @return Nonzero when the key was stored.
 */
bool LibClass1784E0::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return on_append_key(value, in_tangent, out_tangent, key);
}

/**
 * @brief Append a key; the base ignores it.
 * @param value Key value.
 * @param in_tangent Incoming tangent.
 * @param out_tangent Outgoing tangent.
 * @param key Key position.
 * @return Zero.
 */
bool LibClass1784E0::on_append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return 0;
}

/**
 * @brief Use external key storage and cache its key span.
 * @param count Key count.
 * @param keys External keys.
 */
void LibClass1784E0::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    state.external_keys = 1;
    key_array = (LibWordTrackKey*)keys;
    state.key_capacity = count;
    state.key_count = count;
    state.span = key_array[last_index].key - key_array[0].key;
}

/** @brief Start with internal key storage and reset the state. */
LibClass1784E0::LibClass1784E0()
{
    state.pooled = false;
    reset_state();
}

/**
 * @brief Store the single key and evaluate it before the first array key.
 * @param value Key value.
 * @param key Key position.
 */
void LibClass178450::on_set_single_key(const void* value, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *(const u32*)value;
    single_key.key = key;
}

/**
 * @brief Read an indexed key.
 * @param index Key index, checked against the capacity.
 * @param key Optionally receives the key position.
 * @param value Optionally receives the key value.
 * @return One when the key is available, otherwise zero.
 */
s32 LibClass178450::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key != 0)
    {
        *key = key_array[index].key;
    }

    if (value != 0)
    {
        *(u32*)value = key_array[index].value;
    }

    return 1;
}

/**
 * @brief Insert a key before an index and shift the following keys.
 * @param index Key index below the key count.
 * @param key Key position.
 * @param value Key value.
 * @return One when inserted, or zero when storage is absent, full, or the index is too large.
 */
s32 LibClass178450::on_insert_key(s32 index, float key, const void* value)
{
    s32 cursor;

    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_count)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    for (cursor = state.key_count; cursor > index; cursor--)
    {
        LibWordTrackKey* destination = &key_array[cursor];
        LibWordTrackKey* source = &key_array[cursor - 1];
        destination->key = source->key;
        destination->value = source->value;
    }

    key_array[index].value = *(const u32*)value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

/**
 * @brief Replace an indexed key and update the span when it is the last key.
 * @param index Key index, checked against the capacity.
 * @param key Key position.
 * @param value Key value.
 * @return One when stored, or zero when storage is absent or the index is too large.
 */
bool LibClass178450::on_replace_key(s32 index, float key, const void* value)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *(const u32*)value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

/**
 * @brief Append a key and update the key span.
 * @param value Key value.
 * @param in_tangent Unused incoming tangent.
 * @param out_tangent Unused outgoing tangent.
 * @param key Key position.
 * @return One when appended, or zero when storage is absent or full.
 */
bool LibClass178450::on_append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *(const u32*)value;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

/** @brief Destroy the track. */
LibWordTrack::~LibWordTrack()
{
}

/**
 * @brief Return the last key's value.
 * @return Last key value.
 */
u32 LibWordTrack::get_last_value()
{
    return key_array[state.key_count - 1].value;
}

/**
 * @brief Word tracks have no end delta; leave the output alone.
 * @param output Unused.
 */
void LibWordTrack::get_end_delta(void* output) const
{
}

/**
 * @brief Word tracks have no value rate; leave the output alone.
 * @param output Unused.
 */
void LibWordTrack::get_value_rate(void* output) const
{
}

/**
 * @brief Return the value of the key at or before a position, without interpolating.
 * @param key Evaluation key.
 * @return Key value, or zero when the track has no keys.
 */
u32 LibWordTrack::sample(float key)
{
    s32 lower;
    s32 upper;

    if (!state.key_count)
    {
        return 0;
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1)
    {
        return key_array[0].value;
    }

    float wrapped_key = update_cycle_count(key);

    if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
    {
        return key_array[0].value;
    }

    if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
    {
        return key_array[state.key_count - 1].value;
    }

    find_surrounding_keys(wrapped_key, &lower, &upper);
    return key_array[lower].value;
}

/**
 * @brief Find the keys around a position, starting from the cached search index.
 * @param key Key position.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibWordTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/**
 * @brief Wrap a key across the span and store its signed cycle count.
 * @param key Key position.
 * @return Wrapped key, reflected on odd ping-pong cycles.
 */
float LibWordTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibWordTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}
