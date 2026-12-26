#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_MAGIC_MANAGER_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_MAGIC_MANAGER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

struct Battle264740Object;
struct Battle2647C0Object3;
struct Battle264A70Object9;
struct Battle264D20Object;
struct Battle264D20Object2;
struct Battle264D50Object2;
struct Battle264E00Object;
class BattleActor;

/**
 * @brief Free a magic slot.
 * @param self Magic manager.
 * @param slot Slot to free, from 0 to 3.
 */
void release_magic_slot(Battle264740Object* self, s32 slot);

/**
 * @brief Return whether the magic in a slot has ended.
 * @param slot Magic slot.
 * @param manager Magic manager.
 * @return Nonzero if it has.
 */
s32 is_magic_slot_finished(s32 slot, void* manager);

/**
 * @brief Start the magic with the given number on a list of targets.
 * @param self Magic manager.
 * @param kind Kind of the magic.
 * @param caster Actor that casts it.
 * @param targets Actors it is aimed at.
 * @param target_count Number of targets.
 * @param data Loaded data of the magic.
 * @param unused Unused.
 * @return Magic slot, or -1 if it could not be started.
 */
s32 start_magic(Battle2647C0Object3* self, s32 kind, void* caster, void* targets, s32 target_count, void* data, s32 unused);

/**
 * @brief Start the magic with the given number on one target.
 * @param self Magic manager.
 * @param kind Kind of the magic.
 * @param caster Actor that casts it.
 * @param target Target of the magic.
 * @param data Loaded data of the magic.
 * @param unused Passed on.
 * @return Magic slot, or -1 if it could not be started.
 */
s32 start_magic_on_target(void* self, s32 kind, void* caster, s32 target, void* data, s32 unused);

/**
 * @brief Reserve a magic slot and start to read the data of a magic.
 *
 * A magic file holds one part per caster, found by the caster's voice number. The first part is used when there
 * is none for it.
 *
 * @param self Magic manager.
 * @param caster Actor that casts the magic.
 * @param kind Kind of the magic.
 * @return Reserved magic slot, or -1 if there is no slot or no memory.
 */
s32 queue_magic_file(Battle264A70Object9* self, BattleActor* caster, s32 kind);

/**
 * @brief Store the table with the parts of one magic file.
 * @param self Magic manager.
 * @param index Magic number, starting at 0.
 * @param table Table entry of the common file; its last part only marks the end.
 */
void set_magic_file_table(Battle264D20Object* self, s32 index, Battle264D20Object2* table);

/**
 * @brief Read the table entry of a symbol.
 * @param unused Unused.
 * @param symbol Symbol number, from 1 to 29.
 * @param settings Receives the entry.
 * @return 1 if the number is valid, otherwise 0.
 */
s32 read_magic_settings(s32 unused, s32 symbol, Battle264D50Object2* settings);

/**
 * @brief Return whether none of the four magic scripts is at work.
 * @param self Magic manager.
 * @return 1 if all are idle, otherwise 0.
 */
s32 are_magic_scripts_idle(Battle264E00Object* self);

#endif
