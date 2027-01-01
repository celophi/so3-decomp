#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_BASE_POLYGON_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_BASE_POLYGON_H

#include "types.h"

class BattleModelObject;

struct Battle270F90Object2;
class BattleEffectBody;
class BattleModelObject;
class FieldVec4A;

/**
 * @brief Set the base color of a model. The two color factors still apply to it.
 * @param self Body.
 * @param color New color; w is the opacity.
 */
void battle_effect_body_set_color(BattleModelObject* self, const FieldVec4A* color);

/**
 * @brief Set one of the two color factors of a model and apply the resulting color.
 * @param self Object to change.
 * @param color New factor.
 * @param index Factor to set, 0 for view_color_factor or 1 for color_factor.
 */
void set_model_color_factor(BattleModelObject* self, const FieldVec4A* color, s32 index);

void load_model_data(Battle270F90Object2* self, void* data, s32 uses_in_place);

#endif
