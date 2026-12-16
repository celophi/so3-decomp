#ifndef SO3_OVERLAYS_1067_00_FIELD_SOUNDS_H
#define SO3_OVERLAYS_1067_00_FIELD_SOUNDS_H

#include "types.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/resource_requests.h"

#ifdef __cplusplus
class FieldClass152740;
class FieldClass1557B0;
struct FieldLookupList2BF70;
struct FieldLookupNode2BF70;
struct FieldQword27A9A0;
struct FieldState27A9A0;
struct FieldState27B2A0;
struct FieldState2A550;
struct FieldState2BAF0;
struct FieldVec4A;
struct FieldVec4B;
class LibTransform;
struct ResidentContextObject58;
#else
typedef struct FieldClass152740 FieldClass152740;
typedef struct FieldClass1557B0 FieldClass1557B0;
typedef struct FieldLookupList2BF70 FieldLookupList2BF70;
typedef struct FieldLookupNode2BF70 FieldLookupNode2BF70;
typedef struct FieldQword27A9A0 FieldQword27A9A0;
typedef struct FieldState27A9A0 FieldState27A9A0;
typedef struct FieldState27B2A0 FieldState27B2A0;
typedef struct FieldState2A550 FieldState2A550;
typedef struct FieldState2BAF0 FieldState2BAF0;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
typedef struct LibTransform LibTransform;
typedef struct ResidentContextObject58 ResidentContextObject58;
#endif

/** Partial resource entry with size words, keys, a counter and flags. */
typedef struct FieldResourceListEntry
{
    FieldResourceListNode link;
    u8 unk0c[8];
    u32 unk14;
    u32 unk18;
    u32 unk1c;
    u32 unk20;
    u8 unk24[0x1C];
    s32 unk40;
    u8 unk44[5];
    u8 unk49_0 : 1;
    u8 unk49_1 : 1;
    u8 unk49_2 : 1;
    u8 unk49_3 : 1;
    u8 unk49_4_7 : 4;
} FieldResourceListEntry;

/** Resident save section holding the recent script keys and the fixed-width character names. */
typedef struct FieldNameSection
{
    u8 unk00[0xBB];
    u8 unkbb;
    u8 unkbc[0xCC];
    s32 variables[256];
    u8 bit_flags[0xC000];
    u8 event_flags[0x100];
    s16 recent_keys[20];
    char names[10][24];
    u8 unkC7A0[0x10];
    FieldVec4A unkC7B0;
    u8 unkC7C0[0x20];
    s16 unkC7E0;
    s16 unkC7E2;
    s16 unkC7E4;
    u8 unkC7E6;
} FieldNameSection;

