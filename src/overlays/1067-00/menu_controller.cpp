#include "include_asm.h"
#include "types.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/grid_marker.h"
#include "overlays/1067-00/menu_controller.h"

void FieldObject153E20::set_focus_window(void* value)
{
    focus = value;
}

void FieldObject153E20::set_help_window(void* value)
{
    help = value;
}

void* FieldObject153E20::get_help_window() const
{
    return help;
}

void FieldObject153E20::func_00263CA0(s8 value)
{
    menu_argument = value;
}

s8 FieldObject153E20::func_00263CB0() const
{
    return menu_argument;
}

s32 func_00263CC0(void* object)
{
    return 0;
}

s32 func_00263CD0(void* object)
{
    return 0;
}

s32 func_00263CE0(void* object)
{
    return 0;
}

s32 func_00263CF0(void* object)
{
    return 0;
}

void func_00263D00(void* object)
{
}

s32 func_00263D10(void* object)
{
    return 0;
}

void func_00263D20(void* object)
{
}

void func_00263D30(void* object)
{
}

void func_00263D40(void* object)
{
}

s32 func_00263D50(void* object)
{
    return 0;
}

s32 func_00263D60(void* object)
{
    return 0;
}

s32 func_00263D70(void* object)
{
    return 0;
}

/** @brief Destroy the cursor grid, release the cursor parker and destroy every window. */
void FieldMenuController::func_slot5c()
{
    if (cursor_grid != 0)
    {
        static_cast<FieldGridSelector*>(cursor_grid)->destroy();
    }

    if (cursor_parker != 0)
    {
        cursor_parker->release();
    }

    void* child = 0;

    while (windows.func_00264650(&child))
    {
        static_cast<FieldMenuWindow*>(child)->func_slot0c();
    }
}

/**
 * @brief Show or hide every widget of every window.
 * @param flag Visibility flag.
 */
void FieldMenuController::func_00263E20(u32 flag)
{
    for (FieldListNode* node = windows.head->next; node != 0; node = node->next)
    {
        static_cast<FieldMenuWindow*>(node->value)->func_slot18(flag, WINDOW_LIST_ALL);
    }
}

void func_00263E80(void* object)
{
}

/** @brief Park the cursor once it stops moving, then update every window once they are ready. */
void FieldMenuController::func_00263E90()
{
    if (park_cursor == 1)
    {
        FieldGridSelector* grid = static_cast<FieldGridSelector*>(cursor_grid);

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
            static_cast<FieldMenuWindow*>(node->value)->func_slot5c();
        }
    }
}

/** @brief Perform the default window hook at slot 0x5C. */
void FieldMenuWindow::func_slot5c()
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

    FieldListNode* node = windows.func_00264600(value, 0);

    if (node != 0)
    {
        windows.func_002644F0(node);
        static_cast<FieldMenuWindow*>(value)->func_slot0c();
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

    windows.func_00264460(value);
    return 1;
}

/**
 * @brief Destroy every window of the menu.
 * @return Always one.
 */
s32 FieldMenuController::release_children()
{
    void* child = 0;

    while (windows.func_00264650(&child))
    {
        static_cast<FieldMenuWindow*>(child)->func_slot0c();
    }

    return 1;
}

/**
 * @brief Delete every window of the menu.
 * @return Always one.
 */
s32 FieldMenuController::func_00264080()
{
    FieldMenuWindow* child = 0;

    while (windows.func_00264650(reinterpret_cast<void**>(&child)))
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
u8 FieldMenuController::func_00264110()
{
    cursor_grid = new (0) FieldGridSelector;

    if (cursor_grid == 0)
    {
        return 0;
    }

    snap_grid_to(static_cast<FieldGridSelectorView*>(cursor_grid), CURSOR_PARK_POSITION, CURSOR_PARK_POSITION);
    FieldGridSelector* grid = static_cast<FieldGridSelector*>(cursor_grid);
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

/** @brief Release the cursor and every window (through func_slot5c). */
void FieldMenuController::release()
{
    func_slot5c();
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
    func_00264580();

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
void FieldCountedList::func_00264460(void* value)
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
s32 FieldCountedList::func_002644F0(FieldListNode* node)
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
void FieldCountedList::func_00264580()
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
FieldListNode* FieldCountedList::func_00264600(void* value, FieldListNode* after)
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
s32 FieldCountedList::func_00264650(void** value)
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
