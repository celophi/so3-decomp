#ifndef SO3_OVERLAYS_3454_00_EFFECTS_EFFECT_OWNER_H
#define SO3_OVERLAYS_3454_00_EFFECTS_EFFECT_OWNER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/**
 * @brief Run the destructor of BattleEffectOwner, for the destructors of effects that are still written by hand.
 * @param self Effect to work on.
 * @param flags Above zero to free the memory too.
 * @return The effect.
 */
void* destroy_effect_owner(BattleEffectOwner* self, s16 flags);

#endif
