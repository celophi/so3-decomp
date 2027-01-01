#ifndef SO3_OVERLAY_3454_BATTLE_SETUP_H
#define SO3_OVERLAY_3454_BATTLE_SETUP_H

#include "types.h"
#include "overlays/lib/clip_region.h"

class BattleScreenFade;
class BattleActor;
class BattleStartVoiceQueue;
class LibBattleSetup;
class ResidentHeap;
class BattleApp;
struct BattleIndexedDataBlock;
struct FieldLoaderStorage;
class BattlePartyObserver;
struct ResidentSoundBankSet;

/** Shows the disc error message, with vtable D_15BEE0 in main data. */
class BattleDiscError : public LibListObject
{
public:
    BattleDiscError();

    virtual ~BattleDiscError();

    /** Run the disc error object for one frame. */
    virtual void update();

    s32 step;
    s32 is_archive_panel_shown;
    s32 unk1c;
    s32 unk20;
    s32 panels[2];
    s32 texts[2];
    BattleScreenFade* fade;
    s32 error_kind;
    u8 unk3c[0x4];
};

/** Creates the objects of the battle system, one step per frame, with vtable D_15BE90 in main data. */
class BattleSystemSetup : public LibListObject
{
public:
    /**
     * @brief Start at the first step.
     * @param app Battle app, kept for the setup steps.
     */
    BattleSystemSetup(BattleApp* app);

    virtual ~BattleSystemSetup();

    /**
     * @brief Report the default list kind.
     * @return Zero.
     */
    virtual s32 get_default_list_kind();

    /**
     * @brief Run the next step of the system setup and keep the screen transition moving. The last step starts the
     *        battle setup and deletes this object.
     */
    virtual void update();

    /**
     * @brief Set up the renderer and the scene camera, then create the managers that the battle app holds and the
     *        three layers of the HUD.
     */
    void create_managers();

    /**
     * @brief Move the battle files that are already loaded out of the way: first all to low memory, then all to high
     *        memory, about one megabyte per call. This leaves the free memory in one piece.
     * @return Whether all files have been moved.
     */
    bool compact_loaded_files();

    /**
     * @brief Give the packet heap its memory, trying up to eight layouts of one to four blocks, and give the field's
     *        heap a block of its own. When no layout fits, the battle runs without a packet heap.
     */
    void create_packet_heap();

    /**
     * @brief Copy the battle files that are already loaded into the packet heap, about one megabyte per call.
     * @return Whether all files are copied or the heap has taken as much as it may.
     */
    u8 move_files_to_packet_heap();

    /** @brief Load the system messages, then create the disc error panel and the object that sets the battle up. */
    void start_battle_setup();

    s32 step;
    s32 file_step;
    s32 file_index;
    s32 unk20;
    s32 common_file_key;
    s32 sound_bank_key;
    BattleApp* app;
    s32 common_file_block;
    s32 sound_bank_block;
    ResidentHeap* packet_heap;
    u8 are_files_moved;
    u8 has_common_file;
    u8 has_sound_bank;
    u8 has_large_enemy_file;
#ifndef SO3_BATTLE_3253
    u8 needs_small_field_heap;
#endif

private:
    /**
     * @brief Run the current step of the copy into the packet heap.
     * @param app App that counts the memory in use.
     * @param files Loaded battle files.
     * @param is_done Set when all files are copied or the heap has taken as much as it may.
     */
    inline void copy_files_step(BattleApp* app, LibBattleSetup* files, bool& is_done);
};

/** One enemy formation of an encounter file: which enemies take part and where they stand. */
struct BattleFormation
{
    u8 number;
    u8 target_choice_chance;
    u8 unk02[0x2];
    u16 kinds[4];
    u16 enemy_ids[8];
    u8 positions[8][2];
};

/** First entry of an encounter file. */
struct BattleFormationList
{
    u32 count;
    BattleFormation formations[1];
};

