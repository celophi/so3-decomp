#include "include_asm.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform_vu0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "ee.h"
#include "overlays/lib/renderer.h"
#include "main/sound_stream.h"
#include "overlays/lib/save_data.h"
#include "main/entry_table.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_frame.h"
#include "main/object_list.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

extern u64 D_4FC540[];

extern float D_001B66B4;

void func_4EA1E0(void);

void func_441010(void* object);

void func_441070(void* object);

void func_002881D0(void* object);

extern void* __vt__15LibListSentinel;

void func_4441E0(void* object);

extern u8 D_171680[];

extern u8 D_171690[];

void func_123230(void);

extern u8 D_16C380[];

s32 func_108030(void* object, u32 first, u32 second, u32 third, u32 fourth);

/** Partial receiver initialized by func_00288210. */
struct FieldClassStateAB80
{
    void* vtable;
    u32 unk04;
    u32 unk08;
};

/** Partial receiver with the shared value pointer at offset 0x80D8. */
struct FieldSharedValue80D8
{
    u8 unk00[0x80D8];
    void* unk80d8;
};

/** Partial receiver initialized by func_0028B110. */
struct FieldInitializedStateB110
{
    u8 unk00[4];
    u32 unk04;
    u8 unk08[0x0D];
    u8 unk15;
    u8 unk16[2];
    void* unk18;
};

s32 func_00288030(void* object)
{
    return 4;
}

/** @brief Destroy the movie player. */
FieldMoviePlayer::~FieldMoviePlayer()
{
}

void func_002880B0(unsigned __int128* destination, const unsigned __int128* source)
{
    *destination = *source;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_002880C0);

s32 func_00288180(const FieldReceiver78* object)
{
    return object->unk134;
}

/**
 * @brief Initialize the receiver, install its vtable, and return it.
 * @param object Receiver to initialize.
 * @return The initialized receiver.
 */
FieldClassStateAB80* func_00288190(FieldClassStateAB80* object)
{
    func_002881D0(object);
    object->vtable = D_171690;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", __ct__9LibMarkerFv);

/** Initialize the object through its base helper and set its derived state. */
void* func_00288210(void* object)
{
    FieldClassStateAB80* state = (FieldClassStateAB80*)object;
    func_00288250(object);
    state->vtable = &__vt__15LibListSentinel;
    state->unk04 = 0;
    state->unk08 = 0;
    return object;
}

extern void* __vt__7LibLink;

void* func_00288250(void* object)
{
    *(void**)object = &__vt__7LibLink;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_00288270);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_00288310);

FieldContext* func_00288640(const FieldContextRef* ref)
{
    return ref->context;
}

s32 func_00288650(const void* sentinel, const void* node)
{
    return sentinel == node;
}

FieldResourceListNode* func_00288660(const FieldResourceListNode* node)
{
    return node->next;
}

void* func_00288670(void* object)
{
    return object;
}

char* func_00288680(FieldContextE4* object)
{
    return object->unk140;
}

void* func_00288690(const FieldContextRef* ref)
{
    return ref->context->unke4;
}

u8 func_002886A0(const FieldReceiver78* object)
{
    return object->unk138;
}

void func_002886B0(const FieldContextRef* ref, void* object)
{
    ref->context->unke0 = object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_002886C0);

void func_00288710(FieldContext* context, s32 value)
{
    context->unkde_3 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_00288730);

void func_00288820(FieldReceiver78* object, s32 value)
{
    object->unk00 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_00288830);

u64 func_002893B0(s32 index)
{
    return D_4FC540[index];
}

/**
 * @brief Copy four vectors to an intermediate destination, then to the receiver.
 * @param destination Final destination for the vectors.
 * @param intermediate Destination copied from source before the final copy.
 * @param source Source of the four vectors.
 * @return The final destination pointer.
 */
