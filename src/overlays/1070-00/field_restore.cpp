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
#include "overlays/1067-00/field_restore.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/menu_camera.h"
#include "types.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

FieldInventionInfoReturn::~FieldInventionInfoReturn()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 14.
 */
s32 FieldInventionInfoReturn::get_default_list_kind()
{
    return 14;
}

/** @brief Detach this object and add it to the resident object queue. */
void FieldInventionInfoReturn::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Find the retained loader state.
 * @param entries Resident entry table.
 * @return The loader state, entry 6 of the table.
 */
static inline FieldLoaderStorage* loader_state(void* entries)
{
    return reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(entries, RESIDENT_ENTRY_LOADER_STORAGE));
}

// TODO: The game calls the vector assignments inside the inlined motion copy, which only an inline depth of two
// gives; find the original setting.
#pragma push
#pragma inline_depth(2)
/**
 * @brief Step the return: put the player and the saved script back, load the field again, restore the camera motion,
 * then notify the waiting object.
 */
void FieldInventionInfoReturn::update()
{
    void* entries = resident_get_entry_table(resident_get_system());

    switch (state)
    {
    case 0:
    {
        FieldRuntimeValues* section;
        FieldPlayerActor* player = g_field_context_ref->context->player;
        section = (FieldRuntimeValues*)resident_find_entry(entries, RESIDENT_ENTRY_RUNTIME_VALUES);
        FieldVec4A position = reinterpret_cast<const FieldVec4A&>(section->saved_position);
        player->set_heading(position.w, 0.0f);
        position.w = 1.0f;
        player->set_position(&position);
        g_field_context_ref->context->controllers->release_nodes();
        release_resource_buffers(g_field_context_ref->context->loader, 0, 0);
        loader_state(entries)->state = FIELD_START_AFTER_INVENTION_INFO;
        FieldSavedState* saved = g_saved_field_state;
        resident_store_entry(entries, saved, RESIDENT_ENTRY_SAVED_FIELD);
        g_saved_field_state = 0;
        FieldDisplayScript* script = g_field_context_ref->context->script;
        script->load_script(0, 0);
        lib_object_detach_owner(script);
        const FieldScriptContext* saved_script = &saved->script;
        static_cast<FieldScriptContext&>(*script) = *saved_script;
        script->owner = 0;
        g_update_list->append_node(script, -1);
        g_field_runtime->character_names = script;
        FieldCamera* camera = g_field_context_ref->context->camera;
        memcpy(camera->camera_name, saved->camera_name, 0x10);
        camera->camera_name[0x10] = 0;
        camera->mode = CAMERA_MODE_ORBIT;
        loader = (g_field_context_ref->context->loader)->acquire_context_loader(resource_index, PLAYER_FILE_NEVER);
        loader->completion_callback = this;

        if (loader->request_state == 5)
        {
            state = 2;
            break;
        }

        state++;
    }
    case 1:
        if (!load_done)
        {
            break;
        }

        state++;
    case 2:
        if (g_field_context_ref->context->sounds->node_count)
        {
            break;
        }

        (g_field_context_ref->context->loader)->start_scene(loader, 0, 0, 0.0f);
        g_field_context_ref->context->state_flags.restore_active = 1;
        state++;
        break;
    case 3:
        if (g_field_context_ref->context->loader->is_loading)
        {
            break;
        }

        if (g_field_context_ref->context->loader->current_object)
        {
            FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
            FieldListLinks* object = head;

            for (;;)
            {
                object = object->next;

                if (!object || head == object)
                {
                    break;
                }

                static_cast<FieldObject*>(object)->object_id &= ~FIELD_OBJECT_ID_SUSPENDED;

                if (static_cast<FieldObject*>(object)->type_flags & FIELD_TYPE_ANIMATED)
                {
                    static_cast<FieldAnimatedActor*>(object)->saved_motion.callback = 0;
                }
            }

            FieldCameraMotion* saved = g_saved_camera_motion;
            FieldCamera* camera = g_field_context_ref->context->camera;
            FieldCameraMotion* motion = &camera->motion;
            LibPositionTransform* source = motion->attached_transform;
            copy_motion(motion, saved);
            motion->attached_transform = source;
            saved->zoom_curve = 0;
            saved->attached_transform = 0;
            saved->commands = 0;
            saved->track = 0;
            delete saved;
            motion->commands->release_nodes();
            motion->commands->delay = 0.0f;
            FieldFollowMotion* view = &camera->focus;
            view->commands->release_nodes();
            view->commands->delay = 0.0f;
            loader->request_removal();
            g_field_context_ref->context->is_suspended = false;
            release();

            if (done_callback)
            {
                done_callback->on_notify(0);
            }

            break;
        }

        {
            s32 i;
            FieldAnimatedActor* player = g_field_context_ref->context->player;
            player->unload(0);
            player->stop_motion();
            FieldMotionList* motion = player->motion_list;

            if (motion)
            {
                motion->current = 0;

                for (i = 0; i < 2; i++)
                {
                    if (motion->cache[i])
                    {
                        motion->cache[i]->release();
                        motion->cache[i] = 0;
                    }
                }
            }

            g_field_context_ref->context->archives->destroy_listed(0);
            loader = (g_field_context_ref->context->loader)->acquire_context_loader(resource_index, PLAYER_FILE_ALWAYS);
            loader->completion_callback = this;
            state = 1;
            load_done = false;
            loader_state(entries)->state = FIELD_START_AFTER_INVENTION_INFO;
        }

        break;
    }
}
#pragma pop

/**
 * @brief Note that the context loader finished.
 * @param arg Unused.
 */
void FieldInventionInfoReturn::on_notify(void* arg)
{
    load_done = 1;
}

/**
 * @brief Store the field to go back to, reset the state and pause the field.
 * @param resource_index Scene resource of the field to go back to.
 */
FieldInventionInfoReturn::FieldInventionInfoReturn(s32 resource_index)
{
    this->resource_index = resource_index;
    state = 0;
    load_done = 0;
    done_callback = 0;
    g_field_context_ref->context->is_suspended = 1;
    g_field_context_ref->context->menu_camera->invention_info_open = 0;
}
