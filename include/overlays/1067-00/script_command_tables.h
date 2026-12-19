#ifndef SO3_OVERLAYS_1067_00_SCRIPT_COMMAND_TABLES_H
#define SO3_OVERLAYS_1067_00_SCRIPT_COMMAND_TABLES_H

#include "types.h"

struct FieldVariableCommandScript;
struct FieldPartyIdsScript;

/**
 * @brief Set the first flag of the field's menu camera.
 * @param object Callback receiver; unused.
 * @return Always 1.
 */
s32 func_00276DF0(void* object);

/**
 * @brief Set every bit flag in the two preset ranges.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_002771E0(void* object);

/**
 * @brief Create a FieldFootprintController and add it to the context's object list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 create_effect_155610(void* object);

/**
 * @brief Create a FieldCreditsScene and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 start_credits(void* object);

/**
 * @brief Create a FieldSavePrompt and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 open_save_prompt(void* object);

/**
 * @brief Create a FieldProgramExit and add it to the update list.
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

#endif
