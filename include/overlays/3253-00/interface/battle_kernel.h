#ifndef SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_KERNEL_H
#define SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_KERNEL_H

#include "types.h"

class BattleActor;
class BattleKernel;
class BattlePlayerActor;
class FieldVec4A;

/**
 * @brief Forget how long the attack buttons were held, and ignore them until they are released.
 * @param kernel Battle kernel.
 */
void reset_attack_input(BattleKernel* kernel);

/**
 * @brief Turn the player's light and heavy attack buttons into short and long presses and hand them to the actor. A
 *        button held for less than 11 frames counts as short when it is released.
 * @param self Battle kernel.
 * @param actor Actor the player controls.
 */
void handle_attack_buttons(BattleKernel* self, BattlePlayerActor* actor);

/**
 * @brief Start a dodge when the stick points backwards or sideways from the way the actor faces.
 * @param self Battle kernel.
 * @param actor Actor to move.
 * @param stick Direction of the stick, relative to the camera.
 * @return One when a dodge was started, else zero.
 */
s32 try_dodge(BattleKernel* self, BattleActor* actor, FieldVec4A* stick);

/**
 * @brief Move the controlled actor by the stick or the direction buttons, and start a dodge when the player asks for
 *        one.
 * @param self Battle kernel.
 */
void handle_movement_input(BattleKernel* self);

/**
 * @brief Check whether the battle is decided, and store its outcome.
 * @param self Battle kernel.
 * @return Whether the battle is over.
 */
bool battle_check_outcome(BattleKernel* self);

/**
 * @brief Run the target selector and take over the target when it closes.
 * @param self Battle kernel.
 * @return -1 while the selection runs, 0 when it was canceled, 3 when the menu was opened instead, otherwise the
 *         button that chose the target.
 * TODO: My guess is that the third argument of the selector's start marks the sides that are lit up.
 */
s32 update_target_selection(BattleKernel* self);

/**
 * @brief Change the player's target and point the target marker at it.
 * @param self Battle kernel.
 * @param new_target New target; the nearest enemy is taken when it is null or not an enemy.
 * @param forced Nonzero to update the marker even when the target stays the same.
 */
void set_player_target(BattleKernel* self, BattleActor* new_target, s32 forced);

/**
 * @brief Let the player take over the previous or next party member, and move the marker, the camera and the target
 *        along.
 * @param self Battle kernel.
 */
void handle_member_switch(BattleKernel* self);

/**
 * @brief Start choosing the target of an item. The factors of the item decide which sides can be chosen and how far
 *        it reaches.
 * @param self Battle kernel.
 * @param item_number Number of the item, 1 to 3000.
 */
void start_item_target_selection(BattleKernel* self, s16 item_number);

/**
 * @brief Open the battle menu when its buttons are pressed and nothing forbids it.
 * @param self Battle kernel.
 * @return Whether the menu was opened.
 */
u8 try_open_menu(BattleKernel* self);

/**
 * @brief Run one frame of the fight for the player: loss timers, member switch, movement, attacks, target selection,
 *        camera and menu.
 * @param self Battle kernel.
 */
void update_battle_control(BattleKernel* self);

/**
 * @brief Close the battle's gauges, markers and menu when the fight ends. A full bonus gauge is lost when the party
 *        escaped.
 * @param self Battle kernel.
 */
void close_battle_interface(BattleKernel* self);

/**
 * @brief Create the battle's gauges, markers and target selector, and give the player a first target.
 * @param kernel Battle kernel.
 */
void create_battle_interface(void* kernel);

/**
 * @brief End the battle step by step: close the interface, show the result, fade the screen out and release the
 *        enemies, the magic and the effects.
 * @param kernel Battle kernel.
 */
void update_battle_ending(void* kernel);

#endif
