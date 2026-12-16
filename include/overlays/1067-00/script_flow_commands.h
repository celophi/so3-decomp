#ifndef SO3_OVERLAYS_1067_00_SCRIPT_FLOW_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_FLOW_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"

#ifdef __cplusplus
extern "C" {
#endif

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
 * @brief Push the current script word, then the next one tagged with bit 30, onto the script stack.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DB80(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Push the current script word and the next one onto the script stack.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DBF0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Jump to one of two script targets, chosen by the guard at 0x424, skipping the command's operands.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher.
 * @return Always 0.
 */
s32 func_0021DD20(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Jump to a script target, skipping the command's operands.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher.
 * @return Always 0.
 */
s32 func_0021DDD0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Copy the current script word to the receiver at offset 0x18.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 0.
 */
s32 func_0021DE20(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Copy the current script word only while the guard at 0x424 is set.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return 0 when the word was copied, otherwise 1.
 */
s32 func_0021DE40(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Convert the current unsigned script word to the receiver float at 0x14.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DEF0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Copy the current script word to the resident halfword at 0xB0.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021E1C0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Copy the current script word to the resident halfword at 0xA8.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021E1E0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Copy the current script word to the resident halfword at 0xAA.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021E310(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Set or clear resident context bits using two script words.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021E160(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Set the receiver flag at 0x59D and its float at 0x14.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 0.
 */
s32 func_0021DF30(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Clear the runtime section's first four packed-flag bytes.
 * @param object Script callback receiver; unused.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DF60(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Write the second script word to the indexed runtime flag selected by the first.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DFB0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Read an indexed runtime flag and apply it to the receiver word at 0x424.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DFF0(FieldScriptObject151D40* object, u32 count);

/**
 * @brief Read the camera setup operands: a mode, a three-component vector and one or two angles.
 * @param object Script object holding the operand cursor.
 * @param count Number of operand words; with fewer than six the second angle copies the first.
 * @return Always one.
 */
s32 func_0021E0B0(FieldScriptObject151D40* object, u32 count);
#ifdef __cplusplus
}
#endif

#endif
