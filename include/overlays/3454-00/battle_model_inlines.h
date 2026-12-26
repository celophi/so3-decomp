#ifndef SO3_OVERLAYS_3454_00_BATTLE_MODEL_INLINES_H
#define SO3_OVERLAYS_3454_00_BATTLE_MODEL_INLINES_H

#include "types.h"
#include "overlays/3454-00/battle_models.h"

// The particle models up to the elastic lines call these functions, and the later ones contain their code, so this header
// is included after those.

inline BattleModelVector::BattleModelVector() throw()
{
}

/** @brief Set all components to zero. */
inline void BattleModelVector::clear() throw()
{
    *(unsigned __int128*)this = 0;
}

inline BattleSparkTailLine::BattleSparkTailLine() throw()
{
}

/** @brief Start without an image and without emission. */
inline BattleParticleModel::BattleParticleModel()
{
    emission_flags = 0;
    offscreen_emission_rate = 0;
    emission_rate = 1.0f;
    emission_count = 0;
    primitive = 0;
    blend_mode = 2;
    start_radius = 0;
    image_file = 0;
    image_index = 0;
}

#endif
