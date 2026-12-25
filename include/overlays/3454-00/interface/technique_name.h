#ifndef SO3_OVERLAYS_3454_00_INTERFACE_TECHNIQUE_NAME_H
#define SO3_OVERLAYS_3454_00_INTERFACE_TECHNIQUE_NAME_H

#include "types.h"

struct Battle25F980Object;
struct Battle2601B0Object3;
struct Battle2603B0Object;

/**
 * @brief Draw the bar behind a technique name, in the color of the actor's side, with the badge of its kind.
 * @param self Technique name panel.
 */
void draw_technique_name(Battle25F980Object* self);

/**
 * @brief Put the name into the text label and make long names smaller.
 * @param self Technique name panel.
 * @return Nonzero on success.
 */
s32 set_up_technique_name(Battle2601B0Object3* self);

/**
 * @brief Show the name of the technique an actor uses.
 * @param self Technique name panel.
 * @param actor Actor; nothing happens for null.
 * @param number Number of the technique.
 * @param kind 0 for a skill or spell, 1 for an enemy technique, else an item.
 */
void show_technique_name(Battle2603B0Object* self, void* actor, s32 number, s32 kind);

#endif
