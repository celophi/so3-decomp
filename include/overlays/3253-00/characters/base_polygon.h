#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_BASE_POLYGON_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_BASE_POLYGON_H

#include "types.h"

struct Battle270810Object6;
struct Battle270F90Object2;
class BattleEffectBody;
class BattleModelObject;
class FieldVec4A;

/**
 * @brief Set the base color of a model. The two color factors still apply to it.
 * @param self Body.
 * @param color New color; w is the opacity.
 */
void battle_effect_body_set_color(Battle270810Object6* self, const FieldVec4A* color);

void load_model_data(Battle270F90Object2* self, void* data, s32 uses_in_place);

#endif
