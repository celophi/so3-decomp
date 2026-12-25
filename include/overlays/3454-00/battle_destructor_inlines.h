#ifndef SO3_OVERLAYS_3454_00_BATTLE_DESTRUCTOR_INLINES_H
#define SO3_OVERLAYS_3454_00_BATTLE_DESTRUCTOR_INLINES_H

#include "overlays/3454-00/battle_objects.h"
#include "sdk/main/libkernl_00121940.h"

inline BattleObject::~BattleObject()
{
}

/** @brief Release the model, then destroy the object. */
inline BattleModelObject::~BattleModelObject()
{
    release_model();
}

/** @brief Delete the parts, then destroy the object. */
inline BattleEffectBody::~BattleEffectBody()
{
    delete[] parts;
    parts = 0;
    FlushCache(0);
}

#endif
