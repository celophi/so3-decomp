#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_MANAGER_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_MANAGER_H

#include "types.h"

struct Battle272690Object8;
struct Battle272D30Object;
struct Battle272EA0Object4;
class Battle273350Object2;
class BattleActor;
class BattleCharacterManager;
class BattleEnemyActor;

/**
 * @brief Test whether an attack shape touches a certain actor.
 * @param actors Character manager.
 * @param attacker Actor that attacks, or null.
 * @param shape Attack shape, or null for the body of the attacker.
 * @param actor Actor to test.
 * @param shape_mask Parts of the shape that count.
 * @param finds_points Nonzero to also compute the places of the contact.
 * @param contact_points Receives the places.
 * @param center Center for a quick distance test, or null.
 * @param uses_ground_shape Nonzero to test the ground shape of the actor instead of the body.
 * @param uses_scratchpad Nonzero to run on the scratchpad.
 * @return Number of contact points, 1 for a contact without points, or 0.
 */
s32 get_attack_contacts(BattleCharacterManager* actors, void* attacker, void* shape, BattleActor* actor, u8 shape_mask, u8 finds_points,
                        void* contact_points, void* center, u8 uses_ground_shape, u8 uses_scratchpad);

/**
 * @brief Find the actors that an attack shape touches.
 * @param actors Character manager.
 * @param attacker Actor that attacks, or null.
 * @param shape Attack shape, or null for the body of the attacker.
 * @param targets Receives the actors.
 * @param shape_mask Parts of the shape that count.
 * @param side 0 for any side, or the side plus one.
 * @param finds_points Nonzero to also compute the places of the hits.
 * @param contact_points Receives up to two places for each actor.
 * @param contact_counts Receives the number of places for each actor.
 * @param center Center for a quick distance test, or null.
 * @param uses_ground_shape Nonzero to test the ground shape of the actors instead of the body.
 * @param uses_scratchpad Nonzero to run on the scratchpad.
 * @return Number of actors found.
 */
s32 find_attack_targets(BattleCharacterManager* actors, void* attacker, void* shape, void* targets, u8 shape_mask, u8 side, u8 finds_points,
                        void* contact_points, void* contact_counts, void* center, u8 uses_ground_shape, u8 uses_scratchpad);

/**
 * @brief Test the attack shape of the current request against one actor.
 * @param manager Character manager with the request.
 */
void test_attack_on_actor(s32 manager);

/**
 * @brief Run the test of one actor with its stack in the scratchpad.
 * @param manager Character manager with the request.
 */
void test_attack_on_actor_on_scratchpad(s32 manager);

/**
 * @brief List the actors that the attack shape of the current request touches.
 * @param self Character manager with the request.
 */
void collect_attack_targets(Battle272690Object8* self);

/**
 * @brief Run the search for attack targets with its stack in the scratchpad.
 * @param self Character manager with the request.
 */
void collect_attack_targets_on_scratchpad(void* self);

/**
 * @brief Search for the first actor that the line of the current request touches.
 * @param self Character manager with the request.
 */
void search_actor_on_segment(BattleCharacterManager* self);

/**
 * @brief Run the search along a line with its stack in the scratchpad.
 * @param self Character manager with the request.
 */
void search_actor_on_segment_on_scratchpad(void* self);

/**
 * @brief Find an actor that a line touches.
 * @param manager Actor manager.
 * @param source Actor to leave out, or null.
 * @param start Start of the line.
 * @param end End of the line.
 * @param result Receives the actor.
 * @param uses_ground_shape Nonzero to test the ground shape of the actors instead of the body.
 * @param uses_scratchpad Nonzero to run on the scratchpad.
 * @param side Side to test.
 * @return Nonzero if one was found.
 */
u8 find_actor_on_segment(BattleCharacterManager* manager, void* source, void* start, void* end, void* result, s8 uses_ground_shape, s32 uses_scratchpad, s32 side);

/**
 * @brief Find the actors that stand close to another one.
 * @param manager Character manager.
 * @param actor Actor in the middle.
 * @param results Receives the actors.
 * @param finds_all 0 to stop at the first one.
 * @param radius_rate Factor for the radius of every actor.
 * @return Number of actors found.
 */
s32 find_actors_nearby(Battle272D30Object* manager, BattleActor* actor, BattleActor** results, s32 finds_all, float radius_rate);

/**
 * @brief List the actors whose ground shape touches that of the current actor.
 * @param self Character manager with the request.
 */
void collect_touching_actors(Battle272EA0Object4* self);

/**
 * @brief Run the search for touching actors with its stack in the scratchpad.
 * @param self Character manager with the request.
 */
void collect_touching_actors_on_scratchpad(void* self);

/**
 * @brief Find the actors that another one touches.
 * @param owner Character manager.
 * @param actor Actor to test.
 * @param results Receives the actors.
 * @param finds_all 0 to stop at the first one.
 * @param uses_scratchpad Nonzero to run on the scratchpad.
 * @return Number of actors found.
 */
s32 find_touching_actors(void* owner, void* actor, void* results, s32 finds_all, s32 uses_scratchpad);

/**
 * @brief Find the actor nearest to another one that is still fighting.
 * @param self Actor manager.
 * @param actor Actor to measure from.
 * @param result Receives the nearest actor, or null.
 * @param side 0 for any side, or the side plus one.
 * @return Free distance to it, or -1 if there is none.
 */
float find_nearest_actor(BattleCharacterManager* self, BattleActor* actor, BattleActor** result, u8 side);

/**
 * @brief Find the place of an actor in the battle.
 * @param self Character manager.
 * @param actor Actor to look for.
 * @return Place from 0 to 10, or -1 if it is not there.
 */
s32 find_actor_slot(BattleCharacterManager* self, s32 actor);

/**
 * @brief Add an actor to the battle and count it for its side.
 * @param self Actor manager.
 * @param actor Actor to add.
 * @param side 0 for the party, otherwise the enemies.
 * @return Place of the actor, or -1 if there was none.
 */
s32 register_battle_actor(Battle273350Object2* self, BattleEnemyActor* actor, s32 side);

/**
 * @brief Destroy the first actor that is left and release its file.
 * @param self Character manager.
 * @return 1 if there was an actor, 0 if all are gone.
 */
s32 destroy_next_actor(BattleCharacterManager* self);

#endif
