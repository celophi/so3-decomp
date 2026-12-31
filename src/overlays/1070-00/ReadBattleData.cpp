#include "overlays/1067-00/ReadBattleData.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/ReadFileData.h"
#include "overlays/1070-00/debug_build.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/sound_set.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/transitions.h"

#define REBUILD_DELAY_UPDATES 30
#define MUSIC_BUFFER_SIZE 0x9C000
#define MIN_FREE_MEMORY_TO_READ 0x177000
#define BATTLE_REQUEST_KIND 3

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

/** @brief Clear the requests without freeing their buffers. */
void FieldResourcePreloader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            FieldPreloadRequest* request = &requests[i];
            request->file_key = -1;
            request->buffer_base = 0;
            request->request_address = 0;
            request->is_loaded = 0;
            request->release_when_done = 1;
            request->borrows_buffer = 0;
            request->is_unaligned = 0;
            request->slot_index = 0;
            request->kind = 0;
        }
    }

    completion_callback = 0;
    keep_buffer = 0;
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
 * @brief Free the last buffer that isn't being read into, to make room; the first request keeps its buffer.
 * @return One when a buffer was freed, otherwise zero.
 */
s32 FieldResourcePreloader::free_last_request_buffer()
{
    for (s32 i = BATTLE_PRELOAD_REQUEST_COUNT - 1; i > 0; i--)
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
 * @brief Convert the script's outfit options for LibBattleSetup::prepare.
 * @return LibBattleSetup::OutfitFlag bits.
 */
static inline u8 outfit_flags()
{
    u32 bits;
    u32 options = g_field_context_ref->context->battle_options;
    bits = 0;
    bits |= (options & BATTLE_OPTION_FAYT_HOLIDAY) ? LibBattleSetup::OUTFIT_FAYT_HOLIDAY : 0;
    bits |= (options & BATTLE_OPTION_FAYT_SIMULATOR) ? LibBattleSetup::OUTFIT_FAYT_SIMULATOR : 0;
    bits |= (options & BATTLE_OPTION_SOPHIA_SIMULATOR) ? LibBattleSetup::OUTFIT_SOPHIA_SIMULATOR : 0;
    bits |= (options & BATTLE_OPTION_FAYT_HOLIDAY_UNUSED) ? LibBattleSetup::OUTFIT_FAYT_HOLIDAY_UNUSED : 0;
    bits |= (options & BATTLE_OPTION_SOPHIA_HOLIDAY) ? LibBattleSetup::OUTFIT_SOPHIA_HOLIDAY : 0;
    return bits;
}

/**
 * @brief Skip the files that are done or not needed, and finish the preload when none is left.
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

/** @brief Finish the current read and go to the next file. */
void FieldBattleResourcePreloader::advance_requests()
{
    if (!request_ready())
    {
        return;
    }

    callback_ready = 0;

    if (request_state == FIELD_REQUEST_READING)
    {
        requests[current_request].read_complete = 1;

        if (refresh_pending)
        {
            u8 flags = outfit_flags();
            refresh_pending = 0;
            LibBattleSetup new_plan;
            new_plan.prepare(battle_id, battle_formation, battle_area, flags);
            reconcile_requests(&new_plan);
            resource_plan.reset();
            resource_plan.prepare(battle_id, battle_formation, battle_area, flags);
        }

        skip_finished_requests();
    }
}

/**
 * @brief Point a request at another file.
 * @param index Request index.
 * @param file_key File to read.
 * @param size Bytes to read, or -1 for the whole file.
 */
inline void FieldBattleResourcePreloader::set_request(s32 index, s32 file_key, s32 size)
{
    requests[index].file_key = file_key;

    if (size <= 0)
    {
        requests[index].set_capacity(resident_get_resource_size(g_resource_archive, requests[index].file_key));
    }
    else
    {
        requests[index].set_capacity(size);
    }

    requests[index].slot_index = index;
    requests[index].kind = BATTLE_REQUEST_KIND;
    requests[index].is_unaligned = 1;
}

/**
 * @brief Point the requests at a new list of files, keeping the ones that stay the same.
 * @param new_plan New list.
 */
void FieldBattleResourcePreloader::reconcile_requests(LibBattleSetup* new_plan)
{
    for (s32 i = 0; i < BATTLE_PRELOAD_REQUEST_COUNT; i++)
    {
        FieldPreloadRequest* request = &requests[i];

        if (i == LibBattleSetup::PREPARED_COMMON)
        {
            request->file_key = FIELD_BATTLE_RESOURCE_PROGRAM;
            request->set_capacity(battle_program_size());
            request->slot_index = i;
            request->kind = BATTLE_REQUEST_KIND;
            request->is_unaligned = 1;
            continue;
        }

        if (i == LibBattleSetup::PREPARED_MUSIC && !include_music)
        {
            if (request->buffer_address())
            {
                printf(g_delete_format, request->file_key);
            }

            request->release();
            request->is_loaded = 1;
            continue;
        }

        if (new_plan->get_file_key(i) == -1)
        {
            if (request->buffer_address())
            {
                printf(g_del_btl_data_format, request->file_key);
            }

            request->release();
            request->is_loaded = 1;
            // The original also looks up the old file here and ignores it.
            resource_plan.get_file_key(i);
            continue;
        }

        request->is_loaded = 0;

        if (resource_plan.get_file_key(i) != new_plan->get_file_key(i))
        {
            if (request->buffer_address())
            {
                printf(g_del_btl_data_format, request->file_key);
            }

            request->read_complete = 0;
            request->release();
            s32 size = -1;

            if (i == LibBattleSetup::PREPARED_MUSIC)
            {
                size = MUSIC_BUFFER_SIZE;
            }

            set_request(i, new_plan->get_file_key(i), size);
        }
    }

    current_request = 0;
}

/** @brief List the selected battle's files again, and cancel the reads that it no longer needs. */
void FieldBattleResourcePreloader::rebuild_requests()
{
    start_delay = REBUILD_DELAY_UPDATES;
    LibBattleSetup new_plan;
    u8 flags = outfit_flags();
    new_plan.prepare(battle_id, battle_formation, battle_area, flags);
    request_count = request_capacity = BATTLE_PRELOAD_REQUEST_COUNT;

    if (request_state == FIELD_REQUEST_READING)
    {
        refresh_pending = 1;

        for (s32 i = 1; i < BATTLE_PRELOAD_REQUEST_COUNT; i++)
        {
            FieldPreloadRequest* request = &requests[i];

            if (resource_plan.get_file_key(i) != new_plan.get_file_key(i))
            {
                u32 byte_count = request->byte_capacity;
                u32 buffer_address = request->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, request->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }
        }
    }
    else
    {
        reconcile_requests(&new_plan);
        resource_plan.reset();
        resource_plan.prepare(battle_id, battle_formation, battle_area, flags);
        skip_finished_requests();
    }
}

/**
 * @brief Select the battle to preload and list its files.
 * @param id Battle id.
 * @param area Battle area.
 * @param formation Enemy formation.
 * @param tutorial Battle tutorial, or -1 for none.
 * @param with_music Whether to preload the start of the battle music too.
 */
void FieldBattleResourcePreloader::select_battle(s32 id, s32 area, u8 formation, s8 tutorial, bool with_music)
{
    battle_id = id;
    battle_area = area;
    battle_formation = formation;
    include_music = with_music;
    tutorial_id = tutorial;
    rebuild_requests();
}

/**
 * @brief Have the map loaders give up their buffers.
 * @param preloader Battle preloader that wants to read.
 * @return True when one just freed its buffers, so the battle's files have to wait.
 */
static inline bool release_map_loaders(FieldBattleResourcePreloader* preloader)
{
    FieldResourceLoaderList* loaders = static_cast<FieldResourceLoaderList*>(preloader->owner);
    FieldListLinks* link = loaders->list_head();
    bool must_wait = false;

    for (;;)
    {
        link = link->next;

        if (loaders->list_head() == link)
        {
            break;
        }

        FieldResourceLoadTask* loader = static_cast<FieldResourceLoadTask*>(link);

        if (loader->get_load_kind() == FIELD_LOAD_KIND_CONTEXT && preloader != loader && loader->poll_request_release() == FIELD_RELEASE_FREED)
        {
            must_wait = true;
        }
    }

    return must_wait;
}

/**
 * @brief Read the next file when nothing else is loading and there is enough memory.
 * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
 */
void FieldBattleResourcePreloader::update_requests(s32 must_wait)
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
            FieldResourcePreloader::update_requests(must_wait);
        }

        return;
    }

    if (flags->menu_open)
    {
        if (request_state == FIELD_REQUEST_RECLAIMING)
        {
            FieldResourcePreloader::update_requests(must_wait);
            return;
        }

        if (request_state == FIELD_REQUEST_READING)
        {
            must_wait = 1;
        }
        else
        {
            return;
        }
    }

    if (request_state == FIELD_REQUEST_IDLE && must_wait == 0)
    {
        if (context->sounds->music_delay > 0.0f)
        {
            return;
        }

        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            return;
        }

        if (resident_sound_bank_set_is_loading(g_field_context_ref->context->sound_banks))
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

            if (release_map_loaders(this))
            {
                return;
            }
        }

        if (lib_largest_free_block() < MIN_FREE_MEMORY_TO_READ)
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

            FieldPreloadRequest* request = &requests[current_request];
            request->buffer_base = reinterpret_cast<u32>(buffer);
            request->borrows_buffer = 0;
        }

        start_current_read();
        return;
    }

    FieldResourcePreloader::update_requests(must_wait);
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
#include "overlays/1070-00/ReadFileDataMethods.h"
#include "overlays/1070-00/resource_loader_allocate.h"
