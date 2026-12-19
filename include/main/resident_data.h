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
/** Partial view of the section selected by resource key four. */
typedef struct ResidentHudSection1B4
{
    u8 unk00[0x1B0];
    u32 unk1b0;
    u8 unk1b4[8];
    s32 unk1bc;
} ResidentHudSection1B4;

/** Partial object at offset 0x8 of the field context. */
typedef struct ResidentContextLoader
{
    u8 unk00[0x54];
    float preload_pause_time;
    u8 unk58[8];
    u8 load_flags;
    u8 unk61[0x57];
    s32 map_index;
    u8 unkbc[0x20];
    struct FieldObject* current_object;
    struct FieldMapWindow* map_window;
    u8 unke4[0xF];
    u8 step_ground_kind;
    u8 step_sound_bank;
    u8 unkf5_0 : 1;
    u8 preload_paused : 1;
    u8 unkf5_2 : 1;
    u8 shapes_hold_objects : 1;
    u8 uses_scene_clear_color : 1;
    u8 map_ready : 1;
    u8 unkf5_6_7 : 2;
} ResidentContextLoader;

/** Partial attached receiver reached through the field context at offset 0x44. */
typedef struct ResidentContextMenuCamera
{
    u8 unk00[0x20];
    float close_delay;
    u8 unk24[4];
    void* preview;
    u8 unk2c[8];
    u32 open_packet_offset;
    u32 open_packet;
    u32 close_packet_offset;
    u32 close_packet;
    u8 unk44[0xD];
    u8 menu_locked : 1;
    u8 invention_info_open : 1;
    u8 unk51_2 : 1;
    u8 unk51_3_5 : 3;
    u8 keep_menu_active : 1;
    u8 fog_cleared : 1;
    u8 unk52_0 : 1;
    u8 unk52_1_7 : 7;
} ResidentContextMenuCamera;

/** Partial object at offset 0x38 of the field context. */
typedef struct ResidentContextScript
{
    u8 unk00[0x14];
    float wait_timer;
    u8 unk18[0x40C];
    s32 list_window_result;
    s32 selected_slot;
    u8 unk42c[0x20];
    s32 grid_effect_enabled;
    u8 unk450[0x78];
    u8 event_active : 1;
    u8 unk4c8_1_7 : 7;
    u8 unk4c9[0x103];
    void* movie_player;
    void* movie_slot;
    void* list_opener;
} ResidentContextScript;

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

/** Partial object at field context offset 0x64. */
typedef struct ResidentContextItemPanel
{
    u8 unk00[0x48];
    void* action_prompt;
} ResidentContextItemPanel;

/** Partial input state exposing its unsigned control mask. */
typedef struct ResidentContextInput10
{
    u8 unk00[0x24];
    u16 mask;
} ResidentContextInput10;

/** Partial field context reached through g_field_context_ref. */
typedef struct ResidentContext
{
    u8 unk00[4];
    void* object_manager;
    ResidentContextLoader* loader;
    struct LibCameraContext* display;
    ResidentContextInput10* input;
    void* camera;
    void* player;
    void* battle_preloader;
    void* disc_notice;
    void* sound_banks;
    void* status_panel;
    struct FieldArchiveListView* archives;
    void* loader_list;
    void* loader_manager;
    ResidentContextScript* script;
    void* event_shapes;
    void* release_rings;
    ResidentContextMenuCamera* menu_camera;
    struct LibListObject* transform_list;
    struct FieldControllerList* controllers;
    struct FieldDisplayBlendNode* display_blend_node;
    struct FieldListObject* effects;
    ResidentContextSounds* sounds;
    void* transition_callback;
    struct FieldObjectSlotOwner* object_slots;
    ResidentContextItemPanel* item_panel;
    struct FieldUpdateList* occluders;
    void* field_heap;
    void* resident_heap;
    struct ResidentHeap* battle_heap;
    struct ResidentHeap* spare_heap;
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
    u32 unkd4;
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
    u8 unkdf_0 : 1;
    u8 unkdf_1 : 1;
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
    u8 unk26[0xE];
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
