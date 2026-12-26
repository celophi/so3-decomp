#ifndef SO3_OVERLAYS_3253_00_INTERFACE_IMAGE_LIB_H
#define SO3_OVERLAYS_3253_00_INTERFACE_IMAGE_LIB_H

#include "types.h"

struct Battle22B6A0Object;
struct Battle22BA60Object6;
struct Battle22C360Object;
struct Battle22C790Object2;

/**
 * @brief Set the memory card slot window up and start it.
 * @param self Memory card slot window.
 * @param memory_card Memory card access, which tells the slots that can be used.
 * @param text_slot Resource slot of the texts.
 * @return One on success, else zero.
 */
s32 init_card_slot_window(Battle22B6A0Object* self, s32 memory_card, s32 text_slot);

/**
 * @brief Set the heading of a result page up. The second page has a number in its heading.
 * @param self Result heading.
 * @param layer Depth.
 * @param page Result page, 0 to 2.
 * @param level Number shown on page 1.
 * @param y Vertical position.
 * @return False when out of memory.
 * TODO: My guess is that the number is the level a character reached.
 */
bool init_result_heading(Battle22BA60Object6* self, s32 layer, s32 page, s32 level, float y);

/**
 * @brief Construct one glyph of a label.
 * @param self Glyph image.
 * @return The glyph image.
 */
void* init_glyph_image(void* self);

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
bool init_result_line(Battle22C360Object* self, s32 layer, s32 heading, s32 text_slot, s32 text, void* counter, float y);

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
bool init_result_number(Battle22C790Object2* self, float y, s32 layer, s32 label, s32 number, void* counter);

#endif
