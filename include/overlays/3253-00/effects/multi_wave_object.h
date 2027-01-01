#ifndef SO3_OVERLAYS_3253_00_EFFECTS_MULTI_WAVE_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_MULTI_WAVE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_models.h"

struct BattleWaveHitSettings;
struct Battle3A05E0Object17;
class BattleMultiWaveModel;

/**
 * @brief Clear the state of a wave so that it can be filled in.
 * @param model Wave model.
 * @param index Wave.
 * @return The wave, or null.
 */
static inline BattleWave* clear_wave(BattleMultiWaveModel* model, s32 index)
{
    BattleWave* wave = &model->waves[index];

    if (wave != 0)
    {
        clear_vector((LibVector4*)&wave->center);
        wave->center.w = 1.0f;
        wave->age = 0;
        wave->is_running = 0;
        wave->is_local = 1;
        return wave;
    }

    return 0;
}

/**
 * @brief Find a wave of a model that is not in use.
 * @param model Wave model.
 * @return Index of the wave, or minus one if all are running.
 */
static inline s32 find_idle_wave(BattleMultiWaveModel* model)
{
    BattleWave* wave = model->waves;

    for (s32 index = 0; index < model->wave_count; index++, wave++)
    {
        if (!wave->is_running)
        {
            return index;
        }
    }

    printf(g_multi_wave_does_not_have_text);
    return -1;
}

/**
 * @brief Let a wave of a model run.
 * @param model Wave model.
 * @param index Wave.
 */
static inline void run_wave(BattleMultiWaveModel* model, s32 index)
{
    model->waves[index].is_running = 1;
    s32 ring_index = index * 2;
    BattleWaveRing* ring = &model->rings[ring_index];
    ring->alpha = (float)(ring->color >> 24);
    ring[1].alpha = (float)(ring[1].color >> 24);
}

/**
 * @brief Create a wave model with one running wave from the settings and add it to the effect manager.
 * @param settings Settings of the wave: two circles, place, texture and end.
 * @param follows_ground Nonzero to lay the wave on the ground.
 * @param hit_settings Attack that the wave carries, or null when it is only for show.
 * @return The wave model, or null when it could not be made.
 */
BattleMultiWaveModel* battle_create_multi_wave(BattleMultiWaveSettings* settings, s8 follows_ground, BattleWaveHitSettings* hit_settings);

/**
 * @brief Advance and draw all running waves. A wave on the ground takes the height of each point from the ground grid. When a hit timer has run out the waves are also tested against the actors.
 * @param self Wave model to draw.
 * @return Number of waves that are still running.
 */
s32 draw_waves(Battle3A05E0Object17* self);

#endif
