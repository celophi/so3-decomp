#include "overlays/1067-00/BattleSwitcher.h"
#include "overlays/1067-00/ReadBattleData.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/FldScenario.h"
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
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/HeroCharacter.h"
#include "overlays/1067-00/MapManager.h"
#include "overlays/1067-00/BlockEffect.h"
#include "overlays/1067-00/player_file.h"
#include "overlays/1067-00/occluder_manager.h"

#define FIELD_BATTLE_HEAP_SIZE 0x100000
#define MUSIC_WAIT_STEP_LIMIT 240

/** FieldBattleStart::step values with work of their own; the hand-over comes after the last one. */
enum FieldBattleStartStep
{
    BATTLE_START_CLEAR_FIELD = 1,
    BATTLE_START_PUT_FIELD_AWAY = 3,
    BATTLE_START_LAST_WAIT = 10
};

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
 * @brief Read a resource's size in whole disc sectors.
 * @param key Resource key.
 * @return Rounded size in bytes.
 */
static inline u32 aligned_resource_size(s32 key)
{
    return round_up_to_sector(resident_get_resource_size(g_resource_archive, key));
}

/**
 * @brief Add up the sizes of the battle program and its common file, in whole disc sectors.
 * @return Size in bytes.
 */
static inline u32 battle_resource_size()
{
    u32 program_size = aligned_resource_size(FIELD_BATTLE_RESOURCE_PROGRAM);
    u32 common_size = aligned_resource_size(FIELD_BATTLE_RESOURCE_COMMON);
    return program_size + common_size;
}

/**
 * @brief Get the size of the buffer that takes the battle program and its common file.
 * @return Size in bytes.
 */
u32 battle_program_size()
{
    return battle_resource_size();
}

/**
 * @brief Place a heap block in memory, so that what follows its header starts on 16 bytes.
 * @param memory Memory for the block.
 * @return Address of the block's header.
 */
