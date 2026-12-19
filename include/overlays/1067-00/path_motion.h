#ifndef SO3_OVERLAYS_1067_00_PATH_MOTION_H
#define SO3_OVERLAYS_1067_00_PATH_MOTION_H

#include "types.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/curve.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/lib/quaternion_track.h"

class FieldCameraMotionTrack;
class FieldMotionTrack;
struct FieldTimingPoint;
struct FieldCameraTrackTiming;
struct FieldHermiteVectorTrackCursor;
struct FieldHermiteTrackCursor;
struct FieldVec4A;
struct FieldVec4B;

/**
 * @brief Reset a vector track's key cursor.
 * @param object Track to reset.
 */
void field_hermite_vector_track_reset_cursor(FieldHermiteVectorTrackCursor* object);

/**
 * @brief Reset a float track's key cursor.
 * @param object Track to reset.
 */
void field_hermite_track_reset_cursor(FieldHermiteTrackCursor* object);

/**
 * @brief Give a camera track its timing curve points, duration and length, and start it from the beginning.
 * @param object Camera track to set up.
 * @param pairs Timing curve points between (0, 0) and (1, 1), kept by reference.
 * @param count Number of points.
 * @param duration Time the motion takes.
 * @param length Track length covered over the duration.
 */
void field_camera_track_set_timing(FieldCameraTrackTiming* object, void* pairs, s32 count, float duration, float length);

/** Point of a timing curve: how far along the motion's time and how far along its track. */
struct FieldTimingPoint
{
    float position;
    float value;
};

/** One saved key of FieldActorMotionTrack's vector and scalar tracks. */
class FieldSavedMotionKey
{
public:
    FieldSavedMotionKey()
    {
    }

    FieldVec4B value;
    FieldVec4B in_tangent;
    FieldVec4B out_tangent;
    float key;
    float speed;
    u8 unk38[8];
};

/** Partial list owner with vtable D_15B950 in main data and three track handlers. */
class FieldMotionTrack : public FieldUpdateList
{
public:
    /** @brief Start with no track, finishing at the track's end. */
    FieldMotionTrack()
    {
        track = 0;
        repeat_mode = LIB_TRACK_END_EXTEND_SEGMENT;
    }

    /** @brief Release the owned track, then destroy the list. */
    virtual ~FieldMotionTrack();

    /**
     * @brief Append the listed vectors to the track and release their nodes.
     * @param key Running sort value updated for each node.
     */
    virtual void build_track(float* key);

    /**
     * @brief Replace the track using the supplied initial component.
     * @param first Initial first component.
     * @param reuse Nonzero allows derived handlers to reuse existing track data.
     */
    virtual void rebuild(const float* first, s32 reuse);

    /** @brief Clear the listed nodes and release the owned track. */
    virtual void clear();

    /**
     * @brief Advance the track time by one frame and sample the track.
     * @param output Sampled vector.
     * @param unused Unused; callers pass 0.
     * @return One when there is no track or a one-shot track finished, otherwise zero.
     */
    virtual bool advance(FieldVec4B* output, s32 unused);

    /**
     * @brief Append a keyed node holding three vectors to the list.
     * @param first First vector.
     * @param second Second vector.
     * @param third Third vector.
     * @param key Node key.
     */
    void field_motion_track_append(const FieldVec4A* first, const FieldVec4A* second, const FieldVec4A* third, float key);

    FieldHermiteVectorTrackBase* track;
    float time;
    float end_time;
    u32 cycles;
    u8 repeat_mode;
    u8 finished : 1;
    u8 unk89_1_7 : 7;
    u8 unk8a[2];
};

/** List owner with table D_15B900 and optional interpolation storage. */
class FieldCameraMotionTrack : public FieldMotionTrack
{
public:
    FieldCameraMotionTrack()
    {
        timing_curve = 0;
        timing_pairs = 0;
    }

    FieldComponentCurve* timing_curve;
    float duration;
    float track_key;
    float length_scale;
    float travelled;
    FieldTimingPoint* timing_pairs;
    s32 timing_count;
    float approach_steps;
    float approach_step_length;

    /** @brief Release interpolation storage, then destroy the inherited list. */
    virtual ~FieldCameraMotionTrack();

    /**
     * @brief Build interpolation storage and append the listed vectors.
     * @param key Running sort value updated for each node.
     */
    virtual void build_track(float* key);

    /**
     * @brief Replace the track, then split the distance from the first key to the start into steps.
     * @param first Start position.
     * @param reuse Unused.
     */
    virtual void rebuild(const float* first, s32 reuse);

    /**
     * @brief Advance by one step or one frame and sample the track.
     * @param output Sampled vector.
     * @param unused Unused; callers pass 0.
     * @return True when the motion finished.
     */
    virtual bool advance(FieldVec4B* output, s32 unused);

    /** @brief Clear the inherited list and release interpolation storage. */
    virtual void clear();

    /** @brief Release the owned vector array and component allocation. */
    void release_timing();

    /**
     * @brief Sample the track at a position along it.
     * @param position Position along the track.
     * @return Sampled vector, or zero without a track.
     */
    FieldVec4A sample_at_distance(float position);
};

/** Partial 0xA0-byte list owner with a scalar track and table D_15B890. */
class FieldActorMotionTrack : public FieldMotionTrack
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Rebuild both tracks from the saved keys, then free the saved keys. */
    void restore_keys();

    /**
     * @brief Save both tracks' keys, then release both tracks.
     * @param position Owner position; unused.
     */
    void save_keys(const FieldVec4A* position);

    /** @brief Clear the scalar track and record array and set the default scale. */
    FieldActorMotionTrack()
    {
        speed_track = 0;
        reach_scale = 1.0f;
        keys_saved = 0;
        saved_keys = 0;
    }

    u8 unk8c[4];
    FieldPooledHermiteTrack* speed_track;
    float reach_scale;
    FieldSavedMotionKey* saved_keys;
    s16 saved_key_count;
    u8 keys_saved : 1;
    u8 unk9e_1_7 : 7;
    u8 unk9f;

    /** @brief Release the scalar track and record array, then destroy the list. */
    virtual ~FieldActorMotionTrack();

    /** @brief Clear the listed nodes and release both owned tracks. */
    virtual void clear();

    /**
     * @brief Build the scalar track and append the listed vectors.
     * @param key Running sort value, advanced by 100 for each node.
     */
    virtual void build_track(float* key);

    /**
     * @brief Replace the track, keeping the keys still ahead of the track time when asked to.
     * @param first Start position.
     * @param reuse Nonzero to carry the keys after the current time over to the new track.
     */
    virtual void rebuild(const float* first, s32 reuse);

    /**
     * @brief Step the output toward the track position, advancing the track time while the target is in reach.
     * @param output Current position; replaced by the step to take.
     * @param keep_height Zero to ignore the height difference.
     * @return True when a one-shot track finished.
     */
    virtual bool advance(FieldVec4B* output, s32 keep_height);
};

#endif
