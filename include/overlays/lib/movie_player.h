#ifndef SO3_OVERLAYS_LIB_MOVIE_PLAYER_H
#define SO3_OVERLAYS_LIB_MOVIE_PLAYER_H

#include "types.h"
#include "main/dma_queue.h"
#include "main/sound.h"
#include "main/thread.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/semaphore.h"

class LibMoviePlayer;
class LibMovieThread;

#define LIB_MOVIE_THREAD_PRIORITY 44
#define LIB_MOVIE_THREAD_STACK_SIZE 0x4000

#define LIB_MOVIE_FRAME_COUNT 2

#define LIB_MOVIE_STREAM_BUFFER_SIZE 0x90000
#define LIB_MOVIE_STREAM_DATA_SIZE 0xA0000
#define LIB_MOVIE_STREAM_KIND_1 1

#define LIB_MOVIE_TIMESTAMP_CAPACITY 800

#define LIB_MOVIE_RING_SECTORS 400
#define LIB_MOVIE_SECTOR_SIZE 0x800

/** Values of LibMovieState::frame_states. */
enum
{
    LIB_MOVIE_FRAME_FREE = 0,
    LIB_MOVIE_FRAME_SHOWN = 1,
    LIB_MOVIE_FRAME_READY = 2
};

/** The movie player being played, set by its constructor. */
extern LibMoviePlayer* g_movie_player;

    /**
     * @brief Start playing a movie: select its resource and start streaming it, unless a movie is already playing.
     * @param player Movie player.
     * @param movie Resource to play.
     * @param loop Nonzero to let the archive restart the stream.
     * @return 1 once started, 0 while a movie plays or the resource queue is busy.
     */
    s32 lib_movie_play(LibMoviePlayer* player, s32 movie, s32 loop);

    /**
     * @brief Stop the movie and its stream.
     * @param player Movie player.
     */
    void lib_movie_stop(LibMoviePlayer* player);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0041A530(void* object);

/**
 * Partial movie decoder state reached through the player, with two 64-byte-aligned frame buffers it decodes into in
 * turn. Its vtable pointer sits among its data at 0x80DC.
 */
struct LibMovieState
{
    /**
     * @brief Store the two scale words at offset 0x80C4.
     * @param first First scale.
     * @param second Second scale.
     */
    void set_scale(float first, float second)
    {
        unk80C4 = first;
        unk80C8 = second;
    }

    /**
     * @brief Store the three words at offset 0x80AC.
     * @param first First word.
     * @param second Second word.
     * @param third Third word.
     */
    void set_words(s32 first, s32 second, s32 third)
    {
        unk80AC = first;
        unk80B0 = second;
        unk80B4 = third;
    }

    /** @brief Start with no frame buffers, both frames free, and the default words and scale. */
    LibMovieState();

    u8 unk00[0x40];
    u8* allocations[LIB_MOVIE_FRAME_COUNT];
    u8* frames[LIB_MOVIE_FRAME_COUNT];
    u8 unk50[0x8040];
    u8 frame_states[LIB_MOVIE_FRAME_COUNT];
    u8 unk8092[2];
    s32 current;

    // TODO: Freeing shown frames reloads this after testing it, which only volatile gives me so far; it is shared
    // with the decode side, which updates it with interrupts disabled.

    volatile s32 ready_count;
    s32 frame_count;
    s32 width;
    s32 height;
    s32 unk80A8;
    s32 unk80AC;
    s32 unk80B0;
    s32 unk80B4;
    s32 unk80B8;
    s32 unk80BC;
    s32 current_frame;
    float unk80C4;
    float unk80C8;
    float unk80CC;
    s32 unk80D0;
#ifndef SO3_FIELD_1070
    s32 unk80D4;
#endif
    u8 widescreen;

    /** @brief Free the frame buffers. */
    virtual ~LibMovieState();

    /**
     * @brief Clear the state's two shown-frame flags, counting down its pending frames for each one set.
     */
    void func_004184D0();

    /**
     * @brief Take a free frame to decode into.
     * @return The frame, or null when none is free.
     */
    u8* func_004190C0();

    /**
     * @brief Free both frames and restart the frame count for a new movie.
     */
    void func_00419110();

    /**
     * @brief Mark the frame being decoded as ready.
     */
    void func_004191A0();

    /** @brief Set the playback state up for a frame size. */
    void allocate_frames(s32 width, s32 height);

#ifdef SO3_FIELD_1070
    u8 unk80DC[0x24];
#else
    u8 unk80E0[0x20];
#endif
};

