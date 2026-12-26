#ifndef SO3_OVERLAYS_3454_00_INTERFACE_ITEM_LIST_H
#define SO3_OVERLAYS_3454_00_INTERFACE_ITEM_LIST_H

#include "types.h"
#include "overlays/3454-00/battle_widgets.h"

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
void open_item_list(BattleCampItemList* self, BattleMenuList* parent, s8 starts_at_parent, u16 item_type, s32 entry_count, u8 for_equipment);

/**
 * @brief Put a cursor at a position at once, without letting it move there.
 * @param self Cursor of a list.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
void snap_list_cursor(LibMovingWidget* self, float x, float y);

/**
 * @brief Work out where on the screen the cursor of a list is.
 * @param self List.
 * @param point Receives the position.
 */
void get_list_cursor_position(const BattleMenuList* self, BattleScreenPoint* point);

/**
 * @brief Set the opacity of a list's cursor.
 * @param self List.
 * @param alpha Opacity, 128 for opaque.
 */
void set_list_cursor_alpha(BattleMenuList* self, float alpha);

/**
 * @brief Set the item list up with its eleven names, cursor and scroll bar, all hidden.
 * @param self Item list.
 * @param windows Menu windows that own the list.
 * @return One on success, else zero.
 */
s32 init_item_list(BattleCampItemList* self, BattleMenuWindows* windows);

/**
 * @brief Turn a widget on or off.
 * @param widget Widget.
 * @param is_enabled One to draw the widget.
 */
void set_widget_enabled(LibWidget* widget, u8 is_enabled);

/**
 * @brief Get the position of a transform.
 * @param transform Transform.
 * @return Position.
 */
const LibVector4* get_transform_translation(const LibPositionTransform& transform);

#endif
