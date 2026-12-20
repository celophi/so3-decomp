#include "include_asm.h"
#include "types.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/grid_marker.h"
#include "overlays/1067-00/menu_controller.h"

/**
 * @brief Give a window the input focus.
 * @param value Window that receives the button hooks.
 */
void FieldMenuController::set_focus_window(void* value)
{
    focus = value;
}

/**
 * @brief Register the window that shows help lines.
 * @param value Help window.
 */
void FieldMenuController::set_help_window(void* value)
{
    help = value;
}

/**
 * @brief Return the window that shows help lines.
 * @return Help window.
 */
void* FieldMenuController::get_help_window()
{
    return help;
}

/**
 * @brief Store the argument the menu was opened with.
 * @param value Menu argument.
 */
void FieldMenuController::set_menu_argument(s8 value)
{
    menu_argument = value;
}

/**
 * @brief Return the argument the menu was opened with.
 * @return Menu argument, -128 when none was given.
 */
s8 FieldMenuController::get_menu_argument()
{
    return menu_argument;
}

/**
 * @brief Return the loaded resource slot.
 * @return Zero in the base implementation.
 */
u32 FieldMenuController::get_resource_slot()
{
    return 0;
}

/**
 * @brief Create the menu windows.
 * @return Zero in the base implementation.
 */
