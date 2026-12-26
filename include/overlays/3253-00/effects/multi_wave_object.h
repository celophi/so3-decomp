#ifndef SO3_OVERLAYS_3253_00_EFFECTS_MULTI_WAVE_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_MULTI_WAVE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_models.h"

struct BattleWaveHitSettings;
struct Battle39FE30Object2;
struct Battle39FE80Object2;
struct Battle39FF00Object2;
struct Battle39FF50Object3;
struct Battle3A05E0Object17;
struct Battle3A16D0Object3;
class BattleMultiWaveModel;

/**
 * @brief Create a wave model with one running wave from the settings and add it to the effect manager.
 * @param settings Settings of the wave: two circles, place, texture and end.
 * @param follows_ground Nonzero to lay the wave on the ground.
 * @param hit_settings Attack that the wave carries, or null when it is only for show.
 * @return The wave model, or null when it could not be made.
 */
BattleMultiWaveModel* battle_create_multi_wave(BattleMultiWaveSettings* settings, s8 follows_ground, BattleWaveHitSettings* hit_settings);

/**
 * @brief Clear the state of a wave so that it can be filled in.
 * @param self Effect that owns the waves.
 * @param index Wave.
 * @return The wave, or null.
 */
BattleWave* reset_wave(BattleMultiWaveModel* self, s32 index);

/**
 * @brief Clear a pair of wave rings so that it can be filled in.
 * @param self Effect that owns the waves.
 * @param index Wave.
 * @return The first ring of the pair, or null.
 */
BattleWaveRing* reset_wave_ring(BattleMultiWaveModel* self, s32 index);

/**
 * @brief Find a wave that is not in use.
 * @param self Effect that owns the waves.
 * @return Index of the wave, or minus one if all are running.
 */
s32 find_free_wave(BattleMultiWaveModel* self);

/**
 * @brief Start a wave that has been filled in.
 * @param self Effect that owns the waves.
 * @param wave Wave.
 */
void start_wave(BattleMultiWaveModel* self, s32 wave);

/**
 * @brief Advance the two circles of a wave and stop the wave at its end: after a time, at a size, or once it is transparent.
 * @param self Wave model to work on.
 * @param index Wave to advance.
 */
void advance_wave(BattleMultiWaveModel* self, s32 index);

/**
 * @brief Advance and draw all running waves. A wave on the ground takes the height of each point from the ground grid. When a hit timer has run out the waves are also tested against the actors.
 * @param self Wave model to draw.
 * @return Number of waves that are still running.
 */
s32 draw_waves(Battle3A05E0Object17* self);

/**
 * @brief Reserve the waves and the circle tables they are drawn with.
 * @param self Effect that owns the waves.
 * @param wave_count Number of waves.
 * @return One if the memory could be reserved, zero otherwise.
 */
s32 allocate_waves(BattleMultiWaveModel* self, s32 wave_count);

#endif
