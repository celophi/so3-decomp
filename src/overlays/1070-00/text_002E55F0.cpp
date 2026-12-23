#include "include_asm.h"
#include "overlays/1070-00/text_002E55F0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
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

static const float PANEL_RESUME_DELAY = 10.0f;

/**
 * @brief Return resident state entry 4.
 * @return Entry 4.
 */
static inline FieldRuntimeValues* resident_entry4()
{
    return reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
}

/**
 * @brief Length of a vector's x, y and z.
 * @param v Vector to measure.
 * @return The length.
 */
static inline float vector_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

FieldPooledHermiteVectorTrack* field_take_hermite_vector_track(LibTrackPool<FieldPooledHermiteVectorTrack>* pool);

extern LibTrackPool<FieldPooledHermiteVectorTrack>* g_vector_curve_track_pool;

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

void func_494D80(void* object);

extern u8 D_179D40[];
extern void* D_001B6620;

void func_121E80(void* owner, void* object);

extern FieldContextRef* D_001B64B0;

void func_001E30E0(void* object, float value, s32 first, s32 second);

extern u8 D_329170[];

void func_001FDB60(void);

void func_001FD9E0(void* object);

void func_462CF0(void);

void func_001EEA50(void* object);

void func_4EABF0(void);

void func_4D7EB0(void* object);

/** Partial callback interface with a method at offset 0x10. */
class FieldCallbackDispatch10Local
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void callback();
};

/** Partial receiver whose flag byte is at offset 0x28. */
typedef struct FieldSetFlag28
{
    u8 unk00[0x28];
    u8 unk28_0 : 1;
    u8 unk28_1_7 : 7;
} FieldSetFlag28;

/** Partial receiver whose flag byte is at offset 0x50. */
typedef struct FieldSetFlag50
{
    u8 unk00[0x50];
    u8 unk50_0 : 1;
    u8 unk50_1_7 : 7;
} FieldSetFlag50;

/** Partial target with two observed float fields and an update byte. */
typedef struct FieldFloatPairTarget24
{
    u8 unk00[0x24];
    float unk24;
    float unk28;
    u8 unk2c[0x14];
    u8 unk40;
} FieldFloatPairTarget24;

/** Partial receiver with an optional mutable target at offset 0x30. */
typedef struct FieldFloatPairOwner30
{
    u8 unk00[0x30];
    FieldFloatPairTarget24* unk30;
} FieldFloatPairOwner30;

/** Partial receiver with three zeroed words at offsets 0x3C0, 0x3C4, and 0x3C8. */
struct FieldZeroState3C0
{
    u8 unk00[0x3C0];
    u32 unk3c0;
    u32 unk3c4;
    u32 unk3c8;
};

/**
 * @brief Refresh the shared context's object at offset 0x44.
 * @return One after the update call.
 */
s32 func_002E55F0(void)
{
    func_001E30E0(*(void**)((u8*)D_001B64B0->context + 0x44), 0.0f, 8, 2);
    return 1;
}

void func_002E5630(void* object)
{
}

void func_002E5640(void* object)
{
}

void func_002E5650(void* object)
{
}

void func_002E5660(void* object)
{
}

/** @brief Count down the page delay, then move the selection and scroll the rows, or redraw the rows when asked. */
void FieldMenuListWindow::update()
{
    if (this->FieldMenuListNavigator::page_delay)
    {
        this->FieldMenuListNavigator::page_delay--;
    }

    if (this->FieldMenuListNavigator::input_active)
    {
        s32 active = static_cast<LibMovingWidget*>(this->FieldMenuListNavigator::list_cursor)->arrived != 0;
        active = active ? this->FieldMenuListNavigator::pad29[1] == 0 : active;

        if (active)
        {
            this->FieldMenuListNavigator::selected_index = this->FieldMenuListNavigator::cursor_cell + this->FieldMenuListNavigator::top_row * this->FieldMenuListNavigator::columns;
            FieldRuntime* runtime = g_field_runtime;
            FieldRuntime::ButtonMap* buttons = runtime->button_map;
            u16 pressed = runtime->inputs[0].pressed;

            if (!(pressed & buttons->buttons[0]) && (pressed & buttons->buttons[1]))
            {
                this->FieldMenuListNavigator::selected_index = -1;
            }

            (&static_cast<FieldMenuListNavigator&>(*this))->handle_navigation();
        }

        (&static_cast<FieldMenuListNavigator&>(*this))->step_scroll();
    }
    else if (this->FieldMenuListNavigator::refresh_pending)
    {
        this->refresh_rows(this->FieldMenuListNavigator::top_row);
        this->FieldMenuListNavigator::refresh_pending = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E5760);

s32 func_002E5890(void* object)
{
    return 1;
}

/** @brief Release the list window and its base display lists. */
FieldMenuListWindow::~FieldMenuListWindow()
{
}

/** @brief Initialize the list window and its display slots. */
FieldMenuListWindow::FieldMenuListWindow()
{
    FieldMenuListNavigator::list_cursor = 0;
    FieldMenuListNavigator::scroll_indicator = 0;
    selection_marker = 0;
    list_entry_count = 0;
    FieldMenuListNavigator::enabled_directions = 0;
    FieldMenuListNavigator::pad30[0] = 0;
    input_active = 0;
    refresh_pending = 0;
    FieldMenuListNavigator::list_category = 0xFF;

    for (s32 i = 0; i <= 14; i++)
    {
        row_texts[i] = 0;
    }

    FieldMenuWindow();
    FieldMenuListNavigator::marker_tracks = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", handle_navigation__22FieldMenuListNavigatorFv);

/**
 * @brief Store the selected entry and report whether confirm or cancel was pressed.
 * @param object List state.
 * @return 1 for confirm, 0xFFFF for cancel (the selected entry becomes -1), otherwise 0.
 */
u16 poll_list_choice(FieldMenuListState* object)
{
    object->selected_index = object->cursor_cell + object->top_row * object->columns;
    FieldRuntime* runtime = g_field_runtime;
    FieldRuntime::ButtonMap* buttons = runtime->button_map;
    u16 pressed = runtime->inputs[0].pressed;
    s32 result = 0;

    if (pressed & buttons->buttons[0])
    {
        result = 1;
    }
    else if (pressed & buttons->buttons[1])
    {
        result = -1;
        object->selected_index = result;
    }

    return result;
}

/**
 * @brief Step the list's row scroll and move the scroll indicator with it.
 */
void FieldMenuListNavigator::step_scroll()
{
    if (pad29[1] == 1)
    {
        scroll_progress = 0.0f;
        pad29[1] = 2;

        if ((s8)pad29[0] < 0)
        {
            refresh_rows(top_row - 1);
            scroll_offset = -row_height;
        }
    }

    if (pad29[1] == 2)
    {
        float step = (float)(u32)row_height / 4.0f * g_field_runtime->rate;

        if ((s8)pad29[0] < 0)
        {
            scroll_progress -= step;
            scroll_offset += step;

            if (scroll_offset >= 0.0f)
            {
                scroll_offset = 0.0f;
                scroll_progress = 0.0f;
                top_row--;
                pad29[1] = 0;
            }
        }
        else
        {
            scroll_progress += step;
            float position = scroll_offset - step;
            scroll_offset = position;

            if (position <= -(float)(u32)row_height)
            {
                scroll_offset = 0.0f;
                scroll_progress = 0.0f;
                top_row++;
                refresh_rows(top_row);
                pad29[1] = 0;
            }
        }

        set_scroll_position(scroll_offset);
        LibListIndicator* indicator = (LibListIndicator*)scroll_indicator;
        indicator->position = 100.0f * (scroll_progress + (float)(top_row * row_height)) / (float)(total_rows * row_height);
        indicator->needs_redraw = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E60E0);

void func_002E62E0(FieldFloatResetState* object, u8 first, u8 second, u16 third, u16 fourth)
{
    object->unk26 = first;
    object->unk27 = second;
    object->unk1a = third;
    object->unk1c = fourth;
    object->unk08 = object->unk34;
    object->unk0c = object->unk38;
    object->unk22 = 0;
    object->unk28 = 0;
    object->unk2c = 0;
}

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

void func_002E63D0(FieldByteTargetOwner10* object, u8 value)
{
    FieldByteTargetCB* target = object->unk10;

    if (target != 0)
    {
        target->unkCB = value;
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E67B0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6BA0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6D40);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6F50);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7160);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7300);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E74A0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7640);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E77E0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7980);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7B20);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7CC0);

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