s32 FieldMenuController::init_windows()
{
    return 0;
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::get_card_task()
{
    return 0;
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::get_save_data()
{
    return 0;
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_68()
{
}

/**
 * @brief Return the receiver's selection object.
 * @return Null in the base implementation.
 */
FieldRecordSelection* FieldMenuController::selected_records()
{
    return 0;
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_70()
{
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_74()
{
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_78()
{
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::unused_slot_7c()
{
    return 0;
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::unused_slot_80()
{
    return 0;
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::unused_slot_84()
{
    return 0;
}

/** @brief Destroy the cursor grid, release the cursor parker and destroy every window. */
void FieldMenuController::destroy_menu()
{
    if (cursor_grid != 0)
    {
        cursor_grid->destroy();
    }

    if (cursor_parker != 0)
    {
        cursor_parker->release();
    }

    void* child = 0;

    while (windows.pop_window(&child))
    {
        static_cast<FieldMenuWindow*>(child)->destroy_window();
    }
}

/**
 * @brief Show or hide every widget of every window.
 * @param flag Visibility flag.
 */
void FieldMenuController::set_windows_visible(u32 flag)
{
    for (FieldListNode* node = windows.head->next; node != 0; node = node->next)
    {
        static_cast<FieldMenuWindow*>(node->value)->set_lists_visible(flag, WINDOW_LIST_ALL);
    }
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_88()
{
}

/** @brief Park the cursor once it stops moving, then update every window once they are ready. */
void FieldMenuController::update_windows()
{
    if (park_cursor == 1)
    {
        FieldGridSelector* grid = cursor_grid;

        if (grid->is_moving() == false)
        {
            grid->position.x = CURSOR_PARK_POSITION;
            grid->position.y = CURSOR_PARK_POSITION;
            grid->arrived = 1;
            grid->geometry_dirty = 1;
            park_cursor = 0;
        }
    }

    if (windows_ready() != false)
    {
        for (FieldListNode* node = windows.head->next; node != 0; node = node->next)
        {
            static_cast<FieldMenuWindow*>(node->value)->update();
        }
    }
}

/** @brief Run the window's per-frame work; the base window does nothing. */
void FieldMenuWindow::update()
{
}

/**
 * @brief Remove a window from the menu and destroy it.
 * @param value Window to remove.
 * @return Zero for a null window, otherwise one.
 */
s32 FieldMenuController::remove_child(void* value)
{
    if (value == 0)
    {
        return 0;
    }

    FieldListNode* node = windows.find_window(value, 0);

    if (node != 0)
    {
        windows.remove_window_node(node);
        static_cast<FieldMenuWindow*>(value)->destroy_window();
    }

    return 1;
}

/**
 * @brief Add a window to the menu.
 * @param value Window to add.
 * @return One when a window was supplied, otherwise zero.
 */
s32 FieldMenuController::add_child(void* value)
{
    if (value == 0)
    {
        return 0;
    }

    windows.append_window(value);
    return 1;
}

/**
 * @brief Destroy every window of the menu.
 * @return Always one.
 */
s32 FieldMenuController::release_children()
{
    void* child = 0;

    while (windows.pop_window(&child))
    {
        static_cast<FieldMenuWindow*>(child)->destroy_window();
    }

    return 1;
}

/**
 * @brief Delete every window of the menu.
 * @return Always one.
 */
s32 FieldMenuController::delete_children()
{
    FieldMenuWindow* child = 0;

    while (windows.pop_window(reinterpret_cast<void**>(&child)))
    {
        if (child != 0)
        {
            delete child;
            child = 0;
        }
    }

    return 1;
}

/**
 * @brief Create the shared cursor grid and the cursor parker, and queue the parker for updates.
 * @return One on success, or zero when an allocation or the parker's cursor fails.
 */
u8 FieldMenuController::setup()
{
    cursor_grid = new (0) FieldGridSelector;

    if (cursor_grid == 0)
    {
        return 0;
    }

    cursor_grid->snap_grid_to(CURSOR_PARK_POSITION, CURSOR_PARK_POSITION);
    FieldGridSelector* grid = cursor_grid;
    grid->alpha = 64.0f;
    grid->geometry_dirty = 1;
    cursor_parker = new (0) FieldCursorParker;

    if (cursor_parker == 0)
    {
        return 0;
    }

    if (!(u8)cursor_parker->create_cursor())
    {
        return 0;
    }

    g_update_list->append_node(cursor_parker, -1);
    return 1;
}

/** @brief Release the cursor and every window through destroy_menu. */
void FieldMenuController::release()
{
    destroy_menu();
}

FieldMenuController::~FieldMenuController()
{
}

FieldMenuController::FieldMenuController()
{
    focus = 0;
    menu_argument = -128;
    help = 0;
    cursor_grid = 0;
    park_cursor = 0;
    cursor_parker = 0;
}

FieldMenuWindowList::FieldMenuWindowList()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldMenuWindowList::~FieldMenuWindowList()
{
    clear_windows();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Append a value at the tail of the list.
 * @param value Value to append.
 */
void FieldCountedList::append_window(void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
        node->value = value;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}

/**
 * @brief Unlink and free a node.
 * @param node Node to remove.
 * @return One when the node was found, otherwise zero.
 */
s32 FieldCountedList::remove_window_node(FieldListNode* node)
{
    FieldListNode* previous = head;
    FieldListNode* current = previous->next;

    if (current == 0 || node == 0)
    {
        return 0;
    }

    while (current != node)
    {
        if (current->next == 0)
        {
            return 0;
        }

        previous = current;
        current = current->next;
    }

    previous->next = current->next;
    delete current;
    count--;
    return 1;
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_windows()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

/**
 * @brief Find the node holding a value.
 * @param value Value to find.
 * @param after Node to search after, or null to search from the start.
 * @return The matching node, or null.
 */
FieldListNode* FieldCountedList::find_window(void* value, FieldListNode* after)
{
    FieldListNode* node = head->next;

    if (after != 0)
    {
        node = after->next;
    }

    while (node != 0)
    {
        if (value == node->value)
        {
            return node;
        }

        node = node->next;
    }

    return 0;
}

/**
 * @brief Remove the first value from the list.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
s32 FieldCountedList::pop_window(void** value)
{
    FieldListNode* node = head->next;

    if (node != 0)
    {
        *value = node->value;
    }
    else
    {
        return 0;
    }

    head->next = node->next;
    delete node;
    count--;
    return 1;
}
