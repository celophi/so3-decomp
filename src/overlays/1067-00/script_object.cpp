#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/pad_vibration.h"
#include "overlays/lib/character.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "vu0.h"
#include "overlays/lib/image_capture.h"

float func_0020E4B0(void* object)
{
    return g_frame_ticks;
}

s32 has_display_blend_node(void* object)
{
    return g_field_context_ref->context->display_blend_node != 0;
}

s32 func_0020E4E0(void* object)
{
    return 1;
}

s32 func_0020E4F0(void* object)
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
    FieldNameSection* section = (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    return section->names[index - 1];
}

/**
 * @brief Read the text's voice and music cues into the field's sound list, switching to the bank they need.
 * @param slot Resource slot of the text.
 * @param key Key of the text in the slot.
 */
void FieldDisplayScript::pass_voice(s32 slot, u32 key)
{
    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->apply_text_music_cues(slot, key);
}

/** @brief Reassign the sound banks to the party's characters and rebuild the battle resource requests. */
void FieldDisplayScript::refresh_field_character_state()
{
    ResidentSoundBankSet* set = (ResidentSoundBankSet*)g_field_context_ref->context->sound_banks;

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

        FieldBattleResourcePreloader* preloader = (FieldBattleResourcePreloader*)g_field_context_ref->context->battle_preloader;

        if (preloader)
        {
            preloader->rebuild_requests();
        }
    }
}

/**
 * @brief Test whether the field context's state target has work pending.
 * @return Nonzero while work is pending.
 */
static inline u8 field_work_pending()
{
    return ((FieldDiscNoticeContext*)g_field_context_ref->context)->field_is_disc_notice_shown();
}

/**
 * @brief Report whether the field context has no state target work left.
 * @return True when nothing is pending.
 */
