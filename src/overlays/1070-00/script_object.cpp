#include "include_asm.h"
#include "overlays/1070-00/text_00223F90.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_random.h"
#include "main/utility.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "clamp.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/pad_vibration.h"
#include "overlays/lib/character.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/script_camera_commands.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"

/**
 * @brief Find the next script record of a kind, starting at a byte offset.
 * @param script Script context to search.
 * @param offset Byte offset into the script, rounded down to a word boundary.
 * @param kind Record kind to find.
 * @return The record, or null when an end or kind-6 record comes first.
 */
static inline const u32* find_script_record(FieldScript* script, u32 offset, u32 kind)
{
    const u32* record = (const u32*)((u8*)script->script_data + (offset & ~3));

    for (;;)
    {
        u32 code = *record >> 8;

        if (code == 0 || code == 6)
        {
            break;
        }

        if (code == kind)
        {
            return record;
        }

        record += (*record & 0xFF) + 1;
    }

    return 0;
}

extern float D_001B66B4;

extern FieldContextRef* D_001B64B0;

extern void* D_001B6620;

void func_4D7EB0(void* object);

void func_4EAB40(void* object);

s32 func_00209810(void* object);

s32 func_00209860(void* object);

void func_121E80(void* owner, void* object);

void func_002090B0(void* object);

u8 func_002CDB60(void* object);

void func_4D9140(void* object);

extern u8 D_16ACE0[];

/** Partial receiver exposing the secondary vtable pointer at offset 0x10. */
struct FieldSecondaryVTable10
{
    u8 unk00[0x10];
    void* vtable;
};

/** Partial callback interface with methods at offsets 0x64 through 0x70. */
class FieldCallbackDispatch64
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34(s32 value);

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void slot64();

    virtual void slot68();

    virtual void slot6c();

    virtual void slot70();

    virtual void slot74();

    virtual void slot78();

    virtual float slot7c();
};

/** Partial callback interface with a method at vtable offset 0x98. */
class FieldCallbackDispatch98 : public FieldCallbackDispatch64
{
public:
    virtual void slot80();

    virtual void slot84();

    virtual void slot88();

    virtual void slot8c();

    virtual void slot90();

    virtual void slot94();

    virtual void callback98();
};

float func_00230440(void* object)
{
    return D_001B66B4;
}

/**
 * @brief Load script data as FieldScript::load_script does, then clear the saved player state and the script label.
 * @param data Script data.
 * @param fallback_resources Resource data loaded when the script data has none.
 * @param keep_state Nonzero keeps the instruction index, the delay and the stack.
 */
void FieldDisplayScript::load_script(void* data, void* fallback_resources, s32 keep_state)
{
    FieldScript::load_script(data, fallback_resources, keep_state);
    return_position = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    return_rotation = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    return_camera_heading = 0.0f;
    event_call_flags = 0;
    rising_message_open = 0;
    release_script_label(this);
}

s32 func_002304D0(void* object)
{
    return D_001B64B0->context->unk50 != 0;
}

s32 func_002304F0(void* object)
{
    return 1;
}

s32 func_00230500(void* object)
{
    return 1;
}

/**
 * @brief Get a stored character name from the resident save section.
 * @param index One-based character slot.
 * @return The slot's fixed-width name.
 */
char* FieldDisplayScript::get_character_name(s32 index)
{
    FieldRuntimeValues* section = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    return section->names[index - 1];
}

void func_00230570(void)
{
    func_002090B0(D_001B64B0->context->unk58);
}

/** @brief Reassign the sound banks to the party's characters and rebuild the battle resource requests. */
void FieldDisplayScript::refresh_field_character_state()
{
    ResidentSoundBankSet* set = g_field_context_ref->context->sound_banks;

    if (set)
    {
        if (resident_sound_bank_set_get_pending(set))
        {
            resident_sound_bank_set_apply_pending(set);
            resident_sound_bank_set_cancel(set);
        }

        LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

        for (s32 i = 0; i < 3; i++)
        {
            resident_sound_bank_set_assign(set, i, records[i].character_id);
        }

        s32 cost = resident_sound_bank_set_get_pick_cost(set);

        if (cost > 0)
        {
            resident_sound_bank_set_pick_variants(set, cost + 300);
        }

        FieldBattleResourcePreloader* preloader = g_field_context_ref->context->battle_preloader;

        if (preloader)
        {
            preloader->rebuild_requests();
        }
    }
}

