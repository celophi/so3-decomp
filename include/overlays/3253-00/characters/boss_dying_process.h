#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_BOSS_DYING_PROCESS_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_BOSS_DYING_PROCESS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_item_effects.h"

struct Battle26EDD0Object6;
struct Battle26F0F0Object;

/**
 * @brief Make the party members near a dying boss jump back.
 * @param self Dying process.
 */
void move_party_from_dying_boss(Battle26EDD0Object6* self);

/**
 * @brief Stop the standing party members and list them for the retreat from the boss.
 * @param self Dying process.
 */
void gather_party_for_dying_boss(Battle26F0F0Object* self);

#endif
