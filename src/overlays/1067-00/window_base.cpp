#include "include_asm.h"
#include "overlays/1067-00/window_base.h"
#include "main/resident_data.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/1067-00/menu_runtime.h"

/**
 * @brief Follow the parent-window chain to its root.
 * @return Outermost parent, or this window when it has no parent.
 */
void* FieldMenuWindow::get_root_window()
{
    FieldMenuWindow* window = this;

    if (window->get_parent_window())
    {
        do
        {
            window = (FieldMenuWindow*)window->get_parent_window();
        } while (window->get_parent_window());
    }

    return window;
}

/**
 * @brief Lock the window's input and ask the menu manager to switch menus.
 * @param code Menu to switch to (a FieldMenuId).
 * @param flags Argument for the new menu, or a FieldMenuArgument value.
 */
void FieldMenuWindow::set_state(u8 code, u16 flags)
{
    set_input_locked(1);
    next_menu = code;
    menu_argument = flags;
}

/**
 * @brief Show or hide the window's container.
 * @param flag Visibility flag.
 */
void FieldMenuWindow::set_visible(u32 flag)
{
    if (window_container)
    {
        window_container->visible = flag;
    }
}

/**
 * @brief Show or hide the widgets in the selected widget lists.
 * @param flag Visibility flag; grids get the full word, the other widgets its low byte.
 * @param list_mask WINDOW_LIST_* bits selecting the lists.
 */
void FieldMenuWindow::set_lists_visible(u32 flag, u32 list_mask)
{
    if (list_mask & WINDOW_LIST_PANELS)
    {
        FieldListNode* node = panels.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & WINDOW_LIST_TEXTS)
    {
        FieldListNode* node = texts.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & WINDOW_LIST_GRIDS)
    {
        for (FieldListNode* node = grids.head->next; node; node = node->next)
        {
            set_grid_visible(static_cast<FieldGridSelector*>(node->value), flag);
        }

        FieldListNode* node = steppers.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<FieldGridSelector*>(node->value)->draws_enabled = value;
        }
    }

    if (list_mask & WINDOW_LIST_NUMBERS)
    {
        FieldListNode* node = numbers.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & WINDOW_LIST_LABELS)
    {
        FieldListNode* node = string_labels.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & WINDOW_LIST_MARKERS)
    {
        FieldListNode* node = markers.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & WINDOW_LIST_IMAGES)
    {
        FieldListNode* node = images.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }
}

/**
 * @brief Queue a constructed container.
 * @param container Container to queue.
 * @return Zero for a null container, otherwise one.
 */
static inline u8 queue_container(LibContainer* container)
{
    if (!container)
    {
        return 0;
    }

    lib_queue_display_object(g_field_runtime, container);
    return 1;
}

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
s32 FieldMenuWindow::create_placed_container(u32 associated, s32 first, s32 second, s32 third, float x, float y, float z)
{
    window_container = new (0) LibContainer;

    if (queue_container(window_container) == 0 || !associated)
    {
        return 0;
    }

    lib_container_init(window_container, x, y, first, second, z, third);
    set_resource_slot(associated);
    container_x = x;
    container_y = y;
    return 1;
}

/**
 * @brief Create the window's container with default settings and remember the resource slot.
 * @param associated Resource slot the window's widgets are created from.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param code Container transform code.
 * @return One when the container exists and the slot is nonzero, otherwise zero.
 */
s32 FieldMenuWindow::create_container(u32 associated, float x, float y, s32 code)
{
    window_container = new (0) LibContainer;

    if (queue_container(window_container) == 0 || !associated)
    {
        return 0;
    }

    lib_container_init(window_container, x, y, code, 0, 0.0f, 0);
    set_resource_slot(associated);
    container_x = x;
    container_y = y;
    return 1;
}

/** @brief Destroy the window's grids, steppers and container, then queue the window for release. */
void FieldMenuWindow::destroy_window()
{
    void* grid = 0;

    while (grids.pop_grid(&grid))
    {
        ((LibListObject*)grid)->destroy();
    }

    void* stepper = 0;

    while (steppers.pop_stepper(&stepper))
    {
        ((LibListObject*)stepper)->destroy();
    }

    if (window_container)
    {
        static_cast<LibCallbackTransform&>(*window_container).destroy();
    }

    resident_enqueue_object(g_resident_release_queues, this);
}

FieldMenuWindow::~FieldMenuWindow()
{
}

FieldMenuWindow::FieldMenuWindow()
{
    resource_slot = 0;
    next_menu = 0;
    menu_argument = FIELD_MENU_KEEP_ARGUMENT;
    input_locked = 0;
    window_container = 0;
    parent_window = 0;
    next_window = 0;
    direction_presses = 0;
    container_y = 0.0f;
    container_x = 0;
}
