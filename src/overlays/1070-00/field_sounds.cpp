#include "include_asm.h"
#include "vu0.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/idle_command_list.h"
#include "angle.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/system.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/light_actor.h"
#include "overlays/1067-00/music_loader.h"
#include "ee.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/transform_list.h"
#include "main/archive.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "types.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "main/release_queue.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
FieldSoundObject::~FieldSoundObject()
{
}
#pragma pop

/** @brief Resume the sound and attach to the object again. */
void FieldSoundObject::resume()
{
    suspended = 0;
    handle = SOUND_HANDLE_RESUME;
    attached = 0;
}

/** @brief Attach to the object once it is active, releasing the sound when the object is gone, then update. */
void FieldSoundObject::update()
{
    if (!attached && !stopping)
    {
        FieldObject* actor = g_field_context_ref->context->object_manager->find_object_by_id(object_id, -1);

        if (!actor)
        {
            lib_object_detach_owner(this);
            release();
            return;
        }

        if (!actor->is_active())
        {
            return;
        }

        unk58 = actor;

        if (entry_name[0])
        {
            if (!unk58->scene)
            {
                return;
            }

            emitter = lib_find_named_entry(static_cast<const LibEntryManager*>(unk58->scene), entry_name);

            if (!emitter)
            {
                debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_ACTOR_SOUND_ENTRY_NOT_FOUND, 0, 0);
                return;
            }
        }
        else if (unk58->type_flags & FIELD_TYPE_PROXY)
        {
            emitter = static_cast<const FieldProxyActor*>(unk58)->bound_node;
        }
        else
        {
            emitter = unk58->transform;
        }

        attached = 1;
    }

    FieldSound::update();
}

/**
 * @brief Set up an object sound: its id, sound and play values, and the object and named entry to play it from.
 * @param object Sound to set up.
 * @param id Sound id, for the commands that change or stop it.
 * @param source Object to play from.
 * @param name Name of the object's scene entry, 16 characters, or null for the object's transform.
 * @param sound Sound number, with the bank kind in the top byte.
 * @param volume Volume before the sound volume setting.
 * @param pitch Pitch bend, 0x2000 for an octave.
 * @param fade_in Fade-in frames.
 */
void setup_object_sound(FieldSoundObject* object, u32 id, const FieldObject* source, const void* name, u32 sound, u32 volume, u32 pitch, u32 fade_in)
{
    object->id = id;
    object->unk58 = source;
    object->object_id = source->object_id;
    object->sound = sound;
    object->volume = volume;
    object->pitch_bend = pitch;
    object->fade_in_frames = fade_in;

    if (name != 0)
    {
        memcpy(object->entry_name, name, sizeof(object->entry_name));
    }
    else
    {
        memset(object->entry_name, 0, sizeof(object->entry_name));
    }

    object->entry_name_end = 0;
    object->unk69_0 = 1;
}

/** @brief Look up the named entry once the map has a scene, releasing the sound when it has none, then update. */
void FieldSceneEntrySound::update()
{
    if (!entry_found)
    {
        if (!emitter && entry_name[0])
        {
            FieldObject* current = g_field_context_ref->context->loader->current_object;

            if (!current)
            {
                return;
            }

            if (!current->scene)
            {
                return;
            }

            emitter = lib_find_named_entry(static_cast<const LibEntryManager*>(current->scene), entry_name);

            if (!emitter)
            {
                debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_MAP_SOUND_ENTRY_NOT_FOUND, 0, 0);
                lib_object_detach_owner(this);
                release();
                return;
            }
        }

        entry_found = 1;
    }

    FieldSound::update();
}

/** @brief Resume the sound and look up the entry again. */
void FieldSceneEntrySound::resume()
{
    suspended = 0;
    handle = SOUND_HANDLE_RESUME;
    entry_found = 0;
}

/**
 * @brief Set up a scene-entry sound: its id, sound and play values, and the emitter or the name of the scene entry
 * to play it from.
 * @param object Sound to set up.
 * @param id Sound id, for the commands that change or stop it.
 * @param emitter Emitter to play from, or zero to look up the named entry.
 * @param name Name of the scene entry, 16 characters, or null for none.
 * @param sound Sound number, with the bank kind in the top byte.
 * @param volume Volume before the sound volume setting.
 * @param pitch Pitch bend, 0x2000 for an octave.
 * @param fade_in Fade-in frames.
 */
void setup_scene_entry_sound(FieldSceneEntrySound* object, u32 id, u32 emitter, const void* name, u32 sound, u32 volume, u32 pitch, u32 fade_in)
{
    object->id = id;
    object->sound = sound;
    object->volume = volume;
    object->pitch_bend = pitch;
    object->fade_in_frames = fade_in;

    if (name != 0)
    {
        memcpy(object->entry_name, name, sizeof(object->entry_name));
    }
    else
    {
        memset(object->entry_name, 0, sizeof(object->entry_name));
    }

    object->entry_name_end = 0;
    object->emitter = reinterpret_cast<void*>(emitter);
    object->unk69_0 = 1;
}

