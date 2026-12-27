#include "include_asm.h"
#include "clamp.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "main/utility.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/scene.h"
#include "main/system.h"
#include "ee.h"
#include "main/main.h"
#include "main/heap.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "angle.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/lib/save_data.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_read_finish_battle_text[];
extern const char g_delete_format[];
extern const char g_del_btl_data_format[];
extern const char g_read_finish_battle_run_text[];
extern const char g_read_file_adr_format_3[];
extern const char g_read_data_text_3[];
extern const char g_read_data_destruction_text_9[];
extern const char g_read_data_destruction_text_10[];
extern const char g_read_data_destruction_text_11[];
extern const char g_read_data_destruction_text_12[];

/** @brief Clear the field context's pointer to this object, then destroy it. */
FieldBattleResourcePreloader::~FieldBattleResourcePreloader()
{
    ResidentContext* context = g_field_context_ref->context;

    if (this == context->battle_preloader)
    {
        context->battle_preloader = 0;
    }
}

/**
 * @brief Reset request slots, counts, and the completion callback.
 * Existing buffer addresses are cleared without freeing their storage.
 */
void FieldResourcePreloader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            FieldPreloadRequest* record = &requests[i];
            record->file_key = -1;
            record->buffer_base = 0;
            record->request_address = 0;
            record->is_loaded = 0;
            record->release_when_done = 1;
            record->borrows_buffer = 0;
            record->is_unaligned = 0;
            record->slot_index = 0;
            record->kind = 0;
        }
    }

    completion_callback = 0;
    unk2f = 0;
    request_count = 0;
    current_request = 0;
}

/** @brief Forget the finished reads of the requests that have no buffer any more. */
void FieldBattleResourcePreloader::forget_unbuffered_reads()
{
    s32 index;

    for (index = 0; index < BATTLE_PRELOAD_REQUEST_COUNT; index++)
    {
        if (requests[index].buffer_base == 0)
        {
            requests[index].read_complete = 0;
        }
    }
}

/**
 * @brief Free the buffer of the last request record, other than the current one, that can release it.
 * @return 1 when a record was freed and reset, otherwise 0.
 */
s32 FieldResourcePreloader::free_last_request_buffer()
{
    for (s32 i = 25; i > 0; i--)
    {
        if (i == current_request)
        {
            continue;
        }

        if (!requests[i].release_buffer())
        {
            continue;
        }

        requests[i].read_complete = 0;
        requests[i].FieldResourceRequest::reset_request();
        return 1;
    }

    return 0;
}

/**
 * @brief Build the LibBattleSetup option bits from the field context's battle options.
 * @return Bits 0, 1, 2, 4 and 3 for context bits 1, 2, 3, 4 and 5.
 */
static inline u8 settings_option_flags()
{
    u32 bits;
    u32 options = g_field_context_ref->context->battle_options;
    bits = 0;
    bits |= (options & 0x2) != 0;
    bits |= (options & 0x4) ? 0x2 : 0;
    bits |= (options & 0x8) ? 0x4 : 0;
    bits |= (options & 0x10) ? 0x10 : 0;
    bits |= (options & 0x20) ? 0x8 : 0;
    return bits;
}

/**
 * @brief Skip the requests that are loaded or have no file, and finish the preload when none is left.
 * @return True when every request is done.
 */
inline bool FieldBattleResourcePreloader::skip_finished_requests()
{
    for (; current_request < request_count; current_request++)
    {
        FieldPreloadRequest* next = &requests[current_request];

        if (!next->is_loaded && !next->read_complete && next->file_key != -1)
        {
            break;
        }
    }

    if (current_request >= request_count)
    {
        request_state = FIELD_REQUEST_COMPLETE;
        printf(g_read_finish_battle_text);
        return true;
    }

    request_state = FIELD_REQUEST_IDLE;
    return false;
}

