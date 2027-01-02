#ifndef SO3_OVERLAYS_3454_00_BATTLE_DATA_H
#define SO3_OVERLAYS_3454_00_BATTLE_DATA_H

#include "types.h"
#include "overlays/lib/character_names.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/update_list.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_camera.h"

class BattleActorLimits;
class BattleDataReadManager;
#ifdef SO3_BATTLE_3253
class BattleDebugTextLayer;
#endif
class BattleDecompressor;
class BattleDiscError;
class BattleGroundDust;
class BattleMagicManager;
class BattleOcclusionFader;
class BattleSequencerManager;
class ResidentHeap;
class BattleRadar;
class BattleMemberPanels;
class BattleHitCounter;
class BattleWordPopups;
class BattleTutorial;
class LibContainer;
class LibDisplay;
class LibProtectedValues;
struct LibSystemSettings;
class BattleEndFileLoader;
struct BattleMenuWindows;
class BattleCooldownIcons;
struct BattleImageTable;
class BattleStage;
class BattleDamageNumbers;
class BattleNoticePanel;
class BattleEnd;
class BattleTargetSelector;
class BattleDistancePanel;
class BattleTargetCursor;
class BattleActorMarker;
class BattleDirectionArrows;
class BattleScreenFade;
class BattleCharacterManager;

struct FieldRuntimeValues;
struct BattleImageRegion;

class BattleBonusGauge;
struct BattleIndexedData;
struct BattleIndexedDataBlock;
struct BattleTrophies;
class LibCamera;
struct LibCharacterEquipment;
struct LibCharacterRecord;

struct LibWidget;

class BattleActor;
class BattleItemEffectPlayer;
class BattleTailLineEmitter;

/** Which targets can be chosen, and how many at once. */
enum BattleTargetFlags
{
    TARGETS_PARTY = 1,
    TARGETS_ENEMIES = 2,
    TARGETS_ONE = 4,
    TARGETS_WHOLE_SIDE = 8,
    TARGETS_AROUND_USER = 16,

    TARGETS_BOTH_SIDES = TARGETS_PARTY | TARGETS_ENEMIES,
    TARGETS_PARTY_MEMBER = TARGETS_PARTY | TARGETS_ONE,
    TARGETS_WHOLE_PARTY = TARGETS_PARTY | TARGETS_WHOLE_SIDE,
    TARGETS_ENEMY = TARGETS_ENEMIES | TARGETS_ONE,
    TARGETS_ALL_ENEMIES = TARGETS_ENEMIES | TARGETS_WHOLE_SIDE,
    TARGETS_ANYONE = TARGETS_BOTH_SIDES | TARGETS_ONE,
    TARGETS_EVERYONE = TARGETS_BOTH_SIDES | TARGETS_WHOLE_SIDE
};

/** What the player chooses a target for. */
enum BattleTargetSelection
{
    TARGET_SELECTION_ATTACK = 0,
    TARGET_SELECTION_SKILL = 1,
    TARGET_SELECTION_ITEM = 2,
    TARGET_SELECTION_VIEW = 3
};

/** Sticks of one pad as the kernel read them last. */
struct BattleSticks
{
    s32 right_x;
    s32 right_y;
    s32 left_x;
    s32 left_y;
};

/** Runs the phases of a battle and reads the players' buttons, with vtable D_15DA40 in main data. */
class BattleKernel : public LibListObject
{
public:
    /** @brief Clear the kernel and copy the button layout from the system settings. */
    BattleKernel();

    virtual ~BattleKernel();

    /** @brief Read the controllers and run the phase the battle is in: set up, fight, end and release. */
    virtual void update();

