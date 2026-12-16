#ifndef SO3_OVERLAYS_1067_00_TEXT_002764D0_H
#define SO3_OVERLAYS_1067_00_TEXT_002764D0_H

#include "types.h"

#ifdef __cplusplus
#include "main/resident_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/object_registry.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/field_class_1553b0.h"
#ifdef __cplusplus
class FieldTimedQuadController;
class FieldClass155580;
class FieldClass156E60;
class FieldClass1557B0;
#endif

/**
 * @brief Prepare the battle overlay, archive and selected resources while in the field.
 *
 * The field context owns one 0x7D8-byte preloader and lists it with the other
 * resource loaders. Its 26 requests follow resource_plan; the first buffer
 * holds resources 0xD7E and 0xD7F for the battle transition.
 */
class FieldBattleResourcePreloader : public FieldResourcePreloader
{
public:
    /** @brief Allocate 26 request records and initialize the preload state and selection sentinels. */
    FieldBattleResourcePreloader()
    {
        FieldResourcePreloader::reset_requests();
        allocate_requests(0x1A);
        refresh_pending = 0;
        include_optional_resource = 0;
        load_kind = 2;
        start_delay = 0;
        unk7c8 = -1;
        unk7cc = -1;
        unk7d5 = -1;
    }

    /** @brief Clear the field context's pointer to this object, then destroy it. */
    virtual ~FieldBattleResourcePreloader();

    /**
     * @brief Start pending battle reads when the field state and available memory permit.
     * @param flag One to request cancellation, zero to continue loading.
     */
    virtual void update_requests(s32 flag);

    /**
     * @brief Mark the current read complete and advance to the next pending request.
     *
     * Waits for callback_ready and any field resource block to clear. A pending
     * cancellation clears the request's completion flag. A pending refresh
     * reconciles the records against the new selection before advancing.
     */
    virtual void advance_requests();

    /** @brief Rebuild the resource selection and cancel reads whose file keys changed. */
    void rebuild_requests();

    /**
     * @brief Reconcile request records with the supplied resource plan.
     * @param source Plan whose file keys replace the current selection.
     */
    void reconcile_requests(LibClass3F5B80* source);

    /**
     * @brief Store the resource selection and rebuild its requests.
     * @param id Setting stored at offset 0x7C8.
     * @param area Setting stored at offset 0x7CC.
     * @param kind Setting stored at offset 0x7D4.
     * @param mode Setting stored at offset 0x7D5.
     * @param flag Whether to include the optional resource in slot 2.
     */
    void set_resource_selection(s32 id, s32 area, u8 kind, s8 mode, bool flag);

    /**
     * @brief Read the setting stored at offset 0x7C8.
     * @return Selected id.
     */
    s32 selected_id()
    {
        return unk7c8;
    }

    /**
     * @brief Read the setting stored at offset 0x7CC.
     * @return Selected level.
     */
    s32 selected_level()
    {
        return unk7cc;
    }

    LibClass3F5B80 resource_plan;
    s32 unk7c8;
    s32 unk7cc;
    s32 start_delay;
    u8 unk7d4;
    s8 unk7d5;
    u8 refresh_pending : 1;
    bool include_optional_resource : 1;
    u8 unk7d6_2_7 : 6;
};
#endif

typedef struct FieldFlaggedListObject FieldFlaggedListObject;
typedef struct FieldFloatState28F00 FieldFloatState28F00;
typedef struct FieldEntryOwner293F0 FieldEntryOwner293F0;
typedef struct FieldLookupNode2BF70 FieldLookupNode2BF70;
typedef struct FieldLookupList2BF70 FieldLookupList2BF70;
typedef struct FieldFlagState271B0 FieldFlagState271B0;
typedef struct FieldPartyState276F0 FieldPartyState276F0;
typedef struct FieldState2BAF0 FieldState2BAF0;
typedef struct FieldQword27A9A0 FieldQword27A9A0;
typedef struct FieldState27A9A0 FieldState27A9A0;
typedef struct FieldSource2A550 FieldSource2A550;
typedef struct FieldState2A550 FieldState2A550;
typedef struct FieldState27B2A0 FieldState27B2A0;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Copy the signed field-context byte into the receiver.
 * @param object Receiver to update.
 * @return Always 1.
 */
