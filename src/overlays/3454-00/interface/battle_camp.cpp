#include "overlays/3454-00/interface/battle_camp.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/characters/equip_change.h"
#include "overlays/3454-00/interface/battle_kernel.h"
#include "overlays/3454-00/interface/command_list.h"
#include "overlays/3454-00/interface/equipment_list.h"
#include "overlays/3454-00/interface/item_list.h"
#include "overlays/3454-00/interface/tactical_skill_window.h"
#include "overlays/3454-00/interface/text_list.h"
#include "overlays/3454-00/battle_widgets.h"
#include "overlays/3454-00/battle_items.h"

class BattleEquipmentChange;

class BattlePlayerActor;

struct BattleMenuWindows;

/** Text numbers of a range of item factors. */
struct BattleFactorTextRange
{
    u16 first_factor;
    u16 first_text;
};

extern u8 g_menu_command_widths[8];
extern BattleFactorTextRange g_last_factor_text_range[];

s32 func_004C6910(void* object0, s32 value1);

void func_461830(void* embedded, void* adjusted);

s32 func_00408200(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32* value5, s32* value6, s32 value7, float* value8, s32 value9, s32 value10);

/**
 * @brief Read the first controller and run the page of the battle menu that is open.
 * @param self Menu windows.
 */
void update_menu_windows(BattleMenuWindows* self)
{
    if (self->step != MENU_CLOSED && g_field_runtime->visible != 0 && g_field_runtime->updates_enabled != 0)
    {
        FieldRuntime* runtime = g_field_runtime;
        self->held_buttons = runtime->inputs[0].held;
        self->pressed_buttons = runtime->inputs[0].pressed;
        self->repeated_buttons = runtime->inputs[0].repeated;

        switch (self->step)
        {
        case MENU_OPENING:
            open_command_page(self);
            break;
        case MENU_CLOSING:
            if (self->page_step == 0)
            {
                self->commands->set_state(COMMAND_LIST_CLOSING);
                self->is_closed = 1;
                self->page_step++;
            }
            else if (is_equal(self->commands->state, COMMAND_LIST_IDLE))
            {
                self->step = MENU_CLOSED;
                self->page_step = 0;
                g_battle->app->kernel->can_switch_member = 1;
            }

            break;
        case MENU_COMMANDS:
            update_command_page(self);
            break;
        case MENU_TARGET_VIEW:
            update_target_view(self);
            break;
        case MENU_SYMBOLOGY:
            update_symbology_page(self);
            break;
        case MENU_TACTICAL_SKILLS:
            update_tactical_page(self);
            break;
        case MENU_STRATEGY:
            update_strategy_page(self);
            break;
        case MENU_ITEMS:
            update_item_page(self);
            break;
        case MENU_EQUIPMENT:
            update_equipment_page(self);
            break;
        }

        s32 sound = self->pending_sound;

        if (sound >= 0)
        {
            resident_sound_play(g_sound, sound, 0, 0, 0x7F, 0x40, 0);
            self->pending_sound = -1;
        }
    }
    else
    {
        self->repeated_buttons = 0;
        self->pressed_buttons = 0;
        self->held_buttons = 0;
    }
}

/**
 * @brief Return the selected battle member.
 * @param index Member index.
 * @return Battle member.
 */
static inline BattlePlayerActor* member_at(s32 index)
{
    return (BattlePlayerActor*)g_battle->app->characters->actors[index];
}

/**
 * @brief Read the records of the member the player controls, and which commands the member can't use.
 * @param self Menu windows.
 */
static inline void read_controlled_member(BattleMenuWindows* self)
{
    self->member = g_battle->status->controlled_member;
    BattlePlayerActor* member = member_at(self->member);
    self->character = member->record;
    self->equipment = (LibCharacterEquipment*)member->get_equipment();
    self->blocked_for_member = member->disabled_menu_commands;
    self->blocked_commands = self->blocked_for_all | self->blocked_for_member;
}

/**
 * @brief Store an equipped item after validating the equipment checksum.
 * @param equipment Character equipment record.
 * @param slot Slot index.
 * @param item_id Item ID.
 */
static inline void store_equipment_item(LibCharacterEquipment* equipment, s32 slot, s16 item_id)
{
    if (equipment->equipment_checksum != (equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                      (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]))))
    {
        return;
    }

    if (slot < 0)
    {
        return;
    }

    if (slot > (equipment->encoded_slot_limit ^ 0x7E93))
    {
        return;
    }

    equipment->encoded_equipment_ids[slot] = item_id ^ 0x7E93;
    equipment->equipment_checksum = equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]));
}

/**
 * @brief Close the item list.
 * @param list Item list.
 */
static inline void close_items(BattleCampItemList* list)
{
    list->step = LIST_CLOSING;
    list->returns_to_parent = 0;
}

/**
 * @brief Open the text list in the corner of the screen.
 * @param list Text list.
 * @param shows_cost_labels Whether the rows show MP costs.
 * @param opens_idle Whether the list only shows the rows and leaves the choice to the item list in front of it.
 */
static inline void open_text_list(BattleTextList* list, s8 shows_cost_labels, s32 opens_idle)
{
    list->parent_list = 0;
    list->starts_at_parent = 0;
    list->max_text_width = 245.0f;
    list->shows_cost_labels = shows_cost_labels;
    list->opens_idle = opens_idle;
    list->step = LIST_OPENING;
    list->visible = 1;
    list->clear_choice();
}

/**
 * @brief Close the text list.
 * @param list Text list.
 */
static inline void close_text_list(BattleTextList* list)
{
    list->returns_to_parent = 0;
    list->step = LIST_CLOSING;
}

/**
 * @brief Make the cursor of the equipment list opaque.
 * @param list Equipment list.
 */
static inline void show_equipment(BattleEquipmentList* list)
{
    list->list_cursor.alpha = 128.0f;
    list->list_cursor.needs_redraw = 1;
}

/**
 * @brief Return to the equipment list.
 * @param list Equipment list.
 */
static inline void resume_equipment(BattleEquipmentList* list)
{
    list->step = LIST_CHOOSING;
    list->clear_choice();
}

/**
 * @brief Run the equipment page: choose a slot, an item type and an item, then equip what was changed.
 * @param self Menu windows.
 */
