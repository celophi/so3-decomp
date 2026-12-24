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
#include "sdk/main/libc_guess_0013C948.h"

extern float D_001B66B4;

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/** @brief Queue the attachment for release. */
void FieldScriptAttachment::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Release the retained resource's buffers, clear its object lists and detach it from the context.
 */
void FieldSavedState::release_retained_resource()
{
    delete door_settings;
    door_settings = 0;
    list4.release_nodes();
    list0.release_nodes();
    list1.release_nodes();
    list2.release_nodes();
    list3.release_nodes();
    list5.release_nodes();
    delete transition_callback;
    g_field_context_ref->context->transition_callback = 0;
}

void FieldUpdateList::release_nodes()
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

        node = node->next;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

/**
 * @brief Hand the retained resource's object lists back to the field: each node is detached and appended to the
 * context list it came from.
 */
s32 FieldSavedState::return_object_lists()
{
    {
        FieldUpdateList* destination = g_field_context_ref->context->sounds;
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&list0.sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&list0.sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            destination->append_node(current, -1);
        }
    }

    {
        FieldUpdateList* destination = g_field_context_ref->context->controllers;
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&list1.sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&list1.sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            destination->append_node(current, -1);
        }
    }

    {
        FieldEffectList* objects = g_field_context_ref->context->effects;
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&list2.sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&list2.sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            objects->append_node(current, -1);
        }
    }

    {
        FieldEventShapeList* shapes = g_field_context_ref->context->event_shapes;
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&list3.sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&list3.sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            shapes->append_node(current, -1);
        }

        shapes->func_002366D0();
    }

    {
        FieldLoaderManager* loaders = g_field_context_ref->context->loader_manager;
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&list5.sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&list5.sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            loaders->append_node(current, -1);
        }
    }
}

/**
 * @brief Take the field's objects into the retained resource: each node of the context lists is detached and
 * appended to the resource's matching list.
 */
