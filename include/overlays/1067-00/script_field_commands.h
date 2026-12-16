#ifndef SO3_OVERLAYS_1067_00_SCRIPT_FIELD_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_FIELD_COMMANDS_H

#include "types.h"
#include "overlays/lib/fade_label.h"
#include "overlays/lib/scene.h"
#include "overlays/1067-00/object_slots.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/text_transform.h"

#ifdef __cplusplus
struct FieldCallbackObject;
struct FieldCallbackState;
struct FieldCbOwner;
class FieldClass150A20;
class FieldClass150C10;
class FieldClass150EB0;
class FieldClass150F90;
class FieldClass151620;
class FieldClass151640;
class FieldClass1516A0;
class FieldClass151D40;
class FieldClass152410;
class FieldClass152430;
class FieldClass1530A0;
class FieldClass153CD0;
class FieldClass155540;
struct FieldContext26FF70;
struct FieldFlagScriptCursor;
struct FieldItemOwner;
struct FieldLateCommandStream;
struct FieldLateDeleting;
struct FieldLateFloatArgs;
struct FieldLateLarge;
struct FieldLatePointer40;
struct FieldLateRecords;
struct FieldMotionAngle;
struct FieldMotionRange;
struct FieldObject224E50;
struct FieldObject228E0;
struct FieldOwner24E860;
struct FieldResourceList14;
struct FieldRoot26FF70;
struct FieldScriptCursorF14;
struct FieldScriptCursorU16;
struct FieldScriptCursorU32;
struct FieldShapeOwner18;
struct FieldState270EE0;
struct FieldVec4A;
struct FieldVec4B;
class LibAnimation;
class LibClass173180;
class LibClass1734D0;
class LibLightList;
class LibListObject;
class LibScene;
struct ResidentContext;
struct ResidentContext08;
struct ResidentContextObject38;
struct ResidentContextObject58;
#else
typedef struct FieldCallbackObject FieldCallbackObject;
typedef struct FieldClass150A20 FieldClass150A20;
typedef struct FieldClass150C10 FieldClass150C10;
typedef struct FieldClass150EB0 FieldClass150EB0;
typedef struct FieldClass150F90 FieldClass150F90;
typedef struct FieldClass151620 FieldClass151620;
typedef struct FieldClass151640 FieldClass151640;
typedef struct FieldClass1516A0 FieldClass1516A0;
typedef struct FieldClass151D40 FieldClass151D40;
typedef struct FieldClass152410 FieldClass152410;
typedef struct FieldClass152430 FieldClass152430;
typedef struct FieldClass1530A0 FieldClass1530A0;
typedef struct FieldClass153CD0 FieldClass153CD0;
typedef struct FieldClass155540 FieldClass155540;
typedef struct FieldFlagScriptCursor FieldFlagScriptCursor;
typedef struct FieldItemOwner FieldItemOwner;
typedef struct FieldLateCommandStream FieldLateCommandStream;
typedef struct FieldLateDeleting FieldLateDeleting;
typedef struct FieldLateFloatArgs FieldLateFloatArgs;
typedef struct FieldLateLarge FieldLateLarge;
typedef struct FieldLatePointer40 FieldLatePointer40;
typedef struct FieldLateRecords FieldLateRecords;
typedef struct FieldMotionAngle FieldMotionAngle;
typedef struct FieldMotionRange FieldMotionRange;
typedef struct FieldObject224E50 FieldObject224E50;
typedef struct FieldObject228E0 FieldObject228E0;
typedef struct FieldOwner24E860 FieldOwner24E860;
typedef struct FieldResourceList14 FieldResourceList14;
typedef struct FieldRoot26FF70 FieldRoot26FF70;
typedef struct FieldScriptCursorF14 FieldScriptCursorF14;
typedef struct FieldScriptCursorU16 FieldScriptCursorU16;
typedef struct FieldScriptCursorU32 FieldScriptCursorU32;
typedef struct FieldShapeOwner18 FieldShapeOwner18;
typedef struct FieldState270EE0 FieldState270EE0;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
typedef struct LibAnimation LibAnimation;
typedef struct LibClass173180 LibClass173180;
typedef struct LibClass1734D0 LibClass1734D0;
typedef struct LibLightList LibLightList;
typedef struct LibListObject LibListObject;
typedef struct LibScene LibScene;
typedef struct ResidentContext ResidentContext;
typedef struct ResidentContext08 ResidentContext08;
typedef struct ResidentContextObject38 ResidentContextObject38;
typedef struct ResidentContextObject58 ResidentContextObject58;
#endif

