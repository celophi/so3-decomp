#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_SKILL_START_EFFECT_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_SKILL_START_EFFECT_H

#include "types.h"

class BattlePlayerActor;

/**
 * @brief Create the lines of light around a character that starts an ability, and play their sound.
 * @param self Character.
 */
void create_skill_start_effect(BattlePlayerActor* self);

#endif