/** Loads and places everything a battle needs, one step per frame. */
class BattleSetup : public LibListObject
{
public:
    /** What the setup is working on; it only moves on when the step is done. */
    enum Step
    {
        STEP_READ_SETTINGS,
        STEP_CREATE_TRACK_POOLS,
        STEP_LOAD_COMMON_FILE,
        STEP_SET_UP_STAGE,
        STEP_SET_UP_ENEMIES,
        STEP_SET_UP_PARTY,
        STEP_WAIT_FOR_ACTORS,
        STEP_CREATE_HUD,
        STEP_START_BATTLE
    };

    enum MusicStep
    {
        MUSIC_CHECK_CURRENT,
        MUSIC_STOP_CURRENT,
        MUSIC_PLAY,
        MUSIC_FREE_FILE,
        MUSIC_DONE
    };

    enum VoiceStep
    {
        VOICE_QUEUE_FILES,
        VOICE_WAIT_FOR_FILES,
        VOICE_DONE
    };

    enum CommonFileStep
    {
        COMMON_FILE_QUEUE_ENTRIES,
        COMMON_FILE_WAIT_FOR_ENTRIES,
        COMMON_FILE_DONE = 0xFF
    };

    /** Steps of a sound file's way to the sound system. */
    enum SoundStep
    {
        SOUND_START_UPLOAD,
        SOUND_WAIT_FOR_UPLOAD,
        SOUND_DONE,
        SOUND_NOT_NEEDED = 0xFF
    };

    enum TutorialStep
    {
        TUTORIAL_NONE,
        TUTORIAL_QUEUE_FILE,
        TUTORIAL_WAIT_FOR_FILE
    };

#ifndef SO3_BATTLE_3253
    enum AnnouncerStep
    {
        ANNOUNCER_WAIT_FOR_FILE,
        ANNOUNCER_START_UPLOAD,
        ANNOUNCER_WAIT_FOR_UPLOAD
    };

#endif
    /** What happens to a battle file, with the names that the debug build shows for it. */
    enum FileState
    {
        FILE_STATE_NONE,
        FILE_STATE_READ_WAIT,
        FILE_STATE_DEC_INIT,
        FILE_STATE_DEC_WAIT,
        FILE_STATE_COMPLETE
    };

    enum
    {
        MEMBER_COUNT = 3,
        ENEMY_COUNT = 8,
        ENEMY_KIND_COUNT = 4,
        SPEAKER_COUNT = 2,
        FILES_PER_MEMBER = 7,
        COMMON_ENTRY_COUNT = 8,
        SOUND_STREAM_SLOT = 7,
        GRID_UNIT = 40,
        // The files that the encounter file holds, one per enemy kind, follow the battle's own files.
        FILE_ENEMY_KINDS = 26,
        FILE_SLOT_COUNT = FILE_ENEMY_KINDS + ENEMY_KIND_COUNT,
#ifdef SO3_BATTLE_3253
        FILE_HEADER_SIZE = 12
#endif
    };

    /** What the entries of the common file hold; the first is a pack itself. */
    enum CommonEntry
    {
        COMMON_ENTRY_ARCHIVE,
        COMMON_ENTRY_ITEM_NAMES,
        COMMON_ENTRY_TECHNIQUE_NAMES,
        COMMON_ENTRY_CHARACTER_NAMES,
        COMMON_ENTRY_MESSAGES,
        COMMON_ENTRY_TEXTURE,
        COMMON_ENTRY_SOUNDS,
        COMMON_ENTRY_FACES
    };

    /**
     * @brief Clear the steps, take over the files that the field has already loaded and count what is left to read.
     * @param app Battle app.
     */
    BattleSetup(BattleApp* app);

    virtual ~BattleSetup();

    /** @brief Run the setup for one frame, and start the battle and delete the setup when everything is ready. */
    virtual void update();

#ifndef SO3_BATTLE_3253
    /** @brief Upload the announcer's voice file once it has been read, and free its buffer when the upload is done. */
    void load_announcer_voice();

    /** @brief Choose one of five announcer voice files at random and queue its read. */
    void queue_announcer_voice();

    /** @brief Show each fighter of a versus battle for a while before it starts. */
    void update_versus_camera();

#endif
    /** @brief Free the first loaded file that lies in the packet heap, to make room for a track pool. */
    void release_packet_heap_file();

