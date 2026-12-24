#ifndef SO3_OVERLAYS_1067_00_FIELD_SOUNDS_H
#define SO3_OVERLAYS_1067_00_FIELD_SOUNDS_H

#include "types.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/field_runtime.h"

class FieldPlacedSound;
class FieldSceneEntrySound;
class FieldSoundList;
class FieldSound;
class FieldSegmentSound;
struct FieldVec4A;
struct FieldVec4B;
class LibTransform;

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
                   u32 value);

/**
 * @brief Set up a segment sound: its id, sound, play values and the segment it slides along.
 * @param object Sound to set up.
 * @param id Sound id, for the commands that change or stop it.
 * @param start Start of the segment.
 * @param end End of the segment.
 * @param sound Sound number, with the bank kind in the top byte.
 * @param volume Volume before the sound volume setting.
 * @param low Value passed as the low half of the play request.
 * @param value Value passed with the play request.
 */
void setup_segment_sound(FieldSegmentSound* object, u32 id, const FieldVec4A* start, const FieldVec4A* end, u32 sound,
                         u32 volume, u32 low, u32 value);

/**
 * @brief Set up a plain sound: its id, sound, volume, pan and play values.
 * @param object Sound to set up.
 * @param id Sound id, for the commands that change or stop it.
 * @param sound Sound number, with the bank kind in the top byte.
 * @param volume Volume before the sound volume setting.
 * @param pan Pan.
 * @param low Value passed as the low half of the play request.
 * @param value Value passed with the play request.
 */
void setup_sound(FieldSound* object, u32 id, u32 sound, u32 volume, u32 pan, u32 low, u32 value);

/**
 * @brief Set the reverb mode, flagging it for the next update when it changes.
 * @param object Field sound list.
 * @param mode Reverb mode.
 * @param force Nonzero to flag it even when unchanged.
 */
void set_reverb_mode(FieldSoundList* object, u32 mode, s32 force);

/**
 * @brief Report whether the music loader has finished loading.
 * @param object Field sound list.
 * @return One when there is a music loader in FIELD_REQUEST_COMPLETE, otherwise zero.
 */
s32 is_music_loaded(FieldSoundList* object);

/**
 * @brief Hand a sound file to the sound list for upload in its next updates; the list deletes it afterwards.
 * @param object Field sound list.
 * @param data Sound file buffer.
 * @param unused Unused.
 */
void upload_sound_file(FieldSoundList* object, u8* data, s32 unused);

/**
 * @brief Find a sound by its id.
 * @param list Field sound list.
 * @param id Sound id.
 * @return Matching sound, or null when the list ends.
 */
FieldSound* find_sound_by_id(FieldSoundList* list, u32 id);

/**
 * @brief Switch to another music track, releasing the current loader unless the track is FIELD_MUSIC_LOADED_FILE.
 * @param list Sound list holding the current track.
 * @param track New track.
 * @param fade_out_frames Fade-out frames for the track that is playing.
 * @param start_value Value passed when starting the new track.
 * @return Zero when the track is unchanged, otherwise 1.
 */
s32 switch_music_track(FieldSoundList* list, s32 track, s32 fade_out_frames, s32 start_value);

/**
 * @brief Switch back to the previous music track, without a fade-out.
 * @param object Field sound list.
 * @param value Value passed when starting the track.
 */
void restore_previous_music(FieldSoundList* object, s32 value);


/** Kinds a FieldSound is, by the classes that construct it. */
enum FieldSoundKindFlags
{
    SOUND_KIND_BASE = 0x1,
    SOUND_KIND_OBJECT = 0x2,
    SOUND_KIND_EMITTER = 0x4,
    SOUND_KIND_OWNED = 0x8,
    SOUND_KIND_IMPACT = 0x10
};

/** FieldSound handle values that are not a playing sound. */
enum FieldSoundHandle
{
    SOUND_HANDLE_NONE = -1,
    SOUND_HANDLE_FAILED = -2,
    SOUND_HANDLE_RESUME = -3
};

/**
 * Field sound with vtable D_155780 in main data, kept in the field's FieldSoundList: plays a sound after a delay, can
 * be suspended and resumed, and releases itself once stopped or finished.
 */
class FieldSound : public FieldListObject
{
public:
    /** @brief Start with no handle, no delay and every state flag clear. */
    FieldSound()
    {
        handle = SOUND_HANDLE_NONE;
        kind_flags = SOUND_KIND_BASE;
        stopping = 0;
#ifndef SO3_FIELD_1070
        stop_sent = 0;
#endif
        suspended = 0;
        started = 0;
        changes_pending = 0;
        keep_on_stop = 0;
        delay = 0;
    }