bool FieldDisplayScript::has_no_pending_field_work()
{
    return !field_work_pending();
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

    if (ctx->state_flags.battle_starting || ctx->is_suspended || field_list_window_open(g_field_context_ref) || g_field_context_ref->context->state_flags.exit_pending
        || g_field_context_ref->context->state_flags.menu_open)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Get a field request's state.
 * @param index Request slot, or a negative value for none.
 * @return The slot's state, or -1 for a negative slot.
 */
s32 FieldDisplayScript::is_voice_playing(s8 index)
{
    if (index < 0)
    {
        return -1;
    }

    return reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->is_voice_active(index);
}

/**
 * @brief Get a field request's progress.
 * @param index Request slot, or a negative value for none.
 * @return The slot's progress, or -1 for a negative slot.
 */
s32 FieldDisplayScript::get_voice_state(s8 index)
{
    if (index < 0)
    {
        return -1;
    }

    return reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->voice_state(index);
}

/**
 * @brief Clear one or all field requests and optionally destroy the message windows.
 * @param index Request slot, or -1 for all slots.
 * @param release Whether to stop the read-ahead voice and destroy the windows.
 */
void FieldDisplayScript::stop_voices(s8 index, u32 release)
{
    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->stop_voice(index);

    if (release)
    {
        resident_sound_free_read_ahead(g_sound);

        FieldScriptMessageWindow** windows = (FieldScriptMessageWindow**)this->windows;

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
    void* emitter = 0;

    if (positional && key != -1)
    {
        FieldObject* object =
            (FieldObject*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(key, 2);

        if (object)
        {
            if (object->type_flags & FIELD_TYPE_CHARACTER)
            {
                emitter = get_look_at_head((FieldCharacterLookAtView*)object);
            }
            else
            {
                emitter = object->transform;
            }
        }
    }

    return reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->queue_voice(music, voice, text_length, window, emitter, positional);
}

/**
 * @brief Forward an event value to the keyed field object.
 * @param event Event value.
 * @param identifier Field object key.
 * @param value Scalar value.
 */
void FieldDisplayScript::send_object_face_event(u8 event, u32 identifier, float value)
{
    FieldObject* object = (FieldObject*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(identifier, 8);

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
    FieldObject* object =
        (FieldObject*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(identifier, -1);

    if (object)
    {
        func_004D9AB0(D_001B65FC, 0);
        func_004D99B0(D_001B65FC);
        LibCamera* camera = reinterpret_cast<LibCamera*>(
            static_cast<FieldCamera*>(g_field_context_ref->context->camera)->motion.attached_transform);
        LibMatrix44Value screen;
        screen = func_004CF7C0(camera->projection_matrix, camera->view_matrix);
        vu0_start_microprogram_1f0_vf5_vf8(&screen);
        FieldVec4A position;

        if (object->type_flags & FIELD_TYPE_CHARACTER)
        {
            LibTransform* transform = reinterpret_cast<LibTransform*>(get_look_at_head((FieldCharacterLookAtView*)object));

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
        LibCameraContext* display = g_display;
        s32 bounds[4];
        bounds[0] = GS_COORDINATE_CENTRE - display->display_area.width / 2;
        bounds[1] = GS_COORDINATE_CENTRE - display->display_area.height / 2;
        bounds[2] = GS_COORDINATE_CENTRE + display->display_area.width / 2;
        bounds[3] = GS_COORDINATE_CENTRE + display->display_area.height / 2;
        ResidentContextRef* ref = g_field_context_ref;
        LibTransform* focus = reinterpret_cast<LibTransform*>(get_look_at_head((FieldCharacterLookAtView*)ref->context->player));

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

        // TODO: The game tests whether the point is on screen and then does nothing; probably a debug check that
        // compiled out.
        if (position.x < -64.0f || position.x > 704.0f || position.y < -64.0f || position.y > 544.0f)
        {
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

s32 find_script_coordinates(ResidentContextScript* state, u32 offset, float* position, u32* word, u32* packed)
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
void start_camera_shake(ResidentContextScript* state, float strength, float duration, float ramp_duration, float speed)
{
    FieldCameraShake* shake =
        static_cast<FieldCameraShake*>(find_attached_object(reinterpret_cast<FieldDisplayScript*>(state), 5));

    if (!shake)
    {
        shake = new FieldCameraShake;
        reinterpret_cast<FieldDisplayScript*>(state)->append_node(shake, LibUpdateList::DEFAULT_NODE_KIND);
    }

    shake->start(strength, duration, ramp_duration, speed);
}

// TODO: The game inlines the whole FieldPadVibration constructor chain here, one level more than the unit's
// default depth, so this function gets inline_depth(5).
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
void start_vibration(ResidentContextScript* state, u8 small_motor, u8 large_motor, float duration, float ramp_duration)
{
    FieldPadVibration* vibration =
        static_cast<FieldPadVibration*>(find_attached_object(reinterpret_cast<FieldDisplayScript*>(state), 4));

    if (!vibration)
    {
        vibration = new FieldPadVibration;
        reinterpret_cast<FieldDisplayScript*>(state)->append_node(vibration, LibUpdateList::DEFAULT_NODE_KIND);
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
            script->texture_transition->release();
            script->texture_transition = 0;
        }

        script->texture_transition = reinterpret_cast<FieldListObject*>(new FieldTextureTransition);

        if (reinterpret_cast<FieldTextureTransition*>(script->texture_transition)->start(start_color, end_color, duration, mode, flag, angle, third))
        {
            u8 bits = options;

            if (bits & 1)
            {
                reinterpret_cast<FieldTextureTransition*>(script->texture_transition)->draw_bucket_default = 9;
            }

            if (bits & 2)
            {
                reinterpret_cast<FieldTextureTransition*>(script->texture_transition)->draw_bucket_default = 10;
            }

            static_cast<LibRenderer*>(g_renderer)->append_node(script->texture_transition, -1);
            return reinterpret_cast<FieldTextureTransition*>(script->texture_transition);
        }

        if (script->texture_transition)
        {
            script->texture_transition->release();
            script->texture_transition = 0;
        }

        return 0;
    }

    FieldColorTransition** slot = transition_slot(&script->effects, index);

    if (!*slot)
    {
        *slot = new FieldColorTransition;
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
    return static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id((active_packet >> 16) & 0xFFFF, -1);
}

/** @brief Advance the script context unless the field is paused or has no object list. */
void FieldDisplayScript::update()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (ctx->loader->load_flags & 1)
    {
        return;
    }

    if (ctx->object_manager)
    {
        static_cast<FieldObjectManager*>(ctx->object_manager)->clear_actor_tint_flags();
    }
    else
    {
        return;
    }

    FieldScript::update();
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
        texture_transition->release();
        texture_transition = 0;
    }

    if (movie)
    {
        movie->destroy();
        movie = 0;
    }

    release_script_label(this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

void FieldChangeMovie::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Unlink the transition, then destroy it. */
void FieldColorTransition::destroy()
{
    unlink();
    LibTransformOwner::destroy();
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
    unk5d8 = 0;
    rising_message_open = false;
    fill_command_tables();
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
    event_mode = 0;
    party_saved = 0;
}
