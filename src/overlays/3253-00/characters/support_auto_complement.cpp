#include "overlays/3454-00/battle_motion.h"
#include "overlays/1067-00/SupportAutoComplement.h"
#include "overlays/3253-00/characters/debug_reports.h"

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
        saved_entries = new (43, g_support_auto_complement_cpp_name) FieldSavedChannelEntry[count];
        resident_exchange_allocation_heap(heap);

        if (saved_entries)
        {
            memcpy(saved_entries, scratch, count * sizeof(FieldSavedChannelEntry));
        }
    }

    // An array, but the game frees it with plain delete
    delete scratch;
}

/**
 * @brief Return a section of the motion.
 * @param index Section number.
 * @return Section, or null if there is none.
 */
BattleMotionSection* BattleMotion::get_motion_section(s32 index)
{
    if (index >= section_count || index < 0)
    {
        return 0;
    }

    return &sections[index];
}
