#ifndef SO3_OVERLAYS_3253_00_SYSTEM_CHARACTER_CLASSES_CREATE_H
#define SO3_OVERLAYS_3253_00_SYSTEM_CHARACTER_CLASSES_CREATE_H

#include "types.h"
#include "overlays/3454-00/battle_records.h"

class BattleEnemyActor;
struct StateF5E10;
struct StateF5E60;

struct RecordF5C;

/**
 * @brief Return the object as it is; an empty constructor.
 * @param record Object.
 * @return The object.
 */
RecordF5C* func_001FCD80(RecordF5C* record);

/**
 * @brief Create the actor class of a party character.
 * @param self Battle setup; unused.
 * @param character_id Character id, 1 to 10.
 * @return The actor, or null.
 */
void* create_party_actor(void* self, s32 character_id);

/**
 * @brief Create the actor of an enemy kind.
 * @param self Object that asks for the actor; not used.
 * @param kind Enemy kind, which selects the class.
 * @return New actor, or null when there is no memory.
 */
BattleEnemyActor* create_enemy_by_id(void* self, u32 kind);

/**
 * @brief Store a value in the last field of a record.
 * @param record Record to update.
 * @param value Value to store.
 * @return The input record.
 */
RecordF5C* func_001FCC80(RecordF5C* record, void* value);

/**
 * @brief Set the first three record fields to -1 and clear the last field.
 * @param record Record to update.
 * @return The input record.
 */
RecordF5C* func_001FCC90(RecordF5C* record);

/**
 * @brief Store a value in the last field of a record.
 * @param record Record to update.
 * @param value Value to store.
 * @return The input record.
 */
RecordF5C* func_001FCCB0(RecordF5C* record, void* value);

/**
 * @brief Set the first three record fields to -1 and clear the last field.
 * @param record Record to update.
 * @return The input record.
 */
RecordF5C* func_001FCCC0(RecordF5C* record);

/**
 * @brief Return a record without changing it.
 * @param record Record to return.
 * @return The input record.
 */
RecordF5C* func_001FCCE0(RecordF5C* record);

/**
 * @brief Store a value in the last field of a record.
 * @param record Record to update.
 * @param value Value to store.
 * @return The input record.
 */
RecordF5C* func_001FCCF0(RecordF5C* record, void* value);

/**
 * @brief Set the first three record fields to -1 and clear the last field.
 * @param record Record to update.
 * @return The input record.
 */
RecordF5C* func_001FCD00(RecordF5C* record);

/**
 * @brief Store a value in the last field of a record.
 * @param record Record to update.
 * @param value Value to store.
 * @return The input record.
 */
RecordF5C* func_001FCD20(RecordF5C* record, void* value);

/**
 * @brief Set the first three record fields to -1 and clear the last field.
 * @param record Record to update.
 * @return The input record.
 */
RecordF5C* func_001FCD30(RecordF5C* record);

/**
 * @brief Store a value in the last field of a record.
 * @param record Record to update.
 * @param value Value to store.
 * @return The input record.
 */
RecordF5C* func_001FCD50(RecordF5C* record, void* value);

/**
 * @brief Set the first three record fields to -1 and clear the last field.
 * @param record Record to update.
 * @return The input record.
 */
RecordF5C* func_001FCD60(RecordF5C* record);

/**
 * @brief Store a value in the last field of a record.
 * @param record Record to update.
 * @param value Value to store.
 * @return The input record.
 */
RecordF5C* func_001FCD90(RecordF5C* record, void* value);

/**
 * @brief Set the first three record fields to -1 and clear the last field.
 * @param record Record to update.
 * @return The input record.
 */
RecordF5C* func_001FCDA0(RecordF5C* record);

/**
 * @brief Store a value in the last field of a record.
 * @param record Record to update.
 * @param value Value to store.
 * @return The input record.
 */
RecordF5C* func_001FCDC0(RecordF5C* record, void* value);

/**
 * @brief Set the first three record fields to -1 and clear the last field.
 * @param record Record to update.
 * @return The input record.
 */
RecordF5C* func_001FCDD0(RecordF5C* record);

/**
 * @brief Store a value in the last field of a record.
 * @param record Record to update.
 * @param value Value to store.
 * @return The input record.
 */
RecordF5C* func_001FCE10(RecordF5C* record, void* value);

/**
 * @brief Store a value in the last field of a record.
 * @param record Record to update.
 * @param value Value to store.
 * @return The input record.
 */
RecordF5C* func_001FCE20(RecordF5C* record, void* value);

/**
 * @brief Set the first three record fields to -1 and clear the last field.
 * @param record Record to update.
 * @return The input record.
 */
RecordF5C* func_001FCE30(RecordF5C* record);

/**
 * @brief Set the first three record fields to -1 and clear the last field.
 * @param record Record to update.
 * @return The input record.
 */
RecordF5C* func_001FCE50(RecordF5C* record);

/**
 * @brief Clear the status byte in each of four state entries.
 * @param state Object containing the entries.
 */
void func_001F5E10(StateF5E10* state);

/**
 * @brief Clear several state fields and reset one index to -1.
 * @param state Object containing the fields.
 */
void func_001FCDF0(StateF5E60* state);

#endif