/** @brief Move to the point of the segment nearest the camera's focus, at most 300 units from the camera. */
void FieldSegmentSound::update()
{
    const FieldVec4A* point;
    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldCameraMotion& eye = camera->motion;
    FieldTransformMotion& focus = camera->focus;
    point = &eye.current_position;
    const FieldVec4A* target = &focus.current_position;
    FieldVec4A offset;
    FieldVec4A closest;
    FieldVec4A axis;
    FieldVec4A from_start;
    FieldVec4A from_end;
    offset.x = target->x - point->x;
    offset.y = target->y - point->y;
    offset.z = target->z - point->z;
    offset.w = target->w;
    FieldVec4A length;
    FieldVec4A dot;
    FieldVec4A end_dot;
    vu0_length_xyz(&length, &offset);
    float distance = length.x;

    if (distance < 300.0f)
    {
        point = target;
    }
    else
    {
        vu0_add_scaled_xyz(&offset, &offset, point, 300.0f / distance);
    }

    vu0_project_on_segment(&segment[0], &segment[1], point);
    vu0_store_segment_projection(&closest, &axis, &from_start, &from_end);
    vu0_dot_xyz(&dot, &axis, &from_start);

    if (dot.x < 0.0f)
    {
        closest = reinterpret_cast<const FieldVec4A&>(segment[0]);
    }
    else
    {
        vu0_dot_xyz(&end_dot, &axis, &from_end);

        if (end_dot.x > 0.0f)
        {
            closest = reinterpret_cast<const FieldVec4A&>(segment[1]);
        }
    }

    closest.w = 1.0f;
    transform.set_translation_vector(reinterpret_cast<const LibVector4*>(&closest));
    transform.update_transform_matrix();
    FieldSound::update();
}

/**
 * @brief Set up a segment sound: its id, sound, play values and the segment it slides along.
 * @param object Sound to set up.
 * @param id Sound id, for the commands that change or stop it.
 * @param start Start of the segment.
 * @param end End of the segment.
 * @param sound Sound number, with the bank kind in the top byte.
 * @param volume Volume before the sound volume setting.
 * @param pitch Pitch bend, 0x2000 for an octave.
 * @param fade_in Fade-in frames.
 */
void setup_segment_sound(FieldSegmentSound* object, u32 id, const FieldVec4A* start, const FieldVec4A* end, u32 sound,
                         u32 volume, u32 pitch, u32 fade_in)
{
    object->volume = volume;
    object->pitch_bend = pitch;
    object->fade_in_frames = fade_in;
    object->id = id;
    object->sound = sound;
    object->segment[0].set(*start);
    object->segment[1].set(*end);
}

/**
 * @brief Place the sound and set its id, sound and play values.
 * @param id Sound id, for the commands that change or stop it.
 * @param position Where the sound plays from.
 * @param sound Sound number, with the bank kind in the top byte.
 * @param volume Volume before the sound volume setting.
 * @param pitch Pitch bend, 0x2000 for an octave.
 * @param fade_in Fade-in frames.
 */
void FieldPlacedSound::place_sound(u32 id, const FieldVec4A* position, u32 sound, u32 volume, u32 pitch, u32 fade_in)
{
    transform.set_translation_vector(reinterpret_cast<const LibVector4*>(position));
    this->volume = volume;
    pitch_bend = pitch;
    fade_in_frames = fade_in;
    this->id = id;
    this->sound = sound;
}

enum
{
    SOUND_BANK_UPLOADED = 1,
    SOUND_UPLOAD_SELECTOR = 7,
    VOICE_TIMEOUT_FRAMES = 1800
};

/** Bank kind in the top byte of a sound number, and the number in the bank below it. */
enum FieldSoundNumberBits
{
    SOUND_BANK_SHIFT = 24,
    SOUND_BANK_MASK = 0xFF000000,
    SOUND_NUMBER_MASK = 0xFFFFFF
};

/**
 * @brief Start the sound at the emitter.
 * @return False when the sound can't be played yet, otherwise true.
 */
bool FieldEmitterSound::start_playback()
{
    s32 level = this->volume;
    s32 volume = level * field_name_section()->sound_volume / 100;

    if (sound & SOUND_BANK_MASK)
    {
        s32 kind;
        s32 number;
        u8* data;

        if (!find_sound_data(&kind, &number, &data))
        {
            return 0;
        }

        if (kind == SOUND_BANK_UPLOADED)
        {
            if (g_field_context_ref->context->sounds->is_uploading())
            {
                return 0;
            }

            handle = resident_sound_play_at(g_sound, number, static_cast<LibTransform*>(emitter), SOUND_UPLOAD_SELECTOR, fade_in_frames, volume, pitch_bend);
        }
        else
        {
            handle = resident_sound_play_data_at(g_sound, data, static_cast<LibTransform*>(emitter), fade_in_frames, volume, pitch_bend, 0);
        }
    }
    else
    {
        handle = resident_sound_play_at(g_sound, sound, static_cast<LibTransform*>(emitter), 0, fade_in_frames, volume, pitch_bend);
    }

    return 1;
}

/** @brief Detach the sound from its emitter, then stop and release it or suspend it. */
inline void FieldEmitterSound::stop_or_suspend()
{
    if (emitter != 0)
    {
        resident_sound_iclear_target(g_sound, reinterpret_cast<LibTransform*>(emitter));
        emitter = 0;
    }

    if (keep_on_stop == 0)
    {
        stopping = 1;
    }
    else
    {
        suspended = 1;
    }
}

