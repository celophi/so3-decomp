#ifndef SO3_OVERLAYS_1067_00_MENU_CONTROLLER_H
#define SO3_OVERLAYS_1067_00_MENU_CONTROLLER_H

#include "types.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/1067-00/record_selection.h"

class FieldMenuController;

/** Node of a FieldCountedList; the list's head node holds no value. */
typedef struct FieldListNode
{
    void* value;
    struct FieldListNode* next;

    ~FieldListNode()
    {
    }
} FieldListNode;

/**
 * Singly linked pointer list with a dummy head node and a count. Each list type in the menus has its own copy of
 * these operations at its own address, hence the many address-named twins.
 */
typedef struct FieldCountedList
{
    /**
     * @brief Append a value at the tail of the list.
     * @param value Value to append.
     */
    void append_window(void* value);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_markers();

    /**
     * @brief Unlink and free a node.
     * @param node Node to remove.
     * @return One when the node was found, otherwise zero.
     */
    s32 remove_window_node(FieldListNode* node);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_steppers();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_windows();

    /**
     * @brief Remove the first value from the list.
     * @param value Receives the removed value.
     * @return One when a value was removed, otherwise zero.
     */
    s32 pop_stepper(void** value);

    /**
     * @brief Find the node holding a value.
     * @param value Value to find.
     * @param after Node to search after, or null to search from the start.
     * @return The matching node, or null.
     */
    FieldListNode* find_window(void* value, FieldListNode* after);

    /**
     * @brief Remove the first value from the list.
     * @param value Receives the removed value.
     * @return One when a value was removed, otherwise zero.
     */
    s32 pop_window(void** value);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_grids();

    /**
     * @brief Remove the first value from the list.
     * @param value Receives the removed value.
     * @return One when a value was removed, otherwise zero.
     */
    s32 pop_grid(void** value);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_unused_list_2();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_images();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_unused_list_1();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_labels();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_numbers();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_texts();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_scissors();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_panels();

    /**
     * @brief Append a value at the tail of the list.
     * @param value Value to append.
     */
    void append_save_header_node(void* value);

    /**
     * @brief Unlink and delete the node at an index.
     * @param index Zero-based node index.
     * @return One when the node existed, otherwise zero.
     */
    s32 remove_save_header_node(s32 index);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_save_header_nodes();

    /**
     * @brief Remove the first value from the list.
     * @param value Receives the removed value.
     * @return One when a value was removed, otherwise zero.
     */
    s32 pop_save_header_node(void** value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void append_gauge(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void append_marker(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void append_stepper(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void append_grid(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void append_string_label(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void append_number(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void append_text(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void append_scissor(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void append_panel(void* value);

    FieldListNode* head;
    s32 count;
} FieldCountedList;

/** List of a menu controller's windows. */
class FieldMenuWindowList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldMenuWindowList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldMenuWindowList();
};

/**
 * Base of the menu controllers (the main menu here, one per c* menu overlay): owns the menu's windows, the focus and
 * help windows, the shared cursor grid and the cursor parker.
 */
class FieldMenuController : public FieldListObject
{
public:
    /** @brief Start with no windows, no cursor and the menu argument at -128. */
    FieldMenuController();

    virtual ~FieldMenuController();

    /** @brief Release the cursor and every window through destroy_menu. */
    virtual void release();

    /**
     * @brief Create the shared cursor grid and the cursor parker, and queue the parker for updates.
     * @return One on success, or zero when an allocation or the parker's cursor fails.
     */
    virtual u8 setup();

    /**
     * @brief Add a window to the menu.
     * @param value Window to add.
     * @return One when a window was supplied, otherwise zero.
     */
    virtual s32 add_child(void* value);

    /**
     * @brief Remove a window from the menu and destroy it.
     * @param value Window to remove.
     * @return Zero for a null window, otherwise one.
     */
    virtual s32 remove_child(void* value);

    /**
     * @brief Delete every window of the menu.
     * @return Always one.
     */
    virtual s32 delete_children();

    /**
     * @brief Give a window the input focus.
     * @param value Window that receives the button hooks.
     */
    virtual void set_focus_window(void* value);

    /**
     * @brief Return the window with the input focus.
     * @return Focus window.
     */
    virtual void* get_focus_window();

    /**
     * @brief Register the window that shows help lines.
     * @param value Help window.
     */
    virtual void set_help_window(void* value);

    /**
     * @brief Return the window that shows help lines.
     * @return Help window.
     */
    virtual void* get_help_window();

    /**
     * @brief Store the argument the menu was opened with.
     * @param value Menu argument.
     */
    virtual void set_menu_argument(s8 value);

    /**
     * @brief Return the argument the menu was opened with.
     * @return Menu argument, -128 when none was given.
     */
    virtual s8 get_menu_argument();

    /**
     * @brief Return the loaded resource slot.
     * @return Zero in the base implementation.
     */
    virtual u32 get_resource_slot();

    /** @brief Park the cursor once it stops moving, then update every window once they are ready. */
    virtual void update_windows();

    /**
     * @brief Report whether window setup finished.
     * @return Zero in the base implementation.
     */
    virtual u8 windows_ready();

    /**
     * @brief Load the completed resource buffer and create the windows.
     * @param buffer Completed resource buffer.
     * @return Zero in the base implementation.
     */
    virtual s32 on_resource_loaded(void* buffer);

    /**
     * @brief Create the menu windows.
     * @return Zero in the base implementation.
     */
    virtual s32 init_windows();

    /**
     * @brief Show or hide every widget of every window.
     * @param flag Visibility flag.
     */
    virtual void set_windows_visible(u32 flag);

    /** @brief Destroy the cursor grid, release the cursor parker and destroy every window. */
    virtual void destroy_menu();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 get_card_task();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 get_save_data();

    /** @brief Default receiver hook. */
    virtual void unused_slot_68();

    /**
     * @brief Return the receiver's selection object.
     * @return Null in the base implementation.
     */
    virtual FieldRecordSelection* selected_records();

    /** @brief Default receiver hook. */
    virtual void unused_slot_70();

    /** @brief Default receiver hook. */
    virtual void unused_slot_74();

    /** @brief Default receiver hook. */
    virtual void unused_slot_78();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 unused_slot_7c();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 unused_slot_80();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 unused_slot_84();

    /** @brief Default receiver hook. */
    virtual void unused_slot_88();

    /**
     * @brief Destroy every window of the menu.
     * @return Always one.
     */
    s32 release_children();

    FieldMenuWindowList windows;
    void* focus;
    void* help;
    s8 menu_argument;
    u8 park_cursor;
    u8 unk2a[2];
    struct FieldGridSelector* cursor_grid;
    class FieldCursorParker* cursor_parker;
};

#endif
