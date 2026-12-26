#ifndef SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_KERNEL_H
#define SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_KERNEL_H

#include "types.h"
#include "overlays/lib/clip_region.h"

struct Battle21C310Object3;
class BattleVersusPause;
struct Battle21CBF0Object2;
struct Battle21CC20Object10;
class BattlePlayerActor;
struct Battle21CF80Object;
class Battle21CF80Object2;
class FieldVec4A;
struct Battle21D180Object7;
class BattleActor;
struct Battle21D680Object;
struct Battle21D990Object2;
struct Battle21DCB0Object2;
class BattleActor;
struct Battle21DE40Object9;
struct Battle21E2C0Object;
struct Battle21E410Object;
struct Battle21E570Object2;
struct Battle21E710Object6;
struct Battle21F1B0Object;
struct Battle220570Object;
class BattlePlayerActor;

class Battle21CA70Object;
struct LibTextWidget;

/** Pause screen of a versus battle, with vtable D_15D360 in main data. */
class BattleVersusPause : public LibListObject
{
public:
    BattleVersusPause();

    virtual ~BattleVersusPause();

    /** Run the pause of a versus battle: wait for a player to pause, show the blinking texts, then resume, or quit */
    virtual void update();

    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    LibTextWidget* unk28[2];
    Battle21CA70Object* unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    float unk40;
    u16 unk44;
    u8 unk46[0x2];
};

/**
 * @brief Darken the screen behind the versus pause.
 * @param self Pause of a versus battle; it keeps the fade, or 0 when it could not be made.
 */
void create_pause_fade(Battle21C310Object3* self);

/**
 * @brief Forget how long a player's attack buttons were held, and ignore them until they are released.
 * @param kernel Battle kernel.
 * @param player Player, 0 or 1.
 */
void reset_attack_input(Battle21CBF0Object2* kernel, void* player);

/**
 * @brief Turn a player's light and heavy attack buttons into short and long presses and hand them to the actor. A
 *        button held for less than 11 frames counts as short when it is released.
 * @param self Battle kernel.
 * @param slot Player, 0 or 1.
 * @param actor Actor the player controls.
 */
void handle_attack_buttons(Battle21CC20Object10* self, s32 slot, BattlePlayerActor* actor);

/**
 * @brief Start a dodge when the stick points backwards or sideways from the way the actor faces.
 * @param self Battle kernel.
 * @param actor Actor to move.
 * @param stick Direction of the stick, relative to the camera.
 * @return One when a dodge was started, else zero.
 */
s32 try_dodge(Battle21CF80Object* self, Battle21CF80Object2* actor, FieldVec4A* stick);

/**
 * @brief Move an actor by a player's stick or direction buttons, and start a dodge when the player asks for one.
 * @param self Battle kernel.
 * @param index Player, 0 or 1.
 * @param actor Actor the player controls.
 */
void handle_movement_input(Battle21D180Object7* self, s32 index, BattleActor* actor);

/**
 * @brief Check whether the battle is decided, and store its outcome.
 * @param self Battle kernel.
 * @return Whether the battle is over.
 */
bool battle_check_outcome(Battle21D680Object* self);

/**
 * @brief Run the target selector of a player and take over the target when it closes.
 * @param self Battle kernel.
 * @param player Player, 0 or 1.
 * @param member Actor the player controls.
 * @return -1 while the selection runs, 0 when it was canceled, 3 when the menu was opened instead, otherwise the
 *         button that chose the target.
 * TODO: My guess is that the third argument of the selector's start marks the sides that are lit up.
 */
s32 update_target_selection(Battle21D990Object2* self, s32 player, void* member);

/**
 * @brief Change the target of a player and point the target marker at it.
 * @param self Battle kernel.
 * @param player Player, 0 or 1.
 * @param member Actor the player controls.
 * @param new_target New target; the nearest opponent is taken when it is zero or on the member's own side.
 * @param forced Nonzero to update the marker even when the target stays the same.
 */
void set_player_target(Battle21DCB0Object2* self, s32 player, BattleActor* member, s32 new_target, s32 forced);

/**
 * @brief Let the player take over the previous or next party member, and move the marker, the camera and the target
 *        along.
 * @param self Battle kernel.
 */
void handle_member_switch(Battle21DE40Object9* self);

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
u8 try_open_menu(Battle21E410Object* self);

/**
 * @brief Run the target selection of a player who chooses targets by hand, and attack the target once it is chosen.
 * @param self Battle kernel.
 * @param player Player, 0 or 1.
 * @param member Actor the player controls.
 */
void update_attack_target_selection(Battle21E570Object2* self, s32 player, BattlePlayerActor* member);

/**
 * @brief Run one frame of the fight for the players: loss timers, member switch, movement, attacks, target selection,
 *        camera and menu.
 * @param self Battle kernel.
 */
void update_battle_control(Battle21E710Object6* self);

/**
 * @brief Close the battle's gauges, markers and menu when the fight ends. A full bonus gauge is lost when the party
 *        escaped.
 * @param self Battle kernel.
 */
void close_battle_interface(Battle21F1B0Object* self);

/**
 * @brief Create the battle's gauges, markers and target selectors, and give each player a first target.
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
