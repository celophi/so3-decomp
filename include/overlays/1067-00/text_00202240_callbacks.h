#ifndef SO3_OVERLAYS_1067_00_TEXT_00202240_CALLBACKS_H
#define SO3_OVERLAYS_1067_00_TEXT_00202240_CALLBACKS_H

#include "types.h"

#ifdef __cplusplus
class FieldClass150F90;
#else
typedef struct FieldClass150F90 FieldClass150F90;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set the light mask of every renderable entry of the object.
 * @param object Object owning the renderable entries.
 * @param value Light mask.
 */
void func_00204070(FieldClass150F90* object, u32 value);

/**
 * @brief Store a float on the scene entries of kinds 0x17-0x1A and 0x1E, recording in bit 7 at 0x8C whether it is
 * negative.
 * @param object FieldClass150F90 receiver with the scene.
 * @param value Float to apply.
 */
void func_002040E0(void* object, float value);

#ifdef __cplusplus
}
#else
/**
 * @brief Reset the receiver's attached field state.
 * @param object Receiver to reset.
 */
void func_00202580(void* object);

/**
 * @brief Check whether the field state can be initialized.
 * @param object Receiver to check.
 * @return Nonzero when initialization succeeds.
 */
s32 func_00202620(void* object);

/**
 * @brief Update the attached field state.
 * @param object Receiver to update.
 * @param enable Boolean setting to apply.
 * @param update Nonzero to store the setting in the receiver.
 */
void func_00204370(void* object, u8 enable, s32 update);

/**
 * @brief Update flags for marked list entries.
 * @param object List owner.
 * @param value Boolean value passed through the C ABI.
 */
void func_00206200(void* object, u8 value);
#endif

#endif
