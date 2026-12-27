#ifndef SO3_OVERLAYS_3454_00_SYSTEM_INLINE_METHODS_H
#define SO3_OVERLAYS_3454_00_SYSTEM_INLINE_METHODS_H

#include "types.h"
#include "overlays/3454-00/battle_particle_grid.h"

struct Battle2179E0Object;
class Battle219400Object;
class BootPooledFloatCurveTrack;
class BootPooledFloatQuaternionTrack;
class BootPooledFloatTrack;
class BootPooledQuaternionCurveTrack;
class BootPooledQuaternionTrack;
class BootPooledSlerpQuaternionTrack;
class BootPooledVectorCurveTrack;
class BootPooledVectorTrack;

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_scalar_track_pool_init(BootTrackPool<BootPooledFloatTrack>* pool, s32 count);

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_float_track_pool(BootTrackPool<BootPooledFloatTrack>* pool);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_vector_track_pool_init(BootTrackPool<BootPooledVectorTrack>* pool, s32 count);

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_vector_track_pool(BootTrackPool<BootPooledVectorTrack>* pool);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 init_slerp_quaternion_track_pool(BootTrackPool<BootPooledSlerpQuaternionTrack>* pool, s32 count);

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_slerp_quaternion_track_pool(BootTrackPool<BootPooledSlerpQuaternionTrack>* pool);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_track_pool_init(BootTrackPool<BootPooledFloatCurveTrack>* pool, s32 count);

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_float_curve_track_pool(BootTrackPool<BootPooledFloatCurveTrack>* pool);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_vector_track_pool_init(BootTrackPool<BootPooledVectorCurveTrack>* pool, s32 count);

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_vector_curve_track_pool(BootTrackPool<BootPooledVectorCurveTrack>* pool);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 init_float_quaternion_track_pool(BootTrackPool<BootPooledFloatQuaternionTrack>* pool, s32 count);

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_float_quaternion_track_pool(BootTrackPool<BootPooledFloatQuaternionTrack>* pool);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 init_quaternion_curve_track_pool(BootTrackPool<BootPooledQuaternionCurveTrack>* pool, s32 count);

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_quaternion_curve_track_pool(BootTrackPool<BootPooledQuaternionCurveTrack>* pool);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_packed_track_pool_init(BootTrackPool<BootPooledQuaternionTrack>* pool, s32 count);

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void release_packed_quaternion_track_pool(BootTrackPool<BootPooledQuaternionTrack>* pool);

void* func_002179E0(Battle2179E0Object* self, s16 delete_flag);

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void free_vector_track_slot(BootTrackPool<BootPooledVectorTrack>* pool, BootPooledVectorTrack* track);

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void free_vector_curve_track_slot(BootTrackPool<BootPooledVectorCurveTrack>* pool, BootPooledVectorCurveTrack* track);

void* func_00219400(Battle219400Object* track);

/** Install the record's pointer at offset 0x10, reset it, and return it. */
void* func_00216B30(void* object);

#endif
