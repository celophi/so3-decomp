#ifndef SO3_OVERLAYS_1067_00_CURVE_TRACKS_INLINES_H
#define SO3_OVERLAYS_1067_00_CURVE_TRACKS_INLINES_H

#include "types.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/curve_tracks.h"

/**
 * @brief Return a FieldHermiteVectorTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldHermiteVectorKey* track_entry(const FieldHermiteVectorTrackBase* object, s32 index)
{
    return &static_cast<const FieldHermiteVectorKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldVectorTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldVectorKey* track_entry(const FieldVectorTrackBase* object, s32 index)
{
    return &static_cast<const FieldVectorKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldSlerpQuaternionTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldSlerpQuaternionKey* track_entry(const FieldSlerpQuaternionTrackBase* object, s32 index)
{
    return &static_cast<const FieldSlerpQuaternionKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldQuaternionCurveTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldQuaternionCurveKey* track_entry(const FieldQuaternionCurveTrackBase* object, s32 index)
{
    return &static_cast<const FieldQuaternionCurveKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldFloatQuaternionTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldFloatQuaternionKey* track_entry(const FieldFloatQuaternionTrackBase* object, s32 index)
{
    return &static_cast<const FieldFloatQuaternionKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldPackedQuaternionTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldPackedQuaternionKey* track_entry(const FieldPackedQuaternionTrackBase* object, s32 index)
{
    return &static_cast<const FieldPackedQuaternionKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldPackedQuaternionTrackBase keyframe's key.
 * @param object Track.
 * @param index Entry index.
 * @return Key as a float.
 */
static inline float track_entry_key(const FieldPackedQuaternionTrackBase* object, s32 index)
{
    return track_entry(object, index)->key;
}

/**
 * @brief Return a FieldFloatTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldFloatKey* track_entry(const FieldFloatTrackBase* object, s32 index)
{
    return &static_cast<const FieldFloatKey*>(object->keys)[index];
}

#endif
