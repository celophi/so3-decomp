#ifndef SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_CAMP_H
#define SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_CAMP_H

#include "types.h"
#include "overlays/lib/character.h"

struct BattleListPosition;
struct BattleListRow;
class BattleMenuWindows;

/**
 * @brief Look up a symbol in a character's list.
 * @param equipment Character equipment record.
 * @param character_id Character.
 * @param index Row of the list.
 * @param symbol Receives the symbol, may be null.
 * @return Whether the character knows a symbol there.
 */
static inline s32 find_symbol(LibCharacterEquipment* equipment, s32 character_id, s32 index, s32* symbol)
{
    s32 found;
    s32 result_index;
    s32 mastery;
    s32 remainder;
    s32 is_known = equipment->get_skill_mastery(character_id, index, &found, &mastery, &result_index, &remainder, 0);

    if (found == 0x11)
    {
        return 0;
    }

    if (symbol != 0)
    {
        *symbol = found;
    }

    return is_known;
}

/**
 * @brief Run the equipment page: choose a slot, an item type and an item, then equip what was changed.
 * @param self Menu windows.
 */
void update_equipment_page(BattleMenuWindows* self);

/**
 * @brief Run the item page: choose an item type and an item, then the target to use it on.
 * @param self Menu windows.
 */
void update_item_page(BattleMenuWindows* self);

/**
 * @brief Run the page of the tactical skills. Taunt closes the menu, Scan Enemy first asks for a target.
 * @param self Menu windows.
 */
void update_tactical_page(BattleMenuWindows* self);

/**
 * @brief Run the page on which the strategy of a party member is chosen.
 * @param self Menu windows.
 */
void update_strategy_page(BattleMenuWindows* self);

/**
 * @brief Run the symbology page: choose a spell, then its target.
 * @param self Menu windows.
 */
void update_symbology_page(BattleMenuWindows* self);

/**
 * @brief Hide the commands and let the player look at the targets, then return to the commands.
 * @param self Menu windows.
 */
void update_target_view(BattleMenuWindows* self);

/**
 * @brief Let the player choose one of the six menu commands.
 * @param self Menu windows.
 */
void update_command_page(BattleMenuWindows* self);

/**
 * @brief Open the menu: read the controlled member and let the commands slide in.
 * @param self Menu windows.
 */
void open_command_page(BattleMenuWindows* self);

/**
 * @brief Look up the texts for the factors of an equipped item.
 * @param self Menu windows.
 * @param texts Receives up to eight text numbers, zero after the last one.
 * @param slot Equipment slot.
 */
void get_equipped_factor_texts(BattleMenuWindows* self, u16* texts, s32 slot);

/**
 * @brief Sort the items of the chosen type, highest modification number first.
 * @param self Menu windows.
 */
void sort_item_records(BattleMenuWindows* self);

/**
 * @brief Sort the item types of the list by their sort order.
 * @param self Menu windows.
 */
void sort_item_types(BattleMenuWindows* self);

/**
 * @brief Look up the texts for the factors of an item in the item list, leaving out the factors that don't matter on
 *        this page.
 * @param self Menu windows.
 * @param texts Receives up to eight text numbers, zero after the last one.
 * @param index Row of the item list.
 */
void get_item_factor_texts(BattleMenuWindows* self, u16* texts, s32 index);

/**
 * @brief Store the tactical skills as they are set in the window, and remember the selected row.
 * @param self Menu windows.
 */
void store_tactical_skills(BattleMenuWindows* self);

/**
 * @brief Copy the member's tactical skills and learned auras into the window.
 * @param self Menu windows.
 */
void load_tactical_skills(BattleMenuWindows* self);

/**
 * @brief Work out what a row of the text list shows on the open page: a spell with its MP cost, an item type with its
 *        count, or a strategy.
 * @param self Menu windows.
 * @param row Receives the text number, the number behind it, the color and whether the row is current and usable.
 * @param index Row of the list.
 */
void get_list_row(BattleMenuWindows* self, BattleListRow* row, s32 index);

/**
 * @brief Remember where the list was left for the character. On the strategy page also set the chosen strategy.
 * @param self Menu windows.
 * @param chosen Chosen entry, one-based; zero or less when nothing was chosen.
 * @param first_row First row shown.
 * @param cell Cell the cursor was on.
 */
void remember_list_position(BattleMenuWindows* self, s32 chosen, s32 first_row, s32 cell);

/**
 * @brief Count the entries of the open page, and look up where the character left the list.
 * @param self Menu windows.
 * @param position Receives the number of entries, the first row and the cursor cell.
 */
void get_list_position(BattleMenuWindows* self, BattleListPosition* position);

#endif
