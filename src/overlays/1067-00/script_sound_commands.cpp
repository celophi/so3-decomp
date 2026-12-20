#include "include_asm.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/script_object.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "main/archive.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/battle_start.h"

/**
 * @brief Request the music track in the next word, reading ahead the voice in the word after it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::request_music_command(u32 count)
{
    const u32* cursor = current;
    current = cursor + 1;
    g_field_context_ref->context->sounds->request_music(*cursor, *current);
    return 1;
}

/**
 * @brief Wait while music plays and its position is below the next word.
 * @param count Argument count (unused).
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_for_music_position(u32 count)
{
    if (resident_sound_is_music_playing(g_sound, -1) != 0)
    {
        u32 progress = music_position(g_sound);

        if (progress < *current)
        {
            delay = 1.0f;
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Set the field's reverb mode from the next word.
 * @param count Number of command operand words; unused.
 * @return Always 1.
 */
s32 FieldDisplayScript::set_reverb(u32 count)
{
    set_reverb_mode(g_field_context_ref->context->sounds, *current, 0);
    return 1;
}

/**
 * @brief Stop the field's music.
 * @param count Number of command operand words; unused.
 * @return Always 1.
 */
s32 FieldDisplayScript::stop_music_command(u32 count)
{
    g_field_context_ref->context->sounds->stop_music();
    return 1;
}

/**
 * @brief Wait until the field's music loader has finished loading.
 * @param count Number of command operand words; unused.
 * @return Zero while loading, otherwise one.
 */
