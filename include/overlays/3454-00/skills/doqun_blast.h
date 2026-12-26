#ifndef SO3_OVERLAYS_3454_00_SKILLS_DOQUN_BLAST_H
#define SO3_OVERLAYS_3454_00_SKILLS_DOQUN_BLAST_H

#include "types.h"

class BattlePeppitaActor;
struct Battle2B9CC0Object5;
class BattleActor;
class BattlePeppitaActor;

/**
 * @brief Hit one actor with the blast and show the effect at the point of contact.
 * @param self Peppita.
 * @param target Actor to hit.
 * @param contact Output point of contact, or null to create no sound.
 */
void hit_actor_with_doqun_blast(BattlePeppitaActor* self, BattleActor* target, Battle2B9CC0Object5* contact);

#endif
