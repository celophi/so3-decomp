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
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/field_loader_storage.h"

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
 * @brief Sum the sizes of the two battle program resources, each rounded up to a 2,048-byte boundary.
 * @return Combined aligned size.
 */
u32 sum_aligned_resource_sizes()
{
    return ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_MAIN) + 0x7FF) & ~0x7FF)
        + ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_DATA) + 0x7FF) & ~0x7FF);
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
    return ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_MAIN) + 0x7FF) & ~0x7FF) +
           ((resident_get_resource_size(g_resource_archive, FIELD_BATTLE_RESOURCE_DATA) + 0x7FF) & ~0x7FF);
}

/**
 * @brief Choose whether the transition also runs its held glare, creating the glare when it does.
 * @param transition Screen transition.
 * @param mode One to use the glare.
 */
static inline void set_transition_mode(LibClass172120* transition, u8 mode)
{
    transition->unkf9 = mode;

    if (transition->unkf9 == 1 && !transition->held)
    {
        LibClass172080* glare = new (0) LibClass172080;

        if (glare)
        {
            transition->held = glare;
        }
    }
}

/**
 * @brief Set how far the transition and its held glare advance each frame.
 * @param transition Screen transition.
 * @param step Frame ticks.
 */
static inline void set_transition_step(LibClass172120* transition, float step)
{
    transition->unke8 = step;

    if (transition->held)
    {
        static_cast<LibClass172080*>(transition->held)->unk2b8 = step;
    }
}

/**
 * @brief Read the sound system's byte at offset 0x452.
 * @param sound Sound system.
 * @return The byte, or zero when music is disabled.
 */
static inline s32 music_waiting(ResidentSound* sound)
{
    if (sound->music_disabled)
    {
        return 0;
    }

    return sound->unk452;
}

/**
 * @brief Clear the retained commands and positions, and the battle setup when asked.
 * @param storage Resident entry 6.
 * @param reset_setup Whether to reset the battle setup too.
 */
static inline void reset_storage(FieldLoaderStorage* storage, bool reset_setup)
{
    memset_guess(storage->commands, 0, sizeof(storage->commands));
    memset_guess(storage->positions, 0, sizeof(storage->positions));
    storage->position_count = 0;
    storage->command_count = 0;
    storage->battle_result = 0;

    if (reset_setup)
    {
        storage->battle_setup.func_003F5AC0();
    }
}

/**
 * @brief Append a position while there is room.
 * @param storage Resident entry 6.
 * @param position Position to append.
 */
static inline void add_position(FieldLoaderStorage* storage, const FieldVec4A& position)
{
    if (storage->position_count < 0x100)
    {
        storage->positions[storage->position_count] = position;
        storage->position_count++;
    }
}

/**
 * @brief Test whether the preloader holds a battle mode.
 * @param preloader Battle preloader.
 * @return True for a mode of zero or more.
 */
static inline bool has_battle_mode(const FieldBattleResourcePreloader* preloader)
{
    if (preloader->battle_mode < 0)
    {
        return false;
    }

    return true;
}

/**
 * @brief Build the LibClass3F5B80 option bits from the field context's word at offset 0xD0.
 * @return Bits 0, 1, 2, 4 and 3 for context bits 1, 2, 3, 4 and 5.
 */