s32 func_00276BE0(FieldFlagState271B0* object);

/**
 * @brief Set the first flag on the object attached to the field context.
 * @param object Callback receiver; unused.
 * @return Always 1.
 */
s32 func_00276DF0(void* object);

/**
 * @brief Create a FieldClass15BBB0 in the renderer's list and reset the script's scale.
 * @param object Script state.
 * @return Always 1.
 */
s32 func_00276E20(FieldFlagState271B0* object);

/**
 * @brief Update bit 1 of the receiver's flag byte from its stored word.
 * @param object Receiver to update.
 * @return Always 1.
 */
s32 func_002771B0(FieldFlagState271B0* object);

/**
 * @brief Set every bit flag in the two preset ranges.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_002771E0(void* object);

/**
 * @brief Set the resident flag from the low bit of the receiver's word.
 * @param object Receiver supplying the word.
 * @return Always 1.
 */
s32 func_00277610(FieldFlagState271B0* object);

/**
 * @brief Set the selected actor's bit 3 at 0x4A5 from the first variable and set bit 4.
 * @param object Script state.
 * @return One, or zero with the wait value set when the actor has no model.
 */
s32 func_002779C0(FieldFlagState271B0* object);

/**
 * @brief Set a float immediately or start a timed change toward it.
 * @param object Receiver with current and target float values.
 * @param target Value to store or move toward.
 * @param duration Time divisor; zero stores the value immediately.
 */
void func_00278F00(FieldFloatState28F00* object, float target, float duration);

/**
 * @brief Follow a list node with an attached transform offset by the data, or release the transform.
 * @param actor Actor to update.
 * @param node List node to follow, or null to release the attached transform.
 * @param data Sixteen-byte offset, also kept in the actor.
 * @return Zero when the actor has no target for a new transform, otherwise 1.
 */
s32 func_00278D90(FieldClass155580* actor, FieldFlaggedListObject* node, const void* data);

/**
 * @brief Clear bit 0 in inactive entries of a 26-entry array.
 * @param object Receiver holding the entry array.
 */
void func_002793F0(FieldEntryOwner293F0* object);

/**
 * @brief Store caller values, copy or clear 16 bytes, and reset two flags.
 * @param object Receiver to initialize.
 * @param value14 Word stored at offset 0x14.
 * @param source Source for the word stored at offset 0x54.
 * @param data Optional 16-byte source; null clears the destination.
 * @param value18 Word stored at offset 0x18.
 * @param value28 Word stored at offset 0x28.
 * @param value2c Word stored at offset 0x2C.
 * @param value30 Word stored at offset 0x30.
 */
void func_0027A550(FieldState2A550* object, u32 value14, const FieldSource2A550* source,
                   const void* data, u32 value18, u32 value28, u32 value2c, u32 value30);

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
 * @brief Mark every listed object whose key matches.
 * @param object Object table.
 * @param key Key to match.
 */
void func_0027B640(ResidentContextObject58* object, s32 key);

/**
 * @brief Update the selected entry with four caller values.
 * @param context Resident entry collection.
 * @param id Selected entry identifier.
 * @param first First value to store.
 * @param mode Mode value to store.
 * @param second Second value to store.
 * @param third Third value to store.
 */
void func_0027C0D0(void* context, s32 id, u32 first, u32 mode, u32 second, u32 third);

/**
 * @brief Update the selected entry with one caller value.
 * @param context Resident entry collection.
 * @param id Selected entry identifier.
 * @param extra Additional caller value.
 */
void func_0027C130(void* context, s32 id, u32 extra);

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
 * @brief Collect the ids of the party's present characters.
 * @param object Script state receiving the ids and their count.
 * @return Always 1.
 */
s32 func_002776F0(FieldPartyState276F0* object);