/** @brief Stop, start or finish the sound as its state flags ask, and apply pending voice changes. */
void FieldSound::update()
{
    if (stopping)
    {
        if (handle != SOUND_HANDLE_NONE)
        {
            resident_sound_stop(g_sound, handle, 0);
        }

        handle = SOUND_HANDLE_FAILED;
        stopping = false;
        lib_object_detach_owner(this);
        release();
        return;
    }

    if (suspended)
    {
        if (handle > -1)
        {
            if (resident_sound_stop(g_sound, handle, 0))
            {
                handle = SOUND_HANDLE_NONE;
            }
            else if (!resident_sound_is_active(g_sound, handle))
            {
                handle = SOUND_HANDLE_NONE;
                lib_object_detach_owner(this);
                release();
                return;
            }
        }

        return;
    }

    if (this->started)
    {
        if (handle == SOUND_HANDLE_FAILED || (handle > -1 && !resident_sound_is_active(g_sound, handle)))
        {
            handle = SOUND_HANDLE_NONE;
            lib_object_detach_owner(this);
            release();
            return;
        }
    }

    if ((handle == SOUND_HANDLE_NONE || handle == SOUND_HANDLE_RESUME) && !stopping)
    {
        if (delay <= 0.0f)
        {
            s32 saved = fade_in_frames;

            if (handle == SOUND_HANDLE_RESUME)
            {
                fade_in_frames = 120;
            }

            bool started = start_playback();
            fade_in_frames = saved;

            if (!started)
            {
                handle = SOUND_HANDLE_NONE;
                return;
            }

            if (handle <= 0)
            {
                lib_object_detach_owner(this);
                release();
                return;
            }

            this->started = 1;
        }
        else
        {
            delay -= g_frame_ticks;
        }
    }

    if (changes_pending)
    {
        if (pending_delay > 0)
        {
            pending_delay--;
            return;
        }

        if (handle > -1)
        {
            resident_sound_set_voice_volume(g_sound, handle, pending_volume, pending_frames, 0);
            resident_sound_voice_command_1(g_sound, handle, pending_pan, pending_frames);
            resident_sound_voice_command_5(g_sound, handle, pending_pitch_bend, pending_frames);
            changes_pending = false;
        }
    }
}

/** Sound number and data offset in a field sound bank. */
struct FieldSoundBankEntry
{
    u32 number;
    u32 offset;
};

/** Field sound bank ("ESP" resource), sorted by sound number. */
struct FieldSoundBank
{
    u32 count;
    u8 unk04[4];
    FieldSoundBankEntry entries[1];
};

// TODO: Only level 4 keeps the entry offset from the search for the data lookup after it, like the game does.
#pragma push
#pragma optimization_level 4
/**
 * @brief Split the sound into a bank kind and number, and find the field's sound data for kinds other than 1.
 * @param kind Receives the kind from the top byte.
 * @param number Receives the number from the low 24 bits, then the found entry's index.
 * @param data Receives the found entry's sound data.
 * @return 1 when the sound can be played, otherwise 0.
 */
s32 FieldSound::find_sound_data(s32* kind, s32* number, u8** data)
{
    *kind = (sound & SOUND_BANK_MASK) >> SOUND_BANK_SHIFT;
    *number = sound & SOUND_NUMBER_MASK;

    if (*kind == SOUND_BANK_UPLOADED)
    {
        return 1;
    }

    if (!g_field_context_ref->context->loader)
    {
        return 0;
    }

    if (!g_field_context_ref->context->loader->map_ready)
    {
        return 0;
    }

    FieldArchiveList* list = g_field_context_ref->context->archives;
    LibListSentinel* node = &list->sentinel;

    for (;;)
    {
        node = node->next;

        if (&list->sentinel == node)
        {
            break;
        }

        FieldArchiveLoader* entry = reinterpret_cast<FieldArchiveLoader*>(node);

        if (entry->kind != 'PSE')
        {
            continue;
        }

        // The game aligns the entry's data twice.
        FieldSoundBank* bank = reinterpret_cast<FieldSoundBank*>(RESIDENT_ALIGN_RESOURCE(RESIDENT_ALIGN_RESOURCE(entry->allocation)));

        if (!bank)
        {
            continue;
        }

        s32 step = bank->count >> 1;
        s32 index = step;
        s32 tries = 0;
        u32 target = *number;

        for (;;)
        {
            const FieldSoundBankEntry* found = &bank->entries[index];

            if (target == found->number)
            {
                break;
            }

            step /= 2;

            if (step == 0)
            {
                tries++;
                step = 1;

                if (tries >= 9)
                {
                    break;
                }
            }

            if (found->number < target)
            {
                index += step;
            }
            else
            {
                index -= step;
            }
        }

        if (tries < 9)
        {
            *number = index;
            *data = reinterpret_cast<u8*>(bank) + bank->entries[index].offset;
            return 1;
        }
    }

    debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_SOUND_NOT_FOUND, sound, 0);
    return 0;
}
#pragma pop

/**
 * @brief Start the sound at its volume scaled by the sound volume setting.
 * @return False when the sound can't be played yet, otherwise true.
 */
bool FieldSound::start_playback()
{
    s32 level = this->volume;
    s32 volume = level * field_name_section()->sound_volume / 100;

    if (sound & SOUND_BANK_MASK)
    {
        s32 kind;
        s32 number;
        u8* data;

        if (!find_sound_data(&kind, &number, &data))
        {
            return 0;
        }

        if (kind == SOUND_BANK_UPLOADED)
        {
            if (g_field_context_ref->context->sounds->is_uploading())
            {
                return 0;
            }

            handle = resident_sound_play(g_sound, number, SOUND_UPLOAD_SELECTOR, fade_in_frames, volume, pan, pitch_bend);
        }
        else
        {
            handle = resident_sound_play_data(g_sound, data, fade_in_frames, volume, pan, pitch_bend, 0);
        }
    }
    else
    {
        handle = resident_sound_play(g_sound, sound, 0, fade_in_frames, volume, pan, pitch_bend);
    }

    return 1;
}

/**
 * @brief Set up a plain sound: its id, sound, volume, pan and play values.
 * @param object Sound to set up.
 * @param id Sound id, for the commands that change or stop it.
 * @param sound Sound number, with the bank kind in the top byte.
 * @param volume Volume before the sound volume setting.
 * @param pan Pan.
 * @param pitch Pitch bend, 0x2000 for an octave.
 * @param fade_in Fade-in frames.
 */