    /** @brief Stop the sound if it is still playing, then destroy the object. */
    virtual ~FieldSound()
    {
        if (handle != SOUND_HANDLE_NONE && resident_sound_is_active(g_sound, handle))
        {
            resident_sound_stop(g_sound, handle, 0);
            handle = SOUND_HANDLE_NONE;
        }
    }

    /**
     * @brief Start the sound at its volume scaled by the sound volume setting.
     * @return False when the sound can't be played yet, otherwise true.
     */
    virtual bool start_playback();

    /** @brief Stop and release the sound, or suspend it when it asks to be kept. */
    virtual void stop_or_suspend();

    /** @brief Resume a suspended sound: it starts again on the next update. */
    virtual void resume();

    /**
     * @brief Add kind flags.
     * @param flags SOUND_KIND_* bits to set.
     */
    void add_kind_flags(u32 flags);

    /** @brief Stop, start or finish the sound as its state flags ask, and apply pending voice changes. */
    virtual void update();

    /**
     * @brief Split the sound into a bank kind and number, and find the field's sound data for kinds other than 1.
     * @param kind Receives the kind from the top byte.
     * @param number Receives the number from the low 24 bits, then the found entry's index.
     * @param data Receives the found entry's sound data.
     * @return 1 when the sound can be played, otherwise 0.
     */
    s32 find_sound_data(s32* kind, s32* number, u8** data);

    u32 id;
    u32 sound;
    u32 kind_flags;
    float delay;
    s32 handle;
    s32 volume;
    s32 play_low;
    s32 play_value;
    s32 pan;
    s32 pending_volume;
    s32 pending_command5;
    s32 pending_argument;
    s32 pending_command1;
    s32 pending_delay;
    u8 stopping : 1;
    // The older Field build (1070-00) has no stop_sent bit.
#ifndef SO3_FIELD_1070
    u8 stop_sent : 1;
#endif
    u8 changes_pending : 1;
    u8 suspended : 1;
    u8 started : 1;
    u8 keep_on_stop : 1;
#ifdef SO3_FIELD_1070
    u8 unk4c_5_7 : 3;
#else
    u8 unk4c_6_7 : 2;
#endif
    u8 unk4d[3];
    // The older Field build (1070-00) has the emitter pointer only in the sounds that play from one.
#ifndef SO3_FIELD_1070
    void* emitter;
#endif
};

/** Field sound played from an emitter, with vtable D_155750 in main data. */
class FieldEmitterSound : public FieldSound
{
public:
    /** @brief Start with no emitter. */
    FieldEmitterSound()
    {
        emitter = 0;
        kind_flags |= SOUND_KIND_EMITTER;
    }

    /** @brief Stop or suspend the sound, then destroy the object. */
    virtual ~FieldEmitterSound()
    {
        stop_or_suspend();
    }

    /** @brief Detach the sound from its emitter, then stop and release it or suspend it. */
    virtual void stop_or_suspend();

    /**
     * @brief Start the sound at the emitter.
     * @return False when the sound can't be played yet, otherwise true.
     */
    virtual bool start_playback();

#ifdef SO3_FIELD_1070
    void* emitter;
#endif
    u32 object_id;
};

/** Field sound played from its own transform at a fixed place, with vtable D_152740 in main data. */
class FieldPlacedSound : public FieldEmitterSound
{
public:
    /** @brief Use the sound's own transform as its emitter. */
    FieldPlacedSound();

    virtual ~FieldPlacedSound();

    /** @brief Stop or suspend the sound, then use its own transform as the emitter again. */
    virtual void stop_or_suspend()
    {
        FieldEmitterSound::stop_or_suspend();
        emitter = &transform;
    }

    /** @brief Use the sound's own transform as its emitter and resume the sound. */
    virtual void resume();

    /**
     * @brief Place the sound and set its id, sound and play values.
     * @param id Sound id, for the commands that change or stop it.
     * @param position Where the sound plays from.
     * @param sound Sound number, with the bank kind in the top byte.
     * @param volume Volume before the sound volume setting.
     * @param low Value passed as the low half of the play request.
     * @param value Value passed with the play request.
     */
    void place_sound(u32 id, const FieldVec4A* position, u32 sound, u32 volume, u32 low, u32 value);

    LibTransform transform;
};

/** Field sound played from an object's transform or one of its named scene entries, with vtable D_155690. */
class FieldSoundObject : public FieldEmitterSound
{
public:
    /** @brief Start with no emitter, not attached. */
    FieldSoundObject()
    {
#ifdef SO3_FIELD_1070
        unk58 = 0;
#endif
        emitter = 0;
        unk69_0 = 0;
        attached = 0;
        kind_flags |= SOUND_KIND_OBJECT;
    }

