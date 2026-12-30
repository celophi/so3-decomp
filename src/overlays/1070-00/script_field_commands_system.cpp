#include "include_asm.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/lib/save_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/screen_transitions.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/status_damage.h"
#include "main/utility.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/save_point.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"

/** @brief Release the update-list helper and the held pair, then destroy the actor. */
inline FieldNamedActor::~FieldNamedActor()
{
    if (lighting_task != 0)
    {
        lib_object_detach_owner(lighting_task);
        lighting_task->release();
        lighting_task = 0;
    }

    if (shape_root != 0)
    {
        restore_shape_masks(this, shape_root, saved_shape_mask_0, saved_shape_mask_1);
    }
}

inline LibGrowQuadWidget::~LibGrowQuadWidget()
{
}

// TODO: Lib keeps this destructor out of line; this unit inlines it into the field label's destructor.
/** @brief Destroy the text, the frame and the container. */
inline LibFadeLabel::~LibFadeLabel()
{
}

extern const char g_sce_fld_system_cpp_name[];

/**
 * @brief Script command: show or hide every save point.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::show_save_points(u32 count)
{
    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(current);

        if (object->type_flags & FIELD_TYPE_PROXIMITY_ACTOR)
        {
            object->set_visible((*this->current & 1) != 0, 1);
        }
    }

    return 1;
}

/**
 * @brief Script command: allow the action prompt (bit 0 of the operand set) or block it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::enable_action_prompt(u32 count)
{
    bool enabled = (*current & 1) != 0;
    g_field_context_ref->context->action_prompt_disabled = !enabled;
    return 1;
}

/**
 * @brief Script command: set the packet the script runs once the field menu has closed.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_menu_close_packet(u32 count)
{
    u32 offset;
    const u32* words = current;
    offset = words[1];
    u32 packet = words[0];
    FieldMenuCamera* menu = g_field_context_ref->context->menu_camera;
    menu->close_packet = packet;
    menu->close_packet_offset = offset;
    return 1;
}

/**
 * @brief Script command: set the packet the script runs when the menu button opens the field menu.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_menu_open_packet(u32 count)
{
    u32 offset;
    const u32* words = current;
    offset = words[1];
    FieldMenuCamera* menu = g_field_context_ref->context->menu_camera;
    u32 packet = words[0];
    menu->open_packet = packet;
    menu->open_packet_offset = offset;
    return 1;
}

/**
 * Callback with vtable D_150C30 in main data, kept as the field context's transition_callback: when the timed field
 * transition ends it runs a script packet.
 */
class FieldTransitionPacket : public FieldCallback
{
public:
    static void* operator new(u32 size);

    FieldTransitionPacket()
    {
        offset = 0;
    }

