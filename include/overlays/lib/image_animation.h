#ifndef SO3_OVERLAYS_LIB_IMAGE_ANIMATION_H
#define SO3_OVERLAYS_LIB_IMAGE_ANIMATION_H

#include "types.h"
#include "main/main.h"
#include "overlays/lib/clip_region.h"

#ifdef __cplusplus
struct LibImageAnimation;
#else
typedef struct LibImageAnimation LibImageAnimation;
#endif

typedef struct LibImageAnimation LibDrawState64;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize resource pointers, drawing scales, colors, and descriptor defaults.
 * @param state State to initialize.
 */
void lib_draw_state_init(LibDrawState64* state);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** One 16-byte entry of an image resource's animation frame list. */
struct LibImageFrame
{
    u32 uv0;
    u32 uv1;
    u16 width;
    u16 height;
    u8 csa;
    u8 kind;
    u16 duration;
};

/** Frame list header at 0x10 in an image resource: the frame count, then the frames. */
struct LibImageFrameList
{
    u32 count;
    LibImageFrame frames[1];
};

/** Partial frame animation over an image resource's frame list. */
struct LibImageAnimation
{
    /** @brief Initialize resource pointers, drawing scales, colours and format defaults. */
    LibImageAnimation()
    {
        lib_draw_state_init(this);
    }

    /**
     * @brief Start playing from a frame.
     * @param frame Frame index.
     */
    void start(s32 frame);

    /**
     * @brief Count the frame time down and move on when it runs out.
     * @return -1 once the last frame ended, 2 after moving to the next frame, 1 after jumping back, 0 otherwise.
     */
    s8 step();

    /**
     * @brief Use an image resource and, when given, its drawing format.
     * @param resource Image resource.
     * @param format Drawing format, or null to keep the current one.
     */
    void set_resource(void* resource, const LibImageFormat* format);

    /**
     * @brief Use one of the field runtime's display chunks, with the default drawing format for its range.
     * @param id Chunk index; below 34 and from 34 on use different defaults.
     */
    void set_display_chunk(s32 id);

    /**
     * @brief Set the drawing position.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    void set_position(float x, float y)
    {
        unk18 = x;
        unk1c = y;
    }

    u32 unk00;
    void* resource;
    LibImageFrame* frame;
    u32 frame_count;
    s32 index;
    float timer;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    float unk50;
    LibImageFormat format;
    s8 state;
    u8 active;
    s8 unk5e;
    u8 unk5f;
    u8 unk60;
    u8 unk61[3];
};
#endif

#endif