s32 func_002E7E60(void* object)
{
    return 3;
}

void field_queue_window_removal(void* object, s32 enabled)
{
    if (enabled != 0)
    {
        func_001EEA50((u8*)object + 0x30);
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

    u8 result = 0;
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
                goto play;
            }
        }

        if ((repeat & menu_buttons()[5]) && repeat_delay_5 == 0)
        {
            repeat_delay_5 = MENU_REPEAT_DELAY;
            result = window->on_r1_repeat();

            if (result != 0)
            {
                goto play;
            }
        }

        if ((repeat & menu_buttons()[6]) && repeat_delay_6 == 0)
        {
            repeat_delay_6 = MENU_REPEAT_DELAY;
            result = window->on_l2_repeat();

            if (result != 0)
            {
                goto play;
            }
        }

        if ((repeat & menu_buttons()[7]) && repeat_delay_7 == 0)
        {
            repeat_delay_7 = MENU_REPEAT_DELAY;
            result = window->on_r2_repeat();

            if (result != 0)
            {
                goto play;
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
                    goto play;
                }

                if (pressed & PAD_DOWN)
                {
                    window->on_down();
                    goto play;
                }

                if (pressed & PAD_LEFT)
                {
                    window->on_left();
                    goto play;
                }

                if (pressed & PAD_RIGHT)
                {
                    window->on_right();
                    goto play;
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

play:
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E8910);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", field_advance_menu_load__FP16FieldMenuManager);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", update__16FieldMenuManagerFv);

s32 func_002E9550(void* object, u8 value, s32 flags)
{
    u8* state = (u8*)object;
    state[0x18] = value;

    if (flags != 0)
    {
        *(u16*)(state + 0x1A) = flags;
    }
    else
    {
        *(u16*)(state + 0x1A) = 0;
    }

    u16 low_flags = (u16)flags;

    if ((low_flags & 8) != 0)
    {
        state[0x88] = 0;
    }
    else
    {
        state[0x88] = 1;
    }

    return 1;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002E9590(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/** @brief Destroy the manager. */
FieldMenuManager::~FieldMenuManager()
{
}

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E9750);

/** @brief Clear the sound list's pointer to this loader unless a newer loader replaced it. */
FieldMusicLoader::~FieldMusicLoader()
{
    if (!replaced)
    {
        g_field_context_ref->context->sounds->music_loader = 0;
    }
}

/** Dropped item that hops, spins and fades out, with vtable D_15B090 in main data. */
class FieldItemDrop : public FieldObject
{
public:
    FieldItemDrop();

    /** @brief Destroy the object. */
    virtual ~FieldItemDrop();

    /** @brief Fade, spin and drop the object, releasing it once it has faded out. */
    virtual void update();

    /**
     * @brief Run the base release handler, detach the object, then release it.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /** @brief Push the object's transform. */
    virtual void apply_motion();

    float life;
    float spin_angle;
    float fall_speed;
    float bounce_speed;
    float ground_y;
    u8 spins_forward : 1;
    u8 ground_recorded : 1;
    u8 unkb4_2_7 : 6;
    u8 unkb5[0xB];
};


FieldItemDrop::~FieldItemDrop()
{
}

void func_002E9AF0(void* object)
{
    func_001FD9E0(object);
    func_4D7EB0(object);
    ((FieldCallbackDispatch10Local*)object)->callback();
}

void func_002E9B30(void)
{
    func_001FDB60();
}

void FieldItemDrop::update()
{
    if (!ground_recorded)
    {
        ground_y = position.y;
        ground_recorded = 1;
    }

    life -= g_frame_ticks;

    if (life <= 0.0f)
    {
        float width = (life + 16.0f) / 16.0f;
        scale.z = width;
        scale.x = width;

        if (width <= 0.0f)
        {
            lib_object_detach_owner(this);
            release();
            return;
        }

        scale_changed = 1;
    }

    float dt = g_frame_ticks;
    float speed = spins_forward ? 0.05f : -0.05f;
    spin_angle += speed * dt;
    LibVector4 direction;
    LibVector4 angles;
    LibVector4 target_rotation;
    direction.x = -lib_sine_degree9(spin_angle);
    direction.y = 0.0f;
    direction.z = lib_cosine_degree9(spin_angle);
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(&angles, &direction, 0.0f);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&target_rotation), &angles.x);
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&rotation), reinterpret_cast<FieldVec4B*>(&rotation),
                               reinterpret_cast<FieldVec4B*>(&target_rotation), 1.0f);
    position.y += fall_speed * g_frame_ticks;
    fall_speed += 0.5f * g_frame_ticks;

    if (!(position.y <= ground_y))
    {
        position.y = ground_y;
        bounce_speed = fall_speed = 0.5f * bounce_speed;
    }

    FieldObject::update();
}

