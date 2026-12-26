#ifndef SO3_OVERLAYS_3454_00_BATTLE_DATA_H
#define SO3_OVERLAYS_3454_00_BATTLE_DATA_H

#include "types.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/battle_camera.h"

class BattleRadar;
class BattleMemberPanels;
class BattleHitCounter;
class BattleWordPopups;
class BattleTutorial;
class LibDisplay;
class LibProtectedValues;
struct LibSystemSettings;
class BattleEndFileLoader;
struct BattleMenuWindows;
class BattleCooldownIcons;
struct BattleImageTable;
class BattleStage;

struct Battle220790Object2;
struct Battle3BE670Object;
struct BattleImageRegion;

class BattleBonusGauge;
struct BattleIndexedData;
struct BattleIndexedDataBlock;
struct BattleTrophies;
class LibCamera;
struct LibCharacterRecord;

struct LibWidget;

class BattleActor;
class BattleItemEffectPlayer;
class BattleMagicScript;

/** Object at 0x18, then 0xC0, then 0x4 of the shared battle state. */
struct BattleTailLineModelData
{
    u8 unk00[0x14];
    s32 unk14;
};

/** Object at 0x18, then 0xE4, then 0x0 of the shared battle state. */
struct BattleClutChangerModel
{
#ifdef SO3_BATTLE_3253
    u8 unk00[0x210];
#else
    u8 unk00[0x220];
#endif
    void* unk220;
};

/** Object at 0x18, then 0x18 of the shared battle state. */
struct BattleKernel
{
#ifdef SO3_BATTLE_3253
    u8 unk00[0x5C];
#else
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x20];
#endif
    BattleActor* targets;
#ifndef SO3_BATTLE_3253
    u8 unk78[0x4];
#endif
    s32 item_target;
#ifdef SO3_BATTLE_3253
    u8 unk80[0x20];
#else
    u8 unk80[0x30];
#endif
    float unkb0;
#ifdef SO3_BATTLE_3253
    u8 escape_view_time[0x20];
#else
    u8 escape_view_time[0x28];
#endif
    s32 selection_kind;
    s32 selectable_targets;
    u8 light_attack_buttons[0x10];
    union
    {
        u8 unkf4;
        struct
        {
            u8 can_switch_member : 1;
            u8 is_selecting_item_target : 1;
            u8 is_item_target_chosen : 1;
            u8 can_open_menu : 1;
            u8 is_strategy_page_open : 1;
            u8 is_interface_closed : 3;
        } unkf4_bits;
    u8 unkf5[0x3];
    };
};

struct Battle2645D0Object2;

/** Runs up to four magic scripts, with vtable D_15EF70 in main data. */
class BattleMagicManager : public LibListObject
{
public:
    BattleMagicManager(s32 file_reader);

    virtual ~BattleMagicManager();

    /** Advance the four magic slots: hand over files that have been read, and notice magic that has ended. */
    virtual void update();

    void* unk14;
    u8 unk18[0x74];
    Battle2645D0Object2* scripts[4];
    s8 unk9c[4];
    s8 unka0[1];
    u8 unka1[0x3];
    s32 unka4[1];
    u8 unka8[0xA];
    u16 unkb2[1];
    u8 unkb4[0x3C];
    s32 unkf0;
};

/** Object at 0x18, then 0x6C of the shared battle state. */
struct BattleStageHolder
{
    u8 unk00[0x78];
    BattleStage* stage;
};

/** Object at 0x18, then 0x70 of the shared battle state. */
struct BattleCharacterManager
{
    FieldVec4A unk00;
    u8 unk10[0x68];
    BattleActor* actors[11];
    s32 files[1];
    u8 unka8[0x54];
    void* unkfc;
    u8 unk100[0x4];
    void* unk104;
    u8 unk108[0x8];
    s32 unk110;
    void* unk114;
    void* unk118;
    u8 unk11c[0xF];
    s8 unk12b;
    s8 unk12c;
    u8 unk12d[0x3];
    s32 unk130;
    s32 party_count;
    s32 enemy_count;