#ifndef __cplusplus
typedef struct FieldFadeState289EF0 FieldFadeState289EF0;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** Partial target containing two signed bytes at offsets 8 and 9. */
typedef struct FieldPairAt08
{
    u8 unk00[8];
    s8 unk08;
    s8 unk09;
} FieldPairAt08;
#ifdef __cplusplus
}
#endif

/** Partial context containing its animation manager. */
typedef struct FieldContext26FF70
{
    u8 unk00[0x8C];
    struct LibAnimation* unk8c;
} FieldContext26FF70;
#ifdef __cplusplus

/** Partial keyed field animation state driven by fades. */
typedef struct FieldFadeState289EF0
{
    u8 unk00[0x20];
    FieldVec4B unk20;
    FieldVec4B unk30;
    FieldVec4B unk40;
    FieldVec4B unk50;
    FieldVec4B unk60;
    LibMatrix44Value unk70;
    FieldClass152430* actor;
    LibAnimation* animation;
    LibEntryManager* entries;
    u32 unkbc;
    void* unkc0;
    void* unkc4;
    void* unkc8;
    u32 unkcc;
    LibClass173180* channel;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    float unke0;
    u16 key;
    s8 unke6;
    u8 unke7_0 : 1;
    u8 unke7_1 : 1;
    u8 unke7_2_7 : 6;
    float unke8;
    char name[0x11];
    s8 state;
} FieldFadeState289EF0;
#endif

/** Partial 0x70-byte look-at helper an actor keeps at offset 0x588. */
typedef struct FieldLookAt588
{
    u8 unk00[0x10];
    FieldVec4B unk10;
    FieldVec4B unk20;
    FieldVec4B unk30;
    FieldClass150F90* unk40;
    FieldClass150EB0* actor;
    class FieldClass15B270* head;
    class FieldClass15B270* spine;
    float unk50;
    s32 index;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    u8 mode;
    u8 flags;
    u8 unk6e_0 : 1;
    u8 unk6e_1 : 1;
    u8 unk6e_2 : 1;
    u8 unk6e_3_7 : 5;
    u8 unk6f;
} FieldLookAt588;

/** Partial state for a delayed, time-limited scalar update. */
typedef struct FieldTimedValueState
{
    float delay_remaining;
    float update_remaining;
    float value_step;
    u8 updating : 1;
    u8 unk0C_1_7 : 7;
} FieldTimedValueState;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Create the FieldClass1504F0 instance and insert it into g_update_list.
 *
 * When flag is set and bit 3 of the field context byte at offset 0xDE is clear,
 * the bit is written clear and nothing is created. Nothing is created while an
 * instance exists.
 * @param flag Stored in flag bit 2 at offset 0x4D of the new object.
 * @return 1 when an object was created and inserted, otherwise 0.
 */
s32 func_001E95B0(s32 flag);

/**
 * @brief Store the low bit of the current script word in the resident flag byte.
 * @param cursor Script cursor pointing to the current word.
 * @return Always one.
 */
s32 func_001FA2B0(FieldScriptCursorU32* cursor);

/**
 * @brief Find and process indexed objects matching the next operand.
 * @param stream Operand stream.
 * @return One.
 */
s32 func_001FA2D0(FieldLateCommandStream* stream);

/**
 * @brief Pass the current script word to the target in the resident context.
 * @param cursor Script cursor pointing to the current word.
 * @return Always one.
 */
s32 func_001FAB10(FieldScriptCursorU32* cursor);

/**
 * @brief Pass the receiver to the release helper.
 * @param object Receiver to release.
 */
void func_001FC370(void* object);

/**
 * @brief Run two helpers on a receiver and another object.
 * @param object Receiver.
 * @param other Other object.
 */
void func_001FC390(void* object, void* other);

/**
 * @brief Link the receiver to a target and clear its former link.
 * @param object Receiver to link.
 * @param target Target object.
 */
void func_001FC3D0(FieldLatePointer40* object, FieldLatePointer40* target);