void update_equipment_page(BattleMenuWindows* self)
{
    ItemCreationAllocationRecord* items[100];

    switch ((u32)self->page_step)
    {
    case 0:
    {
        self->page_kind = MENU_PAGE_EQUIPMENT;
        self->commands->set_state(COMMAND_LIST_LEAVING);
        read_controlled_member(self);

        for (s32 i = 0; i < 4; i++)
        {
            self->previous_equipment[i] = self->new_equipment[i] = equipment_item_id(self->equipment, i);
        }

        BattleEquipmentList* list = self->equipment_list;
        list->step = LIST_OPENING;
        list->visible = 1;
        list->clear_choice();
        self->page_step++;
        break;
    }
    case 1:
        if (is_equal(self->text_list->step, LIST_IDLE) && is_equal(self->item_list->step, LIST_IDLE))
        {
            if (self->equipment_list->chosen_entry == 0 || self->is_page_interrupted != 0)
            {
                self->has_changed_equipment = 0;

                for (s32 i = 0; i < 4; i++)
                {
                    if (self->new_equipment[i] != self->previous_equipment[i])
                    {
                        store_equipment_item(self->equipment, i, self->new_equipment[i]);
                        self->has_changed_equipment = 1;
                    }
                }

                if (self->has_changed_equipment != 0)
                {
                    lib_character_recalculate_stats(self->character, self->equipment, 0, -1);
                    BattleEquipmentChange* equipment_change = new (0) BattleEquipmentChange;

                    if (equipment_change != 0)
                    {
                        BattlePlayerActor* member = (BattlePlayerActor*)g_battle->app->characters->actors[g_battle->status->controlled_member];

                        if (start_equipment_change((BattleEquipmentChange*)equipment_change, (BattlePlayerActor*)member) != 0)
                        {
                            g_update_list->append_node(equipment_change, -1);
                        }
                        else
                        {
                            equipment_change->destroy();
                        }

                        self->blocked_for_all |= 1 << MENU_COMMAND_EQUIPMENT;
                        self->blocked_commands |= 1 << MENU_COMMAND_EQUIPMENT;

                        if (member->has_tactical_skill() == 0 || g_battle->status->unk07_bits.commands_on_cooldown & 2)
                        {
                            self->blocked_commands |= 1 << MENU_COMMAND_TACTICAL_SKILLS;
                        }
                        else
                        {
                            self->blocked_commands &= ~(1 << MENU_COMMAND_TACTICAL_SKILLS);
                        }

                        self->commands->set_blocked_commands(self->blocked_commands);
                    }
                }

                self->equipment_list->step = LIST_CLOSING;
                self->commands->set_state(COMMAND_LIST_RETURNING);
                self->page_step++;
            }
            else if (self->equipment_list->chosen_entry > 0)
            {
                self->equipment_slot = self->equipment_list->chosen_entry - 1;
                self->page_step += 2;
            }
        }

        break;
    case 2:
        if ((self->has_changed_equipment == 0 || g_battle->status->unk08_bits.is_changing_equipment == 0) && is_equal(self->commands->state, COMMAND_LIST_IDLE))
        {
            self->step = MENU_COMMANDS;
            self->page_step = 0;
            g_battle->app->kernel->can_switch_member = 1;
        }

        break;
    case 3:
    {
        self->item_type_count = 0;
        u8 category = self->equipment_slot < 3 ? self->equipment_slot : 2;
        u16 user_mask = 1 << (lib_character_id(self->character) - 1);
        const ItemCreationCategoryDefinition* definition = g_item_catalog;
        BattleMenuItemType* entry = self->item_types;
        const ItemCreationCategoryRecord* stack = g_game_state->item_types;

        for (s32 i = 0; i < ITEM_TYPE_COUNT; i++, definition++, stack++)
        {
            if (stack->inventory_count > 0 && definition->category == category && definition->equipment_mask & user_mask)
            {
                entry->item_type = stack->catalog_index + 1;
                entry->sort_order = g_item_catalog[stack->catalog_index].sort_order;
                entry->count = stack->inventory_count;
                entry++;
                self->item_type_count++;
            }
        }

        sort_item_types(self);
        BattleTextList* list = self->text_list;
        list->parent_list = self->equipment_list;
        list->starts_at_parent = 1;
        list->max_text_width = 245.0f;
        list->shows_cost_labels = 0;
        list->opens_idle = 0;
        list->step = LIST_OPENING;
        list->visible = 1;
        list->clear_choice();
        self->page_step++;
        break;
    }
    case 4:
    {
        s32 choice;
        BattleTextList* list = self->text_list;
        choice = list->chosen_entry;

        if (choice == 0 || self->is_page_interrupted != 0)
        {
            list->returns_to_parent = 1;
            list->step = LIST_CLOSING;
            self->page_step++;
        }
        else if (choice > 0)
        {
            self->worn_item_type = self->item_types[choice - 1].item_type;
            self->page_step += 2;
        }

        break;
    }
    case 5:
        if (is_equal(self->text_list->step, LIST_IDLE))
        {
            resume_equipment(self->equipment_list);
            self->page_step = 1;
        }

        break;
    case 6:
    {
        s32 found = lib_collect_unequipped_allocations(g_game_state, items, self->worn_item_type);
        s32 count = 0;
        ItemCreationAllocationRecord** entry = self->item_records;

        for (s32 i = 0; i < found; i++)
        {
            *entry++ = items[i];
            count++;
        }

        self->item_record_count = count;
        sort_item_records(self);
        open_item_list(self->item_list, self->text_list, 1, self->worn_item_type, self->item_record_count, 1);
        self->page_step++;
        break;
    }
    case 7:
    {
        BattleCampItemList* list = self->item_list;
        s32 choice = list->chosen_entry;

        if (choice == 0 || self->is_page_interrupted != 0)
        {
            list->step = LIST_CLOSING;
            list->returns_to_parent = 1;
            self->page_step++;
        }
        else if (choice > 0)
        {
            if (self->new_equipment[self->equipment_slot] != 0)
            {
                lib_allocation_set_equipped_owner(g_game_state, self->new_equipment[self->equipment_slot], 0);
            }

            s16 item = lib_allocation_get_identifier(self->item_records[choice - 1]);
            self->new_equipment[self->equipment_slot] = item;
            lib_allocation_set_equipped_owner(g_game_state, item, lib_character_id(self->character));
            close_items(self->item_list);
            close_text_list(self->text_list);
            show_equipment(self->equipment_list);
            self->equipment_list->refresh_pending = 1;
            resume_equipment(self->equipment_list);
            self->page_step = 1;
        }

        break;
    }
    case 8:
        if (is_equal(self->item_list->step, LIST_IDLE))
        {
            BattleTextList* list = self->text_list;
            list->step = LIST_CHOOSING;
            list->clear_choice();
            self->page_step = 4;
        }

        break;
    default:
        break;
    }
}

