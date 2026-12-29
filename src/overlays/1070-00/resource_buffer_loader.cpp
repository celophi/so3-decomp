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
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/occluder_manager.h"

extern const char g_title_switcher_cpp_name[];

/** @brief Destroy the object. */
FieldProgramExit::~FieldProgramExit()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldProgramExit::get_default_list_kind()
{
    return 9;
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldProgramExit::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Run the field shutdown once the load has finished and a stop was requested. */
void FieldProgramExit::update()
{
    resident_get_entry_table(resident_get_system());
    ResidentContext* context = g_field_context_ref->context;
    FieldLoaderManager* manager = context->loader_manager;

    switch (stage)
    {
    case 0:
        context->object_manager->list_head()->release_objects(0);
        g_field_context_ref->context->sounds->stop_or_suspend_sounds();
        g_field_context_ref->context->object_manager->release_character_reflections();
        stage++;
        break;

    case 2:
    {
        if (context->sounds->any_sound_playing())
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->sound_banks))
        {
            return;
        }

        g_field_context_ref->context->debug_state->warnings.release_nodes();
        g_field_context_ref->context->sounds->release_nodes();
        g_field_context_ref->context->effects->release_nodes();
        g_field_context_ref->context->event_shapes->release_nodes();
        g_field_context_ref->context->controllers->release_nodes();
        g_field_context_ref->context->occluders->release_nodes();
        g_field_context_ref->context->object_slots->clear_object_slots();
        manager->release_all_requests();
        g_field_context_ref->context->occluders->release_occluders();

        FieldCamera* camera = g_field_context_ref->context->camera;

        if (camera->depth_of_field != 0)
        {
            lib_object_detach_owner(camera->depth_of_field);
            camera->depth_of_field->destroy();
            camera->depth_of_field = 0;
        }

        release_resource_buffers(g_field_context_ref->context->loader, 0, 0);
        static_cast<LibRenderer*>(g_renderer)->blur_pass->enabled = 0;
        static_cast<LibRenderer*>(g_renderer)->glow_pass->enabled = 0;
        LibRendererExtra* extra = static_cast<LibRenderer*>(g_renderer)->extra;
        extra->enabled = 0;
        extra->display = 0;
        g_renderer_extra_enabled = 0;
        stage++;
        break;
    }

    default:
        stage++;
        break;
    }

    if (stage > 2 && field_released && receiver.done)
    {
        lib_object_detach_owner(this);
        release();
        g_field_context_ref->context->exit_program = buffer;
        g_update_list->append_node(new (107, g_title_switcher_cpp_name) FieldShutdownSequence, -1);
    }
}

/**
 * @brief Note that the field change has released the field.
 * @param arg Unused.
 */
void FieldProgramExit::on_notify(void* arg)
{
    field_released = 1;
}

/** @brief Queue resource 2 into a new buffer, add a FieldChangeRequest reporting here and start the level fade. */
FieldProgramExit::FieldProgramExit()
{
    receiver.done = 0;
    s32 size = round_up_to_sector(resident_get_resource_size(g_resource_archive, 2));
    void* previous_heap = resident_exchange_allocation_heap(0);
    buffer = new (30, g_title_switcher_cpp_name) u8[size];
    resident_exchange_allocation_heap(previous_heap);
    resident_queue_resource_request(g_resource_queue, 2, buffer, FIELD_PROGRAM_REQUEST_TAG, FIELD_PROGRAM_REQUEST_PRIORITY, &receiver, size, 0, RESIDENT_REQUEST_READ);

    FieldChangeRequest* fade = new FieldChangeRequest(-1, FIELD_CHANGE_RELEASE_LOADER_NODES);
    fade->done_callback = this;
    g_update_list->append_node(fade, -1);

    move_level(g_field_context_ref->context->sounds, 100.0f, 0.0f);
    switch_music_track(g_field_context_ref->context->sounds, FIELD_MUSIC_NONE, 0, 0);
    g_field_context_ref->context->state_flags.exit_pending = 1;
    field_released = 0;
    stage = 0;
}
