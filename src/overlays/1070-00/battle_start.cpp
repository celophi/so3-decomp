#include "include_asm.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/heap.h"
#include "main/resource_queue.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "angle.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_battle_switcher_cpp_name[];
extern const char g_bfrd_format[];
extern const char g_read_battle_data_format[];
extern const char g_battle_cross_fade_h_name[];

#define FIELD_BATTLE_HEAP_SIZE 0x100000

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldBattleStart::get_default_list_kind()
{
    return 9;
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldBattleStart::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Add up the sizes of the battle program and its common file, in whole disc sectors.
 * @return Size in bytes.
 */
u32 battle_program_size()
{
    return ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_PROGRAM) + 0x7FF) & ~0x7FF)
        + ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_COMMON) + 0x7FF) & ~0x7FF);
}

/**
 * @brief Read a resource's size rounded up to a 2,048-byte boundary.
 * @param key Resource key.
 * @return Aligned size.
 */
static inline u32 aligned_resource_size(s32 key)
{
    return (resident_get_resource_size(g_resource_archive, key) + 0x7FF) & ~0x7FF;
}

/**
 * @brief Round an address up to 16 bytes.
 * @param address Address.
 * @return Aligned address.
 */
static inline u32 align16(void* address)
{
    return (reinterpret_cast<u32>(address) + 0xF) & ~0xF;
}

/**
 * @brief Read the resident resource queue.
 * @return Resource queue.
 */
static inline ResidentResourceQueue* resource_queue()
{
    return g_resource_queue;
}

/**
 * @brief Sum the aligned sizes of the two battle program resources.
 * @return Combined aligned size.
 */
static inline u32 battle_resource_size()
{
    return ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_PROGRAM) + 0x7FF) & ~0x7FF) +
           ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_COMMON) + 0x7FF) & ~0x7FF);
}

/**
 * @brief Set the warp's style; style 1 also runs the expanding rings, creating them when the warp has none.
 * @param transition Screen warp.
 * @param mode Style to set.
 */
static inline void set_transition_mode(LibScreenWarp* transition, u8 mode)
{
    transition->style = mode;

    if (transition->style == 1 && !transition->held)
    {
        LibExpandingRings* rings = new (175, g_battle_cross_fade_h_name) LibExpandingRings;

        if (rings)
        {
            transition->held = rings;
        }
    }
}

/**
 * @brief Set how far the warp and its rings advance each frame.
 * @param transition Screen transition.
 * @param step Frame ticks.
 */
static inline void set_transition_step(LibScreenWarp* transition, float step)
{
    transition->frame_step = step;

    if (transition->held)
    {
        static_cast<LibExpandingRings*>(transition->held)->frame_step = step;
    }
}

/**
 * @brief Clear the retained commands and positions and the battle setup.
 * @param storage Resident entry 6.
 */
static inline void reset_storage(FieldLoaderStorage* storage)
{
    memset(storage->commands, 0, sizeof(storage->commands));
    memset(storage->positions, 0, sizeof(storage->positions));
    storage->position_count = 0;
    storage->command_count = 0;
    storage->battle_result = 0;
    storage->battle_setup.reset();
}

/**
 * @brief Report whether the preloaded battle is a tutorial.
 * @param preloader Battle preloader.
 * @return True when it has a tutorial id.
 */
static inline bool has_tutorial(const FieldBattleResourcePreloader* preloader)
{
    if (preloader->tutorial_id < 0)
    {
        return false;
    }

    return true;
}

/**
 * @brief Convert the script's outfit options for LibBattleSetup::prepare.
 * @return LibBattleSetup::OutfitFlag bits.
 */
