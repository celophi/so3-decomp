#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_HAMMER_OF_MIGHT_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_HAMMER_OF_MIGHT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleMirageActor;
class BattleMirageActor;

/**
 * @brief Run Mirage's Hammer of Might: an effect that follows her, then an attack on the ground in front of her.
 * @param self Actor to work on.
 */
void update_mirage_hammer_of_might(BattleMirageActor* self);

#endif