/**
 * @brief Store two nonnegative script values in resident context bytes.
 * @param cursor Script cursor containing two values.
 * @return Always one.
 */
s32 func_001FB8C0(FieldScriptCursorS32* cursor);

/**
 * @brief Invoke the resident helper when cursor flag bit 0 is set.
 * @param cursor Flagged script cursor pointing to the current word.
 * @return Always one.
 */
s32 func_001FB9D0(FieldFlagScriptCursor* cursor);

/**
 * @brief Set up a field update callback.
 * @param callback Callback to set up.
 * @param kind Callback kind.
 * @param position Centre position.
 * @param range Range.
 * @param angle Angle in radians.
 * @param mode Mode bits.
 * @param extra Extra argument words, or null.
 * @param flag Context flag 2 at offset 0xDD.
 */
void func_001FC400(FieldClass150C10* callback, s32 kind, const FieldVec4B* position, float range, float angle, u32 mode,
                   const void* extra, u32 flag);

/**
 * @brief Clear the receiver's held object state, detach it, and queue it.
 * @param object Receiver to clear and queue.
 */
void func_001FC980(FieldHeldObject20* object);

/**
 * @brief Reset two vectors and related receiver state.
 * @param object Receiver to reset.
 */
void func_001FC900(FieldLateLarge* object);

/**
 * @brief Reset request slots, counts, and auxiliary-file settings.
 * Existing buffer addresses are cleared without freeing their storage.
 * @param object Context loader view containing the allocated request slots.
 */
void field_reset_context_resource_requests(FieldLateRecords* object);

/**
 * @brief Set the cursor's float state to one when a context entry is active.
 * @param cursor Script cursor containing the float state and entry key.
 * @return Zero when active, otherwise one.
 */
s32 func_001FCC20(FieldScriptCursorF14* cursor);

/**
 * @brief Pass the current script word to the optional resident target.
 * @param cursor Script cursor pointing to the current word.
 * @return Always one.
 */
s32 func_001FCBD0(FieldScriptCursorU32* cursor);

/**
 * @brief Pass two script words to the resident context and advance one word.
 * @param cursor Script cursor to read and advance.
 * @return Always one.
 */
s32 func_001FCC80(FieldScriptCursorU32* cursor);

/**
 * @brief Pass the current script halfword to the resident context.
 * @param cursor Script cursor pointing to the halfword.
 * @return Always one.
 */
s32 func_001FCD20(FieldScriptCursorU16* cursor);

/**
 * @brief Find and process the receiver's selected object.
 * @param object Receiver to query.
 * @return One.
 */
s32 func_001FD340(void* object);

/**
 * @brief Decode up to four float arguments and pass them to the helper.
 * @param object Argument stream.
 * @param count Number of arguments.
 * @return One.
 */
s32 func_001FD390(FieldLateFloatArgs* object, u32 count);

/**
 * @brief Run cleanup helpers and invoke the receiver's first virtual method.
 * @param object Receiver to clean up.
 */
void func_001FD780(FieldLateDeleting* object);

/**
 * @brief Return the fixed value four.
 * @return Four.
 */
s32 func_001FD950(void);

/**
 * @brief Return the fixed value four.
 * @return Four.
 */
s32 func_001FDA50(void);

/**
 * @brief Test the selected object and update the completion float.
 * @param object Receiver and argument cursor.
 * @param has_index Whether to read an index operand.
 * @return Zero when the selected object succeeds, otherwise one.
 */
s32 func_001FE950(u8* object, s32 has_index);

/**
 * @brief Move the camera to the next two script words, at an optional speed.
 * @param object Receiver containing the script argument pointer and wait time.
 * @param count Argument count; a third argument replaces the default speed of 20.
 * @return Always 1.
 */
s32 func_001FE270(FieldScriptCursorU32* object, u32 count);

/**
 * @brief Set the field time scale from the current script float and reapply the time step.
 * @param object Receiver containing the current script argument pointer.
 * @return Always 1.
 */
s32 func_001FE320(FieldScriptCursorF32* object);

/**
 * @brief Set the camera's first flag bit from the current script word.
 * @param object Receiver containing the current script word pointer.
 * @return Always 1.
 */
s32 func_001FE360(FieldScriptCursorU32* object);

