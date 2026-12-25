#include "overlays/3454-00/interface/technique_name.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

struct Battle2601B0Object;
struct Battle2601B0Object3;
struct Battle260420Object2;
struct Battle260420Object3;
class Battle2607C0Object;
struct Battle260870Object;

extern u32 D_1B6098[2];
extern s16 D_1B60A0[4];

struct Battle25F980Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle25F980Object
{
    u8 unk00[0x90];
    Battle25F980Buffer* unk90[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x28];
    s64 unke8;
    s64 unkf0;
    s64 unkf8;
    s64 unk100;
    BattleActor* unk108;
    u8 unk10c[0x8];
    s32 unk114;
    float unk118;
    u8 unk11c[0x4];
    float unk120;
};

struct Battle25F980Texture
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
    u8 unk5a[0x32];
    BattleData_68_8c* unk8c;
};

struct Battle25F980Vertex
{
    u32 unk00;
    u32 unk04;
    s64 unk08;
};

struct Battle25F980Strip
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    Battle25F980Vertex unk18[4];
    s64 unk58;
};

struct Battle25F980Packet
{
    Battle25F980Strip unk00[2];
    s64 unkc0;
    s64 unkc8;
    s64 unkd0;
    u32 unkd8;
    float unkdc;
    float unke0[2];
    s64 unke8;
    float unkf0[2];
    s64 unkf8;
    u8 unk100[1];
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Pack a screen position, y first.
 * @param x X position in pixels.
 * @param y Y position in pixels.
 * @return Packed position with a fixed depth.
 */
static inline s64 pack_y_first(float x, float y)
{
    return (s64)(s32)(16.0f * y) << 16 | (s64)(s32)(16.0f * x) | (s64)0xFFF3E3 << 32;
}

/**
 * @brief Draw the bar behind a technique name, in the color of the actor's side, with the badge of its kind.
 * @param self Technique name panel.
 */
void draw_technique_name(Battle25F980Object* self)
{
    float alpha;
    float scale_x;
    float scale_y;
    float width;
    float x;
    float y;
    float half;
    self->unkbc[self->unkbf] = 0;
    Battle25F980Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    func_0011F140(buffer, *(s64*)0x4ED330);
    u16 page = ((Battle25F980Texture*)g_battle->status)->unk56;
    u16 block = ((Battle25F980Texture*)g_battle->status)->unk58;
    func_0011F020(buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    func_0011F020(buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    Battle25F980Packet* packet = (Battle25F980Packet*)func_0011F860(buffer, 9);
    scale_x = self->unka8;
    scale_y = self->unkac;
    alpha = self->unkb8;
    width = 80.0f + self->unk118;
    half = 0.5f * width;
    x = (float)self->unk98 + scale_x * (320.0f + self->unk120 - half);
    y = 19.85f * scale_y + (float)self->unk9c;
    s32 side = battle_get_side(self->unk108, 0) != 0;
    u32 dark;
    u32 light;

    if (!side)
    {
        dark = 0xFFC050;
        light = 0x70882803;
    }
    else
    {
        dark = 0x40B0D8;
        light = 0x700C34B0;
    }

    float height = 24.2f;
    packet->unk00[0].unk00 = self->unke8;
    packet->unk00[0].unk08 = self->unkf0;
    packet->unk00[0].unk10 = 0x24C;
    packet->unk00[0].unk18[0].unk00 = scale_alpha(dark, alpha);
    packet->unk00[0].unk18[0].unk08 = pack_y_first(x + 24.0f * scale_x, y);
    packet->unk00[0].unk18[1].unk00 = scale_alpha(light, alpha);
    packet->unk00[0].unk18[1].unk08 = pack_y_first(x + half * scale_x, y);
    packet->unk00[0].unk18[2].unk00 = scale_alpha(dark, alpha);
    packet->unk00[0].unk18[2].unk08 = pack_position(x, y + 0.5f * (scale_y * height), 0xFFF3E3);
    packet->unk00[0].unk18[3].unk00 = scale_alpha(light, alpha);
    packet->unk00[0].unk18[3].unk08 = pack_position(x + half * scale_x, y + 0.5f * (scale_y * height), 0xFFF3E3);
    packet->unk00[0].unk58 = 0;
    packet->unk00[1].unk00 = self->unke8;
    packet->unk00[1].unk08 = self->unkf0;
    packet->unk00[1].unk10 = 0x24C;
    packet->unk00[1].unk18[0].unk00 = scale_alpha(light, alpha);
    packet->unk00[1].unk18[0].unk08 = pack_y_first(x + half * scale_x, y);
    packet->unk00[1].unk18[1].unk00 = scale_alpha(dark, alpha);
    packet->unk00[1].unk18[1].unk08 = pack_y_first(x + width * scale_x, y);
    packet->unk00[1].unk18[2].unk00 = scale_alpha(light, alpha);
    packet->unk00[1].unk18[2].unk08 = pack_position(x + half * scale_x, y + 0.5f * (scale_y * height), 0xFFF3E3);
    packet->unk00[1].unk18[3].unk00 = scale_alpha(dark, alpha);
    packet->unk00[1].unk18[3].unk08 = pack_position(x + (width - 24.0f) * scale_x, y + 0.5f * (scale_y * height), 0xFFF3E3);
    packet->unk00[1].unk58 = 0;
    packet->unkc0 = self->unkf8;
    packet->unkc8 = self->unk100;
    packet->unkd0 = 0x256;
    u32* color = (u32*)((s64*)packet + 27);
    set_color(color, scale_alpha(D_1B6098[side], alpha));
    x += half * scale_x;
    y += 12.1f * scale_y;
    BattleImageRegion* image = get_image(D_1B60A0[self->unk114]);
    float image_width = 1.08f * ((float)(u32)image->width * scale_x);
    float image_height = 1.08f * (0.5f * (float)(u32)image->height * scale_y);
    x -= 0.5f * image_width;
    y -= 0.5f * image_height;
    float* uv = (float*)((s64*)packet + 28);
    set_uv(uv, image->uv_start);
    packet->unke8 = pack_position(x, y, 0xFFF3E3);
    float* uv2 = (float*)((s64*)packet + 30);
    set_uv(uv2, image->uv_end);
    s32 right = x + image_width;
    s32 bottom = y + image_height;
    packet->unkf8 = (s64)(right << 4) | (s64)(bottom << 4) << 16 | (s64)0xFFF3E3 << 32;
    func_0011F830(buffer, packet->unk100);
    self->unkbc[self->unkbf] = 1;
}
#pragma pop

struct Battle2601B0Object3
{
    u8 unk00[0x108];
    BattleActor* unk108;
    Battle2601B0Object* unk10c;
    s32 unk110;
    s32 unk114;
    float unk118;
    u8 unk11c[0x4];
    float unk120;
};

struct Battle2601B0Object
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x8];
    s32 unk28;
    u8 unk2c[0x10];
    s8 unk3c;
    s8 unk3d;
    u8 unk3e[0x42];
    float unk80;
    u8 unk84[0x4];
    float unk88;
    u8 unk8c[0xC];
    s32 unk98;
};

/**
 * @brief Put the name into the text label and make long names smaller.
 * @param self Technique name panel.
 * @return Nonzero on success.
 */
s32 set_up_technique_name(Battle2601B0Object3* self)
{
    s32 texts;
    s32 name_id;
    float text_scale;
    float label_scale;
    Battle2601B0Object* label = self->unk10c;

    if (self->unk108 == 0)
    {
        return 0;
    }

    if (label == 0)
    {
        return 0;
    }

    label->unk3d = 1;

    if (self->unk114 == 1 && (battle_get_side(self->unk108, 0) & 0xFF) == 1)
    {
        texts = g_battle->status->technique_names;
        name_id = self->unk110;
    }
    else
    {
        s32 kind = self->unk114;
        texts = g_battle->status->item_names;

        if (kind == 0 || kind == 1)
        {
            name_id = self->unk110;
        }
        else
        {
            name_id = self->unk110 + 0x543;
        }
    }

    lib_text_set_resource((LibTextWidget*)label, texts, name_id, 0);
    label->unk98 = 0x101010;
    label->unk3c = 1;
    s32 length = ((LibTextWidget*)label)->func_004C6A40();

    if (length >= 0x12)
    {
        text_scale = 0.9f;
        label_scale = 0.8f;
    }
    else if (length >= 0x10)
    {
        text_scale = 0.95f;
        label_scale = 0.85f;
    }
    else if (length >= 0xC)
    {
        text_scale = 1.0f;
        label_scale = 0.95f;
    }
    else
    {
        text_scale = 1.1f;
        label_scale = 1.0f;
    }

    label->unk80 = 0.9166667f * text_scale;
    label->unk3c = 1;
    label->unk88 = label_scale;
    label->unk3c = 1;
    LibTextExtent* extent = lib_text_measure_bounds((LibTextWidget*)label);

    if (extent != 0)
    {
        self->unk118 = extent->width;
    }

    self->unk120 = 0;

    label->unk18 = self->unk120 - 0.5f * self->unk118;
    label->unk1c = -192.0f;
    label->unk3c = 1;
    label->unk28 = 0;
    label->unk3c = 1;
    return 1;
}

struct Battle2603B0Object
{
    u8 unk00[0xE0];
    s8 unke0;
    u8 unke1[0x27];
    s32 unk108;
    u8 unk10c[0x4];
    s32 unk110;
    s32 unk114;
};

/**
 * @brief Show the name of the technique an actor uses.
 * @param self Technique name panel.
 * @param actor Actor; nothing happens for null.
 * @param number Number of the technique.
 * @param kind 0 for a skill or spell, 1 for an enemy technique, else an item.
 */
void show_technique_name(Battle2603B0Object* self, void* actor, s32 number, s32 kind)
{
    if (actor != 0)
    {
        self->unk108 = (s32)actor;
        self->unk110 = number;

        if (kind == 0)
        {
            if (number > 0 && number <= 0x1D)
            {
                self->unk114 = 0;
            }
            else
            {
                self->unk114 = 1;
            }
        }
        else if (kind == 1)
        {
            self->unk114 = 1;
        }
        else
        {
            self->unk114 = 2;
        }

        self->unke0 = 1;
    }
}

struct Battle260420Object
{
    u8 unk00[0x58];
    float unk58;
    u8 unk5c[0xC];
    Battle260420Object2* unk68;
};

class Battle260420Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xB4];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x21];
    u8 unke0;
    u8 unke1[0x2B];
    Battle260420Object3* unk10c;
    u8 unk110[0x8];
    float unk118;
    float unk11c;
    float unk120;
    float unk124;
    u8 unk128;
    u8 unk129;
};

