#ifndef SO3_OVERLAYS_3454_00_SYSTEM_DATA_UTILITY_H
#define SO3_OVERLAYS_3454_00_SYSTEM_DATA_UTILITY_H

#include "types.h"

struct Battle1E7F00Object12;
struct BattleIndexedDataBlock;

/**
 * @brief Set an actor up from its file: settings, model, motions, action records and place. A party member also
 *        gets the files of its six battle skills.
 * @param self Battle setup.
 * @param file The actor's file.
 * @param handle Block that the file lies in.
 * @param is_enemy Zero for a party member, one for an enemy.
 * @param index Index among the party members or enemies.
 * @param resource_id Character or enemy id; unused.
 * @param member_index Party member whose sounds are registered; -1 for an enemy.
 * @param copies_motions Whether the motions get a block of their own.
 */
void set_up_actor(Battle1E7F00Object12* self, BattleIndexedDataBlock* file, s32 handle, s16 is_enemy, s32 index, s32 resource_id, s32 member_index, s32 copies_motions);

#endif
