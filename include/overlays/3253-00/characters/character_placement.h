#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_PLACEMENT_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_PLACEMENT_H

#include "types.h"

struct Battle2A8B40Object6;
struct Battle2A8B40Object7;
struct Battle2A8B40Object8;
struct Battle2A91D0Object4;
struct Battle2A91D0Object6;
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
s32 push_out_of_contact(Battle2A8B40Object6* self, Battle2A8B40Object7* origin, Battle2A8B40Object8* velocity);

/**
 * @brief Look left and right of a blocked direction for one that is free.
 * @param self Actor that moves.
 * @param shape Ground shape of the actor.
 * @param obstacle Shape in the way.
 * @param position Position before the movement.
 * @param movement Blocked movement.
 * @param slide_out Receives the free movement.
 * @param hits Receives the actors that are touched.
 * @return 1 if a free direction was found, otherwise 0.
 */
s32 find_way_around(BattleActor* self, s32 shape, s32 obstacle, Battle2A91D0Object4* position, Battle2A8B40Object8* movement, Battle2A91D0Object6* slide_out, Battle2A91D0Object7* hits);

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
 * @brief Test a movement of an actor against the ground and the other actors.
 * @param self Actor that moves.
 * @param movement Movement to test.
 * @param only_tests Nonzero to test only, 0 to also correct the movement.
 * @param uses_scratchpad Nonzero to run on the scratchpad.
 * @return 0 if the way is free, 1 for an actor in the way, 2 for the ground.
 */
s32 test_movement(BattleActor* self, void* movement, s8 only_tests, s32 uses_scratchpad);

/**
 * @brief Find a free place in reach of the target, or test the stored destination if there is no target.
 *
 * The places around the target are tried from the actor's side outward.
 *
 * @param self Actor that moves.
 */
void find_reachable_place_now(BattleActor* self);

/**
 * @brief Run the search for a reachable place with the stack in the scratchpad.
 * @param self Actor that moves.
 */
void find_reachable_place_on_scratchpad(s32 self);

/**
 * @brief Find a place an actor can reach near its target.
 * @param self Actor that moves.
 * @param position Output place.
 * @param use_scratchpad Nonzero to run on the scratchpad.
 * @return Nonzero if one was found.
 */
u8 find_reachable_place(BattleActor* self, void* position, s32 use_scratchpad);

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