struct Battle260420Object2
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
};

struct Battle260420Object3
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x8];
    float unk28;
    u8 unk2c[0x10];
    s8 unk3c;
    s8 unk3d;
};

/** @brief Slide the panel in, show the name for a while, then slide it out. */
void BattleTechniqueName::update()
{
    Battle260420Object4* self = (Battle260420Object4*)this;
    float ticks = ((Battle260420Object*)g_battle)->unk58;
    s32 whole_ticks = ticks;

    if (self->unk129 != 0 || ((Battle260420Object*)g_battle)->unk68->unk01 >= 7)
    {
        self->unkbe = 0;
        func_004D65C0(self);
        self->func_slot10();
        return;
    }

    if (!(((Battle260420Object*)g_battle)->unk68->unk02 & 0x29))
    {
        switch (self->unke0)
        {
        case 0:
            break;
        case 1:
            if (set_up_technique_name((Battle2601B0Object3*)self) != 0)
            {
                self->unk120 = -128.0f;
                self->unk124 = 26.0f;
                self->unk11c = 0.0f;
                self->unkb8 = 0.0f;
                self->unke0++;
            }

            break;
        case 2:
            float opacity = self->unkb8 + 0.125f * ticks;
            self->unkb8 = opacity;

            if (!(opacity <= 1.0f))
            {
                self->unkb8 = 1.0f;
            }

            if (0 < whole_ticks)
            {
                s32 tick = 0;

                do
                {
                    float slide_speed = self->unk124 - 2.5f;
                    self->unk124 = slide_speed;

                    if (slide_speed < 0.8f)
                    {
                        self->unk124 = 0.8f;
                    }

                    tick++;
                    self->unk120 += self->unk124;
                } while (tick < whole_ticks);
            }

            if (!(self->unk120 <= 0.0f))
            {
                self->unk120 = 0.0f;
            }

            if (!(self->unk120 < 0.0f) && !(self->unkb8 < 1.0f))
            {
                self->unke0++;
            }

            break;
        case 3:
            float shown_time = self->unk11c + ticks;
            self->unk11c = shown_time;

            if (!(shown_time <= 75.0f))
            {
                self->unk11c = 0.0f;
                self->unke0++;
            }

            break;
        case 4:
            self->unk124 = 0.0f;
            self->unke0++;
        case 5:
            if (0 < whole_ticks)
            {
                s32 leaving_tick = 0;

                do
                {
                    float leaving_speed = self->unk124;
                    leaving_speed += 2.3f;
                    float next_speed = leaving_speed;
                    self->unk124 = next_speed;

                    if (!(next_speed <= 24.0f))
                    {
                        self->unk124 = 24.0f;
                    }

                    leaving_tick++;
                    self->unk120 += self->unk124;
                } while (leaving_tick < whole_ticks);
            }

            float fading_opacity = self->unkb8 - 0.1f * ticks;
            self->unkb8 = fading_opacity;

            if (fading_opacity < 0.0f)
            {
                Battle260420Object3* hidden_label = self->unk10c;

                if (hidden_label != 0)
                {
                    hidden_label->unk3d = 0;
                }

                self->unkb8 = 0.0f;
                self->unke0 = 0;

                if (self->unk128 != 0)
                {
                    self->unk129 = 1;
                }
            }

            break;
        }
    }

    Battle260420Object3* label = self->unk10c;

    if (self->unke0 != 0 && label != 0 && (self->unkb8 < 1.0f || self->unk120 != 0.0f))
    {
        label->unk18 = self->unk120 - 0.5f * self->unk118;
        label->unk1c = -192.0f;
        label->unk3c = 1;
        label->unk28 = 128.0f * self->unkb8;
        label->unk3c = 1;
    }

    if (!(self->unkb8 <= 0.0f))
    {
        draw_technique_name((Battle25F980Object*)self);
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
    return;
}

struct Battle2607C0Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x38];
    Battle2607C0Object* unk10c;
};

