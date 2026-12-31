// TODO: the older Field build writes these methods out again in every file that uses a loader class, and all three loader
// classes have the same ones, so they were probably one class template in "ReadFileData.h". Until that's settled, a file
// defines the FIELD_LOADER macros used below and includes this once for each class it needs.

/** @brief Read the current request's file into its buffer, and watch the request state on the debug screen. */
void FIELD_LOADER::start_current_read()
{
    FIELD_LOADER_REQUEST* record = &requests[current_request];

    if (record->buffer_address())
    {
        FieldCallback* callback = this;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), FIELD_RESOURCE_READ_TAG, request_priority, callback, submitted_byte_count, 0, RESIDENT_REQUEST_READ);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
        u32 read_byte_count = record->byte_capacity;
        printf(FIELD_LOADER_READ_MESSAGE, record->file_key, record->buffer_address(), (u8*)record->buffer_address() + read_byte_count, read_byte_count);

        if (debug_watch != -1)
        {
            g_field_context_ref->context->debug_state->remove_watch(debug_watch);
        }

        debug_watch = g_field_context_ref->context->debug_state->add_watch(FIELD_LOADER_WATCH_NAME, &request_state, sizeof(request_state));
        request_state = FIELD_REQUEST_READING;
    }
}

#ifndef FIELD_LOADER_ADVANCE_LAST
#include "overlays/1070-00/resource_loader_advance.h"
#endif

/** @brief Release the request buffers, delete the requests and drop the debug screen watch. */
FIELD_LOADER::~FIELD_LOADER()
{
    if (requests)
    {
        release_requests();
        delete[] requests;
        requests = 0;
    }

    if (debug_watch != -1)
    {
        g_field_context_ref->context->debug_state->remove_watch(debug_watch);
    }
}

/**
 * @brief Advance the requests' reads, or handle a cancellation or removal.
 * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
 */
void FIELD_LOADER::update_requests(s32 must_wait)
{
    switch (request_state)
    {
    case FIELD_REQUEST_IDLE:
        if (!must_wait && requests)
        {
            FlushCache(0);
            FIELD_LOADER_REQUEST* record = &requests[current_request];
            void* buffer = FIELD_LOADER_ALLOCATE(record->byte_capacity + 0x80, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->borrows_buffer = 0;
                start_current_read();
            }
        }

        break;
    case FIELD_REQUEST_READING:
        if (must_wait == 1)
        {
            for (s32 i = 0; i < request_count; i++)
            {
                FIELD_LOADER_REQUEST* record = &requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }

            request_state = FIELD_REQUEST_CANCELLED;
        }
        else
        {
            FIELD_LOADER_REQUEST* record = &requests[current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0))
            {
                on_notify(0);
            }
        }

        break;
    case FIELD_REQUEST_CANCELLED:
        if (!must_wait)
        {
            start_current_read();
        }

        break;
    case FIELD_REQUEST_RECLAIMING:
    {
        bool done = true;
        FIELD_LOADER_REQUEST* records = requests;

        for (s32 i = 0; i < request_count; i++)
        {
            FIELD_LOADER_REQUEST* record = &records[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            done = false;
        }

        if (done)
        {
            for (s32 i = 0; i < request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            current_request = 0;
            request_state = FIELD_REQUEST_IDLE;
            printf(FIELD_LOADER_RECLAIMED_MESSAGE);
        }

        break;
    }
    case FIELD_REQUEST_REMOVING:
    {
        bool done = true;
        FIELD_LOADER_REQUEST* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            done = false;
        }

        if (done)
        {
            if (owner)
            {
                lib_object_detach_owner(this);
            }

            release();
            printf(FIELD_LOADER_REMOVED_MESSAGE);
        }

        break;
    }
    }

    advance_requests();
}

/**
 * @brief Cancel the reads, or release the buffers once no read is pending.
 * @return One if a buffer was released, two if a buffer is still in use, otherwise zero.
 */
s32 FIELD_LOADER::poll_request_release()
{
    s32 result = 0;
    FIELD_LOADER_REQUEST* records = requests;

    switch (request_state)
    {
    case FIELD_REQUEST_READING:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            const FIELD_LOADER_REQUEST* record = records + i;

            if (!record->borrows_buffer)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }
        }

        request_state = FIELD_REQUEST_RECLAIMING;
        break;
    }
    case FIELD_REQUEST_RECLAIMING:
        break;
    case FIELD_REQUEST_CANCELLED:
        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            break;
        }
    default:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FIELD_LOADER_REQUEST* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < request_capacity; i++)
        {
            records[i].release_buffer();
        }

        request_state = FIELD_REQUEST_IDLE;
        current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FIELD_LOADER_REQUEST* record = records + i;

            if (record->buffer_address())
            {
                result = 2;
                break;
            }
        }
    }

    if (result == 1)
    {
        printf(FIELD_LOADER_RELEASED_MESSAGE);
    }

    return result;
}

/**
 * @brief Remove the loader now, or cancel its reads and leave the removal to update_requests.
 * @return One when the loader was removed, otherwise zero.
 */
s32 FIELD_LOADER::request_removal()
{
    if (request_state != FIELD_REQUEST_READING)
    {
        if (owner)
        {
            lib_object_detach_owner(this);
        }

        release();
        printf(FIELD_LOADER_DELETED_MESSAGE);
        return 1;
    }

    FIELD_LOADER_REQUEST* record = requests;

    for (s32 i = 0; i < request_count; i++, record++)
    {
        const FIELD_LOADER_REQUEST* entry = record;

        if (!entry->borrows_buffer)
        {
            u32 byte_count = entry->byte_capacity;
            u32 buffer_address = entry->buffer_address();
            resident_cancel_resource_requests(g_resource_queue, entry->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
        }
    }

    request_state = FIELD_REQUEST_REMOVING;
    return 0;
}

/** @brief Release the buffer of every request. */
void FIELD_LOADER::release_requests()
{
    for (s32 index = 0; index < request_capacity; index++)
    {
        requests[index].release_buffer();
    }
}

/**
 * @brief Note that the current read finished.
 * @param arg Callback argument; unused.
 */
void FIELD_LOADER::on_notify(void* arg)
{
    callback_ready = 1;
}

#ifdef FIELD_LOADER_ADVANCE_LAST
#include "overlays/1070-00/resource_loader_advance.h"
#endif
