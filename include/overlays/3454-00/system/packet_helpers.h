#ifndef SO3_OVERLAYS_3454_00_SYSTEM_PACKET_HELPERS_H
#define SO3_OVERLAYS_3454_00_SYSTEM_PACKET_HELPERS_H

#include "types.h"
#include "main/packet.h"
#include "overlays/3454-00/battle_sprites.h"

struct GsGifTag;

/**
 * @brief Set up a GIF tag for four textured vertices, each with its own color.
 * @param tag Tag.
 */
void init_shaded_sprite_tag(GsGifTag* tag);

/**
 * @brief Set up a GIF tag for a textured sprite: one color and two vertices.
 * @param tag Tag.
 */
void init_sprite_tag(GsGifTag* tag);

/**
 * @brief Set up a GIF tag for a quad with a color for each corner.
 * @param tag Tag.
 */
void init_shaded_quad_tag(GsGifTag* tag);

/**
 * @brief Set up a GIF tag for a quad of one color.
 * @param tag Tag.
 */
void init_flat_quad_tag(GsGifTag* tag);

/**
 * @brief Set up a GIF tag for three vertices of one color.
 * @param tag Tag.
 */
void init_flat_triangle_tag(GsGifTag* tag);

/**
 * @brief Set up a GIF tag for one colored vertex.
 * @param tag Tag.
 */
void init_point_tag(GsGifTag* tag);

/**
 * @brief Upload the image and the palette of a texture, each only when it has a destination. The block is freed after
 * the last transfer.
 * @param texture Texture file.
 * @param allocation Block to free afterwards.
 * @param image_format Pixel format of the image.
 * @param image_address Address for the image, or zero.
 * @param palette_address Address for the palette, or zero.
 * @param image_x X position of the image.
 * @param image_y Y position of the image.
 * @param palette_x X position of the palette.
 * @param palette_y Y position of the palette.
 * @param image_buffer_width Buffer width of the image in pixels, or zero for the one in the file.
 * @param palette_buffer_width Buffer width of the palette in pixels, or zero for the one in the file.
 */
void upload_battle_texture(s32 texture, s32 allocation, s32 image_format, s32 image_address, s32 palette_address, s32 image_x, s32 image_y, s32 palette_x, s16 palette_y, s32 image_buffer_width, s32 palette_buffer_width);

/**
 * @brief Write the TEX0 value that loads the palette of the battle images.
 * @param packet Packet to append to.
 * @param block Palette address in blocks.
 */
static inline void load_battle_palette(ResidentPacket* packet, u16 block)
{
    resident_packet_set_tex0_2(packet, (((u64)block << 6) & ~0x3FULL) << 31 | BATTLE_PALETTE_TEX0);
}

/**
 * @brief Choose the battle's image sheet and one of its palettes as the texture.
 * @param buffer Packet to write to.
 * @param palette Palette of 16 colors.
 */
static inline void select_image_palette(ResidentPacket* buffer, s32 palette)
{
    u16 image_page = g_battle->status->image_address;
    u16 palette_block = g_battle->status->palette_address;
    load_battle_palette(buffer, palette_block);
    resident_packet_set_tex0_2(buffer, (u64)image_page | BATTLE_IMAGE_TEX0 | (u64)palette_block << 37 | GS_TEX0_CSA(palette));
}

/**
 * @brief Add the GIF tag and the primitive of a sprite to a packet.
 * @param cursor Write position; moves past the added words.
 * @param tag Tag.
 */
static inline void add_sprite_tag(s64*& cursor, const GsGifTag& tag)
{
    *(GsGifTag*)cursor = tag;
    cursor[2] = BATTLE_SPRITE_PRIM;
    cursor += 3;
}

/**
 * @brief Add the color of a sprite to a packet.
 * @param cursor Write position; moves past the added word.
 * @param opacity Opacity; 1 is opaque.
 * @param color Packed color without alpha.
 */
static inline void add_color(s64*& cursor, float opacity, u32 color)
{
    u32* out = (u32*)cursor;
    cursor++;
    set_color(out, make_color(opacity, color));
}

/**
 * @brief Add a color that has an alpha of its own to a packet, faded.
 * @param cursor Write position; moves past the added word.
 * @param opacity Factor for the alpha.
 * @param color Packed color.
 */
static inline void add_faded_color(s64*& cursor, float opacity, const u32& color)
{
    u32* out = (u32*)cursor;
    cursor++;
    set_color(out, scale_alpha(color, opacity));
}

#endif
