#ifndef SO3_OVERLAYS_3253_00_EFFECTS_GENERAL_ATTACK_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_GENERAL_ATTACK_OBJECT_H

#include "types.h"

class BattleGeneralAttack;

/**
 * @brief Apply the current hit window to an actor. The overrides only last for this hit.
 * @param self Attack to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void apply_attack_window_hit(BattleGeneralAttack* self, void* origin, void* point, void* hit_actor);

/**
 * @brief Create an attack without hit windows.
 * @param object Memory of the new object.
 */
void* func_003C3BC0(void* object);

#endif
