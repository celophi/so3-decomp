#include "overlays/3253-00/battle_debug.h"
#include "overlays/3454-00/battle_data_read_manager.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"

enum
{
    REQUEST_TAG = 0x80000100,
    LAST_READ_SERIAL = 0x7FFFFF6B
};

/** @brief Move the read requests on: start one file at a time, then unpack those that ask for it. */
void BattleDataReadManager::update()
{
    if (is_paused)
    {
        return;
    }

    if (current_request == -1)
    {
        choose_next_request();
    }

    is_out_of_memory = 0;

    for (s32 i = 0; i < REQUEST_COUNT; i++)
    {
        BattleDataReadRequest* request = &requests[i];

        switch (request->step)
        {
        case BattleDataReadRequest::STEP_WAITING:
            if (i == current_request && !resident_update_resource_queue(g_resource_queue))
            {
                if (g_battle->app->shows_debug_texts != 0)
                {
                    g_screen_text->print(g_read_set_drm_text);
                }

                if (start_current_request())
                {
                    request->step++;
                }
            }

            break;

        case BattleDataReadRequest::STEP_READING:
            if (is_reading && !resident_find_resource_request(g_resource_queue, request->file_key, request->data, resource_request_tag, request->size, resource_request_kind))
            {
                is_reading = 0;
            }

            if (!is_reading)
            {
                if (!request->is_used)
                {
                    release_data(i);
                    request->step = BattleDataReadRequest::STEP_DONE;
                }
                else
                {
                    current_request = -1;
                    request->is_read = 1;

                    if (request->is_packed)
                    {
                        request->step = BattleDataReadRequest::STEP_QUEUE_DECOMPRESSION;
                    }
                    else
                    {
                        request->step = BattleDataReadRequest::STEP_DONE;
                        request->is_finished = 1;
                    }
                }
            }
            else if (g_battle->app->shows_debug_texts != 0)
            {
                g_screen_text->print(g_read_end_callback_wainting_text);
            }

            break;

        case BattleDataReadRequest::STEP_QUEUE_DECOMPRESSION:
            request->decompression = decompressor->queue_request(request->data, 0, 1, 1);

            if (request->decompression != -1)
            {
                request->step++;
            }

            break;

        case BattleDataReadRequest::STEP_DECOMPRESSING:
            if (decompressor->find_request_state(request->decompression) == BattleDecompressor::REQUEST_READY)
            {
                if (request->owns_data && request->data != 0)
                {
                    BATTLE_FREE(request->data, g_datareadmanager_cpp_name, 573);
                    request->data = 0;
                }

                request->is_finished = 1;
                request->step = BattleDataReadRequest::STEP_DONE;
            }

            break;
        }
    }

    if (g_battle->app->shows_debug_texts != 0 && is_out_of_memory)
    {
        battle_place_debug_print(48.0f, 410.0f);
        g_screen_text->print(g_drm_error_text);
    }
}

/**
 * @brief Queue a file to be read in the background.
 * @param file_key File key.
 * @param buffer Where to read it, or 0 to have a buffer allocated.
 * @param waits_for_memory Nonzero to try again when no buffer can be allocated, zero to give up.
 * @param is_packed Nonzero to have the file unpacked after it is read.
 * @param size Bytes to read, or 0 for the whole file.
 * @param file_offset Offset in the file to start at.
 * @param queue_priority Priority in the resource queue; lower values run first.
 * @param priority Priority in this reader, 0 to 2; 0 comes first.
 * @return Request number, or -1 if all are used.
 */
s32 BattleDataReadManager::queue_request(s32 file_key, s32 buffer, s32 waits_for_memory, s32 is_packed, s32 size, s32 file_offset, s32 queue_priority, s32 priority)
{
    s32 index = find_free_request();

    if (index == -1)
    {
        return -1;
    }

    BattleDataReadRequest* request = &requests[index];
    request->is_used = 1;
    request->is_finished = 0;
    request->is_read = 0;
    request->owns_data = 0;
    request->is_packed = is_packed;
    request->priority = priority;
    request->step = BattleDataReadRequest::STEP_WAITING;
    request->is_out_of_memory = 0;
    request->waits_for_memory = waits_for_memory;
    request->decompression = -1;
    request->file_key = file_key;
    last_serial++;

    if ((s64)last_serial >= LAST_READ_SERIAL)
    {
        renumber_requests();
    }

    request->serial = last_serial;
    request->data = buffer;

    if (size == 0)
    {
        request->size = resident_get_resource_size(g_resource_archive, file_key);
    }
    else
    {
        request->size = size;
    }

    request->queue_priority = queue_priority;
    request->file_offset = file_offset;
    request_count++;
    return index;
}

/** @brief Choose the file to read next: lowest priority number first, then the oldest. */
void BattleDataReadManager::choose_next_request()
{
    for (s32 i = 0; i < PRIORITY_COUNT; i++)
    {
        BattleDataReadRequest* request = requests;
        s32 index = 0;
        s32 best_index = -1;
        u32 lowest_serial = LAST_READ_SERIAL + 1;

        for (; index < REQUEST_COUNT; index++)
        {
            if (request->priority == i && request->is_used && !request->is_finished && !request->is_read)
            {
                u32 serial = request->serial;

                if (serial < lowest_serial)
                {
                    lowest_serial = serial;
                    best_index = index;
                }
            }

            request++;
        }

        if (best_index >= 0)
        {
            current_request = best_index;
            return;
        }
    }

    current_request = -1;
}

