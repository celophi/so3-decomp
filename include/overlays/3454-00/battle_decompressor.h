#ifndef SO3_OVERLAYS_3454_00_BATTLE_DECOMPRESSOR_H
#define SO3_OVERLAYS_3454_00_BATTLE_DECOMPRESSOR_H

#include "types.h"
#include "main/main.h"
#include "main/decode_stream.h"
#include "overlays/lib/clip_region.h"
#include "overlays/3454-00/battle_allocation.h"

struct ResidentResourceHeader;

/** Packed data that is waiting to be unpacked, or already is. */
struct BattleDecompressionRequest
{
    u8 is_used : 1;
    u8 is_finished : 1;
    u8 owns_data : 1;
    u8 waits_for_memory : 1;
    u8 priority : 2;
    u8 is_started : 2;
    ResidentResourceHeader* source;
    s32 data;
    u32 serial;
    ResidentDecodeStream stream;
};

/** Unpacks battle files in the background, with vtable D_15E9E0 in main data. */
class BattleDecompressor : public LibListObject
{
public:
    enum
    {
        REQUEST_COUNT = 48,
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

    /** @brief Create the decompressor without requests. */
    BattleDecompressor();

    /** @brief Free the buffers the decompressor has allocated and take it off its list. */
    virtual ~BattleDecompressor();

    /**
     * @brief Report the list kind of the background decompressor.
     * @return List kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Decode queued data in the time left of the current field. The time is extended when little has been done for ten frames. */
    virtual void update();

    /** @brief Choose the unfinished request to decode next: lowest priority number first, then the oldest. */
    void choose_next_request();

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
     * @brief Find the first unused request.
     * @return Request number, or -1 if all are used.
     */
    s32 find_free_request()
    {
        BattleDecompressionRequest* request = requests;

        for (s32 i = 0; i < REQUEST_COUNT; i++)
        {
            if (!request->is_used)
            {
                return i;
            }

            request++;
        }

        return -1;
    }

    /**
     * @brief Queue data to be decoded in the background.
     * @param source Packed data.
     * @param destination Where to unpack it, or 0 to have a buffer allocated.
     * @param waits_for_memory Nonzero to try again when no buffer can be allocated, zero to give up.
     * @param priority Priority, 0 to 2; 0 comes first.
     * @return Request number, or -1 if all are used.
     */
    s32 queue_request(u32 source, s32 destination, s32 waits_for_memory, s32 priority);

    /** @brief Number the requests from 0 again in their old order, before the serial numbers run out. */
    void renumber_requests();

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

        BattleDecompressionRequest* request = &requests[index];
        request->is_used = 0;
#ifdef SO3_BATTLE_3253
        request_count--;
#endif
        s32 data = request->data;
        request->data = 0;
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

        BattleDecompressionRequest* request = &requests[index];

        if (!request->is_used)
        {
            return REQUEST_UNUSED;
        }

        if (!request->is_finished)
        {
            return REQUEST_NOT_FINISHED;
        }

        if (request->owns_data && request->data == 0)
        {
            return REQUEST_OUT_OF_MEMORY;
        }

        return REQUEST_READY;
    }

    /**
     * @brief Free the buffer the decompressor allocated for a request, if it did.
     * @param index Request number.
     */
    void free_data(s32 index)
    {
        BattleDecompressionRequest* request = &requests[index];

        if (request->owns_data && request->data != 0)
        {
            BATTLE_FREE(request->data, g_backgrounddecompress_cpp_name, 65);
            FlushCache(0);
            request->data = 0;
            request->owns_data = 0;
            request->waits_for_memory = 0;
        }
    }

    /**
     * @brief Free the data of a request and mark the request as unused.
     * @param index Request number.
     */
    void release_request(s32 index)
    {
        if (index >= REQUEST_COUNT || index < 0)
        {
            return;
        }

        BattleDecompressionRequest* request = &requests[index];

        if (request->is_used)
        {
            free_data(index);
            request->is_used = 0;

            if (current_request == index)
            {
                current_request = -1;
            }
        }
    }

    BattleDecompressionRequest requests[REQUEST_COUNT];
    s32 current_request;
    s32 slow_frames;
    u32 last_serial;
#ifdef SO3_BATTLE_3253
    u8 request_count;
#endif
};

#endif
