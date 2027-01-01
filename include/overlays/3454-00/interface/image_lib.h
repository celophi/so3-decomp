#ifndef SO3_OVERLAYS_3454_00_INTERFACE_IMAGE_LIB_H
#define SO3_OVERLAYS_3454_00_INTERFACE_IMAGE_LIB_H

#include "types.h"

class BattleCardSlotWindow;
class BattleResultHeading;
class BattleResultLine;
class BattleResultNumber;
struct LibSystemSaveTask;

/**
 * @brief Set the memory card slot window up and start it.
 * @param self Memory card slot window.
 * @param save_task Save task, which tells the slots that hold a card.
 * @param text_slot Resource slot of the texts.
 * @return One on success, else zero.
 */
s32 init_card_slot_window(BattleCardSlotWindow* self, LibSystemSaveTask* save_task, u32 text_slot);

/**
 * @brief Set the heading of a result page up. The second page has a number in its heading.
 * @param self Result heading.
 * @param layer Depth.
 * @param page Result page, 0 to 2.
 * @param number Number of levels gained, shown on page 1.
 * @param y Vertical position.
 * @return False when out of memory.
 */
bool init_result_heading(BattleResultHeading* self, s32 layer, s32 page, s32 number, float y);

/**
 * @brief Set a line of a result page up.
 * @param self Result line.
 * @param layer Depth.
 * @param heading Small heading above the lines, 0 for none.
 * @param text_slot Resource slot of the texts.
 * @param text Text number.
 * @param counter Counts the animations that ended.
 * @param y Vertical position.
 * @return False when out of memory.
 */
bool init_result_line(BattleResultLine* self, s32 layer, s32 heading, u32 text_slot, s32 text, s32* counter, float y);

/**
 * @brief Set a number with its label up for a result page.
 * @param self Result number.
 * @param y Vertical position.
 * @param layer Depth.
 * @param label Which label stands above the number.
 * @param number Number to show.
 * @param counter Counts the animations that ended.
 * @return False when out of memory.
 */
bool init_result_number(BattleResultNumber* self, float y, s32 layer, s32 label, s32 number, s32* counter);

#endif
