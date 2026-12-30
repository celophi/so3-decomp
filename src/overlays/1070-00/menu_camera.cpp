#include "include_asm.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/character.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/transitions.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/transform_vu0.h"
#include "vu0.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_delta.h"
#include "clamp.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/track_actor.h"
#include "types.h"
#include "overlays/lib/counted_list.h"

extern const char g_camp_switcher_cpp_name[];

    /**
     * @brief Run slot 0x28 on every listed object.
     * @param object Owner of the list.
     */
    void field_controllers_clear_attached_flag(void* object);

    /**
     * @brief Run slot 0x24 on every listed object.
     * @param object Owner of the list.
     */
    void field_controllers_set_attached_flag(void* object);

/**
 * @brief Pick the main menu's argument: saving is allowed near a save point, or anywhere while the first pad holds
 *        the debug button.
 * @return Zero when saving is allowed, otherwise FIELD_MENU_NO_SAVE.
 */
static inline s32 menu_flags()
{
    ResidentContext* context = g_field_context_ref->context;
    s32 flags = context->near_save_point ? 0 : FIELD_MENU_NO_SAVE;

    if (context->input->held[0] & 0x100)
    {
        flags = 0;
    }

    return flags;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldMenuCamera::get_default_list_kind()
{
    return 3;
}

/** @brief Detach from the owning list and queue the object for release. */
void FieldMenuCamera::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

void FieldCallback::reserved_callback()
{
}

/**
 * @brief Add a position to the loader storage's saved positions.
 * @param storage Loader storage.
 * @param position Position, with the object's ID in w.
 * @return False when the storage is full.
 */
static inline bool add_position(FieldLoaderStorage* storage, const FieldVec4A& position)
{
    if (storage->position_count >= 0x100)
    {
        return false;
    }

    storage->positions[storage->position_count] = position;
    storage->position_count++;
    return true;
}

/**
 * @brief Open a field menu: fade out (or not), stop field time, save the party and the field state, and start the menu
 * once the fade is done.
 * @param object Menu camera.
 * @param requested_menu FieldMenuId to open.
 * @param argument Menu argument (menu flags).
 * @param fade_duration Fade time; zero or less opens the menu without a fade.
 */
void open_field_menu(void* object, s32 requested_menu, s32 argument, float fade_duration)
{
    FieldMenuCamera* camera = static_cast<FieldMenuCamera*>(object);

    if (fade_duration <= 0.0f)
    {
        camera->fade_timer = 0.0f;
        camera->fading = false;
    }
    else
    {
        camera->fade_timer = 5.0f + fade_duration;
        FieldColorTransition* fade = start_screen_transition(g_field_context_ref->context->script, 0, 0,
                                               0x80000000, 1, 0, 0, fade_duration, 0.0f, 0.0f);

        fade->fixed_step = 1;
        camera->fading = 1;
        g_field_context_ref->context->time_scale = 0;
        field_update_time_step(g_field_context_ref->context, 0.0f);
    }

    g_field_context_ref->context->state_flags.menu_open = 1;
    camera->requested_menu = requested_menu;
    camera->menu_argument = argument;
    void* directory = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* party = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(directory, RESIDENT_ENTRY_CHARACTER_RECORDS));

    for (s32 i = 0; i < 3; i++)
    {
        camera->party_ids[i] = party[i].character_id;
    }

    camera->menu_opened = 1;
    FieldLoaderStorage* storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(directory, RESIDENT_ENTRY_LOADER_STORAGE));
    storage->state = FIELD_START_NONE;
    memset(storage->commands, 0, sizeof(storage->commands));
    memset(storage->positions, 0, sizeof(storage->positions));
    storage->position_count = 0;
    storage->command_count = 0;
    storage->battle_result = BATTLE_OUTCOME_WON;
    storage->battle_setup.reset();

    FieldListLinks* list = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* link = list;

    for (;;)
    {
        link = link->next;

        if (object_list_end(list, link))
        {
            break;
        }

        FieldObject* actor = static_cast<FieldObject*>(link);

        if (actor->type_flags & FIELD_TYPE_CHARACTER)
        {
            FieldVec4A position = actor->position;
            *reinterpret_cast<s32*>(&position.w) = actor->object_id;

            if (!add_position(storage, position))
            {
                debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_POSITION_STORAGE_FULL, 0, 0);
                break;
            }
        }
    }

    FieldRuntimeValues* saved = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(directory, RESIDENT_ENTRY_RUNTIME_VALUES));
    FieldActor* focus = g_field_context_ref->context->player;
    LibMatrix44Value matrix;
    FieldVec4A placement;
    vu0_start_microprogram_720_vf5(&focus->rotation);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    placement.x = 1.0f;
    placement.y = 0.0f;
    placement.z = 0.0f;
    placement.w = 1.0f;
    lib_transform_vector(&matrix, &placement, &placement);
    float heading = atan2f(placement.z, placement.x);
    placement = focus->position;
    placement.w = heading;
    saved->saved_position.set(placement);
    saved->unkC7C0 = focus->color;

    if (g_field_context_ref->context->loader->current_object)
    {
        saved->map_flags = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object)->map_flags & 0x3FFF;
    }
    else
    {
        saved->map_flags = 0;
    }

    release_script_label(g_field_context_ref->context->script);

    if (!camera->invention_info_open)
    {
        FieldResourceLoaderList* owner = g_field_context_ref->context->loader_list;
        FieldResourceLoadTask* task = reinterpret_cast<FieldResourceLoadTask*>(&owner->sentinel);

        for (;;)
        {
            task = static_cast<FieldResourceLoadTask*>(task->next);

            if (object_list_end(owner->list_head(), task))
            {
                break;
            }

            if ((task->get_load_kind() == 1 || task->get_load_kind() == 2) && task->request_state == 1)
            {
                task->poll_request_release();
            }
        }
    }

    saved->camera_angle = g_field_context_ref->context->camera->motion.rotation.y -
                     g_field_context_ref->context->camera->motion.attached_heading;

    camera->menu = new (385, g_camp_switcher_cpp_name) FieldMenuOwner(camera->requested_menu, camera->menu_argument);

    if (!camera->menu)
    {
        debug_report_error(388, g_camp_switcher_cpp_name, 0xA0AF, 0, 0, 0, 0);
        return;
    }

    g_field_context_ref->context->disc_notice->hidden = 1;
    camera->menu->set_result_callback(static_cast<FieldCallback*>(camera), 0);
    g_update_list->append_node(camera->menu, -1);
}

