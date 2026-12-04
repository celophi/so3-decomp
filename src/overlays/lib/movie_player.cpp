#include "include_asm.h"
#include "overlays/lib/movie_player.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/light_glare.h"
#include "main/resident_data.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "vu0.h"
#include "clamp.h"
#include "angle.h"
#include "main/utility.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/link_system_vu0.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"

extern "C" s32 func_004159E0(LibMovieDecoder* decoder);

extern "C" s32 func_00418540(LibMovieState* state);

/** @brief Detach and destroy the image capture, if there is one. */
inline void LibClass1728A0::release_capture()
{
    if (capture)
    {
        lib_object_detach_owner(capture);
        capture->destroy();
        capture = 0;
    }
}

/**
 * @brief Stop the movie and its stream.
 * @param player Movie player.
 */
static inline void movie_stop(LibMoviePlayer* player)
{
    player->decoder.stopped = 1;
    player->is_playing = 0;
    resident_archive_stop_ring_read(g_resource_archive);
    resident_archive_do_nothing(g_resource_archive);
    g_resource_queue->unk2c = 0;
    player->stream.stop_sound();
    player->decoder.stopped = 1;
}

/**
 * @brief Start playing a movie: select its resource and start streaming it, unless a movie is already playing.
 * @param player Movie player.
 * @param movie Resource to play.
 * @param loop Nonzero to let the archive restart the stream.
 * @return 1 once started, 0 while a movie plays or the resource queue is busy.
 */
s32 lib_movie_play(LibMoviePlayer* player, s32 movie, s32 loop)
{
    if (player->is_playing)
    {
        return 0;
    }

    if (!resident_poll_resource_queue(g_resource_queue))
    {
        return 0;
    }

    player->stream.reset();

    if (loop)
    {
        if (!g_resource_archive->read_busy)
        {
            g_resource_archive->disc_thread.unk64 = &player->loop_listener;
        }
    }
    else if (!g_resource_archive->read_busy)
    {
        g_resource_archive->disc_thread.unk64 = 0;
    }

    g_resource_queue->unk2c = 1;
    resident_archive_select_resource(g_resource_archive, movie);
    resident_archive_start_ring_read(g_resource_archive, reinterpret_cast<void*>((reinterpret_cast<u32>(player->decoder.input.data) + 63) & ~63),
                  LIB_MOVIE_STREAM_BUFFER_SIZE, 0);
    player->decoder.stopped = 0;
    func_004159E0(&player->decoder);
    player->movie = movie;
    player->is_playing = 1;
    player->unk15E795 = 1;
    player->unk15E7A4 = 0;
    player->unk15E784 = 0;
    player->unk15E790 = 0;
    return 1;
}

/** @brief Stop the movie if it's playing, then detach and queue the player. */
void LibMoviePlayer::destroy()
{
    if (is_playing)
    {
        movie_stop(this);
    }

    LibTransformOwner::destroy();
}

/** @brief Delete the decoder thread, let go of the archive and destroy the player. */
LibMoviePlayer::~LibMoviePlayer()
{
    lib_object_detach_owner(this);
    delete thread;

    if (!g_resource_archive->read_busy)
    {
        g_resource_archive->disc_thread.unk64 = 0;
    }

    g_movie_player = 0;
}

/**
 * @brief Clear the state's two shown-frame flags, counting down its pending frames for each one set.
 * @param state Playback state.
 */
extern "C" void func_004184D0(LibMovieState* state);

/** Decoder callback types (sceMpegCbType). */
enum
{
    LIB_MPEG_CALLBACK_ERROR = 0,
    LIB_MPEG_CALLBACK_BACKGROUND = 4
};

#define LIB_TYPE_ID_MOVIE_PLAYER 0xC00

extern "C" {
    /** @brief Initialize the MPEG library (libmpeg). */
    void sceMpegInit(void);

    /** @brief Set the decoder up for a frame size. */
    void func_004162F0(LibMovieDecoder* decoder, s32 width, s32 height);

    /** @brief Set the playback state up for a frame size. */
    void func_00419330(LibMovieState* state, s32 width, s32 height);

    /** @brief Register a decoder callback of a sceMpegCbType at an index. */
    void func_00416200(LibMovieDecoder* decoder, s32 type, s32 index, s32 (*callback)(void*, void*, void*), void* data);

    /** @brief Decoder error callback. */
    s32 func_00414DB0(void* decoder, void* data, void* user);

    /** @brief First background callback; feeds the stream. */
    s32 func_00414AC0(void* decoder, void* data, void* user);

    /** @brief Second background callback; feeds the stream. */
    s32 func_004149B0(void* decoder, void* data, void* user);
}

/**
 * @brief Initialize the player and its decoder for a frame size.
 * @param width Frame width.
 * @param height Frame height.
 */
