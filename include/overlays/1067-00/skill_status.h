#ifndef SO3_OVERLAYS_1067_00_SKILL_STATUS_H
#define SO3_OVERLAYS_1067_00_SKILL_STATUS_H

#include "types.h"

#ifdef __cplusplus
struct FieldProgressState;
struct FieldState100;
#else
typedef struct FieldProgressState FieldProgressState;
typedef struct FieldState100 FieldState100;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Advance a progress value while its mode is active.
 * @param self Receiver to update.
 */
void func_002BFF40(FieldProgressState* self);

/**
 * @brief Clear an inactive state flag or activate once.
 * @param state Receiver to update.
 */
void func_002C0390(FieldState100* state);
#ifdef __cplusplus
}
#endif

#endif
