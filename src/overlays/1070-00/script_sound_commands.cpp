#include "include_asm.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/actor_base.h"
#include "angle.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/lib/quaternion.h"
#include "vu0.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "main/archive.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_frame.h"
#include "main/object_list.h"
#include "overlays/lib/scene.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/script_field_commands_inlines.h"

extern const char D_335180[];

extern FieldContextRef* D_001B64B0;

void func_00209330(void* object);

void func_002093C0(void* context, u32 value);

void func_00208F60(void* context, u32 value, u32 flags);

void func_00208FC0(void* context, u32 first, u32 second);

void func_0020A000(void* context, u32 first, u32 second);

void func_00205840(void* context, u32 value, u32 flags);

/** Partial receiver with a word cursor at offset 0x540. */
struct FieldWordCursor540
{
    u8 unk00[0x540];
    u32* cursor;
};

/**
 * @brief Advance the receiver's word cursor and pass two values to the helper.
 * @param object Receiver containing the cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D430(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 first = cursor[0];
    u32 second = state->cursor[0];
    func_00208FC0(D_001B64B0->context->unk58, first, second);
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
 * @brief Pass the receiver's source word and shared context to its helper.
 * @param object Receiver with a pointer to the source word at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D500(void* object)
{
    u32 value = **(u32**)((u8*)object + 0x540);
    func_00208F60(D_001B64B0->context->unk58, value, 0);
    return 1;
}

s32 func_0026D540(void)
{
    func_00209330(D_001B64B0->context->unk58);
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
 * @brief Pass the receiver's first source word and shared context to the helper.
 * @param object Receiver with the source pointer at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D5C0(void* object)
{
    const u32* values = ((FieldWordSource540*)object)->unk540;
    func_002093C0(D_001B64B0->context->unk58, values[0]);
    return 1;
}

s32 func_0026D5F0(void* object)
{
    return 1;
}

/**
 * @brief Advance the receiver's word cursor and pass its value to shared state.
 * @param object Receiver containing the cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D600(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    FieldContextRef* contextRef = D_001B64B0;
    u32 value = cursor[0];
    FieldContext* context = contextRef->context;
    void* target = *(void**)((u8*)context + 0x34);
    func_00205840(target, value, 3);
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

    if (!loader)
    {
        func_115C20(232, D_335180, 0xA06D, 0, 0, 0, 0);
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
    load_kind = 4;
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

s32 func_0026D9B0(void* object)
{
    return 1;
}

s32 func_0026D9C0(void* object)
{
    return 1;
}

s32 func_0026D9D0(void* object)
{
    return 1;
}

/**
 * @brief Advance the receiver cursor four times and pass five words to shared state.
 * @param object Receiver containing the word cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D9E0(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 key = cursor[0];
    cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 value38 = cursor[0];
    cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 value44 = cursor[0];
    cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 value3c = cursor[0];
    func_00209FA0(D_001B64B0->context->unk58, key, value38, value44, value3c,
                  state->cursor[0]);
    return 1;
}

/**
 * @brief Advance the receiver's word cursor and update shared context.
 * @param object Receiver containing the cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026DA50(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 first = cursor[0];
    u32 second = state->cursor[0];
    func_0020A000(D_001B64B0->context->unk58, first, second);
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
    u32 low = *current++;
    u32 value = *current;
    FieldScriptSound* sound = new FieldScriptSound;

    if (!sound)
    {
        func_115C20(141, D_335180, 0xA124, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    setup_sound(sound, id, number, volume, pan, low, value);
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
    u32 low = *current++;
    u32 value = *current++;
    FieldSceneEntrySound* sound = new FieldSceneEntrySound;

    if (!sound)
    {
        delay = 1.0f;
        return 1;
    }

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
    u32 low = *current++;
    u32 value = *current;
    FieldScriptPlacedSound* sound = new FieldScriptPlacedSound;

    if (!sound)
    {
        func_115C20(74, D_335180, 0xA123, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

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
