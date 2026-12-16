#ifndef SO3_OVERLAYS_1067_00_TEXT_0020E4B0_H
#define SO3_OVERLAYS_1067_00_TEXT_0020E4B0_H

#include "types.h"
#include "overlays/lib/vector.h"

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
#endif

struct ResidentContextObject38;

/**
 * @brief Start the script's pad vibration, attaching a vibration object first if it has none.
 * @param state Field script context.
 * @param small_motor Small motor setting.
 * @param large_motor Large motor level to reach.
 * @param duration Time before the vibration ends.
 * @param ramp_duration Time to reach the large motor level, or zero to set it at once.
 */
void func_0020F110(struct ResidentContextObject38* state, u8 small_motor, u8 large_motor, float duration,
                   float ramp_duration);

/**
 * @brief Find the script's coordinate record and copy its position and condition words.
 * @param state Script owner.
 * @param offset Byte offset into the script, rounded down to a word boundary.
 * @param position Receives three coordinates converted from signed integers.
 * @param word Receives the record's first word.
 * @param packed Receives its packed condition flags.
 * @return One when a coordinate record is found, otherwise zero.
 */
s32 func_0020EF90(struct ResidentContextObject38* state, u32 offset, float* position, u32* word, u32* packed);

/**
 * @brief Return the current frame time step.
 * @param object Unused receiver.
 * @return Frame time step.
 */
float func_0020E4B0(void* object);

/**
 * @brief Return whether the current field context has a nonzero word at offset 0x50.
 * @param object Receiver or first argument; unused.
 * @return Nonzero if the context word is nonzero.
 */
s32 func_0020E4C0(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_0020E4E0(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_0020E4F0(void* object);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/1067-00/text_00212560.h"
#include "overlays/lib/character_names.h"

/** Target rectangle of a screen transition in screen pixels: x, y, width, height. */
struct FieldTransitionRect
{
    s32 bounds[4];
};

/** Partial screen transition effect with its target rectangle. */
struct FieldScreenTransition
{
    u8 unk00[0xB0];
    FieldTransitionRect rect;
    s32 depth;
    u8 unkc4[0x2C];
    u8 unkf0;
};

class FieldClass152600;

/** Display effects owned by the field object; the first is the screen transition. */
struct FieldDisplayEffects
{
    union
    {
        FieldScreenTransition* transition;
        FieldListObject* objects[8];
        FieldClass152600* transitions[8];
    };
};

class LibContainer;

class FieldClass157020;
class FieldClass157160;

/** Partial field script object exposing context callbacks and character-name lookup. */
class FieldClass1516A0 : public FieldClass151D40, public FieldCharacterNames
{
public:
    FieldClass1516A0();

    virtual ~FieldClass1516A0();

    virtual void resolve_field_object_display_position(float x, float z, float* first, float* second, s32 identifier);

    virtual void set_field_object_value(u8 event, u32 identifier, float value);

    virtual s32 queue_field_request(s32 first, s32 second, s32 third, s32 fourth, s32 identifier, u32 flag);

    virtual void clear_field_requests(s8 index, u32 release);

    virtual s32 get_field_request_progress(s8 index);

    virtual s32 get_field_request_state(s8 index);

    virtual bool has_no_pending_field_work();

    virtual void refresh_field_character_state();

    virtual void func_0020E560(s32 slot, u32 key);

    virtual s32 func_0020E4C0();

    /**
     * @brief Run the current script command through the command table.
     * @param count Argument count (unused).
     * @return The command's result, or 1 for a command number past the table.
     */
    virtual s32 func_slot0A0(u32 count);

    virtual char* get_character_name(s32 index);

    /**
     * @brief Report whether the field may run its scripts.
     * @return One when the context has a map and no flag or pending work blocks it.
     */
    virtual s32 func_00201520();

    /** @brief Advance the script context unless the field is paused or has no object list. */
    virtual void update();

    /** @brief Release the display effects and attachments, then queue the object for release. */
    virtual void func_001DD7B0();

    /**
     * @brief Skip a packet aimed at an object kind-2 lookup can't find, and mark packet mode 3, before passing it on.
     * @param offset Display offset.
     * @param packet Packet word: mode in bits 0-7, kind in bits 8-15, object key in bits 16-31.
     */
    virtual void func_0021DC60(u32 offset, u32 packet);

    FieldDisplayEffects effects;
    FieldListObject* unk5c4;
    LibContainer* unk5c8;
    LibListObject* unk5cc;
    FieldClass157020* unk5d0;
    FieldClass157160* unk5d4;
    s32 unk5d8;
    u8 unk5dc[4];
    FieldVec4A unk5e0;
    FieldVec4A unk5f0;
    float unk600;
    u8 unk604_0 : 1;
    u8 unk604_1_7 : 7;
    u8 unk605[0xB];
};
#endif

#ifdef __cplusplus
extern "C"
{
    /**
     * @brief Release the field object's Lib container.
     * @param owner Field object owning the container.
     */
    void func_001FEDF0(FieldClass1516A0* owner);

    /**
     * @brief Start a screen transition: mode 3 replaces the full-screen transition, other modes start (creating if
     *        needed) the transition in one of the eight effect slots.
     * @param object Field script context.
     * @param index Effect slot.
     * @param first Start colour.
     * @param second End colour.
     * @param mode Transition mode.
     * @param flag Flag passed to the transition.
     * @param options Bit 0 selects draw bucket 9, bit 1 draw bucket 10.
     * @param duration Transition time.
     * @param angle Transition angle.
     * @param third Third transition value.
     * @return The transition, or null when the full-screen transition failed to start.
     */
    FieldClass152600* func_0020F230(FieldClass1516A0* object, u32 index, u32 first, u32 second, s8 mode, u32 flag,
                                    u32 options, float duration, float angle, float third);

    /**
     * @brief Find the next script record of a kind, starting at a byte offset.
     * @param script Script context to search.
     * @param offset Byte offset into the script, rounded down to a word boundary.
     * @param kind Record kind to find.
     * @return The record, or null when an end or kind-6 record comes first.
     */
    const u32* func_0020EF20(FieldClass151D40* script, u32 offset, u32 kind);
}
#endif

#endif
