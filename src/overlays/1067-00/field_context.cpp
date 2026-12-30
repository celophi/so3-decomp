#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/status_camera.h"
#include "overlays/1067-00/transform_list.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/save_data.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/field_runtime.h"
#include "clamp.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/packet.h"
#include "main/dma_queue.h"
#include "overlays/lib/model.h"
#include "ee.h"
#include "main/sound_set.h"
#include "overlays/1067-00/field_context.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/occluder_manager.h"
#include "overlays/1067-00/player_file.h"
#include "overlays/lib/particles.h"
#include "overlays/lib/ground.h"

extern char g_field_default_name_fayt[];
extern char g_field_default_name_sophia[];
extern char g_field_default_name_maria[];
extern char g_field_default_name_cliff[];
extern char g_field_default_name_nel[];
extern char g_field_default_name_albel[];
extern char g_field_default_name_roger[];
extern char g_field_default_name_peppita[];
extern char g_field_default_name_adray[];
extern char g_field_default_name_mirage[];

/** @brief Clear runtime values and restore the default character names. */
inline FieldRuntimeValues::FieldRuntimeValues()
{
    memset(bit_flags, 0, sizeof(bit_flags));
    memset(event_flags, 0, sizeof(event_flags));
    memset(flags, 0, sizeof(flags));
    memset(new_terms, 0, sizeof(new_terms));
    clear_temporary_flags();
    memset(variables, 0, sizeof(variables));
    unkC7A0 = 0;
    map_layout = 0;
    map_flags = 0;
    music_volume = 0x7FFF;
    sound_volume = 100;
    voice_volume = 100;
    memset(names, 0, sizeof(names));
    strcpy(names[0], g_field_default_name_fayt);
    strcpy(names[1], g_field_default_name_sophia);
    strcpy(names[2], g_field_default_name_maria);
    strcpy(names[3], g_field_default_name_cliff);
    strcpy(names[4], g_field_default_name_nel);
    strcpy(names[5], g_field_default_name_albel);
    strcpy(names[6], g_field_default_name_roger);
    strcpy(names[7], g_field_default_name_peppita);
    strcpy(names[8], g_field_default_name_adray);
    strcpy(names[9], g_field_default_name_mirage);
    memset(reserve_records, 0, sizeof(reserve_records));
    memset(reserve_equipment, 0, sizeof(reserve_equipment));
    LibSystemSettings* record = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));

    if (record != 0)
    {
        field_set_checked_fol(record, 0);
    }
}

extern u32 g_override_packet_heap;
extern u32 g_payload_heap;
extern ResidentHeap* g_lib_heap;
extern LibImageRegistry* g_image_registry;
extern u8 g_scheduler[];
extern u8 g_overlay_slot5_base[];
extern u8 g_lib_overlay_base[];
extern char g_field_default_camera_name[];

extern LibTrackPool<FieldPooledHermiteVectorTrack>* g_vector_curve_track_pool;
extern LibTrackPool<FieldPooledVectorTrack>* g_vector_track_pool;
extern u8 g_single_payload_lists;
extern LibTrackPool<FieldPooledFloatTrack>* g_float_track_pool;
extern LibTrackPool<FieldPooledHermiteTrack>* g_float_curve_track_pool;
extern LibTrackPool<FieldPooledFloatQuaternionTrack>* g_float_quaternion_track_pool;
extern LibTrackPool<FieldPooledQuaternionCurveTrack>* g_quaternion_curve_track_pool;
extern LibTrackPool<FieldPooledPackedQuaternionTrack>* g_quaternion_track_pool;

/**
 * @brief Release an object through its native Field node prefix and clear its pointer.
 * @param object Object to release.
 */
template <class T>
static inline void field_release_context_object(T*& object)
{
    if (object != 0)
    {
        reinterpret_cast<FieldListObject*>(object)->release();
        object = 0;
    }
}

/**
 * @brief Detach and release an object through its native Field node prefix.
 * @param object Object to detach and release.
 */
template <class T>
static inline void field_detach_release_context_object(T*& object)
{
    if (object != 0)
    {
        lib_object_detach_owner(object);
        reinterpret_cast<FieldListObject*>(object)->release();
        object = 0;
    }
}

/**
 * @brief Set display alpha blending, creating or removing its update node as needed.
 *
 * Zero detaches the node and queues its removal. The display blend flag and
 * alpha reset when the queued node is destroyed.
 * @param context Field context retaining the blend node.
 * @param alpha Nonzero alpha enables blending; zero requests removal.
 */
void field_set_display_blend(ResidentContext* context, float alpha)
{
    if (alpha == 0.0f)
    {
        if (context->display_blend_node != 0)
        {
            lib_object_detach_owner(context->display_blend_node);
            context->display_blend_node->release();
            context->display_blend_node = 0;
        }
    }
    else
    {
        if (context->display_blend_node == 0)
        {
            context->display_blend_node = new (0) FieldDisplayBlendNode;
            g_update_list->append_node(context->display_blend_node, -1);
        }

        context->display_blend_node->alpha = alpha;
        LibDisplay* state = g_display;
        state->blend_enabled = 1;
        state->blend_alpha = alpha;
    }
}

