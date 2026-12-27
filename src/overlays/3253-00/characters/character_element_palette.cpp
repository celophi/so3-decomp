#include "overlays/3253-00/outside_functions.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/lib/scene.h"

class BattleActor;

/**
 * @brief Set the colors of the tint palettes of an actor to a point between the old and the new tint.
 */
void BattleActor::blend_tint()
{
    BattleTintTexture* texture = tint_textures;
    float old_share;
    float new_share = tint_time / tint_duration;
    old_share = 1.0f - new_share;

    for (s32 texture_index = 0; texture_index < 8; texture_index++, texture++)
    {
        s32 palette_count = texture->palette_count;
        BattleTintPalette* palettes = texture->palettes;

        for (s32 i = 0; i < palette_count; i++)
        {
            if (palettes[i].source != 0)
            {
                BattleTextureImage* image = palettes[i].image;
                image->revision++;
                s32 color_count = image->color_count;
                BattlePaletteColor* shown_colors = palettes[i].shown_colors;
                BattlePaletteColor* old_colors;
                BattlePaletteColor* new_colors = palettes[i].new_colors;
                old_colors = palettes[i].old_colors;

                for (s32 j = 0; j < color_count; j++)
                {
                    const BattlePaletteColor* new_color = &new_colors[j];
                    BattlePaletteColor* shown_color = &shown_colors[j];
                    const BattlePaletteColor* old_color = &old_colors[j];
                    float red = new_share * new_color->red;
                    red += old_share * old_color->red;
                    float green = new_share * new_color->green;
                    green += old_share * old_color->green;
                    float blue = new_share * new_color->blue;
                    blue += old_share * old_color->blue;
                    shown_color->red = (u32)red;
                    shown_color->green = (u32)green;
                    shown_color->blue = (u32)blue;
                }
            }
        }
    }
}

/**
 * @brief Start to tint the model of an actor for a condition, or to remove a tint.
 *
 * A stronger condition that still lasts keeps its tint.
 *
 * @param tint 0 for petrified, 1 for frozen, 2 for poisoned, 3 and more to end one.
 * @param duration Time the change takes.
 * TODO: My guess is that the three tints belong to these conditions, from the character flags that are tested.
 */
void BattleActor::start_condition_tint(u8 tint, float duration)
{
    float red;
    float green;
    float blue;
    bool tinted = true;
    s32 flags = character_flags(record);

    switch (tint)
    {
    case 0:
        red = 0.96f;
        green = 0.9f;
        blue = 0.73f;
        break;
    case 1:
        if (flags & 4)
        {
            return;
        }

        red = 0.5f;
        green = 0.85f;
        blue = 1.0f;
        break;
    case 2:
        if (flags & 0x24)
        {
            return;
        }

        red = 0.4f;
        green = 0.95f;
        blue = 0.55f;
        break;
    case 3:
        if (flags & 0x20)
        {
            red = 0.5f;
            green = 0.85f;
            blue = 1.0f;
        }
        else if (flags & 8)
        {
            red = 0.4f;
            green = 0.95f;
            blue = 0.55f;
        }
        else
        {
            tinted = false;
            blue = green = red = 1.0f;
        }

        break;
    case 4:
        if (flags & 4)
        {
            return;
        }

        if (flags & 8)
        {
            red = 0.4f;
            green = 0.95f;
            blue = 0.55f;
        }
        else
        {
            tinted = false;
            blue = green = red = 1.0f;
        }

        break;
    default:
        if (flags & 0x24)
        {
            return;
        }

        tinted = false;
        blue = green = red = 1.0f;
        break;
    }

    BattleTintTexture* texture = tint_textures;

    for (s32 i = 0; i < 8; i++, texture++)
    {
        s32 count = texture->palette_count;
        BattleTintPalette* palette = texture->palettes;

        for (s32 j = 0; j < count; j++, palette++)
        {
            if (palette != 0)
            {
                s32 color_count = palette->source->color_count;
                memcpy(palette->old_colors, palette->shown_colors, color_count * 4);
                const BattlePaletteColor* source;

                if (tinted)
                {
                    source = palette->gray_colors;
                }
                else
                {
                    source = palette->source_colors;
                }

                BattlePaletteColor* new_color = palette->new_colors;

                for (s32 k = 0; k < color_count; k++)
                {
                    new_color->red = (u32)(red * (float)(u32)source->red);
                    new_color->green = (u32)(green * (float)(u32)source->green);
                    new_color->blue = (u32)(blue * (float)(u32)source->blue);
                    source++;
                    new_color++;
                }
            }
        }
    }

    tint_duration = duration;
    tint_time = 0;
}

