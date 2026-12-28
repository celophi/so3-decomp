#include "include_asm.h"
#include "overlays/1067-00/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/tracks.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_support_auto_complement_cpp_name[];
extern const char g_controllerpool_h_name[];

/**
 * @brief Put the rotation curves back, or free them when another animation is playing.
 * @param playing Animation that is playing.
 */
void FieldMotionBlend::restore_saved_entries(LibAnimation* playing)
{
    FieldSavedChannelEntry* entry = saved_entries;

    if (entry)
    {
        if (playing == animation)
        {
            for (s32 i = 0; i < saved_count; i++, entry++)
            {
                LibTrackRoot* channel = lib_animation_channel_at(animation, entry->index, 0);

                if (channel)
                {
                    release_slerp_track(channel);
                }

                lib_animation_set_entry_channel(animation, entry->index, entry->channel, entry->kind, entry->type, entry->flags);
            }
        }
        else
        {
            for (s32 i = 0; i < saved_count; i++, entry++)
            {
                // A bug in this build: these are rotation curves, and their keys belong to the animation file.
                release_slerp_track(entry->channel);
            }
        }

        delete[] saved_entries;
        saved_entries = 0;
    }
}

/** @brief Destroy the blend; its owner restores the curves first. */
FieldMotionBlend::~FieldMotionBlend()
{
}

/**
 * @brief Swap the animation's rotation curves for slerp tracks.
 * @param animation Animation to blend into.
 * @param duration Unused.
 * @param model Unused.
 */
FieldMotionBlend::FieldMotionBlend(LibAnimation* animation, float duration, void* model)
{
    this->animation = animation;
    saved_entries = 0;
    FieldSavedChannelEntry* scratch = new (12, g_support_auto_complement_cpp_name) FieldSavedChannelEntry[MAX_SAVED_CHANNELS];
    FieldSavedChannelEntry* saved = scratch;
    s32 count = 0;
    s32 entry_count = animation->entry_count;

    for (s32 index = 0; index < entry_count; index++)
    {
        LibTrackRoot* curve = lib_animation_channel_at(animation, index, 0);
        LibPooledSlerpQuaternionTrack* replacement;
        LibAnimationEntry14* entry = animation->cached_entry;

        if (entry && entry->type == LIB_ANIMATION_TYPE_ROTATION_CURVE)
        {
            saved->save(index, entry, curve);
            replacement = slerp_quaternion_track_pool_allocate(g_slerp_quaternion_track_pool);
            set_first_pose(replacement, curve);
            lib_animation_set_entry_channel(animation, index, replacement, LIB_ANIMATION_KIND_ROTATION, LIB_ANIMATION_TYPE_SLERP, entry->flags);
            saved++;
            count++;
        }
    }

    saved_count = count;

    if (count > 0)
    {
        void* heap = resident_exchange_allocation_heap(0);
        u32 size = count * sizeof(FieldSavedChannelEntry);
        saved_entries = new (43, g_support_auto_complement_cpp_name) FieldSavedChannelEntry[count];
        resident_exchange_allocation_heap(heap);

        if (saved_entries)
        {
            memcpy(saved_entries, scratch, size);
        }
    }

    operator delete(scratch);
}

/** @brief Delete the keys unless someone else owns them. */
void FieldSlerpQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldSlerpQuaternionKey*>(keys);
    }

    keys = 0;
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

    return pool->allocate(g_controllerpool_h_name);
}

/** @brief Forget the keys, and repeat past both ends. */
void FieldSlerpQuaternionTrackBase::reset()
{
    keys = 0;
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