/**
 * @brief Set the display blend alpha from the current script float.
 * @param object Receiver containing the current script argument pointer.
 * @return Always 1.
 */
s32 func_001FE2F0(FieldScriptCursorF32* object);

/**
 * @brief Set field-context bit 5 from the current script word.
 * @param object Receiver containing the current script word pointer.
 * @return Always 1.
 */
s32 func_001FE230(FieldScriptCursorU32* object);

/**
 * @brief Set field-context bit 4 when the current script word has a clear low bit.
 * @param object Receiver containing the current script word pointer.
 * @return Always 1.
 */
s32 func_001FDC90(FieldScriptCursorU32* object);

/**
 * @brief Store the current two script words at offsets 0x40 and 0x3C of the context object.
 * @param object Receiver containing the current script word pointer.
 * @return Always 1.
 */
s32 func_001FDCD0(FieldScriptCursorU32* object);

/**
 * @brief Store the current two script words at offsets 0x38 and 0x34 of the context object.
 * @param object Receiver containing the current script word pointer.
 * @return Always 1.
 */
s32 func_001FDD00(FieldScriptCursorU32* object);

/**
 * @brief Clear bit 0x40 in the word at offset 0x204.
 * @param object Receiver to update.
 */
void func_001FECE0(u8* object);

/**
 * @brief Copy the byte at offset 0xA8 to offset 0x60.
 * @param object Receiver to update.
 */
void func_001FF110(u8* object);

/**
 * @brief Destroy the listed objects, keeping the ones flagged to stay when asked to.
 * @param list Resource list to walk.
 * @param keep_flagged Nonzero keeps the objects with the stay flag.
 */
void func_00201FF0(FieldResourceList14* list, s32 keep_flagged);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" {

    /**
     * @brief Set or clear bit 12 of the flags of every unused mode-one item.
     * @param object Owner of the item table.
     * @param enabled True to set the bit, false to clear it.
     */
    void func_00203E20(FieldItemOwner* object, bool enabled);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Append attachments for descriptors with animation channels.
 * @param object Attachment list owner.
 * @param manager Animation manager.
 * @param shape First descriptor in the terminated array.
 * @return Last attachment created, or null.
 */
struct FieldClass151570* func_0020D5E0(struct FieldClass151640* object, struct LibAnimation* manager, struct FieldShapeOwner18* shape);

/**
 * @brief Forward the callback when the receiver is active.
 * @param object Callback receiver.
 * @param context Context passed to the callback.
 * @param enabled Value converted to a boolean for the callback.
 */
void func_0020BDD0(FieldCallbackState* object, void* context, u32 enabled);

/**
 * @brief Find a list entry with the requested kind.
 * @param object List owner.
 * @param kind Kind to search for.
 * @return One if found, otherwise zero.
 */
s32 func_0020CB20(FieldCbOwner* object, u16 kind);

/**
 * @brief Set a range target and its change rate.
 *
 * A zero target is replaced by the xyz distance from the receiver's position
 * to the vector at offset 0x260 of the field context's object at offset 0x14.
 * A zero duration copies the target to the start; otherwise the step is the
 * start-to-target change per unit of duration and flag 0x100 is set.
 * @param object Range receiver.
 * @param target New target value, or zero to measure it.
 * @param duration Duration used for the rate, or zero for an immediate change.
 */
void func_002098C0(FieldMotionRange* object, float target, float duration);

/**
 * @brief Set an angular target and its change rate.
 * @param object Motion receiver.
 * @param target Target angle.
 * @param duration Transition duration.
 */
void func_00209CF0(FieldMotionAngle* object, float target, float duration);

/**
 * @brief Append the shape entry and bind an optional animation attachment.
 * @param object Shape list owner.
 * @param entry Entry to append.
 * @return Created attachment, or null.
 */
struct FieldClass151570* func_0020E0D0(struct FieldClass151640* object, struct FieldClass151620* entry);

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
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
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
}

/**
 * @brief Find the script's attached object with a key.
 * @param script Script context whose object list is searched.
 * @param key Key stored in the object.
 * @return The object, or null when none has the key.
 */
extern "C" FieldClass1507A0* func_00217A90(FieldClass151D40* script, s32 key);
#endif
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Pop a float and two words from the receiver's script stack.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 0.
 */
