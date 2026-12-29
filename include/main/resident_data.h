#ifndef SO3_MAIN_RESIDENT_DATA_H
#define SO3_MAIN_RESIDENT_DATA_H

#include "main/archive.h"
#include "main/heap.h"
#include "main/input.h"
#include "main/program.h"
#include "main/release_queue.h"
#include "main/sound.h"
#include "main/item_category.h"

struct LibSystemSettings;

typedef struct FieldRuntime FieldRuntime;

struct FieldObject;

struct FieldMapChange;

struct LibGameState;

/** ResidentScriptedBattle::music values that are not a track to play after the battle. */
enum AfterBattleMusic
{
    AFTER_BATTLE_MUSIC_NONE = -2,
    AFTER_BATTLE_MUSIC_RESUME = -1
};

/** Where the player and camera go, and the music that plays, after a scripted battle. */
struct ResidentScriptedBattle
{
    s16 music;
    s16 resource_index;
    s16 camera_degrees;
    s16 player_degrees;
    u8 unk08[8];
    float player_x;
    float player_y;
    float player_z;
    u8 unk1c[4];
};

/** Flag byte at field context offset 0xDD (a separate member: functions testing two of its bits keep its address). */
struct ResidentContextStateFlags
{
    // The older Field build (1070-00) has no credits flag and keeps exit_requested here.
#ifndef SO3_FIELD_1070
    u8 credits_active : 1;
#endif
    u8 restore_active : 1;
    u8 movie_finished : 1;
    u8 time_step_hold_active : 1;
    u8 battle_starting : 1;
    u8 exit_pending : 1;
    u8 menu_open : 1;
    u8 menu_active : 1;
#ifdef SO3_FIELD_1070
    u8 exit_requested : 1;
#endif
};

/** Partial polymorphic object attached to the field context. */
struct ResidentContextAttachment
{
    void* vtable;
    u8 unk04[0x11];
    u8 unk15;
    u8 unk16[0x1E];
    u8 unk34;
};

/** Partial object at field context offset 0x58. */
struct ResidentContextSounds
{
    u8 unk00[0x1B4];
    s32 music_track;
    s32 previous_track;
    s32 default_track;
    u8 unk1c0[4];
    s32 fade_time;
    ResidentContextAttachment* music_loader;
    u8 unk1cc[4];
#ifdef SO3_FIELD_1070
    // TODO: the older Field build (1070-00) has a word here, as in FieldSoundList.
    u32 unk1d0;
#endif
    float music_level;
    float music_level_rate;
    float music_level_duration;
    float music_level_target;
    float music_delay;
    s32 reverb_mode;
    u8 unk1e8[2];
    u8 unk1ea_0 : 1;
    u8 music_stopped : 1;
    u8 fade_queued : 1;
    u8 music_playing : 1;
    u8 reverb_changed : 1;
    u8 unk1ea_5_7 : 3;
};

/** Bits that scripts set in ResidentContext::battle_options. */
enum BattleOption
{
    BATTLE_OPTION_ALWAYS_SURROUNDED = 0x1,
    BATTLE_OPTION_FAYT_HOLIDAY = 0x2,
    BATTLE_OPTION_FAYT_SIMULATOR = 0x4,
    BATTLE_OPTION_SOPHIA_SIMULATOR = 0x8,
    BATTLE_OPTION_FAYT_HOLIDAY_UNUSED = 0x10,
    BATTLE_OPTION_SOPHIA_HOLIDAY = 0x20,
    BATTLE_OPTION_GUARD_ENEMIES_2 = 0x40,
    BATTLE_OPTION_GUARD_ENEMIES_1 = 0x80,
    BATTLE_OPTION_GUARD_ENEMIES_3 = 0x100,
    BATTLE_OPTION_GUARD_ENEMIES_0 = 0x200
};

/** Partial field context reached through g_field_context_ref. */
struct ResidentContext
{
    /**
     * @brief Test whether the disc notice is showing either of its notices.
     * @return True when either notice is shown; false when both are hidden or there is no disc notice.
     */
    bool is_disc_notice_shown();

