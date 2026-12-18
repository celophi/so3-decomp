#ifndef SO3_OVERLAYS_1067_00_ANIMATION_CHANNELS_H
#define SO3_OVERLAYS_1067_00_ANIMATION_CHANNELS_H

#include "types.h"
#include "overlays/lib/tracks.h"

struct LibAnimation;
class LibClass173180;

/** Saved 12-byte animation entry descriptor used while its channel is replaced. */
struct FieldSavedChannelEntry
{
    s32 index;
    s16 type;
    u8 kind;
    u8 flags;
    LibClass173180* channel;
};

/**
 * Partial class with its vtable pointer at offset 0xC, after its data, with
 * vtable D_150320 in main data. It owns an array of 12-byte entries at offset 4
 * with the count at offset 8.
 */
class FieldClass150320
{
public:
    LibAnimation* unk00;
    FieldSavedChannelEntry* unk04;
    s32 unk08;

    /**
     * @brief Save animation entries and substitute channels from the shared pool.
     * @param animation Animation object.
     * @param owner Owner argument; unused.
     * @param duration Duration argument; unused.
     */
    FieldClass150320(LibAnimation* animation, void* owner, float duration);

    /** @brief Release the entries, then destroy the object. */
    virtual ~FieldClass150320();

    /** @brief Release replacement channels, restore the saved animation entries, then delete the saved entry array. */
    void restore_saved_entries();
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
