#ifndef SO3_OVERLAYS_3454_00_EFFECTS_RANGE_DISPLAY_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_RANGE_DISPLAY_OBJECT_H

#include "types.h"

class BattleRangeCircleModel;
struct Battle39E3B0Object10;
struct Battle39EF50Object2;
struct Battle39EF80Object2;
struct Battle39EFE0Object3;
struct Battle39F140Object3;
struct Battle39F140Object4;

/**
 * @brief Place the points of the range circle around its center and lay them on the ground.
 * @param self Range circle to work on.
 */
void place_range_circle_points(BattleRangeCircleModel* self);

/**
 * @brief Draw the rings of the range circle into its draw buffer. A brighter band moves over the rings while the circle pulses.
 * @param self Range circle to draw.
 */
void draw_range_circle(Battle39E3B0Object10* self);

/**
 * @brief Change the color of the range display.
 * @param self Range display to change.
 * @param color Packed color.
 */
void set_range_display_color(Battle39EF50Object2* self, s32 color);

/**
 * @brief Change how fast the range display pulses.
 * @param self Range display to change.
 * @param speed New speed. Zero becomes a very slow pulse.
 */
void set_range_display_speed(Battle39EF80Object2* self, float speed);

/**
 * @brief Change the radius of the range display. A radius of zero hides it.
 * @param self Range display to change.
 * @param radius New radius.
 */
void set_range_display_radius(Battle39EFE0Object3* self, float radius);

/**
 * @brief Move the range display. After a jump the waves start again, and the pulse waits while the display moved fast.
 * @param self Range display to move.
 * @param position New position.
 */
void move_range_display(Battle39F140Object3* self, Battle39F140Object4* position);

#endif