static inline u8 outfit_flags()
{
    u32 options = g_field_context_ref->context->battle_options;
    u32 bits = 0;
    bits |= (options & BATTLE_OPTION_FAYT_HOLIDAY) ? LibBattleSetup::OUTFIT_FAYT_HOLIDAY : 0;
    bits |= (options & BATTLE_OPTION_FAYT_SIMULATOR) ? LibBattleSetup::OUTFIT_FAYT_SIMULATOR : 0;
    bits |= (options & BATTLE_OPTION_SOPHIA_SIMULATOR) ? LibBattleSetup::OUTFIT_SOPHIA_SIMULATOR : 0;
    bits |= (options & BATTLE_OPTION_FAYT_HOLIDAY_UNUSED) ? LibBattleSetup::OUTFIT_FAYT_HOLIDAY_UNUSED : 0;
    bits |= (options & BATTLE_OPTION_SOPHIA_HOLIDAY) ? LibBattleSetup::OUTFIT_SOPHIA_HOLIDAY : 0;
    return bits;
}

/**
 * @brief Read the checked counter at offset 0x30 of the system settings.
 * @param settings System settings.
 * @return The counter, or zero when the checksum is wrong.
 */
static inline u32 checked_counter(LibSystemSettings* settings)
{
    u16 checksum = settings->checksum;

    if (checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->encoded_encounters ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Store the checked counter, limited to 0 through 9999, when the checksum is valid, and reseal it.
 * @param settings System settings.
 * @param value Counter to store.
 */
static inline void set_checked_counter(LibSystemSettings* settings, s32 value)
{
    u16 checksum = settings->checksum;

    if (checksum == lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        value = clamp_biased(value, 9999);
        settings->encoded_encounters = value ^ LIB_RECORD_XOR_WORD;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
    }
}

/**
 * @brief Read the request's flag at bit 1 of offset 0x16.
 * @param request Preload request.
 * @return The flag.
 */
static inline u8 owns_buffer(const FieldPreloadRequest& request)
{
    return request.release_when_done;
}

/**
 * @brief Read the debug option bits of the current field context.
 * @param reference Holder of the field context.
 * @return Debug option bits, also while they are locked.
 */
static inline u32 context_debug_options(const ResidentContextRef* reference)
{
    return reference->context->debug_state->options;
}

/** @brief Start the battle: set up the transition, load the battle program, put the field away and hand over. */
void FieldBattleStart::update()
{
    void* directory = resident_get_entry_table(resident_get_system());
    FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(directory, 5));

    if (!buffers_created)
    {
        FieldBattleResourcePreloader* preloader = g_field_context_ref->context->battle_preloader;
        void* block = lib_allocate_highest(FIELD_BATTLE_HEAP_SIZE, 0x80);

        if (!block && preloader)
        {
            do
            {
                if (!preloader->free_last_request_buffer())
                {
                    break;
                }

                block = lib_allocate_highest(FIELD_BATTLE_HEAP_SIZE, 0x80);
            } while (!block);
        }

        if (!block)
        {
            block = lib_allocate_highest(FIELD_BATTLE_HEAP_SIZE, 0x80);

            if (!block && step >= 4)
            {
                debug_report_error(171, g_battle_switcher_cpp_name, 0xA0AE, 0, 0, 0, 0);
            }
        }

        if (block)
        {
            saved->battle_heap_block = reinterpret_cast<u32>(block);
            ResidentHeap* heap = g_field_context_ref->context->battle_heap;
            heap->set_range(reinterpret_cast<void*>(align16(static_cast<u8*>(block) + 0x20) - 0x20), FIELD_BATTLE_HEAP_SIZE);
            resident_exchange_allocation_heap(heap);
            transition = new (185, g_battle_switcher_cpp_name) LibScreenWarp;
            transition->unk9c = new (186, g_battle_switcher_cpp_name) u8[transition->unk100 * transition->unkfc + 0x80];

            if (preloader && (preloader->current_request >= 4 || preloader->request_state == FIELD_REQUEST_COMPLETE))
            {
                set_transition_mode(transition, 0);
            }
            else
            {
                set_transition_mode(transition, 1);
            }

            static_cast<LibRenderer*>(g_renderer)->append_node(transition, -1);
            buffers_created = true;
        }
    }

    if (resources_missing)
    {
        u32 size = battle_resource_size();
        resource_buffer = lib_memalign(0x40, size);

        if (resource_buffer)
        {
            resident_queue_resource_request(g_resource_queue, FIELD_BATTLE_RESOURCE_PROGRAM, resource_buffer, 0x80000001, 0x34BC1, &receiver, size, 0, 1);
            resources_missing = false;
            return;
        }
    }

    if (resource_buffer)
    {
        if (!resident_find_resource_request(resource_queue(), FIELD_BATTLE_RESOURCE_PROGRAM, reinterpret_cast<u32>(resource_buffer), 0x80000001,
                                            battle_resource_size(), 0))
        {
            receiver.on_notify(0);
        }
    }

    if (transition)
    {
        if (transition->unkf8 == 1)
        {
            g_field_context_ref->context->skip_render = 1;
        }

        set_transition_step(transition, g_frame_ticks);
    }

    ResidentContext* context = g_field_context_ref->context;
    FieldLoaderManager* manager = context->loader_manager;
    ResidentScriptedBattle* info = &context->scripted_battle;

    switch (step)
    {
    case 1:
    {
        release_link_shapes(1);
        release_link_colliders(1);
        resident_sound_free_read_ahead(g_sound);
        g_field_context_ref->context->sounds->stop_or_suspend_sounds();
        g_field_context_ref->context->script->destroy_attachments();
        g_field_context_ref->context->script->stop_voices(-1, 1);
        g_field_context_ref->context->object_manager->release_character_reflections();
        g_field_context_ref->context->effects->release_objects();
        field_controllers_release_resources(g_field_context_ref->context->controllers);
        FieldCamera* field_camera = g_field_context_ref->context->camera;

        if (field_camera->depth_of_field)
        {
            lib_object_detach_owner(field_camera->depth_of_field);
            field_camera->depth_of_field->destroy();
            field_camera->depth_of_field = 0;
        }

        FieldSharedCameraImage* held = g_shared_camera_image;

        if (held)
        {
            held->release_held_object();
            held->users = 0;
        }

        g_field_context_ref->context->object_manager->queue_object_releases(0);
        FieldChangeRequest* change = new FieldChangeRequest(-1, (info->resource_index != -1 ? 2 : 0) | 1);

        if (!change)
        {
            debug_report_error(253, g_battle_switcher_cpp_name, 0xA0EF, 0, 0, 0, 0);
            return;
        }

        g_update_list->append_node(change, -1);
        change->done_callback = this;
        step++;
        step++;
        break;
    }
    case 3:
        if (context->sounds->any_sound_playing())
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->sound_banks))
        {
            return;
        }

        if (rings_pending(g_field_context_ref->context->release_rings))
        {
            return;
        }

        release_resource_buffers(g_field_context_ref->context->loader, 0, 0);

        if (info->resource_index != -1)
        {
            g_field_context_ref->context->debug_state->warnings.release_nodes();
            g_field_context_ref->context->sounds->release_nodes();
            g_field_context_ref->context->effects->release_nodes();
            g_field_context_ref->context->event_shapes->release_nodes();
            g_field_context_ref->context->controllers->release_nodes();
            g_field_context_ref->context->occluders->release_nodes();
            saved->list4.release_nodes();
            g_field_context_ref->context->object_slots->clear_object_slots();
            g_field_context_ref->context->object_manager->list_head()->release_objects(1);
        }
        else
        {
            manager->release_all_requests();
            g_field_context_ref->context->occluders->release_occluders();
            g_field_context_ref->context->event_shapes->release_outlines();
            saved->take_object_lists();
        }

        {
            static_cast<LibRenderer*>(g_renderer)->blur_pass->enabled = 0;
            static_cast<LibRenderer*>(g_renderer)->glow_pass->enabled = 0;
            LibRendererExtra* extra = static_cast<LibRenderer*>(g_renderer)->extra;
            extra->enabled = 0;
            extra->display = 0;
            g_renderer_extra_enabled = 0;
        }

        step++;
        break;
    default:
        step++;
        break;
    }

    if (step > 10 && field_released && receiver.done)
    {
        FieldCamera* camera = g_field_context_ref->context->camera;
        FieldLoaderStorage* storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(directory, 6));
        reset_storage(storage);
        storage->transition = transition;
        FieldBattleResourcePreloader* preloader = g_field_context_ref->context->battle_preloader;
        u32 buffer = reinterpret_cast<u32>(lib_allocate_highest(aligned_resource_size(FIELD_BATTLE_RESOURCE_COMMON), 0));
        u32 source = reinterpret_cast<u32>(resource_buffer);
        source = source ? source : preloader->requests->buffer_base;
        u32 data = source + aligned_resource_size(FIELD_BATTLE_RESOURCE_PROGRAM);
        memcpy(reinterpret_cast<void*>(buffer), reinterpret_cast<const void*>(data), aligned_resource_size(FIELD_BATTLE_RESOURCE_COMMON));
        LibBattleSetup* setup = &storage->battle_setup;
        setup->reset();

        if (preloader && has_tutorial(preloader))
        {
            setup->buffer->tutorial_id = preloader->tutorial_id;
        }

        setup->prepare(id, formation, area, outfit_flags());
        setup->set_music(g_field_context_ref->context->battle_music);
        u32 options = flags >> 8;

        if (context_debug_options(g_field_context_ref) & 0x8000000)
        {
            options |= 0x80000000;
        }

        setup->buffer->unk0DC = options;
        setup->buffer->unk66E = flags;
        setup->set_file_buffer(0, buffer, 1);

        if (preloader)
        {
            for (s32 i = 1; i < preloader->request_count; i++)
            {
                setup->set_file_buffer(i, preloader->requests[i].buffer_base, owns_buffer(preloader->requests[i]));

                FieldPreloadRequest* request = &preloader->requests[i];

                if (request->buffer_base)
                {
                    printf(g_bfrd_format, i, request->buffer_base);
                }
            }

            for (s32 i = 0; i < preloader->request_count; i++)
            {
                preloader->requests[i].release_when_done = false;
            }

            printf(g_read_battle_data_format, preloader->selected_area(), preloader->selected_id(), preloader->selected_formation());
        }

        s32 index = g_field_context_ref->context->loader->map_index;

        if (info->resource_index != -1)
        {
            saved->resource_index = info->resource_index;
            FieldActor* player = g_field_context_ref->context->player;
            player->set_position(reinterpret_cast<const FieldVec4A*>(&info->player_x));
            player->set_heading(TWO_PI * info->player_degrees / 360.0f, 0.0f);
            FieldCameraMotion* motion = &camera->motion;
            motion->set_yaw(TWO_PI * info->camera_degrees / 360.0f, 0.0f);
            camera->view_direction_set = 0;
            index = info->resource_index;
            saved->script.event_active = 0;
            saved->battle_music = -1;
            storage->state = 3;
        }
        else
        {
            storage->state = 2;
        }

        saved->battle_flags = flags;
        saved->battle_options = g_field_context_ref->context->battle_options;
        FieldVec4A position(0.0f, 0.0f, 0.0f, 0.0f);

        if ((s32)resident_get_resource_size(g_resource_archive, g_field_resources[index].file_key) > 0x800)
        {
            position.x = g_field_resources[index].file_key;
            position.y = aligned_resource_size(g_field_resources[index].file_key);
            position.z = 0.0f;
            storage->add_position(position);
        }

        position.x = g_field_resources[index].file_key + 1;
        position.y = (g_field_resources[index].byte_count + 0x7FF) & ~0x7FF;
        position.z = 1.0f;
        storage->add_position(position);
        position.x = field_auxiliary_file_key(index, 0);
        position.y = aligned_resource_size(field_auxiliary_file_key(index, 0));
        position.z = 2.0f;
        storage->add_position(position);
        g_field_context_ref->context->battle_program = reinterpret_cast<void*>(source);

        if (!preloader || preloader->tutorial_id < 0)
        {
            LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
            set_checked_counter(settings, checked_counter(settings) + 1);
        }

        if (preloader)
        {
            if (id == preloader->selected_id() && area == preloader->selected_area() && preloader->requests)
            {
                delete[] preloader->requests;
                preloader->requests = 0;
                preloader->requests = 0;
            }

            preloader->release();
        }

        g_field_context_ref->context->battle_preloader = 0;
        g_update_list->append_node(new (427, g_battle_switcher_cpp_name) FieldShutdownSequence, -1);
        lib_object_detach_owner(this);
        release();
        FlushCache(0);
    }
}

