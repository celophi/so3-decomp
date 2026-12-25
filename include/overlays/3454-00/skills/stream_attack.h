#ifndef SO3_OVERLAYS_3454_00_SKILLS_STREAM_ATTACK_H
#define SO3_OVERLAYS_3454_00_SKILLS_STREAM_ATTACK_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle2C9920Object11;

/**
 * @brief Update Stream Attack.
 *
 * Roger runs off in a random direction and steers at the target with a growing speed. When an opponent is near he starts the blow, else the skill ends. Two of his models fade out during the blow and come back after it.
 *
 * @param self Roger.
 */
void update_stream_attack_skill(Battle2C9920Object11* self);

#endif
