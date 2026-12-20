#include "include_asm.h"
#include "overlays/cmc/cmc.h"
#include "main/utility.h"

extern FieldWindowRuntime* g_menu_runtime;

void func_420D20(LibMarker* object, u32 color);

/**
 * @brief Return the resource slot the window's widgets are created from.
 * @return Resource slot.
 */
u32 FieldMenuWindow::get_resource_slot()
{
    return resource_slot;
}

/**
 * @brief Request controller action 0x79 and hide the nested display.
 * @return One.
 */
u8 TrophyNoDataWindow::on_confirm()
{
    CardMenuController* controller = unka8;

    if (controller != 0)
    {
        controller->unk54 = 0x79;

        if (controller->unk54 != 0)
        {
            controller->dispatch_window_request();
        }
    }

    set_visible(0);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return One.
 */
s32 TrophyNoDataWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 56.0f, 200.0f, 13);
    LibPanel* panel = new (0) LibPanel;
    unkac = new (0) LibTextWidget;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 528.0f, 128.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(unkac, static_cast<s32>(associated), 0x234A, 0, 16.0f, 16.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, unkac);
    return 1;
}

/** @brief Destroy the window. */
TrophyNoDataWindow::~TrophyNoDataWindow()
{
}

/**
 * @brief Request controller action 0x79, hide the nested display, and select the second choice.
 * @return Two.
 */
u8 TrophySkipConfirmWindow::on_cancel()
{
    CardMenuController* controller = unka8;

    if (controller != 0)
    {
        controller->unk54 = 0x79;

        if (controller->unk54 != 0)
        {
            controller->dispatch_window_request();
        }
    }

    set_visible(0);
    selector->set_selection(1);
    unkb0->set_tint(0x808080);
    unkb4->set_tint(0x288080);
    marker->set_underline_target(unkb4);
    return 2;
}

/**
 * @brief Confirm the first choice, or behave like func_slotb4 for the second.
 * @return Zero while the selector is still moving, otherwise one.
 */
u8 TrophySkipConfirmWindow::on_confirm()
{
    if (selector->is_moving())
    {
        return 0;
    }

    if (selector->get_selection() == 0)
    {
        set_input_locked(1);
        set_state(0xFF, 0x40);
        unka8->unk54 = 0;
        ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

        if (record != 0)
        {
            record->unk25_6 = 0;
        }

        unka8->func_003583B0();
    }
    else
    {
        CardMenuController* controller = unka8;

        if (controller != 0)
        {
            controller->unk54 = 0x79;

            if (controller->unk54 != 0)
            {
                controller->dispatch_window_request();
            }
        }
    }

    set_visible(0);
    selector->set_selection(1);
    unkb0->set_tint(0x808080);
    unkb4->set_tint(0x288080);
    marker->set_underline_target(unkb4);
    return 1;
}

/**
 * @brief Lock or unlock the window's input.
 * @param value Nonzero to lock.
 */
void FieldMenuWindow::set_input_locked(u8 value)
{
    input_locked = value;
}

/** @brief Move the selector in direction two and recolour the choices. */
void TrophySkipConfirmWindow::on_right_repeat()
{
    if (selector->move_selection(2) != 1)
    {
        u16 selected = selector->get_selection();

        for (s32 index = 0; index < 2; index++)
        {
            LibTextWidget* text = static_cast<LibTextWidget*>(texts.at(index)->value);

            if (index == selected)
            {
                text->set_tint(0x288080);
                marker->set_underline_target(text);
            }
            else
            {
                text->set_tint(0x808080);
            }
        }
    }
}

/** @brief Move the selector in direction three and recolour the choices. */
void TrophySkipConfirmWindow::on_left_repeat()
{
    if (selector->move_selection(3) != 1)
    {
        u16 selected = selector->get_selection();

        for (s32 index = 0; index < 2; index++)
        {
            LibTextWidget* text = static_cast<LibTextWidget*>(texts.at(index)->value);

            if (index == selected)
            {
                text->set_tint(0x288080);
                marker->set_underline_target(text);
            }
            else
            {
                text->set_tint(0x808080);
            }
        }
    }
}

