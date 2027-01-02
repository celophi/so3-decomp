#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_BASE_POLYGON_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_BASE_POLYGON_H

#include "types.h"

class BattleEffectBody;
class BattleModelObject;
class FieldVec4A;
class LibDisplay;
class LibDisplayManager;
class LibLightList;
class LibRenderer;
class LibUpdateList;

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

/**
 * @brief Create the model of an object from its loaded data and add it to the scene.
 * @param self Model object with loaded data.
 * @param display Display the model is drawn to.
 * @param update_list Update list the model joins.
 * @param lights Lights of the scene.
 * @param display_manager Display manager.
 * @param render_list List the parts are added to.
 * @param keeps_ambient Nonzero to keep the ambient light as it is.
 * @param list_mode How the parts are sorted into the lists, 0 to 3.
 * @param builds_packets Nonzero to build the model packets straight away.
 * @return 1 if the model was created, otherwise 0.
 */
u8 create_battle_model(BattleModelObject* self, LibDisplay* display, LibUpdateList* update_list, LibLightList* lights,
                       LibDisplayManager* display_manager, LibRenderer* render_list, u8 keeps_ambient, s32 list_mode, u8 builds_packets);

/**
 * @brief Give a model object its model data.
 * @param self Model object to change.
 * @param data Model data.
 * @param uses_in_place Nonzero to use the data where it is instead of loading it.
 */
void load_model_data(BattleModelObject* self, void* data, s32 uses_in_place);

#endif
