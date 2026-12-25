#ifndef SO3_OVERLAYS_3454_00_SYSTEM_MEMBER_PANELS_H
#define SO3_OVERLAYS_3454_00_SYSTEM_MEMBER_PANELS_H

#include "types.h"

class BattleActor;
class BattleStatusPanel;
struct LibCharacterRecord;

/**
 * @brief Shake the portrait of a member and tint its panel for 30 ticks.
 * @param self Member panels.
 * @param actor Member that took damage.
 */
void shake_member_panel(BattleStatusPanel* self, void* actor);

/**
 * @brief Draw the glowing icon of the player who controls a member. It is used in versus battles.
 * @param self Member panels.
 * @param member Place of the member.
 * @param buffer Packet to write to.
 * @param actor Actor whose controller selects the icon and its color.
 * TODO: My guess is that the icon shows the player's number.
 */
void draw_member_player_icon(BattleStatusPanel* self, s32 member, s32 buffer, BattleActor* actor);

/**
 * @brief Watch a member's strategy, and float a sign over the member's head when it changes to or from strategy 5.
 * @param self Member panels.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 * TODO: My guess is that the sign tells that the member is set to manual or back to automatic.
 */
void draw_strategy_sign(BattleStatusPanel* self, s32 index, s32 buffer);

void draw_member_manual_sign(BattleStatusPanel* self, s32 member, s32 buffer);

/**
 * @brief Draw the escape sign on a member's panel. It stands still once the member is out of the battle and blinks
 * before that.
 * @param self Member panels.
 * @param member Place of the member.
 * @param buffer Packet to write to.
 */
void draw_member_escape_sign(BattleStatusPanel* self, s32 member, s32 buffer);

/**
 * @brief Draw an icon for each condition a member suffers from: paralysis, petrification, freeze, silence, confusion
 * and poison.
 * @param self Member panels.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 * @param actor Member.
 */
void draw_member_conditions(BattleStatusPanel* self, s32 index, s32 buffer, BattleActor* actor);

/**
 * @brief Draw HP, MP and fury of a member as numbers. The color shows a low or empty value.
 * @param self Member panels.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 */
void draw_member_numbers(BattleStatusPanel* self, s32 index, s32 buffer);

/**
 * @brief Draw the bars for HP, MP and fury of a member, with the part that was just lost and their labels.
 * @param self Member panels.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 */
void draw_member_bars(BattleStatusPanel* self, s32 index, s32 buffer);

/**
 * @brief Draw the face of a member. It shakes after damage, turns gray when the member is down and glows when it is
 * the shown target.
 * @param self Member panels.
 * @param member Place of the member.
 * @param buffer Packet to write to.
 * @param record Record of the member.
 * @param actor Actor of the member.
 */
void draw_member_portrait(BattleStatusPanel* self, s32 member, s32 buffer, LibCharacterRecord* record, s32 actor);

/**
 * @brief Draw a red gradient behind a member's panel that fades with the time since the damage.
 * @param self Member panels.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 */
void draw_member_damage_tint(BattleStatusPanel* self, s32 index, s32 buffer);

/**
 * @brief Draw the glow and the frame of the controlled member's panel, and slide them when another member is chosen.
 * @param self Member panels.
 * @param member Place of the controlled member.
 * @param buffer Packet to write to.
 */
void draw_controlled_member_frame(BattleStatusPanel* self, s32 member, s32 buffer);

/**
 * @brief Fill the current packet with the panels of all three members.
 * @param self Member panels.
 */
void draw_member_panels(BattleStatusPanel* self);

#endif
