#ifndef SO3_OVERLAYS_1067_00_SCRIPT_PARTY_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_PARTY_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"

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
 * @brief Run func_0021C140 for the inventor slot in the next script word and clear its inventor state.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021C4C0(FieldScriptObject151D40* object, u32 count);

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
 * @brief Undo func_0021B910: run func_0021B9F0 for each stored character, re-equip the party characters without one,
 * restore the settings byte unk21 and run func_0021BD60.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021B790(FieldScriptObject151D40* object, u32 count);
#ifdef __cplusplus
}
#endif

/** Resident entry 4: the inventor characters' saved records and equipment. */
struct FieldInventorStore
{
    u8 unk00[0xC7E8];
    LibCharacterRecord records[10];
    LibCharacterEquipment equipment[10];
};

#endif
