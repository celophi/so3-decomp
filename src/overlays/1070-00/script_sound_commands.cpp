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
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/script_field_commands_inlines.h"

extern const char g_sce_fld_sound_cpp_name[];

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
 * @brief Release the sound bank with the key in the next word.
 * @param count Number of command operand words; unused.
 * @return Always 1.
 */
s32 FieldDisplayScript::release_sound_bank(u32 count)
{
    const u32* cursor = current;
    current = cursor + 1;
    remove_loader_by_key(g_field_context_ref->context->loader_manager, *cursor, FIELD_LOAD_KIND_SOUND_BANK);
    return 1;
}

/**
 * @brief Wait until the sound bank with the operand key has loaded.
 * @param count Number of command operand words; unused.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_for_sound_bank(u32 count)
{
    u32 key = *current;
    u8 status = loader_state_for_key(g_field_context_ref->context->loader_manager, key, FIELD_LOAD_KIND_SOUND_BANK);

    switch (status)
    {
    case FIELD_REQUEST_COMPLETE:
        return 1;
    // Never reached: a missing loader gives FIELD_LOADER_NOT_FOUND, not 0xFF.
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

            if (loader->get_load_kind() == FIELD_LOAD_KIND_SOUND_BANK && key == loader->key)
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
 * @brief Start loading the sound bank with the operand key.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::load_sound_bank(u32 count)
{
    FieldSoundBankLoader* loader = new FieldSoundBankLoader;
    point_loader_at_file(loader, *current);

    if (!loader)
    {
        debug_report_error(232, g_sce_fld_sound_cpp_name, 0xA06D, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
    LibUpdateList& list = *manager;
    list.append_node(loader, -1);
    return 1;
}

// TODO: The game inlines the whole base constructor chain here, so this constructor gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/** @brief Start with no range to load. */
FieldRangeLoader::FieldRangeLoader()
{
    range = 0;
    load_kind = FIELD_LOAD_KIND_RANGE;
}
#pragma pop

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

#pragma push
#pragma optimization_level 4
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
    u32 pitch = *current++;
    u32 fade_in = *current;
    FieldScriptSound* sound = new FieldScriptSound;

    if (!sound)
    {
        debug_report_error(141, g_sce_fld_sound_cpp_name, 0xA124, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    setup_sound(sound, id, number, volume, pan, pitch, fade_in);
    g_field_context_ref->context->sounds->append_node(sound, -1);
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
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
    u32 pitch = *current++;
    u32 fade_in = *current++;
    FieldSceneEntrySound* sound = new FieldSceneEntrySound;

    if (!sound)
    {
        delay = 1.0f;
        return 1;
    }

    setup_scene_entry_sound(sound, id, 0, current, number, volume, pitch, fade_in);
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
    u32 pitch = *current++;
    u32 fade_in = *current++;
    setup_segment_sound(sound, id, &start, &end, number, volume, pitch, fade_in);
    g_field_context_ref->context->sounds->append_node(sound, -1);
    return 1;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(6)

/** @brief Set state bit 5. */
inline FieldScriptPlacedSound::FieldScriptPlacedSound()
{
    keep_on_stop = 1;
}
#pragma pop

// TODO: The game inlines the whole FieldScriptPlacedSound constructor chain here, so this function gets
// inline_depth(7).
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
    u32 pitch = *current++;
    u32 fade_in = *current;
    FieldScriptPlacedSound* sound = new FieldScriptPlacedSound;

    if (!sound)
    {
        debug_report_error(74, g_sce_fld_sound_cpp_name, 0xA123, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    sound->place_sound(id, &position, number, volume, pitch, fade_in);
    g_field_context_ref->context->sounds->append_node(sound, -1);
    return 1;
}
#pragma pop

/**
 * @brief Bring the waiting music track back with a fade-in, or fade the playing one out when none waits.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::queue_music_track(u32 count)
{
    u32 fade_in_frames = *current;
    FieldSoundList* music = g_field_context_ref->context->sounds;

    if (music->pending_music >= 0)
    {
        music->music_stopped = 0;
        music->fade_queued = 1;
        music->music_fade_in_frames = fade_in_frames;
    }
    else
    {
        switch_music_track(music, FIELD_MUSIC_NONE, 60, 0);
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
        resident_sound_push_music(g_sound);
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