/** @brief Detach the node and add it to the resident release queue. */
void FieldDisplayBlendNode::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Release the current update callback and retain its replacement.
 * @param context Field context owning the callback.
 * @param callback Replacement callback, or null.
 */
void field_set_update_callback(ResidentContext* context, FieldMapChange* callback)
{
    if (context->update_callback != 0)
    {
        context->update_callback->release_map_change();
        context->update_callback = 0;
    }

    context->update_callback = callback;
}

/**
 * @brief Recalculate the scaled field increments and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment; ordered values at or below zero retain the current one.
 */
static inline void field_apply_time_step(ResidentContext* context, float step)
{
    if (!(step <= 0.0f))
    {
        context->time_step = step;
    }

    float scaled_step = context->time_step * context->time_scale;
    g_frame_ticks = scaled_step;
    g_frame_seconds = scaled_step / 60.0f;

    if (g_field_runtime != 0)
    {
        g_field_runtime->rate = scaled_step;
    }
}

/**
 * @brief Recalculate the scaled field increments and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment; ordered values at or below zero retain the current one.
 */
void field_update_time_step(ResidentContext* context, float step)
{
    field_apply_time_step(context, step);
}

/**
 * @brief Adjust the update interval after an overrun and retain it briefly.
 * @param context Field context and timing state.
 * @param overrun Positive overrun measure; nonpositive values advance or release the hold.
 */
void field_adjust_time_step(ResidentContext* context, s32 overrun)
{
    if (overrun > 0)
    {
        FieldObject* object = 0;

        if (context->loader != 0)
        {
            object = context->loader->current_object;
        }

        if (!g_field_context_ref->context->is_suspended && object != 0 && object->is_active())
        {
            if (context->loader != 0 && context->loader->map_ready)
            {
                context->state_flags.time_step_hold_active = true;
                context->time_step_hold = 5.0f;
                s32 level = overrun + 1;

                if (level > 3)
                {
                    level = 3;
                }

                context->time_step_level = level;
                field_apply_time_step(context, (float)level);
            }
        }
    }
    else if (context->state_flags.time_step_hold_active)
    {
        context->time_step_hold -= 1.0f;

        if (context->time_step_hold <= 0.0f)
        {
            context->state_flags.time_step_hold_active = 0;
            context->time_step_hold = 0.0f;
        }
    }
    else
    {
        context->time_step_level = 1;
        context->unkA0 = 5.0f;
        field_apply_time_step(context, 1.0f);
    }
}

/**
 * @brief Run field rendering and object updates, then finish shutdown after exit.
 * @param context Field context retaining update, display, and timing state.
 */
void field_run_update_loop(ResidentContext* context)
{
    TIMER0_MODE = TIMER_MODE_COUNT_ENABLE | TIMER_MODE_CLOCK_HBLANK;

    for (; resident_input_wait_vblank(g_input_system, 0) == 0;)
    {
    }

    g_display->set_output(true, false);
    g_program_running = 1;

    for (; !context->exit_requested;)
    {
        if (!context->skip_render)
        {
            g_display->flip(context->render_count, g_packet_queue);
        }
        else
        {
            context->skip_render = 0;
        }

        context->render_count++;

        if (g_screen_text != 0)
        {
            resident_packet_submit(g_screen_text->packet, 0);
            g_screen_text->begin(16, 16);
        }

        lib_begin_frame_packet();
        static_cast<LibRenderer*>(g_renderer)->begin_frame();
        g_update_list->update_nodes();
        context->update_count++;

        if (context->update_callback != 0)
        {
            context->update_callback->update_map_change();
        }

        resident_drain_release_queues(g_resident_release_queues);
        resident_get_system();
        s32 overrun = 0;
        void* first_attachment = 0;
        void* second_attachment = 0;

        if (context->script != 0)
        {
            first_attachment = context->script->movie;
            second_attachment = context->script->movie_slot;
        }

        if (context->wait_skip_count > 0 || first_attachment != 0 || second_attachment != 0)
        {
            if (context->wait_skip_count > 0)
            {
                context->wait_skip_count--;
            }

            if (first_attachment != 0 || second_attachment != 0)
            {
                overrun = 1;
            }
            else
            {
                overrun = 0;
            }

            context->display_field = g_display->wait_for_field(context->render_count);
            resident_input_take_vblank_count(g_input_system);
        }
        else
        {
            s32 remaining = context->time_step_level;
            context->display_field = g_display->wait_for_field(context->render_count);

            for (s32 retries = 5; retries >= 0; retries--)
            {
                remaining -= resident_input_take_vblank_count(g_input_system);

                if (remaining <= 0)
                {
                    break;
                }

                context->display_field = resident_input_wait_vblank(g_input_system, 0);
            }

            if (remaining < 0)
            {
                overrun = -remaining;
            }
        }

        field_adjust_time_step(context, overrun);
        TIMER0_COUNT = 0;
    }

    field_run_shutdown_stage(context, 4);
    lib_settle_c_heap();

    if (context->state_flags.battle_starting)
    {
        resident_system_switch_program(resident_get_system(), (ResidentResourceHeader*)context->battle_program, 1);
    }

    if (context->state_flags.exit_pending)
    {
        resident_system_switch_program(resident_get_system(), (ResidentResourceHeader*)context->exit_program, 1);
    }
}