void* func_002893D0(void* destination, void* intermediate, const void* source)
{
    unsigned __int128* intermediateWords = (unsigned __int128*)intermediate;
    const unsigned __int128* sourceWords = (const unsigned __int128*)source;
    intermediateWords[0] = sourceWords[0];
    intermediateWords[1] = sourceWords[1];
    intermediateWords[2] = sourceWords[2];
    intermediateWords[3] = sourceWords[3];
    return func_00289410(destination, intermediate);
}

void* func_00289410(void* destination, const void* source)
{
    unsigned __int128* destinationWords = (unsigned __int128*)destination;
    const unsigned __int128* sourceWords = (const unsigned __int128*)source;
    destinationWords[0] = sourceWords[0];
    destinationWords[1] = sourceWords[1];
    destinationWords[2] = sourceWords[2];
    destinationWords[3] = sourceWords[3];
    return destination;
}

void func_00289440(void)
{
    func_4EA1E0();
}

void* func_00289460(void* object)
{
    return object;
}

s32 func_00289470(const FieldLargeTarget* object)
{
    return object->unk8098 == 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_00289490);

void func_00289660(FieldLargeState* object, void* value)
{
    object->unk15e790 = value;
}

float func_00289670(void* object)
{
    return D_001B66B4;
}

FieldLargeTarget* func_00289680(const FieldLargeSubobject* object)
{
    return object->unk15e640;
}

FieldLargeSubobject* func_00289690(FieldLargeState* object)
{
    return &object->unkc0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_002896A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_00289790);

FieldVector* func_00289830(FieldVector* vectors, s32 index)
{
    return &vectors[index];
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_00289840);

void func_002898B0(void* object)
{
    func_441010((u8*)object + 0xC0);
}

s16 func_002898D0(const FieldLargeState* object)
{
    return object->unk15e786;
}

s16 func_002898E0(const FieldLargeState* object)
{
    return object->unk15e784;
}

void func_002898F0(void* object)
{
    func_441070((u8*)object + 0xC0);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_00289910);

void func_002899A0(FieldObjectFlags* object, u16 mask)
{
    object->unk6c &= mask;
}

void func_002899B0(FieldObjectFlags* object, s32 value)
{
    object->unk6e = value;
}

void* func_002899C0(void* object)
{
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_002899D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_00289A80);

u32 func_00289CC0(const FieldIndexedRef* object, s32 index)
{
    return object->source->unk10->words[index];
}

u8 func_00289CE0(const FieldLargeState* object)
{
    return object->unk15e78c;
}

u8 func_00289CF0(const FieldSecondaryState* object)
{
    return object->unkf17b;
}

