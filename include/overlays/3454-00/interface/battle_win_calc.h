#ifndef SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_WIN_CALC_H
#define SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_WIN_CALC_H

#include "types.h"

/**
 * @brief Level a character up as far as its experience allows and list what it has learned.
 * @param unused Not used.
 * @param record Character record.
 * @param equipment Character's equipment record.
 * @param level_gain Receives the number of levels gained.
 * @param sp_gain Receives the SP gained.
 * @param cp_gain Receives the CP gained.
 * @param learned_abilities Receives the learned codes, up to 90; tactical skills are negative.
 * @param learned_count Receives the number of learned codes.
 * @return 1, or 0 if there was no memory.
 */
s32 level_up_character(s32 unused, void* record, void* equipment, s32* level_gain, s32* sp_gain, s32* cp_gain, s32* learned_abilities, s32* learned_count);

#endif