s32 func_0021DE70(FieldScriptObject151D40* object, u32 count);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Set the camera's depth range and fill the screen bounds for the display unless they are locked; a zero depth
 * resets the range instead.
 * @param owner Camera controller.
 * @param name Name of the scene camera to set, or null for the controller's own camera.
 * @param near_depth Near depth.
 * @param far_depth Far depth.
 */
void func_00225150(FieldClass152410* owner, const char* name, float near_depth, float far_depth);

/**
 * @brief Reset the camera's depth range to 40 to 1000000 and clear the name, filling the screen bounds for the
 * display unless they are locked.
 * @param owner Camera controller.
 */
void func_00225420(FieldClass152410* owner);
}

#endif
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set state from the current resident table record.
 * @param object Receiver whose state byte is updated.
 */
void func_002228E0(FieldObject228E0* object);

/**
 * @brief Copy two signed bytes to a target when it exists.
 * @param owner Calling object; unused here.
 * @param target Target containing the byte pair.
 * @param first First byte.
 * @param second Second byte.
 */
void func_0024A8A0(void* owner, FieldPairAt08* target, s8 first, s8 second);

/**
 * @brief Delete the target's owned child, then store a word at offset 0x1210.
 * @param owner Target receiver.
 * @param value Word to store.
 */
void func_0024E860(FieldOwner24E860* owner, u32 value);

/**
 * @brief Release the target's container and effect handle and set its state to five.
 * @param owner Target receiver.
 */
void func_0024E7C0(FieldOwner24E860* owner);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
    void func_00254230(void* object, s32 first, s32 second, float third);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Start a field transition: create a context resource loader for a resource and queue it.
 * @param manager Field manager whose transition flag and timer are set.
 * @param value Resource index.
 * @param option_a Nonzero makes the manager the loader's completion callback.
 * @param policy Auxiliary-file policy.
 * @return The new loader, or null when it could not be created.
 */
void* func_00258C90(struct ResidentContext08* manager, u32 value, u32 option_a, u8 policy);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" {

/**
 * @brief Set the target position, or start moving towards it over a duration.
 * @param loader Loader holding the position.
 * @param duration Time to reach the target; zero jumps there.
 * @param target Target position.
 */
void func_00258680(FieldClass153CD0* loader, float duration, const FieldVec4B* target);

/**
 * @brief Release or hand over the loader's attached resource buffers.
 * @param loader Loader to update.
 * @param option_a First option word.
 * @param option_b Second option word.
 */
void func_00258860(FieldClass153CD0* loader, s32 option_a, s32 option_b);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Store the flags and update flag bit 1.
 * @param object Receiver to update.
 * @param flags Value to store and test.
 */
void func_00270EB0(FieldState270EE0* object, u32 flags);

/**
 * @brief Test flag bit 0 of the first context entry with the supplied key.
 * @param context Context containing entries.
 * @param key Entry key.
 * @return Flag bit 0, or zero when no entry has the key.
 */
s32 field_context_test_entry_flag(void* context, u32 key);

/**
 * @brief Reset the first entry with the supplied key and apply an integer value.
 * @param context Context containing entries.
 * @param key Entry key.
 * @param value Signed integer converted to float by the entry update.
 */
void field_context_apply_entry_value(void* context, u32 key, s32 value);

/**
 * @brief Find a context entry by halfword key and process it.
 * @param context Context containing entries.
 * @param key Halfword entry key.
 */
void func_0026FF10(void* context, u16 key);

/**
 * @brief Set the colour modulation of every renderable entry, then remember it.
 * @param root Object owning the renderable entries.
 * @param color Colour modulation.
 */
void func_00270100(FieldRoot26FF70* root, const struct LibVector4* color);

/**
 * @brief Find the keyed state list element with the given 16-character name.
 * @param object List owner.
 * @param name Name to look for.
 * @return The element, or null.
 */
void* func_0026F800(struct FieldKeyedStateOwner26F870* object, const char* name);

/**
 * @brief Start moving the receiver's level at offset 0x1D0 toward a target.
 * @param object Field-context object holding the level.
 * @param target Level to reach.
 * @param duration Requested duration; raised to at least one, and lengthened when the rate would pass 2000.
 */
