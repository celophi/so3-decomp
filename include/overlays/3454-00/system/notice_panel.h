#ifndef SO3_OVERLAYS_3454_00_SYSTEM_NOTICE_PANEL_H
#define SO3_OVERLAYS_3454_00_SYSTEM_NOTICE_PANEL_H

#include "types.h"

struct Battle1F8F80Owner;
struct Battle1F9740Object5;
struct Battle1F9DE0Object5;

/**
 * @brief Draw the background of the notice and the images of its header. Colors and images depend on the kind of the
 * notice.
 * @param self Notice panel.
 */
void draw_notice_panel(Battle1F8F80Owner* self);

/**
 * @brief Set the text, colors and size for the current line of a notice, and measure it.
 * @param self Notice panel.
 */
void set_notice_line(Battle1F9740Object5* self);

/**
 * @brief Take the next notice from the ring and list the lines it shows: a battle trophy, or name, HP, MP, elements
 * and items of an actor.
 * @param self Notice panel.
 * @return One when a notice was started, zero when there is none or the battle blocks it.
 */
s32 start_next_notice(Battle1F9DE0Object5* self);

#endif
