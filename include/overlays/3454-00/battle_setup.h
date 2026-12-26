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
struct FieldLoaderStorage;
struct BattlePartyObserver;
struct ResidentSoundBankSet;

/** Shows the disc error message, with vtable D_15BEE0 in main data. */
class BattleDiscError : public LibListObject
{
public:
    BattleDiscError();

    virtual ~BattleDiscError();

    /** Run the disc error object for one frame. */
    virtual void update();

    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24[2];
    s32 unk2c[2];
    BattleScreenFade* fade;
    s32 unk38;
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

/** Loads and places everything a battle needs, one step per frame. */
class BattleSetup : public LibListObject
{
public:
#ifdef SO3_BATTLE_3253
    /**
     * @brief Clear the steps, take over the files that the field has already loaded and count what is left to read.
     * @param app Battle app.
     */
    BattleSetup(BattleApp* app);

#endif
    virtual ~BattleSetup();

    /** @brief Run the next step of the setup. */
    virtual void update();

#ifdef SO3_BATTLE_3253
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
    u8 are_enemies_set_up : 1;
    u8 are_enemy_files_ready : 1;
    u8 has_sound_bank : 1;
    u8 has_music_file : 1;
    u8 only_some_enemies_drop : 1;
    u8 is_tutorial_ready : 1;
    u8 are_voices_requested : 1;
    u8 is_halted : 1;
    u8 has_introduced_enemy : 1;
    u8 unk49_bit7 : 1;
    s16 speaker_count;
    s16 loaded_voice_count;
    s16 enemy_count;
    s16 member_count;
    s16 finished_member_count;
    s16 finished_enemy_count;
    s16 member_file_counts[3];
    s16 loaded_member_file_counts[3];
    s16 member_slots[3];
    s16 common_requests[8];
    s16 formation_kinds[4];
    s16 enemy_kinds[4];
    float tallest_enemy_height;
    s32 party_level;
    s32 enemy_level;
    s32 enemy_kind_count;
    float field_left;
    float field_front;
    float field_width;
    float field_depth;
    float transition_time;
    s32 unread_file_count;
    s32 unread_file_size;
    s32 tutorial_request;
    BattleApp* app;
    FieldLoaderStorage* field_files;
    LibBattleSetup* files;
    ResidentSoundBankSet* sound_banks;
    BattleStartVoiceQueue* voice_queue;
    BattlePartyObserver* party_observer;
    void* formation;
    s32 common_allocations[8];
    s32 unpacked_files[30];
    s32 unpacked_allocations[30];
    BattleActor* speakers[2];
    s32 voice_buffers[2];
    s32 file_allocations[26];
    u8 file_states[30];
    s32 read_requests[26];
    s32 decompression_requests[30];
    s32 allocation_tries[30];
    s32 voice_requests[2];
    FieldVec4A member_positions[3];
    FieldVec4A enemy_positions[8];
    float enemy_angles[8];
    u8 file_headers[30][12];
    u8 is_read_from_disc[30];
    u8 unk636;
#else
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
    u8 are_enemies_set_up : 1;
    u8 are_enemy_files_ready : 1;
    u8 has_sound_bank : 1;
    u8 has_music_file : 1;
    u8 only_some_enemies_drop : 1;
    u8 is_tutorial_ready : 1;
    u8 are_voices_requested : 1;
    u8 is_halted : 1;
    u8 has_introduced_enemy : 1;
    u8 unk49_bit7 : 1;
    u8 is_announcer_requested : 1;
    u8 is_announcer_ready : 7;
    u8 unk4b[0x1];
    s16 fighter_intro_step;
    s16 speaker_count;
    s16 loaded_voice_count;
    s16 enemy_count;
    s16 member_count;
    s16 finished_member_count;
    s16 finished_enemy_count;
    s16 member_file_counts[3];
    s16 loaded_member_file_counts[3];
    s16 member_slots[3];
    s16 common_requests[8];
    s16 formation_kinds[4];
    s16 enemy_kinds[4];
    float tallest_enemy_height;
    float fighter_intro_time;
    float fighter_intro_duration;
    s32 party_level;
    s32 enemy_level;
    s32 placed_player_count;
    s32 enemy_kind_count;
    float field_left;
    float field_front;
    float field_width;
    float field_depth;
    float transition_time;
    s32 unread_file_count;
    s32 unread_file_size;
    s32 tutorial_request;
    s32 shown_fighter;
    s32 reserved_packet_block;
    BattleApp* app;
    FieldLoaderStorage* field_files;
    LibBattleSetup* files;
    ResidentSoundBankSet* sound_banks;
    BattleStartVoiceQueue* voice_queue;
    BattlePartyObserver* party_observer;
    void* formation;
    s32 common_allocations[8];
    s32 unpacked_files[30];
    s32 unpacked_allocations[30];
    BattleActor* speakers[2];
    s32 voice_buffers[2];
    s32 file_allocations[26];
    BattleActor* versus_fighters[3];
    u8 file_states;
    u8 unk281;
    u8 unk282[0x16];
    u8 unk298;
    u8 unk299[0x5];
    u8 unk29e[0x2];
    s32 read_requests[26];
    s32 decompression_requests[30];
    s32 allocation_tries[30];
    s32 voice_requests[2];
    FieldVec4A member_positions[3];
    FieldVec4A enemy_positions[8];
    float enemy_angles[8];
    s32 announcer_voice_data;
    s32 announcer_voice_allocation;
    s32 announcer_voice_request;
    s32 announcer_voice_step;
#endif
};

#endif
