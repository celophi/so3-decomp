#ifndef SO3_OVERLAYS_3454_00_BATTLE_DATA_H
#define SO3_OVERLAYS_3454_00_BATTLE_DATA_H

#include "types.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/vector.h"

class BattleCooldownIcons;
struct BattleData_68_8c;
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
class BattleMagicScript;

/** Object at 0x18, then 0x8C, then 0x20 of the shared battle state. */
struct BattleWindowOwner
{
    u8 unk00[0x13A1];
    u8 is_closed;
};

/** Object at 0x18, then 0xC0, then 0x4 of the shared battle state. */
struct BattleData_18_c0_4
{
    u8 unk00[0x14];
    s32 unk14;
};

/** Object at 0x18, then 0xE4, then 0x0 of the shared battle state. */
struct BattleData_18_e4_0
{
#ifdef SO3_BATTLE_3253
    u8 unk00[0x210];
#else
    u8 unk00[0x220];
#endif
    void* unk220;
};

/** Object at 0x68, then 0x8C, then 0x4 of the shared battle state. */
struct BattleData_68_8c_4
{
    u16 unk00;
    u8 unk02[0x2];
    u16 unk04;
    u8 unk06[0x2];
    u16 unk08;
    u16 unk0a;
    u8 unk0c[0x4];
    u16 unk10;
    u8 unk12[0x6];
    u16 unk18;
    u8 unk1a[0xA6];
    u16 unkc0;
    u8 unkc2[0x2E];
    u16 unkf0;
    u8 unkf2[0x6];
    u16 unkf8;
    u8 unkfa[0x26];
    u16 unk120;
    u8 unk122[0x6];
    u16 unk128;
    u8 unk12a[0xB6];
    u16 unk1e0;
    u8 unk1e2[0x6];
    u16 unk1e8;
    u8 unk1ea[0x6];
    u16 unk1f0;
    u8 unk1f2[0x1E];
    u16 unk210;
    u8 unk212[0x1CE];
    u16 unk3e0;
    u8 unk3e2[0x6];
    u16 unk3e8;
    u8 unk3ea[0x6];
    u16 unk3f0;
    u8 unk3f2[0x6];
    u16 unk3f8;
    u8 unk3fa[0x36];
    u16 unk430;
    u8 unk432[0x6];
    u16 unk438;
    u8 unk43a[0x6];
    u16 unk440;
    u8 unk442[0x6];
    u16 unk448;
    u8 unk44a[0x6];
    u16 unk450;
    u8 unk452[0x6];
    u16 unk458;
    u8 unk45a[0xB6];
    u16 unk510;
    u8 unk512[0x6];
    u16 unk518;
    u8 unk51a[0x6];
    u16 unk520;
    u8 unk522[0x6];
    u16 unk528;
    u8 unk52a[0x5E];
    u16 unk588;
    u8 unk58a[0xE];
    u16 unk598;
    u8 unk59a[0xE];
    u16 unk5a8;
};

/** Object at 0x18, then 0x108 of the shared battle state. */
struct BattleData_18_108
{
    u8 unk00[0x16];
    u8 unk16;
    u8 unk17[0x1];
    u16 unk18;
    u8 unk1a[0x3];
    u8 unk1d;
};

/** Object at 0x18, then 0x118 of the shared battle state. */
struct BattleData_18_118
{
    u8 unk00[0x553];
    u8 unk553;
    u8 unk554[0x634];
    BattleData_18_118* unkb88;
    u8 unkb8c[0x1C4];
    s32 unkd50;
};

/** Object at 0x18, then 0x14 of the shared battle state. */
struct BattleData_18_14
{
    u8 unk00[0x3C6C];
    s16 unk3c6c;
    s16 unk3c6e;
#ifdef SO3_BATTLE_3253
    u8 unk3c70[0x1E4];
#else
    u8 unk3c70[0x1FC];
#endif
    s8 unk3e6c;
    u8 unk3e6d[0x3];
    float unk3e70;
};

/** Object at 0x18, then 0x18 of the shared battle state. */
struct BattleKernel
{
#ifdef SO3_BATTLE_3253
    u8 unk00[0x5C];
#else
    u8 unk00[0x74];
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
    s32 unkb0;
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
    };
};

