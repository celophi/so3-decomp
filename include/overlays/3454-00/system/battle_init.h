#ifndef SO3_OVERLAYS_3454_00_SYSTEM_BATTLE_INIT_H
#define SO3_OVERLAYS_3454_00_SYSTEM_BATTLE_INIT_H

#include "types.h"

struct Battle1E0EF0Object2;
struct Battle1E1020Object3;
struct Battle1E1180Object4;
struct Battle1E1320Object2;
struct Battle1E1630Object4;
struct Battle1E17F0Object3;
struct Battle1E1870Object9;
struct Battle1E2240Object;
struct Battle1E2240Object3;
struct Battle1E2330Object4;
struct BattleData_68_84;

/**
 * @brief Upload the announcer's voice file once it has been read, and free its buffer when the upload is done.
 * @param self Battle setup.
 */
void load_announcer_voice(Battle1E0EF0Object2* self);

/**
 * @brief Choose one of five announcer voice files at random and queue its read.
 * @param self Battle setup.
 */
void queue_announcer_voice(Battle1E1020Object3* self);

/**
 * @brief Show each fighter of a versus battle for a while before it starts, and tell the camera when all have been
 *        shown.
 * @param self Battle setup.
 */
void update_versus_camera(Battle1E1180Object4* self);

/**
 * @brief Free the first loaded file, in the order of a table, that lies in the packet heap. This makes room when a
 *        track pool cannot be created.
 * @param self Battle setup.
 */
void release_packet_heap_file(Battle1E1320Object2* self);

/**
 * @brief When the bonus gauge is full, show the bonuses that are in effect. After 5, 10 and 15 battles won with a
 *        full gauge one more bonus is turned on first, chosen at random from the missing ones.
 * @param self Battle setup; unused.
 */
void announce_battle_bonus(void* self);

/**
 * @brief Read an enemy's behavior settings from its file, splitting each packed id into a kind and a number.
 * @param self Battle setup; unused.
 * @param data Packed settings with their count in front, or null.
 * @param enemy Enemy that receives them.
 */
void read_behavior_settings(void* self, u8* data, Battle1E1630Object4* enemy);

/**
 * @brief Enter the action records of an actor's file into its table, each under its own index. At most 36 are
 *        taken.
 * @param self Battle setup; unused.
 * @param table Table of action records, or null.
 * @param actor Actor, or null.
 */
void register_action_data(void* self, BattleData_68_84* table, Battle1E17F0Object3* actor);

/**
 * @brief Create the enemies of the chosen formation, mark bosses and the enemy that the camera introduces, and
 *        place them for the kind of encounter.
 * @param self Battle setup.
 */
void create_enemies(Battle1E1870Object9* self);

/**
 * @brief Find the battle's formation in the encounter file and list the different enemy kinds that it needs, at
 *        most four.
 * @param self Battle setup.
 * @param encounter Encounter file.
 */
void choose_formation(Battle1E2240Object3* self, Battle1E2240Object* encounter);

/**
 * @brief Allocate the eight character records for the enemies in a random order and set every value in them to
 *        zero.
 * @param self Battle setup.
 */
void create_enemy_records(Battle1E2330Object4* self);

#endif
