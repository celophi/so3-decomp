#include "include_asm.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/camera_context.h"
#include "main/sound.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/lib/color_fade.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/cequip/cequip.h"
#include "overlays/cstatus/text.h"
#include "overlays/cskill/text.h"
#include "overlays/citem/citem.h"
#include "overlays/cconfig/config_controller.h"
#include "overlays/cmc/cmc.h"
#include "overlays/ctactics/ctactics.h"
#include "overlays/cshop/cshop.h"
#include "overlays/citemcreation/item_creation_state.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "overlays/1067-00/status_damage.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/lib/depth_of_field.h"
#include "main/sound_set.h"
#include "main/utility.h"
#include "overlays/1067-00/row_containers.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/1067-00/music_loader.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_sounds.h"
#include "sdk/main/libkernl_00121940.h"
#include "types.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_clist_h_name_3[];
extern const char g_cviewmanager_cpp_name[];

/** Steps of field_advance_menu_load. */
enum FieldMenuLoadState
{
    MENU_LOAD_IDLE = 0,
    MENU_LOAD_REQUEST = 1,
    MENU_LOAD_FADE_OUT = 2,
    MENU_LOAD_RELEASE = 3,
    MENU_LOAD_WAIT_RESOURCES = 4,
    MENU_LOAD_LAUNCH = 5,
    MENU_LOAD_FADE_IN = 6,
    MENU_LOAD_WAIT_FADE_IN = 7,
    MENU_LOAD_DONE = 8
};

/** Phases of FieldMenuManager::update. */
enum FieldMenuPhase
{
    MENU_PHASE_IDLE = 0,
    MENU_PHASE_START = 1,
    MENU_PHASE_START_2 = 2,
    MENU_PHASE_WAIT_MENU = 3,
    MENU_PHASE_LOAD = 4,
    MENU_PHASE_RUN = 6,
    MENU_PHASE_FADE_OUT = 7,
    MENU_PHASE_RELEASE = 8,
    MENU_PHASE_DONE = 9
};

