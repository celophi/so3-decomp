#ifndef SO3_OVERLAYS_3454_00_SKILLS_MAGNETIC_FIELD_H
#define SO3_OVERLAYS_3454_00_SKILLS_MAGNETIC_FIELD_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/**
 * @brief Update Magnetic Field: create the field around Maria and wait for the end of the motion.
 * @param actor Maria.
 */
void update_magnetic_field_skill(void* actor);

#endif
