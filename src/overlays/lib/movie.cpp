#include "include_asm.h"
#include "overlays/lib/sdk/libmpeg_003E6900.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/movie.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/widget_aggregate.h"
#include "main/resident_data.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/movie_player.h"
#include "main/heap.h"
#include "main/sound.h"
#include "main/sound_stream.h"
#include "main/stream_thread.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libkernl_00121940.h"
#include "clamp.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/indicators_inlines.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/marker_inlines.h"
#include "main/system.h"
#include "main/input.h"

/** @brief Stop the sound stream, or restore the volume, if the stream started either. */
void LibMovieStream::stop_sound()
{
    if (kind != 0 && unk31 != 0)
    {
        if (kind == LIB_MOVIE_STREAM_KIND_1)
        {
            resident_sound_stop_stream(sound);
        }
        else
        {
            resident_sound_restore_volume(sound);
        }
    }
}

/**
 * @brief Hand words of movie sound to the music stream, unless music is disabled.
 * @param sound Sound system.
 * @param data Words to write.
 * @param size Size in bytes.
 * @return Bytes taken; all of them when music is disabled.
 */
static inline s32 lib_movie_sound_write(ResidentSound* sound, const void* data, s32 size)
{
    if (sound->music_disabled)
    {
        return size;
    }

    return resident_stream_thread_write_words(sound->stream->thread, static_cast<const u32*>(data), size);
}

/**
 * @brief Append movie sound to the music stream, unless music is disabled.
 * @param sound Sound system.
 * @param data Data to append.
 * @param size Size in bytes.
 * @return Bytes taken; all of them when music is disabled.
 */
static inline s32 lib_movie_sound_append(ResidentSound* sound, const void* data, s32 size)
{
    if (sound->music_disabled)
    {
        return size;
    }

    return resident_stream_thread_append(sound->stream->thread, data, size);
}

/**
 * @brief Keep the movie's sound stream fed.
 * @return Bytes handed to the sound stream.
 */
s32 LibMovieStream::func_004144F0()
{
    if (!kind)
    {
        return 0;
    }

    s32 written = 0;
    s32 position = this->position;
    s32 fill = this->fill;
    s32 size = this->size;
    u8* read;
    u8* start = data;
    read = start + (size + (position - fill)) % size;
    s32 total = fill / 1024 * 1024;
    s32 first = data + this->size - read;

    first = first < total ? first : total;

    s32 second = total - first;

    if (kind == LIB_MOVIE_STREAM_KIND_1)
    {
        if (unk24 == 0)
        {
            unk24 = 0x14000;
        }

        LibMoviePlayer* player = this->player;

        if (player->decoder.state->current_frame == 0)
        {
            if (!unk33)
            {
                LibMovieDecoder* decoder = &player->decoder;
                LibMovieState* state = decoder->state;
                state->unk80B8 -= 8;
                state->unk80B8 = clamp_low(state->unk80B8, 0);
                unk33 = 1;
            }

            return 0;
        }

        if (first + second >= 0x400 && !unk31 && this->fill > unk24)
        {
            ResidentSound* sound = this->sound;

            if (!sound->music_disabled)
            {
                resident_stream_thread_request_2(sound->stream->thread, 0, (void*)resident_sound_set_stream_second_state, 0, 0);
            }

            unk31 = 1;
        }
    }
    else
    {
        if (unk24 == 0)
        {
            unk24 = 0x4800;
        }

        if ((first + second >= 0x400 && !unk31 && this->fill < unk24) || !this->player->decoder.get_picture_count())
        {
            return 0;
        }
    }

    if (first + second >= 0x400)
    {
        if (kind == LIB_MOVIE_STREAM_KIND_1)
        {
            if (!unk32)
            {
                unk32 = 1;

                ResidentSound* sound = g_sound;

                if (!sound->music_disabled)
                {
                    resident_stream_thread_reset_blocks(sound->stream->thread);
                }
            }

            written = lib_movie_sound_write(this->sound, read, first);

            if (second && written == first)
            {
                second = lib_movie_sound_write(this->sound, start, second);
                written += second;
            }
        }
        else
        {
            if (!unk31)
            {
                if (resident_sound_is_stream_state_set(this->sound))
                {
                    return 0;
                }

                u8* buffer = this->buffer->aligned_data();
                ResidentSound* sound = this->sound;
                s32 started;

                if (sound->music_disabled)
                {
                    started = 0;
                }
                else if (sound->current_music >= 0)
                {
                    started = 0;
                }
                else
                {
                    resident_stream_set_volume(sound->stream, 0, 0, 0, 0x7FFF);
                    sound->unk350 = 1;
                    started = resident_stream_thread_request_4(sound->stream->thread, 0, (void*)resident_sound_push_stream_answer, 0, (u32*)buffer, 0);
                }

                if (started)
                {
                    unk31 = 1;
                }
            }

            written = lib_movie_sound_append(this->sound, read, first);

            if (second && written == first)
            {
                written += lib_movie_sound_append(this->sound, start, second);
            }

            if (written == 0)
            {
                if (++unk28 >= 120)
                {
                    written = first + second;
                    unk28 = 0;
                }
            }
            else
            {
                unk28 = 0;
            }
        }
    }

    this->fill -= written;
    unk20 += written;
    return written;
}

/** Stream data libmpeg hands to a stream callback: the payload sits in the demultiplexer's ring. */
struct LibMpegStreamData
{
    s32 type;
    u8* header;
    u8* data;
    s32 length;
    s64 pts;
    s64 dts;
};

s32 func_00415D30(u8* first, s32 first_size, u8* second, s32 second_size, const u8* head, s32 head_size, const u8* body,
                             s32 body_size);

/**
 * @brief Split a stream's free space into the part up to the end of its ring and the part that wraps.
 * @param stream Stream to look at.
 * @param first Receives the start of the free space.
 * @param first_size Receives the size of the part before the end of the ring.
 * @param second Receives the start of the ring when the free space wraps, otherwise null.
 * @param second_size Receives the size of the wrapped part.
 */
static inline void movie_stream_free_space(LibMovieStream* stream, u8** first, s32* first_size, u8** second, s32* second_size)
{
    s32 free_size = stream->size - stream->fill;

    if (stream->size - stream->position >= free_size)
    {
        *first = stream->data + stream->position;
        *first_size = free_size;
        *second = 0;
        *second_size = 0;
    }
    else
    {
        *first = stream->data + stream->position;
        *first_size = stream->size - stream->position;
        *second = stream->data;
        *second_size = free_size - (stream->size - stream->position);
    }
}

/**
 * @brief Copy a packet's payload, minus its four-byte header, out of the demultiplexer's ring into a stream's ring.
 * @param stream Stream receiving the payload.
 * @param packet Packet from libmpeg.
 * @return One when the payload was copied, or zero when it didn't fit.
 */
static inline s32 movie_stream_write(LibMovieStream* stream, LibMpegStreamData* packet)
{
    LibMovieStreamBuffer* buffer = stream->buffer;
    s32 size = buffer->size;
    u8* head = packet->data + 4;
    u8* end = buffer->data + size;

    if (!(head < end))
    {
        head -= size;
    }

    s32 head_size = end - head;
    u8* body = buffer->data;
    s32 length = packet->length - 4;
    head_size = head_size < length ? head_size : length;
    s32 body_size = length - head_size;
    u8* first;
    s32 first_size;
    u8* second;
    s32 second_size;
    movie_stream_free_space(stream, &first, &first_size, &second, &second_size);
    s32 written = func_00415D30(first, first_size, second, second_size, head, head_size, body, body_size);
    stream->position = (stream->position + written) % stream->size;
    stream->fill += written;
    stream->total += written;
    return written > 0;
}

/**
 * @brief Stream callback for the second kind of sound stream: mark the stream's kind and take the payload.
 * @param mpeg libmpeg decoder; unused.
 * @param packet Stream data.
 * @param stream Stream the callback was registered for.
 * @return One when the payload was copied, or zero when it didn't fit.
 */
s32 func_004149B0(void* mpeg, LibMpegStreamData* packet, LibMovieStream* stream)
{
    stream->kind = 2;
    return movie_stream_write(stream, packet);
}

