#ifndef SO3_OVERLAYS_3454_00_INTERFACE_DAMAGE_DRAW_H
#define SO3_OVERLAYS_3454_00_INTERFACE_DAMAGE_DRAW_H

#include "types.h"

struct Battle250170Object;
struct Battle250190Line;
struct Battle250190Object;
struct Battle250190Point;
struct Battle250DE0Object3;
struct Battle2510E0Object6;
class BattleLesserEyeActor;

/**
 * @brief Clear the three spheres of an actor's collision shape.
 * @param self Collision shape.
 * @return The shape.
 */
void* clear_body_spheres(Battle250170Object* self);

/**
 * @brief Draw one damage number: its digits and, for MP, the sign under them.
 * @param self Damage numbers.
 * @param buffer Packet to add to.
 * @param line Number to draw.
 * @param position Place on the screen.
 */
void draw_damage_number(Battle250190Object* self, void* buffer, Battle250190Line* line, Battle250190Point* position);

/**
 * @brief Split an amount into the digits to draw and work out how wide they are.
 * @param self Damage numbers.
 * @param number Number that receives the digits.
 * @param amount Amount to show, limited to 0 to 99999999.
 */
void set_number_digits(void* self, Battle250DE0Object3* number, s32 amount);

/**
 * @brief Show a number jumping out of an actor. It is stacked on numbers of the same kind that are still falling.
 * @param self Damage numbers.
 * @param kind 0 for HP lost, 1 for MP lost, 2 for HP gained or 3 for MP gained.
 * @return 1, or 0 if all entries are used or the battle is already ending.
 */
s32 add_damage_number(Battle2510E0Object6* self, BattleLesserEyeActor* object, s32 value, s32 kind);

#endif
