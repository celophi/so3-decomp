#ifndef SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_TROPHIES_H
#define SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_TROPHIES_H

#include "types.h"

struct Battle230EA0Object4;
struct BattleTrophies;
class BattlePlayerActor;
struct ItemCreationAllocationRecord;

/**
 * @brief Add up the item factors and trophy bonuses that work for the whole party: party effects, enemy attack and defense, experience and money.
 * @param self Unused.
 */
void refresh_party_item_effects(void* self);

/**
 * @brief Read the factors of the items an actor wears again: critical and gauge bonuses, HP and MP costs, survival chance, speed, recovery and resistances.
 * @param self Actor to update.
 */
void refresh_item_factors(Battle230EA0Object4* self);

/**
 * @brief Read the definition index from an item record.
 * @param record Item record.
 * @return The definition index.
 */
u16 get_item_definition_index(ItemCreationAllocationRecord* record);

/**
 * @brief Award the trophies that are still open, up to the limit of one battle.
 * @param self Trophy conditions.
 */
void award_open_trophies(BattleTrophies* self);

/**
 * @brief Report whether the player controls an actor.
 * @param actor Actor.
 * @return Whether the player controls it.
 */
u8 is_actor_player_controlled(const BattlePlayerActor* actor);

/**
 * @brief Report whether the player controlled an actor before.
 * @param actor Actor.
 * @return Whether the player controlled it.
 */
u8 was_actor_player_controlled(const BattlePlayerActor* actor);

#endif