LibMoviePlayer::LibMoviePlayer(s32 width, s32 height)
{
    sceMpegInit();
    this->width = width;
    this->height = height;
    func_004162F0(&decoder, width, height);
    func_00419330(decoder.state, width, height);
    func_00416200(&decoder, LIB_MPEG_CALLBACK_ERROR, 0, func_00414DB0, &decoder);
    func_00416200(&decoder, LIB_MPEG_CALLBACK_BACKGROUND, 0, func_00414AC0, &stream);
    func_00416200(&decoder, LIB_MPEG_CALLBACK_BACKGROUND, 1, func_004149B0, &stream);
    stream.buffer = &decoder.input;
    stream.sound = resident_system_get_sound(resident_get_system());
    stream.player = this;
    is_playing = 0;
    unk15E795 = 0;
    unk15E796 = 0;
    LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);
    renderer->insert_node_after(renderer->sentinel.next, this, -1);
    set_type_id(LIB_TYPE_ID_MOVIE_PLAYER);
    unk65 = 0;
    set_draw_flags(LIB_DRAW_FLAG_0400);
    unk15E7A4 = 0;
    thread = new (0) LibMovieThread;
    thread->set_sources(&decoder, &stream);
    thread->player = this;
    thread->start();
    decoder.thread = thread;
    FlushCache(0);
    unk15E797 = 0;
    g_movie_player = this;
}

/**
 * @brief Send the frame packet at unk15E7A4 on VIF1.
 * @param channel DMA channel; unused.
 */
void LibMoviePlayer::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_TADR = unk15E7A4;
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Release the shown frame and finish the packet.
 * @param channel DMA channel; unused.
 */
void LibMoviePlayer::complete_dma(u32 channel)
{
    func_004184D0(decoder.state);
    lib_finish_packet(this);
}

/** @brief Queue the player's frame packet for VIF1 DMA. */
void LibMoviePlayer::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/**
 * @brief Build the next frame's packet when the decoder has one ready.
 * @param matrix Matrix supplied by the caller; unused.
 * @param context Opaque caller context; unused.
 */
void LibMoviePlayer::build_packet(const void* matrix, void* context)
{
    unk63 = 0;
    unk62 = 0;

    if (unk15E795)
    {
        unk15E7A4 = func_00418540(decoder.state);
        ee_sync();

        if (unk15E7A4)
        {
            unk63 = 1;
        }
    }
}

/**
 * @brief Stop the movie and its stream.
 * @param player Movie player.
 */
void lib_movie_stop(LibMoviePlayer* player)
{
    movie_stop(player);
}

/** @brief Destroy the thread. */
LibMovieThread::~LibMovieThread()
{
}

/**
 * @brief Descramble streamed movie data in place, a 64-byte block at a time: each doubleword is XORed with a key
 *        made from the system's SLE key, then lowered by 0x39 and a counter that cycles through 32 blocks.
 * @param data Address of the data to descramble.
 * @param size Size of the data in bytes.
 * @param buffer Start of the ring buffer the data is in.
 * @param buffer_size Size of the ring buffer in bytes; the data wraps to its start at the end.
 */
void LibMovieLoopListener::handle(u32 data, u32 size, u32 buffer, u32 buffer_size)
{
    unsigned __int128 seed = resident_get_system()->sle_key;
    const u64* seed_words = reinterpret_cast<const u64*>(&seed);
    u64 key0 = seed_words[0] ^ 0x432F96439F773428ULL;
    u64 key1 = seed_words[1] ^ 0x7726FDC15439F654ULL;
    u64 key2 = seed_words[0] ^ 0x35F437939FFF7CCDULL;
    u64 key3 = seed_words[1] ^ 0x64327FCCDF7EF358ULL;
    u64 key4 = seed_words[0] ^ 0x5432678932464312ULL;
    u64 key5 = seed_words[1] ^ 0xCCDEFACD32432146ULL;
    u64 key6 = seed_words[0] ^ 0x43299F7658321943ULL;
    u64 key7 = seed_words[1] ^ 0x7739FD014DF73254ULL;
    u64 counter = 0;

    for (s32 left = size; left > 0; left -= 0x40, data += 0x40)
    {
        if (data >= buffer + buffer_size)
        {
            data -= buffer_size;
        }

        u64* words = reinterpret_cast<u64*>(data);
        words[0] = (words[0] ^ key0) - 0x39 - counter;
        words[1] = (words[1] ^ key1) - 0x39 - counter;
        words[2] = (words[2] ^ key2) - 0x39 - counter;
        words[3] = (words[3] ^ key3) - 0x39 - counter;
        words[4] = (words[4] ^ key4) - 0x39 - counter;
        words[5] = (words[5] ^ key5) - 0x39 - counter;
        words[6] = (words[6] ^ key6) - 0x39 - counter;
        words[7] = (words[7] ^ key7) - 0x39 - counter;
        counter = (counter + 1) & 0x1F;
    }

    FlushCache(0);
}

void func_0041A530(void* object)
{
}

/** @brief Destroy the list receiver and its embedded sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}
