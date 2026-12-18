#ifndef SO3_OVERLAYS_1067_00_SCRIPT_COMMAND_TABLES_H
#define SO3_OVERLAYS_1067_00_SCRIPT_COMMAND_TABLES_H

#include "types.h"

struct FieldFlagState271B0;
struct FieldPartyState276F0;

/**
 * @brief Set the first flag on the object attached to the field context.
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
 * @brief Create a FieldClass155610 and add it to the context's object list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 create_effect_155610(void* object);

/**
 * @brief Create a FieldClass15BA30 and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277110(void* object);

/**
 * @brief Create a FieldClass15BA10 and add it to the update list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277160(void* object);

/**
 * @brief Create a FieldClass15B1D0 and add it to the update list.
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
