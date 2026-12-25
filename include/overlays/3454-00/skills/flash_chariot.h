#ifndef SO3_OVERLAYS_3454_00_SKILLS_FLASH_CHARIOT_H
#define SO3_OVERLAYS_3454_00_SKILLS_FLASH_CHARIOT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_attack.h"

class Battle2E0520Object5;
class BattleCliffActor;

/**
 * @brief Stop Flash Chariot early and fade out its attack.
 * @param self Actor to work on.
 */
void stop_cliff_flash_chariot(BattleCliffActor* self);

/**
 * @brief Run Cliff's Flash Chariot: one attack with a long window of fast punches and two single ones.
 * @param self Actor to work on.
 */
void update_cliff_flash_chariot(Battle2E0520Object5* self);

#endif