/**
 * @brief Run the item page: choose an item type and an item, then the target to use it on.
 * @param self Menu windows.
 */
void update_item_page(BattleMenuWindows* self)
{
    ItemCreationAllocationRecord* items[100];

    switch ((u32)self->page_step)
    {
    case 0:
    {
        self->page_kind = MENU_PAGE_ITEMS;
        self->item_type_count = 0;
        BattleMenuItemType* entry = self->item_types;
        const ItemCreationCategoryRecord* stack = g_game_state->item_types;

        for (s32 i = 0; i < ITEM_TYPE_COUNT; i++, stack++)
        {
            if (stack->battle_usable_count > 0)
            {
                entry->item_type = stack->catalog_index + 1;
                entry->sort_order = g_item_catalog[stack->catalog_index].sort_order;
                entry->count = stack->battle_usable_count;
                entry++;
                self->item_type_count++;
            }
        }

        sort_item_types(self);
        self->commands->set_state(COMMAND_LIST_LEAVING);
        read_controlled_member(self);
        open_text_list(self->text_list, 0, 0);
        g_battle->status->unk07_bits.is_menu_list_open = 1;
        self->page_step++;
        break;
    }
    case 1:
    {
        s32 choice;
        BattleTextList* list = self->text_list;
        choice = list->chosen_entry;

        if (choice == 0 || self->is_page_interrupted != 0)
        {
            close_text_list(list);
            g_battle->status->unk07_bits.is_menu_list_open = 0;
            self->commands->set_state(COMMAND_LIST_RETURNING);
            self->page_step++;
        }
        else if (choice > 0)
        {
            self->used_item_type = self->item_types[choice - 1].item_type;
            s32 found = lib_collect_unequipped_allocations(g_game_state, items, self->used_item_type);
            s32 count = 0;
            ItemCreationAllocationRecord** entry = self->item_records;

            for (s32 i = 0; i < found; i++)
            {
                ItemCreationAllocationRecord* item = items[i];

                if (item->battle_usable && !(item->equipped_owner & 0xFF))
                {
                    *entry++ = item;
                    count++;
                }
            }

            self->item_record_count = count;
            sort_item_records(self);
            open_item_list(self->item_list, self->text_list, 1, self->used_item_type, self->item_record_count, 0);
            self->page_step = 3;
        }

        break;
    }
    case 2:
        if (is_equal(self->commands->state, COMMAND_LIST_IDLE))
        {
            self->step = MENU_COMMANDS;
            self->page_step = 0;
            g_battle->app->kernel->can_switch_member = 1;
        }

        break;
    case 3:
    {
        s32 choice;
        BattleCampItemList* list = self->item_list;
        choice = list->chosen_entry;

        if (choice == 0 || self->is_page_interrupted != 0)
        {
            list->step = LIST_CLOSING;
            list->returns_to_parent = 1;
            self->page_step++;
        }
        else if (choice > 0)
        {
            self->chosen_item = lib_allocation_get_identifier(self->item_records[choice - 1]);
            start_item_target_selection(g_battle->app->kernel, self->chosen_item);
            close_items(self->item_list);
            close_text_list(self->text_list);
            g_battle->status->unk07_bits.is_menu_list_open = 0;
            self->page_step = 5;
        }

        break;
    }
    case 4:
        if (is_equal(self->item_list->step, LIST_IDLE))
        {
            BattleTextList* list = self->text_list;
            list->step = LIST_CHOOSING;
            list->clear_choice();
            self->page_step = 1;
        }

        break;
    case 5:
    {
        BattleTextList* list = self->text_list;

        if (is_equal(list->step, LIST_IDLE) && is_equal(self->item_list->step, LIST_IDLE) &&
            is_different(g_battle->app->kernel->is_selecting_item_target, 1))
        {
            if (g_battle->app->kernel->is_item_target_chosen == 0)
            {
                open_text_list(list, 0, 1);
                open_item_list(self->item_list, self->text_list, 0, self->used_item_type, self->item_record_count, 0);
                g_battle->status->unk07_bits.is_menu_list_open = 1;
                self->page_step = 3;
            }
            else
            {
                self->is_closed = 1;
                self->step = MENU_CLOSED;
                self->page_step = 0;
                g_battle->app->kernel->can_switch_member = 1;
            }
        }

        break;
    }
    default:
        break;
    }
}

/**
 * @brief Open the window of the tactical skills.
 * @param window Window.
 */
