#ifndef SO3_OVERLAYS_3454_00_BATTLE_OBJECT_INLINES_H
#define SO3_OVERLAYS_3454_00_BATTLE_OBJECT_INLINES_H

#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_root_particle.h"

/** @brief Clear the members after the effect and its owner. */
inline BattleRootParticle::BattleRootParticle()
{
    emitter = 0;
    requests = 0;
    repeating_requests = 0;
    user_count = 0;
#ifndef SO3_BATTLE_3253
    idle_time = 0;
#endif
}

inline BattleSparkEmitter::BattleSparkEmitter()
{
}

#endif