FieldItemDrop::FieldItemDrop()
{
    type_flags |= FIELD_TYPE_ITEM_DROP;
    object_id = 0x7FFFFFFF;
    life = 285.0f;
    spin_angle = 0.0f;
    fall_speed = -10.0f;
    bounce_speed = -10.0f;
    spins_forward = field_random() & 1;
    ground_recorded = 0;
    resource_key = 0xF900;
    load_resource(0xF900);

    for (LibModel* entry = static_cast<LibModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0)); entry != 0;
         entry = static_cast<LibModel*>(lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), entry)))
    {
        if (entry->type_id == 0x100)
        {
            entry->draw_flags |= LIB_DRAW_BUCKET_7;
        }
    }
}

void func_002E9E80(FieldWordState20* object)
{
    object->unk20 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E9E90);

void FieldItemPanel::load_level_table()
{
    table = static_cast<u16*>(g_field_context_ref->context->archives->find_entry_data('ITEM', 0, 0));
}

void func_002EA0E0(FieldFlagOwner4C* object)
{
    if (object->unk4c != 0)
    {
        object->unk4c->unk4d_4 = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA110);

/**
 * @brief Destroy the panel's model and draw buffer and delay its next update.
 * @param object Panel.
 */
static inline void release_retained(FieldItemPanel* object)
{
    if (object->model != 0)
    {
        object->model->destroy();
        object->model = 0;
    }

    if (!object->buffer_attached)
    {
        delete object->draw_buffer;
        object->draw_buffer = 0;
    }

    object->draw_buffer = 0;
    object->buffer_attached = 0;
    object->resume_delay = PANEL_RESUME_DELAY;
}

void FieldItemPanel::release_retained_objects()
{
    release_retained(this);
}


void FieldItemPanel::on_map_load(s32 flag)
{
    if (flag != 0 && !unk55_0)
    {
        resident_entry4()->fixed.chain_timer = 0.0f;
    }

    unk55_0 = flag;
    previous_map_index = map_index;
    map_index = g_field_context_ref->context->loader->map_index;
    resume_delay = PANEL_RESUME_DELAY;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA320);


void FieldItemPanel::step_timer()
{
    float* timer = &resident_entry4()->fixed.chain_timer;

    if (*timer > 1.0f)
    {
        *timer -= 3.0f;

        if (*timer < 1.0f)
        {
            *timer = 1.0f;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA480);

static const float PANEL_HIDDEN_X = -140.0f;

enum FieldDropChainFlag
{
    DROP_CHAIN_ACTIVE = 0x1
};

/**
 * @brief End the drop chain, forget the recent maps and hide the panel.
 * @param object Panel.
 */
static inline void reset_entry_timer(FieldItemPanel* object)
{
    FieldRuntimeValues* entry = resident_entry4();
    entry->fixed.chain_timer = 0.0f;
    entry->fixed.drop_count = 0;
    s32 flags = entry->flags[9];
    flags &= ~DROP_CHAIN_ACTIVE;
    entry->flags[9] = flags;
    object->slide_x = PANEL_HIDDEN_X;
    memset(entry->fixed.recent_maps, 0, sizeof(entry->fixed.recent_maps));
}

void FieldItemPanel::reset_timer()
{
    reset_entry_timer(this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EB7D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EB8C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EBA20);

s32 func_002EBA30(void* object)
{
    return 14;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002EBA40(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_002EBA70(void* object)
{
}

/**
 * @brief Read the size of an indexed buffer slot.
 * @param index Slot index, from 0 through 2.
 * @return The stored buffer size.
 */
s32 FieldBufferSlots::get_buffer_slot_size(s32 index) const
{
    return buffer_sizes[index];
}

/**
 * @brief Read the aligned pointer of an indexed buffer slot.
 * @param index Slot index, from 0 through 2.
 * @return The stored aligned buffer pointer.
 */
void* FieldBufferSlots::get_aligned_buffer_slot(s32 index) const
{
    return aligned_buffers[index];
}

/**
 * @brief Attach an allocation to an empty buffer slot and store its aligned address.
 * @param allocation Allocation to attach.
 * @param size Allocation size; must be positive.
 * @param index Slot index from zero to two.
 * @return One when attached, or zero when rejected.
 */
u8 FieldBufferSlots::attach_buffer_slot(void* allocation, s32 size, s32 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (index > 2)
    {
        return 0;
    }

    if (size <= 0)
    {
        return 0;
    }

    if (buffer_allocations[index] != 0)
    {
        return 0;
    }

    void*& buffer = buffer_allocations[index];
    buffer_sizes[index] = size;
    buffer = allocation;
    aligned_buffers[index] = (void*)(((u32)buffer + 127) & ~0x7F);
    return 1;
}

/**
 * @brief Find an indexed record by following relative offsets in the aligned resource allocation.
 * @param object Receiver containing the resource allocation.
 * @param index Zero-based record index.
 * @return The record header, or null if the allocation or indexed record is absent.
 */
FieldResourceRecord* field_find_resource_record(const FieldBufferSlots* object, s32 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (object->block_chain_allocation == 0)
    {
        return 0;
    }

    FieldResourceRecord* record = (FieldResourceRecord*)(((u32)object->block_chain_allocation + 127) & ~0x7F);

    for (s32 position = 0; ; position++)
    {
        if (position == index)
        {
            return record;
        }

        record = record->next_offset == 0 ? 0 : (FieldResourceRecord*)((u8*)record + record->next_offset);

        if (record == 0)
        {
            break;
        }
    }

    return 0;
}

/**
 * @brief Store a size and install the allocation if the size is positive and the slot is empty.
 * @param allocation Allocation to install.
 * @param size Allocation size to store.
 * @return One if the allocation was installed, otherwise zero.
 */
u8 FieldBufferSlots::attach_resource_chain(void* allocation, s32 size)
{
    block_chain_size = size;

    if (block_chain_size <= 0)
    {
        return 0;
    }

    if (block_chain_allocation != 0)
    {
        return 0;
    }

    block_chain_allocation = allocation;
    return 1;
}

void* field_get_aligned_allocation(const FieldBufferSlots* object, u8 index)
{
    if (index >= 64)
    {
        return 0;
    }

    return (void*)(((u32)object->allocations[index] + 127) & ~0x7F);
}

/**
 * @brief Queue an attached allocation and clear its slot.
 * @param object Receiver containing the allocation table.
 * @param index Allocation slot index.
 * @return One when the slot was cleared, or zero when it was empty or invalid.
 */
u8 field_queue_allocation_release(FieldBufferSlots* object, u8 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (index >= FIELD_BUFFER_ALLOCATION_COUNT)
    {
        return 0;
    }

    void* allocation = object->allocations[index];

    if (allocation == 0)
    {
        return 0;
    }

    resident_queue_allocation_release(g_resident_release_queues, allocation);
    object->allocations[index] = 0;
    return 1;
}

/**
 * @brief Install an allocation into an empty table entry.
 * @param allocation Non-null allocation to install.
 * @param index Table index, from 0 through 63.
 * @return One if the allocation was installed, otherwise zero.
 */
u8 FieldBufferSlots::attach_allocation(void* allocation, u8 index)
{
    if (allocation == 0)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if (index >= 64)
    {
        return 0;
    }

    if (allocations[index] != 0)
    {
        return 0;
    }

    allocations[index] = allocation;
    return 1;
}

void* func_002EBD10(void)
{
    return D_329170;
}

/**
 * @brief Delete an allocation and clear its slot.
 * @param allocation Slot holding the allocation; left unchanged when null.
 */
static inline void free_allocation(void*& allocation)
{
    if (allocation != 0)
    {
        ::operator delete(allocation);
        allocation = 0;
    }
}

/** @brief Delete every attached allocation. */
FieldBufferSlots::~FieldBufferSlots()
{
    // TODO: each pointer is tested twice in the target; a guarded call to a null-checking helper is the shape that
    // gives both tests.
    if (block_chain_allocation != 0)
    {
        free_allocation(block_chain_allocation);
    }

    for (s32 i = 0; i < FIELD_BUFFER_ALLOCATION_COUNT; i++)
    {
        if (allocations[i] != 0)
        {
            free_allocation(allocations[i]);
        }
    }

    for (s32 i = 0; i < FIELD_BUFFER_SLOT_COUNT; i++)
    {
        if (buffer_allocations[i] != 0)
        {
            free_allocation(buffer_allocations[i]);
        }
    }

    for (s32 i = 0; i < FIELD_BUFFER_EXTRA_ALLOCATION_COUNT; i++)
    {
        if (extra_allocations[i] != 0)
        {
            free_allocation(extra_allocations[i]);
        }
    }
}

/** @brief Start with every slot empty. */
FieldBufferSlots::FieldBufferSlots()
{
    for (s32 i = 0; i < FIELD_BUFFER_ALLOCATION_COUNT; i++)
    {
        allocations[i] = 0;
    }

    block_chain_allocation = 0;
    block_chain_size = 0;

    for (s32 i = 0; i < FIELD_BUFFER_SLOT_COUNT; i++)
    {
        buffer_allocations[i] = 0;
        aligned_buffers[i] = 0;
        buffer_sizes[i] = 0;
    }

    buffers_attached = 0;

    for (s32 i = 0; i < FIELD_BUFFER_EXTRA_ALLOCATION_COUNT; i++)
    {
        extra_allocations[i] = 0;
    }
}

/** @brief Destroy the object. */
FieldSavePoint::~FieldSavePoint()
{
}

void func_002EBFC0(void* object)
{
    FieldZeroState3C0* state = (FieldZeroState3C0*)object;
    func_0026FEB0(object);
    state->unk3c0 = 0;
    state->unk3c8 = 0;
    state->unk3c4 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EBFF0);

/** @brief Detach and destroy the renderer occluder, if there is one. */
void FieldOccluder::release_renderer_occluder()
{
    if (occluder != 0)
    {
        lib_object_detach_owner(occluder);
        occluder->destroy();
        occluder = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EC670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EC7B0);

/** @brief Drop every listed occluder's renderer occluder, keeping the nodes so it can be rebuilt. */
void FieldOccluderList::release_occluders()
{
    FieldListLinks* link = list_head();

    for (;;)
    {
        link = link->next;

        if (list_head() == link)
        {
            break;
        }

        FieldOccluder* current = static_cast<FieldOccluder*>(link);

        if (current->occluder == 0)
        {
            continue;
        }

        lib_object_detach_owner(current->occluder);
        current->occluder->destroy();
        current->occluder = 0;
    }
}

/**
 * @brief Detach and release every listed occluder with the given id.
 * @param id Id to remove.
 */
void FieldOccluderList::release_by_id(s32 id)
{
    FieldOccluder* node;
    FieldOccluder* current = static_cast<FieldOccluder*>(list_head()->next);

    for (;;)
    {
        node = current;

        if (current == 0 || list_head() == current)
        {
            break;
        }

        current = current->get_next();

        if (id == node->id)
        {
            lib_object_detach_owner(node);
            node->release();
        }
    }
}

extern s16 g_auxiliary_base_keys[];

/**
 * @brief Pick the auxiliary file key of a field resource: the key after the resource's file is matched against an
 *        ascending list of base keys ended by -1, and the resource's auxiliary file offset is added.
 * @param resource_index Field resource descriptor index.
 * @param flag Nonzero to round down to the listed key below; zero to take the nearer of the two around it.
 * @return File key.
 */
s32 field_auxiliary_file_key(s32 resource_index, s32 flag)
{
    s16 key = g_field_resources[resource_index].file_key + 1;
    s16 result;
    s32 i;
    const s16* entry;

    i = 0;

    if (g_auxiliary_base_keys[0] != -1)
    {
        entry = g_auxiliary_base_keys;

        do
        {
            s32 value = key;

            if (value < *entry)
            {
                if (flag)
                {
                    if (i == 0)
                    {
                        result = g_auxiliary_base_keys[0];
                    }
                    else
                    {
                        result = g_auxiliary_base_keys[i - 1];
                    }
                }
                else if (i == 0)
                {
                    result = g_auxiliary_base_keys[i];
                }
                else
                {
                    s16 above = g_auxiliary_base_keys[i] - value;
                    s16 below = value - g_auxiliary_base_keys[i - 1];

                    if (below < above)
                    {
                        result = g_auxiliary_base_keys[i - 1];
                    }
                    else
                    {
                        result = g_auxiliary_base_keys[i];
                    }
                }

                break;
            }

            i++;
            entry++;
        } while (*entry != -1);
    }

    if (g_auxiliary_base_keys[i] == -1)
    {
        result = g_auxiliary_base_keys[i - 1];
    }

    return result + g_field_resources[resource_index].auxiliary_file_offset;
}

/** @brief Destroy the object. */
FieldProgramExit::~FieldProgramExit()
{
}

s32 func_002ECBD0(void* object)
{
    return 9;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002ECBE0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002ECC10);

void func_002ECF10(void* object)
{
    ((u8*)object)[0x28] = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002ECF20);

void func_002ED110(const void* object, float first, float second)
{
    const FieldFloatPairOwner30* state = (const FieldFloatPairOwner30*)object;
    FieldFloatPairTarget24* target = state->unk30;

    if (target != 0)
    {
        target->unk24 = first;
        target->unk28 = second;
        target->unk40 = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002ED140);

/** @brief Destroy the panel. */
FieldBevelPanel::~FieldBevelPanel()
{
}

/**
 * @brief Start the panel empty in a container.
 * @param parent Container the panel draws in.
 * @param with_bevel Nonzero to draw the bevel edges.
 */
FieldBevelPanel::FieldBevelPanel(LibContainer* parent, u8 with_bevel)
{
    height = 0;
    width = 0;
    y = 0;
    x = 0;
    // TODO: The container is cleared before it is set; maybe the first five words were a cleared block of their own.
    container = 0;
    container = parent;
    fill = 0;
    light_level = 0;
    dark_level = 0;
    edge_colors.values[0] = 0;
    edge_colors.values[1] = 0;
    edge_colors.values[2] = 0;
    edge_colors.values[3] = 0;
    bevelled = with_bevel;
    edge_alpha = 40.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002ED960);

void func_002EDBA0(void* object)
{
    ((u8*)object)[0x40] = 1;
}

/**
 * @brief Set the resource record and optionally its texture layout, then request a refresh.
 * @param object Resource drawing widget.
 * @param record Resource record to store.
 * @param format Texture layout to copy, or null to keep the current one.
 */
static inline void set_resource_record(LibImageWidget* object, FieldResourceRecord* record,
                                      const LibImageFormat* format)
{
    object->source = record;

    if (format != 0)
    {
        object->format.texture_base = format->texture_base;
        object->format.clut_base = format->clut_base;
        object->format.buffer_width = format->buffer_width;
        object->format.pixel_format = format->pixel_format;
        object->format.width_log2 = format->width_log2;
        object->format.height_log2 = format->height_log2;
    }

    object->start_frame = 0;
    object->reload_pending = 1;
    object->needs_redraw = 1;
}

/**
 * @brief Replace the image, record and slot that are given, then flag the image as changed.
 * @param image Image allocation, or null to keep the current one.
 * @param record Resource record, or null to keep the current one.
 * @param slot Allocation slot, or zero to keep the current one.
 */
void FieldImageResourceWidget::replace_image(void* image, FieldResourceRecord* record, u32 slot)
{
    if (image != 0)
    {
        image_buffer = image;
    }

    if (record != 0)
    {
        resource_record = record;
    }

    if (slot != 0)
    {
        image_slot = slot;
    }

    if (image_buffer != 0 && record != 0)
    {
        set_resource_record(this, resource_record, &loaded_format);
    }

    image_changed = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EDC60);

void func_002EE2B0(void* object)
{
    *(u8*)((u8*)object + 0x40) = 1;
    func_462CF0();
}

void func_002EE2D0(FieldResetStateCC* object)
{
    object->unkcc = 0;
    object->unkd0 = 0;
    object->unk108 = 0;
    object->unk10c = 0;
    object->unk10e = 0;
    object->unk110 = 0;
    object->unk111 = 0;
    object->unk112 = 0;
    object->unk113 = 0;
    object->unk114 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE450);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE4C0);

/** @brief Destroy the object. */
FieldExtraMatrixTransform::~FieldExtraMatrixTransform()
{
}

/**
 * @brief Multiply a transform's combined and base matrices by an extra matrix.
 * @param object Transform to update.
 * @param extra Extra matrix.
 */
static inline void apply_extra_matrix(LibTransform* object, const LibMatrix44Value* extra)
{
    LibMatrix44Value* transform = &object->transform;

    vu0_multiply_matrix(transform, transform, extra);
    vu0_multiply_matrix_vf5_vf8(&object->base_transform);
}

/** @brief Update the object transformation, then apply the enabled extra matrices to the base and combined matrices. */
void FieldExtraMatrixTransform::update_transform_matrix()
{
    u8 was_dirty = unk51;

    LibTransform::update_transform_matrix();

    if (was_dirty == 0 && unk51 == 1)
    {
        if (mirror_enabled)
        {
            apply_extra_matrix(this, &mirror_matrix);
        }

        if (look_enabled)
        {
            apply_extra_matrix(this, &look_rotation);
        }
    }
}

/**
 * @brief Build the second extra matrix's rotation from three angles and mark the transform dirty.
 * @param angles Angles in radians about x, y and z.
 */
void FieldExtraMatrixTransform::set_look_rotation(const float* angles)
{
    FieldVec4B quaternion;

    lib_quaternion_from_euler(&quaternion, angles);
    vu0_start_microprogram_720_vf5(&quaternion);
    matrix_row_vector(look_rotation, 3).x = 0.0f;
    matrix_row_vector(look_rotation, 3).y = 0.0f;
    matrix_row_vector(look_rotation, 3).z = 0.0f;
    matrix_row_vector(look_rotation, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&look_rotation);
    look_enabled = 1;
    transform_dirty = 1;
}

/** @brief Initialize the transform and its two extra matrices. */
FieldExtraMatrixTransform::FieldExtraMatrixTransform()
{
    mirror_matrix.set_identity();
    look_rotation.set_identity();
    mirror_enabled = 0;
    look_enabled = 0;
    type_id = 0x4000;
}

void func_002EE900(void* object)
{
}

void func_002EE910(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE920);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE9B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EEDF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", destroy__23FieldFadingRowContainerFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EEFE0);

/** @brief Destroy the aggregate and the container. */
LibAggregateContainer::~LibAggregateContainer()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF360);

void* func_002EF540(void* object)
{
    func_494D80(object);
    *(void**)object = D_179D40;
    *(u32*)((u8*)object + 0x44) = 0;
    *((u8*)object + 0x3C) = 3;
    return object;
}

/** Container registry: the banners register here. */
struct FieldContainerRegistry
{
    u8 unk00[0x20];
    LibContainer* banners[32];
};

extern FieldContainerRegistry* g_container_registry;

struct LibTextWidget;

/** Container with a panel that can be fitted around a line of text (a banner); it runs its own alpha fade. */
class FieldTextBanner : public LibContainer
{
public:
    /** @brief Initialize the container and its panel, add the banner to the registry and clear the fade. */
    FieldTextBanner();

    /** @brief Destroy the panel and the container. */
    virtual ~FieldTextBanner();

    /** @brief Remove the banner from the registry and queue it for release. */
    virtual void destroy();

    // TODO: what the banner does once it has faded out is unknown; nothing in this unit defines it.
    /** @brief Called when a fade-out reaches zero alpha. */
    virtual void on_faded_out();

    /**
     * @brief Place the container and create its panel, then store the supplied value.
     * @param value Word to store after panel setup succeeds.
     * @param mode Signed byte passed to the container transform setup.
     * @param transform Third transform setup argument.
     * @param x Container horizontal position.
     * @param y Container vertical position.
     * @param width Panel width.
     * @param height Panel height.
     * @return One on panel setup success, otherwise zero.
     */
    s32 init_banner(u32 value, s8 mode, s32 transform, float x, float y, float width, float height);

    /**
     * @brief Step the running fade by 16 alpha per frame tick and apply the new alpha.
     * @return One while a fade is running, otherwise zero.
     */
    s32 step_fade();

    LibPanel panel;
    u32 unk184;
    float fade_alpha;
    float target_alpha;
    u8 fading_to_target : 1;
    u8 fading_in : 1;
    u8 fading_out : 1;
    u8 unused_bits : 5;
};

/**
 * @brief Step the running fade by 16 alpha per frame tick and apply the new alpha.
 * @return One while a fade is running, otherwise zero.
 */
s32 FieldTextBanner::step_fade()
{
    if (fading_to_target)
    {
        fade_alpha -= 16.0f * g_frame_ticks;

        if (fade_alpha <= target_alpha)
        {
            fade_alpha = target_alpha;
            fading_to_target = 0;

            if (target_alpha == 0.0f)
            {
                visible = 0;
            }
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    if (fading_in)
    {
        fade_alpha += 16.0f * g_frame_ticks;

        if (!(fade_alpha < 128.0f))
        {
            fade_alpha = 128.0f;
            fading_in = 0;
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    if (fading_out)
    {
        fade_alpha -= 16.0f * g_frame_ticks;

        if (fade_alpha <= 0.0f)
        {
            fade_alpha = 0.0f;
            on_faded_out();
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    return 0;
}

/** @brief Remove the banner from the registry and queue it for release. */
void FieldTextBanner::destroy()
{
    FieldContainerRegistry* registry = g_container_registry;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->banners[i] == this)
            {
                registry->banners[i] = 0;
                break;
            }
        }
    }

    LibCallbackTransform::destroy();
}

/** @brief Initialize the container and its panel, add the banner to the registry and clear the fade. */
FieldTextBanner::FieldTextBanner()
{
    type_id = 0x400E;
    FieldContainerRegistry* registry = g_container_registry;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->banners[i] == 0)
            {
                registry->banners[i] = this;
                break;
            }
        }
    }

    fading_to_target = 0;
    fading_in = 0;
    fading_out = 0;
    target_alpha = 0;
}

/**
 * @brief Place the container and create its panel, then store the supplied value.
 * @param value Word to store after panel setup succeeds.
 * @param mode Signed byte passed to the container transform setup.
 * @param transform Third transform setup argument.
 * @param x Container horizontal position.
 * @param y Container vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @return One on panel setup success, otherwise zero.
 */
s32 FieldTextBanner::init_banner(u32 value, s8 mode, s32 transform, float x, float y, float width, float height)
{
    lib_container_init(this, mode, x, y, 9, 0.0f, transform);
    type_id = 0x400E;

    if (lib_panel_init_rectangle(&panel, 0, 0.0f, 0.0f, width, height, 88.0f) == 0)
    {
        return 0;
    }

    panel.enabled = 1;
    lib_container_attach_widget(this, &panel);
    unk184 = value;
    return 1;
}




INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF980);

void func_002EFA60(void* object)
{
}

s32 func_002EFA70(const FieldResourceSlots* object, s32 index, FieldResourceStateValues* output)
{
    if ((object->unk12ac & 0x1) == 0)
    {
        return 0;
    }

    u64 first = object->unk10a8[index].unk00;
    u64 second = object->unk10a8[index].unk08;
    output->unk04 = (first >> 14) & 0x3F;
    output->unk05 = (first >> 20) & 0x3F;
    output->unk06 = (first >> 26) & 0xF;
    output->unk07 = (first >> 30) & 0xF;
    output->unk00 = first & 0x3FFF;
    output->unk02 = (second >> 37) & 0x3FFF;
    return 1;
}

s32 func_002EFAF0(FieldResourceSlots* object, void* resource, void* target)
{
    for (s32 index = 0; index < 16; index++)
    {
        if (object->unk10a8[index].unk10 == 0)
        {
            object->unk10a8[index].unk10 = resource;
            object->unk10a8[index].unk14 = target;
            return index;
        }
    }

    return -1;
}

/** Partial receiver with a one-bit flag at offset 0x12AC. */
struct FieldFlagAt12AC
{
    u8 pad00[0x12AC];
    u8 unk12ac_0 : 1;
    u8 unk12ac_1_7 : 7;
};

/**
 * @brief Set the receiver flag at offset 0x12AC and notify func_4EABF0.
 * @param object Receiver whose flag is updated.
 */
void func_002EFB40(FieldFlagAt12AC* object)
{
    object->unk12ac_0 = 1;
    func_4EABF0();
}

/** @brief Queue the prepared packets, with the completion callback on the last one. */
void FieldImageUploadBatch::render()
{
    dma_pending = 1;

    for (s32 index = 0; index < packet_count; index++)
    {
        FieldCallback* completion = index == packet_count - 1 ? static_cast<FieldCallback*>(this) : 0;
        g_packet_queue->enqueue(LIB_PACKET_SEND_CHAIN, 0, reinterpret_cast<const void*>(packet_addresses[index]), 0, completion);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EFC20);

void func_002F0080(void* object)
{
}

void func_002F0090(void* object)
{
}

float func_002F00A0(void* object)
{
    return 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F00B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0160);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F01E0);

s32 func_002F02C0(void* object)
{
    return 5;
}

void func_002F02D0(void* object)
{
    ((u8*)object)[0x60] = 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F02E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F02F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0320);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0340);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0350);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0360);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0370);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0380);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F03A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F03B0);