/**
 * @brief Create a FieldClass155610 and add it to the context's object list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277CB0(void* object);

/**
 * @brief Create a FieldClass15BA30 and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277110(void* object);

/**
 * @brief Create a FieldClass15BA10 and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277160(void* object);

/**
 * @brief Create a FieldClass15B1D0 and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_002775C0(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00277320(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00277630(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00277640(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00277CA0(void* object);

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

/**
 * @brief Start moving the receiver's level at offset 0x1D0 toward a target.
 * @param object Field-context object holding the level.
 * @param target Level to reach.
 * @param duration Requested duration; raised to at least one, and lengthened when the rate would pass 2000.
 */
void func_0027C180(ResidentContextObject58* object, float target, float duration);

#ifdef __cplusplus
}

/** Partial FieldClass1553B0 object with vtable D_155610 in main data. */
class FieldClass155610 : public FieldClass1553B0
{
public:
    /** @brief Create the timed quad controller and add it to the context's object list. */
    FieldClass155610();

    virtual ~FieldClass155610();

    /** @brief Update the controller. */
    virtual void update();

    FieldTimedQuadController* unk20;
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

struct ResidentContextObject58;

/** Run the shutdown hook on each object in the retained list. */
void func_0027C020(struct ResidentContextObject58* object);

struct FieldList27B5F0;

/**
 * @brief Test whether any listed node has a non-negative word at offset 0x24.
 * @param object Owner of the list.
 * @return One when such a node exists, otherwise zero.
 */
s32 func_0027B5F0(const struct FieldList27B5F0* object);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/text_001E1590.h"
#include "overlays/1067-00/field_list.h"
#include "main/sound.h"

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

#ifdef __cplusplus
class FieldClass152430;

/**
 * @brief Restore the actor's saved transform parts selected by the mask.
 * @param actor Actor to restore.
 * @param mask Bits selecting the parts to restore.
 */
extern "C" void func_00278B70(FieldClass152430* actor, u8 mask);

class FieldClass152740;

/**
 * @brief Place the sound object's transform and store its operand words.
 * @param object Sound object to initialize.
 * @param value14 Word stored at offset 0x14.
 * @param position Position passed to the embedded transform.
 * @param value18 Word stored at offset 0x18.
 * @param value28 Word stored at offset 0x28.
 * @param value2c Word stored at offset 0x2C.
 * @param value30 Word stored at offset 0x30.
 */
extern "C" void func_0027A9D0(FieldClass152740* object, u32 value14, const FieldVec4A* position, u32 value18,
                              u32 value28, u32 value2c, u32 value30);

class FieldClass1516A0;

/**
 * @brief Fill the static field script command handler tables.
 * @param script Script context being constructed.
 */
extern "C" void func_002764D0(FieldClass1516A0* script);
#endif

#ifdef __cplusplus
#include "overlays/1067-00/field_class_155780.h"

/** Field list object with a 50-tick delay, with vtable D_155540 in main data. */
class FieldClass155540 : public FieldListObject
{
public:
    /** @brief Start with a 50-tick delay, the flag clear and nothing attached. */
    FieldClass155540()
    {
        unk18 = 50.0f;
        unk1d_0 = 0;
        unk14 = 0;
    }

    virtual ~FieldClass155540();

    /**
     * @brief Report the list this object joins by default.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Count down the delay and run the attached action. */
    virtual void update();

    FieldClass156E60* unk14;
    float unk18;
    u8 unk1c;
    u8 unk1d_0 : 1;
    u8 unk1d_1_7 : 7;
};

/**
 * @brief Start a timed field transition, optionally with an effect object and a rumble.
 * @param object Transition object to start.
 * @param effect Nonzero to add the effect object and rumble the pad.
 * @param position Effect position.
 * @param direction Effect direction.
 * @param delay Transition time in ticks.
 * @return Zero when a transition is already running, otherwise 1.
 */
extern "C" s32 func_00278760(FieldClass155540* object, s32 effect, const FieldVec4A* position, const FieldVec4A* direction,
                             float delay);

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

#endif