struct Battle281180Section
{
    u16 width;
    u16 height;
    u8 unk04[0x4];
    s32 unk08;
};

struct Battle281180Picture
{
    s32 magic;
    u8 unk04[0x8];
    s32 next_offset;
    u8 unk10[1];
};

struct Battle281180Texture
{
    u8 unk00[0x28];
    BattleTextureImage* image;
    u8 unk2c[0x4];
    Battle281180Picture picture;
    u8 unk41[0xF];
};

struct Battle281180Node
{
    s32 next_offset;
    s16 type;
    s16 slot;
    u32 unk08;
    u32 unk0c;
    u8 unk10[0x10];
    Battle281180Texture* texture;
    u8 unk24[0x4];
    union
    {
        s32 image_offset;
        BattleTextureImage* image;
    };
};

struct Battle281180Resource
{
    u8 unk00[0x8];
    u8* data;
    u8 unk0c[0x10];
    u8 unk1c;
};

struct Battle281180Model
{
    u8 unk00[0x8];
    s32 node_offset;
    u8 unk0c[0x2C];
    s32 unk38;
    u8 unk3c[0x4];
    s32 node_count;
};

struct Battle281180Part
{
    u8 unk00[0x634];
    Battle281180Resource* resource;
    u8 unk638[0x1EC];
    BattleTintTexture* tint_textures[1];
};

#define PICTURE_MAGIC 0x534946

/**
 * @brief Round an address up to a texture boundary.
 * @param address Address.
 * @return Address on a 128 byte boundary.
 */
static inline u8* align_texture(u8* address)
{
    return (u8*)(((s32)address + 0x7F) & ~0x7F);
}

/**
 * @brief Model of a resource.
 * @param resource Resource.
 * @return Model, or zero when it is not loaded.
 */
static inline Battle281180Model* get_model(Battle281180Resource* resource)
{
    u8* data = resource->data;

    if (data == 0)
    {
        return 0;
    }

    if (resource->unk1c != 0)
    {
        return (Battle281180Model*)(data + 0x10);
    }

    return (Battle281180Model*)(align_texture(data) + 0x10);
}

/**
 * @brief Image of a texture.
 * @param texture Texture.
 * @return Its image, or the one stored behind it.
 */
static inline BattleTextureImage* get_image(Battle281180Texture* texture)
{
    BattleTextureImage* image = texture->image;

    if (image != 0)
    {
        return image;
    }

    return (BattleTextureImage*)texture->picture.unk10;
}

/**
 * @brief Picture that follows another.
 * @param picture Picture.
 * @return Next one, or zero after the last.
 */
static inline Battle281180Picture* next_picture(Battle281180Picture* picture)
{
    if (picture->next_offset == 0)
    {
        return 0;
    }

    return (Battle281180Picture*)((u8*)picture + picture->next_offset);
}

/**
 * @brief Palette of an image.
 * @param image Image.
 * @return Palette.
 */
static inline u8* get_palette(BattleTextureImage* image)
{
    return (u8*)image + image->palette_offset + 0x80;
}

/**
 * @brief Turn a palette gray.
 * @param tint Palette to work on.
 * @param count Number of colors.
 */
static inline void make_gray(BattleTintPalette* tint, s32 count)
{
    BattlePaletteColor* to = tint->gray_colors;
    BattlePaletteColor* from = tint->shown_colors;

    for (s32 i = 0; i < count; i++)
    {
        u8 gray = (u32)ee_min(0.31f * from->red + 0.587f * from->green + 0.15f * from->blue, 255.0f);

        to->red = gray;
        to->green = gray;
        to->blue = gray;
        to->alpha = from->alpha;
        from++;
        to++;
    }
}

/**
 * @brief Show a message in a color on the debug text layer.
 * @param message Text object to use.
 * @param text Message.
 * @param color Color of the text.
 */
static inline void show_colored_debug_text(BattleDebugText* message, const char* text, u32 color)
{
    message->color = color;
    memcpy(message->text, text, strlen(text));
    battle_add_debug_text(g_battle->app->effect_textures->debug_texts, message);
}

/**
 * @brief Copy the palettes of every texture of an actor's model, and make gray versions for tinting.
 */
