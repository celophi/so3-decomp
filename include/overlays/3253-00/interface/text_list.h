#ifndef SO3_OVERLAYS_3253_00_INTERFACE_TEXT_LIST_H
#define SO3_OVERLAYS_3253_00_INTERFACE_TEXT_LIST_H

#include "types.h"

struct Battle229BB0Object;
struct Battle229C30Object2;

/**
 * @brief Show or hide the widgets of the text list. The images above the numbers only appear for symbology.
 * @param self Text list.
 * @param is_shown One to show them.
 */
void set_text_list_shown(Battle229BB0Object* self, s32 is_shown);

/**
 * @brief Set the text list up with eight texts and numbers in two columns, all hidden.
 * @param self Text list.
 * @param windows Menu windows that own the list.
 * @return One on success, else zero.
 */
s32 init_text_list(Battle229C30Object2* self, void* windows);

#endif