void* func_00289D00(const FieldContextRef* ref)
{
    return ref->context->unk58;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00289D10(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_00289D40(FieldContext38* object)
{
    object->unk5c4 = 0;
}

void* func_00289D50(const FieldContextRef* ref)
{
    return ref->context->unk38;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_00289D60);

void func_0028A0A0(FieldLargeState* object, s32 first, s32 second, s32 third)
{
    func_0028A100(func_00289680(&object->unkc0), first, second, third);
}

void func_0028A100(FieldLargeTarget* object, s32 first, s32 second, s32 third)
{
    object->unk80ac = first;
    object->unk80b0 = second;
    object->unk80b4 = third;
}

void func_0028A130(FieldLargeState* object, float first, float second)
{
    func_0028A180(func_00289680(&object->unkc0), first, second);
}

void func_0028A180(FieldLargeTarget* object, float first, float second)
{
    object->unk80c4 = first;
    object->unk80c8 = second;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028A1A0);

/** Initialize the receiver and install its shared value pointer. */
void* func_0028A210(void* object)
{
    FieldSharedValue80D8* state = (FieldSharedValue80D8*)object;
    func_4441E0(object);
    state->unk80d8 = D_171680;
    return object;
}

s32 func_0028A250(s32 first, s32 second)
{
    s32 product = first * second;
    s32 half = product * 9 / 2;
    s32 subtotal = half + 1283948;
    return subtotal + product * 8 + 677824;
}

void func_0028A290(FieldWordState* object, s32 value)
{
    object->unk2c = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028A2A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028A360);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028A440);

void func_0028A790(FieldLargeState* object, u8 value)
{
    func_0028A7D0(func_00289680(&object->unkc0), value);
}

void func_0028A7D0(FieldLargeTarget* object, u8 value)
{
    object->unk80d4 = value;
}

u8 func_0028A7E0(const FieldByteStateOwner* object)
{
    return func_0028A800(&object->unk120);
}

u8 func_0028A800(const FieldByteState* object)
{
    return object->unk04;
}

void* func_0028A810(const FieldContextRef* ref)
{
    return ref->context->unk30;
}

void* func_0028A820(const FieldContextRef* ref)
{
    return ref->context->unk40;
}

void* func_0028A830(const FieldContextRef* ref)
{
    return ref->context->unk2c;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028A840);

void* func_0028A8B0(const FieldContext18* object)
{
    return object->unk3a0;
}

void* func_0028A8C0(const FieldContextRef* ref)
{
    return ref->context->unk18;
}

void* func_0028A8D0(FieldContextE4* object)
{
    return object->unkb4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028A8E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028AFB0);

s32 resident_sound_is_stream_state_set(void* object)
{
    void* target = *(void**)object;
    return func_108030(target, 0, 0, 0, 1) != 0;
}

void func_0028B070(FieldAllocatedState* object, s32 value)
{
    object->unk0c = value;
}

void func_0028B080(FieldAllocatedState* object, u8 value)
{
    object->unk18 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028B090);

/** Initialize the receiver fields and run its no-argument helper. */
void* func_0028B110(void* object)
{
    FieldInitializedStateB110* state = (FieldInitializedStateB110*)object;
    state->unk18 = D_16C380;
    state->unk04 = 0;
    state->unk15 = 0;
    func_123230();
    return object;
}

s32 func_0028B150(const FieldContext58* object)
{
    return object->unk1b4 == -2;
}

s32 func_0028B170(const FieldSlotObject* object)
{
    return object->unka0;
}

FieldSlotObject* func_0028B180(const FieldContext38* object, u8 index)
{
    return object->unk598[index];
}

void* func_0028B1A0(const FieldContextRef* ref)
{
    return ref->context->unk3c;
}

void* func_0028B1B0(const FieldContextRef* ref)
{
    return ref->context->unk14;
}

void func_0028B1C0(FieldLinkedObject* object, void* receiver)
{
    object->unk18 = receiver;
}

void* func_0028B1D0(const FieldContextRef* ref)
{
    return ref->context->unk54;
}

void* func_0028B1E0(const FieldContextRef* ref)
{
    return ref->context->unk04;
}

void* func_0028B1F0(const FieldContextRef* ref)
{
    return ref->context->unk4c;
}

s32 func_0028B200(const FieldFlaggedObject* object)
{
    return object->unk49 & 1;
}

FieldFlaggedObject* func_0028B210(const FieldFlaggedObjectRef* object)
{
    return object->unk1c;
}

void func_0028B220(FieldContext* context, s32 value)
{
    context->unkdc_1 = value;
}

void func_0028B240(FieldContext38* object)
{
    object->unk5c0 = 0;
}

/**
 * @brief Set the object's key pair, unless the first key is already set, and mark it changed.
 * @param first New first key.
 * @param second New second key.
 */
void FieldChangeMovie::queue_movie(s32 first, u32 second)
{
    if (movie_index != first)
    {
        movie_index = first;
        field_index = second;
        play_pending = 1;
        change_requested = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028B2A0);

extern void* __vt__16FieldClass16AB60;

void* func_0028B380(void* object)
{
    *(void**)object = &__vt__16FieldClass16AB60;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028B3A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028B400);

s32 func_0028B460(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028B470);

s32 func_0028B4E0(void* object)
{
    return 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/movie_player", func_0028B4F0);