static inline void open_tactical_window(BattleTacticalSkillWindow* window)
{
    window->step = SKILL_WINDOW_OPENING;
    window->visible = 1;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Run the page of the tactical skills. Taunt closes the menu, Scan Enemy first asks for a target.
 * @param self Menu windows.
 */
void update_tactical_page(BattleMenuWindows* self)
{
    switch (self->page_step)
    {
    case 0:
        self->page_kind = MENU_PAGE_TACTICAL_SKILLS;
        self->commands->set_state(COMMAND_LIST_LEAVING);
        read_controlled_member(self);
        open_tactical_window(self->tactical_window);
        g_battle->status->unk08_bits.is_skill_panel_open = 1;
        self->page_step++;
        break;
    case 1:
        if (self->tactical_window->step != SKILL_WINDOW_WAITING_FOR_FRAME)
        {
            break;
        }

        g_battle->status->unk08_bits.is_skill_panel_open = 0;
        s32 choice = self->tactical_window->chosen_skill;
        self->chosen_row = choice;

        if (choice == 0)
        {
            self->is_closed = 1;
            self->step = MENU_CLOSED;
            self->page_step = 0;
            g_battle->app->kernel->can_switch_member = 1;
            break;
        }

        if (choice == 1)
        {
            BattleKernel* kernel = g_battle->app->kernel;
            kernel->is_selecting_item_target = 1;
            kernel->selection_kind = TARGET_SELECTION_SKILL;
            kernel->selectable_targets = TARGETS_ENEMIES | TARGETS_ONE;
            kernel->target_range = 0;
            self->page_step++;
            break;
        }

        if (choice < 0 || self->is_page_interrupted != 0)
        {
            self->commands->set_state(COMMAND_LIST_RETURNING);
            self->page_step = 3;
            break;
        }

        break;
    case 2:
        if (self->tactical_window->step == SKILL_WINDOW_IDLE)
        {
            if (is_different(g_battle->app->kernel->is_selecting_item_target, 1))
            {
                if (g_battle->app->kernel->is_item_target_chosen != 0)
                {
                    self->is_closed = 1;
                    self->step = MENU_CLOSED;
                    self->page_step = 0;
                    g_battle->app->kernel->can_switch_member = 1;
                    return;
                }

                g_battle->status->unk08_bits.is_skill_panel_open = 1;
                open_tactical_window(self->tactical_window);
                self->page_step--;
                return;
            }
        }

        break;
    case 3:
        if (is_equal(self->commands->state, COMMAND_LIST_IDLE))
        {
            self->step = MENU_COMMANDS;
            self->page_step = 0;
            g_battle->app->kernel->can_switch_member = 1;
        }

        break;
    }
}
#pragma pop

/**
 * @brief Run the page on which the strategy of a party member is chosen.
 * @param self Menu windows.
 */
void update_strategy_page(BattleMenuWindows* self)
{
    switch (self->page_step)
    {
    case 0:
        self->page_kind = MENU_PAGE_STRATEGY;
        self->commands->set_state(COMMAND_LIST_LEAVING);
        g_battle->app->kernel->is_strategy_page_open = 1;
        read_controlled_member(self);
        g_battle->status->unk07_bits.is_menu_list_open = 1;
        BattleTextList* opened_list = self->text_list;
        opened_list->parent_list = 0;
        opened_list->starts_at_parent = 0;
        opened_list->max_text_width = 275.0f;
        opened_list->shows_cost_labels = 0;
        opened_list->opens_idle = 0;
        opened_list->step = LIST_OPENING;
        opened_list->visible = 1;
        opened_list->clear_choice();
        self->page_step++;
        return;
    case 1:
        BattleTextList* list = self->text_list;

        if (list->chosen_entry < 0 && self->is_page_interrupted == 0)
        {
            return;
        }

        close_text_list(list);
        g_battle->status->unk07_bits.is_menu_list_open = 0;
        self->commands->set_state(COMMAND_LIST_RETURNING);
        self->page_step++;
        return;
    case 2:
        if (is_equal(self->commands->state, COMMAND_LIST_IDLE))
        {
            g_battle->app->kernel->is_strategy_page_open = 0;
            self->step = MENU_COMMANDS;
            self->page_step = 0;
            g_battle->app->kernel->can_switch_member = 1;
        }

        break;
    }
}

/**
 * @brief Start choosing a target.
 * @param kernel Battle kernel.
 * @param targets Targets that can be chosen, as BattleTargetFlags.
 * @param range Range.
 */
static inline void start_targeting(BattleKernel* kernel, s32 targets, float range)
{
    kernel->is_selecting_item_target = 1;
    kernel->selection_kind = TARGET_SELECTION_SKILL;
    kernel->selectable_targets = targets;
    kernel->target_range = range;
}

/**
 * @brief Run the symbology page: choose a spell, then its target.
 * @param self Menu windows.
 */
void update_symbology_page(BattleMenuWindows* self)
{
    switch (self->page_step)
    {
    case 0:
    {
        self->page_kind = MENU_PAGE_SYMBOLOGY;
        self->commands->set_state(COMMAND_LIST_LEAVING);
        read_controlled_member(self);
        g_battle->status->unk07_bits.is_menu_list_open = 1;
        open_text_list(self->text_list, 1, 0);
        self->page_step++;
        break;
    }
    case 1:
    {
        s32 choice;
        BattleTextList* list = self->text_list;
        choice = list->chosen_entry;

        if (choice == 0 || self->is_page_interrupted != 0)
        {
            close_text_list(list);
            g_battle->status->unk07_bits.is_menu_list_open = 0;
            self->commands->set_state(COMMAND_LIST_RETURNING);
            self->page_step++;
        }
        else if (choice > 0)
        {
            s32 symbol;
            s32 shape;
            s32 side;
            float range;
            self->chosen_row = choice - 1;
            find_symbol(self->equipment, self->character->character_id, self->chosen_row, &symbol);
            s32 targets = 0;
            func_00408200(symbol, 1, 1, 0, 0, &shape, &side, 0, &range, 0, 0);

            if (shape == 0)
            {
                targets |= TARGETS_ONE;
            }
            else if (shape == 1)
            {
                targets |= TARGETS_WHOLE_SIDE;
            }
            else
            {
                targets |= TARGETS_AROUND_USER;
            }

            if (side == 0)
            {
                targets |= TARGETS_PARTY;
            }
            else
            {
                targets |= TARGETS_ENEMIES;
            }

            start_targeting(g_battle->app->kernel, targets, range);
            close_text_list(self->text_list);
            g_battle->status->unk07_bits.is_menu_list_open = 0;
            self->page_step = 3;
        }

        break;
    }
    case 2:
        if (is_equal(self->commands->state, COMMAND_LIST_IDLE))
        {
            self->step = MENU_COMMANDS;
            self->page_step = 0;
            g_battle->app->kernel->can_switch_member = 1;
        }

        break;
    case 3:
        if (is_equal(self->text_list->step, LIST_IDLE) && is_different(g_battle->app->kernel->is_selecting_item_target, 1))
        {
            if (g_battle->app->kernel->is_item_target_chosen == 0)
            {
                g_battle->status->unk07_bits.is_menu_list_open = 1;
                open_text_list(self->text_list, 1, 0);
                self->page_step = 1;
            }
            else
            {
                self->is_closed = 1;
                self->step = MENU_CLOSED;
                self->page_step = 0;
                g_battle->app->kernel->can_switch_member = 1;
            }
        }

        break;
    }
}

/**
 * @brief Hide the commands and let the player look at the targets, then return to the commands.
 * @param self Menu windows.
 */
void update_target_view(BattleMenuWindows* self)
{
    switch (self->page_step)
    {
    case 0:
        self->commands->set_state(COMMAND_LIST_LEAVING);
        BattleKernel* kernel = g_battle->app->kernel;
        kernel->is_selecting_item_target = 1;
        kernel->selection_kind = TARGET_SELECTION_VIEW;
        kernel->selectable_targets = 0;
        kernel->target_range = 0;
        self->page_step++;
        break;
    case 1:
        if (is_different(g_battle->app->kernel->is_selecting_item_target, 1))
        {
            self->commands->set_state(COMMAND_LIST_RETURNING);
            self->page_step++;
        }

        break;
    case 2:
        if (is_equal(self->commands->state, COMMAND_LIST_IDLE))
        {
            self->step = MENU_COMMANDS;
            self->page_step = 0;
            g_battle->app->kernel->can_switch_member = 1;
        }

        break;
    }
}

/**
 * @brief Go to another step of the menu.
 * @param self Menu windows.
 * @param step New step.
 * @param can_switch_member Whether the player can switch to another member meanwhile.
 */
static inline void go_to_step(BattleMenuWindows* self, s32 step, u8 can_switch_member)
{
    self->step = step;
    self->page_step = 0;
    g_battle->app->kernel->can_switch_member = can_switch_member;
}

/**
 * @brief Let the player choose one of the six menu commands.
 * @param self Menu windows.
 */
void update_command_page(BattleMenuWindows* self)
{
    s32 next;
    BattleCommandList* commands = self->commands;

    if (is_equal(commands->state, COMMAND_LIST_IDLE))
    {
        s32 controlled = g_battle->status->controlled_member;

        if (self->member != controlled)
        {
            self->member = controlled;
            BattlePlayerActor* member = member_at(self->member);
            self->character = member->record;
            self->equipment = (LibCharacterEquipment*)member->get_equipment();
            self->blocked_for_member = member->disabled_menu_commands;
            self->blocked_commands = self->blocked_for_all | self->blocked_for_member;
            self->commands->change_member(self->blocked_commands);
            return;
        }

        if (self->is_page_interrupted != 0)
        {
            go_to_step(self, MENU_CLOSING, 1);
            self->chosen_command = self->remembered_positions->command;
            self->has_chosen_command = 0;
            return;
        }

        const u16* buttons = g_field_runtime->button_map->buttons;

        if (self->held_buttons & buttons[3])
        {
            go_to_step(self, MENU_TARGET_VIEW, 0);
            return;
        }

        s32 pressed = self->pressed_buttons;

        if (pressed & buttons[0])
        {
            s32 command = self->remembered_positions->command;

            if (self->blocked_commands & (1 << command))
            {
                self->pending_sound = 3;
                return;
            }

            self->pending_sound = 1;

            switch (command)
            {
            case MENU_COMMAND_SYMBOLOGY:
                go_to_step(self, MENU_SYMBOLOGY, 0);
                break;
            case MENU_COMMAND_ITEMS:
                go_to_step(self, MENU_ITEMS, 0);
                break;
            case MENU_COMMAND_EQUIPMENT:
                go_to_step(self, MENU_EQUIPMENT, 0);
                break;
            case MENU_COMMAND_TACTICAL_SKILLS:
                go_to_step(self, MENU_TACTICAL_SKILLS, 0);
                break;
            case MENU_COMMAND_STRATEGY:
                go_to_step(self, MENU_STRATEGY, 0);
                break;
            case MENU_COMMAND_CLOSE:
                go_to_step(self, MENU_CLOSING, 1);
                break;
            }

            self->chosen_command = command;
            self->has_chosen_command = 1;
            return;
        }

        if (pressed & buttons[1])
        {
            self->pending_sound = 2;
            go_to_step(self, MENU_CLOSING, 1);
            self->chosen_command = self->remembered_positions->command;
            self->has_chosen_command = 0;
            return;
        }

        s32 selected = self->remembered_positions->command;
        next = selected;

        if (self->repeated_buttons & 0x10)
        {
            next = selected + 1;

            if (next > MENU_COMMAND_CLOSE)
            {
                next = MENU_COMMAND_SYMBOLOGY;
            }
        }
        else if (self->repeated_buttons & 0x40)
        {
            next = selected - 1;

            if (next < MENU_COMMAND_SYMBOLOGY)
            {
                next = MENU_COMMAND_CLOSE;
            }
        }

        if (next != selected)
        {
            commands->select(next);
            self->remembered_positions->command = next;
            self->pending_sound = 0;
        }
    }
}

/**
 * @brief Open the menu: read the controlled member and let the commands slide in.
 * @param self Menu windows.
 */
void open_command_page(BattleMenuWindows* self)
{
    if (self->page_step == 0)
    {
        read_controlled_member(self);
        self->commands->set_blocked_commands(self->blocked_commands);
        self->commands->open(self->remembered_positions->command);
        self->page_step++;
        return;
    }

    if (is_equal(self->commands->state, COMMAND_LIST_IDLE))
    {
        self->step = MENU_COMMANDS;
        self->page_step = 0;
        g_battle->app->kernel->can_switch_member = 1;
    }
}

/**
 * @brief Clear the text numbers of an item's factors.
 * @param texts Eight text numbers.
 */
static inline void clear_factor_texts(u16* texts)
{
    for (s32 i = 0; i < 8; i++)
    {
        texts[i] = 0;
    }
}

/**
 * @brief Find the text that describes a factor.
 * @param factor Factor number.
 * @return Text number.
 */
static inline s32 factor_text(s32 factor)
{
    s32 text = -1;
    const BattleFactorTextRange* range = g_last_factor_text_range;

    for (s32 i = 0; i < 21; i++, range--)
    {
        s32 first_factor = range->first_factor;

        if (factor >= first_factor)
        {
            text = range->first_text + (factor - first_factor);
            break;
        }
    }

    return text + 0x832;
}

/**
 * @brief Write the texts of the factors a piece of equipment gives its wearer.
 * @param record Record of the equipment.
 * @param texts Receives the text numbers.
 */
static inline void write_equipment_factor_texts(ItemCreationAllocationRecord* record, u16* texts)
{
    for (s32 i = 0; i < 8; i++)
    {
        s32 factor = lib_allocation_factor(record, i) & 0xFFFF;

        if (factor > 0 && factor != 700 && (g_factor_records[factor - 1].affects_wearer || g_factor_records[factor - 1].always_shown))
        {
            *texts++ = factor_text(factor);
        }
    }
}

/**
 * @brief Look up the texts for the factors of an equipped item.
 * @param self Menu windows.
 * @param texts Receives up to eight text numbers, zero after the last one.
 * @param slot Equipment slot.
 */
void get_equipped_factor_texts(BattleMenuWindows* self, u16* texts, s32 slot)
{
    clear_factor_texts(texts);
    s32 number = self->new_equipment[slot];

    if (number == 0)
    {
        return;
    }

    ItemCreationAllocationRecord* record = find_item_record(g_game_state, number);

    if (record && record->allocated)
    {
        write_equipment_factor_texts(record, texts);
    }
}

/**
 * @brief Exchange two items of the list.
 * @param first First entry.
 * @param second Second entry.
 */
static inline void swap_items(ItemCreationAllocationRecord** first, ItemCreationAllocationRecord** second)
{
    ItemCreationAllocationRecord* item = *first;
    *first = *second;
    *second = item;
}

/**
 * @brief Read the modification number of an item.
 * @param item Item.
 * @return Modification number.
 */
static inline s32 modification_number(const ItemCreationAllocationRecord* item)
{
    return ((const LibAllocationEquipmentView*)item)->modification_number;
}

/**
 * @brief Sort the items of the chosen type, highest modification number first.
 * @param self Menu windows.
 */
void sort_item_records(BattleMenuWindows* self)
{
    for (s32 i = 0; i <= self->item_record_count - 2; i++)
    {
        for (s32 j = self->item_record_count - 1; j >= i + 1; j--)
        {
            ItemCreationAllocationRecord** entry = &self->item_records[j];
            ItemCreationAllocationRecord** previous = entry - 1;
            s32 number = modification_number(*entry);

            if (number > modification_number(*previous))
            {
                swap_items(entry, previous);
            }
        }
    }
}

/**
 * @brief Sort the item types of the list by their sort order.
 * @param self Menu windows.
 */
void sort_item_types(BattleMenuWindows* self)
{
    for (s32 i = 0; i <= self->item_type_count - 2; i++)
    {
        for (s32 j = self->item_type_count - 1; j >= i + 1; j--)
        {
            BattleMenuItemType* entry = &self->item_types[j];
            BattleMenuItemType* previous = entry - 1;

            if (entry->sort_order < previous->sort_order)
            {
                u16 item_type = entry->item_type;
                u16 sort_order = entry->sort_order;
                u8 count = entry->count;
                entry->item_type = previous->item_type;
                entry->sort_order = previous->sort_order;
                entry->count = previous->count;
                previous->item_type = item_type;
                previous->sort_order = sort_order;
                previous->count = count;
            }
        }
    }
}

/**
 * @brief Write the texts of the factors worth showing for an item on the current page.
 * @param self Battle menu.
 * @param record Record of the item.
 * @param texts Receives the text numbers.
 */
static inline void write_item_factor_texts(BattleMenuWindows* self, const ItemCreationAllocationRecord* record, u16* texts)
{
    for (s32 i = 0; i < 8; i++)
    {
        s32 factor = lib_allocation_factor(record, i) & 0xFFFF;

        if (factor > 0 && factor != 700)
        {
            bool is_shown = false;

            if (g_factor_records[factor - 1].always_shown)
            {
                is_shown = true;
            }
            else if (self->page_kind == MENU_PAGE_ITEMS)
            {
                if (g_factor_records[factor - 1].battle_usable)
                {
                    is_shown = true;
                }
            }
            else if (g_factor_records[factor - 1].affects_wearer)
            {
                is_shown = true;
            }

            if (is_shown)
            {
                *texts++ = factor_text(factor);
            }
        }
    }
}

/**
 * @brief Look up the texts for the factors of an item in the item list, leaving out the factors that don't matter on
 *        this page.
 * @param self Menu windows.
 * @param texts Receives up to eight text numbers, zero after the last one.
 * @param index Row of the item list.
 */
void get_item_factor_texts(BattleMenuWindows* self, u16* texts, s32 index)
{
    clear_factor_texts(texts);
    write_item_factor_texts(self, self->item_records[index], texts);
}

/**
 * @brief Store a tactical skill state after validating the state checksum and the index.
 * @param equipment Character equipment record.
 * @param index State index.
 * @param state State to store.
 */
static inline void store_skill_state(LibCharacterEquipment* equipment, s32 index, s32 state)
{
    if (equipment->tactical_skill_states_checksum != tactical_skill_states_checksum(equipment->encoded_tactical_skill_states))
    {
        return;
    }

    if (index < 0)
    {
        return;
    }

    if ((u32)index >= 7)
    {
        return;
    }

    equipment->encoded_tactical_skill_states[index] = state ^ 0x77;
    equipment->tactical_skill_states_checksum = tactical_skill_states_checksum(equipment->encoded_tactical_skill_states);
}

/**
 * @brief Store the tactical skills as they are set in the window, and remember the selected row.
 * @param self Menu windows.
 */
void store_tactical_skills(BattleMenuWindows* self)
{
    BattleTacticalSkillWindow* window = self->tactical_window;
    self->remembered_positions->tactical_rows[self->character->character_id - 1] = window->selected_row;
    LibCharacterEquipment* equipment = self->equipment;

    for (s32 i = 0; i < 7; i++)
    {
        store_skill_state(equipment, i, window->skill_states[i]);
    }

    self->has_toggled_training[g_battle->status->controlled_member] = window->has_toggled_training;
}

/**
 * @brief Decode a tactical skill state after validating the state checksum and the index.
 * @param equipment Character equipment record.
 * @param index State index.
 * @return State, or zero for an invalid checksum or index.
 */
static inline s32 checked_tactical_skill_state(const LibCharacterEquipment* equipment, s32 index)
{
    u32 checksum = 0x8D3C43F9;

    for (s32 entry = 0; entry < 7; entry++)
    {
        checksum ^= equipment->encoded_tactical_skill_states[entry];
        checksum = checksum * 2 + 0x31;
    }

    if (equipment->tactical_skill_states_checksum != checksum)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if ((u32)index >= 7)
    {
        return 0;
    }

    return (s8)equipment->encoded_tactical_skill_states[(u32)index] ^ 0x77;
}

/**
 * @brief Copy the member's tactical skills and learned auras into the window.
 * @param self Menu windows.
 */
void load_tactical_skills(BattleMenuWindows* self)
{
    BattleTacticalSkillWindow* window = self->tactical_window;
    window->selected_row = self->remembered_positions->tactical_rows[self->character->character_id - 1];
    const LibCharacterEquipment* equipment = self->equipment;

    for (s32 i = 0; i < 7; i++)
    {
        window->skill_states[i] = checked_tactical_skill_state(equipment, i);
    }

    window->learned_auras = equipment->encoded_anti_attack_aura_mask ^ 0x77;
    window->has_toggled_training = self->has_toggled_training[g_battle->status->controlled_member];
}

/**
 * @brief Test whether a battle character casts without paying MP at the moment.
 * @param actor Character, or null.
 * @return True when they do.
 */
static inline bool has_free_mp_costs(const BattleActor* actor)
{
    if (actor != 0 && actor->free_mp_cost_timer > 0.0f)
    {
        return true;
    }

    return false;
}

/**
 * @brief Read the character record of a menu.
 * @param self Menu windows.
 * @return Character record.
 */
static inline LibCharacterRecord* record_of(BattleMenuWindows* self)
{
    return self->character;
}

/**
 * @brief Pick the text number of a character's first strategy.
 * @param character_id Character number.
 * @return Text number.
 */
static inline s32 first_strategy_text(s32 character_id)
{
    switch (character_id)
    {
    case 2:
    case 9:
        return 0x3EF;
    default:
        return 0x3E9;
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Compute the MP a symbol costs.
 * @param character Character record.
 * @param equipment Character equipment record.
 * @param symbol Symbol.
 * @return MP cost.
 */
static inline s32 symbol_mp_cost(LibCharacterRecord* character, LibCharacterEquipment* equipment, s32 symbol)
{
    s32 needed;
    func_004095C0(symbol, character, equipment, &needed, 0, 0, 0, 0, 0, 0, 0);
    return needed;
}

/**
 * @brief Work out what a row of the text list shows on the open page: a spell with its MP cost, an item type with its
 *        count, or a strategy.
 * @param self Menu windows.
 * @param row Receives the text number, the number behind it, the color and whether the row is current and usable.
 * @param index Row of the list.
 */
void get_list_row(BattleMenuWindows* self, BattleListRow* row, s32 index)
{
    s32 symbol;
    bool is_current = false;
    s32 text;
    s32 number;
    s32 color = 0x505050;
    bool is_usable = false;
    text = 0;
    number = -1;

    switch (self->page_kind)
    {
    case MENU_PAGE_SYMBOLOGY:
    {
        if (find_symbol(self->equipment, self->character->character_id, index, &symbol) != 0)
        {
            text = symbol;
            number = symbol_mp_cost(self->character, self->equipment, text);
            s32 mp = character_mp(record_of(self));
            bool is_free = has_free_mp_costs(g_battle->app->characters->actors[self->member]);

            if (mp > number || is_free)
            {
                is_usable = true;
                color = 0x808080;
            }
        }

        break;
    }
    case MENU_PAGE_ITEMS:
    case MENU_PAGE_EQUIPMENT:
        if (index < self->item_type_count)
        {
            is_usable = true;
            const BattleMenuItemType* item_type = &self->item_types[index];
            color = 0x808080;
            text = item_type->item_type + 0x543;
            number = item_type->count;
        }

        break;
    case MENU_PAGE_STRATEGY:
        s32 first = first_strategy_text(self->character->character_id);
        text = first + index;

        if (index == self->equipment->battle_strategy)
        {
            is_current = true;
        }

        is_usable = true;
        color = 0x808080;
        break;
    }

    row->text = text;
    row->number = number;
    row->color = color;
    row->is_current = is_current;
    row->is_usable = is_usable;
}
#pragma pop

/**
 * @brief Remember where the list was left for the character. On the strategy page also set the chosen strategy.
 * @param self Menu windows.
 * @param chosen Chosen entry, one-based; zero or less when nothing was chosen.
 * @param first_row First row shown.
 * @param cell Cell the cursor was on.
 */
void remember_list_position(BattleMenuWindows* self, s32 chosen, s32 first_row, s32 cell)
{
    s32 page_kind = self->page_kind;
    s32 character_id = self->character->character_id;

    switch (page_kind)
    {
    case MENU_PAGE_SYMBOLOGY:
        self->remembered_positions->symbology_rows[character_id - 1] = first_row;
        self->remembered_positions->symbology_cells[character_id - 1] = cell;
        break;
    case MENU_PAGE_ITEMS:
        self->remembered_positions->item_rows[character_id - 1] = first_row;
        self->remembered_positions->item_cells[character_id - 1] = cell;
        break;
    case MENU_PAGE_STRATEGY:
        self->remembered_positions->strategy_rows[character_id - 1] = first_row;
        self->remembered_positions->strategy_cells[character_id - 1] = cell;

        if (chosen > 0)
        {
            s32 strategy = chosen - 1;
            LibCharacterEquipment* equipment = self->equipment;
            s32 previous_strategy = equipment->battle_strategy;

            if (strategy != previous_strategy)
            {
                equipment->previous_battle_strategy = previous_strategy;
                self->equipment->battle_strategy = strategy;
            }
        }

        break;
    }
}

/**
 * @brief Tell whether a character knows a symbol at a row of the full symbology list.
 * @param equipment Character equipment record.
 * @param character_id Character.
 * @param index Row of the list.
 * @return Whether there is a symbol.
 */
static inline bool knows_symbol_at(LibCharacterEquipment* equipment, s32 character_id, s32 index)
{
    s32 found;
    s32 result_index;
    s32 mastery;
    s32 remainder;
    s32 is_known = equipment->get_skill_mastery(character_id, index, &found, &mastery, &result_index, &remainder, 0);

    if (found == 0x11)
    {
        is_known = 0;
    }

    return is_known != 0;
}

/**
 * @brief Count the entries of the open page, and look up where the character left the list.
 * @param self Menu windows.
 * @param position Receives the number of entries, the first row and the cursor cell.
 */
void get_list_position(BattleMenuWindows* self, BattleListPosition* position)
{
    s32 entry_count = 0;
    s32 slot;
    s32 i;
    s32 first_row = 0;
    s32 cell = 0;
    s32 page_kind = self->page_kind;
    s32 character_id = self->character->character_id;

    switch (page_kind)
    {
    case MENU_PAGE_SYMBOLOGY:
        slot = 31;

        for (i = 0; i < 32; i++, slot--)
        {
            if (knows_symbol_at(self->equipment, self->character->character_id, slot))
            {
                entry_count = (slot & ~1) + 2;
                break;
            }
        }

        first_row = self->remembered_positions->symbology_rows[character_id - 1];
        cell = self->remembered_positions->symbology_cells[character_id - 1];
        break;
    case MENU_PAGE_ITEMS:
        first_row = self->remembered_positions->item_rows[character_id - 1];
        cell = self->remembered_positions->item_cells[character_id - 1];
        entry_count = self->item_type_count;
        break;
    case MENU_PAGE_STRATEGY:
        first_row = self->remembered_positions->strategy_rows[character_id - 1];
        cell = self->remembered_positions->strategy_cells[character_id - 1];
        entry_count = 6;
        break;
    case MENU_PAGE_EQUIPMENT:
        entry_count = self->item_type_count;
        break;
    }

    position->entry_count = entry_count;
    position->first_row = first_row;
    position->cell = cell;
}

/** @brief Destroy the menu windows object and its six windows. */
BattleMenuWindows::~BattleMenuWindows()
{
    if (commands != 0)
    {
        delete commands;
        commands = 0;
    }

    if (text_list != 0)
    {
        delete text_list;
        text_list = 0;
    }

    if (tactical_window != 0)
    {
        delete tactical_window;
        tactical_window = 0;
    }

    if (equipment_list != 0)
    {
        delete equipment_list;
        equipment_list = 0;
    }

    if (item_list != 0)
    {
        delete item_list;
        item_list = 0;
    }

    if (factor_tooltip != 0)
    {
        delete factor_tooltip;
        factor_tooltip = 0;
    }
}

/** @brief Destroy the number. */
inline LibNumberWidget::~LibNumberWidget()
{
}

/** @brief Destroy the widget. */
inline LibItemCodeWidget::~LibItemCodeWidget()
{
}

/** @brief Destroy the widget. */
inline LibImageWidget::~LibImageWidget()
{
}

/** @brief Destroy the frame. */
inline BattleFactorTooltipFrame::~BattleFactorTooltipFrame()
{
}

/** @brief Destroy the container. */
inline BattleMenuList::~BattleMenuList()
{
}

// TODO: these only match with an inline depth of 1; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the tooltip. */
BattleFactorTooltip::~BattleFactorTooltip()
{
}

struct BattleMenuWindows;
#pragma pop

#pragma push
#pragma inline_depth(1)
/** @brief Destroy the container. */
BattleCampItemList::~BattleCampItemList()
{
}

struct BattleMenuWindows;
#pragma pop

#pragma push
#pragma inline_depth(1)
/** @brief Destroy the container. */
BattleEquipmentList::~BattleEquipmentList()
{
}

struct BattleMenuWindows;
#pragma pop

/** @brief Destroy the container. */
BattleTacticalSkillWindow::~BattleTacticalSkillWindow()
{
}

struct BattleMenuWindows;

#pragma push
#pragma inline_depth(1)
/** @brief Destroy the container. */
BattleTextList::~BattleTextList()
{
}

struct BattleMenuWindows;
#pragma pop

#pragma push
#pragma inline_depth(1)
/** @brief Destroy the transform. */
BattleCommandList::~BattleCommandList()
{
}

struct BattleMenuWindows;
#pragma pop

#pragma push
// TODO: this one only matches with bottom-up inlining; I haven't worked out what the original did.
#pragma inline_bottom_up on
/**
 * @brief Create the six windows of the battle menu, place them one behind the other and queue them for display.
 * @param text_slot Resource slot of the battle texts.
 * @param base Depth of the first window.
 * @param clear Nonzero to forget the remembered cursor positions.
 * @return One on success, or zero when the memory for the positions or a window is missing.
 */
s32 BattleMenuWindows::init_menu_windows(s32 text_slot, u32 base, s32 clear)
{
    this->text_slot = text_slot;
    FieldRuntime* runtime = g_field_runtime;
    runtime->text_banks[0].resource_slot = text_slot;
    runtime->text_banks[0].base_key = 0x544;
    remembered_positions = (BattleMenuPositions*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_BATTLE_MENU_POSITIONS);

    if (remembered_positions == 0)
    {
        return 0;
    }

    if (clear)
    {
        memset(remembered_positions, 0, sizeof(BattleMenuPositions));
    }

    commands = new (0) BattleCommandList;

    if (commands == 0)
    {
        return 0;
    }

    if (init_command_list(commands) == 0)
    {
        return 0;
    }

    commands->set_codes_and_z(0, 9, 0.0f, base, 0);

    text_list = new (0) BattleTextList;

    if (text_list == 0)
    {
        return 0;
    }

    if (init_text_list((BattleTextList*)text_list, this) == 0)
    {
        return 0;
    }

    text_list->set_codes_and_z(0, 9, 0.0f, base + 0x10, 0);

    tactical_window = new (0) BattleTacticalSkillWindow;

    if (tactical_window == 0)
    {
        return 0;
    }

    if (tactical_window->init_tactical_window(this) == 0)
    {
        return 0;
    }

    tactical_window->set_codes_and_z(0, 9, 0.0f, base + 0x10, 0);

    equipment_list = new (0) BattleEquipmentList;

    if (equipment_list == 0)
    {
        return 0;
    }

    if (init_equipment_list(equipment_list, this) == 0)
    {
        return 0;
    }

    equipment_list->set_codes_and_z(0, 9, 0.0f, base + 0x10, 0);

    item_list = new (0) BattleCampItemList;

    if (item_list == 0)
    {
        return 0;
    }

    if (init_item_list(item_list, this) == 0)
    {
        return 0;
    }

    item_list->set_codes_and_z(0, 9, 0.0f, base + 0x20, 1);

    factor_tooltip = new (0) BattleFactorTooltip;

    if (factor_tooltip == 0)
    {
        return 0;
    }

    if (factor_tooltip->init_factor_tooltip(this) == 0)
    {
        return 0;
    }

    factor_tooltip->set_codes_and_z(0, 9, 0.0f, base + 0x30, 0);
    lib_queue_display_object(g_field_runtime, commands);
    lib_queue_display_object(g_field_runtime, text_list);
    lib_queue_display_object(g_field_runtime, tactical_window);
    lib_queue_display_object(g_field_runtime, equipment_list);
    lib_queue_display_object(g_field_runtime, item_list);
    lib_queue_display_object(g_field_runtime, factor_tooltip);
    page_kind = 0;
    step = 0;
    page_step = 0;
    pending_sound = -1;
    is_closed = 1;
    has_toggled_training[0] = 0;
    has_toggled_training[1] = 0;
    has_toggled_training[2] = 0;
    return 1;
}

struct BattleMenuWindows;
#pragma pop

#include "overlays/lib/image_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"

/** @brief Initialize the panel. */
inline LibAggregateFrame::LibAggregateFrame()
{
    kind = 2;
}

#pragma push
#pragma inline_bottom_up on
/** @brief Construct the container and its widget aggregate. */
inline LibAggregateContainer::LibAggregateContainer()
{
}

/** @brief Construct the container. */
inline BattleMenuList::BattleMenuList()
{
    parent_list = 0;
}

struct BattleMenuWindows;
#pragma pop
