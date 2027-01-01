#ifndef SO3_OVERLAYS_3454_00_BATTLE_SPRITES_H
#define SO3_OVERLAYS_3454_00_BATTLE_SPRITES_H

#include "types.h"
#include "gs.h"
#include "overlays/3454-00/battle_data.h"

#define BATTLE_QUAD_PRIM (GS_PRIM_TRIANGLE_STRIP | GS_PRIM_IIP | GS_PRIM_ABE | GS_PRIM_CTXT)
#define BATTLE_SPRITE_PRIM (GS_PRIM_SPRITE | GS_PRIM_TME | GS_PRIM_ABE | GS_PRIM_CTXT)
#define BATTLE_SPRITE_STRIP_PRIM (GS_PRIM_TRIANGLE_STRIP | GS_PRIM_TME | GS_PRIM_ABE | GS_PRIM_CTXT)
#define BATTLE_PIXEL_SPRITE_PRIM (GS_PRIM_SPRITE | GS_PRIM_TME | GS_PRIM_ABE | GS_PRIM_FST | GS_PRIM_CTXT)
#define BATTLE_IMAGE_TEX0 (GS_TEX0_TBW(8) | GS_TEX0_PSM(GS_PSMT4HH) | GS_TEX0_TW(9) | GS_TEX0_TH(8) | GS_TEX0_TCC)
#define BATTLE_FACE_TEX0 (GS_TEX0_TBW(4) | GS_TEX0_PSM(GS_PSMT8H) | GS_TEX0_TW(8) | GS_TEX0_TH(7) | GS_TEX0_TCC)
#define BATTLE_PALETTE_TEX0 (GS_TEX0_PSM(GS_PSMT8) | GS_TEX0_TW(8) | GS_TEX0_TH(8) | GS_TEX0_TCC | GS_TEX0_CLD(4))

/** Texture region and size of one image in the battle's image tables. */
struct BattleImageRegion
{
    u32 uv_start;
    u32 uv_end;
    u16 width;
    u16 height;
    u8 palette_row;
    u8 unk0d[0x3];
};

/** GIF tag and registers of one textured sprite. */
struct BattleSpritePacket
{
    GsGifTag tag;
    s64 primitive;
    u32 color;
    float texture_divisor;
    float uv_start[2];
    s64 start;
    float uv_end[2];
    s64 end;
};

/** Color, texture coordinates and position of a corner. */
struct BattleTexturedCorner
{
    u32 color;
    float texture_divisor;
    float uv[2];
    s64 position;
};

/** GIF tag and registers of a textured strip of four corners, each with its own color. */
struct BattleShadedSpritePacket
{
    GsGifTag tag;
    s64 primitive;
    BattleTexturedCorner corners[4];
    s64 end;
};

/** Color and position of a corner. */
struct BattleShadedCorner
{
    u32 color;
    u8 unk04[0x4];
    s64 position;
};

/** GIF tag and registers of a strip of four corners, each with its own color. */
struct BattleShadedQuadPacket
{
    GsGifTag tag;
    s64 primitive;
    BattleShadedCorner corners[4];
    s64 end;
};

/** GIF tag and registers of a strip of four corners in one color. */
struct BattleFlatQuadPacket
{
    GsGifTag tag;
    s64 primitive;
    u32 color;
    u8 unk1c[0x4];
    s64 corners[4];
};

/** GIF tag and registers of one textured sprite with its texture coordinates in texels. */
struct BattlePixelSpritePacket
{
    GsGifTag tag;
    s64 primitive;
    u32 color;
    float texture_divisor;
    s64 uv_start;
    s64 start;
    s64 uv_end;
    s64 end;
};

/** GIF tag and one GS register with its address. */
struct BattleRegisterPacket
{
    GsGifTag tag;
    s64 value;
    s64 address;
};

/**
 * @brief Find an image of the battle's first image table.
 * @param index Image index.
 * @return Texture region of the image.
 */
static inline BattleImageRegion* get_image(s32 index)
{
    return &g_battle->status->image_table->regions[index];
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