    /**
     * @brief Return the enemy count.
     * @return Current value.
     */
    s32 get_enemy_count() const
    {
        return enemy_count;
    }
};

struct BattleMenuWindows;

/** Handles the menu buttons in battle, with vtable D_15DA70 in main data. */
class BattleMenuControl : public LibListObject
{
public:
    BattleMenuControl();

    virtual ~BattleMenuControl();

    /** Open the battle menu, wait until it closes, and carry out what was chosen: use an item, cast symbology, */
    virtual void update();

    u8 step;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    void* unk18;
    s32 texture_buffer;
    BattleMenuWindows* windows;
};

/** Object at 0x18, then 0xB4 of the shared battle state. */
struct BattleEffectManager
{
    u8 unk0[0x50];
    BattleSlotMask unk50;
    u8 unk5c[0x8];
    void* unk64;
    u8 unk68[0xC];
    void* unk74;
    void* unk78;
    u8 unk7c[0x10];
    s32 unk8c;
    s8 is_accepting;
    s8 inserts_first;
#ifdef SO3_BATTLE_3253
    s8 records_caller;
    u8 unk93;
    void* return_addresses;
    u8 unk98[0x163];
#else
    u8 unk92[0x169];
#endif
    s8 unk1fb;
};

/** Object at 0x18, then 0xC0 of the shared battle state. */
struct BattleTailLines
{
    Battle3BE670Object* unk00;
    BattleTailLineModelData* unk04;
};

/** Object at 0x18, then 0xE4 of the shared battle state. */
struct BattleClutChanger
{
    BattleClutChangerModel* unk00;
#ifdef SO3_BATTLE_3253
    u8 unk04[0x4];
    class BattleDebugTextLayer* debug_texts;
#endif
};

#ifdef SO3_BATTLE_3253
/** Object at 0x18, then 0x1E8 of the shared battle state. */
struct BattleDebugScene
{
    u8 unk00[0x90];
    LibUpdateList lines;
};
#endif

/** Object at 0x18, then 0xE8 of the shared battle state. */
struct BattleHitMarks
{
    void* unk00;
    void* unk04;
    s8 unk08;
};

/** Object at 0x68, then 0x84 of the shared battle state. */
struct BattleDataFile
{
    s32 unk0;
    u8 unk4[1];
    u8 unk5[0x1];
    u16 unk06;
    s32 unk08;
    u16 unkc;
    u16 unk0e;
    u8 unk10[12];
    s32 unk1c;
    u8 unk20[0x18];
    s32 unk38;
    u8 unk3c[0x4];
    s32 unk40;
    u8 unk44[0x14];
    s32 unk58;
    u8 unk5c[0x14];
    s32 unk70;
    u8 unk74[0x16C];
    s32 unk1e0;
    u8 unk1e4[0x1C];
    s32 unk200;
    u8 unk204[0xC];
    s32 unk210;
    u8 unk214[0x4];
    s32 unk218;
};

/** Object at 0x68, then 0x8C of the shared battle state. */
struct BattleImageTable
{
    u8 unk00[0x4];
    BattleImageRegion* unk04;
};

/** Motor level of a pad that moves from start_level to end_level over a duration. */
struct BattlePadMotor
{
    s16 level;
    s16 start_level;
    s16 end_level;
    s16 elapsed;
    s16 duration;
};

/** Buttons, sticks and vibration of one pad. */
struct BattlePad
{
    s32 held;
    s32 held_since_clear;
    s32 pressed;
    s32 repeated;
    s32 button_mask;
    s32 vibration_time;
    u32 vibration_id;
    s32 right_x;
    s32 right_y;
    s32 left_x;
    s32 left_y;
    BattlePadMotor motors[2];
    u8 sticks_disabled;
    u8 unk41[0x3];
};

/** The two pads of the battle, with vtable D_15BC50 in main data. */
class BattlePads : public LibListObject
{
public:
    virtual ~BattlePads();

    /** @brief Read both pads and advance their vibration. */
    virtual void update();

    virtual s32 get_default_list_kind();

