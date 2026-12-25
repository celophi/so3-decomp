#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_ELEMENT_PALETTE_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_ELEMENT_PALETTE_H

#include "types.h"

struct Battle280310Object4;
struct Battle281180Object14;
struct Battle2817A0Object2;
class BattleActor;

/**
 * @brief Set the colors of the tint palettes of an actor to a point between the old and the new tint.
 * @param self Actor.
 */
void blend_tint(BattleActor* self);

/**
 * @brief Start to tint the model of an actor for a condition, or to remove a tint.
 *
 * A stronger condition that still lasts keeps its tint.
 *
 * @param self Actor.
 * @param tint 0 for petrified, 1 for frozen, 2 for poisoned, 3 and more to end one.
 * @param duration Time the change takes.
 * TODO: My guess is that the three tints belong to these conditions, from the character flags that are tested.
 */
void start_condition_tint(Battle280310Object4* self, u8 tint, float duration);

/**
 * @brief Copy the palettes of every texture of an actor's model, and make gray versions for tinting.
 * @param self Actor to set up.
 */
void create_tint_palettes(Battle281180Object14* self);

/**
 * @brief Free the palettes that were made for tinting.
 * @param self Actor that owns them.
 */
void free_tint_palettes(Battle2817A0Object2* self);

#endif
