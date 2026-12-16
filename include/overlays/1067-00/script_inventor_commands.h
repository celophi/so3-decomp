#ifndef SO3_OVERLAYS_1067_00_SCRIPT_INVENTOR_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_INVENTOR_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"

#ifdef __cplusplus
extern "C" {
#endif

void func_0021C570(FieldScriptObject151D40* object, s32 slot);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_0021CBA0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_0021CBB0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_0021CBC0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_0021CBD0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_0021CBE0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_0021CBF0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_0021CC00(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Complete this script command without changing its receiver.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_0021CC10(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Store whether the character in the next script word is in the party as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CA20(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Run func_0021C570 for the inventor slot in the next script word and set its inventor state to three.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021C800(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Set the state of the inventor in the next script word to two.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CC20(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Store the settings' sealed flag, plus two when widescreen is on, masked by the next word if any, as the script
 * result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CC90(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Add a signed amount to a settings grid cell and store the new value as the script result.
 *
 * The next word holds the column in its low byte and the row in the byte above; the word after it holds the amount as
 * a float.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One, or zero when the settings are missing.
 */
s32 func_0021CAB0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Add the next script word (or variable 0 when bit 0 of a second word is set) to the stored Fol and store the
 * sum as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021C8B0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Add each script key that isn't set yet to the recent key list.
 * @param object Script command receiver.
 * @param count Number of command operand words, one key each.
 * @return Always 1.
 */
s32 func_0021CD70(FieldScriptObject151D40* object, u32 count);
#ifdef __cplusplus
}
#endif

#endif
