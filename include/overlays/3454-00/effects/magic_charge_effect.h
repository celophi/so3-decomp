#ifndef SO3_OVERLAYS_3454_00_EFFECTS_MAGIC_CHARGE_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_MAGIC_CHARGE_EFFECT_H

#include "types.h"

struct Battle3A1B60Object2;
struct Battle3A1C20Object2;
struct Battle3A3460Object2;
class BattleActor;

void release_magic_charge(Battle3A1C20Object2* self);

void* func_003A3460(Battle3A3460Object2* self, BattleActor* actor);

/**
 * @brief End the magic charge effect.
 * @param self Charge effect to work on.
 */
void end_magic_charge(Battle3A1B60Object2* self);

#endif
