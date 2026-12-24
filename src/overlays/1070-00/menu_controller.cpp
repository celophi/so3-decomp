#include "include_asm.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/shape_channel.h"
#include "types.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/bounds_sphere_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/field_duration.h"
#include "main/resident_data.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/system.h"
#include "main/object.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_marker.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "main/sound.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/lib/character.h"
#include "overlays/lib/marker.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/menu_controller.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/release_rings.h"
#include "main/release_queue.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/shadow_object.h"
#include "ee.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "clamp.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/color_fade.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1070-00/debug_build.h"
extern const char D_334480[];
extern const char D_334498[];
extern const char D_3344A8[];

/** Partial callback interface with a virtual method at offset 0x5C. */
class FieldCallbackDispatch5C
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual s32 slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void callback();
};

/** Minimal observed prefix containing the accessed word bits. */
struct FieldWordAccess20
{
    u8 unk00[0x20];
    u32 unk20;
};

/** Minimal observed prefix containing the accessed word bits. */
struct FieldWordAccess24
{
    u8 unk00[0x24];
    u32 unk24;
};

/** Minimal observed prefix containing the accessed byte. */
struct FieldByteStore28
{
    u8 unk00[0x28];
    u8 unk28;
};

/** Minimal observed prefix containing the accessed byte. */
struct FieldSignedByteRead28
{
    u8 unk00[0x28];
    s8 unk28;
};

void func_001EE190(void* object, u32 value)
{
    FieldWordAccess20* state = (FieldWordAccess20*)object;

    state->unk20 = value;
}

u32 func_001EE1A0(const void* object)
{
    const FieldWordAccess20* state = (const FieldWordAccess20*)object;

    return state->unk20;
}

void func_001EE1B0(void* object, u32 value)
{
    FieldWordAccess24* state = (FieldWordAccess24*)object;

    state->unk24 = value;
}

u32 func_001EE1C0(const void* object)
{
    const FieldWordAccess24* state = (const FieldWordAccess24*)object;

    return state->unk24;
}

void func_001EE1D0(void* object, u32 value)
{
    FieldByteStore28* state = (FieldByteStore28*)object;

    state->unk28 = value;
}

s32 func_001EE1E0(const void* object)
{
    const FieldSignedByteRead28* state = (const FieldSignedByteRead28*)object;

    return state->unk28;
}

s32 func_001EE1F0(void* object)
{
    return 0;
}

s32 func_001EE200(void* object)
{
    return 0;
}

s32 func_001EE210(void* object)
{
    return 0;
}

s32 func_001EE220(void* object)
{
    return 0;
}

s32 func_001EE230(void* object)
{
    return 0;
}

s32 func_001EE240(void* object)
{
    return 0;
}

void func_001EE250(void* object)
{
}

s32 func_001EE260(void* object)
{
    return 0;
}

void func_001EE270(void* object)
{
}

void func_001EE280(void* object)
{
}

void func_001EE290(void* object)
{
}

s32 func_001EE2A0(void* object)
{
    return 0;
}

s32 func_001EE2B0(void* object)
{
    return 0;
}

s32 func_001EE2C0(void* object)
{
    return 0;
}

/** @brief Destroy the cursor grid, release the cursor parker and destroy every window. */
void FieldMenuController::destroy_menu()
{
    if (cursor_grid != 0)
    {
        cursor_grid->destroy();
    }

    if (cursor_parker != 0)
    {
        cursor_parker->release();
    }

    void* child = 0;

    while (windows.pop_window(&child))
    {
        static_cast<FieldMenuWindow*>(child)->destroy_window();
    }
}

/**
 * @brief Show or hide every widget of every window.
 * @param flag Visibility flag.
 */
void FieldMenuController::set_windows_visible(u32 flag)
{
    for (FieldListNode* node = windows.head->next; node != 0; node = node->next)
    {
        static_cast<FieldMenuWindow*>(node->value)->set_lists_visible(flag, WINDOW_LIST_ALL);
    }
}

void func_001EE3D0(void* object)
{
}

/** @brief Park the cursor once it stops moving, then update every window once they are ready. */
void FieldMenuController::update_windows()
{
    if (park_cursor == 1)
    {
        FieldGridSelector* grid = cursor_grid;

        if (grid->is_moving() == false)
        {
            grid->position.x = CURSOR_PARK_POSITION;
            grid->position.y = CURSOR_PARK_POSITION;
            grid->arrived = 1;
            grid->geometry_dirty = 1;
            park_cursor = 0;
        }
    }

    if (windows_ready() != false)
    {
        for (FieldListNode* node = windows.head->next; node != 0; node = node->next)
        {
            static_cast<FieldMenuWindow*>(node->value)->update();
        }
    }
}

void func_001EE490(void* object)
{
}

/**
 * @brief Remove a window from the menu and destroy it.
 * @param value Window to remove.
 * @return Zero for a null window, otherwise one.
 */
