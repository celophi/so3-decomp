#ifndef SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_CAMP_H
#define SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_CAMP_H

#include "types.h"

struct Battle221C10Object3;
struct Battle2225D0Object6;
struct Battle222BC0Object6;
struct Battle222F80Object6;
struct Battle223260Object2;
struct Battle223730Object2;
struct Battle223D70Object4;
struct Battle223F20Object2;
struct Battle223F20Object5;
struct Battle224090Object3;
struct Battle224120Object5;
struct Battle2241D0Object;
struct Battle2241D0Object4;
struct Battle224340Object5;
struct Battle224500Object5;
struct Battle224630Object4;
struct Battle224630Object5;
struct Battle224920Object6;
struct Battle2249E0Object4;
struct Battle2249E0Object5;
struct BattleMenuWindows;

/**
 * @brief Run the equipment page: choose a slot, an item type and an item, then equip what was changed.
 * @param self Menu windows.
 */
void update_equipment_page(Battle221C10Object3* self);

/**
 * @brief Run the item page: choose an item type and an item, then the target to use it on.
 * @param self Menu windows.
 */
void update_item_page(Battle2225D0Object6* self);

/**
 * @brief Run the page of the tactical skills. Taunt closes the menu, Scan Enemy first asks for a target.
 * @param self Menu windows.
 */
void update_tactical_page(Battle222BC0Object6* self);

/**
 * @brief Run the page on which the strategy of a party member is chosen.
 * @param self Menu windows.
 */
void update_strategy_page(Battle222F80Object6* self);

/**
 * @brief Run the symbology page: choose a spell, then its target.
 * @param self Menu windows.
 */
void update_symbology_page(Battle223260Object2* self);

/**
 * @brief Hide the commands and let the player look at the targets, then return to the commands.
 * @param self Menu windows.
 */
void update_target_view(Battle223730Object2* self);

/**
 * @brief Let the player choose one of the six menu commands.
 * @param windows Menu windows.
 */
void update_command_page(void* windows);

/**
 * @brief Open the menu: read the controlled member and let the commands slide in.
 * @param self Menu windows.
 */
void open_command_page(Battle223D70Object4* self);

/**
 * @brief Look up the texts for the factors of an equipped item.
 * @param windows Menu windows.
 * @param texts Receives up to eight text numbers, zero after the last one.
 * @param slot Equipment slot.
 */
void get_equipped_factor_texts(Battle223F20Object5* windows, Battle223F20Object2* texts, s32 slot);

/**
 * @brief Sort the items of the chosen type, highest modification number first.
 * @param self Menu windows.
 */
void sort_item_records(Battle224090Object3* self);

/**
 * @brief Sort the item types of the list by their sort order.
 * @param self Menu windows.
 */
void sort_item_types(Battle224120Object5* self);

/**
 * @brief Look up the texts for the factors of an item in the item list, leaving out the factors that don't matter on
 *        this page.
 * @param self Menu windows.
 * @param texts Receives up to eight text numbers, zero after the last one.
 * @param record Row of the item list; the function then reuses it for the item record.
 */
void get_item_factor_texts(Battle2241D0Object4* self, Battle2241D0Object* texts, s32 record);

/**
 * @brief Store the tactical skills as they are set in the window, and remember the selected row.
 * @param self Menu windows.
 */
void store_tactical_skills(Battle224340Object5* self);

/**
 * @brief Copy the member's tactical skills and learned auras into the window.
 * @param self Menu windows.
 */
void load_tactical_skills(Battle224500Object5* self);

/**
 * @brief Work out what a row of the text list shows on the open page: a spell with its MP cost, an item type with its
 *        count, or a strategy.
 * @param self Menu windows.
 * @param row Receives the text number, the number behind it, the color and whether the row is current and usable.
 * @param index Row of the list.
 */
void get_list_row(Battle224630Object4* self, Battle224630Object5* row, s32 index);

/**
 * @brief Remember where the list was left for the character. On the strategy page also set the chosen strategy.
 * @param self Menu windows.
 * @param chosen Chosen entry, one-based; zero or less when nothing was chosen.
 * @param first_row First row shown.
 * @param cell Cell the cursor was on.
 */
void remember_list_position(Battle224920Object6* self, s32 chosen, u32 first_row, u16 cell);

/**
 * @brief Count the entries of the open page, and look up where the character left the list.
 * @param self Menu windows.
 * @param position Receives the number of entries, the first row and the cursor cell.
 */
void get_list_position(Battle2249E0Object4* self, Battle2249E0Object5* position);

/**
 * @brief Create the six windows of the battle menu, place them one behind the other and queue them for display.
 * @param self Menu windows.
 * @param text_slot Resource slot of the battle texts.
 * @param base Depth of the first window.
 * @param clear Nonzero to forget the remembered cursor positions.
 * @return One on success, or zero when the memory for the positions or a window is missing.
 */
s32 init_menu_windows(BattleMenuWindows* self, s32 text_slot, u32 base, s32 clear);

#endif
