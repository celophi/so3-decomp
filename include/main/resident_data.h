#ifndef SO3_MAIN_RESIDENT_DATA_H
#define SO3_MAIN_RESIDENT_DATA_H

#include "main/archive.h"
#include "main/heap.h"
#include "main/input.h"
#include "main/program.h"
#include "main/release_queue.h"
#include "main/sound.h"
#include "main/item_category.h"

typedef struct FieldRuntime FieldRuntime;

struct FieldObject;

struct FieldMapChange;

/** Partial resident resource storage containing the category entries. */
typedef struct ResidentObject1B64F8
{
    u8 unk00[0xEA60];
    ItemCreationCategoryRecord item_types[ITEM_TYPE_COUNT];
} ResidentObject1B64F8;
/** Record at field context offset 0xB0; script command func_0021E0B0 fills it from its operands. */
typedef struct ResidentScriptedBattle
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
} ResidentScriptedBattle;

/** Flag byte at field context offset 0xDD (a separate member: functions testing two of its bits keep its address). */
typedef struct ResidentContextStateFlags
{
    u8 credits_active : 1;
    u8 restore_active : 1;
    u8 movie_finished : 1;
    u8 time_step_hold_active : 1;
    u8 battle_starting : 1;
    u8 exit_pending : 1;
    u8 menu_open : 1;
    u8 menu_active : 1;
} ResidentContextStateFlags;

/** Partial polymorphic object attached to the field context. */
typedef struct ResidentContextAttachment
{
    void* vtable;
    u8 unk04[0x11];
    u8 unk15;
    u8 unk16[0x1E];
    u8 unk34;
} ResidentContextAttachment;

/** Partial object at field context offset 0x58. */
typedef struct ResidentContextSounds
{
    u8 unk00[0x1B4];
    s32 music_track;
    s32 previous_track;
    s32 default_track;
    u8 unk1c0[4];
    s32 fade_time;
    ResidentContextAttachment* music_loader;
    u8 unk1cc[4];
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
} ResidentContextSounds;

/** Partial field context reached through g_field_context_ref. */
typedef struct ResidentContext
{
    /**
     * @brief Test whether the disc notice is showing either of its notices.
     * @return True when either notice is shown; false when both are hidden or there is no disc notice.
     */
    bool is_disc_notice_shown();

    u8 unk00[4];
    class FieldObjectManager* object_manager;
    class FieldLoader* loader;
    struct LibCameraContext* display;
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
    class ResidentHeap* spare_heap;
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
    u8 unkac[4];
    ResidentScriptedBattle scripted_battle;
    u32 battle_options;
    u32 screen_step;
    s32 wait_skip_count;
    s8 language;
    ResidentContextStateFlags state_flags;
    u8 exit_requested : 1;
    u8 is_suspended : 1;
    u8 transition_active : 1;
    u8 action_prompt_active : 1;
    u8 action_prompt_disabled : 1;
    u8 unkde_5 : 1;
    u8 skip_render : 1;
    u8 exit_requested_by_button : 1;
    u8 single_payload_lists : 1;
    u8 near_save_point : 1;
    u8 movie_skipped : 1;
    u8 unkdf_3_7 : 5;
} ResidentContext;

/** Partial resident record containing condition masks and checked Fol. */
typedef struct ResidentCheckedRecord
{
    u16 action_button;
    u16 walk_button;
    u16 menu_button;
    u16 cancel_button;
    u8 unk08[0x1B];
    u8 map_mode;
    u8 unk24;
    u8 unk25_0_3 : 4;
    u8 unk25_4_5 : 2;
    u8 unk25_6 : 1;
    u8 unk25_7 : 1;
    u8 checksummed[0xE];
    u32 encoded_fol;
    u8 unk38[0x6C];
    u16 checksum;
    u16 checksum_seed;
} ResidentCheckedRecord;

/** Partial holder of the current field context and its condition masks. */
typedef struct ResidentContextRef
{
    ResidentContext* context;
    ResidentCheckedRecord* settings_record;
} ResidentContextRef;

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
extern void* g_field_class_1565a0;
extern void* g_field_class_1563c0;
extern void* g_field_class_155f30;
extern void* g_renderer;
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
 * @brief Report whether record processing must wait for the resident objects.
 *
 * Shared by FieldResourcePreloader::advance_requests and its FieldBattleResourcePreloader override.
 * @return True when the byte at offset 0x12183 of g_resource_archive is set,
 *         resident_update_resource_queue(g_resource_queue) reports pending cancellation, or
 *         the byte at offset 0x30
 *         of g_resource_queue is set.
 */
static inline bool field_records_blocked()
{
    if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue) || g_resource_queue->unk30)
    {
        return true;
    }

    return false;
}
#endif

#endif
