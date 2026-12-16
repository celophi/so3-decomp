#ifndef SO3_OVERLAYS_1067_00_TEXT_002180F0_H
#define SO3_OVERLAYS_1067_00_TEXT_002180F0_H

#include "overlays/1067-00/text_00212560.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Clear the current script word and complete the command.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_00218190(FieldScriptObject151D40* object, u32 count);

s32 func_0021B9F0(FieldScriptObject151D40* object, s32 slot, s32 character_id);

/**
 * @brief Clear the status flags of every regular party character that has one, and give it at least 1 HP and 1 MP.
 * @param object Script command receiver.
 */
void func_0021BD60(FieldScriptObject151D40* object);

void func_0021C140(FieldScriptObject151D40* object, s32 slot);

void func_0021C570(FieldScriptObject151D40* object, s32 slot);

void func_00218D80(FieldScriptObject151D40* object, u32 word, float value);

/**
 * @brief Store the result of the two-word resident-flag check as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_00218D30(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Set the current script word to one and complete the command.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return One to advance to the following command.
 */
s32 func_00218D70(FieldScriptObject151D40* object, u32 count);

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
 * @brief Store the input system's elapsed seconds as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CEC0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Store a random value between the next two script words as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CEF0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Set script variable 0x2000 plus the next word to the following word.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021D000(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Store the catalog price of the item type in the next script word as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_002180F0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Store the number of party characters with the first limit type as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_002181A0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Store whether the character in the next script word is in the party as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CA20(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Run func_0021C140 for the inventor slot in the next script word and clear its inventor state.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021C4C0(FieldScriptObject151D40* object, u32 count);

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
 * @brief Combine a script variable's truth value into the script result.
 *
 * The low halfword of the next script word selects variable 0x2000 plus it; bit 0x40000 negates the value and bits
 * 0x30000 select store, and or or.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CF40(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Run func_0021B9F0 with the next two script words and refresh the character state when it succeeds.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021BD00(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Run func_00218D80 with the next script word and, when a second word follows, its value as a float.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021B740(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Once per script, store the party's character IDs in variables 32 to 39 and the settings byte unk21.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021B910(FieldScriptObject151D40* object, u32 count);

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
 * @brief Undo func_0021B910: run func_0021B9F0 for each stored character, re-equip the party characters without one,
 * restore the settings byte unk21 and run func_0021BD60.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021B790(FieldScriptObject151D40* object, u32 count);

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