void setup_sound(FieldSound* object, u32 id, u32 sound, u32 volume, u32 pan, u32 pitch, u32 fade_in)
{
    object->id = id;
    object->sound = sound;
    object->volume = volume;
    object->pan = pan;
    object->pitch_bend = pitch;
    object->fade_in_frames = fade_in;
}

/** @brief Resume every suspended sound. */
void FieldSoundList::resume_sounds()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldSound*>(node)->resume();
    }
}

/** @brief Resume a suspended sound: it starts again on the next update. */
void FieldSound::resume()
{
    suspended = 0;
    handle = SOUND_HANDLE_RESUME;
}

/** @brief Suspend every sound: each stops playing but stays listed. */
void FieldSoundList::suspend_sounds()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        static_cast<FieldSound*>(node)->suspended = 1;
    }
}

/**
 * @brief Set the reverb mode, flagging it for the next update when it changes.
 * @param object Field sound list.
 * @param mode Reverb mode.
 * @param force Nonzero to flag it even when unchanged.
 */
void set_reverb_mode(FieldSoundList* object, u32 mode, s32 force)
{
    if (g_field_context_ref->context->input->held[0] & 0x100)
    {
        return;
    }

    if (mode != object->reverb_mode || force != 0)
    {
        object->reverb_changed = 1;
        object->reverb_mode = mode;
    }
}

/** Music number paired with the sound bank it plays from. */
struct FieldMusicBank
{
    s32 music;
    s32 bank;
};

extern FieldMusicBank g_music_banks[];

/**
 * @brief Find the sound bank a music number plays from.
 * @param music Music number.
 * @return The bank, or -1 when the number isn't listed.
 */
static inline s32 find_music_bank(s32 music)
{
    FieldMusicBank* entry = 0;

    for (s32 i = 0; (i < g_music_banks[i].music) != -1; i++)
    {
        if (music == g_music_banks[i].music)
        {
            entry = &g_music_banks[i];
            break;
        }
    }

    return entry == 0 ? -1 : entry->bank;
}

/**
 * @brief Request a music track and switch to the sound bank the track needs.
 * @param music Music number; negative values are ignored.
 * @param voice Voice to read ahead once the bank is switched; negative values are ignored.
 */
void FieldSoundList::request_music(s32 music, s32 voice)
{
    if (music < 0 || voice < 0)
    {
        return;
    }

    cue_count = 1;
    cues[0].music = music;
    cues[0].voice = voice;
    s32 bank = find_music_bank(cues[0].music);

    if (bank != -1)
    {
        resident_sound_switch_bank(g_sound, bank);
        bank_switch_pending = 1;
    }
}

/**
 * @brief Read a text's music cues and switch to the sound bank of the first valid one.
 * @param slot Resource slot of the text.
 * @param key Key of the text in the slot.
 */
void FieldSoundList::apply_text_music_cues(s32 slot, u32 key)
{
    cue_count = lib_count_sound_cues(g_field_runtime, slot, key, reinterpret_cast<u8*>(cues));
    s32 bank = -1;

    for (s32 i = 0; i < cue_count; i++)
    {
        if (cues[i].music < 0 || cues[i].voice < 0)
        {
            continue;
        }

        bank = find_music_bank(cues[i].music);
        break;
    }

    if (bank != -1)
    {
        resident_sound_switch_bank(g_sound, bank);
        bank_switch_pending = 1;
    }
}

/**
 * @brief Report whether any listed sound has a live handle.
 * @return One when such a sound exists, otherwise zero.
 */
s32 FieldSoundList::any_sound_playing() const
{
    const FieldListLinks* node = reinterpret_cast<const FieldListLinks*>(&sentinel);

    while (1)
    {
        node = node->next;

        if (reinterpret_cast<const FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        s32 waiting = static_cast<const FieldSound*>(node)->handle <= -1;

        if (!waiting)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Stop and release every sound attached to the object with a key.
 * @param key Key of the object the sounds belong to.
 */
void FieldSoundList::stop_sounds_with_key(s32 key)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        FieldSound* sound = static_cast<FieldSound*>(node);

        if (sound->kind_flags & SOUND_KIND_OBJECT)
        {
            if (key == static_cast<FieldEmitterSound*>(sound)->object_id)
            {
                sound->stopping = 1;
            }
        }
        else if (sound->kind_flags & SOUND_KIND_OWNED)
        {
            if (key == static_cast<FieldScriptPlacedSound*>(sound)->owner_id)
            {
                sound->stopping = 1;
            }
        }
    }
}

/** @brief Stop and release every sound. */
void FieldSoundList::stop_sounds()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        static_cast<FieldSound*>(node)->stopping = 1;
    }
}

/**
 * @brief Report whether the music loader has finished loading.
 * @param object Field sound list.
 * @return One when there is a music loader in FIELD_REQUEST_COMPLETE, otherwise zero.
 */