    /**
     * @brief Fade one motor of a pad from one strength to another.
     * @param index Pad.
     * @param motor_index Motor.
     * @param start_level Strength at the start, limited to 0 to 255.
     * @param end_level Strength at the end, limited to 0 to 255.
     * @param duration Duration.
     * @return The pad's new vibration number.
     */
    u32 start_pad_motor_fade(s32 index, s32 motor_index, s32 start_level, s32 end_level, s32 duration);

    BattlePad pads[2];
};

#ifdef SO3_BATTLE_3253
/** Object at 0x28 and 0x2C of the battle's object at 0x18. */
struct BattlePartyEquipment
{
    u8 unk00[0x38];
    u8 unk38;
};
#endif

/** Object at 0x18 of the shared battle state. */
struct BattleApp
{
    s32 unk00;
    s32 frame_count;
    u8 heap_size;
    s8 unk09;
#ifdef SO3_BATTLE_3253
    u8 unk0a[0x2];
    s32 used_packet_memory;
    u8 unk10[0x4];
#else
    u8 unk0a[0xA];
#endif
    LibDisplay* display;
    BattleKernel* kernel;
    u8 party_records[0xC];
#ifdef SO3_BATTLE_3253
    BattlePartyEquipment* party_equipment[2];
#else
    LibWidget* party_equipment;
    LibWidget* unk2c;
#endif
#ifdef SO3_BATTLE_3253
    u8 unk30[0x4];
    LibCharacterRecord* enemy_records[8];
    s32 start_voice_buffers[2];
    u8 unk5c[0x4];
#else
    u8 unk30[0x30];
#endif
    void* decompressor;
    void* file_reader;
    BattleMagicManager* magic;
    BattleStageHolder* stage_holder;
    BattleCharacterManager* characters;
    u8 actor_limiter[0x4];
    BattleCamera* camera;
    u8 unk7c[0x4];
    BattleRadar* radar;
#ifdef SO3_BATTLE_3253
    u8 distance_panels[0x4];
#else
    void* distance_panels[2];
#endif
    BattleMenuControl* menu;
    BattleMemberPanels* member_panels;
    BattleBonusGauge* bonus_gauge;
    BattleHitCounter* hit_counter;
    BattleCooldownIcons* cooldown_icons;
    s32 damage_numbers;
    void* technique_name;
    u8 unka8[0x4];
    BattleWordPopups* word_popups;
    u8 unkb0[0x4];
    BattleEffectManager* effects;
    void* sequencers;
    s32 sound_bank_set;
    BattleTailLines* tail_lines;
    u8 unkc4[0x4];
    void* back_layer;
    void* middle_layer;
    s32 front_layer;
    u8 character_names[0x8];
    void* unkdc;
    s32 packet_heap;
    BattleClutChanger* clut_changer;
    BattleHitMarks* hit_marks;
    u8 unkec[0x4];
    void* dust_bursts;
#ifndef SO3_BATTLE_3253
    void* versus_result;
#endif
    BattlePads* pads;
    BattleEndFileLoader* field_file_reader;
    s32 unk100;
    u8 unk104[0x4];
    BattleTutorial* tutorial;
    u8 saved_bonus_values[0x4];
    void* notices;
    BattleItemEffectPlayer* item_effects;
    BattleActor* result_actor;
#ifdef SO3_BATTLE_3253
    u8 unk11c[0xC];
#else
    u8 unk11c[0x4];
#endif
    u8 screen_matrix[1];
    u8 unk121[0x3F];
    u8 field_files[108];
    s32 field_file_count;
#ifdef SO3_BATTLE_3253
    u8 sound_range[0x8];
#else
    u8 sound_range[0x10];
#endif
    s32 pending_release_count;
    union
    {
        u8 unk1e4;
        struct
        {
#ifdef SO3_BATTLE_3253
            u8 lacks_enemy_file : 1;
            u8 bit1 : 2;
#else
            u8 lacks_enemy_file : 3;
#endif
            u8 has_advantage_banner : 1;
            u8 bit4 : 4;
        } unk1e4_bits;
    };
#ifdef SO3_BATTLE_3253
    class BattleDebugKeys* debug_keys;
    u8 unk1e4_3253[0x4];
    struct BattleDebugScene* debug_scene;
    void* unk1ec;
    u8 shows_debug_texts;
    u8 shows_movement_shapes;
    u8 shows_attack_shapes;
    u8 shows_extra_shapes;
    u8 unk1f4;
    u8 unk1f5[0x3];
    void* unk1f8;
    u8 stops_enemies;
    u8 stops_camera;
    u8 has_quick_attacks;
    u8 is_invincible;
    u8 has_reshuffled_characters;
    u8 shows_sound_info;
    u8 unk202;
    u8 can_take_snapshots;
    float motion_blend_frames;
    float attack_space;
    float levitation_height;
    s32 damage_mode;
    s32 draw_scanlines;
    s32 motion_slot;
    s32 track_pool_sizes[8];
    s32 physique_modifiers[32];
    s32 physique_character_ids[32];
    void* unk33c[32];
    void* unk3bc[32];
    void* unk43c[32];
    u8 is_file_buffer_purged;
    s32 purged_buffer_address;
    s32 capture_buffer;
    u8 is_step_button_held;
    u8 is_capturing;
    s32 captured_frames;
    s32 freeze_phase;
    class BattleTypedKeys* typed_keys;
    u8 unk4d8[0x8];
#endif
};

