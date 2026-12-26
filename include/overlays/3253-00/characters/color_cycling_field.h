#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_COLOR_CYCLING_FIELD_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_COLOR_CYCLING_FIELD_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_stage.h"

struct Battle266080Object2;
struct Battle2689C0Object2;

/**
 * @brief Construct a stage whose color changes, with the colors that the battle setup enables.
 * @param self Stage to construct.
 * @return The stage.
 */
s32 construct_color_cycling_field(Battle2689C0Object2* self);

void* func_00270090(Battle266080Object2* self);

#endif
