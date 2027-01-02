#ifndef SO3_OVERLAYS_1067_00_SUPPORT_AUTO_COMPLEMENT_H
#define SO3_OVERLAYS_1067_00_SUPPORT_AUTO_COMPLEMENT_H

#include "types.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/curve_tracks.h"

#define MAX_SAVED_CHANNELS 1024

/** Animation entry as it was before the blend. */
struct FieldSavedChannelEntry
{
    s32 index;
    s16 type;
    u8 kind;
    u8 flags;
    LibTrackRoot* channel;

    /**
     * @brief Remember an entry.
     * @param position Index of the entry in its animation.
     * @param entry Entry to remember.
     * @param track Track of the entry.
     */
    void save(s32 position, const LibAnimationEntry14* entry, LibTrackRoot* track)
    {
        index = position;
        type = entry->type;
        kind = entry->kind;
        flags = entry->flags;
        channel = track;
    }
};

/** Blend into an animation: until it's over, slerp tracks holding the first pose stand in for the rotation curves. */
class FieldMotionBlend
{
public:
    LibAnimation* animation;
    FieldSavedChannelEntry* saved_entries;
    s32 saved_count;

    /**
     * @brief Swap the animation's rotation curves for slerp tracks.
     * @param animation Animation to blend into.
     * @param duration Unused.
     * @param model Unused.
     */
    FieldMotionBlend(LibAnimation* animation, float duration, void* model);

    /** @brief Destroy the blend. */
    virtual ~FieldMotionBlend();

#ifdef SO3_FIELD_1070
    /**
     * @brief Put the rotation curves back, or free them when another animation is playing.
     * @param playing Animation that is playing.
     */
    void restore_saved_entries(LibAnimation* playing);
#else
    /** @brief Put the rotation curves back and release the slerp tracks. */
    void restore_saved_entries();
#endif
};

/**
 * @brief Free a slerp track's keys and give it back to its pool.
 * @param track Track to release.
 */
static inline void release_slerp_track(LibTrackRoot* track)
{
    reinterpret_cast<FieldSlerpQuaternionTrackBase*>(track)->free_keys();
    track->release();
}

/** Tracks for rotations that turn straight from one key to the next. */
extern LibTrackPool<LibPooledSlerpQuaternionTrack>* g_slerp_quaternion_track_pool;

/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledSlerpQuaternionTrack* slerp_quaternion_track_pool_allocate(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool);

/**
 * @brief Take a slerp track from the pool and give it one key: a rotation curve's first pose.
 * @param curve Rotation curve.
 * @param track Receives the track.
 */
static inline void make_stand_in(LibTrackRoot* curve, LibPooledSlerpQuaternionTrack*& track)
{
    track = slerp_quaternion_track_pool_allocate(g_slerp_quaternion_track_pool);
#ifdef SO3_FIELD_1070
    track->allocate_keys(1);
#else
    // Room for the whole curve, though only one key is ever stored
    track->allocate_keys(curve->get_key_capacity() + 1);
#endif
    LibVector4 pose;
    curve->evaluate(0.0f, &pose);
    track->append_key(&pose, 0, 0, 0.0f);
}

#endif
