#ifndef SO3_OVERLAYS_1067_00_ANIMATION_CHANNELS_H
#define SO3_OVERLAYS_1067_00_ANIMATION_CHANNELS_H

#include "types.h"
#include "overlays/lib/tracks.h"

struct LibAnimation;
class LibTrackRoot;

/** Saved 12-byte animation entry descriptor used while its channel is replaced. */
struct FieldSavedChannelEntry
{
    s32 index;
    s16 type;
    u8 kind;
    u8 flags;
    LibTrackRoot* channel;
};

/**
 * Blend from a FieldMotionList's previous animation, with vtable D_150320 in main data: it swaps the new animation's
 * type-6 channels for pooled one-key slerp tracks and saves the originals so it can put them back.
 */
class FieldMotionBlend
{
public:
    LibAnimation* animation;
    FieldSavedChannelEntry* saved_entries;
    s32 saved_count;

    /**
     * @brief Save animation entries and substitute channels from the shared pool.
     * @param animation Animation object.
     * @param owner Owner argument; unused.
     * @param duration Duration argument; unused.
     */
#ifdef SO3_BATTLE_3253
    FieldMotionBlend(LibAnimation* animation, float duration, void* owner);
#else
    FieldMotionBlend(LibAnimation* animation, void* owner, float duration);
#endif

    /** @brief Restore the saved entries, then destroy the object. */
    virtual ~FieldMotionBlend();

#ifdef SO3_FIELD_1070
    /**
     * @brief Release the replacement channels, then delete the saved entry array.
     * @param animation Animation being released: the saved entries go back into it when it's the blend's own; otherwise
     * the saved channels are released too.
     */
    void restore_saved_entries(LibAnimation* animation);
#else
    /** @brief Release replacement channels, restore the saved animation entries, then delete the saved entry array. */
    void restore_saved_entries();
#endif
};

/** Shared animation channel pool. */
extern LibTrackPool<LibPooledSlerpQuaternionTrack>* g_slerp_quaternion_track_pool;

/**
 * @brief Acquire and reset the next available channel in the pool.
 * @param pool Channel pool.
 * @return Acquired channel, or null when none is available.
 */
LibPooledSlerpQuaternionTrack* allocate_pooled_channel(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool);

#endif
