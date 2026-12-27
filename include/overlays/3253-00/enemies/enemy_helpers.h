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

extern const char g_base_polygon_object_h_name[];
extern const char g_bio_chimera_breath_text[];
extern const char g_crocell_cpp_name[];
extern const char g_crocell_fire_breath_text[];
extern const char g_soldier06_cpp_name[];
extern const char g_soldier06_breath_text[];
extern const char g_giant_viper_cpp_name[];
extern const char g_dire_wolf_cpp_name[];
extern const char g_direwolf_breath_text[];
extern const char g_pyro_hydra_breath_text[];
extern const char g_moth_giant_cpp_name[];
extern const char g_machine05_cpp_name[];
extern const char g_machine01_cpp_name[];
extern const char g_machine01_special_attack1_text[];
extern const char g_azazel_cpp_name[];

#endif
