#include "overlays/3253-00/characters/character_element_palette.h"
#include "overlays/3253-00/outside_functions.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

struct Battle280070Object2;
struct Battle280070Object3;
struct Battle280070Object4;
struct Battle280070Object5;
struct Battle280070Object6;
struct Battle280310Object3;
struct Battle280310Object5;
struct Battle280310Object6;
struct Battle2817A0Object;

void* func_00100E10(u32 size, s32 line, const char* file);

struct Battle280070Object
{
    s32 unk00;
    Battle280070Object2* unk04;
};

struct Battle280070Object8
{
    s32 unk00;
    u8 unk04[0x8];
    Battle280070Object3* unk0c;
    Battle280070Object4* unk10;
    u8 unk14[0x4];
    Battle280070Object6* unk18;
    Battle280070Object5* unk1c;
};

struct Battle280070Object2
{
    Battle280070Object8 unk00[1];
};

struct Battle280070Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u8 unk04[0x4];
    s32 unk08;
};

struct Battle280070Object9
{
    s8 unk00;
    s8 unk01;
    s8 unk02;
    u8 unk03[0x1];
};

struct Battle280070Object4
{
    Battle280070Object9 unk00[1];
};

struct Battle280070Object10
{
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03[0x1];
};

struct Battle280070Object5
{
    Battle280070Object10 unk00[1];
};

struct Battle280070Object11
{
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03[0x1];
};

struct Battle280070Object6
{
    Battle280070Object11 unk00[1];
};

/**
 * @brief Set the colors of the tint palettes of an actor to a point between the old and the new tint.
 * @param self Actor.
 */
void blend_tint(BattleActor* self)
{
    Battle280070Object* group = (Battle280070Object*)&self->tint_palette_count;
    s32 group_index = 0;
    float old_share;
    float new_share = self->tint_time / self->tint_duration;
    old_share = 1.0f - new_share;

    do
    {
        s32 palette_count = group->unk00;
        Battle280070Object2* palettes = group->unk04;

        for (s32 i = 0; i < palette_count; i++)
        {
            if (palettes->unk00[i].unk00 != 0)
            {
                Battle280070Object3* shown_palette = palettes->unk00[i].unk0c;
                shown_palette->unk08++;
                s32 color_count = shown_palette->unk02;
                Battle280070Object4* shown_colors = palettes->unk00[i].unk10;
                Battle280070Object6* old_colors;
                Battle280070Object5* new_colors = palettes->unk00[i].unk1c;
                old_colors = palettes->unk00[i].unk18;

                for (s32 j = 0; j < color_count; j++)
                {
                    const u8* new_color = &new_colors->unk00[j].unk00;
                    u8* shown_color = (u8*)&shown_colors->unk00[j].unk00;
                    const u8* old_color = &old_colors->unk00[j].unk00;
                    float red = new_share * new_color[0];
                    red += old_share * old_color[0];
                    float green = new_share * new_color[1];
                    green += old_share * old_color[1];
                    float blue = new_share * new_color[2];
                    blue += old_share * old_color[2];
                    shown_color[0] = (u32)red;
                    shown_color[1] = (u32)green;
                    shown_color[2] = (u32)blue;
                }
            }
        }

        group_index++;
        group++;
    } while (group_index < 8);
}

struct Battle280310Object2
{
    s32 unk00;
    Battle280310Object5* unk04;
};

struct Battle280310Object4
{
    u8 unk00[0x6F8];
    float unk6f4;
    s32 unk6f8;
    u8 unk6fc[0x444];
    Battle280310Object2 unkb44[8];
    LibCharacterRecord* unkb84;
};

struct Battle280310Object
{
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03[0x1];
};

struct Battle280310Object5
{
    Battle280310Object6* unk00;
    Battle280310Object* unk04;
    u8 unk08[0x8];
    s32 unk10;
    Battle280310Object* unk14;
    s32 unk18;
    Battle280310Object3* unk1c;
};

struct Battle280310Object6
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle280310Object3
{
    s8 unk00;
    s8 unk01;
    s8 unk02;
    u8 unk03[0x1];
};

/**
 * @brief Start to tint the model of an actor for a condition, or to remove a tint.
 *
 * A stronger condition that still lasts keeps its tint.
 *
 * @param self Actor.
 * @param tint 0 for petrified, 1 for frozen, 2 for poisoned, 3 and more to end one.
 * @param duration Time the change takes.
 * TODO: My guess is that the three tints belong to these conditions, from the character flags that are tested.
 */
