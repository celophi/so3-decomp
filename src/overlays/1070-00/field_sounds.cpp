#include "include_asm.h"
#include "vu0.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00284BF0.h"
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
#include "overlays/1067-00/attached_actor.h"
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

s32 func_0020AA00(void* object, s32 value, s32 flags, s32 parameter);

/** Partial list element with a word key at offset 0x54. */
typedef struct FieldKeyListElement54
{
    FieldFlagListElement base;
    u8 unk50[4];
    u32 unk54;
} FieldKeyListElement54;

/** Partial list element with a word key at offset 0x270. */
typedef struct FieldKeyListElement270
{
    FieldFlagListElement base;
    u8 unk50[0x220];
    u32 unk270;
} FieldKeyListElement270;

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
FieldSoundObject::~FieldSoundObject()
{
}
#pragma pop

void func_00207FE0(FieldFlagElement6D* object)
{
    object->base.unk4c_2 = 0;
    object->base.unk24 = -3;
    object->unk6d_1 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_00208020);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_00208170);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_00208200);

void func_002082E0(FieldFlagElement69* object)
{
    object->base.unk4c_2 = 0;
    object->base.unk24 = -3;
    object->unk69_1 = 0;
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
 * @param low Value passed as the low half of the play request.
 * @param value Value passed with the play request.
 */
void setup_scene_entry_sound(FieldSceneEntrySound* object, u32 id, u32 emitter, const void* name, u32 sound, u32 volume, u32 low,
                   u32 value)
{
    object->id = id;
    object->sound = sound;
    object->volume = volume;
    object->play_low = low;
    object->play_value = value;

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

void func_002085D0(FieldFlagVectorElement* object, u32 value14,
    const unsigned __int128* value280, const unsigned __int128* value290,
    u32 value18, s32 value28, s32 value2c, s32 value30)
{
    object->base.unk28 = value28;
    object->base.unk2c = value2c;
    object->base.unk30 = value30;
    object->base.unk14 = value14;
    object->base.unk18 = value18;
    object->unk280 = *value280;
    object->unk290 = *value290;
}

/**
 * @brief Place the sound object's transform and store its operand words.
 * @param value14 Word stored at offset 0x14.
 * @param position Position passed to the embedded transform.
 * @param value18 Word stored at offset 0x18.
 * @param value28 Word stored at offset 0x28.
 * @param value2c Word stored at offset 0x2C.
 * @param value30 Word stored at offset 0x30.
 */
void FieldPlacedSound::place_sound(u32 value14, const FieldVec4A* position, u32 value18, u32 value28, u32 value2c, u32 value30)
{
    transform.set_translation_vector(reinterpret_cast<const LibVector4*>(position));
    volume = value28;
    play_low = value2c;
    play_value = value30;
    id = value14;
    sound = value18;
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", start_playback__17FieldEmitterSoundFv);

/** @brief Detach the sound from its emitter, then stop and release it or suspend it. */
void FieldEmitterSound::stop_or_suspend()
{
    if (emitter != 0)
    {
        resident_sound_iclear_target(g_sound, reinterpret_cast<ResidentSoundEmitter*>(emitter));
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", update__10FieldSoundFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_00208B70);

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

            handle = resident_sound_play(g_sound, number, SOUND_UPLOAD_SELECTOR, play_value, volume, pan, play_low);
        }
        else
        {
            handle = resident_sound_play_data(g_sound, data, play_value, volume, pan, play_low, 0);
        }
    }
    else
    {
        handle = resident_sound_play(g_sound, sound, 0, play_value, volume, pan, play_low);
    }

    return 1;
}

void func_00208E70(FieldFlagListElement* object, u32 value14, u32 value18,
    s32 value28, s32 value34, s32 value2c, s32 value30)
{
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk34 = value34;
    object->unk2c = value2c;
    object->unk30 = value30;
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

void func_00208EF0(FieldFlagListElement* object)
{
    object->unk4c_2 = 0;
    object->unk24 = -3;
}

void func_00208F20(FieldContext58* object)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        ((FieldFlagListElement*)node)->unk4c_2 = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_00208F60);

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

s32 func_002091E0(FieldContext58* object)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        s32 nonnegative = ((FieldFlagListElement*)node)->unk24 > -1;

        if (nonnegative)
        {
            return 1;
        }
    }

    return 0;
}