s32 func_002F03C0(void* object)
{
    return 4;
}

/**
 * @brief Point a resource widget at an image and frame and request a refresh.
 * @param widget Resource widget.
 * @param source Image source.
 * @param format Drawing format to copy.
 * @param frame Animation frame.
 */
static inline void set_widget_image(LibImageWidget* widget, void* source, const LibImageFormat* format,
                                    u32 frame)
{
    widget->source = source;
    widget->format.texture_base = format->texture_base;
    widget->format.clut_base = format->clut_base;
    widget->format.buffer_width = format->buffer_width;
    widget->format.pixel_format = format->pixel_format;
    widget->format.width_log2 = format->width_log2;
    widget->format.height_log2 = format->height_log2;
    widget->start_frame = frame;
    widget->reload_pending = 1;
    widget->needs_redraw = 1;
}

extern u8 D_30EC50[];

/**
 * @brief Point every widget that wants it at the table entry's image.
 * @param arg Packed image table; nothing changes while the object is inactive or the table has no data.
 */
void FieldStatusPanel::on_notify(void* arg)
{
    LibImageFormat format;

    if (!active)
    {
        return;
    }

    if (!static_cast<FieldImageUploadBatch*>(arg)->unpack_entry(entry_index, &format))
    {
        return;
    }

    for (s32 i = 0; i < STATUS_NOTICE_COUNT; i++)
    {
        if (widgets[i]->enabled)
        {
            set_widget_image(widgets[i], D_30EC50, &format, i);
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", deactivate_and_release__FP16FieldStatusPanel);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0590);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F17F0);

/** @brief Clear the attached resources, detach the object and delete it. */
void FieldStatusPanel::release()
{
    release_status_widgets();
    lib_object_detach_owner(this);
    delete this;
}

/** @brief Destroy the object. */
FieldStatusPanel::~FieldStatusPanel()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F1A50);

void func_002F2080(FieldByteFlags70* object)
{
    object->unk70_2 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F20A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __dt__23FieldInventionInfoEnterFv);

s32 func_002F2280(void* object)
{
    return 9;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002F2290(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F22C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __as__20FieldTransformMotionFRC20FieldTransformMotion);

void func_002F2FD0(void* object)
{
    FieldSetFlag28* state = (FieldSetFlag28*)object;

    state->unk28_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F2FF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F32C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F33F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __dt__24FieldInventionInfoReturnFv);

s32 func_002F34A0(void* object)
{
    return 14;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002F34B0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F34E0);

void func_002F3C90(void* object)
{
    FieldSetFlag50* state = (FieldSetFlag50*)object;

    state->unk50_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F3CB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F3D80);

/**
 * @brief Advance the track time by one frame and sample the track.
 * @param output Sampled vector.
 * @param unused Unused; callers pass 0.
 * @return One when there is no track or a one-shot track finished, otherwise zero.
 */
bool FieldMotionTrack::advance(FieldVec4B* output, s32 unused)
{
    if (!track)
    {
        return true;
    }

    bool finished = false;

    if (this->finished)
    {
        time -= g_frame_ticks;

        if (time <= 0.0f)
        {
            time += 1.0f;
            this->finished = 0;
            cycles++;
        }
    }
    else
    {
        time += g_frame_ticks;

        if (!(time < end_time))
        {
            switch (repeat_mode)
            {
            case LIB_TRACK_END_EXTEND_SEGMENT:
                finished = true;
                time = end_time - 0.1f;
                cycles++;
                break;
            case LIB_TRACK_END_CYCLE_TO_FIRST:
                time -= end_time;
                cycles++;
                break;
            case LIB_TRACK_END_PING_PONG:
                time -= g_frame_ticks;
                this->finished = 1;
                cycles++;
                break;
            }
        }
    }

    *output = track->evaluate(time);

    if (finished)
    {
        clear();
    }

    return finished;
}

/** Keyed list node holding three vectors, with vtable D_15B8E0 in main data. */
class FieldMotionKeyNode : public FieldListObject
{
public:
    FieldMotionKeyNode()
    {
    }

    /** @brief Destroy the object. */
    virtual ~FieldMotionKeyNode();

    u8 unk14[0x0C];
    FieldVec4A value;
    FieldVec4A in_tangent;
    FieldVec4A out_tangent;
    float key;
};


/**
 * @brief Append the listed vectors to the track and release their nodes.
 * @param key Running sort value updated for each node.
 */
void FieldMotionTrack::build_track(float* key)
{
    FieldListLinks* list = list_head();
    FieldListLinks* current;
    FieldListLinks* node = list->next;

    for (;;)
    {
        current = node;

        if (!node || list == node)
        {
            break;
        }

        FieldMotionKeyNode* entry = static_cast<FieldMotionKeyNode*>(node);
        *key += entry->key;
        track->append_key(&entry->value, &entry->in_tangent, &entry->out_tangent, *key);
        node = node->next;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

/**
 * @brief Replace the track using the supplied initial component.
 * @param first Initial first component.
 * @param reuse Nonzero allows derived handlers to reuse existing track data.
 */
void FieldMotionTrack::rebuild(const float* first, s32 reuse)
{
    if (track)
    {
        track->release_track();
        track = 0;
    }

    track = field_take_hermite_vector_track(g_vector_curve_track_pool);

    if (!track)
    {
        return;
    }

    track->reset_cursor();
    track->allocate_keys(node_count + 1);

    LibListSentinel* node = sentinel.next;

    if (!node || &sentinel == node)
    {
        return;
    }

    track->append_key(reinterpret_cast<const FieldVec4A*>(first), 0, 0, 0.0f);
    end_time = 0.0f;
    build_track(&end_time);
    time = 0.0f;
    cycles = 0;
    finished = 0;
    track->set_after_mode(repeat_mode);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4130);

/** @brief Clear the listed nodes and release the owned track. */
void FieldMotionTrack::clear()
{
    release_nodes();

    if (track)
    {
        track->release_track();
        track = 0;
    }
}

/** @brief Release the owned track, then destroy the list. */
FieldMotionTrack::~FieldMotionTrack()
{
    clear();
}

/** @brief Destroy the node. */
FieldMotionKeyNode::~FieldMotionKeyNode()
{
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002F43C0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_002F43F0(FieldResetState40* object)
{
    object->unk48 = 0;
    object->unk4c = -1;
    object->unk40 = 0;
    object->unk4e = -1;
    object->unk50 = -1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4410);

void func_002F4550(FieldFloatSequenceState* object, FieldFloatPairEntry* values, s32 count, float first, float second)
{
    object->unk90 = first;
    object->unk98 = second / first;
    object->unk9c = 0.0f;
    object->unk94 = 0.0f;
    object->unka4 = count;
    object->unka0 = values;
}

/** @brief Release the owned vector array and component allocation. */
void FieldCameraMotionTrack::release_timing()
{
    delete timing_curve;
    timing_curve = 0;
    ::operator delete(timing_pairs);
    timing_pairs = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F45D0);

/**
 * @brief Sample the track at a position along it.
 * @param position Position along the track.
 * @return Sampled vector, or zero without a track.
 */
FieldVec4A FieldCameraMotionTrack::sample_at_distance(float position)
{
    if (!track)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float target = position * length_scale;
    float span = track->get_span();
    float step = span / duration / 50.0f;

    step = target - travelled >= 0.0f ? step : -step;

    FieldVec4A current = track->evaluate(track_key);
    FieldVec4B previous = current;

    for (;;)
    {
        if (step > 0.0f)
        {
            track_key += step;

            if (!(track_key < span))
            {
                track_key = span - 1e-4f;
                break;
            }

            reinterpret_cast<FieldVec4B&>(current) = track->evaluate(track_key);
            FieldVec4B delta;
            delta = reinterpret_cast<FieldVec4B&>(current) - previous;
            float distance = travelled + vector_length(delta);

            if (!(distance <= target))
            {
                track_key -= step;
                break;
            }

            travelled = distance;
            previous = current;
        }
        else
        {
            track_key += step;

            if (track_key <= 0.0f)
            {
                track_key = 0.0f;
                break;
            }

            reinterpret_cast<FieldVec4B&>(current) = track->evaluate(track_key);
            FieldVec4B delta;
            delta = reinterpret_cast<FieldVec4B&>(current) - previous;
            float distance = travelled - vector_length(delta);

            if (distance < target)
            {
                track_key -= step;
                break;
            }

            travelled = distance;
            previous = current;
        }
    }

    return track->evaluate(track_key);
}

/**
 * @brief Advance by one step or one frame and sample the track.
 * @param output Sampled vector; while stepping it also holds the current position.
 * @param unused Passed on to the base handler.
 * @return True when the motion finished.
 */
bool FieldCameraMotionTrack::advance(FieldVec4B* output, s32 unused)
{
    if (!track)
    {
        return false;
    }

    if (this->approach_steps > 0.0f)
    {
        float key;
        FieldVec4B start;
        track->read_key(0, &key, &start, 0, 0);

        FieldVec4B direction = start - *output;
        direction.w = 1.0f;
        lib_normalize4(&direction.x);
        direction *= approach_step_length * approach_steps;

        *output = start - direction;
        output->w = 1.0f;
        approach_steps -= g_frame_ticks;
        return false;
    }

    bool finished = false;

    if (timing_curve)
    {
        time += g_frame_ticks;

        if (!(time < duration))
        {
            finished = true;
            cycles++;
        }

        float t = timing_curve->evaluate(time / duration);
        *output = sample_at_distance(duration * t);
        output->w = 1.0f;

        if (finished)
        {
            clear();
        }
    }
    else
    {
        finished = FieldMotionTrack::advance(output, unused);
    }

    return finished;
}

/**
 * @brief Subtract a point's x, y and z from a vector in place.
 * @param v Vector to update.
 * @param p Point to subtract.
 * @return A copy of the updated vector.
 */
static inline FieldVec4B subtract_point_xyz(FieldVec4B& v, const float* p)
{
    v.x -= p[0];
    v.y -= p[1];
    v.z -= p[2];
    return v;
}

/**
 * @brief Subtract a point's x, y and z from a vector in place.
 * @param v Vector to update.
 * @param p Point to subtract.
 * @return A copy of the updated vector.
 */
static inline FieldVec4B subtract_point(FieldVec4B& v, const float* p)
{
    subtract_point_xyz(v, p);
    return v;
}



/**
 * @brief Replace the track, then split the distance from the first key to the start into steps.
 * @param first Start position.
 * @param reuse Unused.
 */
void FieldCameraMotionTrack::rebuild(const float* first, s32 reuse)
{
    if (track)
    {
        track->release_track();
        track = 0;
    }

    track = field_take_hermite_vector_track(g_vector_curve_track_pool);

    if (!track)
    {
        return;
    }

    track->reset_cursor();
    track->allocate_keys(node_count + 1);
    time = 0.0f;
    cycles = 0;
    finished = 0;
    track->set_after_mode(repeat_mode);
    end_time = 0.0f;
    build_track(&end_time);

    FieldVec4B start;
    track->read_key(0, 0, &start, 0, 0);
    subtract_point(start, first);
    float length = vector_length(start);

    if (length > length_scale)
    {
        float steps = (s32)(length / length_scale);
        approach_steps = steps;
        approach_step_length = length / steps;
    }
    else
    {
        approach_steps = -1.0f;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4EC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __ct__18FieldMotionKeyNodeFv);

FieldPooledHermiteTrack* field_take_hermite_track(LibTrackPool<FieldPooledHermiteTrack>* pool);

extern LibTrackPool<FieldPooledHermiteTrack>* g_float_curve_track_pool;

/**
 * @brief Build the scalar track and append the listed vectors.
 * @param key Running sort value, advanced by 100 for each node.
 */
void FieldActorMotionTrack::build_track(float* key)
{
    if (speed_track)
    {
        speed_track->release_track();
    }

    speed_track = field_take_hermite_track(g_float_curve_track_pool);

    if (!speed_track)
    {
        return;
    }

    speed_track->reset_cursor();
    speed_track->allocate_keys(node_count + 1);
    FieldListLinks* list = list_head();
    FieldListLinks* current;
    FieldListLinks* node = list->next;

    if (!node || list == node)
    {
        return;
    }

    speed_track->append_float_curve_key(0.0f, static_cast<FieldMotionKeyNode*>(node)->key, 1.0f, 1.0f);

    for (;;)
    {
        current = node;

        if (!node || list == node)
        {
            break;
        }

        FieldMotionKeyNode* entry = static_cast<FieldMotionKeyNode*>(node);
        *key += 100.0f;
        track->append_key(&entry->value, &entry->in_tangent, &entry->out_tangent, *key);
        speed_track->append_float_curve_key(*key, entry->key, 1.0f, 1.0f);
        node = node->next;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F5470);