    /**
     * @brief Report the list kind of the kernel.
     * @return Two.
     */
    virtual s32 get_default_list_kind();

#ifdef SO3_BATTLE_3253
    BattleSticks sticks;
    u8 unk24[0xC];
    FieldVec4A unk30;
    BattleCharacterManager* characters;
    BattleCamera* camera;
    BattleEnd* battle_end;
    BattleTargetSelector* selector;
    BattleTargetCursor* target_marker;
    BattleActorMarker* member_marker;
    BattleDirectionArrows* arrows;
    BattleActor* target;
    BattleActor* item_target;
    BattleActor* escape_view_actor;
    BattleScreenFade* screen_fade;
    s32 held_buttons;
    s32 pressed_buttons;
    float idle_time;
    float attack_hold_times[2];
    s32 unk80;
#else
    BattleSticks sticks[2];
    u8 unk34[0xC];
    FieldVec4A unk40;
    BattleCharacterManager* characters;
    BattleCamera* camera;
    BattleEnd* battle_end;
    BattleTargetSelector* selectors[2];
    BattleTargetCursor* target_markers[2];
    BattleActorMarker* member_marker;
    BattleDirectionArrows* arrows;
    BattleActor* targets[2];
    BattleActor* item_targets[2];
    BattleActor* escape_view_actor;
    BattleScreenFade* screen_fade;
    s32 held_buttons[2];
    s32 pressed_buttons[2];
    float idle_time;
    float attack_hold_times[2][2];
#endif
    float target_range;
    float escape_view_time;
    s32 target_side;
    s32 phase;
    s32 step;
#ifdef SO3_BATTLE_3253
    s32 selection_step;
    s32 unk9c;
#else
    s32 unkc4;
    s32 unkc8;
    s32 selection_steps[2];
#endif
    s32 escape_view_step;
    s32 gauge_value;
    s32 selection_kind;
    s32 selectable_targets;
    u16 attack_buttons[2];
    u16 menu_buttons;
    u16 target_buttons;
    u16 previous_member_buttons;
    u16 next_member_buttons;
    u16 unkf0;
    u16 unkf2;
    u8 can_switch_member : 1;
    u8 is_selecting_item_target : 1;
    u8 is_item_target_chosen : 1;
    u8 can_open_menu : 1;
    u8 is_strategy_page_open : 1;
    u8 is_interface_closed : 1;
#ifdef SO3_BATTLE_3253
    u8 has_moved : 1;
    u8 uses_stick : 1;
    u8 waits_for_release : 1;
    u8 has_attacked : 1;
    u8 unkc1_2_7 : 6;
    u8 is_attack_handled[2];
    s32 shutdown_time;
    u8 has_shutdown_timed_out;
    u8 are_buffers_allocated;
#else
    u8 is_decided : 1;
    u8 unkf4_7 : 1;
    u8 has_moved[2];
    u8 waits_for_release[2];
    u8 has_attacked[2];
    u8 is_attack_handled[2][2];
    u8 is_selecting_target[2];
#endif
};

/** Update list that holds the stage of the battle, with vtable D_15BE00 in main data. */
class BattleStageHolder : public LibUpdateList
{
public:
    /** @brief Start without a stage. */
    BattleStageHolder();

    virtual ~BattleStageHolder();

    /** @brief Take the stage out of the list and delete it. */
    void destroy_stage();

    /**
     * @brief Add a stage to the list and remember it as the current one.
     * @param new_stage New stage.
     */
    void set_stage(BattleStage* new_stage);

    BattleStage* stage;
};

/** Update list of the actors, which also finds actors along a path, with vtable D_15BDC0 in main data. */
class BattleCharacterManager : public LibUpdateList
{
public:
    enum
    {
        ACTOR_COUNT = 11
    };

    /** @brief Start without actors. */
    BattleCharacterManager();

    virtual ~BattleCharacterManager();

    BattleActor* actors[ACTOR_COUNT];
    s32 files[ACTOR_COUNT];
    void* file_allocations[ACTOR_COUNT];
    BattleActor* search_source;
    u8 unk100[0x4];
    BattleActor** search_results;
    u8 unk108[0x4];
    s32 unk10c;
    s32 search_side;
    const FieldVec4A* search_start;
    const FieldVec4A* search_end;
    u8 unk11c[0xF];
    u8 searches_ground_shapes;
    u8 has_found_actor;
    u8 unk12d[0x3];
    s32 found_count;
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

