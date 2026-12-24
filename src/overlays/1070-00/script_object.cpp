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
#include "overlays/1070-00/debug_build.h"

extern const char D_334C70[];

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
 * @param keep_state Nonzero keeps the instruction index, the delay and the stack.
 */
void FieldDisplayScript::load_script(void* data, s32 keep_state)
{
    FieldScript::load_script(data, keep_state);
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

/**
 * @brief Test whether the debug state holds the field.
 * @param debug Debug state, or null.
 * @return True while its options are locked.
 */
static inline bool debug_paused(const FieldDebugState* debug)
{
    return debug ? debug->options_locked > 0 : false;
}

/**
 * @brief Report whether the field may run its scripts.
 * @return One when the context has a map and no flag or pending work blocks it.
 */
s32 FieldDisplayScript::can_run_scripts()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (!ctx->loader)
    {
        return 0;
    }

    if (ctx->state_flags.battle_starting || ctx->is_suspended || ctx->unkde_2 || debug_paused(ctx->debug_state) || field_event_skip_prompt_open(g_field_context_ref) || g_field_context_ref->context->state_flags.exit_pending
        || g_field_context_ref->context->state_flags.menu_open)
    {
        return 0;
    }

    return 1;
}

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

/**
 * @brief Queue a voice line, played from the keyed object when positional.
 * @param music Music number whose bank holds the voice.
 * @param voice Voice in the bank.
 * @param text_length Length of the text the voice speaks.
 * @param window Message window slot showing the text.
 * @param key Key of the speaking object, or -1.
 * @param positional Whether to play the voice from the keyed object.
 * @return Voice slot.
 */
s32 FieldDisplayScript::queue_voice_line(s32 music, s32 voice, s32 text_length, s32 window, s32 key, u32 positional)
{
    FieldMovieManager* movies = g_field_context_ref->context->movie_manager;

    if (movies)
    {
        movies->record_voice(music, voice);
    }

    void* emitter = 0;

    if (positional && key != -1)
    {
        FieldObject* object = g_field_context_ref->context->object_manager->find_object_by_id(key, 2);

        if (object)
        {
            if (object->type_flags & FIELD_TYPE_CHARACTER)
            {
                emitter = get_look_at_head(static_cast<FieldCharacterActor*>(object));
            }
            else
            {
                emitter = object->transform;
            }
        }
    }

    return g_field_context_ref->context->sounds->queue_voice(music, voice, text_length, window, emitter, positional);
}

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

/**
 * @brief Find where to show a keyed field object's window on screen: project the object and the focus object, then
 *        place the window above or below them and keep it on screen.
 * @param width Window width.
 * @param height Window height.
 * @param x Receives the window's left edge.
 * @param y Receives the window's top edge.
 * @param identifier Field object key.
 */