void start_condition_tint(Battle280310Object4* self, u8 tint, float duration)
{
    float red;
    float green;
    float blue;
    bool tinted = true;
    s32 flags = character_flags(self->unkb84);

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

    Battle280310Object2* group = self->unkb44;

    for (s32 i = 0; i < 8; i++, group++)
    {
        s32 count = group->unk00;
        Battle280310Object5* part = group->unk04;

        for (s32 j = 0; j < count; j++, part++)
        {
            if (part != 0)
            {
                s32 color_count = part->unk00->unk02;
                memcpy((void*)part->unk18, (void*)part->unk10, color_count * 4);
                const Battle280310Object* source;

                if (tinted)
                {
                    source = part->unk14;
                }
                else
                {
                    source = part->unk04;
                }

                Battle280310Object3* new_color = part->unk1c;

                for (s32 k = 0; k < color_count; k++)
                {
                    new_color->unk00 = (u32)(red * (float)(u32)source->unk00);
                    new_color->unk01 = (u32)(green * (float)(u32)source->unk01);
                    new_color->unk02 = (u32)(blue * (float)(u32)source->unk02);
                    source++;
                    new_color++;
                }
            }
        }
    }

    self->unk6f4 = duration;
    self->unk6f8 = 0;
}

struct Battle281180Palette
{
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
};

struct Battle281180Section
{
    u16 width;
    u16 height;
    u8 unk04[0x4];
    s32 unk08;
};

struct Battle281180Image
{
    u16 flags;
    u16 color_count;
    s32 unk04;
    s32 unk08;
    s32 section_offset;
    u8 unk10[0x4];
    s32 palette_offset;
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
    Battle281180Image* image;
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
        Battle281180Image* image;
    };
};

struct Battle281180GrayImage
{
    Battle281180Image* source;
    Battle281180Palette* source_palette;
    void* memory;
    Battle281180Image* image;
    Battle281180Palette* palette;
    Battle281180Palette* gray;
    Battle281180Palette* from;
    Battle281180Palette* to;
};

struct Battle281180GrayImages
{
    s32 count;
    Battle281180GrayImage* images;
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
    Battle281180GrayImages* gray_images[1];
};

struct Battle281180Object14
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x50D];
    u8 unk561;
    u8 unk562[0x5E2];
    Battle281180GrayImages unkb44[8];
    LibCharacterRecord* unkb84;
};

