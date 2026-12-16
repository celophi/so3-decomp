#ifndef SO3_OVERLAYS_1067_00_TEXT_001F9B70_H
#define SO3_OVERLAYS_1067_00_TEXT_001F9B70_H

#include "types.h"
#include "overlays/1067-00/text_001ED7E0.h"

typedef struct FieldScriptCursorU16 FieldScriptCursorU16;
typedef struct FieldHeldObject20 FieldHeldObject20;
typedef struct FieldFlagScriptCursor FieldFlagScriptCursor;
typedef struct FieldScriptCursorF14 FieldScriptCursorF14;

#ifdef __cplusplus
class FieldResourceLoadTask;
class FieldClass1530A0;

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

#ifdef __cplusplus
extern "C" {
#endif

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

#ifdef __cplusplus
}
#endif

#endif