s32 is_music_loaded(FieldSoundList* object)
{
    FieldResourceLoader* loader = object->music_loader;

    if (loader == 0)
    {
        return 0;
    }

    if (loader->request_state == FIELD_REQUEST_COMPLETE)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Stop the music if it's playing, then ask the music loader to remove itself and forget it.
 */
void FieldSoundList::stop_music()
{
    release_music_loader();
}

/** Music file table entry. */
struct FieldMusicFile
{
    u16 unk00;
    u16 file_key;
};

extern FieldMusicFile g_music_files[];

extern const char g_read_file_data_h_name_2[];

/**
 * @brief Replace a loader's requests with fresh ones.
 * @param loader Loader to change.
 * @param count Number of requests.
 */
static inline void allocate_loader_requests(FieldResourceLoader* loader, s32 count)
{
    if (loader->requests != 0)
    {
        delete[] loader->requests;
    }

    loader->requests = ::new FieldResourceRequest[count];

    if (!loader->requests)
    {
        debug_report_error(209, g_read_file_data_h_name_2, 0xA119, 0, 0, 0, 0);
        return;
    }

    loader->request_capacity = count;
}

/**
 * @brief Start loading a music track unless it's the one already loaded, replacing the current music loader.
 * @param index Music table index, below 80.
 */
void FieldSoundList::load_music(s32 index)
{
    if (index < 80)
    {
        s32 file_key = g_music_files[index].file_key;

        if (music_loader)
        {
            if (file_key == music_loader->requests->file_key)
            {
                return;
            }

            static_cast<FieldMusicLoader*>(music_loader)->replaced = 1;
            music_loader->request_removal();

            if (music_playing)
            {
                music_playing = 0;
                music_stopped = 1;
                resident_sound_stop_music(g_sound, 0, -1);
            }
        }

        music_loader = ::new FieldMusicLoader;
        allocate_loader_requests(music_loader, 1);
        music_loader->append_resource_request(file_key, 4);
        g_field_context_ref->context->loader_list->insert(music_loader);
    }
}

/**
 * @brief Reset request slots, counts, and the completion callback.
 * Existing buffer addresses are cleared without freeing their storage.
 */
void FieldResourceLoader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            FieldResourceRequest* record = &requests[i];
            record->file_key = -1;
            record->buffer_base = 0;
            record->request_address = 0;
            record->is_loaded = 0;
            record->release_when_done = 1;
            record->borrows_buffer = 0;
            record->is_unaligned = 0;
            record->slot_index = 0;
            record->kind = 0;
        }
    }

    completion_callback = 0;
    keep_buffer = 0;
    request_count = 0;
    current_request = 0;
}

/**
 * @brief Hand a sound file to the sound list for upload in its next updates; the list deletes it afterwards.
 * @param object Field sound list.
 * @param data Sound file buffer.
 * @param unused Unused.
 */
void upload_sound_file(FieldSoundList* object, u8* data, s32 unused)
{
    object->previous_upload_data = object->upload_data;
    object->upload_data = data;
    object->upload_state = SOUND_UPLOAD_PENDING;
}

/**
 * @brief Report whether a voice request is playing or waiting.
 * @param index Request slot.
 * @return 1 while playing, 2 while waiting, otherwise 0.
 */
s32 FieldSoundList::is_voice_active(s8 index)
{
    FieldVoiceRequest* request = &requests[index];

    if (request->playing)
    {
        return 1;
    }

    return request->queued ? 2 : 0;
}

/** Lip data of a voice: how far the mouth opens over time. */
struct FieldLipData
{
    u32 unk00;
    u32 count;
    u32 times_offset;

    /**
     * @brief Find when the data ends.
     * @return The last time in the data.
     */
    float end_time() const
    {
        const u16* times = reinterpret_cast<const u16*>(reinterpret_cast<const u8*>(this) + times_offset);
        return times[count - 1];
    }
};

extern "C" {
s32 func_0010ECD0(ResidentSound* sound, void* data, float time);

void* func_0010ED70(ResidentSound* sound, s32 identifier);

}

extern const char g_lip_text[];
extern const char D_3347F0[];
extern const char D_3347F8[];
extern const char D_334800[];
extern const char D_334808[];

/**
 * @brief Report a voice request's playback state and print it as debug text; a movie recording reads it from the
 * voice's lip data instead of the playing voice.
 * @param index Request slot.
 * @return The voice level state while playing, -1 for a free slot, otherwise 0.
 */
s32 FieldSoundList::voice_state(s8 index)
{
    // TODO: the game narrows each returned state to a signed byte; I think the original kept them as s8 somewhere.
    FieldVoiceRequest* request = &this->requests[index];

    if (request->playing)
    {
        s32 level;

        if (g_field_context_ref->context->movie_manager)
        {
            if (request->lip_data)
            {
                request->lip_time += g_frame_ticks;
                level = func_0010ECD0(g_sound, request->lip_data, request->lip_time);

                if (request->lip_time > static_cast<FieldLipData*>(request->lip_data)->end_time())
                {
                    request->playing = false;
                    request->queued = false;
                    request->voice = -1;
                }
            }
            else
            {
                request->lip_data = func_0010ED70(g_sound, request->voice);
                level = 0;
            }
        }
        else
        {
            level = resident_sound_get_voice_level(g_sound, request->voice, 0.0f);
        }

        char number[16];
        char voice[16];
        g_screen_text->print(g_lip_text);
        g_screen_text->print(D_3347F0);
        g_screen_text->print(resident_format_decimal(number, index, 0, ' '));
        g_screen_text->print(D_3347F8);
        g_screen_text->print(resident_format_decimal(number, level, 0, ' '));
        g_screen_text->print(D_334800);
        g_screen_text->print(D_334808);
        g_screen_text->print(D_3347F0);
        g_screen_text->print(resident_format_decimal(voice, request->voice, 0, ' '));
        g_screen_text->print(D_334800);

        if (level == 0)
        {
            return 6;
        }

        if (level == 6)
        {
            s32 before = resident_sound_get_voice_level(g_sound, request->voice, -4.0f);
            s32 after = resident_sound_get_voice_level(g_sound, request->voice, 8.0f);

            if (((before > 0 && before <= 5) || before == 7) && ((after > 0 && after <= 5) || after == 7))
            {
                return static_cast<s8>(before);
            }
        }

        return static_cast<s8>(level);
    }

    return -static_cast<s8>(!request->queued);
}

/**
 * @brief Stop and free one voice request, or all of them.
 * @param index Request slot, or -1 for all slots.
 */