void BattleActor::create_tint_palettes()
{
    void* scene = this->model;
    Battle281180Part* part = (Battle281180Part*)lib_find_renderable_entry((LibEntryManager*)scene, 0);

    while (part != 0)
    {
        Battle281180Model* model = get_model(part->resource);

        if (model->unk38 == 0)
        {
            part = (Battle281180Part*)lib_find_next_renderable_entry((const LibEntryManager*)scene, part);
            continue;
        }

        Battle281180Texture* texture;
        Battle281180Node* node = (Battle281180Node*)((u8*)model + model->node_offset);

        for (s32 i = 0; i < model->node_count; i++)
        {
            s16 type = node->type;
            s16 slot = node->slot;
            BattleTextureImage* image;
            s32 index;
            BattleTintPalette* palette;
            texture = (Battle281180Texture*)node;
            image = 0;
            bool is_reference = false;

            if (type == 1)
            {
                if (node->texture != 0)
                {
                    texture = node->texture;
                }
                else
                {
                    texture = (Battle281180Texture*)func_004D6230(part, node->unk08, node->unk0c);
                }

                if (texture != 0)
                {
                    image = texture->image;
                    type = 0;
                }
                else
                {
                    printf(D_3E1850);
                }

                is_reference = true;
            }
            else if (type == 4)
            {
                type = 0;
                image = (BattleTextureImage*)((u8*)node + node->image_offset);
            }
            else if (type == 5)
            {
                image = node->image;
            }

            if (type == 0 || type == 5)
            {
                if (image == 0)
                {
                    image = get_image(texture);
                }

                if (image->color_count == 0)
                {
                    if (image->section_offset == 0)
                    {
                        printf(D_3E1880, battle_slot);
                    }
                    else
                    {
                        printf(D_3E18A0, battle_slot);
                        s32 character_id = record->character_id;
                        char text[0x30];
                        sprintf(text, g_use_full_color_texture_text);

                        if (character_id == 0)
                        {
                            char name[0x20];
                            sprintf(name, g_enemy_format, character_id);
                            strcat(text, name);
                        }
                        else
                        {
                            char name[0x20];
                            sprintf(name, g_player_format, character_id);
                            strcat(text, name);
                        }

                        show_colored_debug_text(new (185, g_chr_element_change_clut_cpp_name) BattleDebugText, text, 0x800000FF);
                    }
                }
                else
                {
                    s32 count = 1;
                    bool found = false;
                    BattleTintTexture* entry = tint_textures;
                    index = 0;

                    for (; index < 8; index++)
                    {
                        if (entry->palettes == 0)
                        {
                            Battle281180Picture* picture = &texture->picture;

                            while (true)
                            {
                                picture = next_picture(picture);

                                if (picture == 0 || picture->magic != PICTURE_MAGIC)
                                {
                                    break;
                                }

                                count++;
                            }

                            entry->palette_count = count;
                            palette = new (208, g_chr_element_change_clut_cpp_name) BattleTintPalette[count];

                            if (palette == 0)
                            {
                                debug_report_error(209, g_chr_element_change_clut_cpp_name, 0x57, 0, 0, 0, 0);
                                debug_show_errors(0);
                            }

                            entry->palettes = palette;
                            break;
                        }

                        if (entry->palettes->source == image)
                        {
                            found = true;

                            if (is_reference)
                            {
                                printf(D_3E1920, battle_slot, index);
                            }

                            break;
                        }

                        entry++;
                    }

                    if (index >= 8)
                    {
                        debug_report_error(226, g_chr_element_change_clut_cpp_name, 0x18A9D, 0, 0, 0, 0);
                    }

                    if (!found)
                    {
                        Battle281180Picture* picture = &texture->picture;
                        palette = entry->palettes;
                        Battle281180Picture* next = next_picture(picture);

                        if (next != 0 && next->magic == PICTURE_MAGIC)
                        {
                            image = (BattleTextureImage*)picture->unk10;
                        }

                        for (s32 j = 0; j < count; j++)
                        {
                            Battle281180Section* section;
                            s32 size;

                            palette->source = image;
                            palette->source_colors = (BattlePaletteColor*)get_palette(image);
                            section = 0;

                            if (image->section_offset != 0)
                            {
                                section = (Battle281180Section*)((u8*)image + image->section_offset);

                                size = ((u8*)image + section->unk08 + 0x80) - (u8*)image;
                            }
                            else
                            {
                                u8* end = (u8*)image + image->palette_offset;

                                end += image->color_count * 8 + 0x80;
                                size = end - (u8*)image;
                            }

                            palette->memory = new (264, g_chr_element_change_clut_cpp_name) u8[size + 0x80];

                            if (palette->memory == 0)
                            {
                                debug_report_error(265, g_chr_element_change_clut_cpp_name, 0x57, 0, 0, 0, 0);
                                debug_show_errors(0);
                            }

                            BattleTextureImage* copy = (BattleTextureImage*)align_texture((u8*)palette->memory);
                            memcpy(copy, image, size);
                            palette->image = copy;
                            palette->shown_colors = (BattlePaletteColor*)get_palette(copy);
                            image = copy;
                            image->id = j + (index * 10 + (battle_slot * 100 + 200));
                            image->revision = 1;

                            if (section != 0)
                            {
                                s32 palette_width;
                                s32 palette_height;
                                s32 width = section->width;
                                s32 height = section->height;

                                if (image->flags & 1)
                                {
                                    palette_width = 0x100;
                                    palette_height = 1;

                                    if (image->flags & 0x2000)
                                    {
                                        width <<= 1;
                                        height <<= 1;
                                    }
                                }
                                else
                                {
                                    palette_width = 0x10;
                                    palette_height = image->color_count >> 4;

                                    if (image->flags & 0x2000)
                                    {
                                        width <<= 1;
                                        height <<= 2;
                                    }
                                }

                                u8 slot_index = battle_slot;
                                s32 number = j + (index * 10 + (slot_index * 100 + 200));
                                printf(D_3E1940, slot_index, index, j, size, width, height, palette_width, palette_height, number);
                            }
                            else
                            {
                                s32 palette_width;
                                s32 palette_height;

                                if (image->flags & 1)
                                {
                                    palette_width = 0x100;
                                    palette_height = 1;
                                }
                                else
                                {
                                    palette_width = 0x10;
                                    palette_height = image->color_count >> 4;
                                }

                                s32 number = j + (index * 10 + (battle_slot * 100 + 200));

                                if (type != 5)
                                {
                                    printf(D_3E1990, battle_slot, index, j, size, palette_width, palette_height, number);
                                }
                                else
                                {
                                    printf(D_3E19D0, battle_slot, index, j, size, palette_width, palette_height, number);
                                }
                            }

                            s32 color_count = image->color_count;

                            palette->gray_colors = new (322, g_chr_element_change_clut_cpp_name) BattlePaletteColor[color_count];
                            palette->old_colors = new (323, g_chr_element_change_clut_cpp_name) BattlePaletteColor[color_count];
                            palette->new_colors = new (324, g_chr_element_change_clut_cpp_name) BattlePaletteColor[color_count];

                            if (palette->gray_colors == 0)
                            {
                                debug_report_error(325, g_chr_element_change_clut_cpp_name, 0x57, 0, 0, 0, 0);
                                debug_show_errors(0);
                            }

                            if (palette->old_colors == 0)
                            {
                                debug_report_error(326, g_chr_element_change_clut_cpp_name, 0x57, 0, 0, 0, 0);
                                debug_show_errors(0);
                            }

                            if (palette->new_colors == 0)
                            {
                                debug_report_error(327, g_chr_element_change_clut_cpp_name, 0x57, 0, 0, 0, 0);
                                debug_show_errors(0);
                            }

                            make_gray(palette, color_count);
                            picture = next_picture(picture);

                            if (picture != 0 && picture->magic == PICTURE_MAGIC)
                            {
                                image = (BattleTextureImage*)picture->unk10;
                            }

                            palette++;
                        }
                    }

                    part->tint_textures[slot] = entry;
                }
            }

            node = (Battle281180Node*)((u8*)model + node->next_offset);
        }

        part = (Battle281180Part*)lib_find_next_renderable_entry((const LibEntryManager*)scene, part);
    }
}

/**
 * @brief Free the palettes that were made for tinting.
 */
void BattleActor::free_tint_palettes()
{
    for (s32 j = 0; j < 8; j++)
    {
        BattleTintPalette* palettes = tint_textures[j].palettes;

        if (palettes != 0)
        {
            s32 count = tint_textures[j].palette_count;

            for (s32 i = 0; i < count; i++)
            {
                operator delete[](palettes[i].memory);
                palettes[i].memory = 0;
                delete[] palettes[i].gray_colors;
                palettes[i].gray_colors = 0;
                delete[] palettes[i].old_colors;
                palettes[i].old_colors = 0;
                delete[] palettes[i].new_colors;
                palettes[i].new_colors = 0;
            }

            delete[] tint_textures[j].palettes;
            tint_textures[j].palettes = 0;
        }

        tint_textures[j].palette_count = 0;
    }
}
