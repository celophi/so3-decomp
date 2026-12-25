#ifndef SO3_OVERLAYS_3454_00_SYSTEM_SCREEN_PASS_H
#define SO3_OVERLAYS_3454_00_SYSTEM_SCREEN_PASS_H

#include "types.h"

struct Battle1FEE00Object3;
class BattleScreenCallbackPass;

u8 create_screen_packets(BattleScreenCallbackPass* self, s32 size);

/**
 * @brief Move a value towards a target by the part of the distance that the frame time covers.
 * @param self Unused.
 * @param duration Time for the whole distance.
 * @param value Current value.
 * @param target Value to reach.
 * @return The new value, equal to the target once it is within one.
 */
float approach_over_time(void* self, float duration, float value, float target);

void* destroy_screen_pass(Battle1FEE00Object3* self, s16 should_delete);

#endif
