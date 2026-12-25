#ifndef SO3_OVERLAYS_3454_00_SYSTEM_CHARACTER_RECORDS_H
#define SO3_OVERLAYS_3454_00_SYSTEM_CHARACTER_RECORDS_H

#include "types.h"

struct Battle1E2330Object3;
struct Battle1E5920Object5;
struct Battle1E5B90Object;
struct LibCharacterRecord;

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_001E3BE0(const LibCharacterRecord* record, s32 agility);

/**
 * @brief Store the base fury, limited to 0 to 100 and kept in sixteenths.
 * @param record Character record.
 * @param base_fury New base fury.
 * @return The limited value.
 * TODO: My guess is that this is the base value, because it sits in front of the maximum and the current fury.
 */
float func_001E46A0(Battle1E2330Object3* record, float base_fury);

/**
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
s32 func_001E4CC0(const LibCharacterRecord* record, s32 mp);

/**
 * @brief Limit HP to 99999, or to 99999999 for the characters with higher limits.
 * @param record Character record.
 * @return Limited HP.
 */
s32 limit_hp_by_type(const LibCharacterRecord* record, s32 mp);

/**
 * @brief Store the flags after checking the checksum of flags and experience.
 * @param record Character record.
 * @param flags Flags to store.
 * @return Stored flags, or five for an invalid checksum.
 */
s32 lib_character_set_flags(LibCharacterRecord* record, s32 flags);

/**
 * @brief Set which limits apply to a character's values.
 * @param record Character record.
 * @param limit_type New limit type.
 * @return The new limit type.
 */
s16 lib_character_set_stat_limit_type(void* record, s16 limit_type);

/**
 * @brief Set the character that a record belongs to.
 * @param record Character record.
 * @param character_id New character id.
 * @return The new id.
 */
s16 lib_character_set_character_id(void* record, s16 character_id);

/**
 * @brief Give the battle its own copies of the party's records and equipment, in blocks allocated in a random
 *        order.
 * @param self Battle setup.
 */
void copy_party_records(Battle1E5920Object5* self);

/**
 * @brief Read an actor's settings from its file: size, look limits and footsteps, and for an enemy also its levels,
 *        battle values, rewards and tactics.
 * @param self Battle setup; unused.
 * @param actor Actor.
 * @param source Settings from the actor's file.
 * @param is_enemy Zero for a party member, else an enemy.
 */
void read_actor_settings(void* self, Battle1E5B90Object* actor, const u8* source, s16 is_enemy);

#endif
