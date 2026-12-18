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
#include "overlays/1067-00/field_loader_state.h"
#include "overlays/1067-00/field_runtime.h"
#include "clamp.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/packet.h"
#include "main/dma_queue.h"
#include "overlays/lib/model.h"
#include "ee.h"
#include "main/sound_set.h"
#include "overlays/1067-00/field_context.h"

/** Display interfaces retained by the field display/list manager. */
struct FieldDisplaySlot
{
    u8 unk00[0xAF];
    u8 unkaf;
};

struct FieldDisplayManagerState
{
    u8 unk00[0x4084];
    void* light_list;
    u8 unk4088[0x3DC];
    FieldDisplaySlot* unk4464;
    FieldDisplaySlot* unk4468;
};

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

/** Field variables, flags and character names retained in resource four. */
struct FieldRuntimeState
{
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Clear runtime values and restore the default character names. */
    FieldRuntimeState()
    {
        memset_guess(unk588, 0, sizeof(unk588));
        memset_guess(unkC588, 0, sizeof(unkC588));
        memset_guess(unk04, 0, sizeof(unk04));
        memset_guess(unkC688, 0, sizeof(unkC688));
        reinterpret_cast<FieldRuntimeValues*>(this)->field_clear_flags_5000();
        memset_guess(variables, 0, sizeof(variables));
        unkC7A0 = 0;
        unkC7E6 = 0;
        unkC7A4 = 0;
        unkC7E0 = 0x7FFF;
        unkC7E2 = 100;
        unkC7E4 = 100;
        memset_guess(character_names, 0, sizeof(character_names));
        strcpy_guess(character_names[0], g_field_default_name_fayt);
        strcpy_guess(character_names[1], g_field_default_name_sophia);
        strcpy_guess(character_names[2], g_field_default_name_maria);
        strcpy_guess(character_names[3], g_field_default_name_cliff);
        strcpy_guess(character_names[4], g_field_default_name_nel);
        strcpy_guess(character_names[5], g_field_default_name_albel);
        strcpy_guess(character_names[6], g_field_default_name_roger);
        strcpy_guess(character_names[7], g_field_default_name_peppita);
        strcpy_guess(character_names[8], g_field_default_name_adray);
        strcpy_guess(character_names[9], g_field_default_name_mirage);
        memset_guess(unkC7E8, 0, sizeof(unkC7E8));
        memset_guess(unkCF90, 0, sizeof(unkCF90));
        ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

        if (record != 0)
        {
            field_set_checked_fol(record, 0);
        }
    }

    u32 unk00;
    u8 unk04[0x180];
    u8 flags_5000[4];
    u32 variables[256];
    u8 unk588[0xC000];
    u8 unkC588[0x100];
    u8 unkC688[0x28];
    char character_names[10][24];
    u32 unkC7A0;
    u32 unkC7A4;
    u8 unkC7A8[8];
    FieldVec4B unkC7B0;
    FieldVec4B unkC7C0;
    FieldVec4B unkC7D0;
    s16 unkC7E0;
    s16 unkC7E2;
    s16 unkC7E4;
    u8 unkC7E6;
    u8 unkC7E7;
    u8 unkC7E8[0x7A8];
    u8 unkCF90[0xAC8];
    u8 unkDA58[0x88];
};

    extern u32 D_001B659C;

    extern u32 D_001B65A8;

    extern u32 D_001B65B4;

    extern ResidentHeap* D_001B6698;

    extern LibListObject* g_image_registry;

    extern u8 g_scheduler[];

    extern u8 D_36FA80[];

    extern u8 D_3E6880[];

    extern char g_field_default_camera_name[];

/** Prefix of either embedded motion state retained by the context owner. */
struct FieldContextMotion
{
    u8 unk00[8];
    FieldCameraMotionTrack* list;
};

/** Partial view of the context's FieldCamera and its embedded motion states. */
struct FieldContextOwner14
{
    u8 unk00[0x30];
    FieldContextMotion motion;
    u8 unk3c[0x214];
    FieldContextMotion other_motion;
    u8 unk25c[0xB0];
    FieldListObject* unk30c;
    FieldListObject* unk310;
};

