#ifndef SO3_OVERLAYS_3253_00_INTERFACE_BONUS_ANNOUNCEMENT_H
#define SO3_OVERLAYS_3253_00_INTERFACE_BONUS_ANNOUNCEMENT_H

#include "types.h"

struct Battle23FC00Window;
struct Battle240D80Window;
struct Battle241C20Object2;
struct Battle242030Object;
struct Battle242570Object5;
class BattleActor;
class BattleBonusAnnouncement;

/**
 * @brief Show a word above an actor, when an entry is free.
 * @param popups Word popups.
 * @param actor Actor.
 * @param kind Word, 0 to 4; 4 is the length of a chain.
 * @param number Number shown with a chain.
 * @param level Color of a chain, limited to 4.
 */
void add_word_popup(s32 popups, BattleActor* actor, s32 kind, s16 number, s32 level);

/**
 * @brief Show a word above an actor, when an entry is free.
 * @param popups Word popups.
 * @param actor Actor.
 * @param kind Word, 0 to 3.
 */
void add_word_popup(s32 popups, BattleActor* actor, s32 kind);

/**
 * @brief Draw the two halves of the banner that slide together when a new bonus is won, with fading copies behind them.
 * @param self Bonus announcement.
 * @param buffer Packet buffer to write to.
 */
void draw_bonus_banner(Battle23FC00Window* self, s32 buffer);

/**
 * @brief Draw the title above the list of the active bonuses.
 * @param self Bonus announcement.
 * @param buffer Packet buffer to write to.
 */
void draw_bonus_title(BattleBonusAnnouncement* self, s32 buffer);

/**
 * @brief Draw a bar and a text for each active bonus, and the closing line of a new bonus.
 * @param self Bonus announcement.
 * @param buffer Packet buffer to write to.
 */
void draw_bonus_rows(Battle240D80Window* self, s32 buffer);

/**
 * @brief Run the announcement of a new bonus: sound and vibration, slide the banner in, then wait for a button.
 * @param announcement Bonus announcement.
 * @return One when the announcement is over, else zero.
 */
u8 update_new_bonus(Battle241C20Object2* announcement);

/**
 * @brief Run the list of the active bonuses at the start of a battle: wait, fade in, stay for a while, fade out.
 * @param self Bonus announcement.
 * @return One when the list is over, else zero.
 */
u8 update_active_bonuses(Battle242030Object* self);

/**
 * @brief Set up the announcement with one text for each bonus the party has.
 * @param self Bonus announcement.
 * @param is_new_bonus Nonzero for a bonus that was just won, 0 for the list at the start of a battle.
 * @return Nonzero on success.
 */
s32 init_bonus_announcement(Battle242570Object5* self, s32 is_new_bonus);

#endif
