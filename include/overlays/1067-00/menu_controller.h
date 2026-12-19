#ifndef SO3_OVERLAYS_1067_00_MENU_CONTROLLER_H
#define SO3_OVERLAYS_1067_00_MENU_CONTROLLER_H

#include "types.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/1067-00/record_selection.h"

class FieldMenuController;

/** View of a menu controller's focus window, help window and menu argument, for the non-virtual accessors. */
typedef struct FieldObject153E20
{
    void set_focus_window(void* value);

    void set_help_window(void* value);

    void* get_help_window() const;

    void func_00263CA0(s8 value);

    s8 func_00263CB0() const;

    u8 unk00[0x20];
    void* focus;
    void* help;
    s8 menu_argument;
} FieldObject153E20;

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
    void func_00264460(void* value);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_markers();

    /**
     * @brief Unlink and free a node.
     * @param node Node to remove.
     * @return One when the node was found, otherwise zero.
     */
    s32 func_002644F0(FieldListNode* node);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_steppers();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_00264580();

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
    FieldListNode* func_00264600(void* value, FieldListNode* after);

    /**
     * @brief Remove the first value from the list.
     * @param value Receives the removed value.
     * @return One when a value was removed, otherwise zero.
     */
    s32 func_00264650(void** value);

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
    void func_002CF300();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_images();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CF600();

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

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CC0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CD0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D40(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D50(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D60(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263E80(void* object);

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

    /** @brief Release the cursor and every window (through func_slot5c). */
    virtual void release();

    /**
     * @brief Create the shared cursor grid and the cursor parker, and queue the parker for updates.
     * @return One on success, or zero when an allocation or the parker's cursor fails.
     */
    virtual u8 func_00264110();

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
    virtual s32 func_00264080();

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
    virtual void func_00263CA0(s8 value);

    /**
     * @brief Return the argument the menu was opened with.
     * @return Menu argument, -128 when none was given.
     */
    virtual s8 func_00263CB0();

    /**
     * @brief Return the loaded resource slot.
     * @return Zero in the base implementation.
     */
    virtual u32 get_resource_slot();

    /** @brief Park the cursor once it stops moving, then update every window once they are ready. */
    virtual void func_00263E90();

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
    virtual void func_00263E20(u32 flag);

    /** @brief Destroy the cursor grid, release the cursor parker and destroy every window. */
    virtual void func_slot5c();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 func_slot60();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 func_slot64();

    /** @brief Default receiver hook. */
    virtual void func_slot68();

    /**
     * @brief Return the receiver's selection object.
     * @return Null in the base implementation.
     */
    virtual FieldRecordSelection* selected_records();

    /** @brief Default receiver hook. */
    virtual void func_slot70();

    /** @brief Default receiver hook. */
    virtual void func_slot74();

    /** @brief Default receiver hook. */
    virtual void func_slot78();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 func_slot7c();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 func_slot80();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 func_slot84();

    /** @brief Default receiver hook. */
    virtual void func_slot88();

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
    void* cursor_grid;
    class FieldCursorParker* cursor_parker;
};

#endif
