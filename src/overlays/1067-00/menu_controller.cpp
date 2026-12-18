#include "include_asm.h"
#include "types.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/grid_marker.h"
#include "overlays/1067-00/menu_controller.h"

void FieldObject153E20::func_00263C70(void* value)
{
    unk20 = value;
}

void FieldObject153E20::func_00263C80(void* value)
{
    unk24 = value;
}

void* FieldObject153E20::func_00263C90() const
{
    return unk24;
}

void FieldObject153E20::func_00263CA0(s8 value)
{
    unk28 = value;
}

s8 FieldObject153E20::func_00263CB0() const
{
    return unk28;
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

void FieldClass153E30::func_slot5c()
{
    if (unk2c != 0)
    {
        static_cast<FieldGridSelector*>(unk2c)->destroy();
    }

    if (unk30 != 0)
    {
        unk30->release();
    }

    void* child = 0;

    while (unk14.func_00264650(&child))
    {
        static_cast<FieldClass15AE70*>(child)->func_slot0c();
    }
}

void FieldClass153E30::func_00263E20(u32 flag)
{
    for (FieldListNode* node = unk14.head->next; node != 0; node = node->next)
    {
        static_cast<FieldClass15AE70*>(node->value)->func_slot18(flag, 0x7F);
    }
}

void func_00263E80(void* object)
{
}

void FieldClass153E30::func_00263E90()
{
    if (unk29 == 1)
    {
        FieldGridSelector* grid = static_cast<FieldGridSelector*>(unk2c);

        if (grid->is_moving() == false)
        {
            grid->position.x = -128.0f;
            grid->position.y = -128.0f;
            grid->arrived = 1;
            grid->geometry_dirty = 1;
            unk29 = 0;
        }
    }

    if (windows_ready() != false)
    {
        for (FieldListNode* node = unk14.head->next; node != 0; node = node->next)
        {
            static_cast<FieldClass15AE70*>(node->value)->func_slot5c();
        }
    }
}

/** @brief Perform the default window hook at slot 0x5C. */
void FieldClass15AE70::func_slot5c()
{
}

s32 FieldClass153E30::remove_child(void* value)
{
    if (value == 0)
    {
        return 0;
    }

    FieldListNode* node = unk14.func_00264600(value, 0);

    if (node != 0)
    {
        unk14.func_002644F0(node);
        static_cast<FieldClass15AE70*>(value)->func_slot0c();
    }

    return 1;
}

s32 FieldClass153E30::add_child(void* value)
{
    if (value == 0)
    {
        return 0;
    }

    unk14.func_00264460(value);
    return 1;
}

s32 FieldClass153E30::release_children()
{
    void* child = 0;

    while (unk14.func_00264650(&child))
    {
        static_cast<FieldClass15AE70*>(child)->func_slot0c();
    }

    return 1;
}

s32 FieldClass153E30::func_00264080()
{
    FieldClass15AE70* child = 0;

    while (unk14.func_00264650(reinterpret_cast<void**>(&child)))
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
u8 FieldClass153E30::func_00264110()
{
    unk2c = new (0) FieldGridSelector;

    if (unk2c == 0)
    {
        return 0;
    }

    func_0023CEB0(static_cast<FieldObject23CEB0*>(unk2c), -128.0f, -128.0f);
    FieldGridSelector* grid = static_cast<FieldGridSelector*>(unk2c);
    grid->alpha = 64.0f;
    grid->geometry_dirty = 1;
    unk30 = new (0) FieldClass153270;

    if (unk30 == 0)
    {
        return 0;
    }

    if (!(u8)unk30->create_cursor())
    {
        return 0;
    }

    g_update_list->append_node(unk30, -1);
    return 1;
}

/** @brief Release the callback receiver through its slot 0x5C handler. */
void FieldClass153E30::release()
{
    func_slot5c();
}

FieldClass153E30::~FieldClass153E30()
{
}

FieldClass153E30::FieldClass153E30()
{
    unk20 = 0;
    unk28 = -128;
    unk24 = 0;
    unk2c = 0;
    unk29 = 0;
    unk30 = 0;
}

FieldClass153EC0::FieldClass153EC0()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass153EC0::~FieldClass153EC0()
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