void FieldSoundList::stop_voice(s8 index)
{
    if (index < 0)
    {
        if (index != -1)
        {
            return;
        }

        for (s32 i = 0; i < FIELD_VOICE_REQUEST_COUNT; i++)
        {
            FieldVoiceRequest* request = &requests[i];

            if (request->voice != -1)
            {
                resident_sound_stop(g_sound, request->voice, 0);
            }

            request->playing = false;
            request->queued = false;
            request->voice = -1;
        }

        return;
    }

    FieldVoiceRequest* request = &requests[index];

    if ((request->queued || request->playing) && request->voice != -1)
    {
        resident_sound_stop(g_sound, request->voice, 0);
    }

    request->queued = false;
    request->playing = false;
    request->voice = -1;
}

/**
 * @brief Queue a voice request in the next slot of the ring and switch to its sound bank.
 * @param number Music number whose bank holds the voice.
 * @param voice_number Voice in the bank.
 * @param text_length Length of the text the voice speaks, used to pace the window's text to the voice.
 * @param window Message window showing the text, or -1 for none.
 * @param emitter Object to play the voice from, or null.
 * @param positional Nonzero to play the voice from the emitter.
 * @return The request slot, or -1 when the number has no sound bank.
 */
s32 FieldSoundList::queue_voice(s32 number, s32 voice_number, s32 text_length, s32 window, void* emitter, u32 positional)
{
    s32 slot = next_request++;
    FieldVoiceRequest* request = &requests[slot];

    if (next_request >= FIELD_VOICE_REQUEST_COUNT)
    {
        next_request = 0;
    }

    s32 bank = find_music_bank(number);

    if (bank == -1)
    {
        return -1;
    }

    resident_sound_switch_bank(g_sound, bank);
    request->queued = 1;
    request->playing = false;
    request->positional = positional != 0;
    request->emitter = emitter;
    request->number = number;
    request->voice_number = voice_number;
    request->text_length = text_length;
    request->window = window;
    request->lip_time = 0.0f;
    request->lip_data = 0;
    return slot;
}

/**
 * @brief Find a sound by its id.
 * @param list Field sound list.
 * @param id Sound id.
 * @return Matching sound, or null when the list ends.
 */
FieldSound* find_sound_by_id(FieldSoundList* list, u32 id)
{
    FieldListLinks* node = list->list_head();
    FieldListLinks* head = node;

    while (1)
    {
        node = node->next;

        if (node == 0)
        {
            break;
        }

        if (head == node)
        {
            break;
        }

        if (id == static_cast<FieldSound*>(node)->id)
        {
            return static_cast<FieldSound*>(node);
        }
    }

    return 0;
}

/** @brief Resume every sound, reading each link before the call. */
void FieldSoundList::restart_sounds()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel)->next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (current == 0)
        {
            break;
        }

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldSound*>(current)->resume();
    }
}

/** @brief Stop every sound, or suspend the ones that ask to be kept, reading each link before the call. */
void FieldSoundList::stop_or_suspend_sounds()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel)->next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (current == 0)
        {
            break;
        }

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldSound*>(current)->stop_or_suspend();
    }
}

/** @brief Stop and release the sound, or suspend it when it asks to be kept. */
void FieldSound::stop_or_suspend()
{
    if (!keep_on_stop)
    {
        stopping = 1;
    }
    else
    {
        suspended = 1;
    }
}

/**
 * @brief Change the volume, pan and pitch of the sound with an id, five updates from now.
 * @param list Field sound list.
 * @param id Sound id.
 * @param volume New volume.
 * @param pan New pan; a sound played from an emitter keeps its own.
 * @param pitch New pitch bend, 0x2000 for an octave.
 * @param frames Frames the change takes.
 */
void change_sound_by_id(FieldSoundList* list, s32 id, u32 volume, u32 pan, u32 pitch, u32 frames)
{
    FieldListLinks* node = list->list_head();

    for (;;)
    {
        node = node->next;

        if (list->list_head() == node)
        {
            break;
        }

        FieldSound* sound = static_cast<FieldSound*>(node);

        if (id == sound->id)
        {
            sound->pending_volume = volume;
            sound->pending_pan = pan;
            sound->pending_pitch_bend = pitch;
            sound->pending_frames = frames;
            sound->changes_pending = 1;
            sound->pending_delay = 5;
            break;
        }
    }
}

/**
 * @brief Stop the sound with an id.
 * @param list Field sound list.
 * @param id Sound id.
 * @param fade_out Fade-out frames, or zero to stop it at once.
 */
void stop_sound_by_id(FieldSoundList* list, s32 id, u32 fade_out)
{
    FieldListLinks* node = list->list_head();

    for (;;)
    {
        node = node->next;

        if (list->list_head() == node)
        {
            break;
        }

        FieldSound* sound = static_cast<FieldSound*>(node);

        if (id == sound->id)
        {
            resident_sound_stop(g_sound, sound->handle, fade_out);
            break;
        }
    }
}

/**
 * @brief Start moving the music level toward a target.
 * @param object Field sound list.
 * @param target Level to reach.
 * @param duration Requested duration; raised to at least one, and lengthened when the rate would pass 2000.
 */
void move_level(FieldSoundList* object, float target, float duration)
{
    float rate = target - object->music_level;

    rate = ee_abs(rate);

    if (duration < 1.0f)
    {
        duration = 1.0f;
    }

    rate /= duration;

    if (rate > 2000.0f)
    {
        duration *= rate / 2000.0f;
    }

    object->music_level_duration = duration;
    object->music_level_target = target;
    object->music_level_rate = (target - object->music_level) / duration;
}

/**
 * @brief Give the object the next order after the last listed object with the same key, then append it.
 * @param object Object to append.
 * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
 */
