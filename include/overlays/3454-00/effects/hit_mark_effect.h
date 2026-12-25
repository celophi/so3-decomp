#ifndef SO3_OVERLAYS_3454_00_EFFECTS_HIT_MARK_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_HIT_MARK_EFFECT_H

#include "types.h"

struct Battle3A5F90Object2;
struct Battle3A5F90Object3;
struct Battle3A6210Object10;

/**
 * @brief Show a hit mark near a point. The mark is moved a little at random.
 * @param self Hit marks of the battle.
 * @param point Where the hit landed.
 * @param kind 0 for damage to HP, 1 for damage to MP.
 */
void show_hit_mark(Battle3A5F90Object2* self, Battle3A5F90Object3* point, s32 kind);

void* func_003A6210(Battle3A6210Object10* self);

#endif