/** @brief Mark the current read complete, rebuild the requests when the selection changed, and go to the next one. */
void FieldBattleResourcePreloader::advance_requests()
{
    if (!static_cast<const FieldBattleResourcePreloader*>(this)->callback_ready)
    {
        return;
    }

    callback_ready = 0;

    if (request_state == FIELD_REQUEST_READING)
    {
        requests[current_request].read_complete = 1;

        if (refresh_pending)
        {
            u8 flags = settings_option_flags();
            refresh_pending = 0;
            LibBattleSetup source;
            source.prepare(battle_id, battle_formation, battle_level, flags);
            reconcile_requests(&source);
            resource_plan.reset();
            resource_plan.prepare(battle_id, battle_formation, battle_level, flags);
        }

        skip_finished_requests();
    }
}

/**
 * @brief Reconcile request records with the supplied resource plan.
 * @param source Plan whose file keys replace the current selection.
 */
void FieldBattleResourcePreloader::reconcile_requests(LibBattleSetup* source)
{
    for (s32 i = 0; i < BATTLE_PRELOAD_REQUEST_COUNT; i++)
    {
        FieldPreloadRequest* record = &requests[i];

        if (i == 0)
        {
            record->file_key = FIELD_BATTLE_RESOURCE_MAIN;
            record->set_capacity(sum_aligned_resource_sizes());
            record->slot_index = i;
            record->kind = 3;
            record->is_unaligned = 1;
            continue;
        }

        if (i == 2 && !include_optional_resource)
        {
            if (record->buffer_address())
            {
                printf(g_delete_format, record->file_key);
            }

            record->release();
            record->is_loaded = 1;
            continue;
        }

        if (source->get_file_key(i) == -1)
        {
            if (record->buffer_address())
            {
                printf(g_del_btl_data_format, record->file_key);
            }

            record->release();
            record->is_loaded = 1;
            // The original reads the member's entry here too and ignores it.
            resource_plan.get_file_key(i);
            continue;
        }

        record->is_loaded = 0;

        if (resource_plan.get_file_key(i) != source->get_file_key(i))
        {
            if (record->buffer_address())
            {
                printf(g_del_btl_data_format, record->file_key);
            }

            record->read_complete = 0;
            record->release();
            s32 size = -1;

            if (i == 2)
            {
                size = 0x9C000;
            }

            requests[i].file_key = source->get_file_key(i);

            if (size <= 0)
            {
                requests[i].set_capacity(resident_get_resource_size(g_resource_archive, requests[i].file_key));
            }
            else
            {
                requests[i].set_capacity(size);
            }

            requests[i].slot_index = i;
            requests[i].kind = 3;
            requests[i].is_unaligned = 1;
        }
    }

    current_request = 0;
}

/** @brief Rebuild the requests from the current settings, or cancel the outdated ones when a read is running. */
void FieldBattleResourcePreloader::rebuild_requests()
{
    start_delay = 0x1E;
    LibBattleSetup source;
    u8 flags = settings_option_flags();
    source.prepare(battle_id, battle_formation, battle_level, flags);
    request_count = request_capacity = BATTLE_PRELOAD_REQUEST_COUNT;

    if (request_state == FIELD_REQUEST_READING)
    {
        refresh_pending = 1;

        for (s32 i = 1; i < BATTLE_PRELOAD_REQUEST_COUNT; i++)
        {
            FieldPreloadRequest* record = &requests[i];

            if (resource_plan.get_file_key(i) != source.get_file_key(i))
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }
    }
    else
    {
        reconcile_requests(&source);
        resource_plan.reset();
        resource_plan.prepare(battle_id, battle_formation, battle_level, flags);
        skip_finished_requests();
    }
}

/**
 * @brief Select the battle to preload and rebuild the requests for it.
 * @param id Battle id.
 * @param level Battle level.
 * @param formation Enemy formation.
 * @param mode Battle mode, or -1 for none.
 * @param include_optional Whether to load the optional resource in slot 2.
 */