    /** @brief Show the bonuses that are in effect when the bonus gauge is full, and sometimes turn one more on. */
    void announce_battle_bonus();

    /** @brief Create the enemies of the chosen formation and place them for the kind of encounter. */
    void create_enemies();

    /**
     * @brief Find the battle's formation in the encounter file and note the enemy kinds that it needs.
     * @param formations Encounter file's list of formations.
     */
    void choose_formation(BattleFormationList* formations);

    /** @brief Create an empty record for each enemy that a battle can have. */
    void create_enemy_records();

    /** @brief Copy the records and equipment of the party for the battle. */
    void copy_party_records();

    /**
     * @brief Set an actor up from its file: settings, model, motions, action records and place.
     * @param file The actor's file.
     * @param handle Block that the file lies in.
     * @param is_enemy Zero for a party member, one for an enemy.
     * @param index Index among the party members or enemies.
     * @param resource_id Character or enemy id; unused.
     * @param member_index Party member whose sounds are registered; -1 for an enemy.
     * @param copies_motions Whether the motions get a block of their own.
     */
    void set_up_actor(BattleIndexedDataBlock* file, s32 handle, s16 is_enemy, s32 index, s32 resource_id, s32 member_index, s32 copies_motions);

    /** @brief Create the stage and the members of the party. */
    void create_stage_and_party();

    /** @brief Set up the next member of the party once its files are loaded. */
    void set_up_next_party_member();

    /** @brief Set up the next enemy once the enemy files are loaded; after the last one, place the party. */
    void set_up_next_enemy();

    /** @brief Set up the stage once its file is loaded, and create the dust of its ground. */
    void set_up_stage();

    /** @brief Upload the battle's common sounds, and unpack and hand out the common file. */
    void load_common_file();

    /** @brief Move every file of the battle on by one FileState when it's ready for it. */
    void update_file_loading();

    /** @brief Queue the reads of the battle files that are not in memory yet, at most five per call. */
    void queue_battle_files();

    /** @brief Take over the battle's settings, and create the records of the party and the enemies. */
    void read_battle_settings();

    /** @brief Load the lines that up to two party members say at the start of the battle. */
    void load_start_voices();

    /** @brief Start the screen transition into the battle once the first actors are ready, and count its time down. */
    void update_battle_transition();

    /** @brief Upload the battle's own sound file, if it has one, and free its buffer when the upload is done. */
    void load_battle_sound_bank();

    /** @brief Stop the current music, play the battle's own and free its file buffer once it has started. */
    void start_battle_music();

    /**
     * @brief Change an enemy's battle values for the difficulty of the game.
     * @param enemy Enemy.
     */
    void scale_enemy_for_difficulty(BattleActor* enemy);

