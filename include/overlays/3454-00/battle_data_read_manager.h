#ifndef SO3_OVERLAYS_3454_00_BATTLE_DATA_READ_MANAGER_H
#define SO3_OVERLAYS_3454_00_BATTLE_DATA_READ_MANAGER_H

#include "types.h"
#include "main/main.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/3454-00/battle_allocation.h"
#include "overlays/3454-00/battle_decompressor.h"

/** File that is waiting to be read, or already is. */
struct BattleDataReadRequest
{
    /** Values of step. */
    enum Step
    {
        STEP_WAITING = 0,
        STEP_READING = 1,
        STEP_QUEUE_DECOMPRESSION = 2,
        STEP_DECOMPRESSING = 3,
        STEP_DONE = 4
    };

    u8 is_used : 1;
    u8 is_finished : 1;
    u8 is_read : 1;
    u8 owns_data : 1;
    u8 is_packed : 1;
    u8 is_out_of_memory : 1;
    u8 waits_for_memory : 1;
    u8 unk00_7 : 1;
    u8 priority : 2;
    u8 step : 3;
    u8 unk01_5 : 3;
    s16 decompression;
    u16 file_key;
    u32 serial;
    u32 data;
    u32 size;
    s32 queue_priority;
    s32 file_offset;
};

/** Reads battle files in the background and has them unpacked, with vtable D_15EA00 in main data. */
class BattleDataReadManager : public LibListObject, public LibDmaCallbacks
{
public:
    enum
    {
        REQUEST_COUNT = 56,
        PRIORITY_COUNT = 3
    };

    enum RequestState
    {
        REQUEST_READY = 0,
        REQUEST_BAD_NUMBER = 1,
        REQUEST_UNUSED = 2,
        REQUEST_NOT_FINISHED = 3,
        REQUEST_OUT_OF_MEMORY = 4
    };

    /**
     * @brief Create the file reader without requests.
     * @param decompressor Decompressor used for files that have to be unpacked.
     */
    BattleDataReadManager(BattleDecompressor* decompressor);

    /** @brief Free the data of all requests. */
    virtual ~BattleDataReadManager();

    /** @brief Move the read requests on: start one file at a time, then unpack those that ask for it. */
    virtual void update();

    /**
     * @brief Note that the resource queue has finished the current file.
     * @param value Notification value; unused.
     */
    virtual void on_packet_complete(u32 value);

    /**
     * @brief Find the first request that is neither used nor in progress. The debug build doesn't look at the progress.
     * @return Request number, or -1 if there is none.
     */
    s32 find_free_request()
    {
        BattleDataReadRequest* request = requests;

        for (s32 i = 0; i < REQUEST_COUNT; i++, request++)
        {
            if (!request->is_used)
            {
#ifdef SO3_BATTLE_3253
                return i;
#else
                s32 step = request->step;

                if (step <= BattleDataReadRequest::STEP_WAITING || step >= BattleDataReadRequest::STEP_DONE)
                {
                    return i;
                }
#endif
            }
        }

        return -1;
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
    s32 queue_request(s32 file_key, s32 buffer, s32 waits_for_memory, s32 is_packed, s32 size, s32 file_offset, s32 queue_priority, s32 priority);

    /** @brief Choose the file to read next: lowest priority number first, then the oldest. */
    void choose_next_request();

    /** @brief Number the requests from 0 again in their old order, before the serial numbers run out. */
    void renumber_requests();

    /**
     * @brief Allocate the buffer of the current request if needed and pass the request to the resource queue.
     * @return 1 if the read has started, otherwise 0.
     */
    s32 start_current_request();

    /**
     * @brief Take the data out of a finished request and mark the request as unused.
     * @param index Request number.
     * @return Data, or 0 for a bad number.
     */
    s32 take_data(s32 index);

    /**
     * @brief Return the state of a request.
     * @param index Request number.
     * @return One of the RequestState values.
     */
    s32 get_request_state(s32 index);

    /**
     * @brief Take the data out of a finished request and mark the request as unused; the inlined form of take_data.
     * @param index Request number.
     * @return Data, or 0 for a bad number.
     */
    s32 remove_data(s32 index)
    {
        if (index >= REQUEST_COUNT || index < 0)
        {
            return 0;
        }

        BattleDataReadRequest* request = &requests[index];
        request->is_used = 0;
#ifdef SO3_BATTLE_3253
        request_count--;
#endif
        s32 decompression = request->decompression;

        if (decompression == -1)
        {
            s32 data = request->data;
            request->data = 0;
            return data;
        }

        s32 data = decompressor->remove_data(decompression);
        request->decompression = -1;
        return data;
    }

    /**
     * @brief Return the state of a request; the inlined form of get_request_state.
     * @param index Request number.
     * @return One of the RequestState values.
     */
    s32 find_request_state(s32 index)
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

        if (request->is_out_of_memory)
        {
            return REQUEST_OUT_OF_MEMORY;
        }

        return REQUEST_READY;
    }

    /**
     * @brief Cancel a request and free its data. A file that is being read is freed later by the update.
     * @param index Request number.
     */
    void cancel_request(s32 index);

    /** @brief Free the data of all requests and start again with an empty list. */
    void reset();

    /**
     * @brief Free the data of a request, and what the decompressor made of it.
     * @param index Request number.
     */
    void release_data(s32 index)
    {
        BattleDataReadRequest* request = &requests[index];

        if (request->owns_data && request->data != 0)
        {
            BATTLE_FREE(request->data, g_datareadmanager_cpp_name, 65);
            request->data = 0;

            if (request->is_packed && request->decompression != -1)
            {
                decompressor->release_request(request->decompression);
            }

            request->owns_data = 0;
        }
    }

    BattleDataReadRequest requests[REQUEST_COUNT];
    BattleDecompressor* decompressor;
    u32 last_serial;
    u32 resource_request_tag;
    s32 current_request;
    u8 resource_request_kind;
    u8 is_paused;
    u8 is_reading;
#ifdef SO3_BATTLE_3253
    u8 request_count;
    u8 is_out_of_memory;
#endif
};

#endif
