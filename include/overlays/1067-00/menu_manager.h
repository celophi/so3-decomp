#ifndef SO3_OVERLAYS_1067_00_MENU_MANAGER_H
#define SO3_OVERLAYS_1067_00_MENU_MANAGER_H

#include "types.h"
#include "overlays/1067-00/menu_controller.h"

#ifdef __cplusplus
class FieldClass15AE70;
struct FieldMenuManager;
struct FieldWindowRemovalContext;
#else
typedef struct FieldClass15AE70 FieldClass15AE70;
typedef struct FieldMenuManager FieldMenuManager;
typedef struct FieldWindowRemovalContext FieldWindowRemovalContext;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Queue a non-null window for removal by the runtime update.
 * @param context Runtime window directory.
 * @param window Window to remove after the current update.
 */
void field_queue_window_removal(FieldWindowRemovalContext* context, FieldClass15AE70* window);

/**
 * @brief Advance the menu load: request resources, fade out, release the old controller, launch the new one and fade in.
 * @param manager Menu manager.
 * @return Load state after this step, or zero while waiting on resources or when the launch fails.
 */
u8 field_advance_menu_load(FieldMenuManager* manager);
#ifdef __cplusplus
/**
 * @brief Create the requested menu's controller, register it, and make it the active State.
 * @param manager Menu manager.
 * @param menu Menu to open.
 * @return True when the controller's record selection was created; false for an unknown menu.
 */
s32 field_launch_menu(FieldMenuManager* manager, u8 menu);

}
#endif

#ifdef __cplusplus

/** Pointer list with vtable D_15AF68 in main data. */
class FieldClass15AF68 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass15AF68();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass15AF68();

    /**
     * @brief Add a node holding `value` to the end of the list.
     * @param value Pointer stored in the node. The caller owns it.
     */
    void append(void* value);
};

/** Pointer list with vtable D_15AF78 in main data. */
class FieldClass15AF78 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass15AF78();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass15AF78();

    /**
     * @brief Add a node holding `value` to the end of the list.
     * @param value Pointer stored in the node. The caller owns it.
     */
    void append(void* value);
};

/** Pointer list with vtable D_15AF88 in main data. */
class FieldClass15AF88 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass15AF88();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass15AF88();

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
class FieldClass15AF98 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass15AF98();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass15AF98();
};

/** Pointer list with vtable D_15AFA8 in main data. */
class FieldClass15AFA8 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass15AFA8();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass15AFA8();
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
class FieldClass15AFC8 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass15AFC8();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass15AFC8();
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
class FieldClass15AFE8 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass15AFE8();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass15AFE8();

    /**
     * @brief Add a node holding `value` to the end of the list.
     * @param value Pointer stored in the node. The caller owns it.
     */
    void append(void* value);
};

/** Pointer list with vtable D_15AFF8 in main data. */
class FieldClass15AFF8 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass15AFF8();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass15AFF8();
};

/** Pointer list with vtable D_15B008 in main data. */
class FieldClass15B008 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass15B008();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass15B008();
};
#endif

#endif
