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

class LibContainer;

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

    /** @brief Destroy the window's grids, steppers and container, then queue the window for release. */
    virtual void destroy_window();

    /**
     * @brief Create the window's container with default settings and remember the resource slot.
     * @param associated Resource slot the window's widgets are created from.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param code Container transform code.
     * @return One when the container exists and the slot is nonzero, otherwise zero.
     */
    virtual s32 create_container(u32 associated, float x, float y, s32 code);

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
    virtual s32 create_placed_container(u32 associated, s32 first, s32 second, s32 third, float x, float y, float z);

    /**
     * @brief Show or hide the widgets in the selected widget lists.
     * @param flag Visibility flag; grids get the full word, the other widgets its low byte.
     * @param list_mask WINDOW_LIST_* bits selecting the lists.
     */
    virtual void set_lists_visible(u32 flag, u32 list_mask);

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
    virtual void set_visible(u32 flag);

    /**
     * @brief Lock or unlock the window's input.
     * @param value Nonzero to lock.
     */
    virtual void set_input_locked(u8 value);

    /**
     * @brief Return whether the window's input is locked.
     * @return Nonzero while locked (a menu switch is pending).
     */
    virtual u8 is_input_locked();

    /**
     * @brief Store the menu to switch to.
     * @param value FieldMenuId, or zero for none.
     */
    virtual void set_next_menu(u8 value);

    /**
     * @brief Return the menu the window asks to switch to.
     * @return FieldMenuId, or zero for none.
     */
    virtual u8 get_next_menu();

    /**
     * @brief Store the argument for the next menu.
     * @param value Menu argument.
     */
    virtual void set_menu_argument(u16 value);

    /**
     * @brief Return the argument for the next menu.
     * @return Menu argument, or a FieldMenuArgument value.
     */
    virtual u16 get_menu_argument();

    /**
     * @brief Follow the parent-window chain to its root.
     * @return Outermost parent, or this window when it has no parent.
     */
    virtual void* get_root_window();

    /**
     * @brief Store the parent window.
     * @param window Parent window.
     */
    virtual void set_parent_window(void* window)
    {
        parent_window = window;
    }

    /**
     * @brief Return the parent window.
     * @return Parent window, or null.
     */
    virtual void* get_parent_window()
    {
        return parent_window;
    }

    /**
     * @brief Store the next window.
     * @param window Next window.
     */
    virtual void set_next_window(void* window);

    /**
     * @brief Return the next window.
     * @return Next window, or null.
     */
    virtual void* get_next_window();

    /**
     * @brief Store the resource slot the window's widgets are created from.
     * @param value Resource slot.
     */
    virtual void set_resource_slot(u32 value);

    /**
     * @brief Return the resource slot the window's widgets are created from.
     * @return Resource slot.
     */
    virtual u32 get_resource_slot();

    /**
     * @brief Return the window's container.
     * @return Container holding the window's widgets.
     */
    virtual LibContainer* get_container();

    /** @brief Run the window's per-frame work; the base window does nothing. */
    virtual void update();

    /**
     * @brief Show a help line; the base window does nothing.
     * @param text_key Message key or relative index.
     */
    virtual void show_help(s32 text_key);

    /** @brief React to a child window handing the input back; the base window does nothing. */
    virtual void on_focus_returned();

    /** @brief Handle up on the pad, repeating while held; the base window ignores it. */
    virtual void on_up_repeat();

    /** @brief Handle down on the pad, repeating while held; the base window ignores it. */
    virtual void on_down_repeat();

    /** @brief Handle left on the pad, repeating while held; the base window ignores it. */
    virtual void on_left_repeat();

    /** @brief Handle right on the pad, repeating while held; the base window ignores it. */
    virtual void on_right_repeat();

    /** @brief Handle the configured confirm button while it is held; the base window ignores it. */
    virtual void on_confirm_held();

    /** @brief Handle the configured cancel button while it is held; the base window ignores it. */
    virtual void on_cancel_held();

    /** @brief Handle the button bound to triangle by default while it is held; the base window ignores it. */
    virtual void on_triangle_held();

    /** @brief Handle the button bound to square by default while it is held; the base window ignores it. */
    virtual void on_square_held();

    /** @brief Handle the button bound to L1 by default while it is held; the base window ignores it. */
    virtual void on_l1_held();

    /** @brief Handle the button bound to R1 by default while it is held; the base window ignores it. */
    virtual void on_r1_held();

    /** @brief Handle the button bound to L2 by default while it is held; the base window ignores it. */
    virtual void on_l2_held();

    /** @brief Handle the button bound to R2 by default while it is held; the base window ignores it. */
    virtual void on_r2_held();

    /** @brief Handle Start while it is held; the base window ignores it. */
    virtual void on_start_held();

    /** @brief Handle Select while it is held; the base window ignores it. */
    virtual void on_select_held();

    /** @brief Handle a single up press when the window takes direction presses; the base window ignores it. */
    virtual void on_up();

    /** @brief Handle a single down press when the window takes direction presses; the base window ignores it. */
    virtual void on_down();

    /** @brief Handle a single left press when the window takes direction presses; the base window ignores it. */
    virtual void on_left();

    /** @brief Handle a single right press when the window takes direction presses; the base window ignores it. */
    virtual void on_right();

    /**
     * @brief Handle a press of the configured confirm button.
     * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
     * returns zero.
     */
    virtual u8 on_confirm();

    /**
     * @brief Handle a press of the configured cancel button.
     * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
     * returns zero.
     */
    virtual u8 on_cancel();

    /**
     * @brief Handle a press of the button bound to triangle by default.
     * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
     * returns zero.
     */
    virtual u8 on_triangle();

    /**
     * @brief Handle a press of the button bound to square by default.
     * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
     * returns zero.
     */
    virtual u8 on_square();

    /**
     * @brief Handle a press of the button bound to L1 by default.
     * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
     * returns zero.
     */
    virtual s32 on_l1();

    /**
     * @brief Handle a press of the button bound to R1 by default.
     * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
     * returns zero.
     */
    virtual s32 on_r1();

    /**
     * @brief Handle a press of the button bound to L2 by default.
     * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
     * returns zero.
     */
    virtual s32 on_l2();

    /**
     * @brief Handle a press of the button bound to R2 by default.
     * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
     * returns zero.
     */
    virtual s32 on_r2();

    /**
     * @brief Handle the button bound to L1 by default, repeating while held.
     * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
     * zero.
     */
    virtual s32 on_l1_repeat();

    /**
     * @brief Handle the button bound to R1 by default, repeating while held.
     * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
     * zero.
     */
    virtual s32 on_r1_repeat();

    /**
     * @brief Handle the button bound to L2 by default, repeating while held.
     * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
     * zero.
     */
    virtual s32 on_l2_repeat();

    /**
     * @brief Handle the button bound to R2 by default, repeating while held.
     * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
     * zero.
     */
    virtual s32 on_r2_repeat();

    /** @brief Handle a press of Start; the base window ignores it. */
    virtual void on_start();

    /** @brief Handle a press of Select; the base window ignores it. */
    virtual void on_select();

    /**
     * @brief Report whether single direction presses go to the on_up to on_right handlers.
     * @return Nonzero when they do.
     */
    virtual u8 uses_direction_presses();

    /**
     * @brief Choose whether single direction presses go to the on_up to on_right handlers.
     * @param value Nonzero to send them there.
     */
    virtual void set_direction_presses(u8 value);

    /** @brief Unused hook; no window overrides or calls it. */
    virtual void reserved_slot();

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
    FieldWindowUnusedList1 unused_list_1;
    FieldWindowImageList images;
    FieldWindowUnusedList2 unused_list_2;
    FieldWindowGridList grids;
    FieldWindowStepperList steppers;
    FieldWindowMarkerList markers;
    void* parent_window;
    void* next_window;
    float container_x;
    float container_y;
};

#endif
