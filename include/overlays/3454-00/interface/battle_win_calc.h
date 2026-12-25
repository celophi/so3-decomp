#ifndef SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_WIN_CALC_H
#define SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_WIN_CALC_H

#include "types.h"

struct Battle252100Object2;
struct Battle252100Object3;
struct Battle252100Object4;
struct Battle252100Object5;
struct Battle252100Object6;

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
s32 level_up_character(s32 unused, void* record, void* equipment, Battle252100Object2* level_gain, Battle252100Object3* sp_gain, Battle252100Object4* cp_gain, Battle252100Object5* learned_abilities, Battle252100Object6* learned_count);

#endif
