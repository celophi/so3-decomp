#ifndef SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_COLLECTION_COUNTER_H
#define SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_COLLECTION_COUNTER_H

#include "types.h"

struct Battle23C590Object2;
struct Battle23DAE0Object6;

/**
 * @brief Count how battles started in the saved record and award the trophies for the same bad start several times in a row.
 * @param self Trophy conditions.
 * @param encounter_kind 1 rear attack, 2 ambush, 3 surrounded.
 * @param height Unused; the banner passes its vertical position.
 */
void count_encounter_kind(Battle23C590Object2* self, s32 encounter_kind, float height);

/**
 * @brief Allocate the trophy notices and copy the saved trophy flags. Trophies are disabled when the saved flags are damaged or turned off in the settings.
 * @param trophies Trophy conditions.
 * @return Nonzero on success.
 */
s32 construct_battle_trophies(Battle23DAE0Object6* trophies);

#endif