/**
 * @brief Copy a renderer blur or glow pass's settings aside.
 * @param saved Pass that keeps the copy.
 * @param pass Renderer pass to copy.
 */
static inline void save_screen_pass(LibRendererPass* saved, const LibRendererPass* pass)
{
    if (saved && pass)
    {
        saved->strength = pass->strength;
        saved->level_gain = pass->level_gain;
        saved->color = pass->color;
        saved->mode = pass->mode;
        saved->low_precision = pass->low_precision;
        saved->enabled = pass->enabled;
        saved->alpha_masked = pass->alpha_masked;
    }
}

/**
 * @brief Put back a renderer blur or glow pass's settings saved by save_screen_pass.
 * @param saved Pass that keeps the copy.
 * @param pass Renderer pass to restore.
 */
static inline void restore_screen_pass(const LibRendererPass* saved, LibRendererPass* pass)
{
    if (pass && saved)
    {
        pass->strength = saved->strength;
        pass->level_gain = saved->level_gain;
        pass->color = saved->color;
        pass->mode = saved->mode;
        pass->low_precision = saved->low_precision;
        pass->enabled = saved->enabled;
        pass->alpha_masked = saved->alpha_masked;
    }
}

/**
 * @brief Close the menu and restore the field: leave the field program when the startup load was cancelled, restart the
 *        field state after a load, and fade the field back in unless the screen should stay black.
 * @param arg FieldMenuResult bits.
 */
