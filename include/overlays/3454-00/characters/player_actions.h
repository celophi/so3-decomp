#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_PLAYER_ACTIONS_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_PLAYER_ACTIONS_H

#include "types.h"

class Battle277C90Object4;
class BattleActor;

class Battle278710Object4;
class Battle278C40Object2;
class BattleActor;
class BattlePlayerActor;

/**
 * @brief Start a skill on a target, or walk up to the target first when it is out of reach.
 * @param self Character that attacks.
 * @param target Target of the skill.
 * @param action Action; ACTION_CHARGE, ACTION_AERIAL and those from ACTION_FIRST_ABILITY use the ability of the current slot.
 * @return Nonzero if the skill or the walk was started.
 */
s32 start_action_on_target(Battle277C90Object4* self, BattleActor* target, s32 action);

/**
 * @brief Watch for the button that cancels an attack into an ability, and start the ability.
 * @param self Character that attacks.
 * @param buttons Buttons that count, or 0 to pick them.
 * @return True if an ability was started.
 */
bool check_ability_cancel(Battle278710Object4* self, u8 buttons);

/**
 * @brief Update a dodge: play its motion, jump off, and wait for the landing.
 * @param self Character that dodges.
 * @return Nonzero once the dodge is over.
 */
s32 update_dodge_step(Battle278C40Object2* self);

#endif
