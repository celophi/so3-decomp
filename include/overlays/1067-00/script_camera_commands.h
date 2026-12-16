#ifndef SO3_OVERLAYS_1067_00_SCRIPT_CAMERA_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_CAMERA_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"

#ifdef __cplusplus
struct FieldScriptCursorBytes;
struct FieldScriptCursorU32;
#else
typedef struct FieldScriptCursorBytes FieldScriptCursorBytes;
typedef struct FieldScriptCursorU32 FieldScriptCursorU32;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Retain the operand record and its optional trailing flag.
 * @param cursor Current packed operand record.
 * @param count Operand count supplied by the dispatcher.
 * @return Always one.
 */
s32 func_001F1E10(FieldScriptCursorBytes* cursor, u32 count);

/**
 * @brief Set context bounds and optionally select a named entry.
 * @param cursor Float operand cursor followed by the optional name.
 * @param count Number of command operands.
 * @return Always one.
 */
s32 func_001F02E0(FieldScriptCursorF32* cursor, u32 count);

/**
 * @brief Queue a command borrowing pairs from the script.
 * @param cursor Script cursor and channel selection.
 * @param count Operand count.
 * @return Always one.
 */
s32 func_001F0360(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Queue a command with a float value and duration.
 * @param cursor Script cursor and channel selection.
 * @return Always one.
 */
s32 func_001F04D0(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a target and duration command.
 * @param cursor Script operands and channel selection.
 * @return One.
 */
s32 func_001F0C00(FieldScriptCursorU32* cursor);

/**
 * @brief Wait while the selected command list is pending.
 * @param cursor Channel selection and wait state.
 * @return Zero while waiting, otherwise one.
 */
s32 func_001F0B80(FieldScriptCursorU32* cursor);

/**
 * @brief Allocate a packed-field callback and append it to the object list.
 * @param cursor Script packed operand.
 * @return One.
 */
s32 func_001F09C0(FieldScriptCursorU32* cursor);

/**
 * @brief Set the current bound or its transition rate.
 * @param cursor Script operands.
 * @param count Operand count.
 * @return One.
 */
s32 func_001F0A80(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Queue planar movement from the script duration and magnitude.
 * @param cursor Script operands and channel selection.
 * @return One.
 */
s32 func_001F0D20(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a command that waits for the owning motion.
 * @param cursor Script channel selection.
 * @return One.
 */
s32 func_001F10B0(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a planar target and duration.
 * @param cursor Script operands and channel selection.
 * @return One.
 */
s32 func_001F14F0(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a motion target on the selected owner.
 * @param cursor Script operands and channel selection.
 * @return One.
 */
s32 func_001F1610(FieldScriptCursorU32* cursor);

/**
 * @brief Queue an angular target converted from script degrees.
 * @param cursor Script operands and channel selection.
 * @return One.
 */
s32 func_001F1730(FieldScriptCursorU32* cursor);

/**
 * @brief Queue rotation from the script duration and target.
 * @param cursor Script operands and channel selection.
 * @return One.
 */
s32 func_001F1880(FieldScriptCursorU32* cursor);

/**
 * @brief Test the default camera name and save motion state for other names.
 * @param cursor Script wait state.
 * @return Zero for the default name, otherwise one.
 */
s32 func_001F0E80(FieldScriptCursorU32* cursor);

/**
 * @brief Clear the selected command list and motion track.
 * @param cursor Channel selection.
 * @return One.
 */
s32 func_001F0F00(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a command waiting to set the selected owner timer.
 * @param cursor Duration and channel selection.
 * @return One.
 */
s32 func_001F0FC0(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a motion callback after resident readiness.
 * @param cursor Channel selection.
 * @return One.
 */
s32 func_001F1410(FieldScriptCursorU32* cursor);

/**
 * @brief Queue a motion vector and its command flags.
 * @param cursor Script operands and channel selection.
 * @return One.
 */
s32 func_001F1CD0(FieldScriptCursorU32* cursor);

/**
 * @brief Select a range mode and update its transition.
 * @param cursor Script operands.
 * @param count Operand count.
 * @return One.
 */
s32 func_001F06E0(FieldScriptCursorU32* cursor, u32 count);

/**
 * @brief Pass two float operands to the current resident field object.
 * @param cursor Cursor holding the operands.
 * @return One.
 */
s32 func_001F0620(FieldScriptCursorF32* cursor);

/**
 * @brief Set the camera motion's two-bit mode; going from a nonzero mode to zero eases its angle to zero.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 func_001F0670(FieldScriptCursorU32* cursor);

/**
 * @brief Reset two parts of the current resident field object.
 * @param unused Callback argument; unused.
 * @return One.
 */
s32 func_001F0E40(void* unused);

/**
 * @brief Set bit 2 of the current field object byte from the script word's low bit.
 * @param cursor Operand cursor.
 * @return Always 1.
 */
s32 func_001F0B40(FieldScriptCursorU32* cursor);
#ifdef __cplusplus
}
#endif

#endif
