#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_PLACEMENT_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_PLACEMENT_H

#include "types.h"

struct Battle2A8B40Object6;
class FieldVec4A;
struct Battle2A8B40Object8;
class FieldVec4A;
struct Battle2A91D0Object7;
struct Battle2A9520Object5;
struct Battle2A9F80Object3;
class BattleActor;

/**
 * @brief Bend the movement of a flying actor away from the ground it runs into.
 *
 * It tries four times. If the actor still touches something, its movement is cleared.
 *
 * @param self Actor that moves.
 * @param origin Position before the movement.
 * @param velocity Movement to change.
 * @return 1 if a free movement was found, otherwise 0.
 */
s32 push_out_of_contact(Battle2A8B40Object6* self, FieldVec4A* origin, Battle2A8B40Object8* velocity);

/**
 * @brief Test the movement stored in an actor against the ground, the other actors and the limits of the stage.
 *
 * Unless it only tests, it also corrects the movement: the actor slides along, is pushed out, or pushes others away
 * when it is thrown.
 *
 * @param self Actor that moves.
 */
void test_movement_now(Battle2A9520Object5* self);

/**
 * @brief Run the movement test with the stack in the scratchpad.
 * @param self Actor that moves.
 */
void test_movement_on_scratchpad(s32 self);

/**
 * @brief Run the search for a reachable place with the stack in the scratchpad.
 * @param self Actor that moves.
 */
void find_reachable_place_on_scratchpad(s32 self);

/**
 * @brief Find a free place around the stored center, ring by ring, with eight places on each ring.
 *
 * In mode 2 the place must also keep away from other actors. The limits of the stage are never left.
 *
 * @param self Actor to place.
 */
void find_free_place_now(Battle2A9F80Object3* self);

/**
 * @brief Run the search for a free place with the stack in the scratchpad.
 * @param self Actor to place.
 */
void find_free_place_on_scratchpad(void* self);

#endif
