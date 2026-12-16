#ifndef SO3_OVERLAYS_1067_00_SCRIPT_MESSAGE_WINDOW_H
#define SO3_OVERLAYS_1067_00_SCRIPT_MESSAGE_WINDOW_H

#include "types.h"

#ifdef __cplusplus
struct FieldStateCD390;
#else
typedef struct FieldStateCD390 FieldStateCD390;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set the float at offset 0x14 to one when the state bit is set.
 * @param object Receiver containing the float and state bit.
 * @return Zero when the bit was set; one otherwise.
 */
s32 func_002CD390(FieldStateCD390* object);

/**
 * @brief Perform no action.
 * @param object Receiver; unused.
 */
void func_002CD780(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CD790(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CD7A0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CD7B0(void* object);
#ifdef __cplusplus
}
#endif

#endif