void FieldMenuCamera::on_notify(void* arg)
{
    u32 flags = reinterpret_cast<u32>(arg);
    menu_closed = 1;
    create_screen_text_drawer(g_field_context_ref->context->loader);
    g_texture_cache->reset();
    menu = 0;

    if (close_packet_offset)
    {
        g_field_context_ref->context->script->select_packet(close_packet_offset, close_packet);
    }

    resident_drain_release_queues(g_resident_release_queues);
    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 10)
    {
        context->wait_skip_count = 10;
    }

    if (flags & FIELD_MENU_RESULT_CANCELLED)
    {
        LibSystemSettings* record =
            reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));

        if (static_cast<u8>(record->continue_selected) == 1)
        {
            g_update_list->append_node(new (223, g_camp_switcher_cpp_name) FieldProgramExit, -1);
            return;
        }
    }

    if (flags & FIELD_MENU_RESULT_GAME_LOADED)
    {
        g_field_context_ref->context->item_panel->reset_timer();
        switch_music_track(g_field_context_ref->context->sounds, -1, 0x3C, 0);
        g_field_context_ref->context->action_prompt_active = false;

        if (g_action_prompt)
        {
            g_action_prompt->reset_target();
        }
    }

    if (flags & FIELD_MENU_RESULT_KEEP_BLACK)
    {
        start_screen_transition(g_field_context_ref->context->script, 0, 0x80000000, 0x80000000, 0, 0, 0,
                      0.0f, 0.0f, 0.0f);

        if (flags & FIELD_MENU_RESULT_RECORD_CANCELLED)
        {
            FieldRuntimeValues* saved = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES));
            saved->flags[0x107] = (saved->flags[0x107] & ~0x40) | 0x40;
        }
    }

    if (!invention_info_open)
    {
        g_field_context_ref->context->loader->set_scene_visible(1);
        g_field_context_ref->context->effects->set_objects_hidden(0);
        g_field_context_ref->context->object_manager->list_head()->set_actors_visible(2, 0);

        if (!(flags & (FIELD_MENU_RESULT_GAME_LOADED | FIELD_MENU_RESULT_KEEP_BLACK)))
        {
            start_screen_transition(g_field_context_ref->context->script, 0, 0x80000000, 0, 0, 0, 0, 8.0f,
                          0.0f, 0.0f);
            g_field_context_ref->context->sounds->resume_sounds();
        }
    }

    g_field_context_ref->context->state_flags.restore_active = false;
    field_controllers_clear_attached_flag(g_field_context_ref->context->controllers);
    g_field_context_ref->context->camera->set_pixel_aspect(0);
    g_field_context_ref->context->camera->fit_screen_bounds();

    if (menu_opened)
    {
        FieldBattleResourcePreloader* preloader = g_field_context_ref->context->battle_preloader;

        if (preloader)
        {
            preloader->forget_unbuffered_reads();
            preloader->rebuild_requests();
        }
    }

    restore_screen_pass(reinterpret_cast<LibRendererPass*>(saved_blur), static_cast<LibRenderer*>(g_renderer)->blur_pass);
    restore_screen_pass(reinterpret_cast<LibRendererPass*>(saved_glow), static_cast<LibRenderer*>(g_renderer)->glow_pass);
}

/**
 * @brief Report the main menu's argument.
 * @param camera Camera controller; unused.
 * @return Zero near a save point, otherwise FIELD_MENU_NO_SAVE.
 */
s32 get_menu_flags(void* camera)
{
    return menu_flags();
}

/** Draw depth as the menu fade holds it. */
enum FieldDrawDepth
{
    FIELD_DRAW_DEPTH_NONE
};

