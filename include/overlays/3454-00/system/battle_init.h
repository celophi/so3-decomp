#ifndef SO3_OVERLAYS_3454_00_SYSTEM_BATTLE_INIT_H
#define SO3_OVERLAYS_3454_00_SYSTEM_BATTLE_INIT_H

#include "types.h"

class BattleGiantBatActor;

struct Battle1E17F0Object3;

struct BattleDataFile;

/**
 * @brief Read an enemy's behavior settings from its file, splitting each packed id into a kind and a number.
 * @param self Battle setup; unused.
 * @param data Packed settings with their count in front, or null.
 * @param enemy Enemy that receives them.
 */
void read_behavior_settings(void* self, u8* data, BattleGiantBatActor* enemy);

/**
 * @brief Enter the action records of an actor's file into its table, each under its own index. At most 36 are
 *        taken.
 * @param self Battle setup; unused.
 * @param table Table of action records, or null.
 * @param actor Actor, or null.
 */
void register_action_data(void* self, BattleDataFile* table, Battle1E17F0Object3* actor);

#endif
