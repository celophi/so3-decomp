#ifndef SO3_OVERLAYS_3253_00_SYSTEM_VERSUS_TIMER_H
#define SO3_OVERLAYS_3253_00_SYSTEM_VERSUS_TIMER_H

#include "types.h"

struct Battle1FAC70Owner;
class BattleVersusTimer;

/**
 * @brief Draw the time that is left in a versus battle. The digits blink and a sound ticks in the last seconds; a
 * battle without a limit shows an image instead.
 * @param self Versus timer.
 */
void draw_versus_timer(Battle1FAC70Owner* self);

s32 set_up_versus_timer(BattleVersusTimer* self);

#endif
