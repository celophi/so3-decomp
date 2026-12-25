#ifndef SO3_OVERLAYS_3454_00_SYSTEM_FIELD_CLASSES_CREATE_H
#define SO3_OVERLAYS_3454_00_SYSTEM_FIELD_CLASSES_CREATE_H

#include "types.h"

struct Battle1E8DE0Object8;

/**
 * @brief Create the stage for the battle's place, then the actors of the party, the battle kernel, the menu, the
 *        trophies and the notices. The game hangs here on purpose when a character is in the party twice.
 * @param self Battle setup.
 */
void create_stage_and_party(Battle1E8DE0Object8* self);

#endif
