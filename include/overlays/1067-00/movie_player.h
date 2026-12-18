#ifndef SO3_OVERLAYS_1067_00_MOVIE_PLAYER_H
#define SO3_OVERLAYS_1067_00_MOVIE_PLAYER_H

#include "types.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/script_windows.h"

class FieldMoviePlayer;
class FieldMovieSlot;
class FieldClass157040;
struct FieldObject157020;
struct FieldVec4A;
class LibMoviePlayer;
struct ResidentHeap;

/**
 * @brief Report the default signed category.
 * @param object Callback receiver.
 * @return Always 4.
 */
s32 func_0028E130(FieldObject157020* object);

/**
 * @brief Return the fixed value 4.
 * @param object Receiver or first argument; unused.
 * @return Always 4.
 */
s32 func_0028E090(void* object);

/** Movie slot with vtable D_157020 in main data. */
class FieldMovieSlot : public FieldListObject
{
public:
    /** @brief Clear the words and state bits, and set state bit 2. */
    FieldMovieSlot();

    virtual ~FieldMovieSlot();

    /** @brief Start the queued movie once the music and resources allow it, and tear everything down after it ends. */
    virtual void update();

    /**
     * @brief Set up a movie: make its heap, player and decoder state, place the player and add it to the renderer.
     * @param key Movie to play; nothing happens if it's already the slot's movie.
     * @param colour Colour the player fades in to.
     * @param fade_duration Fade-in time.
     * @param x Screen x.
     * @param y Screen y.
     * @param width Frame width.
     * @param height Frame height.
     * @param translation Aligned placement translation.
     * @param rotation Aligned placement rotation.
     */
    void setup_movie(s32 key, s32 colour, float fade_duration, float x, float y, float width, float height, const FieldVec4A* translation,
                     const FieldVec4A* rotation);

    ResidentHeap* heap;
    FieldMoviePlayer* player;
    s32 delay;
    s32 movie;
    u8 unk24_0 : 1;
    u8 unk24_1 : 1;
    u8 unk24_2 : 1;
    u8 unk24_3 : 1;
    u8 unk24_4 : 1;
    u8 unk24_5_7 : 3;
};

/**
 * @brief Field list object with vtable D_157040 in main data.
 *
 * The 0x34-byte object's FieldCallback base at offset 0x14 receives the stop request.
 */
class FieldClass157040 : public FieldListObject, public FieldCallback
{
public:
    /** @brief Clear the links and flags; only flag bit two starts set. */
    FieldClass157040();

    virtual ~FieldClass157040();

    /**
     * @brief Report this object's default list kind.
     * @return Always 2.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void release();

    virtual void update();

    /**
     * @brief Request a stop by setting flag bit six.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Create the movie player's heaps, resuming after the last one made.
     * @return 1 when every heap exists, 0 when the player has no heap or one can't be made.
     */
    u32 create_heaps();

    /**
     * @brief Set the object's key pair, unless the first key is already set, and mark it changed.
     * @param first New first key.
     * @param second New second key.
     */
    void set_key_pair(s32 first, u32 second);

    ResidentHeap* heap;
    LibMoviePlayer* player;
    s32 unk20;
    u32 unk24;
    s32 heap_count;
    float unk2c;
    u8 unk30_0 : 1;
    u8 unk30_1 : 1;
    u8 unk30_2 : 1;
    u8 unk30_3 : 1;
    u8 unk30_4 : 1;
    u8 unk30_5 : 1;
    u8 stop_requested : 1;
    u8 unk30_7 : 1;
};

/** Field movie player with vtable D_156F90. */
class FieldMoviePlayer : public LibMoviePlayer
{
public:
    /**
     * @brief Initialize the player for a frame size, drawn as type 0xC00.
     * @param width Frame width.
     * @param height Frame height.
     */
    FieldMoviePlayer(s32 width, s32 height) : LibMoviePlayer(width, height)
    {
        type_id = 0xC00;
        draw_flags &= ~LIB_DRAW_FLAG_0400;
    }

    virtual ~FieldMoviePlayer();

    /**
     * @brief Build the next frame's packet at the player's screen position, fading its colour in.
     * @param matrix Matrix passed on to the frame packet builder.
     * @param context Opaque caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    LibMatrix44Value placement;
    FieldVec4A translation;
    FieldVec4A rotation;
    float position[2];
    u32 colour;
    float fade_duration;
    float fade_time;
};

/** Field movie decoder state with vtable D_156F80, which owns the movie texture. */
struct FieldMovieDecoderState : public LibMovieState
{
    /** @brief Release the movie texture, then free the frame buffers. */
    virtual ~FieldMovieDecoderState();

    u8 unk8100[0x4040];
};

#endif
