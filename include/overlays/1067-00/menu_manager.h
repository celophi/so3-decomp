#ifndef SO3_OVERLAYS_1067_00_MENU_MANAGER_H
#define SO3_OVERLAYS_1067_00_MENU_MANAGER_H

#include "types.h"
#include "overlays/1067-00/menu_controller.h"

class FieldMenuManager;
class FieldMenuOwner;
class FieldMenuWindow;
class FieldResourceRequestHandler;

/**
 * @brief Queue a non-null window for removal by the runtime update.
 * @param manager Menu manager holding the pending removals.
 * @param window Window to remove after the current update.
 */
void field_queue_window_removal(FieldMenuManager* manager, FieldMenuWindow* window);

/**
 * @brief Advance the menu load: request resources, fade out, release the old controller, launch the new one and fade in.
 * @param manager Menu manager.
 * @return Load state after this step, or zero while waiting on resources or when the launch fails.
 */
u8 field_advance_menu_load(FieldMenuManager* manager);

/**
 * @brief Create the requested menu's controller, register it, and make it the active State.
 * @param manager Menu manager.
 * @param menu Menu to open.
 * @return True when the controller's record selection was created; false for an unknown menu.
 */
s32 field_launch_menu(FieldMenuManager* manager, u8 menu);

/** Menu manager with vtable D_15B020 in main data; it loads the requested menu and runs its controller. */
class FieldMenuManager : public FieldListObject
{
public:
    FieldMenuManager();

    virtual ~FieldMenuManager();

    /**
     * @brief Report this object's list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the manager and add it to the resident release queue. */
    virtual void release();

    /**
     * @brief Pass the pad's buttons to the active window and play the sound for its result.
     * @param window Active window.
     * @return One once the menu is running; zero for a null window or while loading.
     */
    void dispatch_buttons(FieldMenuWindow* window, u8& result);

    u8 handle_input(FieldMenuWindow* window);

    /**
     * @brief Load the requested menu, poll the active controller for the next menu or a close request, flush deferred
     *        window removals and fade out on close.
     */
    virtual void update();

    FieldMenuController* controller;
    u8 menu;
    u8 unk19;
    u16 argument;
    FieldMenuOwner* owner;
    FieldResourceRequestHandler* request;
    s32 resource_key;
    u8 phase;
    u8 load_state;
    s16 selected_command;
    u8 skip_transition;
    u8 unk2d[3];
    FieldMenuWindowList removals;
    s32 sounds[MENU_SOUND_COUNT];
    u32 last_stop_result;
    u8 ready;
    u8 closed;
    u8 selected_character;
    u8 unk63;
    float transition_time;
    u8 shown;
    u8 unk69[3];
    u32 unk6c;
    u8 unk70;
    u8 unk71[3];
    float timer;
    u32 repeat_delay_4;
    u32 repeat_delay_5;
    u32 repeat_delay_6;
    u32 repeat_delay_7;
    u8 can_save;
};

/** Pointer list with vtable D_15AF68 in main data. */
class FieldWindowPanelList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldWindowPanelList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldWindowPanelList();

    /**
     * @brief Add a node holding `value` to the end of the list.
     * @param value Pointer stored in the node. The caller owns it.
     */
    void append(void* value);
};

/** Pointer list with vtable D_15AF78 in main data. */
class FieldWindowScissorList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldWindowScissorList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldWindowScissorList();

    /**
     * @brief Add a node holding `value` to the end of the list.
     * @param value Pointer stored in the node. The caller owns it.
     */
    void append(void* value);
};

/** Pointer list with vtable D_15AF88 in main data. */
class FieldWindowTextList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldWindowTextList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldWindowTextList();

    /**
     * @brief Add a node holding `value` to the end of the list.
     * @param value Pointer stored in the node. The caller owns it.
     */
    void append(void* value);

    /**
     * @brief Return the node at `index`. Index zero is the first node after the sentinel.
     * @param index Zero-based index among the value nodes.
     * @return The node at that index, or null if the list ends first.
     */
    FieldListNode* at(s32 index);
};

/** Pointer list with vtable D_15AF98 in main data. */
class FieldWindowNumberList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldWindowNumberList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldWindowNumberList();
};

/** Pointer list with vtable D_15AFA8 in main data. */
class FieldWindowLabelList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldWindowLabelList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldWindowLabelList();
};

/** Pointer list of the menu windows that no window fills, with vtable D_15AFB8 in main data. */
class FieldWindowUnusedList1 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldWindowUnusedList1();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldWindowUnusedList1();
};

/** Pointer list with vtable D_15AFC8 in main data. */
class FieldWindowImageList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldWindowImageList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldWindowImageList();
};

/** Second pointer list of the menu windows that no window fills, with vtable D_15AFD8 in main data. */
class FieldWindowUnusedList2 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldWindowUnusedList2();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldWindowUnusedList2();
};

/** Pointer list with vtable D_15AFE8 in main data. */
class FieldWindowGridList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldWindowGridList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldWindowGridList();

    /**
     * @brief Add a node holding `value` to the end of the list.
     * @param value Pointer stored in the node. The caller owns it.
     */
    void append(void* value);
};

/** Pointer list with vtable D_15AFF8 in main data. */
class FieldWindowStepperList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldWindowStepperList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldWindowStepperList();
};

/** Pointer list with vtable D_15B008 in main data. */
class FieldWindowMarkerList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldWindowMarkerList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldWindowMarkerList();
};

#endif