void FieldDisplayScript::resolve_field_object_display_position(float width, float height, float* x, float* y,
                                                             s32 identifier)
{
    *y = 0.0f;
    *x = 0.0f;
    FieldObject* object = g_field_context_ref->context->object_manager->find_object_by_id(identifier, -1);

    if (object)
    {
        lib_busy_object_set_channel(g_vif0_channel, 0);
        lib_busy_object_wait(g_vif0_channel);
        LibCamera* camera = reinterpret_cast<LibCamera*>(
            g_field_context_ref->context->camera->motion.attached_transform);
        LibMatrix44Value screen;
        screen = lib_multiply_matrices(camera->projection_matrix, camera->view_matrix);
        vu0_start_microprogram_1f0_vf5_vf8(&screen);
        FieldVec4A position;

        if (object->type_flags & FIELD_TYPE_CHARACTER)
        {
            LibTransform* transform = get_look_at_head(static_cast<FieldCharacterActor*>(object));

            if (transform)
            {
                if (!transform->matrix_ready)
                {
                    transform->update_transform_matrix();
                }

                position.x = transform->base_transform.m[0][3];
                position.y = transform->base_transform.m[1][3];
                position.z = transform->base_transform.m[2][3];
                position.w = 1.0f;
                position.y += 10.0f;
            }
            else
            {
                position = object->position;
            }
        }
        else
        {
            position = object->position;
        }

        vu0_wait_microprogram();
        vu0_start_microprogram_vf5(&position);
        LibDisplay* display = g_display;
        s32 bounds[4];
        bounds[0] = GS_COORDINATE_CENTRE - display->display_area.width / 2;
        bounds[1] = GS_COORDINATE_CENTRE - display->display_area.height / 2;
        bounds[2] = GS_COORDINATE_CENTRE + display->display_area.width / 2;
        bounds[3] = GS_COORDINATE_CENTRE + display->display_area.height / 2;
        ResidentContextRef* ref = g_field_context_ref;
        LibTransform* focus = get_look_at_head(ref->context->player);

        if (!focus->matrix_ready)
        {
            focus->update_transform_matrix();
        }

        FieldVec4A top;
        top.x = matrix_row_vector(focus->base_transform, 0).w;
        top.y = matrix_row_vector(focus->base_transform, 1).w;
        top.z = matrix_row_vector(focus->base_transform, 2).w;
        top.w = 1.0f;
        top.y += 10.0f;
        vu0_wait_microprogram();
        vu0_read_vf6(&position);
        vu0_start_microprogram_vf5(&top);
        float span_x = bounds[2] - bounds[0];
        float span_y = bounds[3] - bounds[1];
        position.x -= bounds[0];
        position.y -= bounds[1];
        position.x *= 640.0f / span_x;
        position.y *= 480.0f / span_y;

        if (position.x < -64.0f || position.x > 704.0f || position.y < -64.0f || position.y > 512.0f)
        {
            func_002BB300(g_field_context_ref->context->debug_state, 0x3D, identifier, 0);
        }

        vu0_wait_microprogram();
        vu0_read_vf6(&top);
        top.y -= bounds[1];
        top.y *= 480.0f / span_y;
        float low = ee_min(position.y, top.y);
        float high = ee_max_in_place(position.y, top.y);

        if (480.0f - high >= 48.0f + height)
        {
            position.y = 32.0f + high;
        }
        else if (low >= 64.0f + height)
        {
            position.y = low - (32.0f + height);

            if (32.0f + (position.y + height) > 480.0f)
            {
                position.y = 480.0f - (32.0f + height);
            }
        }
        else if (position.y > 240.0f)
        {
            if (position.y - height - 64.0f < 16.0f)
            {
                position.y = 16.0f;
            }
            else
            {
                position.y = position.y - (64.0f + height);
            }
        }
        else if (64.0f + (position.y + height) > 416.0f)
        {
            position.y = 480.0f - height - 16.0f;
        }
        else
        {
            position.y = position.y + 64.0f;
        }

        position.x -= width / 2.0f;

        if (position.x < 16.0f)
        {
            position.x = 16.0f;
        }

        if (position.x + width > 624.0f)
        {
            position.x = 624.0f - width;
        }

        *x = position.x;
        *y = position.y;
    }
}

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

/**
 * @brief Start the script's camera shake, attaching a shake object first if it has none.
 * @param state Field script context.
 * @param strength Strength to shake at.
 * @param duration Time before the shake fades out, or zero to shake until stopped.
 * @param ramp_duration Time to reach the new strength, or zero to switch at once.
 * @param speed How fast the offset moves and picks new targets.
 */
void start_camera_shake(FieldDisplayScript* state, float strength, float duration, float ramp_duration, float speed)
{
    FieldCameraShake* shake =
        static_cast<FieldCameraShake*>(find_attached_object(state, 5));

    if (!shake)
    {
        shake = new FieldCameraShake;

        if (!shake)
        {
            func_115C20(165, D_334C70, 0xA06B, 0, 0, 0, 0);
            return;
        }

        state->append_node(shake, LibUpdateList::DEFAULT_NODE_KIND);
    }

    shake->start(strength, duration, ramp_duration, speed);
}

#pragma push
#pragma inline_depth(5)
/**
 * @brief Start the script's pad vibration, attaching a vibration object first if it has none.
 * @param state Field script context.
 * @param small_motor Small motor setting.
 * @param large_motor Large motor level to reach.
 * @param duration Time before the vibration ends.
 * @param ramp_duration Time to reach the large motor level, or zero to set it at once.
 */
void start_vibration(FieldDisplayScript* state, u8 small_motor, u8 large_motor, float duration, float ramp_duration)
{
    FieldPadVibration* vibration =
        static_cast<FieldPadVibration*>(find_attached_object(state, 4));

    if (!vibration)
    {
        vibration = new FieldPadVibration;

        if (!vibration)
        {
            func_115C20(147, D_334C70, 0xA06A, 0, 0, 0, 0);
            return;
        }

        state->append_node(vibration, LibUpdateList::DEFAULT_NODE_KIND);
    }

    vibration->start(small_motor, large_motor, duration, ramp_duration);
}
#pragma pop

/**
 * @brief Return the address of one of the eight transition slots.
 * @param effects Display effects owning the slots.
 * @param index Slot index.
 * @return Address of the slot.
 */
static inline FieldColorTransition** transition_slot(FieldDisplayEffects* effects, u8 index)
{
    return &effects->transitions[index];
}