    /**
     * @brief Find the place of an actor in the list.
     * @param actor Actor to look for.
     * @return Place, or -1 if the actor is not listed.
     */
    s32 find_actor_index(const BattleActor* actor)
    {
        BattleActor** current = actors;

        for (s32 i = 0; i < ACTOR_COUNT; current++, i++)
        {
            if (*current == actor)
            {
                return i;
            }
        }

        return -1;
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

class BattlePolygonObject;

/** The model that holds the common effect textures, with vtable D_16F230 in main data. */
class BattleEffectTextures
{
public:
    /** @brief Load the model and keep it with the effects. */
    BattleEffectTextures();

    /**
     * @brief Get the texture shared by the ring and sphere effects.
     * @return The texture.
     */
    u32 get_texture();

    BattlePolygonObject* model;
    s32 model_slot;
#ifdef SO3_BATTLE_3253
    BattleDebugTextLayer* debug_texts;
    s32 debug_text_slot;
#endif

    virtual ~BattleEffectTextures();
};

#ifdef SO3_BATTLE_3253
/** Object at 0x18, then 0x1E8 of the shared battle state. */
struct BattleDebugScene
{
    u8 unk00[0x90];
    LibUpdateList lines;
};
#endif

class BattleRootParticleObject;

/** The two marks that show where a hit took HP or MP, with vtable D_16ED10 in main data. */
class BattleHitMarks
{
public:
    /** @brief Load the two particle objects, one for HP damage and one for MP damage. */
    BattleHitMarks();

    /**
     * @brief Show a hit mark near a point. The mark is moved a little at random.
     * @param point Where the hit landed.
     * @param kind 0 for damage to HP, 1 for damage to MP.
     */
    void show(const FieldVec4A* point, s32 kind);

    BattleRootParticleObject* hp_mark;
    BattleRootParticleObject* mp_mark;
    u8 requests_light;

    virtual ~BattleHitMarks();
};

/** A texture's or a palette's place inside an image file. */
struct BattleImageHeader
{
    s16 width;
    s16 height;
    u8 unk04[0x4];
    s32 pixels;
    u8 unk0c[0x14];
    s64 buffer;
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
    BattleImageRegion* regions;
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
    /** @brief Start with no buttons held; every button passes the masks. */
    BattlePads();

    /** @brief Stop the vibration of both pads. */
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

    /**
     * @brief Allow or forbid a pad to vibrate.
     * @param port Pad port.
     * @param is_enabled Whether it may vibrate.
     */
    void set_vibration_enabled(s32 port, s32 is_enabled);

    enum
    {
        PAD_COUNT = 2
    };

    BattlePad pads[PAD_COUNT];
};

#ifdef SO3_BATTLE_3253
#endif

/** Containers of the battle app that the texts and panels are drawn in. */
enum BattleScreenLayer
{
    LAYER_BACK,
    LAYER_MIDDLE,
    LAYER_FRONT
};

/** Looks up the names of the characters for messages, with vtable D_15DA60 in main data. */
class BattleCharacterNames : public FieldCharacterNames
{
public:
    /**
     * @brief Find the name of a character: first among the eight party records, then among the ten records of the
     *        field values.
     * @param character_id Character to look for.
     * @return Name inside the character's equipment record, or null when there is no such character.
     */
    virtual char* get_character_name(s32 character_id);

    u8 unk04[0x8];
};

/** A file that was read for the program after the battle. */
struct BattleFieldFile
{
    void* data;
    u32 size;
    u8 kind;
    u8 option;
    u8 unk0a[0x2];
};

/** The battle program: it creates the managers of the battle, runs the frames and takes everything apart again. */
class BattleApp
{
public:
    enum
    {
        MEMBER_COUNT = 3,
        ENEMY_COUNT = 8,
        LAYER_COUNT = 3,
        FIELD_FILE_COUNT = 9,
        TRIAL_COUNT = 0x2000,
        SMALL_TRIAL_COUNT = 0x200
    };

    /** @brief Run the whole battle: set it up, run its frames and take it apart again. */
    void run();

    /**
     * @brief Clear the app, create the pads, the battle state, the field runtime and the camera, and queue the object
     *        that does the rest of the setup. The first objects are created in a random order.
     */
    void set_up();

    /**
     * @brief Run the battle's frames until its phase says that it is over. While the battle is paused, the range of
     *        positional sounds shrinks.
     */
    void run_frames();

    /**
     * @brief Take the battle apart: delete every manager, copy the party's records back, free the memory and start the
     *        next program. A tutorial or versus battle keeps the party as it was before.
     */
    void end();

    /** @brief Fill the video memory behind the frame buffers with zeros, 256 KiB at a time. */
    void clear_video_memory();

    /**
     * @brief Allocate a block at the highest address that fits, with a table on the stack for a large size.
     * @param size Size in bytes.
     * @param alignment Alignment.
     * @return The block, or zero.
     */
    s32 allocate_high_block(u32 size, s32 alignment);

    /**
     * @brief Allocate a block at the lowest address that fits, with a table on the stack for a large size.
     * @param size Size in bytes.
     * @param alignment Alignment.
     * @return The block, or zero.
     */
    s32 allocate_low_block(u32 size, s32 alignment);

    /**
     * @brief Allocate a block at the highest address: take as many blocks as fit, keep the highest and free the rest.
     *        The largest free block is held back during the search.
     * @param size Size in bytes, raised to a minimum.
     * @param alignment Alignment in bytes.
     * @param blocks Table for the trial blocks.
     * @return The block, or zero.
     */
    s32 find_high_block(u32 size, s32 alignment, u32* blocks);

    /**
     * @brief Allocate a block at the lowest address: take as many blocks as fit, keep the lowest and free the rest.
     * @param size Size in bytes, raised to a minimum.
     * @param alignment Alignment in bytes.
     * @param blocks Table for the trial blocks.
     * @return The block, or zero.
     */
    s32 find_low_block(u32 size, s32 alignment, u32* blocks);

    /**
     * @brief Pass the files that were read during the result screen to the next program. Each is first moved to low
     *        memory; all but the first then go to high memory and into the list of loaded files.
     * @param outcome Outcome of the battle, stored with the list.
     * @return The first file, which is the program to start.
     */
    s32 pass_files_to_next_program(u8 outcome);

    /**
     * @brief Take a released file off the packet memory in use.
     * @param size Size of the file's block with its header.
     */
    void release_packet_memory(s32 size)
    {
        size -= 0x80;
        used_packet_memory -= size;
    }

#ifdef SO3_BATTLE_3253
    /**
     * @brief Find out how large a block could be allocated now, by trying.
     * @return Size in bytes.
     */
    s32 measure_largest_free_block();

    /**
     * @brief Write the debug values on the screen: free memory, load of the processors, free tracks, disc accesses,
     *        typed keys and warnings.
     */
    void draw_debug_values();

    /**
     * @brief Freeze the battle while the select button is held and save pictures of the screen: one picture, or with
     *        the first shoulder button sixteen shifted ones for a smoother picture.
     */
    void update_screen_capture();
#endif

    s32 unk00;
    s32 frame_count;
    u32 heap_size;
    s32 used_packet_memory;
    u8 unk10[0x4];
    LibDisplay* display;
    BattleKernel* kernel;
    LibCharacterRecord* party_records[MEMBER_COUNT];
    LibCharacterEquipment* party_equipment[MEMBER_COUNT];
    LibCharacterRecord* enemy_records[ENEMY_COUNT];
    s32 start_voice_buffers[2];
    void* status_allocation;
    BattleDecompressor* decompressor;
    BattleDataReadManager* file_reader;
    BattleMagicManager* magic;
    BattleStageHolder* stage_holder;
    BattleCharacterManager* characters;
    BattleActorLimits* actor_limiter;
    BattleCamera* camera;
    BattleOcclusionFader* occlusion_fader;
    BattleRadar* radar;
#ifdef SO3_BATTLE_3253
    BattleDistancePanel* distance_panel;
#else
    void* distance_panels[2];
#endif
    BattleMenuControl* menu;
    BattleMemberPanels* member_panels;
    BattleBonusGauge* bonus_gauge;
    BattleHitCounter* hit_counter;
    BattleCooldownIcons* cooldown_icons;
    BattleDamageNumbers* damage_numbers;
    void* technique_name;
    u8 unka8[0x4];
    BattleWordPopups* word_popups;
    ResidentHeap* field_heap;
    BattleEffectManager* effects;
    BattleSequencerManager* sequencers;
    s32 sound_bank_set;
    BattleTailLineEmitter* tail_lines;
    ResidentHeap* unkc4;
    LibContainer* layers[LAYER_COUNT];
    BattleCharacterNames* character_names;
    BattleDiscError* disc_error;
    u32* trial_blocks;
    ResidentHeap* packet_heap;
    BattleEffectTextures* effect_textures;
    BattleHitMarks* hit_marks;
    u8 unkec[0x4];
    BattleGroundDust* dust_bursts;
#ifndef SO3_BATTLE_3253
    class BattleVersusResult* versus_result;
#endif
    BattlePads* pads;
    BattleEndFileLoader* field_file_reader;
    s32 unk100;
    void* unk104;
    BattleTutorial* tutorial;
    void* saved_bonus_values;
    BattleNoticePanel* notices;
    BattleItemEffectPlayer* item_effects;
    BattleActor* result_actor;
#ifdef SO3_BATTLE_3253
    u8 unk11c[0xC];
#else
    u8 unk11c[0x4];
#endif
    LibMatrix44Value screen_matrix;
    BattleFieldFile field_files[FIELD_FILE_COUNT];
    s32 field_file_count;
    float sound_range;
    float saved_positional_gain;
#ifndef SO3_BATTLE_3253
    s32 sound_volume;
    s32 unk1dc;
#endif
    s32 pending_release_count;
    union
    {
        u8 unk1e4;
        struct
        {
            u8 lacks_enemy_file : 1;
            u8 bit1 : 1;
            u8 has_reduced_sound_range : 1;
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

/** How far a battle has got; what the value 7 stands for is not known. */
enum BattlePhase
{
    BATTLE_PHASE_TRANSITION = 1,
    BATTLE_PHASE_ACTORS_SET_UP = 2,
    BATTLE_PHASE_READY = 3,
    BATTLE_PHASE_FIGHT = 4,
    BATTLE_PHASE_DECIDED = 5,
    BATTLE_PHASE_END_SCREEN = 6,
    BATTLE_PHASE_FADE_OUT = 8,
    BATTLE_PHASE_FADED_OUT = 9,
    BATTLE_PHASE_OVER = 10
};

/** Entries of the pack that is the common file's first entry. */
enum
{
    ARCHIVE_EFFECT_IMAGES = 3,
    ARCHIVE_GUARD_SPHERE_MODEL = 4,
    ARCHIVE_GUARD_SPHERE_SHAPE = 5,
    ARCHIVE_IMAGES = 6,
    ARCHIVE_FACE_IMAGES = 7,
    ARCHIVE_FALLEN_PALETTE = 10,
    ARCHIVE_MODELS = 13,
    ARCHIVE_MAGIC = 15,
    ARCHIVE_AURA_SETTINGS = 44,
    ARCHIVE_STAR_GUARD_BREATH = 45,
    ARCHIVE_AURA_SHOT_MODEL = 48,
    ARCHIVE_AURA_SHOT_ANIMATION = 49,
    ARCHIVE_AURA_SHOT_SHAPE = 50,
    ARCHIVE_AURA_SHOT_PARTICLES = 51,
    ARCHIVE_GUARD_FRAGMENTS = 52,
    ARCHIVE_RING_WAVE_BREATH = 61,
    ARCHIVE_ITEM_EFFECTS = 63,
    ARCHIVE_VERSUS_IMAGES = 65,
    ARCHIVE_VERSUS_TEXTURE = 66
};

/** Images of ARCHIVE_EFFECT_IMAGES. */
enum
{
    EFFECT_IMAGE_GUARD_WAVE = 27,
    EFFECT_IMAGE_AURA_RING = 28
};

/** Bits of BattleStatus::pause_flags. */
enum BattlePauseFlag
{
    BATTLE_PAUSE_GAME = 1,
    BATTLE_PAUSE_DISC_ERROR = 8,
    BATTLE_PAUSE_BONUS = 0x20,
    BATTLE_PAUSE_MEMBER_PANELS = BATTLE_PAUSE_GAME | BATTLE_PAUSE_DISC_ERROR | BATTLE_PAUSE_BONUS
};

/** Bits of BattleStatus::party_effects that lower the fury the enemies start with. */
enum BattlePartyEffect
{
    PARTY_EFFECT_ENEMY_FURY_5 = 0x200,
    PARTY_EFFECT_ENEMY_FURY_10 = 0x400
};

/** Numbers that hide the rewards of a battle from memory editors. */
enum BattleRewardCode
{
    MAX_REWARD = 9999999,
    MAX_BONUS_RATE = 300,
#ifdef SO3_BATTLE_3253
    BONUS_RATE_OFFSET = 0x48,
    EXPERIENCE_OFFSET = 0x2657,
    MONEY_OFFSET = 0x15F,
    MONEY_KEY = 0x101241,
    MONEY_CHECK_KEY = 0xE2B1C93
#else
    BONUS_RATE_OFFSET = 0x27,
    EXPERIENCE_OFFSET = 0xEB2,
    MONEY_OFFSET = 0x22D1,
    MONEY_KEY = 0xC843D,
    MONEY_CHECK_KEY = 0xF3CA49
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
            u8 has_announced_bonus : 1;
#ifndef SO3_BATTLE_3253
            u8 has_shown_final_hit : 1;
#endif
            u8 has_alternate_fayt_weapon : 1;
            u8 locks_sophia_weapon : 1;
            u8 has_alternate_fayt_steps : 1;
            u8 locks_fayt_weapon : 1;
            u8 unused_bits : 2;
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
    s16 formation;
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
    s32 packet_heap_allocations[4];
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
    /** @brief Start with the frame time of the current frame. */
    BattleState();

    /**
     * @brief Fill the shared battle state: the pads, the viewport of the display, and the system settings and party
     *        records of the resident data.
     * @param app Battle app, which holds the pads and the display.
     */
    void init(BattleApp* app);

    BattlePads* pads;
    LibSystemSettings* settings;
    LibCharacterRecord* party_records;
    LibCharacterEquipment* party_equipment;
    LibProtectedValues* bonus_values;
    FieldRuntimeValues* field_values;
    BattleApp* app;
    s32 viewport_left;
    s32 viewport_top;
    s32 viewport_right;
    s32 viewport_bottom;
    union
    {
        u8 flag_byte;
        struct
        {
            u8 is_tutorial_finished : 1;
            u8 is_menu_blocked : 1;
            u8 is_tutorial : 1;
            u8 is_scratchpad_in_use : 1;
            u8 is_target_selector_shown : 1;
            u8 has_used_secret_command : 1;
            u8 is_arena_battle : 1;
            u8 is_versus : 1;
        } flags;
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
        } versus_bits;
    };
#endif
    s8 disabled_menu_commands;
    u8 sound_bank_voice_id;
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
     * @brief Return the values that carry over from battle to battle.
     * @return Current value.
     */
    LibProtectedValues* get_bonus_values() const
    {
        return bonus_values;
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