s32 FieldMenuController::remove_child(void* value)
{
    if (value == 0)
    {
        return 0;
    }

    FieldListNode* node = windows.find_window(value, 0);

    if (node != 0)
    {
        windows.remove_window_node(node);
        static_cast<FieldMenuWindow*>(value)->destroy_window();
    }
    else
    {
        // Shift-JIS: "duplicate delete window"
        printf(D_334480);
    }

    return 1;
}

/**
 * @brief Add a window to the menu.
 * @param value Window to add.
 * @return One when a window was supplied, otherwise zero.
 */
s32 FieldMenuController::add_child(void* value)
{
    if (value == 0)
    {
        return 0;
    }

    windows.append_window(value);
    return 1;
}

/**
 * @brief Destroy every window of the menu.
 * @return Always one.
 */
s32 FieldMenuController::release_children()
{
    void* child = 0;

    while (windows.pop_window(&child))
    {
        static_cast<FieldMenuWindow*>(child)->destroy_window();
    }

    return 1;
}

/**
 * @brief Delete every window of the menu.
 * @return Always one.
 */
s32 FieldMenuController::delete_children()
{
    FieldMenuWindow* child = 0;

    while (windows.pop_window(reinterpret_cast<void**>(&child)))
    {
        if (child != 0)
        {
            delete child;
            child = 0;
        }
    }

    return 1;
}

/**
 * @brief Create the shared cursor grid and the cursor parker, and queue the parker for updates.
 * @return One on success, or zero when an allocation or the parker's cursor fails.
 */
u8 FieldMenuController::setup()
{
    cursor_grid = new (48, D_334498) FieldGridSelector;

    if (cursor_grid == 0)
    {
        func_115C20(50, D_334498, 0xEA8F, 0, 0, 0, 0);
        return 0;
    }

    cursor_grid->snap_grid_to(CURSOR_PARK_POSITION, CURSOR_PARK_POSITION);
    FieldGridSelector* grid = cursor_grid;
    grid->alpha = 64.0f;
    grid->geometry_dirty = 1;
    cursor_parker = new (55, D_334498) FieldCursorParker;

    if (cursor_parker == 0)
    {
        func_115C20(57, D_334498, 0xEA8F, 0, 0, 0, 0);
        return 0;
    }

    if (!(u8)cursor_parker->create_cursor())
    {
        func_115C20(60, D_334498, 0xEA8F, 0, 0, 0, 0);
        return 0;
    }

    g_update_list->append_node(cursor_parker, -1);
    return 1;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x5C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_001EE7D0(void* object)
{
    ((FieldCallbackDispatch5C*)object)->callback();
}

FieldMenuController::~FieldMenuController()
{
}

FieldMenuController::FieldMenuController()
{
    focus = 0;
    menu_argument = -128;
    help = 0;
    cursor_grid = 0;
    park_cursor = 0;
    cursor_parker = 0;
}

/** @brief Allocate the head node and start the list empty. */
FieldMenuWindowList::FieldMenuWindowList()
{
    head = new (85, D_3344A8) FieldListNode;

    if (head == 0)
    {
        func_115C20(87, D_3344A8, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldMenuWindowList::~FieldMenuWindowList()
{
    clear_windows();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Append a value at the tail of a list.
 * @param value Value to append.
 */
void FieldCountedList::append_window(void* value)
{
    FieldListNode* node = new (116, D_3344A8) FieldListNode;

    if (node == 0)
    {
        func_115C20(118, D_3344A8, 0xEA65, 0, 0, 0, 0);
        return;
    }

    FieldListNode* tail;
    node->value = value;
    node->next = 0;
    tail = head;

    while (tail->next != 0)
    {
        tail = tail->next;
    }

    tail->next = node;
    count++;
}

/**
 * @brief Unlink and free a node.
 * @param node Node to remove.
 * @return One when the node was found, otherwise zero.
 */
s32 FieldCountedList::remove_window_node(FieldListNode* node)
{
    FieldListNode* previous = head;
    FieldListNode* current = previous->next;

    if (current == 0 || node == 0)
    {
        return 0;
    }

    while (current != node)
    {
        if (current->next == 0)
        {
            return 0;
        }

        previous = current;
        current = current->next;
    }

    previous->next = current->next;
    delete current;
    count--;
    return 1;
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_windows()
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
 * @brief Find the node holding a value.
 * @param value Value to find.
 * @param after Node to search after, or null to search from the start.
 * @return The matching node, or null.
 */
FieldListNode* FieldCountedList::find_window(void* value, FieldListNode* after)
{
    FieldListNode* node = head->next;

    if (after != 0)
    {
        node = after->next;
    }

    while (node != 0)
    {
        if (value == node->value)
        {
            return node;
        }

        node = node->next;
    }

    return 0;
}

/**
 * @brief Remove the first value from the list.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
s32 FieldCountedList::pop_window(void** value)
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
