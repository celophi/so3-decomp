#ifndef SO3_OVERLAY_3454_BATTLE_SETUP_H
#define SO3_OVERLAY_3454_BATTLE_SETUP_H

#include "types.h"
#include "overlays/lib/clip_region.h"

#ifdef SO3_BATTLE_3253
class BattleStartVoiceQueue;
class LibBattleSetup;
struct BattleApp;
struct BattleFieldFiles;
struct BattlePartyObserver;
struct ResidentSoundBankSet;
#endif

class Battle1F3320Object;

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
    Battle1F3320Object* unk34;
    s32 unk38;
    u8 unk3c[0x4];
};

/** Creates the objects of the battle system, one step per frame, with vtable D_15BE90 in main data. */
class BattleSystemSetup : public LibListObject
{
public:
    BattleSystemSetup(s32 app);

    virtual ~BattleSystemSetup();

    /** Report zero; the base class's answer. */
    virtual s32 get_default_list_kind();

    /** Run the next step of the system setup and keep the screen transition moving. The last step starts the */
    virtual void update();

    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x8];
    s32 unk2c;
    u8 unk30[0x8];
    s32 unk38;
    s8 unk3c;
    s8 unk3d;
    s8 unk3e;
    s8 unk3f;
    s8 unk40;
    u8 unk41[0x3];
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
    BattleFieldFiles* field_files;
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
    u8 unk14[0x4CC];
#endif
};

#endif