void func_0027C180(ResidentContextObject58* object, float target, float duration);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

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
#endif
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Clear the state's key and start fading it out, or stop it at once when the time is zero.
 * @param object State to update.
 * @param value Word stored at offset 0xD8.
 * @param time Fade time; zero stops the state at once.
 */
void func_00289EF0(FieldFadeState289EF0* object, s32 value, float time);

/**
 * @brief Clear the state's key and stop it, or start fading it in over the given time.
 * @param object State to update.
 * @param value Word stored at offset 0xD4.
 * @param time Fade time; zero stops the state.
 */
void func_00289FB0(FieldFadeState289EF0* object, s32 value, float time);

/**
 * @brief Apply a packed mode, flags, and three floats to the look-at helper.
 * @param look Look-at helper to update.
 * @param index Selected index, or -1.
 * @param mode Mode byte.
 * @param flags Flag byte.
 * @param x First float.
 * @param y Second float.
 * @param z Third float.
 */
void func_0028F5B0(FieldLookAt588* look, s32 index, u8 mode, u8 flags, float x, float y, float z);

/**
 * @brief Release the current update callback and retain its replacement.
 * @param context Field context owning the callback.
 * @param callback Replacement callback, or null.
 */
void field_set_update_callback(struct ResidentContext* context, struct FieldClass150C10* callback);

/**
 * @brief Recalculate the scaled field increments and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment; ordered values at or below zero retain the current one.
 */
void field_update_time_step(struct ResidentContext* context, float step);
#ifdef __cplusplus
/**
 * @brief Update a scalar after a delay and report when its update timer expires.
 * @param state Timers, increment, and active-update flag.
 * @param value Scalar receiving the saved increment on each active call.
 * @return True when the active-update timer has expired.
 */
bool field_update_timed_value(FieldTimedValueState* state, float* value);

/**
 * @brief Mark the first slot containing an object for deferred release.
 *
 * Marking a slot does not detach or release its object.
 * @param owner Slot owner.
 * @param object Object to mark.
 */
void field_request_object_slot_removal(FieldObjectSlotOwner* owner, LibListObject* object);

/**
 * @brief Store and register an object in the first vacant slot.
 *
 * A full owner leaves the object with the caller.
 * @param owner Slot owner.
 * @param object Object to store and register.
 * @return True if a vacant slot was found; false when all slots are occupied.
 */
bool field_add_object_slot(FieldObjectSlotOwner* owner, LibListObject* object);

}
#endif

#ifdef __cplusplus

extern "C" {

    /**
     * @brief Set display alpha blending, creating or removing its update node as needed.
     *
     * Zero detaches the node and queues its removal. The display blend flag and
     * alpha reset when the queued node is destroyed.
     * @param context Field context retaining the blend node.
     * @param alpha Nonzero alpha enables blending; zero requests removal.
     */
    void field_set_display_blend(ResidentContext* context, float alpha);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Create the node's occluder and remember its placement.
 * @param node Node receiving the occluder.
 * @param id Value stored at offset 0x44.
 * @param translation Occluder position.
 * @param orientation Occluder rotation quaternion.
 * @param half_width Half the occluder's width.
 * @param half_depth Half the occluder's depth.
 * @param flag Value for the occluder's flag byte.
 */
void func_002D47F0(FieldClass150A20* node, s32 id, const LibVector4* translation, const LibVector4* orientation,
                   float half_width, float half_depth, u8 flag);

/**
 * @brief Detach and release every node with the given id.
 * @param list Sentinel node of the list.
 * @param id Id to remove.
 */
void func_002D4AA0(FieldClass150A20* list, s32 id);

/**
 * @brief Detach and dispose of the attached object, then clear the pointer.
 * @param object Receiver with the attached object at offset 0x40.
 */
void func_002D47A0(void* object);
#ifdef __cplusplus
}
#endif

extern "C" u8 D_001B6518;
#ifdef __cplusplus

/** Scene-resource loader with allocation and release through the Lib heap. */
class FieldHeapSceneResourceLoader : public FieldSceneResourceLoader
{
public:
    FieldHeapSceneResourceLoader();

    virtual ~FieldHeapSceneResourceLoader();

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
};

/** Partial 0x70-byte FieldClass1507A0 object with key 0x39 and vtable D_150BF0 in main data. */
class FieldClass150BF0 : public FieldClass1507A0
{
public:
    /** @brief Use key 0x39 and copy the ambient colour and the field object's colour. */
    inline FieldClass150BF0();

