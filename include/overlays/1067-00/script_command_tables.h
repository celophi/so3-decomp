#ifndef SO3_OVERLAYS_1067_00_SCRIPT_COMMAND_TABLES_H
#define SO3_OVERLAYS_1067_00_SCRIPT_COMMAND_TABLES_H

#include "types.h"

/**
 * @brief Make the field menu switch the map mode to 1 while it is open, restoring it when the menu closes.
 * @param object Callback receiver; unused.
 * @return Always 1.
 */
s32 override_menu_map_mode(void* object);

/**
 * @brief Mark every map cell of fields 690 and 1019 as visited, revealing both maps.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 reveal_preset_maps(void* object);

/**
 * @brief Create a FieldFootprintController and add it to the context's object list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 add_footprint_controller(void* object);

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
s32 exit_program(void* object);

/**
 * @brief Field script subcommand 4, which does nothing in this build.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 unused_subcommand_4(void* object);

/**
 * @brief Field script subcommand 12, which does nothing in this build.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 unused_subcommand_12(void* object);

/**
 * @brief Field script subcommand 11, which does nothing in this build.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 unused_subcommand_11(void* object);

/**
 * @brief Field script subcommand 3, which does nothing in this build.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 unused_subcommand_3(void* object);

#endif