    s32 unk14;
    s32 step;
    s32 loading_member;
    s32 unk20;
    s32 music_step;
    s32 unk28[3];
    s32 voice_step;
    s32 unk38[3];
    u8 common_file_step;
    u8 common_sound_step;
    u8 sound_bank_step;
    u8 tutorial_step;
    u8 is_transition_started : 1;
    u8 is_transition_finished : 1;
    u8 are_files_read : 1;
    u8 are_files_ready : 1;
    u8 are_files_queued : 1;
    u8 are_speakers_chosen : 1;
    u8 can_start_transition : 1;
    u8 are_enemy_files_ready : 1;
    u8 has_uploaded_sound_bank : 1;
    u8 is_starting_music : 1;
    u8 only_some_enemies_drop : 1;
    u8 is_tutorial_ready : 1;
    u8 are_voices_requested : 1;
    u8 is_halted : 1;
    u8 has_introduced_enemy : 1;
#ifdef SO3_BATTLE_3253
    u8 unk49_bit7 : 1;
#else
    u8 shows_fighters : 1;
    u8 is_announcer_requested : 1;
    u8 is_announcer_ready : 1;
    u8 unk4a_bit2 : 6;
    u8 unk4b;
    s16 fighter_intro_step;
#endif
    s16 speaker_count;
    s16 loaded_voice_count;
    s16 enemy_count;
    s16 member_count;
    s16 finished_member_count;
    s16 finished_enemy_count;
    s16 member_file_counts[MEMBER_COUNT];
    s16 loaded_member_file_counts[MEMBER_COUNT];
    s16 member_slots[MEMBER_COUNT];
    s16 common_requests[COMMON_ENTRY_COUNT];
    s16 formation_kinds[ENEMY_KIND_COUNT];
    s16 enemy_kinds[ENEMY_KIND_COUNT];
    float tallest_enemy_height;
#ifndef SO3_BATTLE_3253
    float fighter_intro_time;
    float fighter_intro_duration;
#endif
    s32 party_level;
    s32 enemy_level;
#ifndef SO3_BATTLE_3253
    s32 placed_player_count;
#endif
    s32 enemy_kind_count;
    float field_left;
    float field_front;
    float field_width;
    float field_depth;
    float transition_time;
    s32 unread_file_count;
    s32 unread_file_size;
    s32 tutorial_request;
#ifndef SO3_BATTLE_3253
    s32 shown_fighter;
    s32 reserved_packet_block;
#endif
    BattleApp* app;
    FieldLoaderStorage* field_files;
    LibBattleSetup* files;
    ResidentSoundBankSet* sound_banks;
    BattleStartVoiceQueue* voice_queue;
    BattlePartyObserver* party_observer;
    BattleFormation* formation;
    s32 common_allocations[COMMON_ENTRY_COUNT];
    s32 unpacked_files[FILE_SLOT_COUNT];
    s32 unpacked_allocations[FILE_SLOT_COUNT];
    BattleActor* speakers[SPEAKER_COUNT];
    s32 voice_buffers[SPEAKER_COUNT];
    s32 file_allocations[FILE_ENEMY_KINDS];
#ifndef SO3_BATTLE_3253
    BattleActor* versus_fighters[MEMBER_COUNT];
#endif
    u8 file_states[FILE_SLOT_COUNT];
    s32 read_requests[FILE_ENEMY_KINDS];
    s32 decompression_requests[FILE_SLOT_COUNT];
    s32 allocation_tries[FILE_SLOT_COUNT];
    s32 voice_requests[SPEAKER_COUNT];
    FieldVec4A member_positions[MEMBER_COUNT];
    FieldVec4A enemy_positions[ENEMY_COUNT];
    float enemy_angles[ENEMY_COUNT];
#ifdef SO3_BATTLE_3253
    u8 file_headers[FILE_SLOT_COUNT][FILE_HEADER_SIZE];
    u8 is_read_from_disc[FILE_SLOT_COUNT];
    u8 unk636;
#else
    s32 announcer_voice_data;
    s32 announcer_voice_allocation;
    s32 announcer_voice_request;
    s32 announcer_voice_step;
#endif

private:
    /** @brief Show the banner for a battle that starts with an advantage or a disadvantage. */
    inline void show_encounter_banner();

    /**
     * @brief Check whether the party comments on how the battle started.
     * @return False for a normal start, and for an ambush where only some enemies drop in.
     */
    inline bool has_special_start();

    /**
     * @brief Allocate a block from the packet heap, or from the top of the memory when there is none.
     * @param heap Packet heap, or null.
     * @param size Size in bytes.
     * @return The block, or zero.
     */
    inline s32 allocate_block(ResidentHeap* heap, u32 size);

    /**
     * @brief Free a file's block, and forget the file.
     * @param files Battle files that the field keeps.
     * @param slot File whose block is freed.
     * @param entry File that is forgotten.
     */
    inline void release_file(LibBattleSetup* files, s32 slot, s32 entry);

    /** @brief Create the eight pools of animation tracks, and free loaded files when one doesn't fit. */
    inline void create_track_pools();

    /** @brief Hand over to the normal camera and create the HUD. */
    inline void create_hud();

    /** @brief Start the battle: run its kernel, let ambushing enemies drop and set everyone's fury. */
    inline void start_battle();

    /** @brief Read the file of a tutorial battle. */
    inline void load_tutorial_file();

#ifdef SO3_BATTLE_3253
    /** @brief Show what happens to each battle file and the first bytes of it. */
    inline void print_file_states();
#endif
};

#endif
