#ifndef SO3_OVERLAYS_3253_00_SYSTEM_HIT_COUNTER_H
#define SO3_OVERLAYS_3253_00_SYSTEM_HIT_COUNTER_H

#include "types.h"

struct Battle1FBD50Owner;
struct Battle1FD660Object2;
struct Battle1FDF60Object;
struct BattleData_18_98;

/**
 * @brief Draw the panel, the word behind the number, the digits and their enlarged, fading copies.
 * @param self Hit counter.
 */
void draw_hit_counter(Battle1FBD50Owner* self);

/**
 * @brief Limit a number to 1 to 9999, split it into digits and measure them.
 * @param self Hit counter.
 * @param value Number to show.
 */
void set_hit_counter_digits(Battle1FD660Object2* self, s32 value);

/**
 * @brief Raise the hit counter and mark the change, except in a versus battle.
 * @param self Hit counter.
 * @param count Hits to add.
 */
void add_combo_hits(Battle1FDF60Object* self, s32 count);

/**
 * @brief Raise the hit counter, except in a versus battle.
 * @param self Hit counter.
 * @param count Hits to add.
 */
void add_hits(BattleData_18_98* self, s32 count);

#endif
