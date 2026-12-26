#ifndef SO3_OVERLAYS_3253_00_MAGIC_GUARD_MARK_EFFECT_CUSTOM_H
#define SO3_OVERLAYS_3253_00_MAGIC_GUARD_MARK_EFFECT_CUSTOM_H

#include "types.h"

struct Battle37CE00Object3;
struct Battle37CFD0Object6;
struct Battle37D400Object5;
class BattleActor;

/**
 * @brief Move the light to one of the six points and start the wave there. Later points are weaker.
 * @param self Effect to work on.
 * @param index Number of the point.
 */
void start_protection_wave(Battle37CE00Object3* self, s32 index);

/**
 * @brief Pick a random point around the actor and make the wave model that will be shown there.
 * @param self Effect to work on.
 * @param index Number of the point.
 * @return Whether the wave model was made.
 */
bool create_protection_wave_ring(Battle37CFD0Object6* self, s32 index);

/**
 * @brief Construct the protection effect around an actor, with a random first angle and a light in the given color.
 * @param self Effect to construct.
 * @param actor Actor in the middle.
 * @param color Color of the waves and of the light.
 * @return The effect.
 */
s32 func_00370D90(Battle37D400Object5* self, BattleActor* actor, u32 color);

#endif