static inline u8 settings_option_flags()
{
    u32 options = g_field_context_ref->context->battle_options;
    u32 bits = 0;
    bits |= (options & 0x2) ? 0x1 : 0;
    bits |= (options & 0x4) ? 0x2 : 0;
    bits |= (options & 0x8) ? 0x4 : 0;
    bits |= (options & 0x10) ? 0x10 : 0;
    bits |= (options & 0x20) ? 0x8 : 0;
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
 * @brief Store the checked counter, limited to 0 through 99999, when the checksum is valid, and reseal it.
 * @param settings System settings.
 * @param value Counter to store.
 */
static inline void set_checked_counter(LibSystemSettings* settings, s32 value)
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
 * @brief Read the request's flag at bit 1 of offset 0x16.
 * @param request Preload request.
 * @return The flag.
 */
static inline u8 owns_buffer(const FieldPreloadRequest& request)
{
    return request.release_when_done;
}

/** @brief Start the battle: set up the transition, load the battle program, put the field away and hand over. */
void FieldBattleStart::update()
{
    void* directory = resident_get_entry_table(resident_get_system());
    FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(directory, 5));

    if (!buffers_created)
    {
        FieldBattleResourcePreloader* preloader = static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->battle_preloader);
        void* block = func_00433880(FIELD_BATTLE_HEAP_SIZE, 0x80);

        if (!block && preloader)
        {
            do
            {
                if (!preloader->free_last_request_buffer())
                {
                    break;
                }

                block = func_00433880(FIELD_BATTLE_HEAP_SIZE, 0x80);
            } while (!block);
        }

        if (!block)
        {
            block = func_00433880(FIELD_BATTLE_HEAP_SIZE, 0x80);
        }

        if (block)
        {
            saved->unk8b8 = reinterpret_cast<u32>(block);
            ResidentHeap* heap = g_field_context_ref->context->battle_heap;
            resident_heap_set_range(heap, reinterpret_cast<void*>(align16(static_cast<u8*>(block) + 0x20) - 0x20), FIELD_BATTLE_HEAP_SIZE);
            resident_exchange_allocation_heap(heap);
            transition = new (0) LibClass172120;
            transition->unk9c = new (0) u8[transition->unk100 * transition->unkfc + 0x80];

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

    if (g_resource_queue->unk30)
    {
        return;
    }

    if (resources_missing)
    {
        u32 size = battle_resource_size();
        resource_buffer = memalign(0x40, size);

        if (resource_buffer)
        {
            resident_queue_resource_request(g_resource_queue, FIELD_BATTLE_RESOURCE_MAIN, resource_buffer, 0x80000001, 0x34BC1, &receiver, size, 0, 1);
            resources_missing = false;
            return;
        }
    }

    if (resource_buffer)
    {
        if (!resident_find_resource_request(resource_queue(), FIELD_BATTLE_RESOURCE_MAIN, reinterpret_cast<u32>(resource_buffer), 0x80000001,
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
    FieldLoaderManager* manager = static_cast<FieldLoaderManager*>(context->loader_manager);
    ResidentScriptedBattle* info = &context->scripted_battle;

    switch (step)
    {
    case 1:
    {
        func_00428B90(1);
        func_004288C0(1);
        resident_sound_free_read_ahead(g_sound);
        reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->stop_or_suspend_sounds();
        reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->destroy_attachments();
        reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->stop_voices(-1, 1);
        static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->release_character_shadows();
        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->release_objects();
        field_controllers_release_resources(g_field_context_ref->context->controllers);
        FieldCamera* field_camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);

        if (field_camera->depth_of_field)
        {
            lib_object_detach_owner(field_camera->depth_of_field);
            field_camera->depth_of_field->destroy();
            field_camera->depth_of_field = 0;
        }

        FieldSharedCameraImageRef* held = D_001B645C;

        if (held)
        {
            held->field_held_object_release();
            held->users = 0;
        }

        static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->queue_object_releases(0);
        FieldChangeRequest* change = new FieldChangeRequest(-1, (info->resource_index != -1 ? 2 : 0) | 1);
        g_update_list->append_node(change, -1);
        change->done_callback = this;
        step++;
        break;
    }
    case 3:
        if (reinterpret_cast<FieldSoundList*>(context->sounds)->any_sound_playing())
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->sound_banks))
        {
            return;
        }

        if (rings_pending(static_cast<FieldReleaseRings*>(g_field_context_ref->context->release_rings)))
        {
            return;
        }

        release_resource_buffers(reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader), 0, 0);

        if (info->resource_index != -1)
        {
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->release_nodes();
            static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->release_nodes();
            static_cast<FieldEventShapeList*>(g_field_context_ref->context->event_shapes)->release_nodes();
            g_field_context_ref->context->controllers->release_nodes();
            g_field_context_ref->context->occluders->release_nodes();
            saved->list4.release_nodes();
            g_field_context_ref->context->object_slots->field_clear_object_slots();
            static_cast<FieldListLinks*>(g_field_context_ref->context->object_manager)->field_release_objects(1);
        }
        else
        {
            manager->release_all_requests();
            reinterpret_cast<FieldOccluder*>(g_field_context_ref->context->occluders)->release_occluders();
            saved->take_object_lists();
        }

        {
            static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = 0;
            static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = 0;
            LibRendererExtra* extra = static_cast<LibRenderer*>(g_renderer)->extra;
            extra->enabled = 0;
            extra->display = 0;
            D_001B6550 = 0;
        }

        step++;
        break;
    default:
        step++;
        break;
    }

    if (step > 10 && field_released && receiver.done)
    {
        if ((flags & BATTLE_FLAG_KEEP_MUSIC) && step < 0xF0)
        {
            if (music_position(g_sound) <= 0 || music_waiting(g_sound))
            {
                return;
            }
        }

        resident_clear_resource_requests(g_resource_queue);
        FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
        FieldLoaderStorage* storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(directory, 6));
        reset_storage(storage, (flags & BATTLE_FLAG_KEEP_SETUP) ? false : true);
        storage->transition = transition;
        FieldBattleResourcePreloader* preloader = static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->battle_preloader);
        u32 buffer = reinterpret_cast<u32>(func_00433880(aligned_resource_size(FIELD_BATTLE_RESOURCE_DATA), 0));
        u32 source = reinterpret_cast<u32>(resource_buffer);
        source = source ? source : preloader->requests->buffer_base;
        FlushCache(0);
        u32 data = source + aligned_resource_size(FIELD_BATTLE_RESOURCE_MAIN);
        memcpy_guess(reinterpret_cast<void*>(buffer), reinterpret_cast<const void*>(data), aligned_resource_size(FIELD_BATTLE_RESOURCE_DATA));
        u32 options = flags >> 8;
        LibClass3F5B80* setup = &storage->battle_setup;

        if (!(flags & BATTLE_FLAG_KEEP_SETUP))
        {
            setup->func_003F5AC0();

            if (preloader && has_battle_mode(preloader))
            {
                setup->buffer->unk66A = preloader->battle_mode;
            }

            setup->func_003F4EB0(id, formation, level, settings_option_flags());
            setup->func_003F4B90(g_field_context_ref->context->battle_music);
            options |= (g_field_context_ref->context->battle_options & 0x40) ? 0x400 : 0;
            options |= (g_field_context_ref->context->battle_options & 0x80) ? 0x200 : 0;
            options |= (g_field_context_ref->context->battle_options & 0x100) ? 0x800 : 0;
            options |= (g_field_context_ref->context->battle_options & 0x200) ? 0x100 : 0;
        }

        setup->buffer->unk0DC = options;
        setup->buffer->unk66E = flags;
        setup->func_003F4BC0(0, buffer, 1);

        if (preloader)
        {
            for (s32 i = 1; i < preloader->request_count; i++)
            {
                if (preloader->requests[i].read_complete)
                {
                    setup->func_003F4BC0(i, preloader->requests[i].buffer_base, owns_buffer(preloader->requests[i]));
                    preloader->requests[i].release_when_done = false;
                }
                else
                {
                    setup->func_003F4BC0(i, 0, 0);
                    preloader->requests[i].release_when_done = true;

                    if (preloader->requests[i].release_buffer())
                    {
                        preloader->requests[i].reset_request();
                    }
                }
            }
        }

        s32 index = g_field_context_ref->context->loader->map_index;

        if (info->resource_index != -1)
        {
            saved->resource_index = info->resource_index;
            FieldActor* player = static_cast<FieldActor*>(g_field_context_ref->context->player);
            player->set_position(reinterpret_cast<const FieldVec4A*>(&info->player_x));
            update_heading(player, TWO_PI * info->player_degrees / 360.0f, 0.0f);
            FieldCameraMotion* motion = &camera->motion;
            motion->set_yaw(TWO_PI * info->camera_degrees / 360.0f, 0.0f);
            camera->view_direction_set = 0;
            index = info->resource_index;
            saved->script.event_mode = 0;
            saved->battle_music = -1;
            storage->state = 3;
        }
        else
        {
            storage->state = 2;
        }

        saved->unk8c8 = flags;
        saved->unk8cc = g_field_context_ref->context->battle_options;
        FieldVec4A position(0.0f, 0.0f, 0.0f, 0.0f);

        if ((s32)resident_get_resource_size(g_resource_archive, g_field_resources[index].file_key) > 0x800)
        {
            position.x = g_field_resources[index].file_key;
            position.y = aligned_resource_size(g_field_resources[index].file_key);
            position.z = 0.0f;
            add_position(storage, position);
        }

        position.x = g_field_resources[index].file_key + 1;
        position.y = (g_field_resources[index].byte_count + 0x7FF) & ~0x7FF;
        position.z = 1.0f;
        add_position(storage, position);
        position.x = field_auxiliary_file_key(index, 0);
        position.y = aligned_resource_size(field_auxiliary_file_key(index, 0));
        position.z = 2.0f;
        add_position(storage, position);
        g_field_context_ref->context->battle_program = reinterpret_cast<void*>(source);
        bool counted = true;

        if (preloader && preloader->battle_mode >= 0)
        {
            counted = false;
        }

        if (flags & BATTLE_FLAG_KEEP_SETUP)
        {
            counted = false;
        }

        if (counted)
        {
            LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
            set_checked_counter(settings, checked_counter(settings) + 1);
        }

        if (preloader)
        {
            if (id == preloader->selected_id() && level == preloader->selected_level() && preloader->requests)
            {
                delete[] preloader->requests;
                preloader->requests = 0;
                preloader->requests = 0;
            }

            preloader->release();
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
 * @param flags Battle flags.
 */
static inline void fade_field_music(s16 track, u32 flags)
{
    ResidentContextSounds* music = g_field_context_ref->context->sounds;

    if (music->music_track != -1 && track != music->music_track && !(flags & BATTLE_FLAG_KEEP_MUSIC))
    {
        switch_music_track(reinterpret_cast<FieldSoundList*>(music), -1, 180, 0);
    }
}

/**
 * @brief Set up a battle start: reset the field's effects, pick the battle resources and fade the field music.
 * @param position Unused.
 * @param id Battle id.
 * @param formation Enemy formation.
 * @param level Battle level.
 * @param flags Battle flags (BATTLE_FLAG_KEEP_MUSIC, BATTLE_FLAG_KEEP_SETUP); bits 8 and up go to the battle as its
 *        options.
 */
FieldBattleStart::FieldBattleStart(const LibVector4* position, s32 id, u8 formation, s32 level, u32 flags)
{
    receiver.done = false;
    this->id = id;
    this->formation = formation;
    this->level = level;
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
        reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->load_script(0, 0, 0);
    }

    s32 i;
    FieldDisplayScript* field = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script);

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
        field->texture_transition->release();
        field->texture_transition = 0;
    }

    FieldSavedState* saved = new FieldSavedState;
    saved->context74 = g_field_context_ref->context->battle_heap;
    FieldBattleResourcePreloader* preloader =
        static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->battle_preloader);

    if (!preloader)
    {
        resources_missing = true;
    }
    else
    {
        preloader->set_resource_selection(id, level, formation, preloader->battle_mode, preloader->include_optional_resource);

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
    ResidentContextSounds* music = g_field_context_ref->context->sounds;

    switch (info->music)
    {
    case -2:
        fade_field_music(track, flags);
        music->default_track = -1;
        break;
    case -1:
        if (music->music_track >= 0)
        {
            resident_sound_flush_command_18(g_sound);
        }

        music->previous_track = music->music_track;
        fade_field_music(track, flags);
        break;
    default:
        music->default_track = info->music;
        fade_field_music(track, flags);
        break;
    }
}