/**
 * @brief Stream callback for the first kind of sound stream: mark the stream's kind and take the payload.
 * @param mpeg libmpeg decoder; unused.
 * @param packet Stream data.
 * @param stream Stream the callback was registered for.
 * @return One when the payload was copied, or zero when it didn't fit.
 */
s32 func_00414AC0(void* mpeg, LibMpegStreamData* packet, LibMovieStream* stream)
{
    stream->kind = 1;
    return movie_stream_write(stream, packet);
}

// TODO: The constructor inlines reset, an ordinary function, so I think the unit was built with auto-inlining, as
// text_00419A70 seems to be. This scoped pragma stands in for it until the flags are settled.
#pragma push
#pragma auto_inline on

/** @brief Clear the stream's read state for a new movie. */
void LibMovieStream::reset()
{
    position = 0;
    fill = 0;
    size = LIB_MOVIE_STREAM_DATA_SIZE;
    total = 0;
    unk20 = 0;
    kind = 0;
    unk28 = 0;
    unk33 = 0;
    unk31 = 0;
    unk32 = 0;
}

/** @brief Free the data buffer. */
LibMovieStream::~LibMovieStream()
{
    delete data;
}

/** @brief Allocate the stream's data buffer and clear its state. */
LibMovieStream::LibMovieStream()
{
    unk08 = 0;
    kind = 0;
    unk24 = 0;
    unk28 = 0;
    data = new (0) u8[LIB_MOVIE_STREAM_DATA_SIZE];
    reset();
}
#pragma pop

/**
 * @brief Take up to a size from the buffer's fill.
 * @param size Bytes wanted.
 * @return Bytes taken.
 */
s32 LibMovieStreamBuffer::func_00414CE0(s32 size)
{
    s32 taken = fill < size ? fill : size;
    fill -= taken;
    return taken;
}

/**
 * @brief Add up to a size to the buffer's fill and advance its position, wrapping at its size.
 * @param size Bytes that arrived.
 * @return Bytes added.
 */
s32 LibMovieStreamBuffer::func_00414D30(s32 size)
{
    s32 space = this->size - fill;
    s32 added = space < size ? space : size;
    position = (position + added) % this->size;
    fill += added;
    return added;
}

/**
 * @brief Copy a header and a body into the two parts of a ring buffer's free space.
 * @param first Start of the free space.
 * @param first_size Size of the part before the end of the ring.
 * @param second Start of the ring, for the part that wraps.
 * @param second_size Size of the wrapped part.
 * @param head Header bytes.
 * @param head_size Header size.
 * @param body Body bytes.
 * @param body_size Body size.
 * @return Bytes written, or 0 when they don't fit.
 */
static inline s32 lib_ring_copy(u8* first, s32 first_size, u8* second, s32 second_size, const u8* head, s32 head_size, const u8* body,
                                s32 body_size)
{
    if (first_size + second_size < head_size + body_size)
    {
        return 0;
    }

    if (head_size >= first_size)
    {
        memcpy_guess(first, head, first_size);
        memcpy_guess(second, head + first_size, head_size - first_size);
        memcpy_guess(second + head_size - first_size, body, body_size);
    }
    else
    {
        s32 remaining = first_size - head_size;

        if (body_size >= remaining)
        {
            memcpy_guess(first, head, head_size);
            memcpy_guess(first + head_size, body, remaining);
            memcpy_guess(second, body + first_size - head_size, body_size - remaining);
        }
        else
        {
            memcpy_guess(first, head, head_size);
            memcpy_guess(first + head_size, body, body_size);
        }
    }

    return head_size + body_size;
}

/**
 * @brief Copy a video packet's payload out of the demultiplexer's ring into the decoder's ring and record its
 * timestamps.
 * @param mpeg Demultiplexer; unused.
 * @param packet Packet from libmpeg.
 * @param decoder Decoder receiving the payload.
 * @return One when the payload was copied, or zero when it didn't fit.
 */
s32 func_00414DB0(void* mpeg, LibMpegStreamData* packet, LibMovieDecoder* decoder)
{
    LibMovieStreamBuffer* buffer = &decoder->input;
    s32 size = buffer->size;
    u8* end;
    u32 head_size;
    u8* body;
    u32 length;
    s32 body_size;
    s32 first_size;
    s32 second_size;
    u8* first;
    u8* second;
    u8* first_uncached;
    u8* head;
    u8* second_uncached;

    head = packet->data;
    end = buffer->data + size;
    head_size = end - head;
    body = buffer->data;
    length = packet->length;
    head_size = head_size < length ? head_size : length;
    body_size = length - head_size;
    decoder->func_00417E50(&first, &first_size, &second, &second_size);
    first_uncached = (u8*)((u32)first | UNCACHED_SEGMENT);
    second_uncached = (u8*)((u32)second | UNCACHED_SEGMENT);
    s32 written = lib_ring_copy(first_uncached, first_size, second_uncached, second_size, head, head_size, body, body_size);

    if (written > 0)
    {
        decoder->add_timestamp(packet->pts, packet->dts, first, written);
    }

    decoder->func_00417D30(written);
    return written > 0;
}

/** libmpeg's timestamp callback data. */
struct LibMpegTimeStampData
{
    s32 type;
    u8 unk04[4];
    s64 pts;
    s64 dts;
};

/**
 * @brief libmpeg callback that supplies the timestamps of the data the IPU is decoding.
 * @param mpeg libmpeg decoder; unused.
 * @param data Timestamp callback data that receives the timestamps.
 * @param user Decoder the callback was registered for.
 * @return Always 1.
 */
s32 func_00414FB0(void* mpeg, void* data, void* user)
{
    LibMpegTimeStampData* timestamps = static_cast<LibMpegTimeStampData*>(data);
    LibMovieTimeStamp stamp;
    static_cast<LibMovieDecoder*>(user)->func_004166F0(&stamp);
    timestamps->pts = stamp.pts;
    timestamps->dts = stamp.dts;
    return 1;
}

/**
 * @brief libmpeg callback that restarts the IPU's DMA from the decoder's saved state.
 * @param mpeg libmpeg decoder; unused.
 * @param data Callback data; unused.
 * @param user Decoder the callback was registered for.
 * @return Always 1.
 */
s32 func_00414FF0(void* mpeg, void* data, void* user)
{
    static_cast<LibMovieDecoder*>(user)->func_00416D60();
    return 1;
}

/**
 * @brief libmpeg callback that stops the IPU's DMA and saves its state in the decoder.
 * @param mpeg libmpeg decoder; unused.
 * @param data Callback data; unused.
 * @param user Decoder the callback was registered for.
 * @return Always 1.
 */
s32 func_00415010(void* mpeg, void* data, void* user)
{
    static_cast<LibMovieDecoder*>(user)->func_00417460();
    return 1;
}

/**
 * @brief libmpeg background callback; nothing to do.
 * @param mpeg libmpeg decoder; unused.
 * @param data Callback data; unused.
 * @param user Decoder the callback was registered for; unused.
 * @return Always 1.
 */
s32 func_00415030(void* mpeg, void* data, void* user)
{
    return 1;
}

    /**
     * @brief Move the ring's DMA chain on.
     * @param decoder Decoder whose ring is fed.
     * @return True while sectors are queued.
     */
    bool func_00417740(LibMovieDecoder* decoder);

/**
 * @brief libmpeg callback while it waits for data: abort on START when the decoder allows skipping, otherwise count
 * the calls with nothing buffered, wake the feeding thread and feed the decoder.
 * @param mpeg libmpeg decoder.
 * @param data Callback data; unused.
 * @param user Decoder the callback was registered for.
 * @return Always 1.
 */
s32 func_00415040(void* mpeg, void* data, void* user)
{
    LibMovieDecoder* decoder = static_cast<LibMovieDecoder*>(user);
    s32 buffered;

    if (decoder->unk15E644 != 0 && resident_pad_get_held(resident_system_get_input(resident_get_system()), 0) & 8)
    {
        sceMpegGetPictureAbort(mpeg);
        return 1;
    }

    {
        LibSemaphoreLock lock(&decoder->semaphore);
        buffered = (decoder->unkC999C & ~0x7FF) + decoder->unkC9998 * 0x800;
    }

    if (buffered == 0)
    {
        decoder->unk15E64C++;
    }
    else
    {
        decoder->unk15E64C = 0;
    }

    resident_thread_wake(decoder->thread);
    func_00417740(decoder);
    return 1;
}