/** @brief Run the menu fade in and out, and open the menu when its button is pressed. */
void FieldMenuCamera::update()
{
    if (menu_closed && !keep_menu_active)
    {
        g_field_context_ref->context->state_flags.menu_active = false;
        g_field_context_ref->context->state_flags.menu_open = false;
        menu_closed = false;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->state_flags.battle_starting)
    {
        if (saved_blur)
        {
            saved_blur->destroy();
            saved_blur = 0;
        }

        if (saved_glow)
        {
            saved_glow->destroy();
            saved_glow = 0;
        }

        return;
    }

    if (context->is_suspended || context->state_flags.exit_pending || context->is_disc_notice_shown() ||
        field_event_skip_prompt_open(g_field_context_ref) || g_field_context_ref->context->transition_active ||
        g_field_context_ref->context->map_reloading || g_field_context_ref->context->debug_state->options_locked || g_field_context_ref->context->state_flags.menu_active)
    {
        return;
    }

    if (!saved_blur)
    {
        saved_blur = new (92, g_camp_switcher_cpp_name) LibBlurPass;
    }

    if (!saved_glow)
    {
        saved_glow = new (93, g_camp_switcher_cpp_name) LibGlowPass;
    }

    context = g_field_context_ref->context;

    if (context->state_flags.menu_open)
    {
        bool done = false;

        if (fading)
        {
            FieldColorTransition* transition = context->script->effects.transition;

            if (transition)
            {
                if (!is_transition_running(transition))
                {
                    done = true;
                }
            }
            else
            {
                done = true;
            }
        }
        else
        {
            fade_timer -= 1.0f;

            if (fade_timer <= 0.0f)
            {
                done = true;
            }
        }

        if (done)
        {
            g_field_context_ref->context->state_flags.menu_active = 1;
            menu->field_hidden = 1;
            g_field_context_ref->context->object_manager->list_head()->set_actors_visible(0, 0);
            g_field_context_ref->context->loader->set_scene_visible(0);
            g_field_context_ref->context->effects->set_objects_hidden(1);
            // TODO: My guess is that the depth has its own type; a plain s32 swaps two registers.
            FieldDrawDepth depth;
            FieldColorTransition* transition = g_field_context_ref->context->script->effects.transition;

            if (transition)
            {
                depth = static_cast<FieldDrawDepth>(g_screen_overlay_depth);
                transition->depth = depth;
                transition->draw_bucket_default = 10;
            }

            g_field_context_ref->context->time_scale = 1.0f;
            field_update_time_step(g_field_context_ref->context, 0.0f);
            field_controllers_set_attached_flag(g_field_context_ref->context->controllers);
            g_field_context_ref->context->sounds->suspend_sounds();

            if (!screen_passes_cleared)
            {
                save_screen_pass(reinterpret_cast<LibRendererPass*>(saved_blur), static_cast<LibRenderer*>(g_renderer)->blur_pass);
                save_screen_pass(reinterpret_cast<LibRendererPass*>(saved_glow), static_cast<LibRenderer*>(g_renderer)->glow_pass);
                static_cast<LibRenderer*>(g_renderer)->blur_pass->enabled = 0;
                static_cast<LibRenderer*>(g_renderer)->glow_pass->enabled = 0;
            }

            screen_passes_cleared = false;
        }

        return;
    }

    if (context->script->event_active || menu_locked)
    {
        open_requested = false;
        return;
    }

    if (!(button_delay <= 0.0f))
    {
        button_delay -= 1.0f;
    }
    else
    {
        FieldActor* focus = context->player;
        u32 pressed = context->input->pressed[0] & (g_field_context_ref->settings_record->alternate_buttons & 0xFFFF);

        if (pressed && focus->is_active() && !focus->has_actor_flags(ACTOR_FLAG_ON_EDGE))
        {
            if (open_packet_offset)
            {
                g_field_context_ref->context->script->select_packet(open_packet_offset, open_packet);
            }

            open_requested = 1;
        }
    }

    if (open_requested)
    {
        s32 flags = menu_flags();
        open_requested = false;
        resident_sound_play(g_sound, 5, 0, 0, 0x7F, 0x40, 0);
        open_field_menu(this, 1, flags, 8.0f);
        return;
    }
}

/** @brief Release both owned list objects, then destroy the controller. */
FieldMenuCamera::~FieldMenuCamera()
{
    if (saved_blur)
    {
        saved_blur->destroy();
        saved_blur = 0;
    }

    if (saved_glow)
    {
        saved_glow->destroy();
        saved_glow = 0;
    }
}

/** @brief Start with no menu, the first menu requested, every flag clear and a 10-frame button delay. */
FieldMenuCamera::FieldMenuCamera()
{
    open_packet_offset = 0;
    close_packet_offset = 0;
    menu = 0;
    requested_menu = 1;
    invention_info_open = false;
    open_requested = false;
    menu_opened = false;
    fading = false;
    menu_closed = false;
    keep_menu_active = false;
    screen_passes_cleared = false;
    saved_blur = 0;
    saved_glow = 0;
    button_delay = 10.0f;
}

void FieldCallback::on_notify(void* arg)
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldListObject::get_default_list_kind()
{
    return 3;
}

/** @brief Delete the node through its virtual destructor. */
void FieldListObject::release()
{
    delete this;
}

/** @brief Default update handler that performs no work. */
void FieldListObject::update()
{
}