/**
 * @brief Create the panel, the question and both choices, the selector, and its marker.
 * @param associated Full resource source word.
 * @return One.
 */
s32 TrophySkipConfirmWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 20.0f, 180.0f, 13);
    LibPanel* panel = new (0) LibPanel;
    unkac = new (0) LibTextWidget;
    unkb0 = new (0) LibTextWidget;
    unkb4 = new (0) LibTextWidget;
    selector = new (0) FieldSelectionWidget;
    marker = new (0) FieldTextUnderline;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 600.0f, 164.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(unkac, static_cast<s32>(associated), 0x2349, 0, 16.0f, 16.0f, 568.0f, 120.0f);
    lib_text_init_resource_rectangle(unkb0, static_cast<s32>(associated), 0x7E8, 0, 188.0f, 128.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(unkb4, static_cast<s32>(associated), 0x7E9, 0, 328.0f, 128.0f, 0.0f, 0.0f);
    unkac->set_horizontal_align(1);
    lib_container_attach_widget(window_container, unkac);
    lib_container_attach_widget(window_container, unkb0);
    lib_container_attach_widget(window_container, unkb4);
    texts.append(unkb0);
    texts.append(unkb4);
    selector->setup_selection_grid(2, 1, 1, 1, 1, 188.0f, 140.0f, 140.0f, 0.0f);
    lib_container_attach_widget(window_container, selector);
    marker->init_text_underline(unkb4, 0x288080);
    lib_container_attach_widget(window_container, marker);
    unkb4->set_tint(0x288080);
    marker->set_underline_target(unkb4);
    return 1;
}

/** @brief Destroy the dialog. */
TrophySkipConfirmWindow::~TrophySkipConfirmWindow()
{
}

/** @brief While this is the focused window, colour each choice by its record state and move the marker. */
void TrophySlotSelectWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    if (is_input_locked())
    {
        return;
    }

    u16 selected = selector->get_selection();

    if (linked->func_0035AFD0(0) == 2)
    {
        first_text->set_tint(0x288080);

        if (marker != 0 && selected == 0)
        {
            marker->set_underline_target(first_text);
            func_420D20(marker, 0x288080);
        }
    }
    else
    {
        first_text->set_tint(0x505050);

        if (marker != 0 && selected == 0)
        {
            marker->set_underline_target(first_text);
            func_420D20(marker, 0x505050);
        }
    }

    if (linked->func_0035AFD0(1) == 2)
    {
        second_text->set_tint(0x288080);

        if (marker != 0 && selected == 1)
        {
            marker->set_underline_target(second_text);
            func_420D20(marker, 0x288080);
        }
    }
    else
    {
        second_text->set_tint(0x505050);

        if (marker != 0 && selected == 1)
        {
            marker->set_underline_target(second_text);
            func_420D20(marker, 0x505050);
        }
    }
}

/**
 * @brief Return whether the window's input is locked.
 * @return Nonzero while locked (a menu switch is pending).
 */
u8 FieldMenuWindow::is_input_locked()
{
    return input_locked;
}

/**
 * @brief Return the window with the input focus.
 * @return Focus window.
 */
void* FieldMenuController::get_focus_window()
{
    return focus;
}

/** @brief Move the child selector forward. */
void TrophySlotSelectWindow::on_down_repeat()
{
    selector->move_selection(1);
}

/** @brief Move the child selector backward. */
void TrophySlotSelectWindow::on_up_repeat()
{
    selector->move_selection(0);
}

/**
 * @brief Request the controller action, hide this window's nested display, and return status two.
 * @return Two.
 */
u8 TrophySlotSelectWindow::on_cancel()
{
    CardMenuController* controller = unka8;

    if (controller != 0)
    {
        controller->unk54 = 0x7A;

        if (controller->unk54 != 0)
        {
            controller->dispatch_window_request();
        }
    }

    set_visible(0);
    return 2;
}

/**
 * @brief Pick the selected record when its state is two, or request controller window 0x6C otherwise.
 * @return Zero while the selector is still moving, three when the record isn't ready, otherwise one.
 */