/** Timestamps of a stretch of stream data in the decoder's ring buffer. */
struct LibMovieTimeStamp
{
    s64 pts;
    s64 dts;
    s32 position;
    s32 length;
};

/** Byte ring the archive streams the movie file into, ahead of demultiplexing. */
struct LibMovieStreamBuffer
{
    /**
     * @brief Take up to a size from the buffer's fill.
     * @param size Bytes wanted.
     * @return Bytes taken.
     */
    s32 func_00414CE0(s32 size);

    /**
     * @brief Add up to a size to the buffer's fill and advance its position, wrapping at its size.
     * @param size Bytes that arrived.
     * @return Bytes added.
     */
    s32 func_00414D30(s32 size);

    /**
     * @brief Return the data, aligned to 64 bytes.
     * @return Aligned start of the data.
     */
    u8* aligned_data()
    {
        return reinterpret_cast<u8*>((reinterpret_cast<u32>(data) + 63) & ~63);
    }

    u8 unk00[0x40];
    u8 data[LIB_MOVIE_STREAM_BUFFER_SIZE + 0x40];
    s32 position;
    s32 fill;
    s32 size;
};

/**
 * Ring buffer of MPEG stream data that DMA channel 4 feeds to the IPU, with the timestamps of what it holds. It is the
 * base of LibMovieDecoder; its vtable pointer follows its data at 0xCE4EC.
 */
class LibMovieRing
{
public:
    /** @brief Set up an empty ring, its DMA chain and its semaphore. */
    LibMovieRing();

    u8 unk00[0x40];
    u8 sectors[LIB_MOVIE_RING_SECTORS][LIB_MOVIE_SECTOR_SIZE];
    u64 tags[LIB_MOVIE_RING_SECTORS + 1][2];
    u8 unkC9950[0x40];
    s32 ring_sectors;
    s32 unkC9994;
    s32 unkC9998;
    s32 unkC999C;
    s32 ring_size;
    u32 saved_d4_madr;
    u32 saved_d4_tadr;
    u32 saved_d4_qwc;
    u32 saved_d4_chcr;
    u32 saved_d3_madr;
    u32 saved_d3_qwc;
    u32 saved_d3_chcr;
    s32 saved_ipu_bp;
    u32 saved_ipu_ctrl;
    LibSemaphore semaphore;
    s32 unkC99D0;
    u8 unkC99D4[4];
    s64 unkC99D8;
    LibMovieTimeStamp timestamps[LIB_MOVIE_TIMESTAMP_CAPACITY];
    s32 timestamp_capacity;
    s32 timestamp_count;
    s32 timestamp_write;

    /** @brief Stop DMA channel 4 and delete the semaphore. */
    virtual ~LibMovieRing();

    /**
     * @brief Add timestamps to the queue while holding the semaphore.
     * @param stamp Timestamps to add; the entry is skipped when both are negative.
     * @return 0 when the queue is full, otherwise 1.
     */
    virtual s32 push_timestamp(LibMovieTimeStamp* stamp);

    /**
     * @brief Round unkC999C up to a whole 0x800-byte sector while holding the semaphore.
     * @return Always 0.
     */
    virtual s32 end_stream();

    /**
     * @brief Find the timestamps of the data the IPU is decoding and mark them used, while holding the semaphore.
     * @param stamp Receives the timestamps, or -1 for both when no queued data covers the IPU's position.
     */
    void func_004166F0(LibMovieTimeStamp* stamp);

    /**
     * @brief Shorten the oldest queued timestamps whose data new stream data has overwritten in the ring buffer.
     * @param stamp Timestamps of the new data.
     */
    void func_00416BC0(LibMovieTimeStamp* stamp);

    /**
     * @brief Restart the IPU's DMA from the state func_00417460 saved, while holding the semaphore. Channel 4 is wound
     * back by what was left in the IPU's input FIFO; before the first sector it wraps to the end of the ring and restarts
     * the tag chain, otherwise the chain is re-anchored when the sector changed. Channel 3 is restarted when it had work.
     */
    void func_00416D60();

    /**
     * @brief Stop the IPU's DMA channels and save their registers and the IPU's state while holding the semaphore.
     * Channel 3 is stopped once the IPU's input FIFO has drained.
     */
    void func_00417460();

    /**
     * @brief Add to unkC999C and unkC99D8 while holding its semaphore.
     * @param amount Amount added to both.
     */
    void func_00417D30(s32 amount);

    /**
     * @brief Find the free space in the ring buffer while holding its semaphore.
     * @param first Receives the start of the free space.
     * @param first_size Receives the size of the part before the end of the ring.
     * @param second Receives the ring's start when the free space wraps, or null.
     * @param second_size Receives the size of the wrapped part, or 0.
     */
    void func_00417E50(u8** first, s32* first_size, u8** second, s32* second_size);
};

