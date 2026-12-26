#ifndef SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_KERNEL_H
#define SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_KERNEL_H

#include "types.h"

struct Battle21CBF0Object2;
struct Battle21CF80Object;
class Battle21CF80Object2;
struct Battle21CF80Object3;
struct Battle21E2C0Object;
struct Battle21F1B0Object;
struct Battle220570Object;
class BattleActor;
struct BattleKernelFields;
class BattlePlayerActor;

/**
 * @brief Forget how long the attack buttons were held, and ignore them until they are released.
 * @param kernel Battle kernel.
 */
void reset_attack_input(Battle21CBF0Object2* kernel);

void reset_attack_input(Battle21CBF0Object2* kernel, void* player);

/**
 * @brief Turn the player's light and heavy attack buttons into short and long presses and hand them to the actor. A
 *        button held for less than 11 frames counts as short when it is released.
 * @param self Battle kernel.
 * @param actor Actor the player controls.
 */
void handle_attack_buttons(BattleKernelFields* self, BattlePlayerActor* actor);

/**
 * @brief Start a dodge when the stick points backwards or sideways from the way the actor faces.
 * @param self Battle kernel.
 * @param actor Actor to move.
 * @param stick Direction of the stick, relative to the camera.
 * @return One when a dodge was started, else zero.
 */
s32 try_dodge(Battle21CF80Object* self, Battle21CF80Object2* actor, Battle21CF80Object3* stick);

/**
 * @brief Move the controlled actor by the stick or the direction buttons, and start a dodge when the player asks for
 *        one.
 * @param self Battle kernel.
 */
void handle_movement_input(BattleKernelFields* self);

/**
 * @brief Check whether the battle is decided, and store its outcome.
 * @param self Battle kernel.
 * @return Whether the battle is over.
 */
bool battle_check_outcome(BattleKernelFields* self);

/**
 * @brief Run the target selector and take over the target when it closes.
 * @param self Battle kernel.
 * @return -1 while the selection runs, 0 when it was canceled, 3 when the menu was opened instead, otherwise the
 *         button that chose the target.
 * TODO: My guess is that the third argument of the selector's start marks the sides that are lit up.
 */
s32 update_target_selection(BattleKernelFields* self);

/**
 * @brief Change the player's target and point the target marker at it.
 * @param self Battle kernel.
 * @param new_target New target; the nearest enemy is taken when it is null or not an enemy.
 * @param forced Nonzero to update the marker even when the target stays the same.
 */
void set_player_target(BattleKernelFields* self, BattleActor* new_target, s32 forced);

/**
 * @brief Let the player take over the previous or next party member, and move the marker, the camera and the target
 *        along.
 * @param self Battle kernel.
 */
void handle_member_switch(BattleKernelFields* self);

/**
 * @brief Start choosing the target of an item. The factors of the item decide which sides can be chosen and how far
 *        it reaches.
 * @param self Battle kernel.
 * @param item_number Number of the item, 1 to 3000.
 */
void start_item_target_selection(Battle21E2C0Object* self, s16 item_number);

/**
 * @brief Open the battle menu when its buttons are pressed and nothing forbids it.
 * @param self Battle kernel.
 * @return Whether the menu was opened.
 */
u8 try_open_menu(BattleKernelFields* self);

/**
 * @brief Run one frame of the fight for the player: loss timers, member switch, movement, attacks, target selection,
 *        camera and menu.
 * @param self Battle kernel.
 */
void update_battle_control(BattleKernelFields* self);

/**
 * @brief Close the battle's gauges, markers and menu when the fight ends. A full bonus gauge is lost when the party
 *        escaped.
 * @param self Battle kernel.
 */
void close_battle_interface(Battle21F1B0Object* self);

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

void* construct_battle_kernel(Battle220570Object* self);

#endif