static inline void* align_heap_block(void* memory)
{
    u32 contents = reinterpret_cast<u32>(memory) + RESIDENT_HEAP_HEADER_SIZE;
    return reinterpret_cast<void*>(((contents + 0xF) & ~0xF) - RESIDENT_HEAP_HEADER_SIZE);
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
 * @brief Set the warp's style, and create the expanding rings when that style needs them.
 * @param transition Screen warp.
 * @param style Style to set.
 */
static inline void set_transition_style(LibScreenWarp* transition, u8 style)
{
    transition->style = style;

    if (transition->style == SCREEN_WARP_RINGS && !transition->held)
    {
        LibExpandingRings* rings = new (0) LibExpandingRings;

        if (rings)
        {
            transition->held = rings;
        }
    }
}

/**
 * @brief Report whether streamed music still waits to start.
 * @param sound Sound system.
 * @return Nonzero while it waits, or zero when music is disabled.
 */
static inline s32 stream_start_pending(ResidentSound* sound)
{
    if (sound->music_disabled)
    {
        return 0;
    }

    return sound->stream_start_pending;
}

/**
 * @brief Clear the retained commands and positions, and the battle setup when asked.
 * @param storage Loader storage.
 * @param reset_setup Whether to reset the battle setup too.
 */
static inline void reset_storage(FieldLoaderStorage* storage, bool reset_setup)
{
    storage->reset_lists();

    if (reset_setup)
    {
        storage->battle_setup.reset();
    }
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
 * @brief Read the number of battles fought from the system settings.
 * @param settings System settings.
 * @return The count, or zero when the checksum is wrong.
 */
static inline u32 encounter_count(LibSystemSettings* settings)
{
    u16 checksum = settings->checksum;

    if (checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->encoded_encounters ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Store the number of battles fought, up to 99999.
 * @param settings System settings.
 * @param value Count to store.
 */
static inline void set_encounter_count(LibSystemSettings* settings, s32 value)
{
    u16 checksum = settings->checksum;

    if (checksum == lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        value = clamp_biased(value, 99999);
        settings->encoded_encounters = value ^ LIB_RECORD_XOR_WORD;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
    }
}

/**
 * @brief Report whether the request frees its own buffer.
 * @param request Preload request.
 * @return One when it does.
 */
static inline u8 owns_buffer(const FieldPreloadRequest& request)
{
    return request.release_when_done;
}

/**
 * @brief Allocate the battle's heap, make it current and create the screen transition in it.
 * @param saved Saved field state, which keeps the heap's block.
 */
inline void FieldBattleStart::create_transition(FieldSavedState* saved)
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
    }

    if (block)
    {
        saved->battle_heap_block = reinterpret_cast<u32>(block);
        ResidentHeap* heap = g_field_context_ref->context->battle_heap;
        resident_heap_set_range(heap, align_heap_block(block), FIELD_BATTLE_HEAP_SIZE);
        resident_exchange_allocation_heap(heap);
        transition = new (0) LibScreenWarp;
        transition->strips = new (0) u8[transition->strip_count * transition->strip_size + 0x80];

        if (preloader && (preloader->current_request > LibBattleSetup::PREPARED_FIRST_MEMBER || preloader->request_state == FIELD_REQUEST_COMPLETE))
        {
            set_transition_style(transition, SCREEN_WARP_SWIRL);
        }
        else
        {
            set_transition_style(transition, SCREEN_WARP_RINGS);
        }

        static_cast<LibRenderer*>(g_renderer)->append_node(transition, -1);
        transition_created = true;
    }
}

/** @brief Release the field's shapes, effects and camera images, and stop its sounds and voices. */
static inline void clear_field()
{
    release_link_shapes(RETAINED_LINK_SCRIPT);
    release_link_colliders(RETAINED_LINK_SCRIPT);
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
}

/**
 * @brief Release the field's objects when the battle ends on another map, or keep them in the saved state.
 * @param saved Saved field state.
 * @param manager Loader manager.
 * @param info Scripted battle.
 */
static inline void put_objects_away(FieldSavedState* saved, FieldLoaderManager* manager, ResidentScriptedBattle* info)
{
    if (info->map_index != -1)
    {
        g_field_context_ref->context->sounds->release_nodes();
        g_field_context_ref->context->effects->release_nodes();
        g_field_context_ref->context->event_shapes->release_nodes();
        g_field_context_ref->context->controllers->release_nodes();
        g_field_context_ref->context->occluders->release_nodes();
        saved->player_shapes.release_nodes();
        g_field_context_ref->context->object_slots->clear_object_slots();
        g_field_context_ref->context->object_manager->list_head()->release_objects(1);
    }
    else
    {
        manager->release_all_requests();
        g_field_context_ref->context->occluders->release_occluders();
        saved->take_object_lists();
    }
}

/** @brief Turn off the renderer's blur, glow and extra passes. */
static inline void disable_screen_effects()
{
    static_cast<LibRenderer*>(g_renderer)->blur_pass->enabled = 0;
    static_cast<LibRenderer*>(g_renderer)->glow_pass->enabled = 0;
    LibRendererExtra* extra = static_cast<LibRenderer*>(g_renderer)->extra;
    extra->enabled = 0;
    extra->display = 0;
    g_renderer_extra_enabled = 0;
}

/**
 * @brief Pass the preloaded files to the battle.
 * @param setup Battle setup.
 * @param preloader Battle preloader.
 */
static inline void pass_preloaded_files(LibBattleSetup* setup, FieldBattleResourcePreloader* preloader)
{
    for (s32 i = LibBattleSetup::PREPARED_STAGE; i < preloader->request_count; i++)
    {
        if (preloader->requests[i].read_complete)
        {
            setup->set_file_buffer(i, preloader->requests[i].buffer_base, owns_buffer(preloader->requests[i]));
            preloader->requests[i].release_when_done = false;
        }
        else
        {
            setup->set_file_buffer(i, 0, 0);
            preloader->requests[i].release_when_done = true;

            if (preloader->requests[i].release_buffer())
            {
                preloader->requests[i].reset_request();
            }
        }
    }
}

/**
 * @brief Place the player and the camera where a scripted battle says.
 * @param camera Field camera.
 * @param info Scripted battle.
 */
static inline void place_after_battle(FieldCamera* camera, ResidentScriptedBattle* info)
{
    FieldActor* player = g_field_context_ref->context->player;
    player->set_position(reinterpret_cast<const FieldVec4A*>(&info->player_x));
    player->set_heading(TWO_PI * info->player_degrees / 360.0f, 0.0f);
    FieldCameraMotion* motion = &camera->motion;
    motion->set_yaw(TWO_PI * info->camera_degrees / 360.0f, 0.0f);
    camera->view_direction_set = 0;
}

/**
 * @brief List the map's files, so that the battle can read them back before it ends.
 * @param storage Loader storage.
 * @param index Map index.
 */
static inline void list_field_files(FieldLoaderStorage* storage, s32 index)
{
    FieldVec4A file(0.0f, 0.0f, 0.0f, 0.0f);

    if ((s32)resident_get_resource_size(g_resource_archive, g_field_resources[index].file_key) > DISC_SECTOR_SIZE)
    {
        file.x = g_field_resources[index].file_key;
        file.y = aligned_resource_size(g_field_resources[index].file_key);
        file.z = FIELD_RECORD_BASE_FILE;
        storage->add_position(file);
    }

    file.x = g_field_resources[index].file_key + 1;
    file.y = round_up_to_sector(g_field_resources[index].byte_count);
    file.z = FIELD_RECORD_MAP_FILE;
    storage->add_position(file);
    file.x = field_player_file_key(index, 0);
    file.y = aligned_resource_size(field_player_file_key(index, 0));
    file.z = FIELD_RECORD_PLAYER_FILE;
    storage->add_position(file);
}

/**
 * @brief Release the preloader, and its request list when it loaded this battle.
 * @param preloader Battle preloader.
 */
inline void FieldBattleStart::drop_preloader(FieldBattleResourcePreloader* preloader)
{
    if (id == preloader->selected_id() && area == preloader->selected_area() && preloader->requests)
    {
        delete[] preloader->requests;
        // TODO: The game clears this twice. One store may come from a helper that I haven't found.
        preloader->requests = 0;
        preloader->requests = 0;
    }

    preloader->release();
}

/**
 * @brief Convert the script's guard options for the battle.
 * @return BattleSetupFlags bits.
 */
static inline u32 add_guard_flags(u32 options)
{
    options |= (g_field_context_ref->context->battle_options & BATTLE_OPTION_GUARD_ENEMIES_2) ? BATTLE_SETUP_GUARD_ENEMIES_2 : 0;
    options |= (g_field_context_ref->context->battle_options & BATTLE_OPTION_GUARD_ENEMIES_1) ? BATTLE_SETUP_GUARD_ENEMIES_1 : 0;
    options |= (g_field_context_ref->context->battle_options & BATTLE_OPTION_GUARD_ENEMIES_3) ? BATTLE_SETUP_GUARD_ENEMIES_3 : 0;
    options |= (g_field_context_ref->context->battle_options & BATTLE_OPTION_GUARD_ENEMIES_0) ? BATTLE_SETUP_GUARD_ENEMIES_0 : 0;
    return options;
}

/**
 * @brief Note the map to go back to after the battle, and move the player and camera when it's another one.
 * @param saved Saved field state.
 * @param storage Loader storage.
 * @param camera Field camera.
 * @param info Scripted battle.
 * @return Map index.
 */
static inline s32 note_return_map(FieldSavedState* saved, FieldLoaderStorage* storage, FieldCamera* camera, ResidentScriptedBattle* info)
{
    s32 index = g_field_context_ref->context->loader->map_index;

    if (info->map_index != -1)
    {
        saved->map_index = info->map_index;
        place_after_battle(camera, info);
        index = info->map_index;
        saved->script.event_active = 0;
        saved->after_battle_music = AFTER_BATTLE_MUSIC_RESUME;
        storage->state = FIELD_START_AFTER_BATTLE_MOVED;
    }
    else
    {
        storage->state = FIELD_START_AFTER_BATTLE;
    }

    return index;
}

/**
 * @brief Prepare the battle from its id, the tutorial, the outfits and the music.
 * @param setup Battle setup.
 * @param preloader Battle preloader, or null.
 */
inline void FieldBattleStart::prepare_setup(LibBattleSetup* setup, const FieldBattleResourcePreloader* preloader)
{
    setup->reset();

    if (preloader && has_tutorial(preloader))
    {
        setup->buffer->tutorial_id = preloader->tutorial_id;
    }

    setup->prepare(id, formation, area, outfit_flags());
    setup->set_music(g_field_context_ref->context->battle_music);
}

/** @brief Start the battle: set up the transition, load the battle program, put the field away and hand over. */
void FieldBattleStart::update()
{
    void* directory = resident_get_entry_table(resident_get_system());
    FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(directory, RESIDENT_ENTRY_SAVED_FIELD));

    if (!transition_created)
    {
        create_transition(saved);
    }

    if (g_resource_queue->reading_sound)
    {
        return;
    }

    if (program_missing)
    {
        u32 size = battle_resource_size();
        program_buffer = memalign(0x40, size);

        if (program_buffer)
        {
            resident_queue_resource_request(g_resource_queue, FIELD_BATTLE_RESOURCE_PROGRAM, program_buffer, FIELD_PROGRAM_REQUEST_TAG, FIELD_PROGRAM_REQUEST_PRIORITY, &program_read, size, 0, RESIDENT_REQUEST_READ);
            program_missing = false;
            return;
        }
    }

    if (program_buffer
        && !resident_find_resource_request(resource_queue(), FIELD_BATTLE_RESOURCE_PROGRAM, reinterpret_cast<u32>(program_buffer), FIELD_PROGRAM_REQUEST_TAG,
                                           battle_resource_size(), 0))
    {
        program_read.on_notify(0);
    }

    if (transition)
    {
        if (transition->stage == SCREEN_WARP_CAPTURING)
        {
            g_field_context_ref->context->skip_render = 1;
        }

        transition->set_frame_step(g_frame_ticks);
    }

    ResidentContext* context = g_field_context_ref->context;
    FieldLoaderManager* manager = context->loader_manager;
    ResidentScriptedBattle* info = &context->scripted_battle;

    switch (step)
    {
    case BATTLE_START_CLEAR_FIELD:
    {
        clear_field();
        FieldChangeRequest* change = new FieldChangeRequest(-1, (info->map_index != -1 ? FIELD_CHANGE_RELEASE_LOADER_NODES : 0) | FIELD_CHANGE_KEEP_BATTLE_PRELOADER);
        g_update_list->append_node(change, -1);
        change->done_callback = this;
        step++;
        break;
    }
    case BATTLE_START_PUT_FIELD_AWAY:
        if (context->sounds->any_sound_playing())
        {
            return;
        }

        if (resident_sound_bank_set_is_loading(g_field_context_ref->context->sound_banks))
        {
            return;
        }

        if (rings_pending(g_field_context_ref->context->release_rings))
        {
            return;
        }

        release_map_objects(g_field_context_ref->context->loader, 0, 0);

        put_objects_away(saved, manager, info);
        disable_screen_effects();
        step++;
        break;
    default:
        step++;
        break;
    }

    if (step > BATTLE_START_LAST_WAIT && field_released && program_read.done)
    {
        if ((flags & BATTLE_FLAG_KEEP_FIELD_MUSIC) && step < MUSIC_WAIT_STEP_LIMIT
            && (music_position(g_sound) <= 0 || stream_start_pending(g_sound)))
        {
            return;
        }

        resident_clear_resource_requests(g_resource_queue);
        FieldCamera* camera = g_field_context_ref->context->camera;
        FieldLoaderStorage* storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(directory, RESIDENT_ENTRY_LOADER_STORAGE));
        reset_storage(storage, (flags & BATTLE_FLAG_VERSUS) ? false : true);
        storage->transition = transition;
        FieldBattleResourcePreloader* preloader = g_field_context_ref->context->battle_preloader;
        void* buffer = lib_allocate_highest(aligned_resource_size(FIELD_BATTLE_RESOURCE_COMMON), 0);
        u8* source = static_cast<u8*>(program_buffer);
        source = source ? source : reinterpret_cast<u8*>(preloader->requests->buffer_base);
        FlushCache(0);
        u8* data = source + aligned_resource_size(FIELD_BATTLE_RESOURCE_PROGRAM);
        memcpy(buffer, data, aligned_resource_size(FIELD_BATTLE_RESOURCE_COMMON));
        u32 options = flags >> 8;
        LibBattleSetup* setup = &storage->battle_setup;

        if (!(flags & BATTLE_FLAG_VERSUS))
        {
            prepare_setup(setup, preloader);
            options = add_guard_flags(options);
        }

        setup->buffer->setup_flags = options;
        setup->buffer->encounter_kind = flags;
        setup->set_file_buffer(LibBattleSetup::PREPARED_COMMON, reinterpret_cast<u32>(buffer), 1);

        if (preloader)
        {
            pass_preloaded_files(setup, preloader);
        }

        s32 index = note_return_map(saved, storage, camera, info);
        saved->battle_flags = flags;
        saved->battle_options = g_field_context_ref->context->battle_options;
        list_field_files(storage, index);
        g_field_context_ref->context->battle_program = source;
        bool counted = true;

        if (preloader && preloader->tutorial_id >= 0)
        {
            counted = false;
        }

        if (flags & BATTLE_FLAG_VERSUS)
        {
            counted = false;
        }

        if (counted)
        {
            LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));
            set_encounter_count(settings, encounter_count(settings) + 1);
        }

        if (preloader)
        {
            drop_preloader(preloader);
        }

        g_field_context_ref->context->battle_preloader = 0;
        g_update_list->append_node(new (0) FieldShutdownSequence, -1);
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
 * @param flags FieldBattleFlags.
 */