/**
 * @brief Record the completion.
 * @param arg Unused.
 */
void FieldCalledFlagCallback::on_notify(void* arg)
{
    done = 1;
}

/**
 * @brief Note that the field change has put the field away.
 * @param arg Unused.
 */
void FieldBattleStart::on_notify(void* arg)
{
    field_released = 1;
}

/** @brief Destroy the battle start. */
FieldBattleStart::~FieldBattleStart()
{
}

/**
 * @brief Stop the field music unless it is already the battle's track or the flags keep it.
 * @param track Battle music track.
 * @param flags Battle flags.
 */
static inline void fade_field_music(s16 track, u32 flags)
{
    FieldSoundList* music = g_field_context_ref->context->sounds;

    if (music->music != -1 && track != music->music && !(flags & BATTLE_FLAG_KEEP_MUSIC))
    {
        switch_music_track(music, -1, 180, 0);
    }
}

/**
 * @brief Set up a battle start: reset the field's effects, pick the battle resources and fade the field music.
 * @param position Unused.
 * @param id Battle id.
 * @param formation Enemy formation.
 * @param area Battle area.
 * @param flags Battle flags (BATTLE_FLAG_KEEP_MUSIC, BATTLE_FLAG_KEEP_SETUP); bits 8 and up go to the battle as its
 *        options.
 */
