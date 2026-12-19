#ifndef SO3_OVERLAYS_1067_00_WINDOW_BASE_H
#define SO3_OVERLAYS_1067_00_WINDOW_BASE_H

#include "types.h"
#include "overlays/1067-00/menu_manager.h"

/** Widget lists picked by a window's show/hide mask. */
enum
{
    WINDOW_LIST_PANELS = 0x1,
    WINDOW_LIST_TEXTS = 0x2,
    WINDOW_LIST_GRIDS = 0x4,
    WINDOW_LIST_NUMBERS = 0x8,
    WINDOW_LIST_LABELS = 0x10,
    WINDOW_LIST_MARKERS = 0x20,
    WINDOW_LIST_IMAGES = 0x40,
    WINDOW_LIST_ALL = 0x7F
};

struct FieldBytePtr10;
class FieldMenuWindow;
struct FieldObjectCE8D0;
class LibContainer;

/**
 * @brief Show or hide the window's container (the window's slot 0x20 implementation).
 * @param object Window whose container is updated.
 * @param value Visibility flag; its low byte is stored.
 */
void func_002CE510(FieldBytePtr10* object, u32 value);

/**
 * @brief Create the window's container with the given settings (direct call to the slot 0x14 implementation).
 * @param object Window receiving the container.
 * @param associated Resource slot the window's widgets are created from.
 * @param first Container transform code.
 * @param second Container byte setting.
 * @param third Container word setting.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth.
 * @return One when the container exists and the slot is nonzero, otherwise zero.
 */
s32 func_002CE760(FieldMenuWindow* object, u32 associated, s32 first, s32 second, s32 third, float x, float y, float z);

/**
 * @brief Create the window's container with default settings (direct call to the slot 0x10 implementation).
 * @param object Window receiving the container.
 * @param associated Resource slot the window's widgets are created from.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param code Container transform code.
 * @return One when the container exists and the slot is nonzero, otherwise zero.
 */
s32 func_002CE8D0(FieldObjectCE8D0* object, u32 associated, float x, float y, s32 code);

/**
 * Base of the menu windows: a container of widgets created from a resource slot, the widget lists that own them, and
 * the hooks the menu manager calls for each button.
 */
class FieldMenuWindow : public FieldObjectRoot
{
public:
    /** Construct the window base and its members (out of line in Field). */
    FieldMenuWindow();

    virtual ~FieldMenuWindow();

    // Placeholder virtuals in their vtable order (byte offset in the name); only
    // their positions are known.
    /** @brief Destroy the window's grids, steppers and container, then queue the window for release. */
    virtual void func_slot0c();

    /**
     * @brief Create the window's container with default settings and remember the resource slot.
     * @param associated Resource slot the window's widgets are created from.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param code Container transform code.
     * @return One when the container exists and the slot is nonzero, otherwise zero.
     */
    virtual s32 func_slot10(u32 associated, float x, float y, s32 code);

    /**
     * @brief Create the window's container with the given settings and remember the resource slot.
     * @param associated Resource slot the window's widgets are created from.
     * @param first Container transform code.
     * @param second Container byte setting.
     * @param third Container word setting.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param z Depth.
     * @return One when the container exists and the slot is nonzero, otherwise zero.
     */
    virtual s32 func_slot14(u32 associated, s32 first, s32 second, s32 third, float x, float y, float z);

    /**
     * @brief Show or hide the widgets in the selected widget lists.
     * @param flag Visibility flag; grids get the full word, the other widgets its low byte.
     * @param list_mask WINDOW_LIST_* bits selecting the lists.
     */
    virtual void func_slot18(u32 flag, u32 list_mask);

    /**
     * @brief Lock the window's input and ask the menu manager to switch menus.
     * @param code Menu to switch to (a FieldMenuId).
     * @param flags Argument for the new menu, or a FieldMenuArgument value.
     */
    virtual void set_state(u8 code, u16 flags);

