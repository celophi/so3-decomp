#ifndef SO3_OVERLAYS_3253_00_SYSTEM_BONUS_GAUGE_H
#define SO3_OVERLAYS_3253_00_SYSTEM_BONUS_GAUGE_H

#include "types.h"

struct Battle20B1D0Object3;
struct Battle20B6C0Object2;
struct Battle20BC20Owner;
struct Battle20C950Object;
class BattleBonusGauge;

/**
 * @brief Move and fade the particles that fall from the bar, and draw them as triangles and points.
 * @param self Bonus gauge.
 * @param buffer Packet to write to.
 */
void draw_gauge_particles(Battle20B1D0Object3* self, s32 buffer);

void start_gauge_particles(Battle20B6C0Object2* self, s32 count);

/**
 * @brief Draw the bar of the bonus gauge. A full bar changes its color and shows an extra image.
 * @param self Bonus gauge.
 * @param buffer Packet to write to.
 */
void draw_bonus_bar(Battle20BC20Owner* self, s32 buffer);

/**
 * @brief Slide the message for a dropped gauge in, hold it, and slide it out.
 * @param self Bonus gauge.
 */
void update_gauge_break_message(Battle20C950Object* self);

#endif
