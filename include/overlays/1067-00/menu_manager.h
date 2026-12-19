#ifndef SO3_OVERLAYS_1067_00_MENU_MANAGER_H
#define SO3_OVERLAYS_1067_00_MENU_MANAGER_H

#include "types.h"
#include "overlays/1067-00/menu_controller.h"

class FieldMenuWindow;
struct FieldMenuManager;
struct FieldWindowRemovalContext;

/**
 * @brief Queue a non-null window for removal by the runtime update.
 * @param context Runtime window directory.
 * @param window Window to remove after the current update.
 */
void field_queue_window_removal(FieldWindowRemovalContext* context, FieldMenuWindow* window);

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

/** Pad button bits the menus test directly; the menu commands come from the configured button masks. */
enum FieldMenuPadButton
{
    MENU_PAD_SELECT = 0x1,
    MENU_PAD_START = 0x8,
    MENU_PAD_UP = 0x10,
    MENU_PAD_RIGHT = 0x20,
    MENU_PAD_DOWN = 0x40,
    MENU_PAD_LEFT = 0x80,
    MENU_PAD_L1 = 0x400,
    MENU_PAD_R1 = 0x800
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

/** Pointer list with vtable D_15AFB8 in main data. */
class FieldClass15AFB8 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass15AFB8();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass15AFB8();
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

/** Pointer list with vtable D_15AFD8 in main data. */
class FieldClass15AFD8 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass15AFD8();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass15AFD8();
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