/** MPEG decoder at offset 0xC0 of the player, with the stream buffer the archive reads into. */
/** A libmpeg callback, as sceMpegAddStrCallback takes it. */
typedef s32 (*LibMpegStreamCallback)(void*, void*, void*);

class LibMovieDecoder : public LibMovieRing
{
public:
    /** @brief Initialize the decoder. */
    LibMovieDecoder();

    /** @brief Delete libmpeg's state, its work area and the decoder state. */
    virtual ~LibMovieDecoder();

    /**
     * @brief Write an MPEG sequence end code into the ring buffer once, then round the fill up to a sector.
     * @return 1 when the end code was written, 0 when it already was or there is no room.
     */
    virtual s32 end_stream();

    /**
     * @brief Queue the timestamps of stream data that just arrived in the ring buffer.
     * @param pts Presentation timestamp.
     * @param dts Decoding timestamp.
     * @param data Start of the data in the ring buffer.
     * @param length Length of the data.
     * @return 0 when the queue is full, otherwise 1.
     */
    virtual s32 add_timestamp(s64 pts, s64 dts, u8* data, s32 length);

    /**
     * @brief Decode the next picture into a free frame once enough data is buffered.
     * @return 0 after a picture or when there is nothing to do yet, -1 once the stream has ended.
     */
    s32 func_004152C0();

    /**
     * @brief Reset libmpeg, the ring, the decoder state and the stream buffer for a new movie.
     * @return Always 0.
     */
    s32 func_004159E0();

    /**
     * @brief Decode pictures until libmpeg reaches the end of the stream or the decoder is stopped: wait for buffered data
     * and a free frame, then decode into the frame with channels 8 and 9 stopped.
     * @return 1 at the end of the stream, -1 when the decoder was stopped.
     */
    s32 func_00415A70();

    /**
     * @brief Restart decoding from the stream buffer, wait until a decoded frame has been taken, then mark the decoder
     * stopped.
     */
    void func_00415E70();

    /** @brief Register a decoder callback of a sceMpegCbType at an index. */
    void func_00416200(s32 type, s32 channel, LibMpegStreamCallback callback, void* data);

    /** @brief Set the decoder up for a frame size. */
    void func_004162F0(s32 width, s32 height);

    /**
     * @brief Replace the decoder's state, deleting the old one.
     * @param state New state.
     */
    void replace_state(LibMovieState* state);

    /**
     * @brief Delete the decoder's state.
     */
    void delete_state();

    /**
     * @brief Read how many pictures the decoder has produced since it was reset.
     * @return Picture count.
     */
    s32 get_picture_count()
    {
        return picture_count;
    }

    u8 unkCE4F0[0x10];
    u8 mpeg[0x48];
    u8* mpeg_work;
    u8 unkCE54C[0x34];
    LibMovieStreamBuffer input;
    u8 unk15E60C[0x34];
    LibMovieState* state;
    u8 unk15E644;
    u8 unk15E645;
    s32 stopped;
    s32 unk15E64C;
    s32 unk15E650;
    u8 unk15E654;
    s32 picture_count;
    s32 width;
    s32 height;
    LibMovieThread* thread;
};

/** Partial 0x38-byte movie stream state with vtable D_172468 in main data; its data comes before the vptr. */
class LibMovieStream
{
public:
    LibMovieStreamBuffer* buffer;
    ResidentSound* sound;
    s32 unk08;
    u8* data;
    s32 position;
    s32 fill;
    s32 size;
    s32 total;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    LibMoviePlayer* player;
    u8 kind;
    u8 unk31;
    u8 unk32;
    u8 unk33;

    /** @brief Allocate the stream's data buffer and clear its state. */
    LibMovieStream();

    /** @brief Free the data buffer. */
    virtual ~LibMovieStream();

    /** @brief Clear the stream's read state for a new movie. */
    void reset();

    /** @brief Stop the sound stream, or restore the volume, if the stream started either. */
    void stop_sound();

    /**
     * @brief Keep the movie's sound stream fed.
     * @return Bytes handed to the sound stream.
     */
    s32 func_004144F0();
};

/** Lib callback interface with one handler, vtable D_172590 in main data. */
class LibMovieListener
{
public:
    /**
     * @brief Handle a callback; the base class ignores it.
     * @param first First argument.
     * @param second Second argument.
     * @param third Third argument.
     * @param fourth Fourth argument.
     */
    virtual void handle(u32 first, u32 second, u32 third, u32 fourth);
};