FieldBattleStart::FieldBattleStart(const LibVector4* position, s32 id, u8 formation, s32 area, u32 flags)
{
    receiver.done = false;
    s32 variable = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4))->variables[24];

    if (variable)
    {
        flags &= ~3;

        switch (variable)
        {
        case 1:
            break;
        case 2:
            flags |= 1;
            break;
        case 3:
            flags |= 2;
            break;
        case 4:
            flags |= 3;
            break;
        }
    }

    this->id = id;
    this->formation = formation;
    this->area = area;
    this->flags = flags;
    unk39_0 = false;
    field_released = false;
    resources_missing = false;
    buffers_created = false;
    transition = 0;
    resource_buffer = 0;
    step = 0;

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 5)
    {
        context->wait_skip_count = 5;
    }

    g_field_context_ref->context->state_flags.battle_starting = 1;
    ResidentScriptedBattle* info = &g_field_context_ref->context->scripted_battle;

    if (info->resource_index != -1)
    {
        g_field_context_ref->context->script->load_script(0, 0);
    }

    s32 i;
    FieldDisplayScript* field = g_field_context_ref->context->script;

    for (i = 0; i < 8; i++)
    {
        if (field->effects.objects[i])
        {
            field->effects.objects[i]->release();
            field->effects.objects[i] = 0;
        }
    }

    if (field->texture_transition)
    {
        field->texture_transition->destroy();
        field->texture_transition = 0;
    }

    FieldSavedState* saved = new FieldSavedState;

    if (!saved)
    {
        debug_report_error(84, g_battle_switcher_cpp_name, 0xA052, 0, 0, 0, 0);
        return;
    }

    saved->battle_heap = g_field_context_ref->context->battle_heap;
    FieldBattleResourcePreloader* preloader = g_field_context_ref->context->battle_preloader;

    if (!preloader)
    {
        resources_missing = true;
    }
    else
    {
        preloader->select_battle(id, area, formation, preloader->tutorial_id, preloader->include_music);

        if (preloader->current_request > 0 && !preloader->requests->buffer_address())
        {
            resources_missing = true;
        }
        else
        {
            receiver.done = true;
        }
    }

    move_level(g_field_context_ref->context->sounds, 100.0f, 10.0f);
    s16 track = g_field_context_ref->context->battle_music == -1 ? 0x37 : g_field_context_ref->context->battle_music;
    FieldSoundList* music = g_field_context_ref->context->sounds;

    switch (info->music)
    {
    case -2:
        fade_field_music(track, flags);
        music->previous_music = -1;
        break;
    case -1:
        if (music->music >= 0)
        {
            resident_sound_flush_command_18(g_sound);
        }

        music->pending_music = music->music;
        fade_field_music(track, flags);
        break;
    default:
        music->previous_music = info->music;
        fade_field_music(track, flags);
        break;
    }
}