s32 func_00230680(void)
{
    u8 result = func_002CDB60(D_001B64B0->context);
    return (result != 0) ^ 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_object", func_002306B0);

/**
 * @brief Return -1 for a negative byte, otherwise query the shared context.
 * @param object Unused receiver retained by the callback signature.
 * @param value Signed byte used to select the result path.
 * @return Negative one or the shared helper result.
 */
s32 func_00230790(void* object, s8 value)
{
    if (value < 0)
    {
        return -1;
    }

    return func_00209810(D_001B64B0->context->unk58);
}

/**
 * @brief Return -1 for a negative byte, otherwise query the shared context.
 * @param object Unused receiver retained by the callback signature.
 * @param value Signed byte used to select the result path.
 * @return Negative one or the shared helper result.
 */
s32 func_002307D0(void* object, s8 value)
{
    if (value < 0)
    {
        return -1;
    }

    return func_00209860(D_001B64B0->context->unk58);
}

/**
 * @brief Clear one or all field requests and optionally destroy the message windows.
 * @param index Request slot, or -1 for all slots.
 * @param release Whether to stop the read-ahead voice and destroy the windows.
 */
void FieldDisplayScript::stop_voices(s8 index, u32 release)
{
    g_field_context_ref->context->sounds->stop_voice(index);

    if (release)
    {
        resident_sound_free_read_ahead(g_sound);

        FieldScriptMessageWindow** windows = this->windows;

        for (s32 i = 0; i < 16; i++)
        {
            if (windows[i])
            {
                windows[i]->destroy();
                windows[i] = 0;
            }
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_object", func_002308A0);

/**
 * @brief Forward an event value to the keyed field object.
 * @param event Event value.
 * @param identifier Field object key.
 * @param value Scalar value.
 */
void FieldDisplayScript::send_object_face_event(u8 event, u32 identifier, float value)
{
    FieldObject* object = g_field_context_ref->context->object_manager->find_object_by_id(identifier, 8);

    if (object && (object->type_flags & FIELD_TYPE_CHARACTER))
    {
        reinterpret_cast<FieldCharacterActor*>(object)->send_face_event(event, value);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_object", func_00230A20);

/**
 * @brief Find the next script record of a kind, starting at a byte offset.
 * @param offset Byte offset into the script, rounded down to a word boundary.
 * @param kind Record kind to find.
 * @return The record, or null when an end or kind-6 record comes first.
 */
const u32* FieldScript::find_next_record(u32 offset, u32 kind)
{
    return find_script_record(this, offset, kind);
}

s32 find_script_coordinates(FieldDisplayScript* state, u32 offset, float* position, u32* word, u32* packed)
{
    const u32* record = find_script_record((FieldScript*)state, offset, 0x3A);

    if (record)
    {
        *word = record[1];
        *packed = record[2];
        position[0] = (s32)record[3];
        position[1] = (s32)record[4];
        position[2] = (s32)record[5];
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_object", func_00231120);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_object", func_00231210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_object", func_00231360);

/** @brief Unlink the transition, destroy it and release the attached objects. */
void FieldTextureTransition::destroy()
{
    unlink();
    LibTransformOwner::destroy();

    for (s32 i = 0; i < 16; i++)
    {
        if (captures[i])
        {
            lib_object_detach_owner(captures[i]);
            captures[i]->destroy();
            captures[i] = 0;
        }
    }
}

/**
 * @brief Find the field object that owns the script.
 * @return The owning field object, or null if none matches.
 */
FieldObject* FieldScriptContext::find_owner()
{
    return g_field_context_ref->context->object_manager->find_object_by_id((active_packet >> 16) & 0xFFFF, -1);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_object", func_002316F0);

/** @brief Release the display effects and attachments, then queue the object for release. */
void FieldDisplayScript::release()
{
    for (s32 i = 0; i < 8; i++)
    {
        if (effects.objects[i])
        {
            lib_object_detach_owner(effects.objects[i]);
            effects.objects[i]->release();
            effects.objects[i] = 0;
        }
    }

    if (texture_transition)
    {
        lib_object_detach_owner(texture_transition);
        texture_transition->destroy();
        texture_transition = 0;
    }

    if (movie)
    {
        movie->release();
        movie = 0;
    }

    release_script_label(this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Detach the receiver, then process it through the shared owner.
 * @param object Receiver to detach and process.
 */
void func_00231920(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Invoke the receiver's callback, then run its shared follow-up helper.
 * @param object Receiver used for both calls.
 */
void func_00231950(FieldCallbackDispatch98* object)
{
    object->callback98();
    func_4EAB40(object);
}

/** @brief Destroy the script context. */
FieldDisplayScript::~FieldDisplayScript()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_object", func_00231A10);

void* func_00231BA0(void* object)
{
    FieldSecondaryVTable10* state = (FieldSecondaryVTable10*)object;
    func_4D9140(object);
    state->vtable = D_16ACE0;
    return object;
}

/** @brief Initialize the script registers, stack depth and command flags. */
FieldScriptContext::FieldScriptContext()
{
    delay = 0.0f;
    stack_depth = 0;
    instruction_index = 0;
    active_packet = 0;
    result = 0;
    event_active = 0;
    party_saved = 0;
}