/**
 * @brief Initialize the field context and run its update loop.
 * @param context Field context to initialize and run.
 */
void field_initialize_and_run(ResidentContext* context)
{
    field_initialize_context(context);
    field_run_update_loop(context);
}

/**
 * @brief Release field objects, resources and heaps for one shutdown stage.
 * @param context Field context owning the retained objects.
 * @param stage Shutdown stage; stages zero, one, three and four perform work.
 */
void field_run_shutdown_stage(ResidentContext* context, s32 stage)
{
    u8 full_release = context->state_flags.exit_pending;

    switch (stage)
    {
    case 0:
        release_link_shapes(1);
        release_link_colliders(1);
        g_physics_substeps = 0;
        g_screen_step_enabled = 0;
        resident_sound_free_read_ahead(g_sound);
        context->disc_notice->hidden = 1;

        if (context->battle_preloader != 0)
        {
            context->battle_preloader->release();
        }

        lib_object_detach_owner(context->object_slots);
        context->object_slots->detach_object_slots();
        lib_object_detach_owner(context->item_panel);
        context->item_panel->release_retained_objects();
        context->status_panel->release_status_widgets();
        lib_object_detach_owner(context->status_panel);
        context->sounds->stop_or_suspend_sounds();
        lib_object_detach_owner(context->sounds);
        lib_object_detach_owner(context->loader_manager);
        lib_object_detach_owner(context->camera);
        context->camera->motion.track->clear();
        context->camera->focus.track->clear();
        lib_object_detach_owner(context->effects);
        context->object_manager->release_character_reflections();
        lib_object_detach_owner(&static_cast<FieldListObject&>(*context->object_manager));
        lib_object_detach_owner(context->controllers);
        field_detach_release_context_object(context->display_blend_node);
        lib_object_detach_owner(context->loader);

        if (full_release)
        {
            if (context->transition_callback != 0)
            {
                ::operator delete(context->transition_callback);
                context->transition_callback = 0;
            }

            void* directory = resident_get_entry_table(resident_get_system());
            void* storage = reinterpret_cast<void*>(resident_find_entry(directory, RESIDENT_ENTRY_LOADER_STORAGE));
            resident_remove_entry(directory, RESIDENT_ENTRY_LOADER_STORAGE);
            FieldCharacterActor::operator delete(storage);
            storage = reinterpret_cast<void*>(resident_find_entry(directory, RESIDENT_ENTRY_RUNTIME_VALUES));
            resident_remove_entry(directory, RESIDENT_ENTRY_RUNTIME_VALUES);
            FieldCharacterActor::operator delete(storage);
            FieldSavedState* resource = reinterpret_cast<FieldSavedState*>(resident_find_entry(directory, RESIDENT_ENTRY_SAVED_FIELD));

            if (resource != 0)
            {
                resident_remove_entry(directory, RESIDENT_ENTRY_SAVED_FIELD);
                delete resource;
            }

            LibBufferOwner* buffers = reinterpret_cast<LibBufferOwner*>(resident_find_entry(directory, RESIDENT_ENTRY_BONUS_VALUES));

            if (buffers != 0)
            {
                resident_remove_entry(directory, RESIDENT_ENTRY_BONUS_VALUES);
                delete buffers;
            }

            lib_free_game_tables();
            lib_release_shared_font();
            lib_free_field_block_entry();
            context->object_manager->list_head()->release_objects(0);

            if (context->object_manager != 0)
            {
                context->object_manager->release();
                context->object_manager = 0;
            }

            static_cast<FieldUpdateList&>(*context->controllers).release_nodes();
            field_release_context_object(context->controllers);
            field_release_context_object(context->loader_manager);
            field_release_context_object(context->effects);
            field_release_context_object(context->item_panel);
            delete context->battle_heap;
            context->battle_heap = 0;

            if (context->sound_banks != 0)
            {
                static_cast<ResidentListObject*>(context->sound_banks)->destroy();
                context->sound_banks = 0;
            }

            field_detach_release_context_object(context->status_panel);
            field_release_context_object(context->sounds);
            delete context->event_shapes;
            context->event_shapes = 0;
            field_release_context_object(context->object_slots);
            // TODO: the game deletes the occluders through FieldUpdateList, not FieldOccluderList.
            delete static_cast<FieldUpdateList*>(context->occluders);
            context->occluders = 0;
        }

        break;

    case 1:
        field_detach_release_context_object(context->loader_list);
        field_detach_release_context_object(context->script);
        field_release_slot_object(context->transform_list);
        field_detach_release_context_object(context->menu_camera);
        field_detach_release_context_object(context->archives);
        field_release_context_object(context->loader);
        break;

    case 3:
        {
            FieldCamera* owner = context->camera;
            field_release_context_object(owner->camera);
            field_release_context_object(owner->transform);
            owner->motion.delete_zoom_curve();

            if (full_release)
            {
                field_release_context_object(context->camera);
            }
        }

        break;

    case 4:
        field_detach_release_context_object(context->input);
        field_detach_release_context_object(context->disc_notice);
        resident_sync_gs_path(resident_system_get_input(resident_get_system()), 0, 0);
        lib_packet_queue_sync(g_packet_queue, 0);

        ResidentDmaQueue* dma_queue = g_vif1_dma_queue;

        for (; dma_queue->busy != 0;)
        {
        }

        g_link_ground = 0;
        g_shadow_model_ground = 0;
        g_shadow_caster_ground = 0;
        g_particle_step_ground = 0;
        g_particle_grid_ground = 0;
        g_display_manager->current_display = 0;
        field_detach_release_context_object(context->release_rings);
        delete g_field_runtime;
        g_field_runtime = 0;
        field_float_track_pool_clear(g_float_track_pool);
        field_vector_track_pool_clear(g_vector_track_pool);
        field_slerp_quaternion_track_pool_clear(reinterpret_cast<LibTrackPool<FieldPooledSlerpQuaternionTrack>*>(g_slerp_quaternion_track_pool));
        field_hermite_track_pool_clear(g_float_curve_track_pool);
        field_hermite_vector_track_pool_clear(g_vector_curve_track_pool);
        field_float_quaternion_track_pool_clear(g_float_quaternion_track_pool);
        field_quaternion_curve_track_pool_clear(g_quaternion_curve_track_pool);
        field_packed_quaternion_track_pool_clear(g_quaternion_track_pool);

        if (!g_field_context_ref->context->state_flags.battle_starting)
        {
            resident_input_attach_display(g_input_system, context->display, 0);
        }

        delete g_field_context_ref;
        g_field_context_ref = 0;
        delete context->display;
        context->display = 0;
        delete g_screen_text;
        g_screen_text = 0;

        if (full_release)
        {
            if (g_texture_cache != reinterpret_cast<LibTextureCache*>(EE_SCRATCHPAD))
            {
                ::operator delete(g_texture_cache);
            }

            g_texture_cache = 0;
            lib_free_game_state();
            lib_free_value_table();
        }

        delete context->spare_heap;
        context->spare_heap = 0;
        resident_drain_release_queues(g_resident_release_queues);
        delete context->resident_heap;
        context->resident_heap = 0;
        resident_exchange_allocation_heap(0);

        if (full_release)
        {
            lib_shutdown();
        }

        resident_drain_release_queues(g_resident_release_queues);

        if (full_release)
        {
            delete context->field_heap;
            context->field_heap = 0;
            g_sound->unk0c = 0;
            resident_sound_stop_all(g_sound, 0);
        }

        LibSystemSettings* resource =
            reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));
        resource->continue_selected = 0;
        g_program_running = 1;
        g_link_arrays_use_retained = 0;
        g_single_payload_lists = 0;
        break;
    }
}

