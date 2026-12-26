#ifndef SO3_OVERLAYS_3454_00_SYSTEM_NOTICE_PANEL_H
#define SO3_OVERLAYS_3454_00_SYSTEM_NOTICE_PANEL_H

#include "types.h"

class BattleNoticePanel;
class BattleNoticePanel;
class BattleNoticePanel;

/**
 * @brief Draw the background of the notice and the images of its header. Colors and images depend on the kind of the
 * notice.
 * @param self Notice panel.
 */
void draw_notice_panel(BattleNoticePanel* self);

/**
 * @brief Set the text, colors and size for the current line of a notice, and measure it.
 * @param self Notice panel.
 */
void set_notice_line(BattleNoticePanel* self);

/**
 * @brief Take the next notice from the ring and list the lines it shows: a battle trophy, or name, HP, MP, elements
 * and items of an actor.
 * @param self Notice panel.
 * @return One when a notice was started, zero when there is none or the battle blocks it.
 */
s32 start_next_notice(BattleNoticePanel* self);

#endif