/** Partial view of the FieldDiscNotice retained by the context. */
struct FieldContextOwner20
{
    u8 unk00[0x34];
    u8 unk34_0_3 : 4;
    u8 unk34_4 : 1;
    u8 unk34_5_7 : 3;
};

extern FieldTrackPool<FieldPooledHermiteVectorTrack>* g_vector_curve_track_pool;
extern FieldTrackPool<FieldPooledVectorTrack>* g_vector_track_pool;

extern u8 D_001B65B0;

extern u32 D_001B61B4;

extern LibShadowGround* g_floor_query;

extern u32 D_001B651C;

extern u32 D_001B6548;

extern u8 D_001B65A0;

extern FieldTrackPool<FieldPooledScalarTrack>* g_float_track_pool;

extern FieldTrackPool<FieldPooledHermiteTrack>* g_float_curve_track_pool;

extern FieldTrackPool<FieldPooledKeyFirstTrack>* g_float_quaternion_track_pool;

extern FieldTrackPool<FieldPooledWideKeyTrack>* g_quaternion_curve_track_pool;

extern FieldTrackPool<FieldPooledPackedTrack>* g_quaternion_track_pool;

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
        LibCameraContext* state = g_display;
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
void field_set_update_callback(ResidentContext* context, FieldClass150C10* callback)
{
    if (context->update_callback != 0)
    {
        context->update_callback->func_001FC370();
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
    TIMER0_MODE = 0x83;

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
            func_4D76C0(g_screen_text, 16, 16);
        }

        lib_begin_frame_packet();
        func_4D4BE0(g_renderer);
        g_update_list->update_nodes();
        context->update_count++;

        if (context->update_callback != 0)
        {
            context->update_callback->func_001FC020();
        }

        resident_drain_release_queues(g_resident_release_queues);
        resident_get_system();
        s32 overrun = 0;
        void* first_attachment = 0;
        void* second_attachment = 0;

        if (context->script != 0)
        {
            first_attachment = context->script->movie_player;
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
    func_00433AA0();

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
        func_00428B90(1);
        func_004288C0(1);
        D_001B6518 = 0;
        D_001B65B0 = 0;
        resident_sound_free_read_ahead(g_sound);
        static_cast<FieldContextOwner20*>(context->disc_notice)->unk34_4 = 1;

        if (context->battle_preloader != 0)
        {
            static_cast<FieldListObject*>(context->battle_preloader)->release();
        }

        lib_object_detach_owner(context->object_slots);
        context->object_slots->field_detach_object_slots();
        lib_object_detach_owner(context->item_panel);
        reinterpret_cast<FieldItemPanel*>(context->item_panel)->release_retained_objects();
        static_cast<FieldListObject*>(context->status_panel)->func_002D9730();
        lib_object_detach_owner(context->status_panel);
        reinterpret_cast<FieldSoundList*>(context->sounds)->stop_or_suspend_sounds();
        lib_object_detach_owner(context->sounds);
        lib_object_detach_owner(context->loader_manager);
        lib_object_detach_owner(context->camera);
        static_cast<FieldContextOwner14*>(context->camera)->motion.list->clear();
        static_cast<FieldContextOwner14*>(context->camera)->other_motion.list->clear();
        lib_object_detach_owner(context->effects);
        static_cast<FieldObjectManager*>(context->object_manager)->release_character_shadows();
        lib_object_detach_owner(&static_cast<FieldListObject&>(*static_cast<FieldObjectManager*>(context->object_manager)));
        lib_object_detach_owner(context->context_loaders);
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
            void* storage = reinterpret_cast<void*>(resident_find_entry(directory, 6));
            resident_remove_entry(directory, 6);
            FieldCharacterActor::operator delete(storage);
            storage = reinterpret_cast<void*>(resident_find_entry(directory, 4));
            resident_remove_entry(directory, 4);
            FieldCharacterActor::operator delete(storage);
            FieldSavedState* resource = reinterpret_cast<FieldSavedState*>(resident_find_entry(directory, 5));

            if (resource != 0)
            {
                resident_remove_entry(directory, 5);
                delete resource;
            }

            LibBufferOwner* buffers = reinterpret_cast<LibBufferOwner*>(resident_find_entry(directory, 7));

            if (buffers != 0)
            {
                resident_remove_entry(directory, 7);
                delete buffers;
            }

            func_0040AF80();
            lib_release_shared_font();
            func_003EF8A0();
            reinterpret_cast<FieldListLinks*>(context->object_manager)->field_release_objects(0);

            if (context->object_manager != 0)
            {
                static_cast<FieldObjectManager*>(context->object_manager)->release();
                context->object_manager = 0;
            }

            static_cast<FieldUpdateList&>(*context->context_loaders).release_nodes();
            field_release_context_object(context->context_loaders);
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
            delete static_cast<FieldEventShapeList*>(context->event_shapes);
            context->event_shapes = 0;
            field_release_context_object(context->object_slots);
            delete context->occluders;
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
            FieldContextOwner14* owner = static_cast<FieldContextOwner14*>(context->camera);
            field_release_context_object(owner->unk30c);
            field_release_context_object(owner->unk310);
            ((FieldMotionF0*)&owner->motion)->delete_eased_value();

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
        func_004DBEE0(g_packet_queue, 0);

        ResidentDmaQueue* dma_queue = g_vif1_dma_queue;

        for (; dma_queue->busy != 0;)
        {
        }

        D_001B61B4 = 0;
        g_floor_query = 0;
        D_001B651C = 0;
        D_001B654C = 0;
        D_001B6548 = 0;
        g_display_manager->current_display = 0;
        field_detach_release_context_object(context->release_rings);
        delete g_field_runtime;
        g_field_runtime = 0;
        field_scalar_track_pool_clear(g_float_track_pool);
        field_vector_track_pool_clear(g_vector_track_pool);
        field_quaternion_track_pool_clear(reinterpret_cast<FieldTrackPool<FieldPooledQuaternionTrack>*>(g_slerp_quaternion_track_pool));
        field_hermite_track_pool_clear(g_float_curve_track_pool);
        field_hermite_vector_track_pool_clear(g_vector_curve_track_pool);
        field_key_first_track_pool_clear(g_float_quaternion_track_pool);
        field_wide_key_track_pool_clear(g_quaternion_curve_track_pool);
        field_packed_track_pool_clear(g_quaternion_track_pool);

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
            func_003EF860();
            func_0040B1F0();
        }

        delete context->spare_heap;
        context->spare_heap = 0;
        resident_drain_release_queues(g_resident_release_queues);
        delete static_cast<ResidentHeap*>(context->resident_heap);
        context->resident_heap = 0;
        resident_exchange_allocation_heap(0);

        if (full_release)
        {
            lib_shutdown();
        }

        resident_drain_release_queues(g_resident_release_queues);

        if (full_release)
        {
            delete static_cast<ResidentHeap*>(context->field_heap);
            context->field_heap = 0;
            g_sound->unk0c = 0;
            resident_sound_stop_all(g_sound, 0);
        }

        ResidentCheckedRecord* resource =
            reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
        resource->unk25_4_5 = 0;
        g_program_running = 1;
        D_001B6510 = 0;
        D_001B65A0 = 0;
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

    unk40 = 0;

    load_kind = 1;

    reset_requests();
}