/** @brief Release the listed objects and destroy the inherited list. */
FieldOccluderList::~FieldOccluderList()
{
    release_nodes();
}

/** @brief Clear the retained resource selection and reset the loader. */
inline FieldContextResourceLoader::FieldContextResourceLoader()
{
    resource_index = 0;

    load_options = 0;

    load_kind = 1;

    reset_requests();
}

/**
 * @brief Initialize field objects, runtime resources and pending restore requests.
 * @param context Field context to initialize.
 */
void field_initialize_context(ResidentContext* context)
{
    lib_packet_queue_sync(g_packet_queue, 0);
    g_program_running = 0;
    g_building_object = 0;
    context->state_flags.battle_starting = 0;
    context->state_flags.exit_pending = 0;
    context->state_flags.menu_open = 0;
    context->state_flags.time_step_hold_active = 0;
    context->exit_requested = 0;
    context->state_flags.menu_active = 0;
    context->is_suspended = 0;
    context->transition_active = 0;
    context->action_prompt_active = 0;
    context->script_map_flag = 0;
    context->skip_render = 0;
    context->map_preload_disabled = 0;
    context->single_payload_lists = 1;
    context->action_prompt_disabled = 0;
    context->near_save_point = 0;
    context->state_flags.movie_finished = 0;
    context->state_flags.restore_active = 0;
    context->state_flags.credits_active = 0;
    context->movie_skipped = 0;
    context->render_count = 0;
    context->update_count = 0;
    context->wait_skip_count = 5;
    context->unkA0 = 5.0f;
    context->time_step_hold = 0.0f;
    context->time_scale = 1.0f;
    context->time_step = 1.0f;
    context->battle_options = 0;
    context->time_step_level = 1;
    context->update_callback = 0;
    context->display_blend_node = 0;
    context->camera = 0;
    context->transition_callback = 0;
    context->field_heap = 0;
    context->display = 0;
    context->script = 0;
    g_field_context_ref = 0;
    context->resident_heap = 0;
    context->battle_heap = 0;
    context->spare_heap = 0;
    context->item_panel = 0;
    context->occluders = 0;
    context->sound_banks = 0;
    context->battle_preloader = 0;
    context->disc_notice = 0;
    context->status_panel = 0;
    context->language = 1;
    context->scripted_battle.resource_index = -1;
    context->scripted_battle.music = AFTER_BATTLE_MUSIC_RESUME;
    context->battle_music = -1;
    context->battle_area = 0;
    g_frame_ticks = 1.0f;
    g_frame_seconds = 1.0f / 60.0f;
    field_float_track_pool_clear(g_float_track_pool);
    field_vector_track_pool_clear(g_vector_track_pool);
    field_slerp_quaternion_track_pool_clear(reinterpret_cast<LibTrackPool<FieldPooledSlerpQuaternionTrack>*>(g_slerp_quaternion_track_pool));
    field_hermite_track_pool_clear(g_float_curve_track_pool);
    field_hermite_vector_track_pool_clear(g_vector_curve_track_pool);
    field_float_quaternion_track_pool_clear(g_float_quaternion_track_pool);
    field_quaternion_curve_track_pool_clear(g_quaternion_curve_track_pool);
    field_packed_quaternion_track_pool_clear(g_quaternion_track_pool);
    g_payload_heap = 0;
    g_single_payload_lists = 0;
    g_override_packet_heap = 0;
    delete static_cast<ResidentHeap*>(g_field_allocation_heap);
    g_field_allocation_heap = 0;

    if (g_texture_cache != reinterpret_cast<LibTextureCache*>(EE_SCRATCHPAD))
    {
        ::operator delete(g_texture_cache);
    }

    g_texture_cache = 0;
    delete g_screen_text;
    g_screen_text = 0;
    delete g_field_runtime;
    g_field_runtime = 0;
    lib_object_detach_owner(g_image_registry);

    if (g_image_registry != 0)
    {
        g_image_registry->destroy();
        g_image_registry = 0;
    }

    lib_settle_c_heap();
    resident_exchange_allocation_heap(0);
    resident_thread_set_running(g_scheduler, 1);
    void* directory = resident_get_entry_table(resident_get_system());
    FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(directory, RESIDENT_ENTRY_SAVED_FIELD));
    LibSystemSettings* checked = reinterpret_cast<LibSystemSettings*>(resident_find_entry(directory, RESIDENT_ENTRY_SYSTEM_SETTINGS));

    if (saved == 0)
    {
        resident_input_reset_seconds(g_input_system);
        context->field_heap = ::new (0) ResidentHeap;
        resident_heap_create_memory(context->field_heap, 0x40C00);
        void* previous_heap = resident_exchange_allocation_heap(context->field_heap);
        LibBufferOwner* buffers = ::new (0) LibBufferOwner;
        lib_load_game_tables();
        resident_store_entry(directory, buffers, RESIDENT_ENTRY_BONUS_VALUES);
        LibCharacterRecord* output = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(directory, RESIDENT_ENTRY_CHARACTER_RECORDS));
        LibCharacterEquipment* input = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(directory, RESIDENT_ENTRY_CHARACTER_EQUIPMENT));
        lib_init_character(&output[0], &input[0], 1);
        lib_init_character(&output[1], &input[1], 0);
        lib_init_character(&output[2], &input[2], 0);
        lib_init_character(&output[3], &input[3], 0);
        lib_init_character(&output[4], &input[4], 0);
        lib_init_character(&output[5], &input[5], 0);
        lib_init_character(&output[6], &input[6], 0);
        lib_init_character(&output[7], &input[7], 0);
        context->battle_heap = ::new (0) ResidentHeap;
        lib_create_value_table();
        create_field_block_entry();
        resident_exchange_allocation_heap(previous_heap);
    }
    else
    {
        context->field_heap = saved->field_heap;
        context->battle_heap = saved->battle_heap;
    }

    g_lib_heap = context->field_heap;
    void* previous_heap = resident_exchange_allocation_heap(context->field_heap);
    LibImageRegistry* registry = ::new (0) LibImageRegistry(768);
    g_image_registry = registry;
    g_update_list->append_node(registry, -1);
    resident_exchange_allocation_heap(previous_heap);

    if (saved == 0)
    {
        FieldRuntimeValues* state = new FieldRuntimeValues;
        resident_store_entry(directory, state, RESIDENT_ENTRY_RUNTIME_VALUES);
    }

    g_screen_step_enabled = 1;
    g_screen_step = 2;
    previous_heap = resident_exchange_allocation_heap(context->field_heap);
    context->resident_heap = ::new (0) ResidentHeap;
    resident_exchange_allocation_heap(previous_heap);
    resident_heap_create_memory(context->resident_heap, 0x600000);
    resident_exchange_allocation_heap(context->resident_heap);
    s32 unused_space = g_lib_overlay_base - g_overlay_slot5_base;

    if (unused_space > 0x800)
    {
        context->spare_heap = ::new (0) ResidentHeap;
        resident_heap_set_range(context->spare_heap, reinterpret_cast<void*>(reinterpret_cast<u32>(g_overlay_slot5_base) + 0x200), unused_space - 0x800);
    }

    field_float_track_pool_init(g_float_track_pool, 900);
    field_hermite_track_pool_init(g_float_curve_track_pool, 901);
    field_quaternion_curve_track_pool_init(g_quaternion_curve_track_pool, 902);
    field_vector_track_pool_init(g_vector_track_pool, 2300);
    field_slerp_quaternion_track_pool_init(reinterpret_cast<LibTrackPool<FieldPooledSlerpQuaternionTrack>*>(g_slerp_quaternion_track_pool), 2801);
    field_hermite_vector_track_pool_init(g_vector_curve_track_pool, 4702);
    field_float_quaternion_track_pool_init(g_float_quaternion_track_pool, 3703);
    field_packed_quaternion_track_pool_init(g_quaternion_track_pool, 2201);
    rebuild_field_display(context, 0, 0x7F000000);
    g_link_arrays_use_retained = 0;
    g_physics_substeps = 0;
    LibRenderer* display = static_cast<LibRenderer*>(g_renderer);
    display->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    static_cast<LibRenderer*>(g_renderer)->blur_pass->enabled = 0;
    static_cast<LibRenderer*>(g_renderer)->glow_pass->enabled = 0;
    LibRendererPass* render_pass = static_cast<LibRenderer*>(g_renderer)->blur_pass;

    if (render_pass != 0)
    {
        render_pass->enabled = 1;
    }

    render_pass = static_cast<LibRenderer*>(g_renderer)->glow_pass;

    if (render_pass != 0)
    {
        render_pass->enabled = 1;
    }

    reset_shape_test_matrix();

    if (saved == 0)
    {
        FieldLoaderStorage* state = new FieldLoaderStorage;
        resident_store_entry(directory, state, RESIDENT_ENTRY_LOADER_STORAGE);
    }

    FieldInputState* input = ::new (0) FieldInputState;
    context->input = input;
    context->input->clear(1);
    g_update_list->append_node(context->input, -1);
    ResidentContextRef* reference = ::new (0) ResidentContextRef;

    if (reference != 0)
    {
        reference->context = context;
        reference->settings_record = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));
    }

    g_field_context_ref = reference;
    context->archives = ::new (0) FieldArchiveList;
    g_update_list->append_node(context->archives, -1);
    context->loader_list = ::new (0) FieldResourceLoaderList;
    g_update_list->append_node(context->loader_list, -1);
    context->loader = ::new (0) FieldLoader;
    g_update_list->append_node(context->loader, -1);

    if (saved == 0)
    {
        context->camera = new FieldCamera;
    }
    else
    {
        context->camera = saved->camera;
    }

    g_update_list->append_node(context->camera, -1);
    FieldDisplayScript* script = ::new (0) FieldDisplayScript;
    context->script = script;

    if (saved != 0)
    {
        FieldScriptContext* destination = context->script;
        FieldScriptContext* source = &saved->script;
        *destination = *source;
        context->script->owner = 0;
    }

    g_update_list->append_node(context->script, -1);
    g_field_runtime->character_names = context->script;

    if (saved == 0)
    {
        context->item_panel = new FieldItemPanel;
    }
    else
    {
        context->item_panel = saved->item_panel;
    }

    g_update_list->append_node(context->item_panel, -1);

    if (saved == 0)
    {
        context->object_manager = new FieldObjectManager;
    }
    else
    {
        context->object_manager = saved->object_manager;
    }

    g_update_list->append_node(static_cast<FieldListObject*>(context->object_manager), -1);
    context->menu_camera = ::new (0) FieldMenuCamera;
    FieldMenuCamera* camera_controller = context->menu_camera;
    camera_controller->menu_locked = 0;
    camera_controller->button_delay = 10.0f;
    camera_controller->open_packet_offset = 0;
    camera_controller->close_packet_offset = 0;
    camera_controller->open_requested = 0;
    g_update_list->append_node(context->menu_camera, -1);

    if (saved == 0)
    {
        context->controllers = new FieldControllerList;
    }
    else
    {
        context->controllers = saved->controllers;
    }

    g_update_list->append_node(context->controllers, -1);

    if (saved == 0)
    {
        context->event_shapes = new FieldEventShapeList;
    }
    else
    {
        context->event_shapes = saved->event_shapes;
    }

    if (saved == 0)
    {
        context->loader_manager = new FieldLoaderManager;
    }
    else
    {
        context->loader_manager = saved->loader_manager;
    }

    g_update_list->append_node(context->loader_manager, -1);

    if (saved == 0)
    {
        context->sounds = new FieldSoundList;
    }
    else
    {
        context->sounds = saved->sounds;
    }

    g_update_list->append_node(context->sounds, -1);
    context->transform_list = ::new (0) FieldTransformList;
    static_cast<LibUpdateList*>(g_renderer)->append_node(context->transform_list, -1);
    context->release_rings = ::new (0) FieldReleaseRings;
    g_update_list->append_node(context->release_rings, -1);
    context->disc_notice = ::new (0) FieldDiscNotice;
    g_update_list->append_node(context->disc_notice, -1);

    if (saved == 0)
    {
        context->object_slots = new FieldObjectSlotOwner;
    }
    else
    {
        context->object_slots = saved->object_slots;
    }

    g_update_list->append_node(context->object_slots, -1);

    if (saved == 0)
    {
        previous_heap = resident_exchange_allocation_heap(context->field_heap);
        context->sound_banks = ::new (0) ResidentSoundBankSet;
        resident_exchange_allocation_heap(previous_heap);
    }
    else
    {
        context->sound_banks = saved->sound_banks;
    }

    context->script->refresh_field_character_state();
    s32 extra_budget = resident_sound_bank_set_get_pick_cost(context->sound_banks);

    if (extra_budget > 0)
    {
        resident_sound_bank_set_pick_variants(context->sound_banks, extra_budget + 300);
    }

    if (saved == 0)
    {
        context->effects = new FieldEffectList;
    }
    else
    {
        context->effects = saved->effects;
    }

    g_update_list->append_node(context->effects, -1);

    if (saved == 0)
    {
        context->status_panel = new FieldStatusPanel;
    }
    else
    {
        context->status_panel = saved->status_panel;
    }

    context->status_panel->request_rebuild();
    g_update_list->append_node(context->status_panel, -1);

    if (saved == 0)
    {
        context->occluders = new FieldOccluderList;
    }
    else
    {
        context->occluders = saved->occluders;
    }

    FieldVec4A initial;
    initial.x = 0.0f;
    initial.y = -320.0f;
    initial.z = 160.0f;
    context->camera->motion.current_position = initial;
    install_default_camera(context->camera);

    if (saved == 0)
    {
        context->player = new FieldPlayerActor;
        context->player->resource_key = 0;
        context->object_manager->append_node(context->player, LibUpdateList::DEFAULT_NODE_KIND);
    }
    else
    {
        context->player = static_cast<FieldPlayerActor*>(context->object_manager->find_object_by_id(0, FIELD_TYPE_PLAYER));
        create_object_scene(context->player);
    }

    if (saved == 0)
    {
        start_screen_transition(context->script, 0, 0x80000000, 0, 0, 0, 0, 30.0f, 0.0f, 0.0f);
        void* created = 0;

        s32 mode = checked->continue_selected;

        switch (static_cast<u8>(mode))
        {
        case 0:
        {
            FieldDiscChangeScreen* disc_screen = ::new (0) FieldDiscChangeScreen;

            FieldVec4A origin(0.0f, 0.0f, 0.0f, 0.0f);
            disc_screen->map_index = 0x57;
            disc_screen->start_position = origin;
            disc_screen->heading = 0;
            disc_screen->scene_value = 0;
            disc_screen->map_mode = 0;
            strcpy(disc_screen->camera_name, g_field_default_camera_name);
            disc_screen->after_movie = 1;
            disc_screen->disc_index = 0;
            static_cast<LibUpdateList*>(g_renderer)->append_node(disc_screen, -1);
            break;
        }
        case 1:
            open_field_menu(g_field_context_ref->context->menu_camera, 7, 2, 0.0f);
            break;
        case 2:
            created = start_field_transition(context->loader, 0, 1, 1);
            break;
        }

        if (created != 0)
        {
            static_cast<FieldContextResourceLoader*>(created)->load_options = LOAD_OPTION_START_AT_CAMERA;
        }
    }
    else
    {
        start_screen_transition(context->script, 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        FieldLoaderStorage* state = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(directory, RESIDENT_ENTRY_LOADER_STORAGE));

        switch (state->state)
        {
        case FIELD_START_AFTER_BATTLE_MOVED:
            state->state = FIELD_START_AFTER_BATTLE;
        case FIELD_START_AFTER_BATTLE:
        {
            FieldContextResourceLoader* loader = new FieldContextResourceLoader;

            if (loader->uses_current_heap)
            {
                if (loader->requests != 0)
                {
                    delete[] loader->requests;
                }

                loader->requests = new (0) FieldSceneResourceRequest[FIELD_RECORD_KIND_COUNT];
            }
            else
            {
                previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);

                if (loader->requests != 0)
                {
                    delete[] loader->requests;
                }

                loader->requests = new (0) FieldSceneResourceRequest[FIELD_RECORD_KIND_COUNT];
                resident_exchange_allocation_heap(previous_heap);
            }

            loader->request_capacity = FIELD_RECORD_KIND_COUNT;
            u8 kinds = 0;
            s32 command_count = state->command_count;

            for (s32 i = 0; i < command_count; i++)
            {
                FieldLoaderCommand* command = &state->commands[i];
                loader->append_loaded_resource(command->buffer_address, command->kind, command->option);

                switch (command->kind)
                {
                case FIELD_RECORD_MAP_FILE:
                    kinds |= 1;
                    break;
                case FIELD_RECORD_BASE_FILE:
                    kinds |= 2;
                    break;
                case FIELD_RECORD_PLAYER_FILE:
                    kinds |= 4;
                    break;
                }
            }

            const u32 present_kinds = kinds;
            s32 added = 0;

            if (!(present_kinds & 2) && (s32)resident_get_resource_size(g_resource_archive, g_field_resources[saved->resource_index].file_key) > DISC_SECTOR_SIZE)
            {
                loader->append_file_request(g_field_resources[saved->resource_index].file_key, FIELD_RECORD_BASE_FILE);
                added++;
            }

            if (!(present_kinds & 1))
            {
                FieldSceneResourceRequest* record = loader->append_file_request(g_field_resources[saved->resource_index].file_key + 1, FIELD_RECORD_MAP_FILE);
                added++;
                record->byte_capacity = round_up_to_sector(g_field_resources[saved->resource_index].byte_count);
            }

            if (!(present_kinds & 4))
            {
                loader->append_file_request(field_player_file_key(saved->resource_index, 0), FIELD_RECORD_PLAYER_FILE);
                added++;
            }

            loader->completion_callback = static_cast<FieldCallback*>(context->loader);
            loader->resource_index = saved->resource_index;
            loader->load_player_file = 1;

            if (added != 0)
            {
                static_cast<LibUpdateList&>(*context->loader_list).append_node(loader, -1);
                return;
            }

            loader->request_state = 1;
            loader->on_notify(0);
            loader->advance_requests();
            loader->finish_requests();
            break;
        }
        }
    }
}