    virtual ~FieldSoundObject();

    /** @brief Attach to the object once it is active, releasing the sound when the object is gone, then update. */
    virtual void update();

    /** @brief Resume the sound and attach to the object again. */
    virtual void resume();

#ifdef SO3_FIELD_1070
    // TODO: the older Field build (1070-00) also keeps the object the sound was set up for; its use is not known yet.
    const FieldObject* unk58;
#endif
    char entry_name[0x10];
    u8 entry_name_end;
    u8 unk69_0 : 1;
    u8 attached : 1;
    u8 unk69_2_7 : 6;
    u8 unk6a[2];
};

/** Music track values that are not a music number. */
enum FieldMusicTrack
{
    FIELD_MUSIC_NONE = -1,
    FIELD_MUSIC_LOADED_FILE = -2
};

/** FieldSoundList::upload_state values. */
enum FieldSoundUploadState
{
    SOUND_UPLOAD_IDLE = 0,
    SOUND_UPLOAD_PENDING = 1,
    SOUND_UPLOAD_TRANSFERRING = 2
};

/** Size of FieldSoundList's voice request ring and its text cue list. */
enum
{
    FIELD_VOICE_REQUEST_COUNT = 8
};

/** Arguments of a 0x401E text code: a music number and a voice to read ahead. */
struct FieldTextMusicCue
{
    s16 music;
    s16 voice;
};

/** Queued voice request in FieldSoundList's ring of eight. */
struct FieldVoiceRequest
{
    FieldVoiceRequest()
    {
        queued = 0;
        playing = 0;
        voice = -1;
#ifndef SO3_FIELD_1070
        age = 0;
        pan = RESIDENT_SOUND_PAN_CENTRE;
#endif
    }

    void* emitter;
    s32 voice;
    s32 number;
    s32 voice_number;
    s32 text_length;
#ifndef SO3_FIELD_1070
    s32 pan;
    s16 age;
#endif
    s16 window;
    u8 queued : 1;
    u8 positional : 1;
    u8 playing : 1;
    u8 unk1c_3_7 : 5;
#ifdef SO3_FIELD_1070
    u8 unk17;
    void* lip_data;
    float lip_time;
#else
    u8 unk1d[3];
#endif
};

/** Retained field object list that also owns the field's music resource loader. */
class FieldSoundList : public FieldListObject, public FieldUpdateList
{
public:
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    FieldSoundList();

    /** @brief Delete the listed sounds, release the music loader and free the upload buffer. */
    virtual ~FieldSoundList();

    /**
     * @brief Report this object's default list kind.
     * @return Always 2.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete this object. */
    virtual void release();

    /**
     * @brief Apply a reverb change, switch the music, start queued voices and pace their text, upload a sound file,
     * move the music level, then update the listed sounds.
     */
    virtual void update();

    /**
     * @brief Append a sound, delaying it one tick after the last waiting sound with the same sound number.
     * @param object Object to append.
     * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
     */
    virtual void append_node(void* object, s32 kind);

    /**
     * @brief Request a music track and switch to the sound bank the track needs.
     * @param music Music number; negative values are ignored.
     * @param voice Voice to read ahead once the bank is switched; negative values are ignored.
     */
    void request_music(s32 music, s32 voice);

    /**
     * @brief Read a text's music cues and switch to the sound bank of the first valid one.
     * @param slot Resource slot of the text.
     * @param key Key of the text in the slot.
     */
    void apply_text_music_cues(s32 slot, u32 key);

    /**
     * @brief Stop the music if it's playing, then ask the music loader to remove itself and forget it.
     */
    void stop_music();

    /**
     * @brief Start loading a music track unless it's the one already loaded, replacing the current music loader.
     * @param index Music table index, below 90.
     */
    void load_music(s32 index);

    /**
     * @brief Report whether a voice request is playing or waiting.
     * @param index Request slot.
     * @return 1 while playing, 2 while waiting, otherwise 0.
     */
    s32 is_voice_active(s8 index);

    /**
     * @brief Report a voice request's playback state.
     * @param index Request slot.
     * @return The voice level state while playing, -1 for a free slot, otherwise 0.
     */
    s32 voice_state(s8 index);

    /**
     * @brief Stop and free one voice request, or all of them.
     * @param index Request slot, or -1 for all slots.
     */
    void stop_voice(s8 index);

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
    s32 queue_voice(s32 number, s32 voice_number, s32 text_length, s32 window, void* emitter, u32 positional);

    /** @brief Resume every suspended sound. */
    void resume_sounds();

    /** @brief Suspend every sound: each stops playing but stays listed. */
    void suspend_sounds();