u8 TrophySlotSelectWindow::on_confirm()
{
    if (selector->is_moving())
    {
        return 0;
    }

    u16 selected = selector->get_selection();
    u16 state = linked->func_0035AFD0(selected);
    g_field_runtime->message_arguments[1] = static_cast<s16>(selected + 1);

    if (state != 2)
    {
        unka8->request_window(0x6C);
        return 3;
    }

    unka8->request_window(0x73);
    linked->unk5c = -1;
    linked->func_0035ADD0(selected, 1);

    if (unka8 != 0)
    {
        CardMessageWindow* window = unka8->unk4c;
        window->unkB8 = selected;
        window->unkB9 = 1;
    }

    set_visible(0);
    return 1;
}

/**
 * @brief Create the panel, the two choices and their selector and marker.
 * @param associated Full resource source word.
 * @return Zero when the controller has no linked object, otherwise one.
 */
s32 TrophySlotSelectWindow::create_widgets(u32 associated)
{
    linked = reinterpret_cast<CardTask*>(unka8->get_card_task());

    if (linked == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 140.0f, 212.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    first_text = new (0) LibTextWidget;
    second_text = new (0) LibTextWidget;
    selector = new (0) FieldSelectionWidget;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 360.0f, 112.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    panels.append(panel);
    lib_text_init_resource_rectangle(first_text, static_cast<s32>(associated), 0x513, 0, 70.0f, 24.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(second_text, static_cast<s32>(associated), 0x514, 0, 70.0f, 64.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, first_text);
    lib_container_attach_widget(window_container, second_text);
    selector->setup_selection_grid(1, 2, 1, 0, 1, 70.0f, 36.0f, 0.0f, 40.0f);
    lib_container_attach_widget(window_container, selector);
    marker = new (0) FieldTextUnderline;
    marker->init_text_underline(first_text, 0x288080);
    lib_container_attach_widget(window_container, marker);
    return 1;
}

/**
 * @brief Return the linked memory card handler.
 * @return Handler pointer as a word.
 */
s32 CardMenuController::get_card_task()
{
    return reinterpret_cast<s32>(linked_object);
}

/** @brief Destroy the window and its Field parent. */
TrophySlotSelectWindow::~TrophySlotSelectWindow()
{
}

/**
 * @brief Request controller action 0x79 and hide the nested display.
 * @return One.
 */
u8 TrophyCorruptWindow::on_confirm()
{
    CardMenuController* controller = unka8;

    if (controller != 0)
    {
        controller->unk54 = 0x79;

        if (controller->unk54 != 0)
        {
            controller->dispatch_window_request();
        }
    }

    set_visible(0);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return One.
 */
s32 TrophyCorruptWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 78.0f, 180.0f, 13);
    LibPanel* panel = new (0) LibPanel;
    unkac = new (0) LibTextWidget;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 486.0f, 164.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(unkac, static_cast<s32>(associated), 0x2348, 0, 16.0f, 16.0f, 454.0f, 120.0f);
    lib_container_attach_widget(window_container, unkac);
    return 1;
}

/** @brief Destroy the window. */
TrophyCorruptWindow::~TrophyCorruptWindow()
{
}

/**
 * @brief Request controller action 0x79 and hide the nested display once the selector stops.
 * @return Zero while the selector is still moving, otherwise one.
 */
u8 TrophyNoDataConfirmWindow::on_cancel()
{
    if (selector->is_moving())
    {
        return 0;
    }

    CardMenuController* controller = unka8;
    controller->unk54 = 0x79;

    if (controller->unk54 != 0)
    {
        controller->dispatch_window_request();
    }

    set_visible(0);
    return 1;
}

/**
 * @brief Confirm the first choice, or request controller action 0x79 for the second.
 * @return Zero while the selector is still moving, otherwise one.
 */
u8 TrophyNoDataConfirmWindow::on_confirm()
{
    if (selector->is_moving())
    {
        return 0;
    }

    if (selector->get_selection() == 0)
    {
        set_input_locked(1);
        set_state(0xFF, 0x40);
        unka8->unk54 = 0;
        ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

        if (record != 0)
        {
            record->unk25_6 = 0;
        }

        unka8->func_003583B0();
    }
    else
    {
        CardMenuController* controller = unka8;
        controller->unk54 = 0x79;

        if (controller->unk54 != 0)
        {
            controller->dispatch_window_request();
        }
    }

    set_visible(0);
    return 1;
}

/** @brief Move the selector in direction two and recolour the choices. */
void TrophyNoDataConfirmWindow::on_right_repeat()
{
    if (selector->move_selection(2) != 1)
    {
        u16 selected = selector->get_selection();

        for (s32 index = 0; index < 2; index++)
        {
            LibTextWidget* text = static_cast<LibTextWidget*>(texts.at(index)->value);

            if (index == selected)
            {
                text->set_tint(0x288080);
                marker->set_underline_target(text);
            }
            else
            {
                text->set_tint(0x808080);
            }
        }
    }
}

/** @brief Move the selector in direction three and recolour the choices. */
void TrophyNoDataConfirmWindow::on_left_repeat()
{
    if (selector->move_selection(3) != 1)
    {
        u16 selected = selector->get_selection();

        for (s32 index = 0; index < 2; index++)
        {
            LibTextWidget* text = static_cast<LibTextWidget*>(texts.at(index)->value);

            if (index == selected)
            {
                text->set_tint(0x288080);
                marker->set_underline_target(text);
            }
            else
            {
                text->set_tint(0x808080);
            }
        }
    }
}

/**
 * @brief Create the panel, the question and both choices, the selector, and its marker.
 * @param associated Full resource source word.
 * @return One.
 */
s32 TrophyNoDataConfirmWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 52.0f, 158.0f, 13);
    LibPanel* panel = new (0) LibPanel;
    unkac = new (0) LibTextWidget;
    unkb0 = new (0) LibTextWidget;
    unkb4 = new (0) LibTextWidget;
    selector = new (0) FieldSelectionWidget;
    marker = new (0) FieldTextUnderline;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 520.0f, 232.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(unkac, static_cast<s32>(associated), 0x2345, 0, 16.0f, 40.0f, 488.0f, 120.0f);
    lib_text_init_resource_rectangle(unkb0, static_cast<s32>(associated), 0x7E8, 0, 168.0f, 196.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(unkb4, static_cast<s32>(associated), 0x7E9, 0, 288.0f, 196.0f, 0.0f, 0.0f);
    unkac->set_horizontal_align(1);
    unkac->set_vertical_align(1);
    lib_container_attach_widget(window_container, unkac);
    lib_container_attach_widget(window_container, unkb0);
    lib_container_attach_widget(window_container, unkb4);
    texts.append(unkb0);
    texts.append(unkb4);
    selector->setup_selection_grid(2, 1, 1, 1, 1, 168.0f, 208.0f, 120.0f, 0.0f);
    lib_container_attach_widget(window_container, selector);
    marker->init_text_underline(unkb4, 0x288080);
    lib_container_attach_widget(window_container, marker);
    unkb4->set_tint(0x288080);
    marker->set_underline_target(unkb4);
    marker->tracking = 1;
    return 1;
}