/** Object at 0x68 of the shared battle state. */
struct BattleStatus
{
    u8 controlled_member;
    u8 phase;
    u8 pause_flags;
    union
    {
        u8 requested_pause_flags;
        struct
        {
            u8 is_paused : 1;
            u8 is_menu_open : 1;
            u8 bit2 : 1;
            u8 has_disc_error : 1;
            u8 has_hit_stop : 1;
            u8 is_announcing_bonus : 1;
            u8 bit6 : 2;
        } unk03_bits;
    };
    u8 stage_id;
    u8 encounter_kind;
    u8 unk06[0x1];
    union
    {
        u8 unk07;
        struct
        {
            u8 outcome : 3;
            u8 commands_on_cooldown : 3;
            u8 is_escaping : 1;
            u8 is_menu_list_open : 1;
        } unk07_bits;
    };
    union
    {
        u8 unk08;
        struct
        {
            u8 is_widescreen : 1;
            u8 are_enemies_undefeatable : 1;
            u8 has_boss : 1;
            u8 is_escape_disabled : 1;
            u8 are_members_undefeatable : 1;
            u8 has_bonus_gauge : 1;
            u8 is_changing_equipment : 1;
            u8 is_skill_panel_open : 1;
        } unk08_bits;
    };
    union
    {
        u8 unk09;
        struct
        {
            u8 bit0 : 1;
            u8 has_shown_final_hit : 1;
            u8 has_alternate_fayt_weapon : 1;
            u8 locks_cliff_weapon : 1;
            u8 has_alternate_fayt_steps : 1;
            u8 locks_fayt_weapon : 1;
            u8 bit6 : 2;
        } unk09_bits;
    };
#ifndef SO3_BATTLE_3253
    u8 winning_player;
#endif
#ifndef SO3_BATTLE_3253
    u8 unk0b[0x1];
#endif
    s16 battle_id;
    s16 music_id;
    s16 tutorial_id;
    s16 unk12;
    u8 unk14[0x40];
    u16 encoded_bonus_rate;
    s16 image_address;
    s16 palette_address;
    u16 face_image_address;
    s16 face_palette_address;
    s16 banner_image_address;
    s16 banner_palette_address;
#ifndef SO3_BATTLE_3253
    s16 unk62;
#endif
#ifndef SO3_BATTLE_3253
    s16 unk64;
#endif
    u16 bonus_rate_key;
    u16 down_count;
    s16 enemy_defense_rate;
    s16 enemy_attack_bonus;
    s16 experience_rate;
    s16 money_rate;
#ifndef SO3_BATTLE_3253
    u8 unk72[0x2];
#endif
    s32 party_effects;
    s32 money_check;
    s32 setup_flags;
    void* common_file_allocation;
    BattleDataFile* common_file;
    s32 field_heap_allocation;
    BattleImageTable* image_table;
    BattleImageTable* face_image_table;
    BattleImageTable* versus_image_table;
#ifndef SO3_BATTLE_3253
    void* random_padding;
#endif
    s32 encoded_experience;
    s32 encoded_money;
    float time_scale;
    float end_fade_time;
    float hit_stop_time;
    float hp_loss_timer;
    float mp_loss_timer;
    float mp_recovery_timer;
#ifndef SO3_BATTLE_3253
    float time_left;
#endif
    s32 enemy_file_allocations[4];
    s32 enemy_files[4];
    s32 packet_heap_allocations;
    s32 unke4;
    s32 unke8;
    s32 unkec;
    BattleTrophies* trophies;
    s32 battle_frames;
    s32 party_damage_taken;
    s32 experience_key;
    s32 system_messages;
    s32 battle_messages;
    s32 character_names;
    s32 technique_names;
    s32 item_names;
    BattleIndexedData* common_models;
};

