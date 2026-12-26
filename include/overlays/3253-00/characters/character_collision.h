#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_COLLISION_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_COLLISION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_item_effects.h"

struct Battle26FB60Object7;
struct Battle26FE50Object2;
struct Battle2700B0Object2;

/**
 * @brief Build the body shape and the ground shape of an actor from their spheres.
 * @param self Actor body.
 */
void build_body_shapes(Battle26FB60Object7* self);

void set_up_body_shapes(Battle26FE50Object2* self, void* shape_data, s32 buffer);

/**
 * @brief Give an actor its loaded collision shape in place of the old one.
 * @param self Actor body.
 * @param shape_data Loaded shape data, or null to keep the current shape.
 * @param buffer Memory that holds the data and is freed with the shape, or 0.
 */
void load_collision_shape(Battle26FE50Object2* self, void* shape_data, s32 buffer);

void* destroy_actor_body(Battle2700B0Object2* self, s16 should_free);

#endif