/** @brief Destroy the dialog. */
TrophyNoDataConfirmWindow::~TrophyNoDataConfirmWindow()
{
}

/**
 * @brief Request controller action 0x79 and hide the nested display.
 * @return One.
 */
u8 TrophyLoadFailedWindow::on_confirm()
{
    CardMenuController* controller = unka8;

    if (controller != 0)
    {
        controller->unk54 = 0x79;

        if (controller->unk54 != 0)
        {
            controller->dispatch_window_request();
        }
    }

    set_visible(0);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return One.
 */
s32 TrophyLoadFailedWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 98.0f, 208.0f, 13);
    LibPanel* panel = new (0) LibPanel;
    unkac = new (0) LibTextWidget;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 444.0f, 112.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(unkac, static_cast<s32>(associated), 0x2344, 0, 16.0f, 16.0f, 412.0f, 120.0f);
    lib_container_attach_widget(window_container, unkac);
    return 1;
}

/** @brief Destroy the window. */
TrophyLoadFailedWindow::~TrophyLoadFailedWindow()
{
}

/**
 * @brief Set bit 6 of the checked record's byte 0x25, lock the window, and run the controller's closing step.
 * @return One.
 */
u8 TrophyLoadedWindow::on_confirm()
{
    set_input_locked(1);
    set_state(0xFF, 0x40);
    unka8->unk54 = 0;
    ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

    if (record != 0)
    {
        record->unk25_6 = 1;
    }

    unka8->func_003583B0();
    set_visible(0);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return One.
 */
s32 TrophyLoadedWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 98.0f, 208.0f, 13);
    LibPanel* panel = new (0) LibPanel;
    unkac = new (0) LibTextWidget;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 444.0f, 112.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(unkac, static_cast<s32>(associated), 0x2343, 0, 16.0f, 16.0f, 412.0f, 120.0f);
    lib_container_attach_widget(window_container, unkac);
    return 1;
}