/** @brief Number the requests from 0 again in their old order, before the serial numbers run out. */
void BattleDataReadManager::renumber_requests()
{
    last_serial = 0;
    u32 previous_serial = 0;

    for (s32 i = 0; i < REQUEST_COUNT; i++)
    {
        BattleDataReadRequest* oldest = 0;
        BattleDataReadRequest* request = requests;
        // TODO: My guess is that this should start at the highest serial number; the original starts at the request count.
        u32 lowest_serial = REQUEST_COUNT;

        for (s32 index = 0; index < REQUEST_COUNT; index++)
        {
            if (request->is_used)
            {
                u32 serial = request->serial;

                if (serial <= lowest_serial && previous_serial < serial)
                {
                    lowest_serial = serial;
                    oldest = request;
                }
            }

            request++;
        }

        if (oldest != 0)
        {
            previous_serial = oldest->serial;
            oldest->serial = last_serial++;
        }
    }
}

/**
 * @brief Note that the resource queue has finished the current file.
 * @param value Notification value; unused.
 */
void BattleDataReadManager::on_packet_complete(u32 value)
{
    is_reading = 0;
}

/**
 * @brief Allocate the buffer of the current request if needed and pass the request to the resource queue.
 * @return 1 if the read has started, otherwise 0.
 */
s32 BattleDataReadManager::start_current_request()
{
    s32 is_queued;
    BattleDataReadRequest* request = &requests[current_request];

    if (request->data == 0)
    {
        request->data = g_battle->app->allocate_low_block(request->size, 0x80);
        FlushCache(0);

        if (request->data == 0)
        {
            if (!request->waits_for_memory)
            {
                request->is_out_of_memory = 1;
                request->is_finished = 1;
                request->step = BattleDataReadRequest::STEP_DONE;
                current_request = -1;
            }

            is_out_of_memory = 1;
            return 0;
        }

        request->owns_data = 1;
    }

    resource_request_tag = REQUEST_TAG + current_request;
    s32 file_offset = request->file_offset;

    if (file_offset == 0)
    {
        is_queued = resident_queue_resource_request(g_resource_queue, request->file_key, (void*)request->data, resource_request_tag, request->queue_priority, 0, request->size, 0, RESIDENT_REQUEST_READ);
        resource_request_kind = RESIDENT_REQUEST_READ;
    }
    else
    {
        is_queued = resident_queue_resource_range_request(g_resource_queue, request->file_key, (void*)request->data, file_offset, request->size, resource_request_tag, request->queue_priority, 0);
        resource_request_kind = RESIDENT_REQUEST_READ_RANGE;
    }

    if (is_queued == 0)
    {
        is_reading = 0;
        return 0;
    }

    is_reading = 1;
    return 1;
}

/**
 * @brief Take the data out of a finished request and mark the request as unused.
 * @param index Request number.
 * @return Data, or 0 for a bad number.
 */
s32 BattleDataReadManager::take_data(s32 index)
{
    return remove_data(index);
}

/**
 * @brief Return the state of a request.
 * @param index Request number.
 * @return One of the RequestState values.
 */
s32 BattleDataReadManager::get_request_state(s32 index)
{
    if (index >= REQUEST_COUNT || index < 0)
    {
        return REQUEST_BAD_NUMBER;
    }

    BattleDataReadRequest* request = &requests[index];
    s32 is_used = request->is_used;

    if (!is_used)
    {
        return REQUEST_UNUSED;
    }

    if (!is_used || !request->is_finished)
    {
        return REQUEST_NOT_FINISHED;
    }

    return request->is_out_of_memory ? REQUEST_OUT_OF_MEMORY : REQUEST_READY;
}

/**
 * @brief Cancel a request and free its data. A file that is being read is freed later by the update.
 * @param index Request number.
 */
void BattleDataReadManager::cancel_request(s32 index)
{
    if (index >= REQUEST_COUNT || index < 0)
    {
        return;
    }

    BattleDataReadRequest* request = &requests[index];

    if (request->is_used)
    {
        bool can_release = true;
        request->is_used = 0;

        if (current_request == index)
        {
            current_request = -1;

            if (is_reading == 1)
            {
                resident_cancel_resource_requests(g_resource_queue, request->file_key, request->data, resource_request_tag, request->size, resource_request_kind);
                is_reading = 0;
                can_release = false;
            }
        }

        if (can_release)
        {
            release_data(index);
            request->step = BattleDataReadRequest::STEP_DONE;
        }
    }
}

/** @brief Free the data of all requests and start again with an empty list. */
void BattleDataReadManager::reset()
{
    for (s32 i = 0; i < REQUEST_COUNT; i++)
    {
        release_data(i);
    }

    memset(requests, 0, sizeof(requests));
    current_request = -1;
    last_serial = 0;
    is_reading = 0;
    is_paused = 0;
    request_count = 0;
}

/** @brief Free the data of all requests. */
BattleDataReadManager::~BattleDataReadManager()
{
    for (s32 i = 0; i < REQUEST_COUNT; i++)
    {
        release_data(i);
    }
}

/**
 * @brief Create the file reader without requests.
 * @param decompressor Decompressor used for files that have to be unpacked.
 */
BattleDataReadManager::BattleDataReadManager(BattleDecompressor* decompressor)
{
    memset(requests, 0, sizeof(requests));
    current_request = -1;
    last_serial = 0;
    is_reading = 0;
    is_paused = 0;
    request_count = 0;
    this->decompressor = decompressor;
}
