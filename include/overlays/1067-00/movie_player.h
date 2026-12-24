#ifndef SO3_OVERLAYS_1067_00_MOVIE_PLAYER_H
#define SO3_OVERLAYS_1067_00_MOVIE_PLAYER_H

#include "types.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/script_windows.h"

class FieldMoviePlayer;
class FieldMovieSlot;
class FieldChangeMovie;
struct FieldVec4A;
class LibMoviePlayer;
struct ResidentHeap;

/** Script movie played on a quad placed in the scene, with vtable D_157020 in main data. */
class FieldMovieSlot : public FieldListObject
{
public:
    /** @brief Start with no movie, heap or player. */
    FieldMovieSlot();

    virtual ~FieldMovieSlot();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void release();

    /**
     * @brief Report this slot's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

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
#ifndef SO3_FIELD_1070
    s32 delay;
#endif
    s32 movie;
    u8 play_pending : 1;
    u8 playing : 1;
    u8 unk24_2 : 1;
    u8 finished : 1;
    u8 failed : 1;
    u8 unk24_5_7 : 3;
};

/**
 * @brief Script movie played full screen while the field changes, with vtable D_157040 in main data.
 *
 * Its FieldCallback base hears from the field change request once the old field is released.
 */
class FieldChangeMovie : public FieldListObject, public FieldCallback
{
public:
    /** @brief Start with no movie queued, no heaps and no player. */
    FieldChangeMovie();

    virtual ~FieldChangeMovie();

    /**
     * @brief Report this object's default list kind.
     * @return Always 2.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void release();

    /**
     * @brief Run the movie: stop the field and request the next scene, build the player once the resources are free,
     *        play the movie when the music has stopped, and release everything when it ends or is skipped.
     */
    virtual void update();

    /**
     * @brief Note that the field change has released the old field, so the player can be built.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Create the movie player's heaps, resuming after the last one made.
     * @return 1 when every heap exists, 0 when the player has no heap or one can't be made.
     */
    u32 create_heaps();

    /**
     * @brief Queue a movie and the field to change to, unless that movie is already queued.
     * @param index Movie table index.
     * @param field_index Field resource index to change to.
     */
    void queue_movie(s32 index, u32 field_index);

    ResidentHeap* heap;
    LibMoviePlayer* player;
    s32 movie_index;
    u32 field_index;
    s32 heap_count;
    float release_delay;
    u8 play_pending : 1;
    u8 playing : 1;
    u8 change_requested : 1;
    u8 unload_player : 1;
    u8 finished : 1;
    u8 failed : 1;
    u8 field_released : 1;
    u8 player_built : 1;
};

/** Field movie player with vtable D_156F90. */
class FieldMoviePlayer : public LibMoviePlayer
{
public:
    /**
     * @brief Initialize the player for a frame size.
     * @param width Frame width.
     * @param height Frame height.
     */
#ifdef SO3_FIELD_1070
    FieldMoviePlayer(s32 width, s32 height);
#else
    FieldMoviePlayer(s32 width, s32 height) : LibMoviePlayer(width, height)
    {
        type_id = 0xC00;
        draw_flags &= ~LIB_DRAW_FLAG_0400;
    }
#endif

    virtual ~FieldMoviePlayer();

    /**
     * @brief Report this player's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /**
     * @brief Build the next frame's packet at the player's screen position, fading its colour in.
     * @param matrix Matrix passed on to the frame packet builder.
     * @param context Opaque caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    LibMatrix44Value placement;
#ifdef SO3_FIELD_1070
    FieldVec4B translation;
#else
    FieldVec4A translation;
#endif
    FieldVec4A rotation;
    float position[2];
    u32 colour;
    float fade_duration;
    float fade_time;
};

/** Field movie decoder state with vtable D_156F80, which owns the movie texture. */
struct FieldMovieDecoderState : public LibMovieState
{
#ifdef SO3_FIELD_1070
    FieldMovieDecoderState();

#endif
    /** @brief Release the movie texture, then free the frame buffers. */
    virtual ~FieldMovieDecoderState();

    u8 unk8100[0x4040];
};

#endif
