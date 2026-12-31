#include "overlays/1067-00/ReadBattleData.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/ReadFileData.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/resident_data.h"
#include "main/sound_set.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/transitions.h"

#define REBUILD_DELAY_UPDATES 30
#define MUSIC_BUFFER_SIZE 0x9C000
#define MIN_FREE_MEMORY_TO_READ 0x177000
#define BATTLE_REQUEST_KIND 3

/** @brief Clear the field context's pointer to this object, then destroy it. */
FieldBattleResourcePreloader::~FieldBattleResourcePreloader()
{
    ResidentContext* context = g_field_context_ref->context;

    if (this == context->battle_preloader)
    {
        context->battle_preloader = 0;
    }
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

        requests[i].reset_request();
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
    u32 bits = 0;
    u32 options = g_field_context_ref->context->battle_options;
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

    if (request_state == FIELD_REQUEST_READING)
    {
        if (resource_reads_busy())
        {
            return;
        }

        FieldPreloadRequest* request = &requests[current_request];

        if (!request->cancel_pending)
        {
            request->read_complete = 1;
        }
        else
        {
            request->read_complete = 0;
            request->cancel_pending = 0;
        }

        if (refresh_pending)
        {
            refresh_pending = 0;
            u8 flags = outfit_flags();
            LibBattleSetup new_plan;
            new_plan.prepare(battle_id, battle_formation, battle_area, flags);
            reconcile_requests(&new_plan);
            resource_plan.reset();
            resource_plan.prepare(battle_id, battle_formation, battle_area, flags);
        }

        skip_finished_requests();
    }

    callback_ready = 0;
}

/**
 * @brief Point a request at another file.
 * @param index Request index.
 * @param file_key File to read.
 * @param size Bytes to read, or -1 for the whole file.
 */
inline void FieldBattleResourcePreloader::set_request(s32 index, s32 file_key, s32 size)
{
    FieldPreloadRequest* request = &requests[index];
    request->file_key = file_key;

    if (size <= 0)
    {
        request->set_capacity(resident_get_resource_size(g_resource_archive, request->file_key));
    }
    else
    {
        request->set_capacity(size);
    }

    request->slot_index = index;
    request->kind = BATTLE_REQUEST_KIND;
    request->is_unaligned = 1;
    request->read_complete = 0;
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
            request->cancel_pending = 0;
            continue;
        }

        if (i == LibBattleSetup::PREPARED_MUSIC && !include_music)
        {
            request->release();
            request->is_loaded = 1;
            continue;
        }

        if (new_plan->get_file_key(i) == -1)
        {
            request->release();
            request->is_loaded = 1;
            // The original also looks up the old file here and ignores it.
            resource_plan.get_file_key(i);
            continue;
        }

        request->is_loaded = 0;

        if (resource_plan.get_file_key(i) != new_plan->get_file_key(i))
        {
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

/**
 * @brief Cancel a request's read; its data doesn't count even when it still arrives.
 * @param request Request to cancel.
 */
static inline void cancel_read(FieldPreloadRequest* request)
{
    u32 byte_count = request->byte_capacity;
    u32 buffer_address = request->buffer_address();
    resident_cancel_resource_requests(g_resource_queue, request->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
    request->read_complete = 0;
    request->cancel_pending = 1;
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
        callback_ready = 1;

        for (s32 i = 1; i < BATTLE_PRELOAD_REQUEST_COUNT; i++)
        {
            FieldPreloadRequest* request = &requests[i];

            if (resource_plan.get_file_key(i) != new_plan.get_file_key(i))
            {
                cancel_read(request);
            }
            else
            {
                u32 byte_count = request->byte_capacity;
                u32 buffer_address = request->buffer_address();
                request->request_address = resident_find_resource_request(g_resource_queue, request->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);

                if (request->request_address)
                {
                    callback_ready = 0;
                }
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
 * @return True when one still holds its buffers, so the battle's files have to wait.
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

        if (loader->get_load_kind() == FIELD_LOAD_KIND_CONTEXT && preloader != loader && loader->poll_request_release() == FIELD_RELEASE_STILL_HELD)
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
            if (!resource_reads_busy())
            {
                request_state = FIELD_REQUEST_COMPLETE;
            }
        }
        else
        {
            FieldResourcePreloader::update_requests(must_wait);
        }

        return;
    }

    if (flags->menu_open)
    {
        if (request_state == FIELD_REQUEST_RECLAIMING || request_state == FIELD_REQUEST_REMOVING)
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
        if (callback_ready)
        {
            return;
        }

        if (context->sounds->music_delay > 0.0f)
        {
            return;
        }

        if (resource_reads_busy())
        {
            return;
        }

        if (resident_sound_bank_set_is_loading(g_field_context_ref->context->sound_banks))
        {
            return;
        }

        if (current_request == 0)
        {
            if (start_delay > 0)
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

        FieldPreloadRequest* request = &requests[current_request];
        request->release_buffer();

        if (!request->buffer_address())
        {
            u32 byte_count = request->byte_capacity;
            FlushCache(0);
            void* buffer = lib_allocate_highest(byte_count, 0x40);

            if (!buffer)
            {
                return;
            }

            request->buffer_base = reinterpret_cast<u32>(buffer);
            request->borrows_buffer = 0;
        }

        start_current_read();
        return;
    }

    if (request_state == FIELD_REQUEST_READING && must_wait == 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            cancel_read(&requests[i]);
        }

        current_request = 0;
        request_state = FIELD_REQUEST_CANCELLED;
        return;
    }

    FieldResourcePreloader::update_requests(must_wait);
}
