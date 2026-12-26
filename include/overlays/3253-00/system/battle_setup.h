#ifndef SO3_OVERLAYS_3253_00_SYSTEM_BATTLE_SETUP_H
#define SO3_OVERLAYS_3253_00_SYSTEM_BATTLE_SETUP_H

#include "types.h"
#include "overlays/3454-00/battle_records.h"

class BattleSetup;
struct BattleData_18;
struct Battle1EE5A0Actor;
struct BattleIndexedData;
struct CachedDescriptorF2520;
struct BattleIndexedDataBlock;

/**
 * @brief Set up the next member of the party once its files are loaded. After the last one, start the party's
 *        actors and upload the sound banks.
 * @param self Battle setup.
 */
void set_up_next_party_member(BattleSetup* self);

/**
 * @brief Set up one enemy once the enemy files are loaded. After the last one, place the party, choose up to two
 *        members that speak at the start and work out the bonus rate from the difference between the average
 *        levels.
 * @param self Battle setup.
 */
void set_up_next_enemy(BattleSetup* self);

/**
 * @brief Set the stage up once its file is loaded, keep its limits and create the effects that belong to the
 *        ground.
 * @param self Battle setup.
 */
void set_up_stage(BattleSetup* self);

/**
 * @brief Upload the battle's common sounds and unpack the common file: images, item effects, magic data, messages
 *        and the faces of the three party members, which are put together into one texture.
 * @param self Battle setup.
 */
void load_common_file(BattleSetup* self);

/**
 * @brief Move every file of the battle one step on: read, unpack, ready. The encounter file also decides which
 *        enemies are created and which of its entries are unpacked.
 * @param self Battle setup.
 */
void update_file_loading(BattleSetup* self);

/**
 * @brief Queue the reads of the battle files that are not in memory yet, at most five per call. A versus battle
 *        also queues the announcer's voice.
 * @param self Battle setup.
 */
void queue_battle_files(BattleSetup* self);

/**
 * @brief Read what kind of battle this is from the battle setup, choose its music, start tutorial or versus mode,
 *        and create the records of the party and the enemies.
 * @param self Battle setup.
 */
void read_battle_settings(BattleSetup* self);

/**
 * @brief Load the lines that up to two party members say at the start of the battle, and start their queue when the
 *        camera is ready. A versus battle has no such lines.
 * @param self Battle setup.
 */
void load_start_voices(BattleSetup* self);

/**
 * @brief Start the screen transition into the battle once the first actors are ready, choose the opening of the
 *        camera, and count the transition's time down. A versus battle also gets its start banner.
 * @param self Battle setup.
 */
void update_battle_transition(BattleSetup* self);

/**
 * @brief Upload the battle's own sound file, if it has one, and free its buffer when the upload is done.
 * @param self Battle setup.
 */
void load_battle_sound_bank(BattleSetup* self);

/**
 * @brief Stop the current music, play the battle's own and free its file buffer once it has started.
 * @param self Battle setup.
 */
void start_battle_music(BattleSetup* self);

/**
 * @brief Run the battle's setup for one frame: load files, create the track pools, the stage and the actors, play
 *        the transition, music and voices, then create the HUD. When all is ready the battle kernel starts and the
 *        setup deletes itself.
 * @param self Battle setup.
 */
void update_battle_setup(BattleSetup* self);

/**
 * @brief Change an enemy's battle values for the difficulty of the game. Difficulty 1 leaves them as they are. HP,
 *        MP, attack and defense are at least one afterwards.
 * @param self Battle setup; unused.
 * @param enemy Enemy.
 */
void scale_enemy_for_difficulty(void* self, Battle1EE5A0Actor* enemy);

/**
 * @brief Get the first word that belongs to an entry in the table of a file of indexed data.
 * @param data Indexed data.
 * @param index Entry.
 * @return The word, or -1 when there is no such entry.
 */
s32 get_indexed_entry_header(BattleIndexedData* data, s32 index);

/**
 * @brief Get an entry's address from a file of indexed data.
 * @param self Indexed data.
 * @param index Entry.
 * @return The entry, or zero when there is none.
 */
s32 battle_get_indexed_entry(BattleIndexedData* self, s32 index);

/**
 * @brief Point indexed data at a loaded block and remember the number of entries.
 * @param data Indexed data to fill.
 * @param block Loaded block.
 */
void set_indexed_data(CachedDescriptorF2520* data, BattleIndexedDataBlock* block);

/** @brief Search for the largest block the heap can give, and free every block it tries. */
void probe_largest_free_block();

/**
 * @brief Allocate a block and free it again.
 * @param size Size in bytes.
 */
void probe_block(s32 size);

#endif
