#ifndef SO3_OVERLAYS_3253_00_SYSTEM_BATTLE_INIT_H
#define SO3_OVERLAYS_3253_00_SYSTEM_BATTLE_INIT_H

#include "types.h"

struct Battle1E1630Object4;
struct BattleDataFile;

/**
 * @brief Read an enemy's behavior settings from its file, splitting each packed id into a kind and a number.
 * @param self Battle setup; unused.
 * @param data Packed settings with their count in front, or null.
 * @param enemy Enemy that receives them.
 */
void read_behavior_settings(void* self, u8* data, Battle1E1630Object4* enemy);

#endif