void FieldBattleResourcePreloader::set_resource_selection(s32 id, s32 level, u8 formation, s8 mode, bool include_optional)
{
    battle_id = id;
    battle_level = level;
    battle_formation = formation;
    include_optional_resource = include_optional;
    battle_mode = mode;
    rebuild_requests();
}

/**
 * @brief Start pending battle reads when the field state and available memory permit.
 * @param flag One to request cancellation, zero to continue loading.
 */
void FieldBattleResourcePreloader::update_requests(s32 flag)
{
    ResidentContext* context = g_field_context_ref->context;
    ResidentContextStateFlags* flags = &context->state_flags;

    if (flags->battle_starting && current_request > 0)
    {
        if (request_state == FIELD_REQUEST_IDLE)
        {
            request_state = FIELD_REQUEST_COMPLETE;
            printf(g_read_finish_battle_run_text);
        }
        else
        {
            FieldResourcePreloader::update_requests(flag);
        }

        return;
    }

    if (flags->menu_open)
    {
        if (request_state == FIELD_REQUEST_RECLAIMING)
        {
            FieldResourcePreloader::update_requests(flag);
            return;
        }

        if (request_state == FIELD_REQUEST_READING)
        {
            flag = 1;
        }
        else
        {
            return;
        }
    }

    if (request_state == FIELD_REQUEST_IDLE && flag == 0)
    {
        if (!(context->sounds->music_delay <= 0.0f))
        {
            return;
        }

        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->sound_banks))
        {
            return;
        }

        if (current_request == 0)
        {
            if (start_delay)
            {
                start_delay--;
                return;
            }

            FieldResourceLoaderList* owner = static_cast<FieldResourceLoaderList*>(this->owner);
            FieldListLinks* link = owner->list_head();
            u8 busy = 0;

            for (;;)
            {
                link = link->next;

                if (owner->list_head() == link)
                {
                    break;
                }

                FieldResourceLoadTask* item = static_cast<FieldResourceLoadTask*>(link);

                if (item->get_load_kind() == FIELD_LOAD_KIND_CONTEXT && this != item && item->poll_request_release() == 1)
                {
                    busy = 1;
                }
            }

            if (busy)
            {
                return;
            }
        }

        if (lib_largest_free_block() < 0x177000)
        {
            return;
        }

        if (skip_finished_requests())
        {
            return;
        }

        const FieldPreloadRequest* next = &requests[current_request];

        if (!next->buffer_address())
        {
            u32 byte_count = next->byte_capacity;
            FlushCache(0);
            void* buffer = lib_allocate_highest(byte_count, 0x40);

            if (!buffer)
            {
                return;
            }

            FieldPreloadRequest* record = &requests[current_request];
            record->buffer_base = reinterpret_cast<u32>(buffer);
            record->borrows_buffer = 0;
        }

        start_current_read();
        return;
    }

    FieldResourcePreloader::update_requests(flag);
}

#define FIELD_LOADER_READ_MESSAGE g_read_file_adr_format_3
#define FIELD_LOADER_WATCH_NAME g_read_data_text_3
#define FIELD_LOADER_RECLAIMED_MESSAGE g_read_data_destruction_text_9
#define FIELD_LOADER_REMOVED_MESSAGE g_read_data_destruction_text_10
#define FIELD_LOADER_RELEASED_MESSAGE g_read_data_destruction_text_11
#define FIELD_LOADER_DELETED_MESSAGE g_read_data_destruction_text_12
#define FIELD_LOADER FieldResourcePreloader
#define FIELD_LOADER_REQUEST FieldPreloadRequest
#define FIELD_LOADER_ALLOCATE allocate_preload_buffer
#define FIELD_LOADER_ADVANCE_LAST
#include "overlays/1070-00/resource_loader_methods.h"
#include "overlays/1070-00/resource_loader_allocate.h"