    /**
     * @brief Run the stored packet in the field script.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    u32 unk04;
    u32 offset;
    u32 packet;
};

/**
 * @brief Script command: set the packet the script runs when the timed field transition ends.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_transition_packet(u32 count)
{
    FieldTransitionPacket* callback = new FieldTransitionPacket;

    if (callback == 0)
    {
        return 1;
    }

    u32 packet = *current++;
    callback->offset = *current;
    callback->packet = packet;
    ResidentContext* context = g_field_context_ref->context;
    ::operator delete(context->transition_callback);
    context->transition_callback = 0;
    g_field_context_ref->context->transition_callback = callback;
    return 1;
}

/**
 * @brief Open the event-skip window when event skipping is enabled.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::open_event_skip_window(u32 count)
{
    void* table = resident_get_entry_table(resident_get_system());
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(table, RESIDENT_ENTRY_SYSTEM_SETTINGS);
    resident_find_entry(table, RESIDENT_ENTRY_UNUSED);

    if (!settings->event_skip)
    {
        result = 0;
    }
    else
    {
        event_skip_prompt = new (331, g_sce_fld_system_cpp_name) FieldEventSkipPrompt;
        g_update_list->append_node(event_skip_prompt, -1);
        delay = 10.0f;
    }

    return 1;
}

/**
 * @brief Script command: set the player's walk and run scales, leaving either alone unless positive.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_player_move_scales(u32 count)
{
    float walk_scale = *(const float*)current++;
    float run_scale = *(const float*)current;
    FieldPlayerActor* player = g_field_context_ref->context->player;

    if (walk_scale > 0.0f)
    {
        player->walk_scale = walk_scale;
    }

    if (run_scale > 0.0f)
    {
        player->run_scale = run_scale;
    }

    return 1;
}

/**
 * @brief Script command: start a 50-tick timed field transition without its effect, and wait a frame.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::run_timed_transition(u32 count)
{
    FieldReturnTransition* transition = new (297, g_sce_fld_system_cpp_name) FieldReturnTransition;

    if (!transition)
    {
        debug_report_error(300, g_sce_fld_system_cpp_name, 0xA0FA, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    if (start_timed_transition(transition, 0, 0, 0, 50.0f))
    {
        g_update_list->append_node(transition, -1);
    }

    delay = 1.0f;
    return 1;
}

/** Resource of the save point add_save_point places. */
enum
{
    SAVE_POINT_RESOURCE = 0xF80C
};

/**
 * @brief Script command: place a save point at a position and rotation.
 * @param count Number of operands (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::add_save_point(u32 count)
{
    FieldSavePoint* actor = new FieldSavePoint;

    if (actor == 0)
    {
        return 1;
    }

    actor->object_id = 0x7FFFFFFF;
    actor->resource_key = SAVE_POINT_RESOURCE;
    actor->motion_set = SAVE_POINT_RESOURCE;
    actor->default_motion_set = SAVE_POINT_RESOURCE;
    actor->actor_flags |= ACTOR_FLAG_NO_COLLISION;

    if (!actor->load_resource(SAVE_POINT_RESOURCE))
    {
        return 1;
    }

    FieldVec4A position;
    FieldVec4A rotation;
    position.x = *(float*)current++;
    position.y = *(float*)current++;
    position.z = *(float*)current++;
    rotation.x = *(float*)current++;
    rotation.y = *(float*)current++;
    rotation.z = *(float*)current++;
    rotation.w = *(float*)current;

    actor->set_position(&position);
    actor->rotation = rotation;

    g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
    return 1;
}

/**
 * @brief Script command: set the context's script map flag from the operand. Nothing in the field reads it; a
 *        retained map keeps it and a fresh map load clears it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_script_map_flag(u32 count)
{
    g_field_context_ref->context->script_map_flag = *current != 0;
    return 1;
}

/**
 * @brief Script command: open a field menu, and wait a frame.
 * @param count Argument count; a third argument replaces the default fade time of 20.
 * @return Always 1.
 */
s32 FieldDisplayScript::open_menu(u32 count)
{
    u32 menu = *current++;
    u32 argument = *current++;
    float fade_duration = 20.0f;

    if (count > 2)
    {
        fade_duration = (float)*(s32*)current;
    }

    open_field_menu(g_field_context_ref->context->menu_camera, menu, argument, fade_duration);
    delay = 1.0f;
    return 1;
}

/**
 * @brief Set the display blend alpha from the current script float.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_blend_alpha(u32 count)
{
    field_set_display_blend(g_field_context_ref->context, *(const float*)current);
    return 1;
}

/**
 * @brief Set the field time scale from the current script float and reapply the time step.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_time_scale(u32 count)
{
    g_field_context_ref->context->time_scale = *(const float*)current;
    field_update_time_step(g_field_context_ref->context, 0.0f);
    return 1;
}

/**
 * @brief Script command: lock or unlock the field menu.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::lock_menu(u32 count)
{
    FieldMenuCamera* menu = g_field_context_ref->context->menu_camera;
    menu->menu_locked = (*current & 1) ? 1 : 0;
    return 1;
}

/**
 * @brief Script command: place a treasure chest, unless a chest of the same model is still waiting to activate.
 * @param count Argument count (unused).
 * @return Zero while the previous chest is waiting, otherwise one.
 */
s32 FieldDisplayScript::add_treasure_chest(u32 count)
{
    u32 key = *current++;
    s32 resource = ((*current >> 16) & 0xFF) + 0xF800;
    FieldObject* previous = g_field_context_ref->context->object_manager->find_loaded_object_by_resource(resource);

    if (previous && !(previous->activation_delay <= 0.0f))
    {
        delay = 1.0f;
        return 0;
    }

    FieldTreasureChest* actor = new FieldTreasureChest;

    if (!actor)
    {
        debug_report_error(160, g_sce_fld_system_cpp_name, 0xA09A, 0, 0, 0, 0);
        delay = 1.0f;
        return 0;
    }

    float heading = 6.2831855f * ((float)*(s16*)current++ / 360.0f);
    u32 reward = *current++;
    s32 opened_flag = *current++;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    u32 message_key = *current++;
    u32 flags = *current++;
    u32 script_argument = 0;

    if (flags & 8)
    {
        script_argument = *current;
    }

    actor->reward = reward;
    actor->message_key = message_key;
    actor->opened_flag = opened_flag;
    actor->chest_flags = flags;
    actor->script_argument = script_argument;
    actor->object_id = key;

    if (!actor->load_resource(resource))
    {
        delete actor;
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_CHEST_RESOURCE_NOT_LOADED, resource, 0);
        delay = 1.0f;
        return 1;
    }