    /**
     * @brief Report whether any listed sound has a live handle.
     * @return One when such a sound exists, otherwise zero.
     */
    s32 any_sound_playing() const;

    /**
     * @brief Stop and release every sound attached to the object with a key.
     * @param key Key of the object the sounds belong to.
     */
    void stop_sounds_with_key(s32 key);

    /** @brief Stop and release every sound. */
    void stop_sounds();

    /** @brief Resume every sound, reading each link before the call. */
    void restart_sounds();

    /** @brief Stop every sound, or suspend the ones that ask to be kept, reading each link before the call. */
    void stop_or_suspend_sounds();

    /** @brief Stop the music if it's playing, then ask the music loader to remove itself and forget it. */
    void release_music_loader()
    {
        if (music_loader)
        {
            if (music_playing)
            {
                music_playing = 0;
                music_stopped = 1;
                resident_sound_stop_music(g_sound, 0, -1);
            }

            music_loader->request_removal();
            music_loader = 0;
        }
    }

    /**
     * @brief Report whether the music loader has finished loading.
     * @return True when there is a music loader in FIELD_REQUEST_COMPLETE.
     */
    bool music_loaded()
    {
        if (!music_loader)
        {
            return false;
        }

        if (music_loader->request_state != FIELD_REQUEST_COMPLETE)
        {
            return false;
        }

        return true;
    }

    /**
     * @brief Report whether a sound file upload is in progress.
     * @return True while uploading.
     */
    bool is_uploading()
    {
        if (upload_state)
        {
            return true;
        }

        return false;
    }

#ifdef SO3_FIELD_1070
    /**
     * @brief Update the sound system and report whether it's busy, so the listed sounds have to wait.
     * @return True while a reverb change is waiting or the sound system is in state 9.
     */
    bool is_sound_busy()
    {
        if (reverb_changed)
        {
            return true;
        }

        ResidentSound* sound = g_sound;
        resident_sound_update(sound, 0);

        if (sound->state == 9)
        {
            return true;
        }

        return false;
    }

#endif
    u8 unk8c[4];
    FieldTextMusicCue cues[FIELD_VOICE_REQUEST_COUNT];
    FieldVoiceRequest requests[FIELD_VOICE_REQUEST_COUNT];
    s32 cue_count;
    s32 music;
    s32 pending_music;
    s32 previous_music;
    s32 fade_out_frames;
    s32 music_start_value;
    FieldResourceLoader* music_loader;
    u8* upload_data;
#ifdef SO3_FIELD_1070
    u8* previous_upload_data;
#endif
    float music_level;
    float music_level_rate;
    float music_level_duration;
    float music_level_target;
    float music_delay;
    s32 reverb_mode;
    s8 upload_state;
    s8 next_request;
    u8 music_switch_pending : 1;
    u8 music_stopped : 1;
    u8 fade_queued : 1;
    u8 music_playing : 1;
    u8 reverb_changed : 1;
    u8 bank_switch_pending : 1;
    u8 unk1ea_6_7 : 2;
    u8 unk1eb;
};


/** Field sound played from a named entry of the current map's scene, with vtable D_1556C0. */
class FieldSceneEntrySound : public FieldEmitterSound
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Start without the entry looked up; the sound is suspended rather than stopped. */
    FieldSceneEntrySound()
    {
        unk69_0 = 0;
        entry_found = 0;
        keep_on_stop = 1;
    }

    virtual ~FieldSceneEntrySound();

    /** @brief Look up the named entry once the map has a scene, releasing the sound when it has none, then update. */
    virtual void update();

    /** @brief Resume the sound and look up the entry again. */
    virtual void resume();

    char entry_name[0x10];
    u8 entry_name_end;
    u8 unk69_0 : 1;
    u8 entry_found : 1;
    u8 unk69_2_7 : 6;
};

/** Placed field sound created by a script command, with vtable D_155720; suspended rather than stopped. */
class FieldScriptPlacedSound : public FieldPlacedSound
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Make the sound suspend rather than stop. */
    FieldScriptPlacedSound();

    virtual ~FieldScriptPlacedSound();

    s32 owner_id;
    u8 unk274[0xC];
};

/** Placed field sound that slides along a segment to stay nearest the camera, with vtable D_1556F0. */
class FieldSegmentSound : public FieldScriptPlacedSound
{
public:
#ifdef SO3_FIELD_1070
    FieldSegmentSound() {}

#endif
    virtual ~FieldSegmentSound();

    /** @brief Move to the point of the segment nearest the camera's focus, at most 300 units from the camera. */
    virtual void update();

    FieldVec4B segment[2];
};

/**
 * @brief Find the resident save section.
 * @return The section.
 */
static inline FieldRuntimeValues* field_name_section()
{
    return (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
}

#endif