/**
 * @brief libmpeg error callback; errors are ignored.
 * @param mpeg libmpeg decoder; unused.
 * @param data Callback data; unused.
 * @param user Decoder the callback was registered for; unused.
 * @return Always 0.
 */
s32 func_004152B0(void* mpeg, void* data, void* user)
{
    return 0;
}

    extern ResidentDmaQueue* D_001B6604;
    extern ResidentDmaQueue* D_001B6608;

/**
 * @brief Wait until the ring is not being changed, by taking and releasing its semaphore.
 * @param decoder Movie decoder.
 */
static inline void lib_movie_decoder_sync(LibMovieDecoder* decoder)
{
    LibSemaphoreLock lock(&decoder->semaphore);
}

/**
 * @brief Read how many whole sectors the decoder's ring holds, under its semaphore.
 * @param decoder Movie decoder.
 * @return Bytes in whole sectors.
 */
static inline s32 lib_movie_ring_sectors(LibMovieDecoder* decoder)
{
    s32 buffered;

    {
        LibSemaphoreLock lock(&decoder->semaphore);
        buffered = decoder->unkC999C & ~0x7FF;
    }

    return buffered;
}

/**
 * @brief Decode the next picture into a free frame once enough data is buffered (before the first picture, 512 KB
 *        while the disc is still reading), with channels 8 and 9 stopped; a paced movie then waits out the rest of
 *        the frame time on timer 0.
 * @return 0 after a picture or when there is nothing to do yet, -1 once the stream has ended.
 */
s32 LibMovieDecoder::func_004152C0()
{
    if (sceMpegIsEnd(this->mpeg))
    {
        if (this->state->ready_count >= 2)
        {
            return -1;
        }

        this->stopped = 3;
        return -1;
    }

    if (this->stopped == 1)
    {
        if (this->state->ready_count >= 2)
        {
            return -1;
        }

        this->stopped = 3;
        return -1;
    }

    s32 buffered;

    {
        LibSemaphoreLock lock(&semaphore);
        buffered = (unkC999C & ~0x7FF) + unkC9998 * 0x800;
    }

    if (buffered == 0)
    {
        return 0;
    }

    if (this->stopped != 2 && g_resource_archive->read_busy)
    {
        if ((!unk15E654 && lib_movie_ring_sectors(this) < 0x80000) ||
            lib_movie_ring_sectors(this) < 0x2800)
        {
            return 0;
        }
    }

    unk15E654 = 1;
    lib_movie_decoder_sync(this);

    unk15E650 = lib_movie_ring_sectors(this);
    u8* frame = this->state->func_004190C0();

    if (!frame)
    {
        return 0;
    }

    u8* image = reinterpret_cast<u8*>(reinterpret_cast<u32>(frame) | UNCACHED_SEGMENT);
    s32 start = TIMER0_COUNT;
    D_001B6604->wait_idle();
    D_001B6608->wait_idle();
    D_001B6604->stop();
    D_001B6608->stop();
    sceMpegGetPicture(this->mpeg, image, 0x460);
    picture_count++;
    EnableDmac(D_001B6604->channel);
    EnableDmac(D_001B6608->channel);
    s32 limit = 0x106;

    if (resident_get_system()->progressive)
    {
        limit = 0x20C;
    }

    if (unk15E645)
    {
        // TODO: the wait keeps the elapsed time in memory, which only volatile gives me so far.
        volatile s32 elapsed;

        do
        {
            elapsed = TIMER0_COUNT - start;

            if (elapsed < 0)
            {
                elapsed += 0x8000;
            }
        } while (elapsed < limit);
    }

    if (this->stopped == 1)
    {
        if (this->state->ready_count >= 2)
        {
            return -1;
        }

        this->stopped = 3;
        return -1;
    }

    // TODO: The game tests libmpeg's frame count here and never uses the result, so the comparison is a guess.
    bool first_picture = false;

    if (*reinterpret_cast<s32*>(this->mpeg + 8) == 0)
    {
        first_picture = true;
    }

    this->state->func_004191A0();
    return 0;
}

void func_00418020(LibMovieRing* ring);

/**
 * @brief Reset libmpeg, the ring, the decoder state and the stream buffer for a new movie.
 * @return Always 0.
 */
s32 LibMovieDecoder::func_004159E0()
{
    sceMpegReset(mpeg);
    picture_count = 0;
    func_00418020(this);
    state->func_00419110();
    input.position = 0;
    input.fill = 0;
    unk15E64C = 0;
    unk15E654 = 0;
    return 0;
}

/**
 * @brief Decode pictures until libmpeg reaches the end of the stream or the decoder is stopped: wait for buffered data
 * and a free frame, then decode into the frame with channels 8 and 9 stopped.
 * @return 1 at the end of the stream, -1 when the decoder was stopped.
 */
s32 LibMovieDecoder::func_00415A70()
{
    s32 result = 1;

    while (!sceMpegIsEnd(this->mpeg))
    {
        if (stopped == 1)
        {
            result = -1;
            break;
        }

        s32 buffered;

        {
            LibSemaphoreLock lock(&semaphore);
            buffered = (unkC999C & ~0x7FF) + unkC9998 * 0x800;
        }

        if (buffered == 0)
        {
            continue;
        }

        u8* frame;

        do
        {
            frame = this->state->func_004190C0();
        } while (frame == 0 || this->state->unk80BC <= 1);

        (void)TIMER0_COUNT;
        u8* image = reinterpret_cast<u8*>(reinterpret_cast<u32>(frame) | UNCACHED_SEGMENT);
        resident_heap_do_nothing();
        D_001B6604->wait_idle();
        D_001B6608->wait_idle();
        D_001B6604->stop();
        D_001B6608->stop();
        sceMpegGetPicture(this->mpeg, image, width / 16 * height / 16);
        EnableDmac(D_001B6604->channel);
        EnableDmac(D_001B6608->channel);

        if (stopped == 1)
        {
            result = -1;
            break;
        }

        // TODO: The game tests libmpeg's frame count here and never uses the result, so the comparison is a guess.
        bool first_picture = false;

        if (*reinterpret_cast<s32*>(this->mpeg + 8) == 0)
        {
            first_picture = true;
        }

        this->state->func_004191A0();
    }

    sceMpegReset(this->mpeg);
    return result;
}

/**
 * @brief Copy a header and a body into the two parts of a ring buffer's free space.
 * @param first Start of the free space.
 * @param first_size Size of the part before the end of the ring.
 * @param second Start of the ring, for the part that wraps.
 * @param second_size Size of the wrapped part.
 * @param head Header bytes.
 * @param head_size Header size.
 * @param body Body bytes.
 * @param body_size Body size.
 * @return Bytes written, or 0 when they don't fit.
 */
inline s32 func_00415D30(u8* first, s32 first_size, u8* second, s32 second_size, const u8* head, s32 head_size, const u8* body,
                                    s32 body_size)
{
    if (first_size + second_size < head_size + body_size)
    {
        return 0;
    }

    if (head_size >= first_size)
    {
        memcpy_guess(first, head, first_size);
        memcpy_guess(second, head + first_size, head_size - first_size);
        memcpy_guess(second + head_size - first_size, body, body_size);
    }
    else if (body_size >= first_size - head_size)
    {
        memcpy_guess(first, head, head_size);
        memcpy_guess(first + head_size, body, first_size - head_size);
        memcpy_guess(second, body + first_size - head_size, body_size - (first_size - head_size));
    }
    else
    {
        memcpy_guess(first, head, head_size);
        memcpy_guess(first + head_size, body, body_size);
    }

    return head_size + body_size;
}

/**
 * @brief Restart decoding from the stream buffer, wait until a decoded frame has been taken, then mark the decoder
 * stopped.
 */
void LibMovieDecoder::func_00415E70()
{
    func_00418020(this);
    state->func_00419110();
    input.position = 0;
    input.fill = 0;
    unk15E64C = 0;
    func_00415A70();

    s32 ready;

    do
    {
        ready = state->ready_count;
    } while (ready >= LIB_MOVIE_FRAME_COUNT);

    stopped = 3;
}

