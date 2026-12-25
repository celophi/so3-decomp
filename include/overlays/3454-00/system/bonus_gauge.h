#ifndef SO3_OVERLAYS_3454_00_SYSTEM_BONUS_GAUGE_H
#define SO3_OVERLAYS_3454_00_SYSTEM_BONUS_GAUGE_H

#include "types.h"

struct Battle20B1D0Object3;
struct Battle20B6C0Object2;
struct Battle20BC20Owner;
struct Battle20C950Object;
class BattleBonusGauge;

/**
 * @brief Draw the glowing message of three images that appears when a full bonus gauge drops.
 * @param self Bonus gauge.
 * @param buffer Packet to write to.
 * TODO: My guess is that the message says that the bonus was broken.
 */
void draw_gauge_break_message(BattleBonusGauge* self, s32 buffer);

/**
 * @brief Draw the bonus rate in percent. Below it stands the count that a victory with a full gauge raises.
 * @param self Bonus gauge.
 * @param buffer Packet to write to.
 */
void draw_bonus_rate(BattleBonusGauge* self, s32 buffer);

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
