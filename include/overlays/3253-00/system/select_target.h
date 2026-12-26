#ifndef SO3_OVERLAYS_3253_00_SYSTEM_SELECT_TARGET_H
#define SO3_OVERLAYS_3253_00_SYSTEM_SELECT_TARGET_H

#include "types.h"

struct Battle20DE80Cursor;
struct Battle20EB20Object6;
struct Battle20EB20Object7;
struct Battle20EFD0Object2;
struct Battle210530Object2;
class BattleTargetSelector;

/**
 * @brief Draw the bar behind the name of the target. Color and icon show the side of the target.
 * @param self Target selector.
 * @param buffer Packet to write to.
 */
void draw_target_name_bar(BattleTargetSelector* self, s32 buffer);

/**
 * @brief Draw an image and an arrow with moving colors over every target on the screen.
 * @param self Target selector.
 * @param buffer Packet to write to.
 */
void draw_target_cursors(Battle20DE80Cursor* self, s32 buffer);

/**
 * @brief Find the screen places of the targets, draw their cursors and the name bar, and move the texts along.
 * @param self Target selector.
 */
void draw_target_selector(Battle20EB20Object6* self);

/**
 * @brief Multiply all colors of an actor's model by one factor.
 * @param self Target selector; unused.
 * @param actor Actor to change.
 * @param brightness Factor, one for the normal colors.
 */
void set_target_brightness(void* self, Battle20EB20Object7* actor, float brightness);

/**
 * @brief Give all actors that could be chosen their normal colors back.
 * @param self Target selector.
 */
void reset_target_brightness(BattleTargetSelector* self);

/**
 * @brief Move the selection to the nearest actor in the direction of the pressed button. A selection that is down
 * moves to the nearest other actor.
 * @param self Target selector.
 */
void move_target_selection(Battle20EFD0Object2* self);

/**
 * @brief Close the selector once a result is there: store the chosen targets and clear every highlight.
 * @param self Target selector.
 */
void finish_target_selection(BattleTargetSelector* self);

/**
 * @brief List the actors that the current mode allows, select the first target and highlight it.
 * @param self Target selector.
 */
void list_selectable_targets(Battle210530Object2* self);

/**
 * @brief Go to the next or previous allowed mode: one or all targets of the party, the enemies or both.
 * @param self Target selector.
 */
void step_target_mode(BattleTargetSelector* self);

#endif
