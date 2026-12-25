#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_BASE_POLYGON_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_BASE_POLYGON_H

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

/**
 * @brief Set one drawing flag on every part of a model, and count the models that have it.
 * @param self Body to change.
 * @param is_enabled Whether to set the flag.
 * @param force Nonzero to apply it without a change and without counting.
 *
 * TODO: My guess is that the flag highlights an actor that uses a strong attack.
 */
void func_002709E0(BattleEffectBody* self, bool is_enabled, s32 force);

void load_model_data(Battle270F90Object2* self, void* data, s32 uses_in_place);

/**
 * @brief Delete the model of an object.
 * @param self Object that owns the model.
 */
void release_battle_model(BattleModelObject* self);

/**
 * @brief Turn the fog on a model on or off.
 * @param self Body to change.
 * @param is_enabled Nonzero to turn it on.
 */
void set_model_fog(BattleEffectBody* self, s32 is_enabled);

/**
 * @brief Show or hide the model of a body.
 * @param self Body.
 * @param is_visible 1 to show it, anything else to hide it.
 */
void battle_effect_body_set_visible(BattleEffectBody* self, u32 is_visible);

#endif