void func_00209230(FieldContext58* object, u32 key)
{
    enum
    {
        FIELD_LIST_FLAG_1 = 0x2,
        FIELD_LIST_FLAG_3 = 0x8
    };
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        FieldFlagListElement* element = (FieldFlagListElement*)node;

        if (element->unk1c & FIELD_LIST_FLAG_1)
        {
            if (key == ((FieldKeyListElement54*)element)->unk54)
            {
                element->unk4c_0 = 1;
            }
        }
        else if (element->unk1c & FIELD_LIST_FLAG_3)
        {
            if (key == ((FieldKeyListElement270*)element)->unk270)
            {
                element->unk4c_0 = 1;
            }
        }
    }
}

void func_002092C0(FieldContext58* object)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        ((FieldFlagListElement*)node)->unk4c_0 = 1;
    }
}

/**
 * @brief Test the state byte of the receiver's attached object.
 * @param object Field-context object to inspect.
 * @return One when the attachment exists and its byte at +0x15 is 5.
 */
s32 func_00209300(ResidentContextSounds* object)
{
    ResidentContextAttachment* attachment = object->music_loader;

    if (attachment == 0)
    {
        return 0;
    }

    if (attachment->unk15 == 5)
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_002093C0);

FieldRecord18* func_002096A0(FieldRecord18* record)
{
    record->unk0c = -1;
    record->unk04 = 0;
    record->unk10 = 0;
    record->unk16_0 = 0;
    record->unk16_1 = 1;
    record->unk08_0 = 0;
    record->unk16_2 = 0;
    record->unk14 = 0;
    record->unk15 = 0;
    return record;
}

void func_00209720(FieldRecordQueue18* object)
{
    if (object->unk1c != 0)
    {
        for (s32 index = 0; index < object->unk24; index++)
        {
            FieldRecord18* record = &object->unk1c[index];
            record->unk0c = -1;
            record->unk04 = 0;
            record->unk10 = 0;
            record->unk16_0 = 0;
            record->unk16_1 = 1;
            record->unk08_0 = 0;
            record->unk16_2 = 0;
            record->unk14 = 0;
            record->unk15 = 0;
        }
    }

    object->unk20 = 0;
    object->unk33 = 0;
    object->unk31 = 0;
    object->unk32 = 0;
}

void func_002097F0(FieldContext58* object, void* value, s32 unused)
{
    object->unk1d0 = object->unk1cc;
    object->unk1cc = value;
    object->unk1ec = 1;
}

s32 func_00209810(const FieldContext58* object, s8 index)
{
    const FieldContext58Entry* entry = &object->unkb0[index];

    if (entry->unk16_2 != 0)
    {
        return 1;
    }

    if (entry->unk16_0 != 0)
    {
        return 2;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_00209860);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_00209B60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_00209CA0);

FieldFlagListElement* func_00209E40(FieldContext58* object, u32 key)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (node == 0 || &object->unk14 == node)
        {
            break;
        }

        if (key == ((FieldFlagListElement*)node)->unk14)
        {
            return (FieldFlagListElement*)node;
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

void func_00209F50(FieldFlagListElement* object)
{
    if (object->unk4c_4 == 0)
    {
        object->unk4c_0 = 1;
    }
    else
    {
        object->unk4c_2 = 1;
    }
}

void func_00209FA0(FieldContext58* object, u32 key, u32 value38, u32 value44, u32 value3c, u32 value40)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        FieldFlagListElement* element = (FieldFlagListElement*)node;

        if (key == element->unk14)
        {
            element->unk38 = value38;
            element->unk44 = value44;
            element->unk3c = value3c;
            element->unk40 = value40;
            element->unk4c_1 = 1;
            element->unk48 = 5;
            break;
        }
    }
}

/**
 * @brief Stop the sound with an id.
 * @param list Field sound list.
 * @param id Sound id.
 * @param mode Stop mode.
 */
void stop_sound_by_id(FieldSoundList* list, s32 id, u32 mode)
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
            resident_sound_stop(g_sound, sound->handle, mode);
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020A170);

s32 func_0020A9D0(const FieldSource1BC* object, s32 value)
{
    return func_0020AA00((void*)object, object->unk1bc, 0, value);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020AA00);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020AD50);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020B120);

void func_0020B1A0(FieldInitializedListElement* object)
{
    object->unk50 = &object->unk60;
    object->base.unk4c_2 = 0;
    object->base.unk24 = -3;
}

s32 func_0020B400(void* object)
{
    return 2;
}

void func_0020B410(void* object)
{
    if (object != 0)
    {
        ((FieldUnaryCallback*)object)->callback(1);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020B440);

void func_0020B680(FieldRecordQueue18* object)
{
    advance_record_queue(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020B750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020B860);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020BD00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020BF90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020C0B0);

void func_0020C120(FieldRecordQueue18* object)
{
    object->unk34.bits.bit0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020C140);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020C2E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_sounds", func_0020C3E0);
