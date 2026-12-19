#include "include_asm.h"
#include "overlays/1067-00/animation_channels.h"
#include "overlays/1067-00/curve_tracks.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/tracks.h"

/** @brief Release the replacement channels, restore the saved animation entries, then delete the saved entry array. */
void FieldMotionBlend::restore_saved_entries()
{
    FieldSavedChannelEntry* entry = saved_entries;

    if (entry)
    {
        for (s32 i = 0; i < saved_count; i++, entry++)
        {
            LibClass173180* channel = lib_animation_channel_at(animation, entry->index, 0);

            if (channel)
            {
                free_channel_keys(channel);
                channel->release();
            }

            lib_animation_set_entry_channel(animation, entry->index, entry->channel, entry->kind, entry->type, entry->flags);
        }

        delete[] saved_entries;
        saved_entries = 0;
    }
}

/** @brief Restore the saved entries, then destroy the object. */
FieldMotionBlend::~FieldMotionBlend()
{
    restore_saved_entries();
}

enum
{
    MAX_SAVED_CHANNELS = 1024
};

/**
 * @brief Save type-6 animation entries and replace their channels with pooled channels.
 * @param animation Animation whose entries are updated.
 * @param owner Owner argument; unused.
 * @param duration Duration argument; unused.
 */
FieldMotionBlend::FieldMotionBlend(LibAnimation* animation, void* owner, float duration)
{
    this->animation = animation;
    saved_entries = 0;
    FieldSavedChannelEntry* temporary = new(0) FieldSavedChannelEntry[MAX_SAVED_CHANNELS];
    FieldSavedChannelEntry* saved = temporary;
    s32 count = 0;
    s32 total = animation->entry_count;

    for (s32 index = 0; index < total; index++)
    {
        LibClass173180* original = lib_animation_channel_at(animation, index, 0);
        LibClass173180* replacement;
        LibAnimationEntry14* entry = animation->cached_entry;

        if (entry && entry->type == 6)
        {
            saved->index = index;
            saved->type = entry->type;
            saved->kind = entry->kind;
            saved->flags = entry->flags;
            saved->channel = original;
            replacement = allocate_pooled_channel(g_slerp_quaternion_track_pool);
            replacement->allocate_keys(original->get_key_capacity() + 1);
            LibVector4 value;
            original->evaluate(0.0f, &value);
            replacement->append_key(&value, 0, 0, 0.0f);
            lib_animation_set_entry_channel(animation, index, replacement, LIB_ANIMATION_KIND_ROTATION, 4, entry->flags);
            count++;
            saved++;

            if (count >= MAX_SAVED_CHANNELS)
            {
                break;
            }
        }
    }

    saved_count = count;

    if (count > 0)
    {
        void* heap = resident_exchange_allocation_heap(0);
        u32 size = count * sizeof(FieldSavedChannelEntry);
        saved_entries = new(0) FieldSavedChannelEntry[count];
        resident_exchange_allocation_heap(heap);

        if (saved_entries)
        {
            memcpy_guess(saved_entries, temporary, size);
        }
    }

    operator delete(temporary);
}

s16 FieldHalfword3A::field_quaternion_track_get_key_capacity() const
{
    return unk3a;
}

/**
 * @brief Release the vector channel's owned entry array and clear its array pointer.
 * @param channel Vector channel whose entry array is released.
 */
void free_channel_keys(LibClass173180* channel)
{
    LibSlerpQuaternionTrackBase* vector = static_cast<LibSlerpQuaternionTrackBase*>(channel);

    if (!vector->state.external_keys)
    {
        delete[] vector->key_array;
    }

    vector->key_array = 0;
}

/**
 * @brief Acquire and reset the next available channel in the pool.
 * @param pool Channel pool; may be null.
 * @return Acquired channel, or null when there is no pool or none is available.
 */
LibPooledSlerpQuaternionTrack* allocate_pooled_channel(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

void field_quaternion_track_reset(LibSlerpQuaternionTrackBase* object)
{
    object->key_array = 0;
    object->state.before_mode = LIB_TRACK_END_CYCLE;
    object->state.after_mode = LIB_TRACK_END_CYCLE;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}