/**
 * @brief Start a screen transition: mode 3 replaces the full-screen transition, other modes start (creating if
 *        needed) the transition in one of the eight effect slots.
 * @param script Field script.
 * @param index Effect slot.
 * @param start_color Start colour.
 * @param end_color End colour.
 * @param mode Transition mode.
 * @param flag Flag passed to the transition.
 * @param options Bit 0 selects draw bucket 9, bit 1 draw bucket 10.
 * @param duration Transition time.
 * @param angle Transition angle.
 * @param third Third transition value.
 * @return The transition, or null when the full-screen transition failed to start.
 */
FieldColorTransition* start_screen_transition(FieldDisplayScript* script, u32 index, u32 start_color, u32 end_color, s8 mode,
                                u32 flag, u32 options, float duration, float angle, float third)
{
    if (mode == 3)
    {
        if (script->texture_transition)
        {
            lib_object_detach_owner(script->texture_transition);
            script->texture_transition->destroy();
            script->texture_transition = 0;
        }

        script->texture_transition = new FieldTextureTransition;

        if (!script->texture_transition)
        {
            func_115C20(104, D_334C70, 0xA069, 0, 0, 0, 0);
            return 0;
        }

        if (script->texture_transition->start(start_color, end_color, duration, mode, flag, angle, third))
        {
            u8 bits = options;

            if (bits & 1)
            {
                script->texture_transition->draw_bucket_default = 9;
            }

            if (bits & 2)
            {
                script->texture_transition->draw_bucket_default = 10;
            }

            static_cast<LibRenderer*>(g_renderer)->append_node(script->texture_transition, -1);
            return script->texture_transition;
        }

        if (script->texture_transition)
        {
            script->texture_transition->destroy();
            script->texture_transition = 0;
        }

        return 0;
    }

    FieldColorTransition** slot = transition_slot(&script->effects, index);

    if (!*slot)
    {
        *slot = new FieldColorTransition;

        if (!*slot)
        {
            func_115C20(125, D_334C70, 0xA069, 0, 0, 0, 0);
            return 0;
        }

        (*slot)->index = index;
        static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, *slot, -1);
    }

    (*slot)->start(start_color, end_color, duration, mode, flag, angle, third);
    u8 bits = options;

    if (bits & 1)
    {
        (*slot)->draw_bucket_default = 9;
    }

    if (bits & 2)
    {
        (*slot)->draw_bucket_default = 10;
    }

    return *slot;
}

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

/**
 * @brief Set the pad every message window and the choice window listen to.
 * @param script Script with the windows.
 * @param pad Pad index.
 */
static inline void set_script_windows_pad(FieldDisplayScript* script, u8 pad)
{
    for (s32 i = 0; i < 16; i++)
    {
        if (script->windows[i])
        {
            script->windows[i]->text.pad_index = pad;
        }
    }

    if (script->choice_window)
    {
        script->choice_window->pad_port = pad;
    }
}

/**
 * @brief Advance the script context unless the field is paused or has no object list, then move the message
 * windows to the second pad when the debug screen opened and back when it closed.
 */
void FieldDisplayScript::update()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (ctx->loader->is_loading)
    {
        return;
    }

    if (ctx->object_manager)
    {
        ctx->object_manager->clear_actor_tint_flags();
    }
    else
    {
        return;
    }

    FieldScript::update();

    if (debug_screen_opened)
    {
        set_script_windows_pad(this, 1);
        debug_screen_opened = 0;
    }

    if (debug_screen_closed)
    {
        set_script_windows_pad(this, 0);
        debug_screen_closed = 0;
    }
}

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

// TODO: The game calls the FieldScriptContext and FieldUpdateList constructors here but inlines FieldScript's,
// which only inline_depth(1) gives. MWCC takes the depth when it reads the token after the closing brace, so the pop
// sits after the next function's declarator.
#pragma push
#pragma inline_depth(1)
/** @brief Clear the display effects and attachments, then fill the field command handler tables. */
FieldDisplayScript::FieldDisplayScript()
{
    for (s32 i = 0; i < 8; i++)
    {
        effects.objects[i] = 0;
    }

    texture_transition = 0;
    label = 0;
    movie = 0;
    movie_slot = 0;
    event_skip_prompt = 0;
    event_call_flags = 0;
    rising_message_open = false;
    debug_screen_opened = false;
    debug_screen_closed = false;
    fill_command_tables();
}

void* func_00231BA0(void* object)
{
    FieldSecondaryVTable10* state = (FieldSecondaryVTable10*)object;
    func_4D9140(object);
    state->vtable = D_16ACE0;
    return object;
}

/** @brief Initialize the script registers, stack depth and command flags. */
FieldScriptContext::FieldScriptContext()
#pragma pop
{
    delay = 0.0f;
    stack_depth = 0;
    instruction_index = 0;
    active_packet = 0;
    result = 0;
    event_active = 0;
    party_saved = 0;
}