/** Object at 0x18, then 0x68 of the shared battle state. */
struct BattleMagicManager
{
    u8 unk00[0x10];
    s32 unk10;
    void* unk14;
    u8 unk18[0xD8];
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
    u8 unka8[0x8C];
    s32 party_count;
    s32 enemy_count;
};

/** Object at 0x18, then 0x78 of the shared battle state. */
struct BattleCamera
{
    u8 unk0[0xF];
    u8 unkf;
    u8 unk10[0x30];
    LibCamera* camera;
    u8 hidden_actor_filter[0x8];
    float distance_scale;
    float display_scale;
    u8 filter_time_left[0x4];
    s32 occlusion_step;
    u8 is_display_scaled[0x74];
    FieldVec4A shake_amplitude;
    FieldVec4A shake_origin;
    FieldVec4A focus_position;
    u8 orientation_matrix[0x48];
    BattleActor* followed_actor;
    u8 introduced_enemy[0x4];
    float focus_height;
    float focus_radius;
    u8 aperture[0x10];
    float goal_yaw;
    u8 turn_delay[0x10];
    float mode_time_left;
    float swing_distance;
    u8 position_delay[0x3C];
    float shake_time_left;
    float shake_duration;
    float shake_falloff;
    u8 last_distance[0xC];
    s32 wide_view_time;
    u8 bounds_center_x[0x1C];
    float focus_distance;
    s32 uses_focus_position;
    s32 framed_objects;
    s8 focus_shape;
    u8 mode[0x2];
    s8 closeup_kind;
};

/** Object at 0x18, then 0x80 of the shared battle state. */
struct BattleData_18_80
{
    u8 unk00[0x11C];
    void* highlighted_actor;
    s8 highlighted_sides;
    s8 is_closing;
};

/** Object at 0x18, then 0x8C of the shared battle state. */
struct BattleMenuControl
{
    u8 unk00[0x14];
    u8 step;
    u8 unk15[0x7];
    s32 texture_buffer;
    BattleWindowOwner* windows;
};

/** Object at 0x18, then 0x90 of the shared battle state. */
struct BattleData_18_90
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0xF4];
    s8 is_closing;
};

/** Object at 0x18, then 0x98 of the shared battle state. */
struct BattleData_18_98
{
    u8 unk00[0xE0];
    u8 unke0;
    u8 unke1[0x3F];
    s32 hit_count;
    u8 unk124[0x2C];
    s8 is_closing;
#ifdef SO3_BATTLE_3253
    u8 unk151[0x3];
    s8 keeps_longer;
#endif
};

/** Object at 0x18, then 0xAC of the shared battle state. */
struct BattleData_18_ac
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x4A];
    float unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0x1C];
    u8 unkf0[1152];
    s32 unk570;
};

/** Object at 0x18, then 0xB4 of the shared battle state. */
struct BattleEffectManager
{
    u8 unk0[0x64];
    void* unk64;
    u8 unk68[0x10];
    void* unk78;
    u8 unk7c[0x14];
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
struct BattleData_18_c0
{
    Battle3BE670Object* unk00;
    BattleData_18_c0_4* unk04;
};

/** Object at 0x18, then 0xE4 of the shared battle state. */
struct BattleData_18_e4
{
    BattleData_18_e4_0* unk00;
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
struct BattleData_18_e8
{
    u8 unk00[0x8];
    s8 unk08;
};

/** Object at 0x18, then 0xFC of the shared battle state. */
struct BattleData_18_fc
{
    u8 unk00[0xE8];
    u8 unke8;
};

/** Object at 0x68, then 0x84 of the shared battle state. */
struct BattleData_68_84
{
    s32 unk0;
    u8 unk4[1];
    u8 unk5[0x1];
    u16 unk06;
    s32 unk08;
    u8 unkc[0x4];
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
struct BattleData_68_8c
{
    u8 unk00[0x4];
    BattleData_68_8c_4* unk04;
};

/** Object at 0x68, then 0x90 of the shared battle state. */
struct BattleData_68_90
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