/** Four bytes of MPEG start code, copied as one value. */
struct LibMpegCode
{
    u8 bytes[4];
};

/** MPEG sequence end code (00 00 01 B7). */
extern LibMpegCode D_001B61A0;

/**
 * @brief Round unkC999C up to a whole 0x800-byte sector while holding its semaphore.
 * @param ring Ring to update.
 */
static inline void lib_movie_align_fill(LibMovieRing* ring)
{
    LibSemaphoreLock lock(&ring->semaphore);
    ring->unkC999C = (ring->unkC999C + 0x7FF) / 0x800 * 0x800;
}

/**
 * @brief Write an MPEG sequence end code into the ring buffer once, then round the fill up to a sector.
 * @return 1 when the end code was written, 0 when it already was or there is no room.
 */
s32 LibMovieDecoder::end_stream()
{
    u8* first;
    u8* second;
    // TODO: The original probably initialised a local array; MWCC copies such an initialiser from small data the
    // same way, but Lib's small data is in main, so this copies main's copy by name.
    LibMpegCode end_code = D_001B61A0;
    s32 first_size;
    s32 second_size;

    if (stopped == 2)
    {
        return 0;
    }

    func_00417E50(&first, &first_size, &second, &second_size);

    if (first_size + second_size < 4)
    {
        return 0;
    }

    u8* first_uncached = (u8*)((u32)first | UNCACHED_SEGMENT);
    u8* second_uncached = (u8*)((u32)second | UNCACHED_SEGMENT);
    func_00417D30(func_00415D30(first_uncached, first_size, second_uncached, second_size, end_code.bytes, 4, 0, 0));
    lib_movie_align_fill(this);

    if (stopped == 0)
    {
        stopped = 2;
    }

    return 1;
}

/**
 * @brief Queue the timestamps of stream data that just arrived in the ring buffer.
 * @param pts Presentation timestamp.
 * @param dts Decoding timestamp.
 * @param data Start of the data in the ring buffer.
 * @param length Length of the data.
 * @return 0 when the queue is full, otherwise 1.
 */
s32 LibMovieDecoder::add_timestamp(s64 pts, s64 dts, u8* data, s32 length)
{
    LibMovieTimeStamp stamp;
    stamp.pts = pts;
    stamp.dts = dts;
    stamp.position = data - sectors[0];
    stamp.length = length;
    return LibMovieRing::push_timestamp(&stamp);
}

/**
 * @brief Register a libmpeg stream callback on the decoder's libmpeg state.
 * @param type libmpeg stream type.
 * @param channel Stream channel.
 * @param callback Callback to run.
 * @param data Value passed to the callback.
 */
void LibMovieDecoder::func_00416200(s32 type, s32 channel, LibMpegStreamCallback callback, void* data)
{
    sceMpegAddStrCallback(mpeg, type, channel, callback, data);
}

/** @brief Delete libmpeg's state, its work area and the decoder state. */
LibMovieDecoder::~LibMovieDecoder()
{
    sceMpegDelete(mpeg);
    delete mpeg_work;
    delete state;
}

/** libmpeg callback: the decoder, its callback data and the value it was registered with. */
typedef s32 (*LibMpegCallback)(void* mpeg, void* data, void* user);

/** libmpeg callback types. */
enum
{
    LIB_MPEG_CB_ERROR = 0,
    LIB_MPEG_CB_NODATA = 1,
    LIB_MPEG_CB_STOP_DMA = 2,
    LIB_MPEG_CB_RESTART_DMA = 3,
    LIB_MPEG_CB_BACKGROUND = 4,
    LIB_MPEG_CB_TIMESTAMP = 5
};

/**
 * @brief Create libmpeg's state for a frame size, with a work area to match, and register the decoder's callbacks.
 * @param width Frame width in pixels.
 * @param height Frame height in pixels.
 */
void LibMovieDecoder::func_004162F0(s32 width, s32 height)
{
    s32 work_size = width * height * 9 / 2 + 0x176C;
    this->width = width;
    this->height = height;
    mpeg_work = new (0) u8[work_size];
    sceMpegCreate(mpeg, mpeg_work, work_size);
    sceMpegAddCallback(mpeg, LIB_MPEG_CB_ERROR, func_004152B0, this);
    sceMpegAddCallback(mpeg, LIB_MPEG_CB_NODATA, func_00415040, this);
    sceMpegAddCallback(mpeg, LIB_MPEG_CB_STOP_DMA, func_00415010, this);
    sceMpegAddCallback(mpeg, LIB_MPEG_CB_RESTART_DMA, func_00414FF0, this);
    sceMpegAddCallback(mpeg, LIB_MPEG_CB_TIMESTAMP, func_00414FB0, this);
    sceMpegAddCallback(mpeg, LIB_MPEG_CB_BACKGROUND, func_00415030, this);
}

/**
 * @brief Replace the decoder's state, deleting the old one.
 * @param state New state.
 */
void LibMovieDecoder::replace_state(LibMovieState* state)
{
    delete this->state;
    this->state = state;
}

/**
 * @brief Delete the decoder's state.
 */
void LibMovieDecoder::delete_state()
{
    delete state;
    state = 0;
}

/** @brief Initialize the decoder. */
LibMovieDecoder::LibMovieDecoder()
{
    input.position = 0;
    input.fill = 0;
    input.size = LIB_MOVIE_STREAM_BUFFER_SIZE;
    unk15E645 = 1;
    TIMER0_MODE = TIMER_MODE_CLOCK_HBLANK | TIMER_MODE_COUNT_ENABLE;
    picture_count = 0;
    unk15E644 = 1;
    stopped = 0;
    state = new (0) LibMovieState;
}

/**
 * @brief Round unkC999C up to a whole 0x800-byte sector while holding the semaphore.
 * @return Always 0.
 */
s32 LibMovieRing::end_stream()
{
    LibSemaphoreLock lock(&semaphore);
    unkC999C = (unkC999C + 0x7FF) / 0x800 * 0x800;
    return 0;
}

/**
 * @brief Find the timestamps of the data the IPU is decoding and mark them used, while holding the semaphore.
 * @param stamp Receives the timestamps, or -1 for both when no queued data covers the IPU's position.
 */
void LibMovieRing::func_004166F0(LibMovieTimeStamp* stamp)
{
    u32 madr = *D4_MADR;
    u32 bp = *IPU_BP;
    s32 bit = saved_ipu_bp & 0x7F;
    u32 address = madr - (((bp >> 16) & 3) + ((bp >> 8) & 0xF)) * 16;
    s32 ring_bytes = ring_sectors * 0x800;
    s32 found = 0;
    LibSemaphoreLock lock(&semaphore);
    u32 position = address + (bit >> 3);
    stamp->pts = -1;
    stamp->dts = -1;
    s32 offset = (ring_bytes + position - (u32)sectors) % ring_bytes;
    s32 count = timestamp_count;
    s32 write = timestamp_write;

    for (s32 i = 0; i < count && !found; i++)
    {
        s32 index = (i + (timestamp_capacity + (write - count))) % timestamp_capacity;
        s32 length = timestamps[index].length;
        s32 covered = (offset + ring_bytes - timestamps[index].position) % ring_bytes < length;

        if (covered)
        {
            stamp->pts = timestamps[index].pts;
            stamp->dts = timestamps[index].dts;
            timestamps[index].pts = -1;
            timestamps[index].dts = -1;
            found = 1;
            timestamp_count = timestamp_count > 1 ? 1 : timestamp_count;
        }
    }
}

/**
 * @brief Add timestamps to the queue while holding the semaphore.
 * @param stamp Timestamps to add; the entry is skipped when both are negative.
 * @return 0 when the queue is full, otherwise 1.
 */
s32 LibMovieRing::push_timestamp(LibMovieTimeStamp* stamp)
{
    s32 added = 0;
    LibSemaphoreLock lock(&semaphore);

    if (timestamp_count < timestamp_capacity)
    {
        func_00416BC0(stamp);

        if (stamp->pts >= 0 || stamp->dts >= 0)
        {
            timestamps[timestamp_write].pts = stamp->pts;
            timestamps[timestamp_write].dts = stamp->dts;
            timestamps[timestamp_write].position = stamp->position;
            timestamps[timestamp_write].length = stamp->length;
            timestamp_count++;
            timestamp_write = (timestamp_write + 1) % timestamp_capacity;
        }

        added = 1;
    }

    return added;
}

