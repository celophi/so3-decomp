#include "overlays/3253-00/characters/support_auto_complement.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/1067-00/animation_channels.h"
#include "overlays/3253-00/characters/debug_reports.h"

#define MAX_SAVED_CHANNELS 1024

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledSlerpQuaternionTrack* slerp_quaternion_track_pool_allocate(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool);

/**
 * @brief Save type-6 animation entries and replace their channels with pooled channels.
 * @param animation Animation whose entries are updated.
 * @param duration Duration argument; unused.
 * @param owner Owner argument; unused.
 */
FieldMotionBlend::FieldMotionBlend(LibAnimation* animation, float duration, void* owner)
{
    this->animation = animation;
    saved_entries = 0;
    FieldSavedChannelEntry* temporary = new (12, D_3E1C00) FieldSavedChannelEntry[MAX_SAVED_CHANNELS];
    FieldSavedChannelEntry* saved = temporary;
    s32 count = 0;
    s32 total = animation->entry_count;

    for (s32 index = 0; index < total; index++)
    {
        LibTrackRoot* original = lib_animation_channel_at(animation, index, 0);
        LibTrackRoot* replacement;
        LibAnimationEntry14* entry = animation->cached_entry;

        if (entry && entry->type == 6)
        {
            saved->index = index;
            saved->type = entry->type;
            saved->kind = entry->kind;
            saved->flags = entry->flags;
            saved->channel = original;
            replacement = slerp_quaternion_track_pool_allocate(g_slerp_quaternion_track_pool);
            replacement->allocate_keys(1);
            LibVector4 value;
            original->evaluate(0.0f, &value);
            replacement->append_key(&value, 0, 0, 0.0f);
            lib_animation_set_entry_channel(animation, index, replacement, LIB_ANIMATION_KIND_ROTATION, 4, entry->flags);
            saved++;
            count++;
        }
    }

    saved_count = count;

    if (count > 0)
    {
        void* heap = resident_exchange_allocation_heap(0);
        u32 size = count * sizeof(FieldSavedChannelEntry);
        saved_entries = new (43, D_3E1C00) FieldSavedChannelEntry[count];
        resident_exchange_allocation_heap(heap);

        if (saved_entries)
        {
            memcpy(saved_entries, temporary, size);
        }
    }

    operator delete(temporary);
}

/**
 * @brief Return a section of a motion.
 * @param self Motion to read.
 * @param index Section number.
 * @return Section, or 0 if there is none.
 */
s32 get_motion_section(BattleBodyPart* self, s32 index)
{
    if (index >= self->section_count || index < 0)
    {
        return 0;
    }

    return self->sections + index * 8;
}