s32 func_004A1120(void* object0, const char* name);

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
static inline Battle281180Image* get_image(Battle281180Texture* texture)
{
    Battle281180Image* image = texture->image;

    if (image != 0)
    {
        return image;
    }

    return (Battle281180Image*)texture->picture.unk10;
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
static inline u8* get_palette(Battle281180Image* image)
{
    return (u8*)image + image->palette_offset + 0x80;
}

/**
 * @brief Turn a palette gray.
 * @param to Gray colors.
 * @param from Colors.
 * @param count Number of colors.
 */
static inline void make_gray(Battle281180GrayImage* images, s32 count)
{
    Battle281180Palette* to = images->gray;
    Battle281180Palette* from = images->palette;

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
    battle_add_debug_text(g_battle->app->clut_changer->debug_texts, message);
}

/**
 * @brief Copy the palettes of every texture of an actor's model, and make gray versions for tinting.
 * @param self Actor to set up.
 */
void create_tint_palettes(Battle281180Object14* self)
{
    void* scene = self->unk50;
    Battle281180Part* part = (Battle281180Part*)func_004A1120(scene, 0);

    while (part != 0)
    {
        Battle281180Model* model = get_model(part->resource);

        if (model->unk38 == 0)
        {
            part = (Battle281180Part*)func_004A0690(scene, part);
            continue;
        }

        Battle281180Texture* texture;
        Battle281180Node* node = (Battle281180Node*)((u8*)model + model->node_offset);

        for (s32 i = 0; i < model->node_count; i++)
        {
            s16 type = node->type;
            s16 slot = node->slot;
            Battle281180Image* image;
            s32 index;
            Battle281180GrayImage* gray;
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
                image = (Battle281180Image*)((u8*)node + node->image_offset);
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
                        printf(D_3E1880, self->unk561);
                    }
                    else
                    {
                        printf(D_3E18A0, self->unk561);
                        s32 character_id = self->unkb84->character_id;
                        char text[0x30];
                        sprintf(text, D_3E18C0);

                        if (character_id == 0)
                        {
                            char name[0x20];
                            sprintf(name, D_3E18E0, character_id);
                            strcat(text, name);
                        }
                        else
                        {
                            char name[0x20];
                            sprintf(name, D_3E18F0, character_id);
                            strcat(text, name);
                        }

                        show_colored_debug_text(new (185, D_3E1900) BattleDebugText, text, 0x800000FF);
                    }
                }
                else
                {
                    s32 count = 1;
                    bool found = false;
                    Battle281180GrayImages* entry = self->unkb44;
                    index = 0;

                    for (; index < 8; index++)
                    {
                        if (entry->images == 0)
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

                            entry->count = count;
                            gray = new (208, D_3E1900) Battle281180GrayImage[count];

                            if (gray == 0)
                            {
                                func_115C20(209, D_3E1900, 0x57, 0, 0, 0, 0);
                                func_001158F0(0);
                            }

                            entry->images = gray;
                            break;
                        }

                        if (entry->images->source == image)
                        {
                            found = true;

                            if (is_reference)
                            {
                                printf(D_3E1920, self->unk561, index);
                            }

                            break;
                        }

                        entry++;
                    }

                    if (index >= 8)
                    {
                        func_115C20(226, D_3E1900, 0x18A9D, 0, 0, 0, 0);
                    }

                    if (!found)
                    {
                        Battle281180Picture* picture = &texture->picture;
                        gray = entry->images;
                        Battle281180Picture* next = next_picture(picture);

                        if (next != 0 && next->magic == PICTURE_MAGIC)
                        {
                            image = (Battle281180Image*)picture->unk10;
                        }

                        for (s32 j = 0; j < count; j++)
                        {
                            Battle281180Section* section;
                            s32 size;

                            gray->source = image;
                            gray->source_palette = (Battle281180Palette*)get_palette(image);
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

                            gray->memory = new (264, D_3E1900) u8[size + 0x80];

                            if (gray->memory == 0)
                            {
                                func_115C20(265, D_3E1900, 0x57, 0, 0, 0, 0);
                                func_001158F0(0);
                            }

                            Battle281180Image* copy = (Battle281180Image*)align_texture((u8*)gray->memory);
                            memcpy(copy, image, size);
                            gray->image = copy;
                            gray->palette = (Battle281180Palette*)get_palette(copy);
                            image = copy;
                            image->unk04 = j + (index * 10 + (self->unk561 * 100 + 200));
                            image->unk08 = 1;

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

                                u8 slot_index = self->unk561;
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

                                s32 number = j + (index * 10 + (self->unk561 * 100 + 200));

                                if (type != 5)
                                {
                                    printf(D_3E1990, self->unk561, index, j, size, palette_width, palette_height, number);
                                }
                                else
                                {
                                    printf(D_3E19D0, self->unk561, index, j, size, palette_width, palette_height, number);
                                }
                            }

                            s32 color_count = image->color_count;

                            gray->gray = new (322, D_3E1900) Battle281180Palette[color_count];
                            gray->from = new (323, D_3E1900) Battle281180Palette[color_count];
                            gray->to = new (324, D_3E1900) Battle281180Palette[color_count];

                            if (gray->gray == 0)
                            {
                                func_115C20(325, D_3E1900, 0x57, 0, 0, 0, 0);
                                func_001158F0(0);
                            }

                            if (gray->from == 0)
                            {
                                func_115C20(326, D_3E1900, 0x57, 0, 0, 0, 0);
                                func_001158F0(0);
                            }

                            if (gray->to == 0)
                            {
                                func_115C20(327, D_3E1900, 0x57, 0, 0, 0, 0);
                                func_001158F0(0);
                            }

                            make_gray(gray, color_count);
                            picture = next_picture(picture);

                            if (picture != 0 && picture->magic == PICTURE_MAGIC)
                            {
                                image = (Battle281180Image*)picture->unk10;
                            }

                            gray++;
                        }
                    }

                    part->gray_images[slot] = entry;
                }
            }

            node = (Battle281180Node*)((u8*)model + node->next_offset);
        }

        part = (Battle281180Part*)func_004A0690(scene, part);
    }
}

struct Battle2817A0Object3
{
    s32 unk00;
    Battle2817A0Object* unk04;
};

struct Battle2817A0Object2
{
    u8 unk00[0xB44];
    Battle2817A0Object3 unkb44[1];
};

struct Battle2817A0Object4
{
    void* unk00;
    u8 unk04[0x8];
    void* unk0c;
    void* unk10;
    void* unk14;
    u8 unk18[0x8];
};

struct Battle2817A0Object
{
    u8 unk00[0x8];
    Battle2817A0Object4 unk08[1];
};

/**
 * @brief Free the palettes that were made for tinting.
 * @param self Actor that owns them.
 */
void free_tint_palettes(Battle2817A0Object2* self)
{
    for (s32 j = 0; j < 8; j++)
    {
        Battle2817A0Object* target = self->unkb44[j].unk04;

        if (target != 0)
        {
            s32 valueb44 = self->unkb44[j].unk00;

            for (s32 i = 0; i < valueb44; i++)
            {
                operator delete[](target->unk08[i].unk00);
                target->unk08[i].unk00 = 0;
                operator delete[](target->unk08[i].unk0c);
                target->unk08[i].unk0c = 0;
                operator delete[](target->unk08[i].unk10);
                target->unk08[i].unk10 = 0;
                operator delete[](target->unk08[i].unk14);
                target->unk08[i].unk14 = 0;
            }

            operator delete[](self->unkb44[j].unk04);
            self->unkb44[j].unk04 = 0;
        }

        self->unkb44[j].unk00 = 0;
    }
}
