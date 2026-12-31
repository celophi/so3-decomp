#include "include_asm.h"
#include "overlays/1067-00/ParticleManager.h"
#include "overlays/1067-00/NPCCharacter.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/MapManager.h"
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
#include "overlays/1067-00/SceMessage.h"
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
#include "overlays/1067-00/FldScenario.h"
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
#include "overlays/1067-00/HeroCharacter.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/Scenario.h"
#include "overlays/1067-00/ChessManager.h"
#include "overlays/1067-00/field_context.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/movie_player.h"
#include "main/release_queue.h"
#include "main/object.h"
#include "types.h"

/**
 * @brief Ask every listed context loader to remove itself.
 * @return True when every context loader was queued for removal.
 */
bool remove_context_loaders();

/**
 * @brief Test whether a movie holds the field.
 * @param ref Context reference.
 * @return True while one does.
 */
/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::change_sound(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::stop_sound(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_sound_object(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::create_positioned_sound_object(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::queue_music_track(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::select_music_track(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::start_default_track(u32 count)
{
    return 1;
}

/**
 * @brief Skip this command; the display script runs it.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldScript::switch_music(u32 count)
{
    return 1;
}

/** @brief Destroy the object. */
FieldChangeRequest::~FieldChangeRequest()
{
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldChangeRequest::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Wait for the queued deletes and releases, the start delay and the sound list; then hand over to the loader
 * of the resource (or wait until no scene loader is running), clear the other loaders, wait for the screen transition
 * when asked, notify the owner and delete this object.
 */
void FieldChangeRequest::update()
{
    if (rings_have_entries(g_field_context_ref->context->release_rings))
    {
        return;
    }

    if (start_delay > 0)
    {
        start_delay--;
        return;
    }

    if (!keep_resources)
    {
        if (g_field_context_ref->context->archives)
        {
            g_field_context_ref->context->archives->destroy_listed(keep_flagged_archives);
        }
    }

    if (g_field_context_ref->context->loader_list)
    {
        g_field_context_ref->context->loader_list->request_loader_removal(FIELD_LOAD_KIND_SCRIPT);
    }

    if (release_loader_nodes)
    {
        g_field_context_ref->context->loader_manager->release_nodes();
    }

    if (loader)
    {
        if (!g_field_context_ref->context->is_suspended && !g_field_context_ref->context->map_reloading && !field_movie_active(g_field_context_ref))
        {
            lib_object_detach_owner(this);
            release();
            return;
        }

        if (loader->request_state != FIELD_REQUEST_COMPLETE)
        {
            return;
        }

        FieldResourceLoaderList* loaders = g_field_context_ref->context->loader_list;
        FieldResourceLoadTask* node = reinterpret_cast<FieldResourceLoadTask*>(&loaders->sentinel);

        for (;;)
        {
            node = static_cast<FieldResourceLoadTask*>(node->next);

            if (static_cast<void*>(&loaders->sentinel) == node)
            {
                break;
            }

            if (node->get_load_kind() != FIELD_LOAD_KIND_MUSIC && node != loader)
            {
                return;
            }
        }
    }
    else
    {
        FieldResourceLoaderList* loaders = g_field_context_ref->context->loader_list;
        FieldResourceLoadTask* node = reinterpret_cast<FieldResourceLoadTask*>(&loaders->sentinel);

        for (;;)
        {
            node = static_cast<FieldResourceLoadTask*>(node->next);

            if (static_cast<void*>(&loaders->sentinel) == node)
            {
                break;
            }

            if (node->get_load_kind() == FIELD_LOAD_KIND_CONTEXT)
            {
                return;
            }
        }
    }

    if (battle_preloader && static_cast<FieldResourceLoadTask*>(battle_preloader)->request_state != FIELD_REQUEST_COMPLETE)
    {
        return;
    }

    if (!keep_menu && g_field_context_ref->context->state_flags.menu_active)
    {
        FieldColorTransition* transition = g_field_context_ref->context->script->effects.transitions[0];

        if (!transition)
        {
            return;
        }

        if (is_transition_running(transition))
        {
            return;
        }

        FieldMenuCamera* camera = g_field_context_ref->context->menu_camera;

        if (camera->menu)
        {
            camera->menu->release();
        }

        camera->on_notify(0);
    }

    if (done_callback)
    {
        done_callback->on_notify(loader);
    }

    lib_object_detach_owner(this);
    release();
}

/**
 * @brief Start the context loader for the next scene (unless asked to keep the resources), then ask the loader list
 * to drop the loaders it no longer needs.
 * @param resource_index Scene resource to load, or negative for none.
 * @param flags FieldChangeFlags.
 */
FieldChangeRequest::FieldChangeRequest(s32 resource_index, s32 flags)
{
    this->resource_index = resource_index;
    done_callback = 0;
    loader = 0;
    battle_preloader = 0;
    start_delay = 4;
    keep_battle_preloader = (flags & FIELD_CHANGE_KEEP_BATTLE_PRELOADER) != 0;
    release_loader_nodes = (flags & FIELD_CHANGE_RELEASE_LOADER_NODES) != 0;
    keep_flagged_archives = (flags & FIELD_CHANGE_KEEP_FLAGGED_ARCHIVES) != 0;
    keep_resources = (flags & FIELD_CHANGE_KEEP_RESOURCES) != 0;
    keep_menu = (flags & FIELD_CHANGE_KEEP_MENU) != 0;
    skip_player_file = (flags & FIELD_CHANGE_SKIP_PLAYER_FILE) != 0;

    FieldLoader* field_loader = g_field_context_ref->context->loader;

    if (resource_index < 0 || keep_resources)
    {
        remove_context_loaders();
    }
    else
    {
        loader = field_loader->acquire_context_loader(resource_index, skip_player_file ? (u8)PLAYER_FILE_NEVER : (u8)(s32)!keep_flagged_archives);
    }

    FieldResourceLoaderList* loaders = g_field_context_ref->context->loader_list;

    if (!keep_battle_preloader)
    {
        loaders->request_loader_removal(FIELD_LOAD_KIND_BATTLE);
        g_field_context_ref->context->battle_preloader = 0;
    }
    else
    {
        loaders->request_loader_removal(FIELD_LOAD_KIND_MUSIC);
        battle_preloader = g_field_context_ref->context->battle_preloader;
    }
}