/** Shared battle state, as far as its fields are known. */
struct BattleState
{
    BattlePads* pads;
    LibSystemSettings* settings;
    void* party_records;
    void* party_equipment;
    LibProtectedValues* bonus_values;
    Battle220790Object2* field_values;
    BattleApp* app;
    s32 viewport_left;
    s32 viewport_top;
    s32 viewport_right;
    s32 viewport_bottom;
    union
    {
        u8 unk2c;
        struct
        {
            u8 is_tutorial_finished : 1;
            u8 is_menu_blocked : 1;
            u8 is_tutorial : 1;
            u8 is_scratchpad_in_use : 1;
            u8 is_target_selector_shown : 1;
            u8 has_used_secret_command : 1;
            u8 bit6 : 1;
            u8 is_versus : 1;
        } unk2c_bits;
    };
#ifndef SO3_BATTLE_3253
    union
    {
        u8 unk2d;
        struct
        {
            u8 is_time_over : 1;
            u8 is_versus_quit : 1;
            u8 has_announcer_voice : 1;
            u8 player_count : 2;
            u8 other_player_count : 2;
            u8 bit7 : 1;
        } unk2d_bits;
    };
#endif
    s8 disabled_menu_commands;
    u8 unk2f;
    s8 dying_boss_count;
    s8 pending_boss_file_count;
    s8 dropped_item_count;
    s16 dropped_items[6];
    float aspect_ratio;
    float area_scale_x;
    float area_scale_y;
    float viewport_width;
    float viewport_height;
    float frame_step;
    float frame_ticks;
    float ground_max_y;
    float ground_y;
    s32 target_flags;
    BattleStatus* status;
    s32 tutorial_resource;
    BattleActor* shown_target;
    void* dying_boss;

    /**
     * @brief Read the pads of the battle state.
     * @return The pads.
     */
    BattlePads* get_pads() const
    {
        return pads;
    }

    /**
     * @brief Read the object at 0x18 of the battle state.
     * @return The object.
     */
    BattleApp* get_unk18() const
    {
        return app;
    }

    /**
     * @brief Read the object at 0x68 of the battle state.
     * @return The object.
     */
    BattleStatus* get_unk68() const
    {
        return status;
    }

    /**
     * @brief Return the frame step.
     * @return Current value.
     */
    float get_unk5get_frame_step() const
    {
        return frame_step;
    }

    /**
     * @brief Return the frame ticks.
     * @return Current value.
     */
    float get_frame_ticks() const
    {
        return frame_ticks;
    }

    /**
     * @brief Return the frame step.
     * @return Current value.
     */
    float get_frame_step() const
    {
        return frame_step;
    }

    /**
     * @brief Return the app.
     * @return Current value.
     */
    BattleApp* get_app() const
    {
        return app;
    }

    /**
     * @brief Return the status.
     * @return Current value.
     */
    BattleStatus* get_status() const
    {
        return status;
    }

    /**
     * @brief Return the aspect ratio.
     * @return Current value.
     */
    float get_aspect_ratio() const
    {
        return aspect_ratio;
    }
};

extern BattleState* g_battle;

#endif