#ifdef __cplusplus
extern "C" {

/**
 * @brief Append a file-backed resource request when a slot remains.
 * @param loader Loader owning the request array.
 * @param file_key File key used to look up the resource size.
 * @param kind Resource kind stored in the request.
 * @return Appended request, or null when the array is full.
 */
FieldResourceRequest* field_append_resource_request(FieldResourceLoader* loader, s32 file_key, u8 kind);
#endif

/**
 * @brief Store caller values, copy or clear 16 bytes, and reset two flags.
 * @param object Receiver to initialize.
 * @param value14 Word stored at offset 0x14.
 * @param value50 Word stored at offset 0x50.
 * @param data Optional 16-byte source; null clears the destination.
 * @param value18 Word stored at offset 0x18.
 * @param value28 Word stored at offset 0x28.
 * @param value2c Word stored at offset 0x2C.
 * @param value30 Word stored at offset 0x30.
 */
void func_0027A6F0(FieldState2A550* object, u32 value14, u32 value50,
                   const void* data, u32 value18, u32 value28, u32 value2c, u32 value30);

/**
 * @brief Store five words and two aligned 16-byte values.
 * @param object Receiver to update.
 * @param value14 Word stored at offset 0x14.
 * @param first First aligned value.
 * @param second Second aligned value.
 * @param value18 Word stored at offset 0x18.
 * @param value28 Word stored at offset 0x28.
 * @param value2c Word stored at offset 0x2C.
 * @param value30 Word stored at offset 0x30.
 */
void func_0027A9A0(FieldState27A9A0* object, u32 value14,
                   const FieldQword27A9A0* first, const FieldQword27A9A0* second,
                   u32 value18, u32 value28, u32 value2c, u32 value30);

/**
 * @brief Store six words in the receiver.
 * @param object Receiver to update.
 * @param value14 Word stored at offset 0x14.
 * @param value18 Word stored at offset 0x18.
 * @param value28 Word stored at offset 0x28.
 * @param value34 Word stored at offset 0x34.
 * @param value2c Word stored at offset 0x2C.
 * @param value30 Word stored at offset 0x30.
 */
void func_0027B2A0(FieldState27B2A0* object, u32 value14, u32 value18,
                   u32 value28, u32 value34, u32 value2c, u32 value30);

/**
 * @brief Update a stored word and set its change flag when needed.
 * @param object Receiver to update.
 * @param value Word to store.
 * @param force Also update when the stored word already equals value.
 */
void func_0027B390(ResidentContextObject58* object, u32 value, s32 force);

/**
 * @brief Test the state byte of the receiver's attached object.
 * @param object Field-context object to inspect.
 * @return One when the attachment exists and its byte at +0x15 is 5.
 */
s32 func_0027B710(ResidentContextObject58* object);

/**
 * @brief Store a word and mark the receiver ready.
 * @param object Receiver to update.
 * @param value Word to store.
 * @param unused Third argument; unused.
 */
void func_0027BAF0(FieldState2BAF0* object, u32 value, s32 unused);

/**
 * @brief Start loading a music track unless it's the one already loaded, replacing the current music loader.
 * @param list Sound list holding the music loader.
 * @param index Music table index, below 90.
 */
void func_0027B7D0(FieldClass1557B0* list, s32 index);

/**
 * @brief Find a list node by its stored key.
 * @param object Receiver holding the sentinel list.
 * @param key Word compared with each node's value at offset 0x14.
 * @return Matching node, or null when the list ends.
 */
FieldLookupNode2BF70* func_0027BF70(FieldLookupList2BF70* object, u32 key);

/**
 * @brief Switch to another music track, releasing the current loader unless the track is -2.
 * @param list Sound list holding the current track.
 * @param identifier New track.
 * @param first First transition value.
 * @param second Second transition value.
 * @return Zero when the track is unchanged, otherwise 1.
 */
s32 func_0027CB50(FieldClass1557B0* list, s32 identifier, s32 first, s32 second);

/**
 * @brief Apply the stored context identifier using the supplied transition value.
 * @param object Field-context object containing the identifier.
 * @param value Second transition value.
 */
void func_0027CB20(ResidentContextObject58* object, s32 value);

/** Run the shutdown hook on each object in the retained list. */
void func_0027C020(struct ResidentContextObject58* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" {

/**
 * @brief Stop the music if it's playing, then ask the music loader to remove itself and forget it.
 * @param list List holding the loader.
 */
void func_0027B740(FieldClass1557B0* list);

/**
 * @brief Request a music track and switch to the sound bank the track needs.
 * @param list List holding the music state.
 * @param music Music number; negative values are ignored.
 * @param second Second request value; negative values are ignored.
 */
void func_0027B3D0(FieldClass1557B0* list, s32 music, s32 second);

/**
 * @brief Read a text's music cues and switch to the sound bank of the first valid one.
 * @param list List receiving the cues and their count.
 * @param slot Resource slot of the text.
 * @param key Key of the text in the slot.
 */
void func_0027B4C0(FieldClass1557B0* list, s32 slot, u32 key);

/**
 * @brief Report whether a voice request is playing or waiting.
 * @param list List holding the requests.
 * @param index Request slot.
 * @return 1 while playing, 2 while waiting, otherwise 0.
 */
s32 func_0027BB00(FieldClass1557B0* list, s8 index);

/**
 * @brief Report a voice request's playback state.
 * @param list List holding the requests.
 * @param index Request slot.
 * @return The voice level state while playing, -1 for a free slot, otherwise 0.
 */
s32 func_0027BB50(FieldClass1557B0* list, s8 index);

/**
 * @brief Stop and free one voice request, or all of them.
 * @param list List holding the requests.
 * @param index Request slot, or -1 for all slots.
 */
void func_0027BC80(FieldClass1557B0* list, s8 index);

/**
 * @brief Queue a voice request in the next slot of the ring and switch to its sound bank.
 * @param list List holding the requests.
 * @param number Sound number, also the music number whose bank is needed.
 * @param second Value stored at offset 0x0C.
 * @param third Value stored at offset 0x10.
 * @param fourth Value stored at offset 0x1A.
 * @param attachment Attached object, or null.
 * @param flag Nonzero to set bit 1 of the request flags.
 * @return The request slot, or -1 when the number has no sound bank.
 */
s32 func_0027BDD0(FieldClass1557B0* list, s32 number, s32 second, s32 third, s32 fourth, void* attachment, u32 flag);
}

#endif

extern "C" s32 func_465100(FieldRuntime* runtime, u32 slot, s32 key, u8* arguments);
#ifdef __cplusplus
/**
 * Partial Field object with vtable D_155780 in main data. Its destructor
 * releases the resource handle at offset 0x24. It adds the vtable slots at
 * 0x1C, 0x20 and 0x24.
 */
class FieldClass155780 : public FieldListObject
{
public:
    /** @brief Clear the handle, state bits and word at offset 0x20, and set flag bit 0. */
    FieldClass155780()
    {
        unk24 = -1;
        unk1c = 1;
        unk4c_0 = 0;
        unk4c_1 = 0;
        unk4c_3 = 0;
        unk4c_4 = 0;
        unk4c_2 = 0;
        unk4c_5 = 0;
        unk20 = 0;
    }

    /** @brief Release the handle at offset 0x24, then destroy the object. */
    virtual ~FieldClass155780()
    {
        if (unk24 != -1 && resident_sound_is_active(g_sound, unk24))
        {
            resident_sound_stop(g_sound, unk24, 0);
            unk24 = -1;
        }
    }

    // Placeholder virtuals in their vtable order (byte offset in the name); only
    // their positions are known.
    /**
     * @brief Start the sound selected by offset 0x18 at the volume at offset 0x28.
     * @return True when a sound was started.
     */
    virtual bool func_slot1c();

    virtual void func_slot20();

    virtual void func_slot24();

    /** @brief Update the object's sound. */
    virtual void update();

    /**
     * @brief Split offset 0x18 into a sound kind and number, and find the field's data for kind other than 1.
     * @param kind Receives the kind from the top byte.
     * @param number Receives the number from the low 24 bits, then the found entry's index.
     * @param data Receives the found entry's sound data.
     * @return 1 when the sound can be played, otherwise 0.
     */
    s32 find_sound_data(s32* kind, s32* number, u8** data);

    u32 unk14;
    u32 unk18;
    u32 unk1c;
    float unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4c_0 : 1;
    u8 unk4c_1 : 1;
    u8 unk4c_2 : 1;
    u8 unk4c_3 : 1;
    u8 unk4c_4 : 1;
    u8 unk4c_5 : 1;
    u8 unk4c_6_7 : 2;
    u8 unk4d[3];
    void* unk50;
};

/** Partial Field object with vtable D_155750 in main data. */
class FieldClass155750 : public FieldClass155780
{
public:
    /** @brief Clear the object at offset 0x50 and set flag bit 2. */
    FieldClass155750()
    {
        unk50 = 0;
        unk1c |= 4;
    }

    /** @brief Call slot 0x20, then destroy the object. */
    virtual ~FieldClass155750()
    {
        func_slot20();
    }

    /** @brief Release the object at offset 0x50 and update the state bits at offset 0x4C. */
    virtual void func_slot20();

    /**
     * @brief Start the sound selected by offset 0x18 on the object at offset 0x50.
     * @return True when a sound was started.
     */
    virtual bool func_slot1c();

    u32 unk54;
};

/** Partial Field object with vtable D_152740 in main data and an embedded Lib object. */
class FieldClass152740 : public FieldClass155750
{
public:
    /** @brief Point offset 0x50 at the embedded Lib object. */
    FieldClass152740();

    virtual ~FieldClass152740();

    /** @brief Run the base handler, then point offset 0x50 at the embedded Lib object. */
    virtual void func_slot20()
    {
        FieldClass155750::func_slot20();
        unk50 = &unk60;
    }

    /** @brief Point offset 0x50 at the embedded Lib object, clear state bit 3 and set the handle to -3. */
    virtual void func_slot24();

    LibTransform unk60;
};

/** Sound object with vtable D_155690. */
class FieldClass155690 : public FieldClass155750
{
public:
    /** @brief Clear the object at offset 0x50 and the state bits, and set flag bit 1. */
    FieldClass155690()
    {
        unk50 = 0;
        unk69_0 = 0;
        unk69_1 = 0;
        unk1c |= 2;
    }

    virtual ~FieldClass155690();

    /** @brief Update the object's sound. */
    virtual void update();

    /** @brief Clear state bit 3 and the bit at offset 0x69, and set the handle to -3. */
    virtual void func_slot24();

    char unk58[0x10];
    u8 unk68;
    u8 unk69_0 : 1;
    u8 unk69_1 : 1;
    u8 unk69_2_7 : 6;
    u8 unk6a[2];
};

/** Arguments of a 0x401E text code: a music number and a second value. */
struct FieldTextMusicCue
{
    s16 music;
    s16 second;
};

/** Queued voice request in FieldClass1557B0's ring of eight. */
struct FieldVoiceRequest
{
    FieldVoiceRequest()
    {
        unk1c_0 = 0;
        unk1c_2 = 0;
        voice = -1;
        unk18 = 0;
        unk14 = 0x40;
    }

    void* attachment;
    s32 voice;
    s32 number;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s16 unk18;
    s16 unk1a;
    u8 unk1c_0 : 1;
    u8 unk1c_1 : 1;
    u8 unk1c_2 : 1;
    u8 unk1c_3_7 : 5;
    u8 unk1d[3];
};

/** Retained field object list that also owns the field's music resource loader. */
class FieldClass1557B0 : public FieldListObject, public FieldClass1502A0
{
public:
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    FieldClass1557B0();

    /** @brief Delete the listed objects, release the music loader and free the decode buffer. */
    virtual ~FieldClass1557B0();

    /**
     * @brief Report this object's default list kind.
     * @return Always 2.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete this object. */
    virtual void func_001DD7B0();

    virtual void update();

    /**
     * @brief Give the object the next order after the last listed object with the same key, then append it.
     * @param object Object to append.
     * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
     */
    virtual void append_node(void* object, s32 kind);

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
     * @brief Check the byte at offset 0x1E8.
     * @return True when it is set.
     */
    bool music_loaded()
    {
        if (!music_loader)
        {
            return false;
        }

        if (music_loader->request_state != 5)
        {
            return false;
        }

        return true;
    }

    bool test_unk1e8()
    {
        if (unk1e8)
        {
            return true;
        }

        return false;
    }

    u8 unk8c[4];
    FieldTextMusicCue cues[8];
    FieldVoiceRequest requests[8];
    s32 cue_count;
    s32 music;
    s32 unk1b8;
    s32 previous_music;
    s32 unk1c0;
    s32 unk1c4;
    FieldResourceLoader* music_loader;
    u8* unk1cc;
    float unk1d0;
    float unk1d4;
    float unk1d8;
    float unk1dc;
    float unk1e0;
    s32 unk1e4;
    s8 unk1e8;
    s8 next_request;
    u8 unk1ea_0 : 1;
    u8 music_stopped : 1;
    u8 unk1ea_2 : 1;
    u8 music_playing : 1;
    u8 unk1ea_4 : 1;
    u8 unk1ea_5 : 1;
    u8 unk1ea_6_7 : 2;
    u8 unk1eb;
};

/** Listed object view used to order objects that share a key. */
struct FieldOrderedNode1557B0
{
    u8 unk00[8];
    FieldOrderedNode1557B0* next;
    u8 unk0c[0xC];
    void* key;
    u8 unk1c[4];
    float order;
    s32 unk24;
};

/** FieldClass155750 variant with vtable D_1556C0, allocated from the Lib heap. */
class FieldClass1556C0 : public FieldClass155750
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

    /** @brief Clear the two lookup flags and set state bit 5. */
    FieldClass1556C0()
    {
        unk69_0 = 0;
        unk69_1 = 0;
        unk4c_5 = 1;
    }

    virtual ~FieldClass1556C0();

    /** @brief Look up the named entry once the scene has a model, then run the base update. */
    virtual void update();

    /** @brief Stop the sound: clear bit 3 at 0x4C, set the state to -3 and clear the lookup flag. */
    virtual void func_slot24();

    char unk58[0x10];
    u8 unk68;
    u8 unk69_0 : 1;
    u8 unk69_1 : 1;
    u8 unk69_2_7 : 6;
};

/** FieldClass152740 variant with vtable D_155720, allocated from the Lib heap. */
class FieldClass155720 : public FieldClass152740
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

    /** @brief Set state bit 5. */
    FieldClass155720();

    virtual ~FieldClass155720();

    u8 unk270[0x10];
};

/** FieldClass155720 variant with vtable D_1556F0. */
class FieldClass1556F0 : public FieldClass155720
{
public:
    virtual ~FieldClass1556F0();

    /** @brief Update the object's sound from the camera's distance to the segment at offset 0x280. */
    virtual void update();

    FieldVec4B unk280[2];
};
#endif

/**
 * @brief Find the resident save section.
 * @return The section.
 */
static inline FieldNameSection* field_name_section()
{
    return (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
}

#endif