    u8 unk00[4];
    class FieldObjectManager* object_manager;
    class FieldLoader* loader;
    struct LibDisplay* display;
    class FieldInputState* input;
    class FieldCamera* camera;
    class FieldPlayerActor* player;
    class FieldBattleResourcePreloader* battle_preloader;
    class FieldDiscNotice* disc_notice;
    class ResidentSoundBankSet* sound_banks;
    class FieldStatusPanel* status_panel;
    class FieldArchiveList* archives;
    class FieldResourceLoaderList* loader_list;
    class FieldLoaderManager* loader_manager;
    class FieldDisplayScript* script;
    class FieldEventShapeList* event_shapes;
    class FieldReleaseRings* release_rings;
    class FieldMenuCamera* menu_camera;
    struct LibListObject* transform_list;
    struct FieldControllerList* controllers;
    struct FieldDisplayBlendNode* display_blend_node;
    class FieldEffectList* effects;
    class FieldSoundList* sounds;
    class FieldCallback* transition_callback;
    struct FieldObjectSlotOwner* object_slots;
    class FieldItemPanel* item_panel;
    class FieldOccluderList* occluders;
    class ResidentHeap* field_heap;
    class ResidentHeap* resident_heap;
    class ResidentHeap* battle_heap;
    // The older Field build (1070-00) has no spare heap or language, and keeps 4 more unknown bytes after battle_area.
#ifndef SO3_FIELD_1070
    class ResidentHeap* spare_heap;
#endif
    void* battle_program;
    void* exit_program;
    struct FieldMapChange* update_callback;
    s32 render_count;
    u32 display_field;
    s32 update_count;
    s32 time_step_level;
    float time_step;
    float time_step_hold;
    float unkA0;
    float time_scale;
    s16 battle_music;
    s16 battle_area;
#ifdef SO3_FIELD_1070
    u8 unka8[8];
#else
    u8 unkac[4];
#endif
    ResidentScriptedBattle scripted_battle;
    u32 battle_options;
    u32 screen_step;
    s32 wait_skip_count;
#ifndef SO3_FIELD_1070
    s8 language;
#endif
    ResidentContextStateFlags state_flags;
#ifndef SO3_FIELD_1070
    u8 exit_requested : 1;
#endif
    u8 is_suspended : 1;
    u8 transition_active : 1;
    u8 action_prompt_active : 1;
    u8 action_prompt_disabled : 1;
    u8 script_map_flag : 1;
    u8 skip_render : 1;
    u8 exit_requested_by_button : 1;
    u8 single_payload_lists : 1;
    u8 near_save_point : 1;
    u8 movie_skipped : 1;
#ifdef SO3_FIELD_1070
    // TODO: 1070-00 closes the action prompt and holds block loaders while this is set; the map reload sets it.
    u8 unkde_2 : 1;
    u8 unkde_3 : 1;
    u8 unkde_4_7 : 4;
#else
    u8 unkdf_3_7 : 5;
#endif
#ifdef SO3_FIELD_1070
    class FieldMovieManager* movie_manager;
    struct FieldDebugState* debug_state;
    s32 vblank_count;
#endif
};

/** Partial holder of the current field context and the system settings. */
struct ResidentContextRef
{
    ResidentContext* context;
    LibSystemSettings* settings_record;
};

#ifdef __cplusplus
extern "C" {
#endif

extern const ResidentDispatchTable g_field_program_vtable;
extern ResidentArchive* g_resource_archive;
extern ResidentResourceQueue* g_resource_queue;
extern struct ResidentInputSystem* g_input_system;
extern ResidentReleaseQueues* g_resident_release_queues;
extern ResidentSound* g_sound;
extern ResidentContextRef* g_field_context_ref;
extern FieldRuntime* g_field_runtime;
extern u8 g_fixed_frame_step;
extern void* g_debris_effect;
extern void* g_smoke_effect;
extern void* g_falling_dust_effect;
extern class LibRenderer* g_renderer;
extern void* g_field_allocation_heap;
extern float g_frame_ticks;
extern float g_frame_seconds;

/** Set while a program (main after start-up, boot, the field) runs its main loop; nothing in the game reads it. */
extern u8 g_program_running;

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
/**
 * @brief Report whether the preloaders must wait for a running read.
 * @return True while a file or sound is being read, or a cancelled request has not ended.
 */
static inline bool field_records_blocked()
{
    if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue) || g_resource_queue->reading_sound)
    {
        return true;
    }

    return false;
}
#endif

#endif
