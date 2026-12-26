#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_PLAYER_CHARACTER_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_PLAYER_CHARACTER_H

#include "types.h"

struct Battle273B70Object4;
class Battle2743D0Object5;
struct Battle274730Object5;
struct Battle274900Object2;
class Battle274A90Object3;
struct Battle275090Object4;
struct Battle275090Object5;
struct Battle275CA0Object;
struct Battle275CA0Object2;
struct Battle275CA0Object3;
class Battle276030Object;
struct Battle276030Object2;
class Battle276C80Actor;
class Battle2775F0Object2;
struct Battle277AB0Object;
class BattlePlayerActor;
struct LibCharacterEquipment;

/**
 * @brief Record the pressed buttons and start the bonus of a secret button sequence.
 *
 * The bonus works once per battle. A second try only plays the error sound.
 *
 * @param self Input history.
 * @param actor Character that receives the bonus.
 */
void check_secret_commands(Battle273B70Object4* self, void* actor);

/**
 * @brief Throw a character into the air at random, with a chance of about two percent.
 * @param self Character.
 */
void try_random_stumble(BattlePlayerActor* self);

/**
 * @brief Apply the next effect of the item in use to every target.
 *
 * A target that is down is skipped only when it is an enemy.
 *
 * @param self Character that uses the item.
 */
void apply_next_item_effect(BattlePlayerActor* self);

/**
 * @brief Update the state in which a character uses an item.
 *
 * The first step turns to the target, shows the name of the item and may use it up. The state ends with the motion.
 *
 * @param self Character.
 */
void update_item_use(Battle2743D0Object5* self);

/**
 * @brief Store the item a character is about to use, with its effects and flags.
 * @param self Character.
 * @param item_id Allocation number of the item.
 * @return 1 if it was stored, 0 if another item is still working.
 */
s32 prepare_item_use(Battle274730Object5* self, s16 item_id);

/**
 * @brief Store the actors an item is used on, unless another item is still working.
 * @param self Character that uses the item.
 * @param count Number of targets.
 * @param targets Target actors.
 */
void set_item_targets(Battle274900Object2* self, s32 count, const s32* targets);

/**
 * @brief Roll the special effects of the ability that is linked to an attack, and return its fury factor.
 * @param self Character.
 * @param index Attack number, 0 to 11.
 * @param only_reads_cost Nonzero to return the factor without a roll.
 * @return Factor for the fury cost, 1 without a discount.
 */
float roll_attack_effects(Battle274A90Object3* self, s32 index, s32 only_reads_cost);

/**
 * @brief Let the effect of a rushing character fade out.
 * @param self Character that rushed.
 */
void release_dash_effect(BattlePlayerActor* self);

/**
 * @brief Create the effect that surrounds a character while it rushes forward.
 * @param self Character that rushes.
 * @param offset Offset from the character, or null for the usual one.
 */
void create_dash_effect(Battle275090Object4* self, Battle275090Object5* offset);

/**
 * @brief Update an attack in which the character rushes forward with a repeated motion.
 *
 * The button for an ability can cancel it.
 *
 * @param self Character that attacks.
 * @param run_frame Frame at which the rush starts.
 * @param end_frame Frame to go on at after the rush.
 */
void update_dash_attack_loop(BattlePlayerActor* self, float run_frame, float end_frame);

/**
 * @brief Update an attack in which the character rushes forward in one pose.
 *
 * The button for an ability can cancel it.
 *
 * @param self Character that attacks.
 * @param end_frame Frame to go on at after the rush.
 */
void update_dash_attack(BattlePlayerActor* self, float end_frame);

/**
 * @brief Return whether a character can pay the HP and MP cost of the ability in a slot.
 *
 * The slots 2 and 3 use the other pair of costs.
 *
 * @param self Character.
 * @param slot Ability slot, 0 to 5.
 * @param hp_output Receives the HP cost, or null.
 * @param mp_output Receives the MP cost, or null.
 * @return 1 if it can pay and would keep at least one HP and one MP.
 */
s32 can_pay_slot_cost(Battle275CA0Object* self, s32 slot, Battle275CA0Object2* hp_output, Battle275CA0Object3* mp_output);

/**
 * @brief Select the dash attack in a slot when its target is in reach.
 * @param self Character.
 * @param slot Ability slot.
 * @param target Actor to attack.
 * @param keep_height Whether the target must be high enough above the character for the ability 0x82.
 * @param play_sound Whether a failure plays a sound.
 * @return Number of the ability, or 0 if it cannot be used.
 * TODO: My guess is that keep_height tests how far the target is above the character.
 */
s32 select_dash_attack(Battle276030Object* self, s32 slot, Battle276030Object2* target, bool keep_height, bool play_sound);

/**
 * @brief Take stamina for the state a character enters, and clear what belonged to the old one.
 * @param self Character whose state changes.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void update_player_on_state_change(Battle276C80Actor* self, u8 new_state, s32 previous_state);

/**
 * @brief Update the state in which a character taunts the enemies.
 *
 * The first step turns to the nearest actor and starts the timer that draws the enemies. The state ends with the motion.
 *
 * @param self Character.
 * TODO: My guess is that this is a taunt, because the enemies prefer the character while the timer runs.
 */
void update_taunt(BattlePlayerActor* self);

/**
 * @brief Update the state in which a character poses at the end of the battle.
 *
 * It turns to a fixed direction and plays the motion. Then the motion repeats, and the character stays near the place it has reached.
 *
 * @param self Character.
 */
void update_victory_pose(Battle2775F0Object2* self);

/**
 * @brief Find the slot an ability is set in.
 * @param self Character to search.
 * @param ability Ability number.
 * @return Slot, or -1 if the ability is not set.
 */
s32 find_ability_slot(BattlePlayerActor* self, s32 ability);

/**
 * @brief Give a character its equipment and read the abilities of its slots.
 * @param self Character.
 * @param equipment Equipment of the character.
 */
void set_player_equipment(Battle277AB0Object* self, LibCharacterEquipment* equipment);

#endif
