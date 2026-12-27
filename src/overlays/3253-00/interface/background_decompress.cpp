#include "overlays/3454-00/battle_decompressor.h"
#include "overlays/3253-00/battle_debug.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/system/debug_memory.h"

enum
{
    LINES_PER_FRAME = 525,
    LINES_PER_FIELD = 262,
    SLOW_FRAME_LIMIT = 10,
    LAST_SERIAL = 0x7FFFFF6B
};

/** @brief Decode queued data in the time left of the current field. The time is extended when little has been done for ten frames. */
void BattleDecompressor::update()
{
    u32 limit;
    s32 missing_size = 0;
    bool is_out_of_memory = false;

    if (*((u8*)resident_get_system() + 0x14C04) != 0)
    {
        limit = (TIMER0_COUNT / LINES_PER_FRAME + 1) * LINES_PER_FRAME - 40;
    }
    else
    {
        limit = (TIMER0_COUNT / LINES_PER_FIELD + 1) * LINES_PER_FIELD - 20;
    }

    TIMER0_COUNT;
    s32 decoded_size = 0;

    if (slow_frames >= SLOW_FRAME_LIMIT)
    {
        limit *= 2;
    }

    if (current_request == -1)
    {
        choose_next_request();
    }

    while (true)
    {
        if (TIMER0_COUNT >= limit || current_request == -1)
        {
            break;
        }

        ResidentDecodeObject* decoder = (ResidentDecodeObject*)resident_system_get_unk1398d((ResidentSystem*)resident_get_system());
        BattleDecompressionRequest* request = &requests[current_request];

        if (request->is_started == 0)
        {
            ResidentResourceHeader* source = request->source;

            if (request->data == 0)
            {
                request->data = g_battle->app->allocate_low_block(source->decoded_size, 0x80);
                FlushCache(0);
                request->owns_data = 1;

                if (request->data == 0)
                {
                    if (request->waits_for_memory == 0)
                    {
                        request->is_finished = 1;
                        current_request = -1;
                    }

                    missing_size = source->decoded_size;
                    is_out_of_memory = true;
                    continue;
                }
            }

            if (resident_start_stream_decode(decoder, &request->stream, source, (u8*)request->data, 0) == 0)
            {
                debug_report_error(420, g_backgrounddecompress_cpp_name, 0x186B1, source->decoded_size, 0, 0, 0);
                debug_show_errors(g_display);
            }

            request->is_started++;
        }

        s32 size = (limit - TIMER0_COUNT - 1) * 0xC00;

        if (size <= 0)
        {
            size = 0xC00;
        }

        if (resident_continue_stream_decode(decoder, &request->stream, size) != 0)
        {
            request->is_finished = 1;
            choose_next_request();
        }

        decoded_size += size;
    }

    if (current_request != -1 && decoded_size <= 0x6000)
    {
        slow_frames++;
    }
    else
    {
        slow_frames = 0;
    }

    if (g_battle->app->shows_debug_texts == 0)
    {
        return;
    }

    if (decoded_size > 0)
    {
        char message[0x80];
        battle_place_debug_print(100.0f, 428.0f);
        sprintf(message, g_dcp_format, request_count, decoded_size);
        g_screen_text->print(message);
    }

    if (is_out_of_memory)
    {
        char message[0x80];
        battle_place_debug_print(200.0f, 410.0f);
        sprintf(message, g_dcp_err_byte_format, missing_size);
        g_screen_text->print(message);
    }
}

/** @brief Choose the unfinished request to decode next: lowest priority number first, then the oldest. */
void BattleDecompressor::choose_next_request()
{
    for (s32 priority = 0; priority < PRIORITY_COUNT; priority++)
    {
        BattleDecompressionRequest* request = requests;
        s32 index = 0;
        s32 best_index = -1;
        u32 lowest_serial = LAST_SERIAL + 1;

        for (; index < REQUEST_COUNT; index++)
        {
            if (request->priority == priority && request->is_used && request->is_finished == 0)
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

/**
 * @brief Take the data out of a finished request and mark the request as unused.
 * @param index Request number.
 * @return Data, or 0 for a bad number.
 */
s32 BattleDecompressor::take_data(s32 index)
{
    return remove_data(index);
}

/**
 * @brief Return the state of a request.
 * @param index Request number.
 * @return One of the RequestState values.
 */
s32 BattleDecompressor::get_request_state(s32 index)
{
    return find_request_state(index);
}

/**
 * @brief Queue data to be decoded in the background.
 * @param source Packed data.
 * @param destination Where to unpack it, or 0 to have a buffer allocated.
 * @param waits_for_memory Nonzero to try again when no buffer can be allocated, zero to give up.
 * @param priority Priority, 0 to 2; 0 comes first.
 * @return Request number, or -1 if all are used.
 */
s32 BattleDecompressor::queue_request(u32 source, s32 destination, s32 waits_for_memory, s32 priority)
{
    s32 index = find_free_request();

    if (index == -1)
    {
        return -1;
    }

    BattleDecompressionRequest* request = &requests[index];
    request->is_used = 1;
    request->is_finished = 0;
    request->owns_data = 0;
    request->waits_for_memory = waits_for_memory;
    request->priority = priority;
    request->is_started = 0;
    request->source = (ResidentResourceHeader*)source;
    request->data = destination;
    last_serial++;

    if ((s64)last_serial >= LAST_SERIAL)
    {
        renumber_requests();
    }

    request->serial = last_serial;
    request_count++;
    return index;
}

/** @brief Number the requests from 0 again in their old order, before the serial numbers run out. */
void BattleDecompressor::renumber_requests()
{
    last_serial = 0;
    u32 previous_serial = 0;

    for (s32 i = 0; i < REQUEST_COUNT; i++)
    {
        BattleDecompressionRequest* oldest = 0;
        BattleDecompressionRequest* request = requests;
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

/** @brief Free the buffers the decompressor has allocated and take it off its list. */
BattleDecompressor::~BattleDecompressor()
{
    for (s32 i = 0; i < REQUEST_COUNT; i++)
    {
        free_data(i);
    }
}

/** @brief Create the decompressor without requests. */
BattleDecompressor::BattleDecompressor()
{
    memset(requests, 0, sizeof(requests));
    current_request = -1;
    last_serial = 0;
    slow_frames = 0;
    request_count = 0;
}
