#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_HAMMER_OF_MIGHT_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_HAMMER_OF_MIGHT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2EEC10Object6;
class BattleMirageActor;

/**
 * @brief Stop Hammer of Might early and fade out its effect.
 * @param self Actor to work on.
 */
void stop_mirage_hammer_of_might(BattleMirageActor* self);

/**
 * @brief Run Mirage's Hammer of Might: an effect that follows her, then an attack on the ground in front of her.
 * @param self Actor to work on.
 */
void update_mirage_hammer_of_might(Battle2EEC10Object6* self);

#endif
