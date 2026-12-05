#ifndef SO3_OVERLAYS_1067_00_TEXT_0024DE80_H
#define SO3_OVERLAYS_1067_00_TEXT_0024DE80_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FieldOwner24E860 FieldOwner24E860;

/**
 * @brief Test the first flag of the target's state object.
 * @param owner Target receiver.
 * @return One when the state object exists and its first flag is set.
 */
s32 func_0024E830(FieldOwner24E860* owner);

/**
 * @brief Delete the target's owned child, then store a word at offset 0x1210.
 * @param owner Target receiver.
 * @param value Word to store.
 */
void func_0024E860(FieldOwner24E860* owner, u32 value);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0024E610(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0024E620(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0024E630(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0024E640(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0024E650(void* object);

#ifdef __cplusplus
}
#endif

#endif