    BattlePad pads[2];
};

/** Object at 0x10 of the shared battle state. */
struct BattleData_10
{
    s32 unk00;
    s32 unk04;
};

#ifdef SO3_BATTLE_3253
/** Object at 0x28 and 0x2C of the battle's object at 0x18. */
struct BattleData_18_28
{
    u8 unk00[0x38];
    u8 unk38;
};
#endif

/** Object at 0x18 of the shared battle state. */
struct BattleData_18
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
    BattleData_18_14* display;
    BattleKernel* kernel;
    u8 party_records[0xC];
#ifdef SO3_BATTLE_3253
    BattleData_18_28* party_equipment[2];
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
    BattleData_18_80* radar;
#ifdef SO3_BATTLE_3253
    u8 distance_panels[0x4];
#else
    u8 distance_panels[0x8];
#endif
    BattleMenuControl* menu;
    BattleData_18_90* member_panels;
    BattleBonusGauge* bonus_gauge;
    BattleData_18_98* hit_counter;
    BattleCooldownIcons* cooldown_icons;
    s32 damage_numbers;
    void* technique_name;
    u8 unka8[0x4];
    BattleData_18_ac* word_popups;
    u8 unkb0[0x4];
    BattleEffectManager* effects;
    void* sequencers;
    s32 sound_bank_set;
    BattleData_18_c0* tail_lines;
    u8 unkc4[0x4];
    void* back_layer;
    void* middle_layer;
    s32 front_layer;
    u8 character_names[0xC];
    s32 packet_heap;
    BattleData_18_e4* clut_changer;
    BattleData_18_e8* hit_marks;
    u8 unkec[0x4];
    void* unkf0;
#ifndef SO3_BATTLE_3253
    void* versus_result;
#endif
    s32 pads;
    BattleData_18_fc* field_file_reader;
    s32 unk100;
    u8 unk104[0x4];
    BattleData_18_108* tutorial;
    u8 saved_bonus_values[0x4];
    void* notices;
    BattleMagicScript* item_effects;
    BattleData_18_118* result_actor;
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

/** Object at 0x4 of the shared battle state. */
struct BattleData_4
{
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0a;
    u16 unk0c;
    u16 unk0e;
    u8 unk10[0x10];
    u8 unk20;
    u8 unk21;
#ifdef SO3_BATTLE_3253
    u8 unk22[0x1];
#else
    u8 unk22[0x2];
#endif
    union
    {
        u8 unk24;
        struct
        {
#ifdef SO3_BATTLE_3253
            u8 bit0 : 1;
            u8 bit1 : 1;
            u8 bit2 : 1;
            u8 bit3 : 1;
#else
            u8 bit0 : 2;
            u8 bit2 : 2;
#endif
            u8 bit4 : 1;
            u8 bit5 : 1;
            u8 bit6 : 1;
            u8 bit7 : 1;
        } unk24_bits;
    };
    union
    {
        u8 unk25;
        struct
        {
            u8 bit0 : 1;
            u8 bit1 : 1;
            u8 bit2 : 6;
        } unk25_bits;
    };
    u8 unk26;
    u8 unk27;
    u8 unk28;
    u8 unk29[0xB];
    s32 unk34;
#ifdef SO3_BATTLE_3253
    u8 unk38[0x68];
#else
    u8 unk38[0x6C];
#endif
    u16 unka4;
    u16 unka6;
    u8 unka8[0x2C];
    u8 unkd4;
    u8 unkd5[0xAF];
    u16 unk184;
    u8 unk186;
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
            u8 bit1 : 1;
            u8 has_boss : 1;
            u8 is_escape_disabled : 1;
            u8 bit4 : 1;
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
            u8 bit2 : 1;
            u8 bit3 : 1;
            u8 bit4 : 1;
            u8 bit5 : 1;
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
    BattleData_68_84* common_file;
    s32 field_heap_allocation;
    BattleData_68_8c* image_table;
    BattleData_68_90* face_image_table;
    BattleData_68_8c* versus_image_table;
#ifndef SO3_BATTLE_3253
    void* random_padding;
#endif
    s32 encoded_experience;
    s32 encoded_money;
    float time_scale;
    s32 end_fade_time;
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
    BattleData_4* settings;
    void* party_records;
    void* party_equipment;
    BattleData_10* bonus_values;
    Battle220790Object2* field_values;
    BattleData_18* app;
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
            u8 bit3 : 1;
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
            u8 bit5 : 2;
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
    BattleData_18* get_unk18() const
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
};

extern BattleState* g_battle;

#endif
