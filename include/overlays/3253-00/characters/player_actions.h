#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_PLAYER_ACTIONS_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_PLAYER_ACTIONS_H

#include "types.h"

class Battle277C90Object4;
struct Battle277C90Object5;
class Battle278710Object4;
class Battle278C40Object2;
class BattleActor;
class BattlePlayerActor;

/**
 * @brief Start a skill on a target, or walk up to the target first when it is out of reach.
 * @param self Character that attacks.
 * @param target Target of the skill.
 * @param action Skill; 0xC, 0xD and everything from 0x12 use the ability of the current slot.
 * @return Nonzero if the skill or the walk was started.
 */
s32 func_0027F830(Battle277C90Object4* self, Battle277C90Object5* target, s32 action);

/**
 * @brief Test the hits of the current action until its motion ends, then start the next state.
 * @param self Character.
 * @return 1 while the motion runs, 0 once it has ended.
 */
s32 update_player_action(BattleActor* self);

s32 pay_skill_step_fury(BattlePlayerActor* self, s32 skill, s32 step, s32 can_extend);

/**
 * @brief Check whether the player pressed a button that continues a chain.
 * @param self Character that attacks.
 * @param skill Next skill; negative to fail without a sound.
 * @param step Step of the skill.
 * @param buttons Buttons that count; 0 to pick them.
 * @return Nonzero if the chain goes on.
 */
s32 check_chain_input(BattlePlayerActor* self, s32 skill, s32 step, u32 buttons);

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

/**
 * @brief Set the running rate from how far the stick is pushed.
 *
 * The rate is at least 0.6, and 1 from 0.95 on.
 *
 * @param self Character.
 */
void update_run_input_rate(BattlePlayerActor* self);

#endif