void FieldSoundList::append_node(void* object, s32 kind)
{
    FieldSound* added = static_cast<FieldSound*>(object);
    float last = -1.0f;
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        FieldSound* sound = static_cast<FieldSound*>(node);

        if (sound->sound == added->sound && sound->handle <= -1 && !(sound->delay <= last))
        {
            last = sound->delay;
        }
    }

    if (last != -1.0f)
    {
        added->delay = last + 1.0f;
    }

    LibUpdateList::append_node(object, kind);
}

/**
 * @brief Apply a reverb change, switch the music, start queued voices and pace their text, upload a sound file,
 * move the music level, then update the listed sounds.
 */
void FieldSoundList::update()
{
    if (reverb_changed)
    {
        if (resident_sound_set_reverb(g_sound, reverb_mode))
        {
            reverb_changed = 0;
        }
        else
        {
            return;
        }
    }

    if (music_switch_pending && !upload_state)
    {
        music_playing = 0;

        if (!music_stopped && resident_sound_is_music_playing(g_sound, -1))
        {
            resident_sound_stop_music(g_sound, fade_out_frames, -1);
            music_stopped = 1;
        }
        else
        {
            music_switch_pending = 0;

            if (music >= 0)
            {
                if (!resident_sound_play_music(g_sound, music, 1, music_fade_in_frames, 0))
                {
                    music_switch_pending = 1;
                }
            }
            else if (music == FIELD_MUSIC_LOADED_FILE && music_loaded())
            {
                if (!resident_sound_load_bank(g_sound, (const void*)music_loader->requests->buffer_address(), 1, music_fade_in_frames))
                {
                    music_switch_pending = 1;
                }
                else
                {
                    music_playing = 1;
                }
            }
        }
    }
    else if (music_delay > 0.0f)
    {
        music_delay -= g_frame_ticks;
    }

    if (fade_queued && resident_sound_start_pending_music(g_sound, music_fade_in_frames))
    {
        music = pending_music;
        fade_queued = 0;
    }

    for (s32 i = 0; i < FIELD_VOICE_REQUEST_COUNT; i++)
    {
        FieldVoiceRequest* request = &requests[i];

        if (request->queued && !bank_switch_pending)
        {
            float delay = 0.0f;
            LibSystemSettings* settings = field_system_settings();

            if (resident_sound_count_bank_entries(g_sound))
            {
                if (field_voice_mode(settings) != 2)
                {
                    s32 volume = field_name_section()->voice_volume * RESIDENT_SOUND_VOLUME_FULL / 100;

                    if (request->positional && request->emitter)
                    {
                        request->voice = resident_sound_play_voice_at(g_sound, request->voice_number, (LibTransform*)request->emitter, 0, volume, 0);
                    }
                    else
                    {
                        request->voice = resident_sound_play_voice_number(g_sound, request->voice_number, 0, volume, RESIDENT_SOUND_PAN_CENTRE, 0);
                    }
                }

                u32 length;
                resident_sound_get_bank_entry(g_sound, request->voice_number, &length);
                length <<= 11;
                float frames = request->text_length + 3;
                float seconds = (s32)length / 13714.286f;
                request->queued = 0;
                request->playing = 1;
                delay = seconds / (float)(s32)frames;
            }

            if ((field_voice_mode(settings) == 1 || field_voice_mode(settings) == 3) && request->window != -1 && delay != 0.0f)
            {
                if (!request->queued)
                {
                    if (delay < 1e-6f)
                    {
                        delay = 1e-6f;
                    }

                    g_field_context_ref->context->script->set_window_text_delay(request->window, delay);
                }
                else
                {
                    g_field_context_ref->context->script->set_window_text_delay(request->window, 1000000.0f);
                }
            }
        }

        if (!g_field_context_ref->context->movie_manager)
        {
            if (request->voice != -1)
            {
                if (request->playing && !resident_sound_is_active(g_sound, request->voice))
                {
                    request->playing = 0;
                    request->queued = 0;
                    request->voice = -1;
                }
            }
            else if (!request->queued)
            {
                request->playing = 0;
            }
        }
    }

    if (upload_state && !g_field_context_ref->context->is_suspended)
    {
        switch (upload_state)
        {
        case SOUND_UPLOAD_PENDING:
            delete[] previous_upload_data;
            previous_upload_data = 0;

            if (resident_sound_upload_file(g_sound, (const void*)RESIDENT_ALIGN_RESOURCE(upload_data), SOUND_UPLOAD_SELECTOR, false))
            {
                upload_state = SOUND_UPLOAD_TRANSFERRING;
            }

            break;
        case SOUND_UPLOAD_TRANSFERRING:
        {
            ResidentSound* sound = g_sound;
            resident_sound_update(sound, 0);

            if (!sound->state)
            {
                delete[] upload_data;
                upload_data = 0;
                upload_state = SOUND_UPLOAD_IDLE;
            }

            break;
        }
        }
    }

    if (music_level_duration > 0.0f)
    {
        music_level_duration -= g_frame_ticks;

        if (music_level_duration <= 0.0f)
        {
            music_level = music_level_target;
            music_level_duration = 0.0f;
        }
        else
        {
            music_level += music_level_rate;
        }

        s32 scale = 0.01f * (music_level * field_name_section()->music_volume);

        if (scale < 0)
        {
            scale = 0;
        }

        resident_sound_set_volume_scale(g_sound, scale);
    }

    if (bank_switch_pending && resident_sound_count_bank_entries(g_sound))
    {
        for (s32 i = 0; i < cue_count; i++)
        {
            if (cues[i].voice >= 0)
            {
                resident_sound_read_ahead_voice(g_sound, cues[i].voice);
            }
        }

        bank_switch_pending = 0;
    }

    if (!is_sound_busy())
    {
        static_cast<FieldUpdateList&>(*this).update_nodes();
    }
}