/**
 * @brief Shorten the oldest queued timestamps whose data new stream data has overwritten in the ring buffer.
 * @param stamp Timestamps of the new data.
 */
void LibMovieRing::func_00416BC0(LibMovieTimeStamp* stamp)
{
    s32 index = (timestamp_capacity + (timestamp_write - timestamp_count)) % timestamp_capacity;
    s32 ring_bytes = ring_sectors * 0x800;
    s32 more = 1;

    if (timestamp_count > 0)
    {
        do
        {
            LibMovieTimeStamp* entry = &timestamps[index];

            if (entry->length == 0 || stamp->length == 0)
            {
                break;
            }

            s32 overlaps = (entry->position + ring_bytes - stamp->position) % ring_bytes < stamp->length;

            if (overlaps)
            {
                s32 overlap = stamp->position + stamp->length - entry->position;
                overlap = overlap < entry->length ? overlap : entry->length;
                entry->position = (entry->position + overlap) % ring_bytes;
                entry->length -= overlap;

                if (entry->length == 0)
                {
                    if (entry->pts >= 0)
                    {
                        entry->pts = -1;
                        entry->dts = -1;
                        entry->position = 0;
                        entry->length = 0;
                    }

                    s32 remaining = timestamp_count - 1;
                    timestamp_count = remaining > 0 ? remaining : 0;
                }
            }
            else
            {
                more = 0;
            }

            index = (index + 1) % timestamp_capacity;
        } while (more);
    }
}

/**
 * @brief Restart the IPU's DMA from the state func_00417460 saved, while holding the semaphore. Channel 4 is wound
 * back by what was left in the IPU's input FIFO; before the first sector it wraps to the end of the ring and restarts
 * the tag chain, otherwise the chain is re-anchored when the sector changed. Channel 3 is restarted when it had work.
 */
void LibMovieRing::func_00416D60()
{
    u32 fp;
    u32 bp;
    u32 bit;
    u32 saved_madr;

    bp = saved_ipu_bp;
    bit = bp & 0x7F;
    saved_madr = saved_d4_madr;
    fp = (bp >> 16) & 3;
    s32 fifo = fp + ((bp >> 8) & 0xF);
    u32 madr = saved_madr - fifo * 16;
    u32 qwc = saved_d4_qwc + fifo;
    u32 tadr = saved_d4_tadr;
    u32 chcr = saved_d4_chcr | DMA_CHCR_START;
    LibSemaphoreLock lock(&semaphore);

    if (madr < reinterpret_cast<u32>(sectors))
    {
        qwc = (reinterpret_cast<u32>(sectors) - madr) / 16;
        madr += ring_sectors * LIB_MOVIE_SECTOR_SIZE;
        tadr = reinterpret_cast<u32>(tags);
        bool edge = true;

        if (saved_d4_madr != reinterpret_cast<u32>(sectors) && saved_d4_madr != reinterpret_cast<u32>(sectors) + ring_sectors * LIB_MOVIE_SECTOR_SIZE)
        {
            edge = false;
        }

        chcr = (saved_d4_chcr & 0x0FFFFFFF) | ((edge ? 0 : 3) << 28) | DMA_CHCR_START;

        if (0 > (ring_sectors - unkC9994) % ring_sectors ||
            !((ring_sectors - unkC9994) % ring_sectors < this->unkC9998))
        {
            unkC9994 = ring_sectors - 1;
            this->unkC9998++;
        }
    }
    else
    {
        s32 saved;
        s32 current;

        if (saved_d4_madr == reinterpret_cast<u32>(tags[ring_sectors + 1]))
        {
            saved = 0;
        }
        else
        {
            saved = (saved_d4_madr - reinterpret_cast<u32>(sectors)) / LIB_MOVIE_SECTOR_SIZE;
        }

        if (madr == reinterpret_cast<u32>(tags[ring_sectors + 1]))
        {
            current = 0;
        }
        else
        {
            current = (madr - reinterpret_cast<u32>(sectors)) / LIB_MOVIE_SECTOR_SIZE;
        }

        if (saved != current)
        {
            tadr = reinterpret_cast<u32>(tags[saved]);
            u32 base = reinterpret_cast<u32>(sectors);
            qwc = (base + saved * LIB_MOVIE_SECTOR_SIZE - madr) / 16;
            u32 position = base + (saved_d4_madr - base) % (u32)(ring_sectors * LIB_MOVIE_SECTOR_SIZE);
            u32 end = base + (unkC9994 + this->unkC9998) % ring_sectors * LIB_MOVIE_SECTOR_SIZE;
            chcr = (saved_d4_chcr & 0x0FFFFFFF) | ((position == end ? 0 : 3) << 28) | DMA_CHCR_START;

            if (0 > (current + ring_sectors - unkC9994) % ring_sectors ||
                !((current + ring_sectors - unkC9994) % ring_sectors < this->unkC9998))
            {
                unkC9994 = current;
                this->unkC9998++;
            }
        }
    }

    // TODO: Only a const view for this test makes the stores below reload the two fields like the game does.
    const LibMovieRing* state = this;

    if (state->saved_d3_madr && state->saved_d3_qwc)
    {
        *D3_MADR = this->saved_d3_madr;
        *D3_QWC = this->saved_d3_qwc;
        u32 d3 = this->saved_d3_chcr | DMA_CHCR_START;
        LibInterruptLock interrupts;
        *D_ENABLEW = *D_ENABLER | D_ENABLE_SUSPEND;
        *D3_CHCR = d3;
        *D_ENABLEW = *D_ENABLER & ~D_ENABLE_SUSPEND;
    }

    if (this->unkC9998)
    {
        while ((s32)*IPU_CTRL < 0)
        {
        }

        *IPU_CMD = bit;

        while ((s32)*IPU_CTRL < 0)
        {
        }
    }

    *D4_MADR = madr;
    *D4_TADR = tadr;
    *D4_QWC = qwc;

    if (this->unkC9998)
    {
        LibInterruptLock interrupts;
        *D_ENABLEW = *D_ENABLER | D_ENABLE_SUSPEND;
        *D4_CHCR = chcr;
        *D_ENABLEW = *D_ENABLER & ~D_ENABLE_SUSPEND;
    }

    *IPU_CTRL = this->saved_ipu_ctrl;
    this->unkC99D0 = 1;
}

/**
 * @brief Stop the IPU's DMA channels and save their registers and the IPU's state while holding the semaphore.
 * Channel 3 is stopped once the IPU's input FIFO has drained.
 */
void LibMovieRing::func_00417460()
{
    LibSemaphoreLock lock(&semaphore);
    unkC99D0 = 0;

    {
        LibInterruptLock interrupts;
        *D_ENABLEW = *D_ENABLER | D_ENABLE_SUSPEND;
        *D4_CHCR = DMA_CHCR_DIR_FROM_MEMORY | DMA_CHCR_MODE_CHAIN;
        *D_ENABLEW = *D_ENABLER & ~D_ENABLE_SUSPEND;
    }

    saved_d4_madr = *D4_MADR;
    saved_d4_tadr = *D4_TADR;
    saved_d4_qwc = *D4_QWC;
    saved_d4_chcr = *D4_CHCR;

    while (*IPU_CTRL & IPU_CTRL_IFC)
    {
    }

    {
        LibInterruptLock interrupts;
        *D_ENABLEW = *D_ENABLER | D_ENABLE_SUSPEND;
        *D3_CHCR = 0;
        *D_ENABLEW = *D_ENABLER & ~D_ENABLE_SUSPEND;
    }

    saved_d3_madr = *D3_MADR;
    saved_d3_qwc = *D3_QWC;
    saved_d3_chcr = *D3_CHCR;
    saved_ipu_bp = *IPU_BP;
    saved_ipu_ctrl = *IPU_CTRL;
}

/**
 * @brief Move the ring's DMA chain on while holding the semaphore: with channel 4 paused, drop the sectors the IPU has
 *        read since the last call, append the whole sectors buffered since (REF tags, REFE on the last), and restart
 *        the channel from where it stopped.
 * @param decoder Decoder whose ring is fed.
 * @return True while sectors are queued.
 */