class Battle2607C0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/** @brief Destroy the text label. */
BattleTechniqueName::~BattleTechniqueName()
{
    if (label != 0)
    {
        label->destroy();
        label = 0;
    }
}

struct Battle260870Object3
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x4A];
    s32 unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x4];
    u8 unke8[16];
    u8 unkf8[20];
    Battle260870Object* unk10c;
    u8 unk110[0x8];
    s32 unk118;
    s32 unk11c;
    s32 unk120;
    u8 unk124[0x4];
    s8 unk128;
    s8 unk129;
};

struct Battle260870Object
{
    s32 unk00;
    u8 unk04[0x34];
    s8 unk38;
    u8 unk39[0x3];
    s8 unk3c;
    s8 unk3d;
    u8 unk3e[0x42];
    s32 unk80;
    s32 unk84;
    s32 unk88;
    u8 unk8c[0x88];
};

s32 func_00100AC0(u32 value0, s32 value1);

/** @brief Construct the panel and create its text label. */
BattleTechniqueName::BattleTechniqueName()
{
    type_id = 0x400D;
    create_screen_packets(this, 0x40);
    opacity = 0.0f;
    step = 0;
    unke1 = 0;
    unke2 = 0;
    unke3 = 0;
    init_shaded_quad_tag(&unke8);
    init_sprite_tag(&unkf8);
    Battle260870Object* new_label = (Battle260870Object*)new (0) LibTextWidget;

    if (new_label != 0)
    {
        func_004C7FE0(new_label, 0.0f, -292.0f, 0.0f, 0.0f, g_battle->status->technique_names, 1, 1);
        new_label->unk84 = 0x3F6AAAAB;
        new_label->unk80 = 0x3F6AAAAB;
        new_label->unk3c = 1;
        new_label->unk88 = 0x3F4CCCCD;
        new_label->unk3c = 1;
        new_label->unk3d = 0;
        func_004C6190(g_battle->app->back_layer, new_label);
    }

    text_width = 0;
    shown_time = 0;
    slide_offset = 0;
    label = (LibListObject*)new_label;
    closes_after_name = 0;
    is_finished = 0;
}

/**
 * @brief Report the kind of a model entry.
 * @param self Unused.
 * @return Three.
 */
s32 get_model_entry_kind(void* self)
{
    return 3;
}

struct BattleValueField67680
{
    u8 pad00[0x0C];
    u8 active;
    u8 pad0D[0x07];
    u32 value14;
};

/**
 * @brief Use data that the entry does not own.
 * @param self Model entry.
 * @param data Borrowed data.
 */
void set_borrowed_entry_data(BattleValueField67680* self, u32 data)
{
    self->value14 = data;
    self->active = 1;
}

/**
 * @brief Answer for a model entry that has nothing to report.
 * @param self Unused.
 * @return Zero.
 */
s32 func_002609F0(void* self)
{
    return 0;
}