static inline void fade_field_music(s16 track, u32 flags)
{
    FieldSoundList* music = g_field_context_ref->context->sounds;

    if (music->music != FIELD_MUSIC_NONE && track != music->music && !(flags & BATTLE_FLAG_KEEP_FIELD_MUSIC))
    {
        switch_music_track(music, FIELD_MUSIC_NONE, 180, 0);
    }
}

/** @brief Release the script's effects and its texture transition. */
static inline void release_script_effects()
{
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
}

/**
 * @brief Fade out the field music when the battle has its own, and note what plays after the battle.
 * @param info Scripted battle, which says what plays afterwards.
 * @param flags FieldBattleFlags.
 */
static inline void choose_music(ResidentScriptedBattle* info, u32 flags)
{
    s16 track = g_field_context_ref->context->battle_music == FIELD_MUSIC_NONE ? BATTLE_DEFAULT_MUSIC : g_field_context_ref->context->battle_music;
    FieldSoundList* music = g_field_context_ref->context->sounds;

    switch (info->music)
    {
    case AFTER_BATTLE_MUSIC_NONE:
        fade_field_music(track, flags);
        music->previous_music = FIELD_MUSIC_NONE;
        break;
    case AFTER_BATTLE_MUSIC_RESUME:
        if (music->music >= 0)
        {
            resident_sound_push_music(g_sound);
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

/**
 * @brief Set up a battle start: reset the field's effects, pick the battle resources and fade the field music.
 * @param position Unused.
 * @param id Battle id.
 * @param formation Enemy formation.
 * @param area Battle area.
 * @param flags FieldBattleFlags.
 */
FieldBattleStart::FieldBattleStart(const LibVector4* position, s32 id, u8 formation, s32 area, u32 flags)
{
    program_read.done = false;
    this->id = id;
    this->formation = formation;
    this->area = area;
    this->flags = flags;
    unk39_0 = false;
    field_released = false;
    program_missing = false;
    transition_created = false;
    transition = 0;
    program_buffer = 0;
    step = 0;

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 5)
    {
        context->wait_skip_count = 5;
    }

    g_field_context_ref->context->state_flags.battle_starting = 1;
    ResidentScriptedBattle* info = &g_field_context_ref->context->scripted_battle;

    if (info->map_index != -1)
    {
        g_field_context_ref->context->script->load_script(0, 0, 0);
    }

    release_script_effects();

    FieldSavedState* saved = new FieldSavedState;
    saved->battle_heap = g_field_context_ref->context->battle_heap;
    FieldBattleResourcePreloader* preloader = g_field_context_ref->context->battle_preloader;

    if (!preloader)
    {
        program_missing = true;
    }
    else
    {
        preloader->select_battle(id, area, formation, preloader->tutorial_id, preloader->include_music);

        if (preloader->current_request > 0 && !preloader->requests->buffer_address())
        {
            program_missing = true;
        }
        else
        {
            program_read.done = true;
        }
    }

    move_level(g_field_context_ref->context->sounds, 100.0f, 10.0f);
    choose_music(info, flags);
}