bool func_00417740(LibMovieDecoder* decoder)
{
    LibSemaphoreLock lock(&decoder->semaphore);

    if (!decoder->unkC99D0)
    {
        return false;
    }

    {
        LibInterruptLock interrupts;
        *D_ENABLEW = *D_ENABLER | D_ENABLE_SUSPEND;
        *D4_CHCR = DMA_CHCR_DIR_FROM_MEMORY | DMA_CHCR_MODE_CHAIN;
        *D_ENABLEW = *D_ENABLER & ~D_ENABLE_SUSPEND;
    }

    u32 chcr = *D4_CHCR;
    u32 madr = *D4_MADR;
    s32 index;

    if (madr == reinterpret_cast<u32>(decoder->tags[decoder->ring_sectors + 1]))
    {
        index = 0;
    }
    else
    {
        index = (madr - reinterpret_cast<u32>(decoder->sectors)) / LIB_MOVIE_SECTOR_SIZE;
    }

    s32 consumed = (index + decoder->ring_sectors - decoder->unkC9994) % decoder->ring_sectors;
    decoder->unkC9994 = (decoder->unkC9994 + consumed) % decoder->ring_sectors;
    decoder->unkC9998 -= consumed;
    index = (decoder->unkC9994 + decoder->unkC9998) % decoder->ring_sectors;
    s32 count = decoder->unkC999C / LIB_MOVIE_SECTOR_SIZE;
    decoder->unkC999C %= LIB_MOVIE_SECTOR_SIZE;
    u8 extended = 0;

    if (count > 0)
    {
        s32 last = (decoder->ring_sectors + (decoder->unkC9994 + decoder->unkC9998 - 1)) % decoder->ring_sectors;
        *(u64*)((u32)decoder->tags[last] | UNCACHED_SEGMENT) =
            DMA_TAG(LIB_MOVIE_SECTOR_SIZE / 16, DMA_TAG_ID_REF, (u8*)decoder->sectors + last * LIB_MOVIE_SECTOR_SIZE);
        extended = 1;
    }

    for (s32 i = 0; i < count; i++)
    {
        if (i == count - 1)
        {
            *(u64*)((u32)decoder->tags[index] | UNCACHED_SEGMENT) =
                DMA_TAG(LIB_MOVIE_SECTOR_SIZE / 16, DMA_TAG_ID_REFE, (u8*)decoder->sectors + index * LIB_MOVIE_SECTOR_SIZE);
        }
        else
        {
            *(u64*)((u32)decoder->tags[index] | UNCACHED_SEGMENT) =
                DMA_TAG(LIB_MOVIE_SECTOR_SIZE / 16, DMA_TAG_ID_REF, (u8*)decoder->sectors + index * LIB_MOVIE_SECTOR_SIZE);
        }

        index = (index + 1) % decoder->ring_sectors;
    }

    decoder->unkC9998 += count;

    if (decoder->unkC9998)
    {
        if (extended)
        {
            chcr = (chcr & 0x0FFFFFFF) | DMA_TAG_ID_REF;
        }

        LibInterruptLock interrupts;
        *D_ENABLEW = *D_ENABLER | D_ENABLE_SUSPEND;
        *D4_CHCR = chcr | DMA_CHCR_START;
        *D_ENABLEW = *D_ENABLER & ~D_ENABLE_SUSPEND;
    }

    if (decoder->unkC9998)
    {
        return true;
    }

    return 0;
}

/**
 * @brief Add to unkC999C and unkC99D8 while holding its semaphore.
 * @param amount Amount added to both.
 */
void LibMovieRing::func_00417D30(s32 amount)
{
    LibSemaphoreLock lock(&semaphore);
    unkC999C += amount;
    unkC99D8 += amount;
}

/**
 * @brief Find the free space in the ring buffer while holding its semaphore.
 * @param first Receives the start of the free space.
 * @param first_size Receives the size of the part before the end of the ring.
 * @param second Receives the ring's start when the free space wraps, or null.
 * @param second_size Receives the size of the wrapped part, or 0.
 */
void LibMovieRing::func_00417E50(u8** first, s32* first_size, u8** second, s32* second_size)
{
    LibSemaphoreLock lock(&semaphore);
    s32 start = (unkC9994 + unkC9998) * 0x800;
    s32 free = (ring_sectors - 2 - unkC9998) * 0x800;
    s32 offset = (start + unkC999C) % ring_size;
    s32 size = free - unkC999C;
    bool wraps = ring_size - offset < size;

    if (!wraps)
    {
        *first = (u8*)sectors + offset;
        *first_size = size;
        *second = 0;
        *second_size = 0;
    }
    else
    {
        *first = (u8*)sectors + offset;
        *first_size = ring_size - offset;
        *second = sectors[0];
        *second_size = size - (ring_size - offset);
    }
}

/**
 * @brief Empty the ring and its timestamp queue, rebuild the DMA chain that feeds it to the IPU sector by sector, and
 * point DMA channel 4 at the chain, stopped.
 * @param ring Ring to reset.
 */
void func_00418020(LibMovieRing* ring)
{
    ring->unkC9994 = 0;
    ring->unkC9998 = 0;
    ring->unkC999C = 0;
    ring->unkC99D0 = 1;
    ring->timestamp_count = 0;
    ring->timestamp_write = 0;

    for (s32 i = 0; i < ring->timestamp_capacity; i++)
    {
        ring->timestamps[i].pts = -1;
        ring->timestamps[i].dts = -1;
        ring->timestamps[i].position = 0;
        ring->timestamps[i].length = 0;
    }

    for (s32 i = 0; i < ring->ring_sectors; i++)
    {
        *(u64*)((u32)ring->tags[i] | UNCACHED_SEGMENT) = DMA_TAG(LIB_MOVIE_SECTOR_SIZE / 16, DMA_TAG_ID_REF, (u8*)ring->sectors + i * LIB_MOVIE_SECTOR_SIZE);
    }

    *(u64*)((u32)ring->tags[ring->ring_sectors] | UNCACHED_SEGMENT) = DMA_TAG(0, DMA_TAG_ID_NEXT, ring->tags);
    *D4_QWC = 0;
    *D4_MADR = (u32)ring->sectors;
    *D4_TADR = (u32)ring->tags;

    {
        LibInterruptLock interrupts;
        *D_ENABLEW = *D_ENABLER | D_ENABLE_SUSPEND;
        *D4_CHCR = DMA_CHCR_DIR_FROM_MEMORY | DMA_CHCR_MODE_CHAIN;
        *D_ENABLEW = *D_ENABLER & ~D_ENABLE_SUSPEND;
    }
}

/** @brief Stop DMA channel 4 and delete the semaphore. */
LibMovieRing::~LibMovieRing()
{
    {
        LibInterruptLock interrupts;
        *D_ENABLEW = *D_ENABLER | D_ENABLE_SUSPEND;
        *D4_CHCR = DMA_CHCR_DIR_FROM_MEMORY | DMA_CHCR_MODE_CHAIN;
        *D_ENABLEW = *D_ENABLER & ~D_ENABLE_SUSPEND;
    }

    *D4_QWC = 0;
    *D4_MADR = 0;
    *D4_TADR = 0;
}

/** @brief Set up an empty ring, its DMA chain and its semaphore. */
LibMovieRing::LibMovieRing()
    : ring_sectors(LIB_MOVIE_RING_SECTORS), ring_size(LIB_MOVIE_RING_SECTORS * 0x800), unkC99D8(0),
      timestamp_capacity(LIB_MOVIE_TIMESTAMP_CAPACITY)
{
    semaphore.create(1, 1);
    func_00418020(this);
}

/**
 * @brief Free the frames that have been shown.
 */
void LibMovieState::func_004184D0()
{
    for (s32 i = 0; i < LIB_MOVIE_FRAME_COUNT; i++)
    {
        if (frame_states[i] == LIB_MOVIE_FRAME_SHOWN)
        {
            frame_states[i] = LIB_MOVIE_FRAME_FREE;

            if (ready_count > 0)
            {
                ready_count--;
            }
        }
    }
}

/** Forty weights the movie strips are spread by on a wide screen. */
struct LibMovieStripWeights
{
    float values[40];
};

