#ifndef SO3_OVERLAYS_3454_00_BATTLE_TINT_H
#define SO3_OVERLAYS_3454_00_BATTLE_TINT_H

#include "types.h"

/** One color of a palette. */
struct BattlePaletteColor
{
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
};

/** Header of an image of a model texture. Its palette follows the pixels. */
struct BattleTextureImage
{
    u16 flags;
    u16 color_count;
    s32 id;
    s32 revision;
    s32 section_offset;
    u8 unk10[0x4];
    s32 palette_offset;
};

/** Copy of one image of an actor's model whose palette can be tinted. */
struct BattleTintPalette
{
    BattleTextureImage* source;
    BattlePaletteColor* source_colors;
    void* memory;
    BattleTextureImage* image;
    BattlePaletteColor* shown_colors;
    BattlePaletteColor* gray_colors;
    BattlePaletteColor* old_colors;
    BattlePaletteColor* new_colors;
};

/** The tint palettes of one texture. */
struct BattleTintTexture
{
    s32 palette_count;
    BattleTintPalette* palettes;
};

#endif