/** @brief Allocate the head node and start the list empty. */
FieldWindowMarkerList::FieldWindowMarkerList()
{
    head = new (85, g_clist_h_name_3) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_3, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowMarkerList::~FieldWindowMarkerList()
{
    clear_markers();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_markers()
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

/** @brief Allocate the head node and start the list empty. */
FieldWindowStepperList::FieldWindowStepperList()
{
    head = new (85, g_clist_h_name_3) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_3, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowStepperList::~FieldWindowStepperList()
{
    clear_steppers();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_steppers()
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
 * @brief Remove the first value from the list.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
s32 FieldCountedList::pop_stepper(void** value)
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

/** @brief Allocate the head node and start the list empty. */
FieldWindowGridList::FieldWindowGridList()
{
    head = new (85, g_clist_h_name_3) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_3, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowGridList::~FieldWindowGridList()
{
    clear_grids();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_grids()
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
 * @brief Remove the first value from the list.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
s32 FieldCountedList::pop_grid(void** value)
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

/** @brief Allocate the head node and start the list empty. */
FieldWindowUnusedList2::FieldWindowUnusedList2()
{
    head = new (85, g_clist_h_name_3) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_3, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowUnusedList2::~FieldWindowUnusedList2()
{
    clear_unused_list_2();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_unused_list_2()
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

/** @brief Allocate the head node and start the list empty. */
FieldWindowImageList::FieldWindowImageList()
{
    head = new (85, g_clist_h_name_3) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_3, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowImageList::~FieldWindowImageList()
{
    clear_images();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_images()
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

/** @brief Allocate the head node and start the list empty. */
FieldWindowUnusedList1::FieldWindowUnusedList1()
{
    head = new (85, g_clist_h_name_3) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_3, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowUnusedList1::~FieldWindowUnusedList1()
{
    clear_unused_list_1();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_unused_list_1()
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

/** @brief Allocate the head node and start the list empty. */
FieldWindowLabelList::FieldWindowLabelList()
{
    head = new (85, g_clist_h_name_3) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_3, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowLabelList::~FieldWindowLabelList()
{
    clear_labels();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_labels()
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

/** @brief Allocate the head node and start the list empty. */
FieldWindowNumberList::FieldWindowNumberList()
{
    head = new (85, g_clist_h_name_3) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_3, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowNumberList::~FieldWindowNumberList()
{
    clear_numbers();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_numbers()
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

/** @brief Allocate the head node and start the list empty. */
FieldWindowTextList::FieldWindowTextList()
{
    head = new (85, g_clist_h_name_3) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_3, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowTextList::~FieldWindowTextList()
{
    clear_texts();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_texts()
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

/** @brief Allocate the head node and start the list empty. */
FieldWindowScissorList::FieldWindowScissorList()
{
    head = new (85, g_clist_h_name_3) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_3, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowScissorList::~FieldWindowScissorList()
{
    clear_scissors();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_scissors()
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

/** @brief Allocate the head node and start the list empty. */
FieldWindowPanelList::FieldWindowPanelList()
{
    head = new (85, g_clist_h_name_3) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_3, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldWindowPanelList::~FieldWindowPanelList()
{
    clear_panels();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_panels()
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
 * @brief Report this object's list kind.
 * @return Always 3.
 */
s32 FieldMenuManager::get_default_list_kind()
{
    return 3;
}

/**
 * @brief Queue a non-null window for removal by the runtime update.
 * @param manager Menu manager holding the pending removals.
 * @param window Window to remove after the current update.
 */
void field_queue_window_removal(FieldMenuManager* manager, FieldMenuWindow* window)
{
    if (window != 0)
    {
        manager->removals.append_window(window);
    }
}

/**
 * @brief Start one of the menu's eight sounds, restarting it when it is already playing.
 * @param manager Menu manager.
 * @param sound Sound slot.
 * @return One when the sound was started; zero for a slot out of range.
 */
static inline s32 play_menu_sound(FieldMenuManager* manager, s16 sound)
{
    u32 index = sound;

    if (sound < 0 || sound >= MENU_SOUND_COUNT)
    {
        return 0;
    }

    if (manager->sounds[index] == -1)
    {
        manager->sounds[index] = resident_sound_play(g_sound, index, 0, 0, RESIDENT_SOUND_VOLUME_FULL, RESIDENT_SOUND_PAN_CENTRE, 0);
    }
    else
    {
        if (static_cast<u8>(resident_sound_is_active(g_sound, manager->sounds[index])) == 1)
        {
            manager->last_stop_result = static_cast<u8>(resident_sound_stop(g_sound, manager->sounds[index], 0));
            manager->sounds[index] = -1;
        }

        manager->sounds[index] = resident_sound_play(g_sound, sound, 0, 0, RESIDENT_SOUND_VOLUME_FULL, RESIDENT_SOUND_PAN_CENTRE, 0);
    }

    return 1;
}

/**
 * @brief Start one of the menu's eight sounds.
 * @param manager Menu manager.
 * @param sound Sound slot.
 * @return One when the sound was started; zero for a slot out of range.
 */
s32 field_play_menu_sound(FieldMenuManager* manager, s16 sound)
{
    return play_menu_sound(manager, sound);
}

static const u32 MENU_REPEAT_DELAY = 4;

/**
 * @brief Return the configured button masks.
 * @return Button masks, one per menu command.
 */
static inline u16* menu_buttons()
{
    return reinterpret_cast<u16*>(g_field_context_ref->settings_record);
}

/**
 * @brief Return the pad state.
 * @return Pad state.
 */
static inline const FieldInputState* menu_pad()
{
    return g_field_context_ref->context->input;
}

/**
 * @brief Pass the pressed, repeated and held buttons to the active window's handlers.
 * @param window Active window.
 * @return The sound the handler asked for, zero for none.
 */
inline void FieldMenuManager::dispatch_buttons(FieldMenuWindow* window, u8& result)
{
    result = 0;
    u32 pressed = menu_pad()->pressed[0];
    u32 repeat = menu_pad()->repeated[0];

    if (repeat_delay_4 != 0)
    {
        repeat_delay_4--;
    }

    if (repeat_delay_5 != 0)
    {
        repeat_delay_5--;
    }

    if (repeat_delay_6 != 0)
    {
        repeat_delay_6--;
    }

    if (repeat_delay_7 != 0)
    {
        repeat_delay_7--;
    }

    if (pressed & menu_buttons()[0])
    {
        result = window->on_confirm();
    }
    else if (pressed & menu_buttons()[1])
    {
        result = window->on_cancel();
    }
    else if (pressed & menu_buttons()[2])
    {
        result = window->on_triangle();
    }
    else if (pressed & menu_buttons()[3])
    {
        result = window->on_square();
    }
    else
    {
        if ((repeat & menu_buttons()[4]) && repeat_delay_4 == 0)
        {
            repeat_delay_4 = MENU_REPEAT_DELAY;
            result = window->on_l1_repeat();

            if (result != 0)
            {
                return;
            }
        }

        if ((repeat & menu_buttons()[5]) && repeat_delay_5 == 0)
        {
            repeat_delay_5 = MENU_REPEAT_DELAY;
            result = window->on_r1_repeat();

            if (result != 0)
            {
                return;
            }
        }

        if ((repeat & menu_buttons()[6]) && repeat_delay_6 == 0)
        {
            repeat_delay_6 = MENU_REPEAT_DELAY;
            result = window->on_l2_repeat();

            if (result != 0)
            {
                return;
            }
        }

        if ((repeat & menu_buttons()[7]) && repeat_delay_7 == 0)
        {
            repeat_delay_7 = MENU_REPEAT_DELAY;
            result = window->on_r2_repeat();

            if (result != 0)
            {
                return;
            }
        }

        if (pressed & menu_buttons()[4])
        {
            result = window->on_l1();
        }
        else if (pressed & menu_buttons()[5])
        {
            result = window->on_r1();
        }
        else if (pressed & menu_buttons()[6])
        {
            result = window->on_l2();
        }
        else if (pressed & menu_buttons()[7])
        {
            result = window->on_r2();
        }
        else if (pressed & PAD_START)
        {
            window->on_start();
        }
        else if (pressed & PAD_SELECT)
        {
            window->on_select();
        }
        else
        {
            if (window->uses_direction_presses())
            {
                if (pressed & PAD_UP)
                {
                    window->on_up();
                    return;
                }

                if (pressed & PAD_DOWN)
                {
                    window->on_down();
                    return;
                }

                if (pressed & PAD_LEFT)
                {
                    window->on_left();
                    return;
                }

                if (pressed & PAD_RIGHT)
                {
                    window->on_right();
                    return;
                }
            }

            u16* buttons = menu_buttons();
            const FieldInputState* pad = menu_pad();

            if (buttons[0] & pad->held[0])
            {
                window->on_confirm_held();
            }
            else if (buttons[1] & pad->held[0])
            {
                window->on_cancel_held();
            }
            else if (buttons[2] & pad->held[0])
            {
                window->on_triangle_held();
            }
            else if (buttons[3] & pad->held[0])
            {
                window->on_square_held();
            }
            else if (buttons[4] & pad->held[0])
            {
                window->on_l1_held();
            }
            else if (buttons[5] & pad->held[0])
            {
                window->on_r1_held();
            }
            else if (buttons[6] & pad->held[0])
            {
                window->on_l2_held();
            }
            else if (buttons[7] & pad->held[0])
            {
                window->on_r2_held();
            }
            else if (pad->held[0] & PAD_START)
            {
                window->on_start_held();
            }
            else if (pad->held[0] & PAD_SELECT)
            {
                window->on_select_held();
            }
            else
            {
                if (menu_pad()->repeated[0] & PAD_UP)
                {
                    window->on_up_repeat();
                }

                if (menu_pad()->repeated[0] & PAD_DOWN)
                {
                    window->on_down_repeat();
                }

                if (menu_pad()->repeated[0] & PAD_LEFT)
                {
                    window->on_left_repeat();
                }

                if (menu_pad()->repeated[0] & PAD_RIGHT)
                {
                    window->on_right_repeat();
                }
            }
        }
    }
}

/**
 * @brief Pass the pad's buttons to the active window and play the sound for its result.
 *
 * Pressed configured buttons come first, then the auto-repeat of buttons 4 to 7 (every fourth frame), then Start,
 * Select and the d-pad, then held buttons, and with nothing held the d-pad's auto-repeat. A button handler returns
 * the sound to play: 1 to 3 play that sound slot, 4 plays MENU_SOUND_CURSOR.
 * @param window Active window.
 * @return One once the menu is running; zero for a null window or while loading.
 */
u8 FieldMenuManager::handle_input(FieldMenuWindow* window)
{
    if (window == 0)
    {
        return 0;
    }

    if (phase != MENU_PHASE_RUN)
    {
        return 0;
    }

    u8 result;
    dispatch_buttons(window, result);

    switch (result)
    {
        case 1:
            play_menu_sound(this, 1);
            break;
        case 2:
            play_menu_sound(this, 2);
            break;
        case 3:
            play_menu_sound(this, 3);
            break;
        case 4:
            play_menu_sound(this, MENU_SOUND_CURSOR);
            break;
        case 0:
            break;
    }

    return 1;
}

/**
 * @brief Create the requested menu's controller, register it, and make it the active State.
 *
 * Every menu overlay loads at the same address, so each case calls the
 * constructor of whichever overlay the manager loaded for that menu.
 * @param manager Menu manager.
 * @param menu Menu to open.
 * @return True when the controller's record selection was created; false for an unknown menu.
 */
s32 field_launch_menu(FieldMenuManager* manager, u8 menu)
{
    u8 result = 0;

    switch (menu)
    {
    case FIELD_MENU_MAIN:
    {
        FieldMainMenu* controller = new (367, g_cviewmanager_cpp_name) FieldMainMenu;
        g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
        manager->controller = controller;
        result = controller->setup();
        break;
    }
    case FIELD_MENU_ITEM:
    {
        ItemController* controller = new (375, g_cviewmanager_cpp_name) ItemController;
        g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
        manager->controller = controller;
        result = controller->setup();
        break;
    }
    case FIELD_MENU_EQUIP:
    {
        EquipController* controller = new (381, g_cviewmanager_cpp_name) EquipController;
        g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
        manager->controller = controller;
        result = controller->setup();
        break;
    }
    case FIELD_MENU_SKILL:
    {
        SkillController* controller = new (387, g_cviewmanager_cpp_name) SkillController;
        g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
        manager->controller = controller;
        result = controller->setup();
        break;
    }
    case FIELD_MENU_STATUS:
    {
        StatusResourceState* controller = new (393, g_cviewmanager_cpp_name) StatusResourceState;
        g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
        manager->controller = controller;
        result = controller->setup();
        break;
    }
    case FIELD_MENU_CONFIG:
    {
        ConfigController* controller = new (399, g_cviewmanager_cpp_name) ConfigController;
        g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
        manager->controller = controller;
        result = controller->setup();
        break;
    }
    case FIELD_MENU_TACTICS:
    {
        TacticsController* controller = new (405, g_cviewmanager_cpp_name) TacticsController;
        g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
        manager->controller = controller;
        result = controller->setup();
        break;
    }
    case FIELD_MENU_CARD:
    {
        CardMenuController* controller = new (411, g_cviewmanager_cpp_name) CardMenuController;
        g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
        manager->controller = controller;
        controller->set_menu_argument(manager->argument);
        result = controller->setup();
        break;
    }
    case 9:
    case 10:
        break;
    case FIELD_MENU_SHOP:
    {
        ShopState* controller = new (424, g_cviewmanager_cpp_name) ShopState;
        g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
        shop_set_id(controller, manager->argument);
        manager->controller = controller;
        result = controller->setup();
        break;
    }
    case FIELD_MENU_ITEM_CREATION:
    {
        ItemCreationSelectedDisplayState* controller = new (431, g_cviewmanager_cpp_name) ItemCreationSelectedDisplayState;
        g_update_list->append_node(static_cast<FieldMenuController*>(controller), LibUpdateList::DEFAULT_NODE_KIND);
        manager->controller = controller;
        result = controller->setup();
        break;
    }
    default:
        debug_report_error(437, g_cviewmanager_cpp_name, 0xEA64, 0, 0, 0, 0);
        break;
    }

    if (result == 0)
    {
        debug_report_error(442, g_cviewmanager_cpp_name, 0xEA87, 0, 0, 0, 0);
        return false;
    }

    return true;
}

/**
 * @brief Return the field object that owns the screen effects.
 * @return Field display object.
 */
static inline FieldDisplayScript* field_display()
{
    return g_field_context_ref->context->script;
}

/**
 * @brief Select the resources for a menu.
 * @param owner Menu owner.
 * @param menu Menu to open.
 * @param argument Menu argument.
 * @return The menu's keyed resource, or -1 when it has none.
 */
static inline s32 menu_resource_key(FieldMenuOwner* const& owner, s32 menu, s32 argument)
{
    return owner->select_menu_resources(menu, argument);
}

/**
 * @brief Advance the menu load: request resources, fade out, release the old controller, launch the new one and fade in.
 * @param manager Menu manager.
 * @return Load state after this step, or zero while waiting on resources or when the launch fails.
 */
u8 field_advance_menu_load(FieldMenuManager* manager)
{
    switch (manager->load_state)
    {
        case MENU_LOAD_IDLE:
            break;
        case MENU_LOAD_REQUEST:
            manager->ready = 0;
            manager->resource_key = menu_resource_key(manager->owner, manager->menu, manager->argument);

            if (manager->resource_key != -1)
            {
                manager->request->start_keyed_resource_request(manager->resource_key, 1);
                manager->request->set_next_resource_request(manager->owner->menu_resource_key, 0);
            }
            else
            {
                manager->request->start_keyed_resource_request(manager->owner->menu_resource_key, 0);
            }

            if (manager->skip_transition != 0)
            {
                manager->skip_transition = 0;
                manager->load_state = MENU_LOAD_LAUNCH;
                manager->transition_time = 4.0f;
            }
            else
            {
                start_screen_transition(field_display(), 0, 0, 0x80000000, 0, 0, 0, 10.0f, 0.0f, 0.0f);
                FieldColorTransition* transition;
                (transition = field_display()->effects.transition)->depth = g_screen_overlay_depth;
                transition->draw_bucket_default = 10;
                manager->load_state = MENU_LOAD_FADE_OUT;
                manager->transition_time = 4.0f;
            }

            break;
        case MENU_LOAD_FADE_OUT:
            if ((u8)is_transition_running(field_display()->effects.transition) == 0)
            {
                manager->load_state = MENU_LOAD_RELEASE;
            }

            break;
        case MENU_LOAD_RELEASE:
            if (manager->controller != 0)
            {
                manager->controller->release_children();
                manager->controller->destroy_menu();
                manager->controller = 0;
            }

            manager->ready = 0;

            if (manager->resource_key != -1)
            {
                manager->load_state = MENU_LOAD_WAIT_RESOURCES;
            }
            else
            {
                manager->load_state = MENU_LOAD_LAUNCH;
            }

            break;
        case MENU_LOAD_WAIT_RESOURCES:
            if (manager->request->overlay_ready == 0)
            {
                return 0;
            }

            manager->load_state = MENU_LOAD_LAUNCH;
        case MENU_LOAD_LAUNCH:
        {
            FieldMenuOwner* owner = manager->owner;

            if (owner->menu_display->menu_display_ready == 0)
            {
                return 0;
            }

            if (owner->field_hidden == 0)
            {
                return 0;
            }

            if (manager->request->overlay_was_ready == 0)
            {
                return 0;
            }

            if (manager->request->request_completed == 0)
            {
                return 0;
            }

            manager->request->menu = manager->menu;

            bool launched = field_launch_menu(manager, manager->menu);

            if (!launched)
            {
                return 0;
            }

            manager->request->deliver_completed_request();
            manager->load_state = MENU_LOAD_FADE_IN;
        }
        case MENU_LOAD_FADE_IN:
        {
            start_screen_transition(field_display(), 0, 0x80000000, 0, 0, 0, 0, manager->transition_time, 0.0f, 0.0f);
            FieldColorTransition* transition = field_display()->effects.transition;
            transition->set_area(LibScreenRect(0, 0, 768, 448), g_screen_overlay_depth);
            transition->draw_bucket_default = 10;
            manager->load_state = MENU_LOAD_WAIT_FADE_IN;
            manager->timer = 0.0f;
        }
        case MENU_LOAD_WAIT_FADE_IN:
            if ((u8)is_transition_running(field_display()->effects.transition) == 0)
            {
                manager->load_state = MENU_LOAD_DONE;
                static_cast<FieldMenuWindow*>(manager->controller->get_focus_window())->set_input_locked(0);
            }

            if (!(manager->timer < 2.0f))
            {
                manager->ready = 1;
            }
            else
            {
                manager->timer += 1.0f;
            }

            break;
    }

    return manager->load_state;
}

u8 field_advance_menu_load(FieldMenuManager* manager);

extern FieldMenuRuntime* g_menu_runtime;

/** @brief Load the requested menu, poll the active controller for the next menu or a close request, flush deferred window removals and fade out on close. */
void FieldMenuManager::update()
{
    switch (phase)
    {
        case MENU_PHASE_IDLE:
            break;
        case MENU_PHASE_START:
            phase = MENU_PHASE_START_2;
            break;
        case MENU_PHASE_START_2:
            phase = MENU_PHASE_WAIT_MENU;
            break;
        case MENU_PHASE_WAIT_MENU:
            if (menu == FIELD_MENU_NONE)
            {
                break;
            }

            phase = MENU_PHASE_LOAD;
            load_state = MENU_LOAD_REQUEST;
        case MENU_PHASE_LOAD:
            if (field_advance_menu_load(this) != MENU_LOAD_DONE)
            {
                break;
            }

            phase = MENU_PHASE_RUN;
        case MENU_PHASE_RUN:
        {
            if (controller == 0)
            {
                break;
            }

            FieldMenuWindow* window = static_cast<FieldMenuWindow*>(controller->get_focus_window());
            u8 next = window->get_next_menu();

            if (next != 0)
            {
                switch (next & 0xFF)
                {
                    case FIELD_MENU_CLOSE:
                        phase = MENU_PHASE_FADE_OUT;
                        break;
                    default:
                        menu = next;

                        if (window->get_menu_argument() != FIELD_MENU_KEEP_ARGUMENT)
                        {
                            argument = window->get_menu_argument();
                        }

                        phase = MENU_PHASE_LOAD;
                        load_state = MENU_LOAD_REQUEST;
                        break;
                }

                return;
            }

            controller->update_windows();

            if (ready == 0)
            {
                break;
            }

            FieldCursorParker* child = controller->cursor_parker;

            if (child != 0)
            {
                switch (child->state)
                {
                    case CURSOR_PARKER_PARK:
                        return;
                    case CURSOR_PARKER_PARKED:
                        child->state = CURSOR_PARKER_READY;
                        break;
                }
            }

            handle_input(window);

            if (removals.count != 0)
            {
                void* value = 0;

                while (removals.pop_window(&value))
                {
                    controller->remove_child(value);
                }

                removals.clear_windows();
            }

            if (shown == 0)
            {
                shown = 1;
            }

            break;
        }
        case MENU_PHASE_FADE_OUT:
        {
            start_screen_transition(field_display(), 0, 0, 0x80000000, 0, 0, 0, 10.0f, 0.0f, 0.0f);
            FieldColorTransition* transition;
            (transition = field_display()->effects.transition)->depth = g_screen_overlay_depth;
            transition->draw_bucket_default = 10;
            phase = MENU_PHASE_RELEASE;
            break;
        }
        case MENU_PHASE_RELEASE:
            if ((u8)is_transition_running(field_display()->effects.transition) != 0)
            {
                break;
            }

            if (controller != 0)
            {
                FieldMenuWindow* window = static_cast<FieldMenuWindow*>(controller->get_focus_window());

                if (window->get_menu_argument() == FIELD_MENU_CLOSE_WITHOUT_FADE)
                {
                    g_menu_runtime->owner->closed_without_fade = 1;
                }

                controller->release_children();
                controller->destroy_menu();
                controller = 0;
            }

            closed = 1;
            phase = MENU_PHASE_DONE;
            break;
        case MENU_PHASE_DONE:
            break;
    }
}

/**
 * @brief Set the menu the manager loads and its argument; FIELD_MENU_NO_SAVE clears the manager's can_save.
 * @param manager Menu manager.
 * @param menu FieldMenuId to load.
 * @param argument Menu argument.
 * @return Always 1.
 */
s32 field_select_menu(FieldMenuManager* manager, s32 menu, u32 argument)
{
    manager->menu = menu;

    if (argument != 0)
    {
        manager->argument = argument;
    }
    else
    {
        manager->argument = 0;
    }

    if (((u16)argument) & FIELD_MENU_NO_SAVE)
    {
        manager->can_save = 0;
    }
    else
    {
        manager->can_save = 1;
    }

    return 1;
}

/** @brief Detach the manager and add it to the resident release queue. */
void FieldMenuManager::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the manager. */
FieldMenuManager::~FieldMenuManager()
{
}

/** @brief Start waiting for a menu, with no sounds playing and the argument kept. */
FieldMenuManager::FieldMenuManager()
{
    controller = 0;
    resource_key = 0;
    menu = 0;
    argument = FIELD_MENU_KEEP_ARGUMENT;
    owner = 0;
    request = 0;
    repeat_delay_6 = 0;
    repeat_delay_7 = 0;
    phase = MENU_PHASE_WAIT_MENU;
    load_state = MENU_LOAD_IDLE;
    selected_command = 0;
    skip_transition = 0;
    memset(sounds, 0, sizeof(sounds));
    last_stop_result = 0;
    ready = 0;
    selected_character = 0;
    closed = 0;
    shown = 0;
    transition_time = 0.0f;
    unk6c = 0;
    unk70 = 0;
    timer = 0.0f;
    can_save = 0;
    repeat_delay_4 = 0;
    // repeat_delay_6 and repeat_delay_7 are cleared twice in the original.
    repeat_delay_6 = 0;
    repeat_delay_5 = 0;
    repeat_delay_7 = 0;
}