extern const LibMovieStripWeights D_004EC530;

/**
 * @brief Upload the shown movie frame in 16-pixel strips and draw each strip as a sprite, when a frame is ready.
 * @param state Movie state.
 * @return The packet's address, or zero when nothing was written.
 */
s32 func_00418540(LibMovieState* state)
{
    if (!state->ready_count)
    {
        return 0;
    }

    state->unk80BC -= (s32)g_frame_ticks;

    if (state->unk80BC <= 0)
    {
        s32 next;
        s32 current = state->unk80A8;
        next = (current + 1) % 2;

        if (state->frame_states[next] == 2)
        {
            state->frame_states[current] = 1;
            state->unk80A8 = next;

            if (state->unk80BC < 0)
            {
                state->unk80BC = state->unk80B8 - 1;
            }
            else
            {
                state->unk80BC = state->unk80B8;
            }

            state->current_frame++;
        }
    }

    if (state->frame_states[state->unk80A8] != 2)
    {
        return 0;
    }

    if (state->unk80D0 > 0)
    {
        state->unk80D0--;
        return 0;
    }

    s32 strips = state->width / 16;
    u64* packet = reinterpret_cast<u64*>(reinterpret_cast<u32>(state->unk50) | 0x20000000);
    LibTextureRequest request;
    request.width = 0x40;
    request.height = state->height;
    request.size = ((state->height + 63) & ~63) << 8;
    request.width_log2 = 6;
    request.height_log2 = 10;
    request.psm = 0;
    u32 address = g_texture_cache->find_texture(&request, 0x4D704567, 1, 0, 0, 1, 0);

    if (!address)
    {
        return 0;
    }

    u32 frame = reinterpret_cast<u32>(state->frames[state->unk80A8]);
    float scale_x = state->unk80C4;
    float scale_y = state->unk80C8;

    switch (state->widescreen)
    {
    case 0:
        break;
    case 1:
        scale_x *= 0.8909101f;
        scale_y *= 1.1462001f;
        state->unk80CC = 8.0f;
        break;
    }

    float left = state->unk80AC - 0.5f * (scale_x * state->width);
    float top = state->unk80CC + (state->unk80B0 - 0.5f * (scale_y * state->height));
    float step = 16.0f * scale_x;
    packet[0] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
    *(unsigned __int128*)(packet + 2) = 0;
    reinterpret_cast<u32*>(packet)[7] = 0x06008000;
    packet += 4;
    s32 x;
    s32 slot;
    s32 i;
    u64 buffer;
    u64 transfer_size;
    const float* weight;
    LibMovieStripWeights weights = D_004EC530;

    for (s32 i = 20; i < 40; i++)
    {
        weights.values[i] = weights.values[39 - i];
    }

    weight = weights.values;
    float sum = 0.0f;

    for (s32 i = 0; i < 40; i++)
    {
        sum += weight[i];
    }

    float shift = 0.5f + (320.0f * (sum - 40.0f)) / 40.0f;

    if (!state->widescreen)
    {
        shift = 0.0f;
    }

    x = (s32)(16.0f * (left - shift));
    slot = 0;

    for (i = 0; i < strips; i++)
    {
        transfer_size = (u64)state->height << 32 | 16;
        buffer = (u64)(address >> 6) << 32 | (u64)1 << 48;

        if (i == 0)
        {
            packet[0] = DMA_TAG(7, DMA_TAG_ID_CNT, 0);
            *(unsigned __int128*)(packet + 2) = 0;
            reinterpret_cast<u32*>(packet)[7] = VIF_DIRECTHL(state->height * 64 / 16 + 6);
            GsGifTag* gif = reinterpret_cast<GsGifTag*>(packet + 4);
            gif->tag = GIF_TAG_NREG(1) | 4;
            gif->registers = 0;
            gif->fields.register0 = GIF_REGISTER_AD;
            packet[6] = buffer;
            packet[7] = GS_REGISTER_BITBLTBUF;
            packet[8] = (u64)((s64)slot << 4) << 32 | 1;
            packet[9] = GS_REGISTER_TRXPOS;
            packet[10] = transfer_size;
            packet[11] = GS_REGISTER_TRXREG;
            packet[12] = 0;
            packet[13] = GS_REGISTER_TRXDIR;
            packet[14] = (s64)(state->height * 64 / 16) | GIF_TAG_NREG(1) | GIF_TAG_FLG_IMAGE;
            packet[16] = DMA_TAG(state->height * 64 / 16, DMA_TAG_ID_REF, frame);
            packet += 18;
        }

        if (i < strips - 1)
        {
            packet[0] = DMA_TAG(7, DMA_TAG_ID_CNT, 0);
            *(unsigned __int128*)(packet + 2) = 0;
            reinterpret_cast<u32*>(packet)[7] = VIF_DIRECTHL(state->height * 64 / 16 + 6);
            GsGifTag* gif = reinterpret_cast<GsGifTag*>(packet + 4);
            gif->tag = GIF_TAG_NREG(1) | 4;
            gif->registers = 0;
            gif->fields.register0 = GIF_REGISTER_AD;
            packet[6] = buffer;
            packet[7] = GS_REGISTER_BITBLTBUF;
            packet[8] = (u64)(s32)((slot * 16 + 16) & 0x3F) << 32 | 1;
            packet[9] = GS_REGISTER_TRXPOS;
            packet[10] = transfer_size;
            packet[11] = GS_REGISTER_TRXREG;
            packet[12] = 0;
            packet[13] = GS_REGISTER_TRXDIR;
            packet[14] = (s64)(state->height * 64 / 16) | GIF_TAG_NREG(1) | GIF_TAG_FLG_IMAGE;
            packet[16] = DMA_TAG(state->height * 64 / 16, DMA_TAG_ID_REF, frame + state->height * 64 / 8 * 8);
            packet += 18;
        }

        packet[0] = DMA_TAG(10, DMA_TAG_ID_CNT, 0);
        *(unsigned __int128*)(packet + 2) = 0;
        reinterpret_cast<u32*>(packet)[7] = VIF_DIRECTHL(9);
        GsGifTag* gif = reinterpret_cast<GsGifTag*>(packet + 4);
        gif->tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 5;
        gif->registers = 0;
        gif->fields.register0 = GIF_REGISTER_AD;
        packet[6] = 0;
        packet[7] = GS_REGISTER_TEXFLUSH;

        if (i < strips - 1)
        {
            packet[8] = 0xFFFFFFFFF0ULL;
            packet[9] = GS_REGISTER_CLAMP_1;
            packet += 10;
        }
        else
        {
            packet[8] = 0xFFFFFFFFF5ULL;
            packet[9] = GS_REGISTER_CLAMP_1;
            packet += 10;
        }

        packet[0] = (u64)(address >> 6) | 0x98004000 | (u64)2 << 32;
        packet[1] = GS_REGISTER_TEX0_1;
        packet[2] = 0x116;
        packet[3] = GS_REGISTER_PRIM;
        packet[4] = 0x80808080;
        packet[5] = GS_REGISTER_RGBAQ;
        GsGifTag* sprite = reinterpret_cast<GsGifTag*>(packet + 6);
        sprite->tag = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        sprite->registers = 0;
        sprite->fields.register0 = GIF_REGISTER_UV;
        sprite->fields.register1 = GIF_REGISTER_XYZ2;
        sprite->fields.register2 = GIF_REGISTER_UV;
        sprite->fields.register3 = GIF_REGISTER_XYZ2;

        if (state->widescreen)
        {
            shift -= 16.0f * (*weight - 1.0f);
        }

        s32 right = (s32)(16.0f * ((left + (1.0f + i) * step) - shift));
        packet[8] = (s32)(((slot << 8) + 8) | 0x80000);
        packet[9] = (u64)state->unk80B4 << 32 | ((s64)x | (s64)(s32)(16.0f * top) << 16);

        if (i < strips - 1)
        {
            packet[10] = (s32)(((state->height * 16 + 8) << 16) | ((slot * 16 + 16) * 16 + 8));
            packet += 11;
        }
        else
        {
            packet[10] = (s32)(((state->height * 16 + 8) << 16) | ((slot * 16 + 15) * 16 + 8));
            packet += 11;
        }

        packet[0] = (u64)state->unk80B4 << 32 | ((s64)right | (s64)(s32)(16.0f * (top + state->height * scale_y)) << 16);
        packet += 1;
        x = right;
        frame += state->height * 64 / 8 * 8;
        slot = (slot + 1) & 3;
        weight++;
    }

    packet[0] = DMA_TAG(2, DMA_TAG_ID_CNT, 0);
    *(unsigned __int128*)(packet + 2) = 0;
    reinterpret_cast<u32*>(packet)[7] = 0x11000000;
    *(unsigned __int128*)(packet + 4) = 0;
    reinterpret_cast<u32*>(packet)[11] = 0x06000000;
    packet[6] = DMA_TAG_ID_END;
    return reinterpret_cast<s32>(state->unk50);
}