/** @brief Destroy the window. */
TrophyLoadedWindow::~TrophyLoadedWindow()
{
}

/** @brief Once this is the focused window and the linked object has finished, hide the window and request the follow-up window its result codes select. */
void TrophyCheckingWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() == this)
    {
        CardTask* result = unkac;

        if (result->unk34 != 0)
        {
            s32 first = result->unk30;
            s32 second = result->unk4c;
            set_visible(0);

            if (first < 0)
            {
                if (first == -2)
                {
                    unka8->request_window(0x7B);
                    return;
                }
                else
                {
                    unka8->request_window(0x75);
                    return;
                }
            }
            else if (first == 0 && second == 0)
            {
                unka8->request_window(0x74);
                return;
            }
            else if (second == 0x81)
            {
                unka8->request_window(0x7B);
                return;
            }
            else if (second == 0x83)
            {
                unka8->request_window(0x78);
                return;
            }
            else if (second == 0x86)
            {
                unka8->request_window(0x75);
                return;
            }
        }
    }
}

/**
 * @brief Take the controller's linked object, then create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when the controller has no linked object, otherwise one.
 */
s32 TrophyCheckingWindow::create_widgets(u32 associated)
{
    unkac = reinterpret_cast<CardTask*>(unka8->get_card_task());

    if (unkac == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 100.0f, 202.0f, 13);
    LibPanel* panel = new (0) LibPanel;
    unkb0 = new (0) LibTextWidget;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 440.0f, 164.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(unkb0, static_cast<s32>(associated), 0x2342, 0, 16.0f, 16.0f, 408.0f, 120.0f);
    lib_container_attach_widget(window_container, unkb0);
    return 1;
}

/** @brief Destroy the window. */
TrophyCheckingWindow::~TrophyCheckingWindow()
{
}

/**
 * @brief Request controller action 0x79 and hide the nested display.
 * @return One.
 */
u8 TrophyNoCardWindow::on_cancel()
{
    CardMenuController* controller = unka8;

    if (controller != 0)
    {
        controller->unk54 = 0x79;

        if (controller->unk54 != 0)
        {
            controller->dispatch_window_request();
        }
    }

    set_visible(0);
    return 1;
}

/**
 * @brief Request controller action 0x79 and hide the nested display.
 * @return One.
 */
u8 TrophyNoCardWindow::on_confirm()
{
    CardMenuController* controller = unka8;

    if (controller != 0)
    {
        controller->unk54 = 0x79;

        if (controller->unk54 != 0)
        {
            controller->dispatch_window_request();
        }
    }

    set_visible(0);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when either widget couldn't be allocated, otherwise one.
 */
s32 TrophyNoCardWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 52.0f, 208.0f, 14);
    LibPanel* panel = new (0) LibPanel;
    unkac = new (0) LibTextWidget;

    if (panel == 0 || unkac == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 540.0f, 120.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(unkac, static_cast<s32>(associated), 0x519, 0, 24.0f, 24.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, unkac);
    return 1;
}

/** @brief Destroy the window. */
TrophyNoCardWindow::~TrophyNoCardWindow()
{
}

/**
 * @brief Show a help line; the base window does nothing.
 * @param text_key Message key or relative index.
 */
void FieldMenuWindow::show_help(s32 text_key)
{
}

/**
 * @brief Return the window that shows help lines.
 * @return Help window.
 */
void* FieldMenuController::get_help_window()
{
    return help;
}

/**
 * @brief Give a window the input focus.
 * @param value Window that receives the button hooks.
 */
void FieldMenuController::set_focus_window(void* value)
{
    focus = value;
}