/**
 * @brief Switch back to the previous music track, without a fade-out.
 * @param object Field sound list.
 * @param value Value passed when starting the track.
 */
void restore_previous_music(FieldSoundList* object, s32 value)
{
    switch_music_track(object, object->previous_music, 0, value);
}

/**
 * @brief Switch to another music track, releasing the current loader unless the track is FIELD_MUSIC_LOADED_FILE.
 * @param list Sound list holding the current track.
 * @param track New track.
 * @param fade_out_frames Fade-out frames for the track that is playing.
 * @param fade_in_frames Fade-in frames for the new track.
 * @return Zero when the track is unchanged, otherwise 1.
 */
s32 switch_music_track(FieldSoundList* list, s32 track, s32 fade_out_frames, s32 fade_in_frames)
{
    if (g_field_context_ref->context->debug_state->get_options() & 0x400000)
    {
        return 1;
    }

    if (list->music == track)
    {
        return 0;
    }

    if (track != FIELD_MUSIC_LOADED_FILE && list->music_loader)
    {
        list->release_music_loader();
    }

    list->previous_music = list->music;
    list->music = track;
    FieldRuntimeValues* section = field_name_section();

    if (section->music_volume == 0)
    {
        return 1;
    }

    if (g_field_context_ref->context->unkde_3)
    {
        return 1;
    }

    list->fade_out_frames = fade_out_frames;
    list->music_fade_in_frames = fade_in_frames;
    list->music_switch_pending = 1;
    list->music_stopped = 0;
    list->fade_queued = 0;
    list->music_delay = 15.0f;
    return 1;
}

/** @brief Delete the listed sounds, release the music loader and free the upload buffer. */
FieldSoundList::~FieldSoundList()
{
    release_nodes();
    release_music_loader();

    if (upload_data)
    {
        delete[] upload_data;
        upload_data = 0;
    }
}

FieldSoundList::FieldSoundList()
{
    music = FIELD_MUSIC_NONE;
    pending_music = FIELD_MUSIC_NONE;
    music_switch_pending = 0;
    music_stopped = 0;
    fade_queued = 0;
    music_playing = 0;
    reverb_changed = 0;
    bank_switch_pending = 0;
    upload_state = SOUND_UPLOAD_IDLE;
    music_delay = 0.0f;
    music_loader = 0;
    upload_data = 0;
    previous_upload_data = 0;
    music_level = 100.0f;
    music_level_duration = 0.0f;
    reverb_mode = -1;
    cue_count = 0;
    next_request = 0;
}

/** @brief Destroy the object through its base chain. */
FieldSceneEntrySound::~FieldSceneEntrySound()
{
}

// TODO: Inlined into FieldSegmentSound's destructor; the out-of-line copy follows it.
/** @brief Destroy the object through its base chain. */
inline FieldScriptPlacedSound::~FieldScriptPlacedSound()
{
}

/** @brief Destroy the object through its base chain. */
FieldSegmentSound::~FieldSegmentSound()
{
}

/** @brief Point offset 0x50 at the embedded Lib object, clear state bit 3 and set the handle to -3. */
void FieldPlacedSound::resume()
{
    emitter = &transform;
    suspended = 0;
    handle = -3;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldSoundList::get_default_list_kind()
{
    return 2;
}

/** @brief Delete this object. */
void FieldSoundList::release()
{
    delete this;
}

extern const char g_read_file_adr_format_2[];
extern const char g_read_data_text_2[];
extern const char g_read_data_destruction_text_5[];
extern const char g_read_data_destruction_text_6[];
extern const char g_read_data_destruction_text_7[];
extern const char g_read_data_destruction_text_8[];

#define FIELD_LOADER_READ_MESSAGE g_read_file_adr_format_2
#define FIELD_LOADER_WATCH_NAME g_read_data_text_2
#define FIELD_LOADER_RECLAIMED_MESSAGE g_read_data_destruction_text_5
#define FIELD_LOADER_REMOVED_MESSAGE g_read_data_destruction_text_6
#define FIELD_LOADER_RELEASED_MESSAGE g_read_data_destruction_text_7
#define FIELD_LOADER_DELETED_MESSAGE g_read_data_destruction_text_8
#define FIELD_LOADER FieldResourceLoader
#define FIELD_LOADER_REQUEST FieldResourceRequest
#define FIELD_LOADER_ALLOCATE allocate_request_buffer
#include "overlays/1070-00/resource_loader_methods.h"

#pragma push
#pragma inline_depth(5)
/**
 * @brief Append a file-backed resource request when a slot remains.
 * @param file_key File key used to look up the resource size.
 * @param kind Resource kind stored in the request.
 * @return Appended request, or null when the array is full.
 */
FieldResourceRequest* FieldResourceLoader::append_resource_request(s32 file_key, u8 kind)
{
    if (request_count >= request_capacity)
    {
        return 0;
    }

    FieldResourceRequest* record = requests + request_count;
    record->file_key = -1;
    record->buffer_base = 0;
    record->request_address = 0;
    record->is_loaded = 0;
    record->release_when_done = 1;
    record->borrows_buffer = 0;
    record->is_unaligned = 0;
    record->slot_index = 0;
    record->kind = 0;
    requests[request_count].file_key = file_key;
    requests[request_count].set_capacity(resident_get_resource_size(g_resource_archive, requests[request_count].file_key));
    requests[request_count].slot_index = request_count;
    requests[request_count].kind = kind;
    request_count++;
    return requests + (request_count - 1);
}
#pragma pop

#include "overlays/1070-00/resource_loader_allocate.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