/**
 * @brief Find the frame buffer to decode into next.
 * @return The current frame buffer, or null when every frame is waiting to be shown.
 */
u8* LibMovieState::func_004190C0()
{
    bool full = ready_count == frame_count;

    if (full)
    {
        return 0;
    }

    return frames[current];
}

/**
 * @brief Free both frames and restart the frame count for a new movie.
 */
void LibMovieState::func_00419110()
{
    for (s32 i = 0; i < LIB_MOVIE_FRAME_COUNT; i++)
    {
        frame_states[i] = LIB_MOVIE_FRAME_FREE;
    }

    unk80B8 = 2;
    unk80BC = unk80B8;
    ready_count = 0;
    current = 0;
    unk80A8 = 0;
    current_frame = 0;
    unk80D0 = unk80D4;
}

/**
 * @brief Mark the current frame decoded and move on to the other one, with interrupts disabled.
 */
void LibMovieState::func_004191A0()
{
    LibInterruptLock interrupts;
    frame_states[current] = LIB_MOVIE_FRAME_READY;
    ready_count++;
    current = (current + 1) % LIB_MOVIE_FRAME_COUNT;
}

/** @brief Free the frame buffers. */
LibMovieState::~LibMovieState()
{
    for (s32 i = 0; i < LIB_MOVIE_FRAME_COUNT; i++)
    {
        delete[] allocations[i];
    }
}

/**
 * @brief Allocate both frame buffers for a frame size, aligned to 64 bytes.
 * @param width Frame width in pixels.
 * @param height Frame height in pixels.
 */
void LibMovieState::allocate_frames(s32 width, s32 height)
{
    for (s32 i = 0; i < LIB_MOVIE_FRAME_COUNT; i++)
    {
        allocations[i] = new (0) u8[width * height * 4 + 0x40];
        frames[i] = (u8*)(((u32)allocations[i] + 0x3F) & ~0x3F);
    }

    this->width = width;
    this->height = height;
}

/** @brief Start with no frame buffers, both frames free, and the default words and scale. */
LibMovieState::LibMovieState()
{
    current = 0;
    ready_count = 0;
    frame_count = LIB_MOVIE_FRAME_COUNT;
    unk80A8 = 0;

    for (s32 i = 0; i < LIB_MOVIE_FRAME_COUNT; i++)
    {
        frame_states[i] = LIB_MOVIE_FRAME_FREE;
        allocations[i] = 0;
    }

    set_words(0x800, 0x800, 1);
    set_scale(1.0f, 1.0f);
    widescreen = 0;
    unk80B8 = 2;
    unk80BC = unk80B8;
    current_frame = 0;
    unk80D4 = 8;
    unk80CC = 0;
}

s32 func_004194F0(void* object)
{
    return 12;
}

/**
 * @brief Read how much the archive still has to read for its streaming read, under its semaphore.
 * @param archive Resource archive.
 * @return Bytes left to read.
 */
static inline s32 lib_archive_pending(ResidentArchive* archive)
{
    (void)archive->disc_thread.semaphore.wait();
    s32 remaining = archive->disc_thread.unk88;
    (void)archive->disc_thread.semaphore.signal();
    return remaining;
}

/**
 * @brief Feed the decoder from the disc while a movie plays: take what the archive's ring holds (at most 0x1E000
 *        bytes, half that for a skippable movie), end the stream on a sequence end code or on the movie's own end
 *        marker, otherwise demultiplex it into libmpeg's ring; end the stream once the archive has nothing left to
 *        read. Sleeps between passes.
 */
void LibMovieThread::run()
{
    for (;;)
    {
        if (player->is_playing)
        {
            ResidentArchive* archive = g_resource_archive;

            if (archive->read_busy || lib_archive_pending(archive) > 0)
            {
                u8* data;
                s32 size = resident_archive_get_ring_positions(g_resource_archive, reinterpret_cast<u32*>(&data));

                decoder->input.func_00414D30(size);

                if (player->unk15E796)
                {
                    size = (size > 0x1E000) ? 0x1E000 : size;
                    size /= 2;
                }
                else
                {
                    size = (size > 0x1E000) ? 0x1E000 : size;
                }

                if (size > 0)
                {
                    u8 ended = 0;

                    if (data[0] == 0 && data[1] == 0 && data[2] == 1 && data[3] == 0xB9 && size == 0x800)
                    {
                        decoder->end_stream();
                        ended = 1;
                    }
                    else if (player->unk15E797 && player->unk15E7A0 == size)
                    {
                        s32 i;

                        for (i = 0; i < 8; i++)
                        {
                            if (player->unk15E798[i] != data[i])
                            {
                                break;
                            }
                        }

                        if (i == 8)
                        {
                            decoder->end_stream();
                            ended = 1;
                        }
                    }

                    if (!ended)
                    {
                        // TODO: The mpeg argument only lands in the game's register with the decoder in a local,
                        // and the ring start only keeps its two additions when it reads the member again.
                        LibMovieDecoder* target = decoder;
                        size = sceMpegDemuxPssRing(target->mpeg, data, size, decoder->input.aligned_data(),
                                                   LIB_MOVIE_STREAM_BUFFER_SIZE);
                        decoder->input.func_00414CE0(size);
                        resident_archive_consume_ring(g_resource_archive, size);
                    }
                }
                else
                {
                    resident_archive_consume_ring(g_resource_archive, 0);
                }

                stream->func_004144F0();
            }
            else if (decoder->stopped != 2)
            {
                decoder->end_stream();
            }
        }

        resident_thread_sleep();
    }
}

/**
 * @brief Tell whether the decoder has used up its input: nothing left in the ring and libmpeg's reference buffers
 *        empty.
 * @param decoder Movie decoder.
 * @return Nonzero when drained.
 */
static inline s32 lib_movie_drained(LibMovieDecoder* decoder)
{
    s32 buffered;

    {
        LibSemaphoreLock lock(&decoder->semaphore);
        buffered = (decoder->unkC999C & ~0x7FF) + decoder->unkC9998 * 0x800;
    }

    bool drained = buffered == 0;

    if (drained)
    {
        drained = sceMpegIsRefBuffEmpty(decoder->mpeg);
    }

    return drained;
}

/**
 * @brief Stop the movie once it has finished; otherwise wake the reading thread and, unless the movie can be
 *        skipped and this is an odd frame, wait for the last packet and decode the next picture.
 */
void LibMoviePlayer::update()
{
    if (!is_playing)
    {
        return;
    }

    s32 state = decoder.stopped;

    if (state == 3 || (state == 2 && (lib_movie_drained(&decoder) || decoder.unk15E64C > 10)) || unk15E790 > 20)
    {
        is_playing = 0;
        g_resource_queue->unk2c = 0;
        resident_archive_do_nothing(g_resource_archive);
        resident_archive_stop_ring_read(g_resource_archive);
        stream.stop_sound();
        return;
    }

    resident_thread_wake(thread);

    if (unk15E796 && (g_input_system->vblank_total & 1))
    {
        return;
    }

    if (packet_built)
    {
        // TODO: the wait reloads the flag every pass, which only volatile gives me so far.
        while (!*(volatile u8*)&packet_done)
        {
        }
    }

    decoder.func_004152C0();
}

// TODO: the compiler emits its out-of-line copies of inline destructors with whatever inline depth is set here at
// the end of the file. The list aggregate's copies (LibAggregateContainer, LibWidgetAggregate) only match at depth one.
#pragma inline_depth(1)