/**
 * @brief Store clamped Fol and refresh its checksum when the saved record is valid.
 * @param record Checked resident record.
 * @param fol Fol value to store, limited to zero through 99,999,999.
 */
void field_set_checked_fol(LibSystemSettings* record, s32 fol)
{
    u16 checksum = record->checksum;
    const u8* end = reinterpret_cast<const u8*>(&record->checksum);
    const u8* data = &record->checksum_start;

    if (checksum == lib_compute_checksum(record->key, data, end - data))
    {
        fol = clamp_biased(fol, 99999999);
        record->encoded_fol = fol ^ LIB_RECORD_XOR_WORD;
        record->key = resident_next_random_word();
        end = reinterpret_cast<const u8*>(&record->checksum);
        data = &record->checksum_start;
        record->checksum = lib_compute_checksum(record->key, data, end - data);
    }
}

/**
 * @brief Clear the 32 temporary flags (script keys 0x5000 and up); every map load clears them too.
 */
void FieldRuntimeValues::clear_temporary_flags()
{
    memset(temporary_flags, 0, sizeof(temporary_flags));
}

/** @brief Disable display blending and restore the default alpha. */
FieldDisplayBlendNode::~FieldDisplayBlendNode()
{
    LibDisplay* state = g_display;
    state->blend_enabled = 0;
    state->blend_alpha = 0.5f;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 14.
 */
s32 FieldDisplayBlendNode::get_default_list_kind()
{
    return 14;
}

/** @brief Rebuild the display drawing commands. */
void FieldDisplayBlendNode::update()
{
    g_display->refresh_scaled_packets();
}

/**
 * @brief Append an already loaded resource when a request slot remains.
 * @param buffer_address Address of the resource buffer.
 * @param kind Resource kind stored in the request.
 * @param release_buffer Low bit selects whether to free the buffer on release.
 */
void FieldContextResourceLoader::append_loaded_resource(u32 buffer_address, u8 kind, u32 release_buffer)
{
    if (request_count < request_capacity)
    {
        requests[request_count].reset_request();
        FieldSceneResourceRequest* record = &requests[request_count];
        record->buffer_base = buffer_address;
        record->borrows_buffer = 1;
        requests[request_count].release_when_done = release_buffer;
        requests[request_count].is_loaded = 1;
        requests[request_count].slot_index = request_count;
        requests[request_count].kind = kind;
        request_count++;
    }
}

#include "overlays/lib/vector_inlines.h"