/**
 * @brief Initialize field objects, runtime resources and pending restore requests.
 * @param context Field context to initialize.
 */
void field_initialize_context(ResidentContext* context)
{
    func_004DBEE0(g_packet_queue, 0);
    g_program_running = 0;
    D_001B6434 = 0;
    context->state_flags.battle_starting = 0;
    context->state_flags.exit_pending = 0;
    context->state_flags.menu_open = 0;
    context->state_flags.time_step_hold_active = 0;
    context->exit_requested = 0;
    context->state_flags.menu_active = 0;
    context->is_suspended = 0;
    context->transition_active = 0;
    context->action_prompt_active = 0;
    context->unkde_5 = 0;
    context->skip_render = 0;
    context->exit_requested_by_button = 0;
    context->unkdf_0 = 1;
    context->action_prompt_disabled = 0;
    context->unkdf_1 = 0;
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
    context->scripted_battle.music = -1;
    context->battle_music = -1;
    context->battle_area = 0;
    g_frame_ticks = 1.0f;
    g_frame_seconds = 1.0f / 60.0f;
    field_scalar_track_pool_clear(g_float_track_pool);
    field_vector_track_pool_clear(g_vector_track_pool);
    field_quaternion_track_pool_clear(reinterpret_cast<FieldTrackPool<FieldPooledQuaternionTrack>*>(g_slerp_quaternion_track_pool));
    field_hermite_track_pool_clear(g_float_curve_track_pool);
    field_hermite_vector_track_pool_clear(g_vector_curve_track_pool);
    field_key_first_track_pool_clear(g_float_quaternion_track_pool);
    field_wide_key_track_pool_clear(g_quaternion_curve_track_pool);
    field_packed_track_pool_clear(g_quaternion_track_pool);
    D_001B65A8 = 0;
    D_001B65A0 = 0;
    D_001B659C = 0;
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

    func_00433AA0();
    resident_exchange_allocation_heap(0);
    resident_thread_set_running(g_scheduler, 1);
    void* directory = resident_get_entry_table(resident_get_system());
    FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(directory, 5));
    ResidentCheckedRecord* checked = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(directory, 1));

    if (saved == 0)
    {
        resident_input_reset_seconds(g_input_system);
        context->field_heap = ::new (0) ResidentHeap;
        resident_heap_create_memory(static_cast<ResidentHeap*>(context->field_heap), 0x40C00);
        void* previous_heap = resident_exchange_allocation_heap(context->field_heap);
        LibBufferOwner* buffers = ::new (0) LibBufferOwner;
        func_0040AFA0();
        resident_store_entry(directory, buffers, 7);
        LibCharacterRecord* output = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(directory, 2));
        LibCharacterEquipment* input = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(directory, 3));
        func_004076D0(&output[0], &input[0], 1);
        func_004076D0(&output[1], &input[1], 0);
        func_004076D0(&output[2], &input[2], 0);
        func_004076D0(&output[3], &input[3], 0);
        func_004076D0(&output[4], &input[4], 0);
        func_004076D0(&output[5], &input[5], 0);
        func_004076D0(&output[6], &input[6], 0);
        func_004076D0(&output[7], &input[7], 0);
        context->battle_heap = ::new (0) ResidentHeap;
        func_0040B250();
        func_00291B80();
        resident_exchange_allocation_heap(previous_heap);
    }
    else
    {
        context->field_heap = saved->context6c;
        context->battle_heap = saved->context74;
    }

    D_001B6698 = static_cast<ResidentHeap*>(context->field_heap);
    void* previous_heap = resident_exchange_allocation_heap(context->field_heap);
    LibClass178B10* temporary = ::new (0) LibClass178B10(768);
    g_image_registry = temporary;
    g_update_list->append_node(temporary, -1);
    resident_exchange_allocation_heap(previous_heap);

    if (saved == 0)
    {
        FieldRuntimeState* state = new FieldRuntimeState;
        resident_store_entry(directory, state, 4);
    }

    D_001B65B0 = 1;
    D_001B65B4 = 2;
    previous_heap = resident_exchange_allocation_heap(context->field_heap);
    context->resident_heap = ::new (0) ResidentHeap;
    resident_exchange_allocation_heap(previous_heap);
    resident_heap_create_memory(static_cast<ResidentHeap*>(context->resident_heap), 0x600000);
    resident_exchange_allocation_heap(context->resident_heap);
    s32 unused_space = D_3E6880 - D_36FA80;

    if (unused_space > 0x800)
    {
        context->spare_heap = ::new (0) ResidentHeap;
        resident_heap_set_range(context->spare_heap, reinterpret_cast<void*>(reinterpret_cast<u32>(D_36FA80) + 0x200), unused_space - 0x800);
    }

    field_scalar_track_pool_init(g_float_track_pool, 900);
    field_hermite_track_pool_init(g_float_curve_track_pool, 901);
    field_wide_key_track_pool_init(g_quaternion_curve_track_pool, 902);
    field_vector_track_pool_init(g_vector_track_pool, 2300);
    field_quaternion_track_pool_init(reinterpret_cast<FieldTrackPool<FieldPooledQuaternionTrack>*>(g_slerp_quaternion_track_pool), 2801);
    field_hermite_vector_track_pool_init(g_vector_curve_track_pool, 4702);
    field_key_first_track_pool_init(g_float_quaternion_track_pool, 3703);
    field_packed_track_pool_init(g_quaternion_track_pool, 2201);
    func_002B0D80(context, 0, 0x7F000000);
    D_001B6510 = 0;
    D_001B6518 = 0;
    FieldDisplayManagerState* display = static_cast<FieldDisplayManagerState*>(g_renderer);
    display->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    static_cast<FieldDisplayManagerState*>(g_renderer)->unk4464->unkaf = 0;
    static_cast<FieldDisplayManagerState*>(g_renderer)->unk4468->unkaf = 0;
    FieldDisplaySlot* slot = static_cast<FieldDisplayManagerState*>(g_renderer)->unk4464;

    if (slot != 0)
    {
        slot->unkaf = 1;
    }

    slot = static_cast<FieldDisplayManagerState*>(g_renderer)->unk4468;

    if (slot != 0)
    {
        slot->unkaf = 1;
    }

    func_0045F5E0();

    if (saved == 0)
    {
        FieldLoaderState* state = new FieldLoaderState;
        resident_store_entry(directory, state, 6);
    }

    FieldInputState* input = ::new (0) FieldInputState;
    context->input = reinterpret_cast<ResidentContextInput10*>(input);
    reinterpret_cast<FieldInputState*>(context->input)->clear(1);
    g_update_list->append_node(context->input, -1);
    ResidentContextRef* reference = ::new (0) ResidentContextRef;

    if (reference != 0)
    {
        reference->context = context;
        reference->settings_record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
    }

    g_field_context_ref = reference;
    context->archives = reinterpret_cast<FieldResourceList14*>(::new (0) FieldArchiveList);
    g_update_list->append_node(context->archives, -1);
    context->loader_list = ::new (0) FieldResourceLoaderList;
    g_update_list->append_node(context->loader_list, -1);
    context->loader = reinterpret_cast<ResidentContextLoader*>(::new (0) FieldLoader);
    g_update_list->append_node(context->loader, -1);

    if (saved == 0)
    {
        context->camera = new FieldCamera;
    }
    else
    {
        context->camera = saved->context14;
    }

    g_update_list->append_node(context->camera, -1);
    FieldDisplayScript* script = ::new (0) FieldDisplayScript;
    context->script = reinterpret_cast<ResidentContextScript*>(script);

    if (saved != 0)
    {
        FieldScriptContext* destination = reinterpret_cast<FieldScriptContext*>(context->script);
        FieldScriptContext* source = &saved->script;
        *destination = *source;
        reinterpret_cast<FieldScriptContext*>(context->script)->owner = 0;
    }

    g_update_list->append_node(context->script, -1);
    g_field_runtime->character_names = static_cast<FieldCharacterNames*>(reinterpret_cast<FieldDisplayScript*>(context->script));

    if (saved == 0)
    {
        context->item_panel = reinterpret_cast<ResidentContextItemPanel*>(new FieldItemPanel);
    }
    else
    {
        context->item_panel = saved->context64;
    }

    g_update_list->append_node(context->item_panel, -1);

    if (saved == 0)
    {
        context->object_manager = new FieldObjectManager;
    }
    else
    {
        context->object_manager = saved->context04;
    }

    g_update_list->append_node(static_cast<FieldListObject*>(static_cast<FieldObjectManager*>(context->object_manager)), -1);
    context->menu_camera = reinterpret_cast<ResidentContextMenuCamera*>(::new (0) FieldMenuCamera);
    FieldMenuCamera* camera_controller = reinterpret_cast<FieldMenuCamera*>(context->menu_camera);
    camera_controller->unk51_0 = 0;
    camera_controller->unk20 = 10.0f;
    camera_controller->unk34 = 0;
    camera_controller->unk3c = 0;
    camera_controller->unk51_2 = 0;
    g_update_list->append_node(context->menu_camera, -1);

    if (saved == 0)
    {
        context->context_loaders = new FieldContextLoaderList;
    }
    else
    {
        context->context_loaders = saved->context4c;
    }

    g_update_list->append_node(context->context_loaders, -1);

    if (saved == 0)
    {
        context->event_shapes = new FieldEventShapeList;
    }
    else
    {
        context->event_shapes = saved->context3c;
    }

    if (saved == 0)
    {
        context->loader_manager = new FieldLoaderManager;
    }
    else
    {
        context->loader_manager = saved->context34;
    }

    g_update_list->append_node(context->loader_manager, -1);

    if (saved == 0)
    {
        context->sounds = reinterpret_cast<ResidentContextSounds*>(new FieldSoundList);
    }
    else
    {
        context->sounds = static_cast<ResidentContextSounds*>(saved->context58);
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
        context->sound_banks = saved->context24;
    }

    reinterpret_cast<FieldDisplayScript*>(context->script)->refresh_field_character_state();
    s32 extra_budget = resident_sound_bank_set_get_pick_cost(static_cast<ResidentSoundBankSet*>(context->sound_banks));

    if (extra_budget > 0)
    {
        resident_sound_bank_set_pick_variants(static_cast<ResidentSoundBankSet*>(context->sound_banks), extra_budget + 300);
    }

    if (saved == 0)
    {
        context->effects = new FieldEffectList;
    }
    else
    {
        context->effects = saved->context54;
    }

    g_update_list->append_node(context->effects, -1);

    if (saved == 0)
    {
        context->status_panel = new FieldStatusPanel;
    }
    else
    {
        context->status_panel = saved->context28;
    }

    static_cast<FieldState2D9F80*>(context->status_panel)->func_002D9F80();
    g_update_list->append_node(context->status_panel, -1);

    if (saved == 0)
    {
        context->occluders = new FieldOccluderList;
    }
    else
    {
        context->occluders = saved->context68;
    }

    FieldVec4A initial;
    initial.x = 0.0f;
    initial.y = -320.0f;
    initial.z = 160.0f;
    static_cast<FieldCamera*>(context->camera)->unk30.unk10 = initial;
    func_002263B0(static_cast<FieldCamera*>(context->camera));

    if (saved == 0)
    {
        context->player = new FieldPlayerActor;
        static_cast<FieldPlayerActor*>(context->player)->resource_key = 0;
        static_cast<LibUpdateList*>(static_cast<FieldObjectManager*>(context->object_manager))->append_node(context->player, -1);
    }
    else
    {
        context->player = static_cast<FieldObjectManager*>(context->object_manager)->find_object_by_id(0, 0x10);
        func_00204DC0(context->player);
    }

    if (saved == 0)
    {
        func_0020F230(reinterpret_cast<FieldDisplayScript*>(context->script), 0, 0x80000000, 0, 0, 0, 0, 30.0f, 0.0f, 0.0f);
        void* created = 0;

        s32 mode = checked->unk25_4_5;

        switch (static_cast<u8>(mode))
        {
        case 0:
        {
            FieldMarkerOverlay* camera = ::new (0) FieldMarkerOverlay;

            FieldVec4A origin(0.0f, 0.0f, 0.0f, 0.0f);
            camera->unk9c0 = 0x57;
            camera->unk9d0 = origin;
            camera->unk9e0 = 0;
            camera->unk9e4 = 0;
            camera->unk9e8 = 0;
            strcpy_guess(camera->name, g_field_default_camera_name);
            camera->unk9fd_0 = 1;
            camera->unk9ca = 0;
            static_cast<LibUpdateList*>(g_renderer)->append_node(camera, -1);
            break;
        }
        case 1:
            func_00254230(g_field_context_ref->context->menu_camera, 7, 2, 0.0f);
            break;
        case 2:
            created = start_field_transition(context->loader, 0, 1, 1);
            break;
        }

        if (created != 0)
        {
            static_cast<ResidentContextMenuCamera*>(created)->unk40 = 0x4000;
        }
    }
    else
    {
        func_0020F230(reinterpret_cast<FieldDisplayScript*>(context->script), 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        FieldLoaderState* state = reinterpret_cast<FieldLoaderState*>(resident_find_entry(directory, 6));

        switch (state->state)
        {
        case 3:
            state->state = 2;
        case 2:
        {
            FieldContextResourceLoader* loader = new FieldContextResourceLoader;

            if (loader->unk30_0)
            {
                if (loader->requests != 0)
                {
                    delete[] loader->requests;
                }

                loader->requests = new (0) FieldSceneResourceRequest[3];
            }
            else
            {
                previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);

                if (loader->requests != 0)
                {
                    delete[] loader->requests;
                }

                loader->requests = new (0) FieldSceneResourceRequest[3];
                resident_exchange_allocation_heap(previous_heap);
            }

            loader->request_capacity = 3;
            u8 kinds = 0;
            s32 command_count = state->command_count;

            for (s32 i = 0; i < command_count; i++)
            {
                FieldLoaderCommand* command = &state->commands[i];
                loader->field_append_loaded_resource(command->buffer_address, command->kind, command->option & 1);

                switch (command->kind)
                {
                case 1:
                    kinds |= 1;
                    break;
                case 0:
                    kinds |= 2;
                    break;
                case 2:
                    kinds |= 4;
                    break;
                }
            }

            const u32 present_kinds = kinds;
            s32 added = 0;

            if (!(present_kinds & 2) && (s32)resident_get_resource_size(g_resource_archive, D_303CB0[saved->resource_index].file_key) > 0x800)
            {
                loader->field_append_file_request(D_303CB0[saved->resource_index].file_key, 0);
                added++;
            }

            if (!(present_kinds & 1))
            {
                FieldSceneResourceRequest* record = loader->field_append_file_request(D_303CB0[saved->resource_index].file_key + 1, 1);
                added++;
                record->byte_capacity = (D_303CB0[saved->resource_index].byte_count + 0x7FF) & ~0x7FF;
            }

            if (!(present_kinds & 4))
            {
                loader->field_append_file_request(func_002D4B30(saved->resource_index, 0), 2);
                added++;
            }

            loader->completion_callback = static_cast<FieldCallback*>(reinterpret_cast<FieldLoader*>(context->loader));
            loader->resource_index = saved->resource_index;
            loader->load_auxiliary = 1;

            if (added != 0)
            {
                static_cast<LibUpdateList&>(*static_cast<FieldResourceLoaderList*>(context->loader_list)).append_node(loader, -1);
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
void field_set_checked_fol(ResidentCheckedRecord* record, s32 fol)
{
    u16 checksum = record->checksum;
    const u8* end = reinterpret_cast<const u8*>(&record->checksum);
    const u8* data = record->unk26;

    if (checksum == lib_compute_checksum(record->checksum_seed, data, end - data))
    {
        fol += 40597;
        fol = clamp(fol, 40597, 100040596);
        fol -= 40597;
        record->encoded_fol = fol ^ 0x7CE3C7F7;
        record->checksum_seed = resident_next_random_word();
        end = reinterpret_cast<const u8*>(&record->checksum);
        data = record->unk26;
        record->checksum = lib_compute_checksum(record->checksum_seed, data, end - data);
    }
}

/**
 * @brief Clear the 32 runtime flags addressed by script keys starting at 0x5000.
 */
void FieldRuntimeValues::field_clear_flags_5000()
{
    memset_guess(flags_5000, 0, sizeof(flags_5000));
}

/** @brief Disable display blending and restore the default alpha. */
FieldDisplayBlendNode::~FieldDisplayBlendNode()
{
    LibCameraContext* state = g_display;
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
void FieldContextResourceLoader::field_append_loaded_resource(u32 buffer_address, u8 kind, u32 release_buffer)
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
