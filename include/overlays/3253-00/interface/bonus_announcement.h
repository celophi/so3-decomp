#ifndef SO3_OVERLAYS_3253_00_INTERFACE_BONUS_ANNOUNCEMENT_H
#define SO3_OVERLAYS_3253_00_INTERFACE_BONUS_ANNOUNCEMENT_H

#include "types.h"

class BattleBonusAnnouncement;
struct Battle240D80Window;
struct Battle241C20Object2;
class BattleBonusAnnouncement;
struct Battle242570Object5;
class BattleActor;
class BattleBonusAnnouncement;

/**
 * @brief Show a word above an actor, when an entry is free.
 * @param popups Word popups.
 * @param actor Actor.
 * @param kind Word, 0 to 3.
 */
void add_word_popup(s32 popups, BattleActor* actor, s32 kind);

/**
 * @brief Show a word above an actor, when an entry is free.
 * @param popups Word popups.
 * @param actor Actor.
 * @param kind Word, 0 to 3.
 */
void add_word_popup(s32 popups, BattleActor* actor, s32 kind);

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
 * @brief Set up the announcement with one text for each bonus the party has.
 * @param self Bonus announcement.
 * @param is_new_bonus Nonzero for a bonus that was just won, 0 for the list at the start of a battle.
 * @return Nonzero on success.
 */
s32 init_bonus_announcement(Battle242570Object5* self, s32 is_new_bonus);

#endif
