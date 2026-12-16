#ifndef SO3_OVERLAYS_1067_00_SCRIPT_COMMAND_TABLES_H
#define SO3_OVERLAYS_1067_00_SCRIPT_COMMAND_TABLES_H

#include "types.h"

#ifdef __cplusplus
struct FieldFlagState271B0;
struct FieldPartyState276F0;
#else
typedef struct FieldFlagState271B0 FieldFlagState271B0;
typedef struct FieldPartyState276F0 FieldPartyState276F0;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Copy the signed field-context byte into the receiver.
 * @param object Receiver to update.
 * @return Always 1.
 */
s32 func_00276BE0(FieldFlagState271B0* object);

/**
 * @brief Set the first flag on the object attached to the field context.
 * @param object Callback receiver; unused.
 * @return Always 1.
 */
s32 func_00276DF0(void* object);

/**
 * @brief Create a FieldClass15BBB0 in the renderer's list and reset the script's scale.
 * @param object Script state.
 * @return Always 1.
 */
s32 func_00276E20(FieldFlagState271B0* object);

/**
 * @brief Update bit 1 of the receiver's flag byte from its stored word.
 * @param object Receiver to update.
 * @return Always 1.
 */
s32 func_002771B0(FieldFlagState271B0* object);

/**
 * @brief Set every bit flag in the two preset ranges.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_002771E0(void* object);

/**
 * @brief Set the resident flag from the low bit of the receiver's word.
 * @param object Receiver supplying the word.
 * @return Always 1.
 */
s32 func_00277610(FieldFlagState271B0* object);

/**
 * @brief Set the selected actor's bit 3 at 0x4A5 from the first variable and set bit 4.
 * @param object Script state.
 * @return One, or zero with the wait value set when the actor has no model.
 */
s32 func_002779C0(FieldFlagState271B0* object);

/**
 * @brief Collect the ids of the party's present characters.
 * @param object Script state receiving the ids and their count.
 * @return Always 1.
 */
s32 func_002776F0(FieldPartyState276F0* object);

/**
 * @brief Create a FieldClass155610 and add it to the context's object list.
 * @param object Script state; unused.
 * @return Always 1.
 */
s32 func_00277CB0(void* object);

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
#ifdef __cplusplus
}
#endif

#endif
