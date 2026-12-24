#include "include_asm.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/buffer_slots.h"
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
#include "overlays/lib/panel.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_save.h"
#include "main/main.h"
#include "main/sound_set.h"
#include "overlays/1067-00/button_wait.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1070-00/map_reload.h"
#include "overlays/1070-00/debug_build.h"

#pragma push
#pragma inline_depth(6)
FieldMapReload::~FieldMapReload()
{
}
#pragma pop

/** @brief Detach this object and add it to the resident object queue. */
void FieldMapReload::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldMapReload::get_default_list_kind()
{
    return 9;
}

/**
 * @brief Take the loader the change request finished with.
 * @param arg Loader of the finished change request.
 */
void FieldMapReload::on_notify(void* arg)
{
    change_done = 1;
    loader = static_cast<FieldContextResourceLoader*>(arg);
}

/** @brief Start the scene once the map is loaded, then place the camera, call done_callback and release. */
void FieldMapReload::update()
{
    FieldPlayerActor* player = g_field_context_ref->context->player;
    FieldDisplayScript* script = g_field_context_ref->context->script;

    switch (state)
    {
    case 0:
        if (!change_done || g_field_context_ref->context->sounds->node_count)
        {
            break;
        }

        g_field_context_ref->context->debug_state->missing_records.release_nodes();
        g_field_context_ref->context->debug_state->options_locked = 0;
        g_field_context_ref->context->controllers->release_nodes();
        player->unload(0);
        player->stop_motion();
        loader->load_options = 0x4000;
        g_field_context_ref->context->loader->start_scene(loader, &script->return_position, 0, 0.0f);
        state = 1;
        break;
    case 1:
    {
        if (g_field_context_ref->context->loader->is_loading)
        {
            break;
        }

        loader->request_removal();
        FieldVec4A rotation(0.0f, 0.0f, 0.0f, 1.0f);
        rotation.y = script->return_camera_heading;
        FieldCamera* camera = g_field_context_ref->context->camera;
        FieldVec4A angles = rotation;
        camera->motion.set_rotation(angles);
        camera->motion.zoom_goal = 1.0f;
        camera->motion.roll_goal = 0.0f;

        if (done_callback)
        {
            done_callback->on_notify(done_argument);
        }

        lib_object_detach_owner(this);
        release();
        float camera_heading = camera->motion.rotation.y - camera->motion.heading;
        script = g_field_context_ref->context->script;
        script->return_position = player->position;
        script->return_rotation = player->rotation;
        script->return_camera_heading = camera_heading;
        g_field_context_ref->context->unkde_2 = 0;
    }
    }
}

/**
 * @brief Get the map the field is on.
 * @return Resource index of the current map.
 */
static inline s32 current_map_index()
{
    return g_field_context_ref->context->loader->map_index;
}

/** @brief Drop the field's objects, resources and saved records and queue a change request for the current map. */
FieldMapReload::FieldMapReload()
{
    done_callback = 0;
    g_field_context_ref->context->unkde_2 = 1;
    FieldSharedCameraImage* held = g_shared_camera_image;

    if (held)
    {
        lib_object_detach_owner(held);
        reinterpret_cast<FieldListObject*>(held)->release();
    }

    g_shared_camera_image = 0;
    FieldLoaderStorage* storage =
        reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 6));
    storage->reset();
    storage->state = 5;
    g_field_context_ref->context->object_manager->release_character_shadows();
    g_field_context_ref->context->object_manager->list_head()->release_objects(1);
    g_field_context_ref->context->effects->release_nodes();
    g_field_context_ref->context->sounds->stop_sounds();
    g_field_context_ref->context->camera->reset_to_default(0);
    change_done = 0;
    s32 map_index = current_map_index();
    FieldChangeRequest* change = new FieldChangeRequest(map_index, 2);
    change->done_callback = this;
    g_update_list->append_node(change, -1);
    release_resource_buffers(g_field_context_ref->context->loader, 0, 0);
    release_script_label(g_field_context_ref->context->script);
    g_field_context_ref->context->item_panel->release_retained_objects();
    g_field_context_ref->context->player->set_visible(0, 1);
    state = 0;
}

/** @brief Destroy the image object, then detach this object and queue it for release. */
void FieldSharedCameraImage::release()
{
    release_held_object();
    users = 0;
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}