    actor->set_position(&position);
    actor->set_heading(heading, 0.0f);

    if (!create_singleton_effects())
    {
        debug_report_error(204, g_sce_fld_system_cpp_name, 0xa0f4, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
    return 1;
}

/**
 * @brief Script command: vibrate the pad.
 * @param count Argument count; a third argument sets the ramp duration.
 * @return Always one.
 */
s32 FieldDisplayScript::vibrate_pad(u32 count)
{
    bool small_motor = *(u8*)current != 0;
    u8 large_motor = *current++ >> 8;
    float duration = *(s32*)current++;
    float ramp = 0.0f;

    if (count > 2)
    {
        ramp = *current;
    }

    start_vibration(this, small_motor, large_motor, duration, ramp);
    return 1;
}

/**
 * @brief Script command: wait while a screen transition runs.
 * @param has_index Nonzero when the command has an operand: the effect slot, or -1 for the texture transition.
 * @param count Argument count.
 * @return Zero while the transition runs, otherwise one.
 */
s32 FieldDisplayScript::wait_for_transition(u32 count)
{
    s32 index = 0;

    if (count)
    {
        index = *current;
    }

    if (index == -1)
    {
        if (texture_transition)
        {
            delay = 1.0f;
            return 0;
        }
    }
    else
    {
        FieldColorTransition* transition = effects.transitions[index];

        if (!transition)
        {
            return 1;
        }

        if (is_transition_running(transition))
        {
            delay = 1.0f;
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Start a screen transition from the script operands.
 * @param count Argument count; a fifth and sixth argument set the last two transition values.
 * @return Always one.
 */
s32 FieldDisplayScript::start_transition(u32 count)
{
    float y = 0.0f;
    float z = y;
    u32 first = *current++;
    u32 second = *current++;
    float x = *current++;
    u32 word = *current;
    s8 mode = word & 0xFF;
    s32 fifth = (s8)((word >> 8) & 0xFF);
    u32 kind = (word >> 16) & 0xFF;
    u32 sixth = (*current++ >> 24) & 0xFF;

    if (count > 4)
    {
        const float* extra = (const float*)current;

        for (u32 i = 4; i < count; i++)
        {
            switch (i)
            {
            case 4:
                y = *extra++;
                break;

            case 5:
                z = *extra++;
                break;
            }
        }
    }

    start_screen_transition(this, kind, first, second, mode, fifth, sixth, x, y, z);

    if (mode == 3)
    {
        delay = 8.0f;
    }

    return 1;
}

/**
 * @brief Skip a packet aimed at an object kind-2 lookup can't find, and mark packet mode 3, before passing it on.
 * @param offset Display offset.
 * @param packet Packet word: mode in bits 0-7, kind in bits 8-15, object key in bits 16-31.
 */
void FieldDisplayScript::select_packet(u32 offset, u32 packet)
{
    if ((u32)stack_depth > 0x100)
    {
        delay = 1.0f;
        debug_report_error(44, g_sce_fld_system_cpp_name, 0xA02F, active_packet, packet, 0, 0);
        return;
    }

    switch ((packet >> 8) & 0xFF)
    {
    case 2:
        u32 key = (packet >> 16) & 0xFFFF;

        if (key == 0xFFFF)
        {
            key = (active_packet >> 16) & 0xFFFF;
        }

        if (g_field_context_ref->context->object_manager->find_object_by_id(key, FIELD_TYPE_ACTOR) == 0)
        {
            debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_SELECTED_OBJECT_NOT_FOUND, key, 0);
            return;
        }
    }

    if ((packet & 0xFF) == 3)
    {
        event_call_flags |= 1;
    }

    FieldScript::select_packet(offset, packet);
}

/**
 * @brief Return from a script call; leaving a mode-3 call refreshes the caller's object and the focus.
 * @param count Number of command operand words.
 * @return The base command's result.
 */
s32 FieldDisplayScript::pop_call_frame(u32 count)
{
    u32 call = active_packet;
    s32 result = (u8)FieldScript::pop_call_frame(count);

    if ((call & 0xFF) == 3 && (u8)active_packet != 3)
    {
        event_call_flags &= ~1;
        FieldActor* object =
            static_cast<FieldActor*>(g_field_context_ref->context->object_manager->find_object_by_id((call >> 16) & 0xFFFF, 2));

        if (object != 0)
        {
            object->end_event();
        }

        g_field_context_ref->context->player->end_event();
    }

    return result;
}

/**
 * @brief Run the stored packet in the field script.
 * @param arg Unused.
 */
void FieldTransitionPacket::on_notify(void* arg)
{
    g_field_context_ref->context->script->select_packet(offset, packet);
}
