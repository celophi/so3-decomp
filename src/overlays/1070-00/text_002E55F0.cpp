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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E5670);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E59D0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E5ED0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E63F0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6EE0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E70F0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E73A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7420);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E74A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7540);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E75C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7640);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E76E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7760);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E77E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7880);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7900);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7A20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7AA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7B20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7BC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7C40);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", handle_input__16FieldMenuManagerFP15FieldMenuWindow);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E8910);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E8E40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E9210);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E99F0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E9D20);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA1E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA320);

/**
 * @brief Return resident state entry 4.
 * @return Entry 4.
 */
static inline FieldRuntimeValues* resident_entry4()
{
    return reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
}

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EB760);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EDBB0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __ct__16FieldClass176230Fv);

void func_002EE900(void* object)
{
}

void func_002EE910(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE920);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE9B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EEDF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", destroy__15FieldTextBannerFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EEFE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF110);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF8C0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EFB70);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F03D0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F3D90);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", rebuild__16FieldMotionTrackFPCfi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4130);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4250);

/** @brief Release the owned track, then destroy the list. */
FieldMotionTrack::~FieldMotionTrack()
{
    clear();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4330);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F45D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F47C0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", rebuild__22FieldCameraMotionTrackFPCfi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4EC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __ct__18FieldMotionKeyNodeFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F5300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F5470);