s32 FieldDisplayScript::wait_for_music_load(u32 count)
{
    if (is_music_loaded(g_field_context_ref->context->sounds) == 0)
    {
        delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Load the music track in the next word.
 * @param count Number of command operand words; unused.
 * @return Always 1.
 */
s32 FieldDisplayScript::load_music_command(u32 count)
{
    g_field_context_ref->context->sounds->load_music(*current);
    return 1;
}

/**
 * @brief Skip this command, as the base script does.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::ignore_opcode_d7(u32 count)
{
    return 1;
}

/**
 * @brief Release the scene-resource loader (load kind 3) with the key in the next word.
 * @param count Number of command operand words; unused.
 * @return Always 1.
 */
s32 FieldDisplayScript::release_scene_loader(u32 count)
{
    const u32* cursor = current;
    current = cursor + 1;
    remove_loader_by_key(g_field_context_ref->context->loader_manager, *cursor, 3);
    return 1;
}

/**
 * @brief Wait while the keyed callback or a matching scene-resource loader is still busy.
 * @param count Number of command operand words; unused.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_for_loader(u32 count)
{
    u32 key = *current;
    u8 status = loader_state_for_key(g_field_context_ref->context->loader_manager, key, 3);

    switch (status)
    {
    case 5:
        return 1;
    case 0xFF:
    {
        FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
        FieldListLinks* node = manager->list_head();

        while (true)
        {
            node = node->next;

            if (manager->list_head() == node)
            {
                break;
            }

            FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);

            if (loader->get_load_kind() == 3 && key == loader->key)
            {
                delay = 1.0f;
                return 0;
            }
        }
    }

        break;
    default:
        delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Create a scene-resource loader for the script's key and register it with the field's loaders.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::create_scene_loader(u32 count)
{
    FieldSingleBlockLoader* loader = new FieldSingleBlockLoader;
    point_loader_at_file(loader, *current);
    FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
    LibUpdateList& list = *manager;
    list.append_node(loader, -1);
    return 1;
}

/**
 * @brief Read a target level and a duration from the script and start moving the music level.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::move_music_level(u32 count)
{
    float target = *(const float*)current++;
    move_level(g_field_context_ref->context->sounds, target, *current);
    return 1;
}

/**
 * @brief Skip this command, as the base script does.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::ignore_opcode_c4(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command, as the base script does.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::ignore_opcode_c3(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command, as the base script does.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::ignore_opcode_c2(u32 count)
{
    return 1;
}

/**
 * @brief Change the playing sound with the id in the next word, passing the four words after it on.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::change_sound(u32 count)
{
    const u32* cursor = current;
    current = cursor + 1;
    s32 id = *cursor;
    cursor = current;
    current = cursor + 1;
    u32 first = *cursor;
    cursor = current;
    current = cursor + 1;
    u32 mode = *cursor;
    cursor = current;
    current = cursor + 1;
    u32 second = *cursor;
    u32 third = *current;
    change_sound_by_id(g_field_context_ref->context->sounds, id, first, mode, second, third);
    return 1;
}

/**
 * @brief Stop the sound with the id in the next word, passing the following word on.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::stop_sound(u32 count)
{
    const u32* cursor = current;
    current = cursor + 1;
    stop_sound_by_id(g_field_context_ref->context->sounds, *cursor, *current);
    return 1;
}

// TODO: The game inlines the whole FieldScriptSound constructor chain here, one level more than the unit's
// default depth, so this function gets inline_depth(5).
#pragma push
#pragma inline_depth(5)
/**
 * @brief Create a sound object from six script words and add it to the field's sound list.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::create_sound_object(u32 count)
{
    u32 id = *current++;
    u32 number = *current++;
    u32 volume = *current++;
    u32 pan = *current++;
    u32 low = *current++;
    u32 value = *current;
    FieldScriptSound* sound = new FieldScriptSound;
    setup_sound(sound, id, number, volume, pan, low, value);
    g_field_context_ref->context->sounds->append_node(sound, -1);
    return 1;
}
#pragma pop

// TODO: The game inlines the whole FieldSceneEntrySound constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/**
 * @brief Create a named sound object from five script words and the name that follows them, and add it to the
 * field's sound list.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::create_named_sound_object(u32 count)
{
    u32 id = *current++;
    u32 number = *current++;
    u32 volume = *current++;
    u32 low = *current++;
    u32 value = *current++;
    FieldSceneEntrySound* sound = new FieldSceneEntrySound;
    setup_scene_entry_sound(sound, id, 0, current, number, volume, low, value);
    g_field_context_ref->context->sounds->append_node(sound, -1);
    return 1;
}
#pragma pop

/**
 * @brief Create a sound object with two vectors from eleven script words and add it to the field's sound list.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::create_sound_object_with_vectors(u32 count)
{
    FieldSegmentSound* sound = new FieldSegmentSound;

    if (!sound)
    {
        return 1;
    }

    u32 id = *current++;
    u32 number = *current++;
    FieldVec4A start;
    start.x = (float)(s32)*current++;
    start.y = (float)(s32)*current++;
    start.z = (float)(s32)*current++;
    FieldVec4A end;
    end.x = (float)(s32)*current++;
    end.y = (float)(s32)*current++;
    end.z = (float)(s32)*current++;
    u32 volume = *current++;
    u32 low = *current++;
    u32 value = *current++;
    setup_segment_sound(sound, id, &start, &end, number, volume, low, value);
    g_field_context_ref->context->sounds->append_node(sound, -1);
    return 1;
}

// TODO: The game inlines the whole FieldPlacedSound constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/** @brief Set state bit 5. */
inline FieldScriptPlacedSound::FieldScriptPlacedSound()
{
    keep_on_stop = 1;
}
#pragma pop

// TODO: The game inlines the whole FieldScriptPlacedSound constructor chain here, three levels more than the unit's
// default depth, so this function gets inline_depth(7).
#pragma push
#pragma inline_depth(7)
/**
 * @brief Create a positioned sound object from eight script words and add it to the field's sound list.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::create_positioned_sound_object(u32 count)
{
    u32 id = *current++;
    u32 number = *current++;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    position.w = 1.0f;
    u32 volume = *current++;
    u32 low = *current++;
    u32 value = *current;
    FieldScriptPlacedSound* sound = new FieldScriptPlacedSound;
    sound->place_sound(id, &position, number, volume, low, value);
    g_field_context_ref->context->sounds->append_node(sound, -1);
    return 1;
}
#pragma pop

/**
 * @brief Queue the script's music track after the playing one, or start the default track when none plays.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::queue_music_track(u32 count)
{
    u32 track = *current;
    FieldSoundList* music = g_field_context_ref->context->sounds;

    if (music->pending_music >= 0)
    {
        music->music_stopped = 0;
        music->fade_queued = 1;
        music->music_start_value = track;
    }
    else
    {
        switch_music_track(music, -1, 60, 0);
    }

    return 1;
}

/**
 * @brief Flush the sound queue when a track is selected, then remember the selected track.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::select_music_track(u32 count)
{
    FieldSoundList* music = g_field_context_ref->context->sounds;

    if (music->music >= 0)
    {
        resident_sound_flush_command_18(g_sound);
    }

    music->pending_music = music->music;
    return 1;
}

/**
 * @brief Read the script's music fade time and start the default track with it.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::start_default_track(u32 count)
{
    switch_music_track(g_field_context_ref->context->sounds, -1, (float)*current, 0);
    g_field_context_ref->context->sounds->previous_music = -1;
    return 1;
}

/**
 * @brief Read a music track and a fade time from the script and switch to the track.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::switch_music(u32 count)
{
    const u32* cursor = current;
    current = cursor + 1;
    s32 track = *cursor;

    if (track == -1)
    {
        track = -2;
    }

    switch_music_track(g_field_context_ref->context->sounds, track, 0, (float)*current);
    return 1;
}

/** @brief Destroy the sound object. */
FieldScriptSound::~FieldScriptSound()
{
}

/**
 * @brief Report this notice's default list kind.
 * @return Always 3.
 */
s32 FieldDiscNotice::get_default_list_kind()
{
    return 3;
}

FieldDiscNotice::~FieldDiscNotice()
{
}

/**
 * @brief Destroy an attachment's container and widgets, release its resource slot and reset its show delay to 15.
 * @param attachment Attachment to reset.
 */
static inline void release_attachment_widgets(FieldDiscNotice& attachment)
{
    if (attachment.container)
    {
        if (attachment.container)
        {
            static_cast<LibCallbackTransform&>(*attachment.container).destroy();
            attachment.container = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            attachment.panels[i] = 0;
            attachment.lines[i] = 0;
        }
    }

    if (attachment.resource_slot != -1)
    {
        lib_release_resource_slot(g_field_runtime, attachment.resource_slot);
        attachment.resource_slot = -1;
    }

    attachment.hidden = 0;
    attachment.unk34_3 = 0;
    attachment.show_delay = 15.0f;
}

/** @brief Release the widgets and resource slot, then detach and queue the object for release. */
void FieldDiscNotice::release()
{
    release_attachment_widgets(*this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the container and its widgets, release the resource slot and reset the show delay to 15. */
void FieldDiscNotice::release_widgets()
{
    release_attachment_widgets(*this);
}

/**
 * @brief Build an attachment's container (once), panel and a fresh text line.
 * @param index Panel and line index, 0 or 1.
 * @return Nonzero when the line was created.
 */
s32 FieldDiscNotice::build_notice(s32 index)
{
    if (resource_slot == -1)
    {
        return 0;
    }

    if (!container)
    {
        container = new (0) LibContainer(0, 0.0f, 0.0f, 10, g_screen_overlay_depth, g_screen_overlay_depth);
        lib_queue_display_object(g_field_runtime, container);
    }

    if (!panels[index])
    {
        panels[index] = new (0) LibPanel;

        if (!panels[index])
        {
            return 0;
        }

        switch (index)
        {
        case 0:
            if (!lib_panel_init_rectangle(panels[index], 0, 64.0f, 208.0f, 512.0f, 44.0f, 88.0f))
            {
                return 0;
            }

            break;
        case 1:
            if (!lib_panel_init_rectangle(panels[index], 0, 191.0f, 17.0f, 416.0f, 115.0f, 88.0f))
            {
                return 0;
            }

            break;
        }

        panels[index]->enabled = 1;
        lib_container_attach_widget(container, panels[index]);
    }

    if (lines[index])
    {
        lines[index]->destroy();
        lines[index] = 0;
    }

    lines[index] = new (0) LibTextWidget;

    if (!lines[index])
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Make sure the attachment has a resource slot, loading the field's 'SYS' resource into a new one if not.
 * @param attachment Attachment to load for.
 * @return False when the field has no 'SYS' resource.
 */
static inline bool load_attachment_resource(FieldDiscNotice& attachment)
{
    if (attachment.resource_slot == -1)
    {
        u32 size = g_field_context_ref->context->archives->find_entry_size(0x535953, 0);

        if (!size)
        {
            return false;
        }

        attachment.resource_slot = lib_load_resource_slot(g_field_runtime, (void*)((size + 0x7F) & ~0x7F));
    }

    return true;
}

/**
 * @brief Destroy an attachment's first line and panel.
 * @param attachment Attachment to clear.
 */
static inline void destroy_first_line(FieldDiscNotice& attachment)
{
    if (attachment.lines[0])
    {
        attachment.lines[0]->destroy();
        attachment.lines[0] = 0;
    }

    if (attachment.panels[0])
    {
        attachment.panels[0]->destroy();
        attachment.panels[0] = 0;
    }
}

/**
 * @brief Show or hide the attachment's notices: one while the archive read result is at least 0x1E0, and one while
 * the archive's flag is set, pausing the field's time scale while either is up.
 */
void FieldDiscNotice::update_notices()
{
    if (hidden)
    {
        release_attachment_widgets(*this);
        return;
    }

    if (g_field_context_ref->context->script && g_field_context_ref->context->script->movie)
    {
        return;
    }

    if (field_movie_active(g_field_context_ref))
    {
        return;
    }

    if (g_field_context_ref->context->state_flags.exit_pending)
    {
        return;
    }

    if (!flag_notice_shown)
    {
        if (read_notice_shown)
        {
            if (resident_archive_get_read_result(g_resource_archive) < 0x1E0)
            {
                destroy_first_line(*this);
                read_notice_shown = 0;
                g_field_context_ref->context->time_scale = saved_time_scale;
                field_update_time_step(g_field_context_ref->context, 0.0f);

                if (resource_slot != -1)
                {
                    lib_release_resource_slot(g_field_runtime, resource_slot);
                    resource_slot = -1;
                }

                show_delay = 15.0f;
            }
        }
        else if (resident_archive_get_read_result(g_resource_archive) >= 0x1E0 && !suppressed)
        {
            if (show_delay > 0.0f)
            {
                show_delay -= g_frame_ticks;
            }
            else
            {
                if (!load_attachment_resource(*this))
                {
                    return;
                }

                if (!build_notice(0))
                {
                    return;
                }

                if (!lines[0]->init_resource_rectangle(80.0f, 216.0f, 512.0f, 48.0f,
                                                                   resource_slot, 2, 0))
                {
                    return;
                }

                lib_container_attach_widget(container, lines[0]);
                read_notice_shown = 1;
                saved_time_scale = g_field_context_ref->context->time_scale;
                g_field_context_ref->context->time_scale = 0.0f;
                field_update_time_step(g_field_context_ref->context, 0.0f);
                return;
            }
        }
    }

    if (flag_notice_shown)
    {
        if (!resident_archive_get_flag_cc(g_resource_archive))
        {
            destroy_first_line(*this);
            flag_notice_shown = 0;
            g_field_context_ref->context->time_scale = saved_time_scale;
            field_update_time_step(g_field_context_ref->context, 0.0f);

            if (resource_slot != -1)
            {
                lib_release_resource_slot(g_field_runtime, resource_slot);
                resource_slot = -1;
            }

            show_delay = 15.0f;
        }

        return;
    }

    if (resident_archive_get_flag_cc(g_resource_archive) && !suppressed)
    {
        if (show_delay > 0.0f)
        {
            show_delay -= g_frame_ticks;
        }
        else
        {
            if (!load_attachment_resource(*this))
            {
                return;
            }

            if (!build_notice(0))
            {
                return;
            }

            if (!lines[0]->init_resource_rectangle(80.0f, 216.0f, 512.0f, 48.0f, resource_slot,
                                                               3, 0))
            {
                return;
            }

            lib_container_attach_widget(container, lines[0]);

            if (!read_notice_shown)
            {
                saved_time_scale = g_field_context_ref->context->time_scale;
            }

            g_field_context_ref->context->time_scale = 0.0f;
            field_update_time_step(g_field_context_ref->context, 0.0f);
            flag_notice_shown = 1;
            read_notice_shown = 0;

            // TODO: This return is redundant, but only with it does the game's last branch to the exit come out.
            return;
        }
    }
}

/** @brief Start with no container, widgets or resource slot, clear state bits and reset the show delay to 15. */
FieldDiscNotice::FieldDiscNotice()
{
    container = 0;

    for (s32 i = 0; i < 2; i++)
    {
        panels[i] = 0;
        lines[i] = 0;
    }

    resource_slot = -1;
    read_notice_shown = 0;
    flag_notice_shown = 0;
    unk34_2 = 0;
    unk34_3 = 0;
    hidden = 0;
    suppressed = 0;
    show_delay = 15.0f;
}

FieldSparkParticles::~FieldSparkParticles()
{
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 3.
 */
u32 FieldSparkParticleBatch::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldSparkParticleBatch::reset_cursor(FieldScaledImageModel* model)
{
    cursor = 0;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 2500.
 */
float FieldSparkParticleBatch::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always one.
 */
s32 FieldSparkParticleBatch::cells_changed()
{
    return 1;
}

/**
 * @brief Copy the live cells into an output batch, grow the vf26/vf27 bounds, move them by their velocity under
 *        gravity and retire cells that fall below their floor.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, one per column.
 * @return Entries used.
 */
s32 FieldSparkParticles::fill_batch(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldSparkParticle* cell = reinterpret_cast<FieldSparkParticle*>(cells + cursor * sizeof(FieldSparkParticle));
        record->position.set(cell->position);
        vu0_load_vf1(&record->position);
        FieldVec4A* attributes = &cell->colour;
        record->colour.set(*attributes);
        record->size.x = 0.0f;
        record->size.y = record->size.z = cell->size;
        record->size.w = 0.0f;
        vu0_extend_bounds_vf1();
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        velocity->y += 980.665f * g_frame_seconds;

        if (velocity->y > 0.0f)
        {
            float floor = cell->floor;

            if (position->y > floor)
            {
                live_cells->reset(cursor);
            }
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

/**
 * @brief Perform no work.
 */
void FieldSparkParticleBatch::skip_second_stream()
{
}

/** @brief Run the base update, then slot 0x20 while bit 2 is set. */
void FieldSparkEffectBase::update()
{
    FieldEffect::update();

    if (model_created)
    {
        emit_step();
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 2.
 * @param target Linked image model.
 */
void FieldSparkEffectBase::setup_model(LibImageModel* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;

    void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 2);
    }
}

#include "overlays/lib/vector_inlines.h"
