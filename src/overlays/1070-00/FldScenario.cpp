#include "include_asm.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/CharacterManager.h"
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
#include "overlays/1067-00/HeroCharacter.h"
#include "overlays/1067-00/cbasefile.h"
#include "overlays/1067-00/menu_resources.h"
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
#include "overlays/1067-00/AnimationCharacter.h"
#include "overlays/1067-00/NPCCharacter.h"
#include "overlays/1067-00/CharacterFace.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/ReadBattleData.h"
#include "overlays/1067-00/ReadFileData.h"
#include "clamp.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/MapManager.h"
#include "overlays/1067-00/BlockEffect.h"
#include "overlays/1067-00/SceSystem.h"
#include "overlays/1067-00/BattleSwitcher.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/Scenario.h"
#include "main/input.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/FldSavedState.h"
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
#include "overlays/1067-00/PhysicSimulationCharacter.h"
#include "overlays/1067-00/transform_list.h"
#include "overlays/1067-00/field_context.h"
#include "main/decode.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/label_widgets.h"
#include "types.h"

inline FieldGsRegisterTransform::~FieldGsRegisterTransform()
{
}

extern const char g_fld_scenario_cpp_name[];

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
 * @brief Scale script timing by the frame time step.
 * @return Frame time step.
 */
float FieldDisplayScript::current_scale()
{
    return g_frame_ticks;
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

/**
 * @brief Report whether the field context has a display blend node; the window commands then clear the area
 *        behind a new window on interlaced output.
 * @return Nonzero when it has one.
 */
s32 FieldDisplayScript::has_display_blend_node()
{
    return g_field_context_ref->context->display_blend_node != 0;
}

s32 FieldScript::ignore_opcode_91(u32 count)
{
    return 1;
}

s32 FieldScript::ignore_opcode_b7(u32 count)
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
    FieldRuntimeValues* section = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
    return section->names[index - 1];
}

/**
 * @brief Read the text's voice and music cues into the field's sound list, switching to the bank they need.
 * @param slot Resource slot of the text.
 * @param key Key of the text in the slot.
 */
void FieldDisplayScript::pass_voice(s32 slot, u32 key)
{
    g_field_context_ref->context->sounds->apply_text_music_cues(slot, key);
}

/** @brief Reassign the sound banks to the party's characters and rebuild the battle resource requests. */
void FieldDisplayScript::refresh_field_character_state()
{
    ResidentSoundBankSet* set = g_field_context_ref->context->sound_banks;

    if (set)
    {
        if (resident_sound_bank_set_is_loading(set))
        {
            resident_sound_bank_set_stop_loading(set);
            resident_sound_bank_set_cancel(set);
        }

        LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_CHARACTER_RECORDS);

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

/**
 * @brief Report whether the field context has no state target work left.
 * @return True when nothing is pending.
 */
bool FieldDisplayScript::has_no_pending_field_work()
{
    return !field_work_pending();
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

    if (ctx->state_flags.battle_starting || ctx->is_suspended || ctx->map_reloading || debug_paused(ctx->debug_state) || field_event_skip_prompt_open(g_field_context_ref) || g_field_context_ref->context->state_flags.exit_pending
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

    return g_field_context_ref->context->sounds->is_voice_active(index);
}

/**
 * @brief Get what the mouth should do for a voice slot.
 * @param index Voice slot, or a negative value for none.
 * @return Code from the playing voice's lip data, zero while the voice waits, or -1 for a free or negative slot.
 */
s32 FieldDisplayScript::get_voice_state(s8 index)
{
    if (index < 0)
    {
        return -1;
    }

    return g_field_context_ref->context->sounds->voice_state(index);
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
        FieldObject* object = g_field_context_ref->context->object_manager->find_object_by_id(key, FIELD_TYPE_ACTOR);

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
 * @brief Pass a mouth shape to a character.
 * @param mouth_shape FieldMouthShapes value.
 * @param identifier Object ID of the character.
 * @param weight Weight from 0 to 1 for a mouth morph.
 */
void FieldDisplayScript::set_object_mouth_shape(u8 mouth_shape, u32 identifier, float weight)
{
    FieldObject* object = g_field_context_ref->context->object_manager->find_object_by_id(identifier, FIELD_TYPE_CHARACTER);

    if (object && (object->type_flags & FIELD_TYPE_CHARACTER))
    {
        reinterpret_cast<FieldCharacterActor*>(object)->set_mouth_shape(mouth_shape, weight);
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
            debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_POSITION_OFF_SCREEN, identifier, 0);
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
        static_cast<FieldCameraShake*>(find_attached_object(state, CAMERA_SHAKE_KEY));

    if (!shake)
    {
        shake = new FieldCameraShake;

        if (!shake)
        {
            debug_report_error(165, g_fld_scenario_cpp_name, 0xA06B, 0, 0, 0, 0);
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
            debug_report_error(147, g_fld_scenario_cpp_name, 0xA06A, 0, 0, 0, 0);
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
            debug_report_error(104, g_fld_scenario_cpp_name, 0xA069, 0, 0, 0, 0);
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
            debug_report_error(125, g_fld_scenario_cpp_name, 0xA069, 0, 0, 0, 0);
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
        ctx->object_manager->clear_actor_footprint_flags();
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
    event_call_flags = 0;
    rising_message_open = false;
    debug_screen_opened = false;
    debug_screen_closed = false;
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
    event_active = 0;
    party_saved = 0;
}
