#ifndef SO3_OVERLAYS_3253_00_ENEMIES_ENEMY_HELPERS_H
#define SO3_OVERLAYS_3253_00_ENEMIES_ENEMY_HELPERS_H

#include "types.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/lib/tracks.h"
#include "overlays/3253-00/effects/effect_owner.h"

extern LibTrackPool<LibPooledFloatTrack>* g_float_track_pool;
extern LibTrackPool<LibPooledVectorTrack>* g_vector_track_pool;
extern LibTrackPool<LibPooledFloatCurveTrack>* g_float_curve_track_pool;

LibPooledFloatTrack* float_track_pool_allocate(LibTrackPool<LibPooledFloatTrack>* pool);

LibPooledVectorTrack* vector_track_pool_allocate(LibTrackPool<LibPooledVectorTrack>* pool);

LibPooledFloatCurveTrack* float_curve_track_pool_allocate(LibTrackPool<LibPooledFloatCurveTrack>* pool);

extern const char D_3E4BC0[];
extern const char D_3E7200[];
extern const char D_3E7310[];
extern const char D_3E7320[];
extern const char D_3E7408[];
extern const char D_3E7420[];
extern const char D_3E7500[];
extern const char D_3E7518[];
extern const char D_3E7530[];
extern const char D_3E7560[];
extern const char D_3E7578[];
extern const char D_3E7618[];
extern const char D_3E7638[];
extern const char D_3E7650[];
extern const char D_3E76B0[];

#endif