s32 FieldSavedState::take_object_lists()
{
    {
        FieldUpdateList* source = g_field_context_ref->context->sounds;
        FieldListLinks* current;
        FieldListLinks* node = source->list_head()->next;

        for (;;)
        {
            current = node;

            if (source->list_head() == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list0.append_node(current, -1);
        }
    }

    {
        FieldUpdateList* source = g_field_context_ref->context->controllers;
        FieldListLinks* current;
        FieldListLinks* node = source->list_head()->next;

        for (;;)
        {
            current = node;

            if (source->list_head() == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list1.append_node(current, -1);
        }
    }

    {
        FieldEffectList* objects = g_field_context_ref->context->effects;
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&objects->FieldUpdateList::sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&objects->FieldUpdateList::sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list2.append_node(current, -1);
        }
    }

    {
        FieldEventShapeList* shapes = g_field_context_ref->context->event_shapes;
        shapes->func_00236760();
        FieldListLinks* current;
        FieldListLinks* node = shapes->list_head()->next;

        for (;;)
        {
            current = node;

            if (shapes->list_head() == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list3.append_node(current, -1);
        }
    }

    {
        FieldLoaderManager* loaders = g_field_context_ref->context->loader_manager;
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&loaders->FieldUpdateList::sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&loaders->FieldUpdateList::sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list5.append_node(current, -1);
        }
    }
}

/** @brief Clear the first two object lists, then destroy the lists and the script context. */
FieldSavedState::~FieldSavedState()
{
    list0.release_nodes();
    list1.release_nodes();
}

/** @brief Initialize the script registers, stack depth and command flags. */
inline FieldScriptContext::FieldScriptContext()
{
    delay = 0.0f;
    stack_depth = 0;
    instruction_index = 0;
    active_packet = 0;
    result = 0;
    event_active = 0;
    party_saved = 0;
}

/** @brief Save the field's state: script context, player markers, camera, context links and flags. */
FieldSavedState::FieldSavedState()
{
    enemy_battle_flag = -1;
    battle_heap = 0;
    battle_heap_block = 0;
    FieldUpdateList* doors;
    FieldLoader* loader = g_field_context_ref->context->loader;
    resource_index = loader->map_index;
    step_ground_kind = loader->step_ground_kind;
    step_sound_bank = loader->step_sound_bank;
    FieldMapObject* player = static_cast<FieldMapObject*>(loader->current_object);

    if (player)
    {
        player_map_flags = player->map_flags;

        if (player->shape_channel)
        {
            move_shape_entries(static_cast<FieldMapShapeChannel*>(player->shape_channel), &list4);
        }

        player_color_modulation = player->color_modulation;
        shape_heights = player->shape_heights;
        doors = &player->doors;

        if (doors->node_count)
        {
            door_settings = static_cast<FieldDoorSetting*>(
                g_field_context_ref->context->field_heap->allocate(FIELD_SAVED_DOOR_COUNT * sizeof(FieldDoorSetting), 0));

            if (door_settings)
            {
                memset(door_settings, 0, FIELD_SAVED_DOOR_COUNT * sizeof(FieldDoorSetting));
                s32 i = 0;
                FieldDoorSetting* saved = door_settings;
                FieldDoor* node = reinterpret_cast<FieldDoor*>(doors);

                for (;;)
                {
                    node = static_cast<FieldDoor*>(node->next);

                    if (reinterpret_cast<FieldDoor*>(doors) == node)
                    {
                        break;
                    }

                    memcpy(saved->name, node->name, 0x10);
                    saved->name[0x10] = 0;
                    i++;
                    saved->frame = node->frame;
                    saved->state = node->state;
                    saved++;

                    if (i >= FIELD_SAVED_DOOR_COUNT)
                    {
                        break;
                    }
                }
            }
        }
        else
        {
            door_settings = 0;
        }
    }

    camera = g_field_context_ref->context->camera;
    FieldTransformMotion* motion = &camera->motion;
    FieldTransformMotion* view = &camera->focus;

    if (motion)
    {
        camera_position = motion->current_position;
    }

    if (view)
    {
        focus_position = view->current_position;
    }

    memcpy(camera_name, camera->camera_name, 0x11);
    camera_mode = camera->mode;

    if (motion)
    {
        camera_offset = motion->target_offset;
    }

    if (view)
    {
        focus_offset = view->target_offset;
    }

    FieldDisplayScript* field = g_field_context_ref->context->script;
    script = *field;
    script.owner = 0;
    FieldMenuCamera* menu_camera = g_field_context_ref->context->menu_camera;
    menu_packets.open_packet_offset = menu_camera->open_packet_offset;
    menu_packets.open_packet = menu_camera->open_packet;
    menu_packets.close_packet_offset = menu_camera->close_packet_offset;
    menu_packets.close_packet = menu_camera->close_packet;
    event_shapes = g_field_context_ref->context->event_shapes;
    object_manager = g_field_context_ref->context->object_manager;
    field_heap = g_field_context_ref->context->field_heap;
    loader_manager = g_field_context_ref->context->loader_manager;
    controllers = g_field_context_ref->context->controllers;
    effects = g_field_context_ref->context->effects;
    sounds = g_field_context_ref->context->sounds;
    item_panel = g_field_context_ref->context->item_panel;
    sound_banks = g_field_context_ref->context->sound_banks;
    status_panel = g_field_context_ref->context->status_panel;
    occluders = g_field_context_ref->context->occluders;
    memset(map_caption, 0, sizeof(map_caption));
    FieldMapWindow* map_window = g_field_context_ref->context->loader->map_window;

    if (map_window)
    {
        const char* caption = map_window->caption_text;

        if (caption)
        {
            if ((s32)strlen(caption) >= (s32)sizeof(map_caption))
            {
                strncpy(map_caption, caption, sizeof(map_caption) - 1);
                map_caption[sizeof(map_caption) - 1] = 0;
            }
            else
            {
                strcpy(map_caption, caption);
            }
        }
    }

    script_map_flag = g_field_context_ref->context->script_map_flag;
    near_save_point = g_field_context_ref->context->near_save_point;
    battle_music = g_field_context_ref->context->scripted_battle.music;
    debug_options = g_field_context_ref->context->debug_state->options;
    screen_step = g_field_context_ref->context->screen_step;
    object_slots = g_field_context_ref->context->object_slots;
    fixed_frame_step = g_fixed_frame_step;
    uses_scene_clear_color = loader->uses_scene_clear_color;
    unk8ed_7 = g_field_context_ref->context->disc_notice->unk34_2;
    action_prompt_active = g_field_context_ref->context->action_prompt_active;
    transition_callback = g_field_context_ref->context->transition_callback;
    g_field_context_ref->context->transition_callback = 0;
    FieldCharacterActor* character = g_field_context_ref->context->player;
    player_position = character->position;
    memcpy(player_shape_contacts, character->shape_contacts, 0x40);
    return_position = field->return_position;
    return_rotation = field->return_rotation;
    return_camera_heading = field->return_camera_heading;
    battle_area = g_field_context_ref->context->battle_area;
    battle_starting = g_field_context_ref->context->state_flags.battle_starting;
    menu_open = g_field_context_ref->context->state_flags.menu_open;
    action_prompt_disabled = g_field_context_ref->context->action_prompt_disabled;
    glow_enabled = static_cast<LibRenderer*>(g_renderer)->glow_pass->enabled;
    blur_enabled = static_cast<LibRenderer*>(g_renderer)->blur_pass->enabled;
    resident_store_entry(resident_get_entry_table(resident_get_system()), this, 5);
}

/**
 * @brief Report this object's default list kind.
 * @return Always 1.
 */
s32 FieldScriptContext::get_default_list_kind()
{
    return 1;
}

/**
 * @brief Return the fixed script state value.
 * @return One.
 */
s32 FieldScriptContext::can_run_scripts()
{
    return 1;
}

/**
 * @brief Read the field frame increment.
 * @return Current frame increment.
 */
float FieldScriptContext::current_scale()
{
    return g_frame_ticks;
}

/** @brief Queue the script object for release. */
void FieldScriptContext::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

void func_001E6D60(FieldWordState70* object, u32 value)
{
    object->unk70 = value;
}

void func_001E6D70(void* object)
{
}