    /**
     * @brief Show or hide the window's container.
     * @param flag Visibility flag.
     */
    virtual void func_slot20(u32 flag);

    /**
     * @brief Lock or unlock the window's input.
     * @param value Nonzero to lock.
     */
    virtual void func_slot24(u8 value);

    /**
     * @brief Return whether the window's input is locked.
     * @return Nonzero while locked (a menu switch is pending).
     */
    virtual u8 func_slot28();

    /**
     * @brief Store the menu to switch to.
     * @param value FieldMenuId, or zero for none.
     */
    virtual void func_slot2c(u8 value);

    /**
     * @brief Return the menu the window asks to switch to.
     * @return FieldMenuId, or zero for none.
     */
    virtual u8 func_slot30();

    /**
     * @brief Store the argument for the next menu.
     * @param value Menu argument.
     */
    virtual void func_slot34(u16 value);

    /**
     * @brief Return the argument for the next menu.
     * @return Menu argument, or a FieldMenuArgument value.
     */
    virtual u16 func_slot38();

    /**
     * @brief Follow the parent-window chain to its root.
     * @return Outermost parent, or this window when it has no parent.
     */
    virtual void* func_slot3c();

    /**
     * @brief Store the parent window.
     * @param associated Parent window.
     */
    virtual void func_slot40(void* associated)
    {
        parent_window = associated;
    }

    /**
     * @brief Return the parent window.
     * @return Parent window, or null.
     */
    virtual void* func_slot44()
    {
        return parent_window;
    }

    /**
     * @brief Store the next window.
     * @param associated Next window.
     */
    virtual void func_slot48(void* associated);

    /**
     * @brief Return the next window.
     * @return Next window, or null.
     */
    virtual void* func_slot4c();

    /**
     * @brief Store the resource slot the window's widgets are created from.
     * @param value Resource slot.
     */
    virtual void func_slot50(u32 value);

    /**
     * @brief Return the resource slot the window's widgets are created from.
     * @return Resource slot.
     */
    virtual u32 func_slot54();

    /**
     * @brief Return the window's container.
     * @return Container holding the window's widgets.
     */
    virtual LibContainer* func_slot58();

    virtual void func_slot5c();

    /**
     * @brief Show a help line.
     * @param text_key Message key or relative index.
     */
    virtual void func_slot60(s32 text_key);

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6c();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7c();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8c();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9c();

    virtual void func_slota0();

    virtual void func_slota4();

    virtual void func_slota8();

    virtual void func_slotac();

    virtual u8 func_slotb0();

    virtual u8 func_slotb4();

    virtual u8 func_slotb8();

    virtual u8 func_slotbc();

    virtual s32 func_slotc0();

    virtual s32 func_slotc4();

    virtual s32 func_slotc8();

    virtual s32 func_slotcc();

    virtual s32 func_slotd0();

    virtual s32 func_slotd4();

    virtual s32 func_slotd8();

    virtual s32 func_slotdc();

    virtual void func_slote0();

    virtual void func_slote4();

    virtual u8 func_slote8();

    virtual void func_slotec(u8 value);

    virtual void func_slotf0();

    u32 resource_slot;
    u8 next_menu;
    u8 unk09;
    u16 menu_argument;
    u8 input_locked;
    u8 direction_presses;
    u8 unk0e[2];
    LibContainer* window_container;
    FieldWindowPanelList panels;
    FieldWindowScissorList scissors;
    FieldWindowTextList texts;
    FieldWindowNumberList numbers;
    FieldWindowLabelList string_labels;
    FieldClass15AFB8 unk50;
    FieldWindowImageList images;
    FieldClass15AFD8 unk68;
    FieldWindowGridList grids;
    FieldWindowStepperList steppers;
    FieldWindowMarkerList markers;
    void* parent_window;
    void* next_window;
    float container_x;
    float container_y;
};

#endif
