#ifndef SO3_OVERLAYS_3454_00_INTERFACE_ITEM_LIST_H
#define SO3_OVERLAYS_3454_00_INTERFACE_ITEM_LIST_H

#include "types.h"

struct Battle226C00Object;
struct Battle226F00Object6;
struct Battle226F00Object7;
struct Battle227340Object;
struct Battle2273A0Object;
struct Battle227580Object2;

/**
 * @brief Open the item list with room for the item's name and up to ten rows. It stands in the middle, or on the
 *        right for equipment.
 * @param self Item list.
 * @param parent List that opens it.
 * @param starts_at_parent Nonzero to let the cursor start from the parent's cursor.
 * @param item_type Item type whose name sets the width.
 * @param entry_count Number of items.
 * @param for_equipment Whether the list belongs to the equipment page.
 */
void open_item_list(Battle226C00Object* self, void* parent, s8 starts_at_parent, u16 item_type, s32 entry_count, u8 for_equipment);

/**
 * @brief Put a cursor at a position at once, without letting it move there.
 * @param self Cursor of a list.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
void snap_list_cursor(Battle227340Object* self, float x, float y);

/**
 * @brief Work out where on the screen the cursor of a list is.
 * @param self List.
 * @param point Receives the position.
 */
void get_list_cursor_position(Battle226F00Object6* self, Battle226F00Object7* point);

/**
 * @brief Set a point to zero.
 * @param self Point.
 * @return The point.
 */
void* clear_point(Battle2273A0Object* self);

/**
 * @brief Set the opacity of a list's cursor.
 * @param self List.
 * @param alpha Opacity, 128 for opaque.
 */
void set_list_cursor_alpha(Battle226F00Object6* self, float alpha);

/**
 * @brief Set the item list up with its eleven names, cursor and scroll bar, all hidden.
 * @param self Item list.
 * @param windows Menu windows that own the list.
 * @return One on success, else zero.
 */
s32 init_item_list(Battle227580Object2* self, void* windows);

/** Store the byte at receiver offset 0x3D. */
void func_00227330(void* object, u8 value);

/** Return the receiver address at byte offset 0x20. */
const float* get_transform_translation(const void* object);

#endif