/** Listener the archive calls while it streams a looping movie, vtable D_1725B8 in main data. */
class LibMovieLoopListener : public LibMovieListener
{
public:
    /**
     * @brief Descramble streamed movie data in place.
     * @param data Address of the data to descramble.
     * @param size Size of the data in bytes.
     * @param buffer Start of the ring buffer the data is in.
     * @param buffer_size Size of the ring buffer in bytes.
     */
    virtual void handle(u32 data, u32 size, u32 buffer, u32 buffer_size);
};

/** 0x20-byte thread that feeds the decoder, vtable D_1725A0 in main data. */
class LibMovieThread : public ResidentThread
{
public:
    /** @brief Create the kernel thread. */
    LibMovieThread() : unk10(0)
    {
        resident_thread_create(this, LIB_MOVIE_THREAD_PRIORITY, LIB_MOVIE_THREAD_STACK_SIZE);
    }

    virtual ~LibMovieThread();

    /** @brief Run the decoder. */
    virtual void run();

    /**
     * @brief Set the decoder and stream the thread feeds.
     * @param target Decoder.
     * @param source Stream state.
     */
    void set_sources(LibMovieDecoder* target, LibMovieStream* source)
    {
        decoder = target;
        stream = source;
    }

    u32 unk10;
    LibMovieDecoder* decoder;
    LibMovieStream* stream;
    LibMoviePlayer* player;
};

/**
 * Partial 0x15E7C0-byte movie player with vtables D_172500 and D_172574 (the DMA submission) in main data: a
 * decoder, the streaming buffer and the playback state.
 */
class LibMoviePlayer : public LibTransformOwner, public DmaSubmission
{
public:
    /**
     * @brief Initialize the player and its decoder for a frame size.
     * @param width Frame width.
     * @param height Frame height.
     */
    LibMoviePlayer(s32 width, s32 height);

    /** @brief Destroy the player. */
    virtual ~LibMoviePlayer();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return The player's list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Advance playback. */
    virtual void update();

    /** @brief Queue the player's frame packet for VIF1 DMA. */
    virtual void render();

    /** @brief Stop the movie if it's playing, then detach and queue the player. */
    virtual void destroy();

    /**
     * @brief Build the next frame's packet when the decoder has one ready.
     * @param matrix Matrix supplied by the caller; unused.
     * @param context Opaque caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Send the frame packet at unk15E7A4 on VIF1.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Release the shown frame and finish the packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    u8 unk94[0x2C];
    LibMovieDecoder decoder;
    u8 unk15E728[0x18];
    LibMovieStream stream;
    LibMovieThread* thread;
    LibMovieLoopListener loop_listener;
    s32 movie;
#ifdef SO3_FIELD_1070
    s16 width;
    s16 height;

    s32 unk15E788;
    u8 is_playing;
    u8 unk15E78D[3];
    s32 frame_packet;
    u8 unk15E794[0x2C];
#else
    s32 unk15E784;
    u8 unk15E788[4];
    s16 width;
    s16 height;

    s32 unk15E790;
    u8 is_playing;
    u8 unk15E795;
    u8 unk15E796;
    u8 unk15E797;
    u8 unk15E798[8];
    s32 unk15E7A0;
    s32 unk15E7A4;
    u8 unk15E7A8[0x18];
#endif
};

struct LibMpegStreamData;

/**
 * @brief Stream callback for the second kind of sound stream: mark the stream's kind and take the payload.
 * @param mpeg libmpeg decoder; unused.
 * @param packet Stream data.
 * @param stream Stream the callback was registered for.
 * @return One when the payload was copied, or zero when it didn't fit.
 */
s32 func_004149B0(void* mpeg, LibMpegStreamData* packet, LibMovieStream* stream);

/**
 * @brief Stream callback for the first kind of sound stream: mark the stream's kind and take the payload.
 * @param mpeg libmpeg decoder; unused.
 * @param packet Stream data.
 * @param stream Stream the callback was registered for.
 * @return One when the payload was copied, or zero when it didn't fit.
 */
s32 func_00414AC0(void* mpeg, LibMpegStreamData* packet, LibMovieStream* stream);

/**
 * @brief Stream callback that copies a packet's payload into the decoder's input ring.
 * @param mpeg libmpeg decoder; unused.
 * @param packet Packet from libmpeg.
 * @param decoder Decoder receiving the payload.
 * @return One when the payload was copied, or zero when it didn't fit.
 */
s32 func_00414DB0(void* mpeg, LibMpegStreamData* packet, LibMovieDecoder* decoder);

#endif
