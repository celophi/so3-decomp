#ifndef SO3_OVERLAYS_3454_00_BATTLE_SPRITES_H
#define SO3_OVERLAYS_3454_00_BATTLE_SPRITES_H

#include "types.h"
#include "overlays/3454-00/battle_data.h"

/** Texture region and size of one image in the battle's image tables. */
struct BattleImageRegion
{
    u32 uv_start;
    u32 uv_end;
    u16 width;
    u16 height;
    u8 unk0c;
    u8 unk0d[0x3];
};

/** GIF tag and registers of one textured sprite. */
struct BattleSpritePacket
{
    s64 tag[2];
    s64 primitive;
    u32 color;
    float texture_divisor;
    float uv_start[2];
    s64 start;
    float uv_end[2];
    s64 end;
};

/**
 * @brief Find an image of the battle's first image table.
 * @param index Image index.
 * @return Texture region of the image.
 */
static inline BattleImageRegion* get_image(s32 index)
{
    return &((BattleImageRegion*)g_battle->status->image_table->unk04)[index];
}

/**
 * @brief Write a texture coordinate pair as floats.
 * @param out Destination pair.
 * @param uv Packed fixed-point coordinates, u in the low half.
 */
static inline void set_uv(float* out, const u32& uv)
{
    *out++ = 0.00024414f * (float)(uv & 0xFFFF);
    *out = 0.00024414f * (float)((uv >> 16) & 0xFFFF);
}

/**
 * @brief Write a color and its texture divisor.
 * @param out Destination words.
 * @param color Packed color.
 */
static inline void set_color(u32* out, u32 color)
{
    out[0] = color;
    ((float*)out)[1] = 1.0f;
}

/**
 * @brief Pack a color with an alpha given as a fraction.
 * @param alpha Alpha; 1 is opaque.
 * @param color Packed color without alpha.
 * @return Packed color.
 */
static inline u32 make_color(float alpha, u32 color)
{
    return ((u32)(128.0f * alpha) << 24) | color;
}

/**
 * @brief Scale the alpha of a packed color.
 * @param color Packed color.
 * @param factor Alpha factor.
 * @return Color with the scaled alpha.
 */
static inline u32 scale_alpha(u32 color, float factor)
{
    return (color & 0xFFFFFF) | ((u32)((float)(color >> 24) * factor) << 24);
}

/**
 * @brief Scale the alpha of a packed color in place.
 * @param color Packed color.
 * @param factor Alpha factor.
 */
static inline void fade_color(u32& color, float factor)
{
    color = (color & 0xFFFFFF) | ((u32)((float)(color >> 24) * factor) << 24);
}

/**
 * @brief Scale the red, green and blue of a packed color.
 * @param color Packed color.
 * @param factor Brightness factor.
 * @return Color with the scaled channels and the same alpha.
 */
static inline u32 scale_rgb(u32 color, float factor)
{
    return (color & 0xFF000000) | (((u32)((float)((color & 0xFF0000) >> 16) * factor) << 16) | ((u32)((float)(color & 0xFF) * factor) | ((u32)((float)((color & 0xFF00) >> 8) * factor) << 8)));
}

/**
 * @brief Scale the red, green and blue of a packed color in place.
 * @param color Packed color.
 * @param factor Brightness factor.
 */
static inline void scale_rgb_in_place(u32& color, float factor)
{
    color = (color & 0xFF000000) | (((u32)((float)((color & 0xFF0000) >> 16) * factor) << 16) | ((u32)((float)(color & 0xFF) * factor) | ((u32)((float)((color & 0xFF00) >> 8) * factor) << 8)));
}

/**
 * @brief Pack a sprite corner for the XYZ2 register.
 * @param x Horizontal position in pixels.
 * @param y Vertical position in pixels.
 * @param depth Depth value.
 * @return Packed fixed-point position.
 */
static inline s64 pack_position(float x, float y, s32 depth)
{
    return (s64)(s32)(16.0f * x) | (s64)(s32)(16.0f * y) << 16 | (s64)depth << 32;
}

/**
 * @brief Pack a sprite corner given in whole pixels for the XYZ2 register.
 * @param x Horizontal position in pixels.
 * @param y Vertical position in pixels.
 * @param depth Depth value.
 * @return Packed fixed-point position.
 */
static inline s64 pack_position(s32 x, s32 y, s32 depth)
{
    return (s64)(x << 4) | (s64)(y << 4) << 16 | (s64)depth << 32;
}

/**
 * @brief Pack a sprite corner given in whole pixels for the XYZ2 register, working out the vertical part first.
 * @param x Horizontal position in pixels.
 * @param y Vertical position in pixels.
 * @param depth Depth value.
 * @return Packed fixed-point position.
 */
static inline s64 pack_position_y_first(s32 x, s32 y, s32 depth)
{
    return (s64)(y << 4) << 16 | (s64)(x << 4) | (s64)depth << 32;
}

/**
 * @brief Pack a sprite corner that is already in fixed point for the XYZ2 register.
 * @param x Horizontal position in sixteenths of a pixel.
 * @param y Vertical position in sixteenths of a pixel.
 * @param depth Depth value.
 * @return Packed fixed-point position.
 */
static inline s64 pack_fixed_position(s32 x, s32 y, s32 depth)
{
    return (s64)x | (s64)y << 16 | (s64)depth << 32;
}

#endif
