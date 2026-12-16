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

struct FieldClass150F90;

struct FieldClass150C10;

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
typedef struct ResidentContext08
{
    u8 unk00[0x54];
    float unk54;
    u8 unk58[8];
    u8 unk60;
    u8 unk61[0x57];
    s32 unkb8;
    u8 unkbc[0x20];
    struct FieldClass150F90* current_object;
    struct FieldClass153730* unke0;
    u8 unke4[0xF];
    u8 unkf3;
    u8 unkf4;
    u8 unkf5_0 : 1;
    u8 unkf5_1 : 1;
    u8 unkf5_2 : 1;
    u8 unkf5_3 : 1;
    u8 unkf5_4 : 1;
    u8 unkf5_5 : 1;
    u8 unkf5_6_7 : 2;
} ResidentContext08;

/** Partial attached receiver reached through the field context at offset 0x44. */
typedef struct ResidentContextObject52
{
    u8 unk00[0x20];
    float unk20;
    u8 unk24[4];
    void* unk28;
    u8 unk2c[8];
    u32 unk34;
    u32 unk38;
    u32 unk3c;
    u32 unk40;
    u8 unk44[0xD];
    u8 unk51_0 : 1;
    u8 unk51_1 : 1;
    u8 unk51_2 : 1;
    u8 unk51_3_5 : 3;
    u8 unk51_6 : 1;
    u8 unk51_7 : 1;
    u8 unk52_0 : 1;
    u8 unk52_1_7 : 7;
} ResidentContextObject52;

/** Partial object at offset 0x38 of the field context. */
typedef struct ResidentContextObject38
{
    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x40C];
    s32 unk424;
    s32 unk428;
    u8 unk42c[0x20];
    s32 unk44c;
    u8 unk450[0x78];
    u8 unk4c8_0 : 1;
    u8 unk4c8_1_7 : 7;
    u8 unk4c9[0x103];
    void* unk5cc;
    void* unk5d0;
    void* unk5d4;
} ResidentContextObject38;

/** Record at field context offset 0xB0; script command func_0021E0B0 fills it from its operands. */
typedef struct ResidentContextB0
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    u8 unk08[8];
    float unk10;
    float unk14;
    float unk18;
    u8 unk1c[4];
} ResidentContextB0;

/** Flag byte at field context offset 0xDD (a separate member: functions testing two of its bits keep its address). */
typedef struct ResidentContextFlagsDD
{
    u8 unk0 : 1;
    u8 unk1 : 1;
    u8 unk2 : 1;
    u8 time_step_hold_active : 1;
    u8 unk4 : 1;
    u8 unk5 : 1;
    u8 unk6 : 1;
    u8 unk7 : 1;
} ResidentContextFlagsDD;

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
typedef struct ResidentContextObject58
{
    u8 unk00[0x1B4];
    s32 unk1b4;
    s32 unk1b8;
    s32 unk1bc;
    u8 unk1c0[4];
    s32 unk1c4;
    ResidentContextAttachment* unk1c8;
    u8 unk1cc[4];
    float unk1d0;
    float unk1d4;
    float unk1d8;
    float unk1dc;
    float unk1e0;
    s32 unk1e4;
    u8 unk1e8[2];
    u8 unk1ea_0 : 1;
    u8 music_stopped : 1;
    u8 unk1ea_2 : 1;
    u8 music_playing : 1;
    u8 unk1ea_4 : 1;
    u8 unk1ea_5_7 : 3;
} ResidentContextObject58;

/** Partial object at field context offset 0x64. */
typedef struct ResidentContextObject64
{
    u8 unk00[0x48];
    void* unk48;
} ResidentContextObject64;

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
    void* unk04;
    ResidentContext08* unk08;
    struct LibCameraContext* unk0c;
    ResidentContextInput10* input;
    void* unk14;
    void* unk18;
    void* unk1c;
    void* unk20;
    void* unk24;
    void* unk28;
    struct FieldResourceList14* unk2c;
    void* unk30;
    void* unk34;
    ResidentContextObject38* unk38;
    void* unk3c;
    void* unk40;
    ResidentContextObject52* unk44;
    struct LibListObject* unk48;
    struct FieldClass154CC0* unk4c;
    struct FieldDisplayBlendNode* display_blend_node;
    struct FieldListObject* unk54;
    ResidentContextObject58* unk58;
    void* unk5c;
    struct FieldObjectSlotOwner* object_slots;
    ResidentContextObject64* unk64;
    struct FieldClass1502A0* unk68;
    void* unk6c;
    void* unk70;
    struct ResidentHeap* unk74;
    struct ResidentHeap* unk78;
    void* unk7c;
    void* unk80;
    struct FieldClass150C10* update_callback;
    s32 render_count;
    u32 display_field;
    s32 update_count;
    s32 time_step_level;
    float time_step;
    float time_step_hold;
    float unkA0;
    float time_scale;
    s16 unka8;
    s16 unkaa;
    u8 unkac[4];
    ResidentContextB0 unkb0;
    u32 unkd0;
    u32 unkd4;
    s32 wait_skip_count;
    s8 unkdc;
    ResidentContextFlagsDD unkdd;
    u8 exit_requested : 1;
    u8 unkde_1 : 1;
    u8 unkde_2 : 1;
    u8 unkde_3 : 1;
    u8 unkde_4 : 1;
    u8 unkde_5 : 1;
    u8 skip_render : 1;
    u8 unkde_7 : 1;
    u8 unkdf_0 : 1;
    u8 unkdf_1 : 1;
    u8 unkdf_2 : 1;
    u8 unkdf_3_7 : 5;
} ResidentContext;

/** Partial resident record containing condition masks and checked Fol. */
typedef struct ResidentCheckedRecord
{
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u8 unk08[0x1B];
    u8 unk23;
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
    ResidentCheckedRecord* unk04;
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
