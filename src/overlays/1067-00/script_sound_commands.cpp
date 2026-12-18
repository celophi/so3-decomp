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

/** Partial request state used by the resource-count script handler. */
typedef struct ResidentRequestCountView
{
    u8 unk00[0x38];
    s32 unk38;
    u8 unk3c[0x334];
    u8 unk370;
    u8 unk371[0x4B];
    u32 unk3bc;
} ResidentRequestCountView;

/**
 * @brief Apply two script words to the field-context state.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::func_00286460()
{
    const u32* cursor = unk548;
    unk548 = cursor + 1;
    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->request_music(*cursor, *unk548);
    return 1;
}

/** @brief Compare the resident resource count with the current script word. */
s32 FieldScriptCommandState::compare_resource_count()
{
    if (resident_sound_is_music_playing(g_sound, -1) != 0)
    {
        ResidentRequestCountView* request = (ResidentRequestCountView*)g_sound;
        u32 resource_count = request->unk370 != 0
                                 ? 1
                                 : (request->unk38 >= 0 ? request->unk3bc : 0);

        if (resource_count < *unk548)
        {
            unk14 = 1.0f;
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Store the current script word in the field-context state.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::func_00286530(u32 count)
{
    func_0027B390(g_field_context_ref->context->sounds, *unk548, 0);
    return 1;
}

/**
 * @brief Release the current field-context attachment.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::func_00286570(u32 count)
{
    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->stop_music();
    return 1;
}

/**
 * @brief Check the field-context attachment and set the receiver value on failure.
 * @param count Number of command operand words; unused.
 * @return One when the attachment state matches, otherwise zero.
 */
s32 FieldScriptCommandState::func_002865A0(u32 count)
{
    if (func_0027B710(g_field_context_ref->context->sounds) == 0)
    {
        unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Apply the current script index to the field-context object.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::func_002865F0(u32 count)
{
    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->load_music(*unk548);
    return 1;
}

s32 FieldScriptCommandState::func_00286620(u32 count)
{
    return 1;
}

/**
 * @brief Consume one script word and invoke the matching node's release handler.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::func_00286630(u32 count)
{
    const u32* cursor = unk548;
    unk548 = cursor + 1;
    release_node_by_key(g_field_context_ref->context->loader_manager, *cursor, 3);
    return 1;
}

/**
 * @brief Wait while the keyed callback or a matching scene-resource loader is still busy.
 * @param count Number of command operand words; unused.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldScriptCommandState::wait_for_loader(u32 count)
{
    u32 key = *unk548;
    u8 status = callback_state_for_key(g_field_context_ref->context->loader_manager, key, 3);

    switch (status)
    {
    case 5:
        return 1;
    case 0xFF:
    {
        FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager));

        while (true)
        {
            node = node->next;

            if (reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager)) == node)
            {
                break;
            }

            FieldClass152270* loader = static_cast<FieldClass152270*>(node);

            if (loader->get_load_kind() == 3 && key == loader->unk38)
            {
                unk14 = 1.0f;
                return 0;
            }
        }
    }

        break;
    default:
        unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Create a scene-resource loader for the script's key and register it with the field's loaders.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::create_scene_loader(u32 count)
{
    FieldClass1521C0* loader = new FieldClass1521C0;
    point_loader_at_file(loader, *unk548);
    FieldResourceLoaderList* manager = (FieldResourceLoaderList*)g_field_context_ref->context->loader_list;
    LibUpdateList& list = *manager;
    list.append_node(loader, -1);
    return 1;
}

/**
 * @brief Read a target level and a duration from the script and start moving the music level.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::move_music_level(u32 count)
{
    float target = *(const float*)unk548++;
    move_level(g_field_context_ref->context->sounds, target, *unk548);
    return 1;
}

s32 FieldScriptCommandState::func_00286880(u32 count)
{
    return 1;
}

s32 FieldScriptCommandState::func_00286890(u32 count)
{
    return 1;
}

s32 FieldScriptCommandState::func_002868A0(u32 count)
{
    return 1;
}

/**
 * @brief Read five script words and update the selected field-context entry.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::func_002868B0()
{
    const u32* cursor = unk548;
    unk548 = cursor + 1;
    s32 id = *cursor;
    cursor = unk548;
    unk548 = cursor + 1;
    u32 first = *cursor;
    cursor = unk548;
    unk548 = cursor + 1;
    u32 mode = *cursor;
    cursor = unk548;
    unk548 = cursor + 1;
    u32 second = *cursor;
    u32 third = *unk548;
    set_selected_entry_values(g_field_context_ref->context->sounds, id, first, mode, second, third);
    return 1;
}

/**
 * @brief Read two script words and apply them to the field context.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::func_00286920()
{
    const u32* cursor = unk548;
    unk548 = cursor + 1;
    set_selected_entry_value(g_field_context_ref->context->sounds, *cursor, *unk548);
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
s32 FieldScriptCommandState::create_sound_object(u32 count)
{
    u32 value14 = *unk548++;
    u32 value18 = *unk548++;
    u32 value28 = *unk548++;
    u32 value34 = *unk548++;
    u32 value2c = *unk548++;
    u32 value30 = *unk548;
    FieldScriptSound* sound = new FieldScriptSound;
    func_0027B2A0(reinterpret_cast<FieldState27B2A0*>(sound), value14, value18, value28, value34, value2c, value30);
    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
    return 1;
}
#pragma pop

// TODO: The game inlines the whole FieldClass1556C0 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/**
 * @brief Create a named sound object from five script words and the name that follows them, and add it to the
 * field's sound list.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::create_named_sound_object(u32 count)
{
    u32 value14 = *unk548++;
    u32 value18 = *unk548++;
    u32 value28 = *unk548++;
    u32 value2c = *unk548++;
    u32 value30 = *unk548++;
    FieldClass1556C0* sound = new FieldClass1556C0;
    func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), value14, 0, unk548, value18, value28, value2c, value30);
    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
    return 1;
}
#pragma pop

/**
 * @brief Create a sound object with two vectors from eleven script words and add it to the field's sound list.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::create_sound_object_with_vectors(u32 count)
{
    FieldClass1556F0* sound = new FieldClass1556F0;

    if (!sound)
    {
        return 1;
    }

    u32 value14 = *unk548++;
    u32 value18 = *unk548++;
    FieldVec4A first;
    first.x = (float)(s32)*unk548++;
    first.y = (float)(s32)*unk548++;
    first.z = (float)(s32)*unk548++;
    FieldVec4A second;
    second.x = (float)(s32)*unk548++;
    second.y = (float)(s32)*unk548++;
    second.z = (float)(s32)*unk548++;
    u32 value28 = *unk548++;
    u32 value2c = *unk548++;
    u32 value30 = *unk548++;
    func_0027A9A0(reinterpret_cast<FieldState27A9A0*>(sound), value14, reinterpret_cast<const FieldQword27A9A0*>(&first),
                  reinterpret_cast<const FieldQword27A9A0*>(&second), value18, value28, value2c, value30);
    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
    return 1;
}

// TODO: The game inlines the whole FieldClass152740 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/** @brief Set state bit 5. */
inline FieldClass155720::FieldClass155720()
{
    unk4c_5 = 1;
}
#pragma pop

// TODO: The game inlines the whole FieldClass155720 constructor chain here, three levels more than the unit's
// default depth, so this function gets inline_depth(7).
#pragma push
#pragma inline_depth(7)
/**
 * @brief Create a positioned sound object from eight script words and add it to the field's sound list.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::create_positioned_sound_object(u32 count)
{
    u32 value14 = *unk548++;
    u32 value18 = *unk548++;
    FieldVec4A position;
    position.x = (float)(s32)*unk548++;
    position.y = (float)(s32)*unk548++;
    position.z = (float)(s32)*unk548++;
    position.w = 1.0f;
    u32 value28 = *unk548++;
    u32 value2c = *unk548++;
    u32 value30 = *unk548;
    FieldClass155720* sound = new FieldClass155720;
    sound->place_sound(value14, &position, value18, value28, value2c, value30);
    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
    return 1;
}
#pragma pop

/**
 * @brief Queue the script's music track after the playing one, or start the default track when none plays.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::queue_music_track(u32 count)
{
    u32 track = *unk548;
    ResidentContextSounds* music = g_field_context_ref->context->sounds;

    if (music->previous_track >= 0)
    {
        music->music_stopped = 0;
        music->fade_queued = 1;
        music->fade_time = track;
    }
    else
    {
        switch_music_track(reinterpret_cast<FieldSoundList*>(music), -1, 60, 0);
    }

    return 1;
}

/**
 * @brief Flush the sound queue when a track is selected, then remember the selected track.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::select_music_track(u32 count)
{
    ResidentContextSounds* music = g_field_context_ref->context->sounds;

    if (music->music_track >= 0)
    {
        resident_sound_flush_command_18(g_sound);
    }

    music->previous_track = music->music_track;
    return 1;
}

/**
 * @brief Read the script's music fade time and start the default track with it.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::start_default_track(u32 count)
{
    switch_music_track(reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds), -1, (float)*unk548, 0);
    g_field_context_ref->context->sounds->default_track = -1;
    return 1;
}

/**
 * @brief Read a music track and a fade time from the script and switch to the track.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldScriptCommandState::switch_music(u32 count)
{
    const u32* cursor = unk548;
    unk548 = cursor + 1;
    s32 track = *cursor;

    if (track == -1)
    {
        track = -2;
    }

    switch_music_track(reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds), track, 0, (float)*unk548);
    return 1;
}

/** @brief Destroy the sound object. */
FieldScriptSound::~FieldScriptSound()
{
}

s32 func_00287600(void* object)
{
    return 3;
}

FieldDiscNotice::~FieldDiscNotice()
{
}

/**
 * @brief Destroy an attachment's container and widgets, release its resource slot and set its offset 0x30 to 15.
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

    attachment.unk34_4 = 0;
    attachment.unk34_3 = 0;
    attachment.unk30 = 15.0f;
}

/** @brief Release the widgets and resource slot, then detach and queue the object for release. */
void FieldDiscNotice::release()
{
    release_attachment_widgets(*this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the container and its widgets, release the resource slot and set offset 0x30 to 15. */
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
        container = new (0) LibContainer(0, 0.0f, 0.0f, 10, D_001B6694, D_001B6694);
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

        panels[index]->unk3d = 1;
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
 * @brief Show or hide the attachment's notices: one while the archive read result is below 0x1E0, and one while the
 * archive's flag is set, pausing the field's time scale while either is up.
 */
void FieldDiscNotice::update_notices()
{
    if (unk34_4)
    {
        release_attachment_widgets(*this);
        return;
    }

    if (g_field_context_ref->context->script && g_field_context_ref->context->script->movie_player)
    {
        return;
    }

    if (func_00291080(g_field_context_ref))
    {
        return;
    }

    if (g_field_context_ref->context->state_flags.exit_pending)
    {
        return;
    }

    if (!unk34_1)
    {
        if (unk34_0)
        {
            if (resident_archive_get_read_result(g_resource_archive) < 0x1E0)
            {
                destroy_first_line(*this);
                unk34_0 = 0;
                g_field_context_ref->context->time_scale = saved_time_scale;
                field_update_time_step(g_field_context_ref->context, 0.0f);

                if (resource_slot != -1)
                {
                    lib_release_resource_slot(g_field_runtime, resource_slot);
                    resource_slot = -1;
                }

                unk30 = 15.0f;
            }
        }
        else if (resident_archive_get_read_result(g_resource_archive) >= 0x1E0 && !unk34_5)
        {
            if (unk30 > 0.0f)
            {
                unk30 -= g_frame_ticks;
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
                unk34_0 = 1;
                saved_time_scale = g_field_context_ref->context->time_scale;
                g_field_context_ref->context->time_scale = 0.0f;
                field_update_time_step(g_field_context_ref->context, 0.0f);
                return;
            }
        }
    }

    if (unk34_1)
    {
        if (!resident_archive_get_flag_cc(g_resource_archive))
        {
            destroy_first_line(*this);
            unk34_1 = 0;
            g_field_context_ref->context->time_scale = saved_time_scale;
            field_update_time_step(g_field_context_ref->context, 0.0f);

            if (resource_slot != -1)
            {
                lib_release_resource_slot(g_field_runtime, resource_slot);
                resource_slot = -1;
            }

            unk30 = 15.0f;
        }

        return;
    }

    if (resident_archive_get_flag_cc(g_resource_archive) && !unk34_5)
    {
        if (unk30 > 0.0f)
        {
            unk30 -= g_frame_ticks;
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

            if (!unk34_0)
            {
                saved_time_scale = g_field_context_ref->context->time_scale;
            }

            g_field_context_ref->context->time_scale = 0.0f;
            field_update_time_step(g_field_context_ref->context, 0.0f);
            unk34_1 = 1;
            unk34_0 = 0;

            // TODO: This return is redundant, but only with it does the game's last branch to the exit come out.
            return;
        }
    }
}

/** @brief Start with no container, widgets or resource slot, clear state bits and set offset 0x30 to 15. */
FieldDiscNotice::FieldDiscNotice()
{
    container = 0;

    for (s32 i = 0; i < 2; i++)
    {
        panels[i] = 0;
        lines[i] = 0;
    }

    resource_slot = -1;
    unk34_0 = 0;
    unk34_1 = 0;
    unk34_2 = 0;
    unk34_3 = 0;
    unk34_4 = 0;
    unk34_5 = 0;
    unk30 = 15.0f;
}

FieldClass156B70::~FieldClass156B70()
{
}

u32 FieldObject156B70::func_00288220()
{
    return 3;
}

void FieldObject156B70::func_00288230(FieldFloatSourceAF0* actor)
{
    unk28 = 0;
}

float FieldObject156B70::func_00288240()
{
    return 2500.0f;
}

s32 func_00288260(void* object)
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
s32 FieldClass156B70::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldParticleCell* cell = reinterpret_cast<FieldParticleCell*>(base14 + unk28 * 128);
        record->unk00.set(cell->position);
        vu0_load_vf1(&record->unk00);
        FieldVec4A* attributes = &cell->colour;
        record->unk10.set(*attributes);
        record->unk20.x = 0.0f;
        record->unk20.y = record->unk20.z = cell->size;
        record->unk20.w = 0.0f;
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
                unk1C->reset(unk28);
            }
        }

        processed += unk10;
        record += unk10;
        unk28++;
    }

    return processed;
}

void func_00288450(void* object)
{
}

/** @brief Run the base update, then slot 0x20 while bit 2 is set. */
void FieldClass156C40::update()
{
    FieldEffect::update();

    if (unk20_2)
    {
        func_slot20();
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 2.
 * @param target Linked image model.
 */
void FieldClass156C40::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 2);
    }
}

#include "overlays/lib/vector_inlines.h"
