#ifndef SO3_OVERLAYS_3454_00_INTERFACE_EQUIPMENT_LIST_H
#define SO3_OVERLAYS_3454_00_INTERFACE_EQUIPMENT_LIST_H

#include "types.h"

class BattleEquipmentList;
struct Battle230570Object3;
struct BattleMenuWindows;

/**
 * @brief Show or hide the equipment list with all of its labels, names and images.
 * @param self Equipment list.
 * @param is_visible Nonzero to show the list.
 */
void set_equipment_list_visible(BattleEquipmentList* self, s8 is_visible);

/**
 * @brief Set up the list of the four equipment slots with a label and an item name for each.
 * @param self Equipment list.
 * @param owner Owner of the menu windows.
 * @return Nonzero on success.
 */
s32 init_equipment_list(Battle230570Object3* self, BattleMenuWindows* owner);

#endif