    virtual ~FieldClass150BF0();

    /** @brief Detach the object and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Blend the ambient colour and the field object's colour toward their targets. */
    virtual void update();

    u8 unk1c[4];
    FieldVec4B unk20;
    FieldVec4B unk30;
    FieldVec4B unk40;
    FieldVec4B unk50;
    float unk60;
    float unk64;
    u8 unk68[8];
};

/** Partial update and release interface of the native field callback at vtable 0x150C10. */
class FieldClass150C10 : public FieldClass1DD400
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /** @brief Start with no target and every flag clear. */
    FieldClass150C10()
    {
        unk3c = 0;
        unk48 = 0;
        unk49_0 = 0;
        unk49_1 = 0;
        unk49_2 = 0;
    }

    /** @brief Advance the field callback. */
    virtual void func_001FC020();

    /** @brief Release the callback. */
    virtual void func_001FC370();

    u8 unk04[4];
    char unk08[0x14];
    u32 unk1c;
    FieldVec4A unk20;
    float unk30;
    float unk34;
    FieldResourceLoadTask* unk38;
    u32 unk3c;
    FieldClass1530A0* unk40;
    s32 unk44;
    u8 unk48;
    u8 unk49_0 : 1;
    u8 unk49_1 : 1;
    u8 unk49_2 : 1;
    u8 unk49_3_7 : 5;
    u8 unk4a[6];
};
#endif
typedef struct FieldCallbackState { u8 pad[0xA8]; FieldCallbackObject* target; u8 padAC[4]; u32 active; } FieldCallbackState;

/** Linked entry and list owner used for kind lookup. */
typedef struct FieldCbLink { u8 pad[8]; struct FieldCbLink* next; } FieldCbLink;
typedef struct FieldCbOwner { u8 pad[0x10]; FieldCbLink sentinel; } FieldCbOwner;
#ifdef __cplusplus

/** Fading script label whose destructor clears the script's pointer to it; vtable D_150C40 in main data. */
class FieldClass150C40 : public LibClass1746D0
{
public:
    FieldClass150C40()
    {
    }

    virtual ~FieldClass150C40();
};

/** Partial range motion state with an aligned position and target fields. */
struct FieldMotionRange
{
    u8 pad00[0x10];
    FieldVec4A position;
    u8 pad20[0x50];
    u32 flags;
    u8 pad74[0x114];
    float start;
    float target;
    float duration;
    float step;
};

/** Partial receiver containing the first angular transition. */
struct FieldMotionAngle
{
    u8 unk00[0x70];
    u32 flags;
    u8 unk74[0x20];
    float current;
    float previous;
    u8 unk9c[4];
    float duration;
    u8 unka4[4];
    float change;
    float target;
};

/** Scale and name of a FieldClass151620 shape entry. */
struct FieldShapeLabel
{
    float unk00;
    char name[0x11];
};
#endif

/** Partial field receiver containing the active shape resource and context. */
struct FieldRoot26FF70
{
    u8 unk00[0x7C];
    void* unk7C;
    u8 unk80[0x28];
    struct FieldClass151640* unkA8;
    u8 unkAC[4];
    void* unkB0;
    u8 unkB4[0xC];
    LibVector4 unkC0;
    u8 unkD0[8];
    FieldContext26FF70* unkD8;
};
#ifdef __cplusplus

/**
 * List object with vtable D_150A20 in main data that owns one renderer occluder and keeps its placement so the
 * occluder can be rebuilt.
 */
class FieldClass150A20 : public FieldListObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Start with no occluder and no id. */
    FieldClass150A20()
    {
        occluder = 0;
        unk44 = -1;
    }

    virtual ~FieldClass150A20();

    /**
     * @brief Read the next node in the list.
     * @return The next node, or the list's sentinel.
     */
    FieldClass150A20* next()
    {
        return static_cast<FieldClass150A20*>(unk08);
    }

    u8 unk14[0xC];
    LibVector4 translation;
    LibVector4 orientation;
    LibClass1734D0* occluder;
    s32 unk44;
    float half_width;
    float half_depth;
    u8 unk50_0 : 1;
    u8 unk51[0xF];
};
#endif

#endif
