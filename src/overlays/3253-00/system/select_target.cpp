#include "overlays/3253-00/system/select_target.h"
#include "overlays/3253-00/effects/range_display_object.h"
#include "overlays/3253-00/effects/range_display_effect.h"
#include "overlays/3253-00/system/packet_helpers.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/system/screen_pass.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3253-00/characters/character_status.h"

class BattleActor;

struct Battle20EB20Object;
struct Battle20EB20Object3;
struct Battle20EB20Object4;
struct Battle20EB20Object5;
struct Battle20EB20Object6;
struct Battle20EFD0Object3;
struct Battle20EFD0Object4;
struct Battle20F990Object10;
struct Battle20F990Object13;
struct Battle20F990Object5;
struct Battle20F990Object8;
struct Battle20F990Object9;
struct Battle210530Object10;
struct Battle210530Object2;
struct Battle210530Object3;
struct Battle210530Object4;
struct Battle210530Object5;
struct Battle210530Object7;
struct Battle210CF0Object;
struct Battle211090Object5;
struct Battle211090Object6;
class Battle211090Object7;
struct Battle273110Object4;
struct Battle273110Object5;
struct Battle39EF50Object2;
struct Battle39EF80Object2;
struct Battle39EFE0Object3;
struct Battle39F140Object3;
struct Battle39F140Object4;
struct Battle39F9F0Object;
struct BattleObjectB84;

extern u8 D_1B6008[4];
extern u8 D_1B600C[4];
extern u32 D_3D7C30[][2];

extern const char* D_3D7C00[];
extern const char D_3E07F0[];
extern const char D_3E07F8[];

s32 func_00496FC0(void* object0);

void func_004D9590(FieldPacketDrawer* text, const char* string);

void func_004D91E0(FieldPacketDrawer* text, u32 color, s32 width, s32 height);

void func_004D9980(FieldPacketDrawer* text, u32 x, u32 y);

typedef struct N66Vector4Source
{
    float x;
    float y;
    float z;
    float w;
} N66Vector4Source;

struct WrapperPointerSlots
{
    u8 pad00[0x10];
    void* field10;
    u8 pad14[8];
    void* field1C;
};

struct N59Receiver0_0020D730
{
    u32 unk00;
    u8 pad04[0xC];
    void* vtable;
};

struct ConstantByteSetterOwnertext_0020D730
{
    u8 unk00[0x60];
    u8 unk60;
};

struct HalfwordGetterOwnertext_0020D730
{
    u8 unk00[0x18];
    s16 unk18;
    s16 unk1a;
    u8 unk1c[0x4];
    s16 unk20;
    s16 unk22;
    u8 unk24[0x4];
    s16 unk28;
    s16 unk2a;
    u8 unk2c[0xC];
    s16 unk38;
    s16 unk3a;
    u8 unk3c[0xC];
    s16 unk48;
    s16 unk4a;
};

struct WordGetterOwnertext_0020D730
{
    u8 unk00[0x4];
    u32 unk04;
    u8 unk08[0x8];
    u32 unk10;
    u8 unk14[0x4];
    u32 unk18;
    u8 unk1c[0x4];
    u32 unk20;
    u8 unk24[0xC];
    u32 unk30;
    u8 unk34[0xC];
    u32 unk40;
};

struct ClearForwardWordOwnertext_0020D730
{
    u8 unk00[0x48];
    u32 unk48;
    u32 unk4c;
};

/** Four consecutive words cleared by the small reset helpers. */
struct FourWordClearOwnertext_0020D730
{
    u32 words[4];
};

typedef struct FlagQuadwordOwnertext_0020D730
{
    u8 unk00[0x20];
    unsigned __int128 slots[3];
    u8 ready;
} FlagQuadwordOwnertext_0020D730;

struct FlagFloatQuadOwnertext_0020D730
{
    u8 unk00[0x30];
    float values[4];
    u8 unk40[0x10];
    u8 flag50;
};

typedef struct FlagFloatTripleOwnertext_0020D730
{
    u8 pad00[0x40];
    float values[3];
    u8 pad4C[4];
    u8 flag50;
} FlagFloatTripleOwnertext_0020D730;

struct PackedModePair
{
    u8 lowMode : 4;
    u8 highMode : 4;
    u8 hasModeFour : 1;
    u8 unk01_1_7 : 7;
};

struct PackedModesOwner
{
    u8 unk00[0x22];
    PackedModePair at22;
    u8 unk24[0x6];
    PackedModePair at2a;
    u8 unk2c[0x6];
    PackedModePair at32;
    u8 unk34[0xE];
    PackedModePair at42;
    u8 unk44[0xE];
    PackedModePair at52;
};

struct FloatKeyScanEntry_text_0020D730_08
{
    float key00;
    u8 unk04[0x4];
};

struct FloatDiffEntry_text_0020D730_08
{
    u32 unk00;
    float value;
};

struct FloatDiffEntry_text_0020D730_10
{
    u32 unk00;
    float value;
    u8 unk08[8];
};

struct FloatKeyScanOwner_text_0020D730_08
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_08* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
};

struct FloatKeyScanEntry_text_0020D730_10
{
    float key00;
    u8 unk04[0x8];
    float key0c;
};

struct FloatKeyScanOwner_text_0020D730_10
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_10* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
};

struct FloatKeyScanEntry_text_0020D730_20
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x10];
};

struct FloatKeyScanOwner_text_0020D730_20
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_20* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
};

struct FloatKeyScanEntry_text_0020D730_30
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x20];
};

struct FloatKeyScanOwner_text_0020D730_30
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_30* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
};

#define PACK_POSITION(x, y) ((s64)(x) | (s64)(y) << 16 | (s64)0xFFF31B << 32)

/**
 * @brief Draw the bar behind the name of the target. Color and icon show the side of the target.
 * @param self Target selector.
 * @param buffer Packet to write to.
 */
void draw_target_name_bar(BattleTargetSelector* self, s32 buffer)
{
    resident_packet_reserve((ResidentPacket*)buffer, 3);
    float alpha = self->opacity;
    s32 origin_x = self->viewport_left;
    float scale_x = self->area_scale_x;
    s32 origin_y = self->viewport_top;
    float scale_y = self->area_scale_y;
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 6);
    *packet++ = self->shaded_quad_tag;
    *packet++ = self->unkf0;
    u32 outer;
    s32 icon;
    s32 length;
    u32 tint;
    s32 right;
    s32 y;
    u32 inner;

    if (self->selects_self != 0)
    {
        outer = 0xE0A028;
        inner = 0x70AC300C;
        icon = 53;
        tint = 0x80807862;
    }
    else if (self->selected_side == 0)
    {
        outer = 0xE0A028;
        inner = 0x70AC300C;
        icon = 53;
        tint = 0x80807862;
    }
    else if (self->selected_side == 1)
    {
        outer = 0x20B0E8;
        inner = 0x70081E98;
        icon = 52;
        tint = 0x80507780;
    }
    else
    {
        outer = 0x40E820;
        tint = 0;
        icon = -1;
        inner = 0x701E9808;
    }

    length = 40.0f + self->name_width * scale_x;
    right = self->name_slide_x + (640.0f * scale_x + (float)origin_x);
    y = 0.5f * (8.8f * scale_y) + (147.0f * scale_y + (float)origin_y);
    *packet++ = 0x24C;
    fade_color(outer, alpha);
    length = right - length;
    *(u32*)packet++ = outer;
    *packet++ = (s64)(y << 4) << 16 | (s64)(length << 4) | (s64)0xFFF31B << 32;
    fade_color(inner, alpha);
    *(u32*)packet++ = inner;
    *packet++ = PACK_POSITION(right << 4, y << 4);
    *(u32*)packet++ = outer;
    s32 bottom = y + (s32)(0.5f * (22.0f * scale_y));
    *packet++ = PACK_POSITION((s32)(16.0f * ((float)length - 16.0f)), bottom << 4);
    *(u32*)packet++ = inner;
    *packet++ = PACK_POSITION(right << 4, bottom << 4);
    *packet++ = 0;

    if (icon >= 0)
    {
        *packet++ = self->sprite_tag;
        *packet++ = self->unk110;
        *packet++ = 0x256;
        u32* rgba = (u32*)packet++;
        set_color(rgba, scale_alpha(tint, alpha));
        BattleImageRegion* image = get_image(icon);
        length = 1.05f * (float)(u32)image->width;
        s32 height = 1.05f * (float)(u32)image->height;
        y = bottom - 5;
        right = self->name_slide_x + ((float)origin_x + (640.0f - (float)length - 24.0f) * scale_x);
        set_uv((float*)packet++, image->uv_start);
        *packet++ = pack_position(right, y, 0xFFF31B);
        set_uv((float*)packet++, image->uv_end);
        *packet++ = pack_position((float)right + (float)length * scale_x, (float)y + 0.5f * (float)height * scale_y, 0xFFF31B);
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
}

struct Battle20DE80Point
{
    float unk00;
    float unk04;
    u8 unk08[0x8];
};

struct Battle20DE80Cursor
{
    u8 unk00[0xA8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x2C];
    s64 unke8;
    s64 unkf0;
    s64 unkf8;
    s64 unk100;
    s64 unk108;
    s64 unk110;
    s32 unk118[4];
    u8 unk128[4];
    u8 unk12c[0x88];
    s32 unk1b4;
    u8 unk1b8[0x26];
    s8 unk1de;
    u8 unk1e1;
    u8 unk1e2[0x50];
    Battle20DE80Point unk230[1];
};

struct Battle20DE80Shadow
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    s64 unk28;
    s64 unk30;
    s64 unk38;
};

struct Battle20DE80Band
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    u32 unk28;
    u8 unk2c[0x4];
    s64 unk30;
    u32 unk38;
    u8 unk3c[0x4];
    s64 unk40;
    u32 unk48;
    u8 unk4c[0x4];
    s64 unk50;
    s64 unk58;
};

/** Pack a corner given in fixed-point units. */
#define PACK_WINDOW_POSITION(x, y) ((s64)(x) | (s64)(y) << 16 | (s64)0xFFF43D << 32)

/** Mix one channel of two packed colors, eighteen steps apart. */
#define MIX_CHANNEL(from, to, shift, step) (((*(from) >> (shift)) & 0xFF) + (step) * (s32)(((*(to) >> (shift)) & 0xFF) - ((*(from) >> (shift)) & 0xFF)) / 18)

/**
 * @brief Combine a color with a scaled alpha.
 * @param color Packed color without alpha.
 * @param level Alpha level, up to 128.
 * @param alpha Window alpha factor.
 * @return Packed color.
 */
static inline u32 with_alpha(u32 color, float level, float alpha)
{
    return (u32)(level * alpha) << 24 | color;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Draw an image and an arrow with moving colors over every target on the screen.
 * @param self Target selector.
 * @param buffer Packet to write to.
 */
void draw_target_cursors(Battle20DE80Cursor* self, s32 buffer)
{
    float width = 33.0f;
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    s32 ticks = g_battle->frame_ticks;

    if (g_battle->status->pause_flags & 0x29)
    {
        ticks = 0;
    }

    u32 colors[4];

    for (s32 i = 0; i < 4; i++)
    {
        s32* step = &self->unk118[i];
        colors[3 - i] = 0x80000000;
        colors[3 - i] |= MIX_CHANNEL(&D_3D7C30[self->unk1e1][0], &D_3D7C30[self->unk1e1][1], 0, self->unk118[i]);
        colors[3 - i] |= MIX_CHANNEL(&D_3D7C30[self->unk1e1][0], &D_3D7C30[self->unk1e1][1], 8, self->unk118[i]) << 8;
        colors[3 - i] |= MIX_CHANNEL(&D_3D7C30[self->unk1e1][0], &D_3D7C30[self->unk1e1][1], 16, self->unk118[i]) << 16;
        u8& falling = self->unk128[i];

        if (falling == 0)
        {
            *step += ticks;

            if (*step >= 18)
            {
                *step = 18 - *step % 18;
                falling++;
            }
        }
        else
        {
            *step -= ticks;

            if (*step <= 0)
            {
                *step = func_00134780(*step);
                falling--;
            }
        }

        width -= 11.0f;
    }

    for (s32 row = 0; row < self->unk1b4; row++)
    {
        float x = self->unk230[row].unk00;
        float y = self->unk230[row].unk04;
        s32 left[4];
        s32 top[4];

        if (self->unk1e1 != 3)
        {
            s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 3);
            *packet++ = self->unk108;
            *packet++ = self->unk110;
            *packet++ = 0x256;
            set_color((u32*)packet++, with_alpha(0x808080, 128.0f, alpha));
            BattleImageRegion* image = get_image(1);
            s32 icon_x = x + (float)(-image->width / 2 + 2) * scale_x;
            s32 icon_y = y - 20.5f * scale_y;
            set_uv((float*)packet++, image->uv_start);
            *packet++ = PACK_WINDOW_POSITION(icon_x << 4, icon_y << 4);
            set_uv((float*)packet++, image->uv_end);
            *packet++ = PACK_WINDOW_POSITION((s32)(16.0f * ((float)icon_x + (float)(u32)image->width * scale_x)),
                                             (s32)(16.0f * ((float)icon_y + (float)(u32)image->height / 2.0f * scale_y)));
            resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
        }

        Battle20DE80Shadow* shadow = (Battle20DE80Shadow*)resident_packet_reserve((ResidentPacket*)buffer, 6);
        float narrow = 33.0f;

        for (s32 i = 0; i < 4; i++)
        {
            left[i] = x - narrow / 2.0f * scale_x;
            top[i] = y + scale_y * (2.5f * (float)i - 10.0f);
            narrow -= 11.0f;
        }

        width = 33.0f;

        for (s32 i = 0; i < 2; i++)
        {
            shadow->unk00 = self->unkf8;
            s32 grow_x = scale_x * (float)(i * 4 + 4);
            shadow->unk08 = self->unk100;
            s32 grow_y = scale_y * (float)((i * 2 + 2) / 2);
            shadow->unk10 = 0x24C;
            u32 color = with_alpha(0x101010, 64.0f, alpha);
            shadow->unk18 = color;
            shadow->unk20 = PACK_WINDOW_POSITION((left[0] - grow_x) << 4, (top[0] - grow_y) << 4);
            shadow->unk28 = PACK_WINDOW_POSITION((s32)(16.0f * ((float)grow_x + ((float)left[0] + 33.0f * scale_x))), (top[0] - grow_y) << 4);
            shadow->unk30 = PACK_WINDOW_POSITION(left[3] << 4, (top[3] + grow_y + 1) << 4);
            shadow->unk38 = PACK_WINDOW_POSITION(left[3] << 4, (top[3] + grow_y + 1) << 4);
            shadow++;
        }

        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)shadow);
        Battle20DE80Band* band = (Battle20DE80Band*)resident_packet_reserve((ResidentPacket*)buffer, 15);

        for (s32 i = 0; i < 3; i++)
        {
            float next = width - 11.0f;
            band->unk00 = self->unke8;
            band->unk08 = self->unkf0;
            band->unk10 = 0x24C;
            band->unk18 = scale_alpha(colors[i], alpha);
            band->unk20 = PACK_WINDOW_POSITION(left[i] << 4, top[i] << 4);
            band->unk28 = scale_alpha(colors[i], alpha);
            band->unk30 = pack_fixed_position((s32)(16.0f * ((float)left[i] + width * scale_x)), top[i] << 4, 0xFFF43D);
            band->unk38 = scale_alpha(colors[i + 1], alpha);
            band->unk40 = PACK_WINDOW_POSITION(left[i + 1] << 4, top[i + 1] << 4);
            band->unk48 = scale_alpha(colors[i + 1], alpha);
            band->unk50 = pack_fixed_position((s32)(16.0f * ((float)left[i + 1] + next * scale_x)), top[i + 1] << 4, 0xFFF43D);
            band->unk58 = 0;
            width = next;
            band++;
        }

        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)band);
    }
}
#pragma pop

struct Battle20EB20Object6
{
    u8 unk00[0x90];
    Battle20EB20Object* unk90[11];
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x20];
    u8 unke0;
    u8 unke1[0x4F];
    Battle20EB20Object7* unk130[11];
    Battle20EB20Object7* unk15c;
    Battle20EB20Object4* unk160;
    Battle20EB20Object5* unk164;
    u8 unk168[0x44];
    s32 unk1ac;
    s32 unk1b0;
    s32 unk1b4;
    u8 unk1b8[0x4];
    float unk1bc;
    u8 unk1c0[0x8];
    float unk1c8;
    u8 unk1cc[0x8];
    float unk1d4;
    u8 unk1d8[0x6];
    s8 unk1de;
    u8 unk1df[0x3];
    u8 unk1e4;
    u8 unk1e5[0x3];
    u8 unk1e8;
    u8 unk1e9[0xD];
    float unk1f4;
    u8 unk1f8[0x28];
    FieldVec4A unk220;
    FieldVec4A unk230[1];
};

struct Battle20EB20Object
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle20EB20Object3
{
    u8 unk00[0x54];
    u16 unk56;
    u16 unk58;
};

struct Battle20EB20Object7
{
    u8 unk0[0x20];
    FieldVec4A unk20;
    u8 unk30[0x30];
    FieldVec4A unk60;
    u8 unk70[0x630];
    float unk698;
};

struct Battle20EB20Object4
{
    u8 unk00[0x1C];
    float unk1c;
    float unk20;
    u8 unk24[0x1C];
    s8 unk40;
};

struct Battle20EB20Object5
{
    u8 unk00[0x1C];
    float unk1c;
    float unk20;
    u8 unk24[0x1C];
    s8 unk40;
};

/**
 * @brief Find the screen places of the targets, draw their cursors and the name bar, and move the texts along.
 * @param self Target selector.
 */
void draw_target_selector(Battle20EB20Object6* self)
{
    FieldVec4A position;
    FieldVec4A screen;
    s32 target_count;
    Battle20EB20Object7* actor;
    self->unkbc[self->unkbf] = 0;
    Battle20EB20Object* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, g_normal_blend_alpha[0]);
    Battle20EB20Object3* status = (Battle20EB20Object3*)g_battle->status;
    u16 image_page = status->unk56;
    u16 palette_block = status->unk58;
    load_battle_palette((ResidentPacket*)buffer, palette_block);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)image_page | 0x626C20000ULL | (s64)palette_block << 6 << 31);
    self->unk1b4 = 0;

    if (self->unk1e4 == 0 || self->unk1e8 != 0)
    {
        target_count = 1;
    }
    else
    {
        target_count = self->unk1ac;
    }

    s32 shown_count = 0;

    if (self->unke0 != 0)
    {
        s32 index = 0;

        while (index < target_count)
        {
            if (self->unk1e4 == 0 || self->unk1e8 != 0)
            {
                if (self->unk1e8 != 0)
                {
                    actor = self->unk15c;
                }
                else
                {
                    actor = self->unk130[self->unk1b0];
                }

                position = self->unk220;
            }
            else
            {
                actor = self->unk130[index];
                position = actor->unk60;
                position.y -= actor->unk698;
            }

            set_target_brightness(self, actor, self->unk1d4);
            vu0_load_matrix((void*)((s32)g_battle->app + 0x120));
            vu0_start_microprogram_vf5(&position);
            vu0_wait_microprogram();
            vu0_read_vf6(&screen);
            float x = screen.x - 2048.0f;
            float y = screen.y - 2048.0f;

            if (x <= 256.0f && !(x < -256.0f) && y <= 240.0f && !(y < -208.0f) && !(screen.z < 0.0f))
            {
                if (!(x <= 240.0f))
                {
                    x = 240.0f;
                }
                else if (x < -240.0f)
                {
                    x = -240.0f;
                }

                if (y < -148.0f)
                {
                    y = -148.0f;
                }

                screen.x = 2048.0f + x;
                screen.y = 2048.0f + y + self->unk1f4;
                self->unk230[shown_count] = screen;
                shown_count++;
            }

            index++;
        }

        self->unk1b4 = shown_count;
    }

    if (self->unk1b4 > 0)
    {
        draw_target_cursors((Battle20DE80Cursor*)self, (s32)buffer);
    }

    draw_target_name_bar((BattleTargetSelector*)self, (s32)buffer);

    Battle20EB20Object4* name_text = self->unk160;
    name_text->unk1c = 76.0f + self->unk1bc;
    name_text->unk20 = 70.0f;
    name_text->unk40 = 1;

    Battle20EB20Object5* hint_text = self->unk164;
    hint_text->unk1c = -300.0f + self->unk1c8;
    hint_text->unk20 = 68.0f;
    hint_text->unk40 = 1;

    self->unkbc[self->unkbf] = 1;
}

float set_model_color_factor(void* object0, void* object1, s32 value2);

/**
 * @brief Multiply all colors of an actor's model by one factor.
 * @param self Target selector; unused.
 * @param actor Actor to change.
 * @param brightness Factor, one for the normal colors.
 */
void set_target_brightness(void* self, Battle20EB20Object7* actor, float brightness)
{
    FieldVec4A factor = actor->unk20;
    factor.x = brightness;
    factor.y = brightness;
    factor.z = brightness;
    set_model_color_factor(actor, &factor, 0);
}

/**
 * @brief Give all actors that could be chosen their normal colors back.
 * @param self Target selector.
 */
void reset_target_brightness(BattleTargetSelector* self)
{
    if (self->selects_self != 0)
    {
        set_target_brightness(self, self->self_target, 1.0f);
        return;
    }

    for (s32 i = 0; i < self->target_count; i++)
    {
        set_target_brightness(self, (Battle20EB20Object7*)self->selectable_targets[i], 1.0f);
    }
}

struct Battle210530Object6
{
    u8 unk00[0x11C];
    Battle210530Object3* unk11c;
    s8 unk120;
};

struct Battle20EFD0Object2
{
    u8 unk00[0x130];
    Battle20EFD0Object3* unk130[11];
    u8 unk15c[0x4];
    Battle20EFD0Object4* unk160;
    u8 unk164[0x4];
    Battle39EF50Object2* unk168;
    u8 unk16c[0x40];
    s32 unk1ac;
    s32 unk1b0;
    u8 unk1b4[0x4];
    float unk1b8;
    u8 unk1bc[0x14];
    float unk1d0;
    u8 unk1d4[0xC];
    u8 unk1e0;
    u8 unk1e1;
};

struct Battle20EFD0Object3
{
    /**
     * @brief Return the position.
     * @return Position.
     */
    const FieldVec4A& position() const
    {
        return unk60;
    }

    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4F2];
    u8 side;
    u8 unk563[0x13D];
    float unk6a0;
    u8 unk6a4[0x4E0];
    LibCharacterRecord* unkb84;
};

struct Battle20EFD0Object4
{
    u8 unk00[0x40];
    s8 unk40;
    u8 unk41[0x43];
    float unk84;
};

/**
 * @brief Return the active pressed buttons of the pad.
 * @param pads Pads.
 * @return Button bits.
 */
static inline s32 pressed_buttons(const BattlePads* pads)
{
    return pads->pads[0].pressed & pads->pads[0].button_mask;
}

/**
 * @brief Return the active repeated buttons of the pad.
 * @param pads Pads.
 * @return Button bits.
 */
static inline s32 repeated_buttons(const BattlePads* pads)
{
    return pads->pads[0].repeated & pads->pads[0].button_mask;
}

/**
 * @brief Return the active held buttons of the pad.
 * @param pads Pads.
 * @return Button bits.
 */
static inline s32 held_buttons(const BattlePads* pads)
{
    return pads->pads[0].held & pads->pads[0].button_mask;
}

/**
 * @brief Store the shown target.
 * @param state Battle state.
 * @param target Actor.
 */
static inline void set_target(BattleState* state, Battle20EFD0Object3* target)
{
    state->shown_target = (BattleActor*)target;
}

/**
 * @brief Move the selection to the nearest actor in the direction of the pressed button. A selection that is down
 * moves to the nearest other actor.
 * @param self Target selector.
 */
void move_target_selection(Battle20EFD0Object2* self)
{
    FieldVec4A positions[11];
    vu0_load_matrix(g_battle->app->screen_matrix);

    for (s32 i = 0; i < self->unk1ac; i++)
    {
        Battle20EFD0Object3* character = self->unk130[i];
        FieldVec4A position = character->position();
        FieldVec4A screen;
        float height = character->unk6a0;
        position.y -= 10.0f + height;
        vu0_start_microprogram_vf5(&position);
        vu0_wait_microprogram();
        vu0_read_vf6(&screen);
        screen.x -= 2048.0f;
        screen.y -= 2048.0f;
        screen.z = 1.0f;
        screen.w = 1.0f;
        positions[i] = screen;
    }

    s32 current = self->unk1b0;
    s32 pressed = repeated_buttons(g_battle->pads);
    bool moved = false;

    if ((pressed & 0xF0) || self->unk1e1 != 0)
    {
        s32 direction;
        u8 found;
        s32 found_list[11];
        s32 count;
        float left;
        float right;
        float top;
        float bottom;

        if (self->unk1e1 == 0)
        {
            float step_left;
            float step_right;
            float step_top;
            float step_bottom;
            left = positions[current].x;
            top = positions[current].y;
            right = left;
            bottom = top;

            if (pressed & 0x10)
            {
                step_left = -9.0f;
                step_right = 9.0f;
                step_top = -30.0f;
                step_bottom = 0.0f;
                direction = 0;
            }
            else if (pressed & 0x40)
            {
                step_left = -9.0f;
                step_right = 9.0f;
                step_bottom = 30.0f;
                step_top = 0.0f;
                direction = 1;
            }
            else if (pressed & 0x80)
            {
                step_left = -37.0f;
                step_top = -10.0f;
                step_bottom = 10.0f;
                step_right = 0.0f;
                direction = 2;
            }
            else if (pressed & 0x20)
            {
                direction = 3;
                step_right = 37.0f;
                step_left = 0.0f;
                step_top = -10.0f;
                step_bottom = 10.0f;
            }

            found = false;

            for (s32 i = 0; i < self->unk1ac; i++)
            {
                const LibCharacterRecord* record = self->unk130[i]->unkb84;

                if (i == current)
                {
                    continue;
                }

                if (record->stat_limit_type == 1 && (character_status_flags(record) & 1))
                {
                    continue;
                }

                if (direction == 0 && positions[i].y < top)
                {
                    found = true;
                    break;
                }

                if (direction == 1 && positions[i].y > top)
                {
                    found = true;
                    break;
                }

                if (direction == 2 && positions[i].x < left)
                {
                    found = true;
                    break;
                }

                if (direction == 3 && positions[i].x > left)
                {
                    found = true;
                    break;
                }
            }

            if (found == false)
            {
                goto done;
            }

            count = 0;

            do
            {
                found = false;
                left += step_left;
                right += step_right;
                top += step_top;
                bottom += step_bottom;

                for (s32 i = 0; i < self->unk1ac; i++)
                {
                    const LibCharacterRecord* record = self->unk130[i]->unkb84;

                    if (i == current)
                    {
                        continue;
                    }

                    if (record->stat_limit_type == 1 && (character_status_flags(record) & 1))
                    {
                        continue;
                    }

                    float x = positions[i].x;
                    float y = positions[i].y;

                    if (left < x && x < right && top < y && y < bottom)
                    {
                        found = true;
                        found_list[count++] = i;
                    }
                }
            } while (!found);

            left = positions[current].x;
            top = positions[current].y;
        }

        s32 nearest = 0;
        float best = 3.4028235e38f;

        if (self->unk1e1 != 0)
        {
            for (s32 i = 0; i < self->unk1ac; i++)
            {
                const LibCharacterRecord* record = self->unk130[i]->unkb84;

                if (i == current)
                {
                    continue;
                }

                if (record->stat_limit_type == 1 && (character_status_flags(record) & 1))
                {
                    continue;
                }

                float dx = left - positions[i].x;
                float dy = top - positions[i].y;
                float distance = ee_sqrt(dx * dx + dy * dy);

                if (!(best <= distance))
                {
                    best = distance;
                    nearest = i;
                }
            }
        }
        else
        {
            for (s32 i = 0; i < count; i++)
            {
                s32 index = found_list[i];
                float dx = left - positions[index].x;
                float dy = top - positions[index].y;
                float distance = ee_sqrt(dx * dx + dy * dy);

                if (!(best <= distance))
                {
                    best = distance;
                    nearest = index;
                }
            }
        }

        self->unk1b0 = nearest;
        self->unk1e0 = self->unk130[self->unk1b0]->side;

        if (nearest != current)
        {
            moved = true;
        }
    }

done:
    if (current != self->unk1b0)
    {
        s32 message = self->unk130[self->unk1b0]->unkb84->character_id;

        if (self->unk1e0 == 0)
        {
            message += 0x2BB;

            if (self->unk168 != 0)
            {
                set_range_display_color(self->unk168, 0x80F0AC30);
            }
        }
        else
        {
            if (self->unk168 != 0)
            {
                set_range_display_color(self->unk168, 0x801C68F0);
            }
        }

        Battle20EFD0Object4* label = self->unk160;
        func_00497400(label, g_battle->status->character_names, message, 0);
        float scale = 1.0f;

        if (func_004C6A40(label) >= 8)
        {
            scale = 0.88f;
        }

        label->unk84 = 0.9166667f * scale;
        label->unk40 = 1;
        self->unk1b8 = *(float*)((u8*)func_00496FC0(label) + 8);
        Battle210530Object6* radar = (Battle210530Object6*)g_battle->app->radar;

        if (radar != 0)
        {
            radar->unk11c = (Battle210530Object3*)self->unk130[self->unk1b0];
        }

        set_target(g_battle, self->unk130[self->unk1b0]);
        set_target_brightness(self, (Battle20EB20Object7*)self->unk130[current], 1.0f);
        self->unk1d0 = 1.0f;
    }

    if (moved)
    {
        func_00112FE0(D_1B6624, 0, 0, 0, 0x7F, 0x40, 0);
    }
}

struct Battle20F850Object
{
    s32 unk00;
};

struct Battle20F850Object3
{
    s32 unk00;
    u8 unk04[0x12C];
};

/**
 * @brief Close the selector once a result is there: store the chosen targets and clear every highlight.
 * @param self Target selector.
 */
void finish_target_selection(BattleTargetSelector* self)
{
    if (self->result != 0xFF)
    {
        void* range_marker = (void*)self->range_marker;

        if (range_marker != 0)
        {
            set_range_display_radius((Battle39EFE0Object3*)range_marker, 0.0f);
        }

        self->unk1c0 = 56.0f;
        self->is_active = 0;
        BattleData_18_80* radar = g_battle->app->radar;

        if (radar != 0)
        {
            radar->highlighted_actor = 0;
            radar->highlighted_sides = 0;
        }

        Battle20F850Object* chosen = (Battle20F850Object*)&self->chosen_targets;
        g_battle->shown_target = 0;
        g_battle->target_flags = 0;

        for (s32 i = 0; i < 0xB; i++)
        {
            chosen->unk00 = 0;
            chosen++;
        }

        s32 count = 0;

        if (self->selects_all != 0)
        {
            s32 index = 0;
            BattleTargetSelector* source = self;
            BattleTargetSelector* destination = self;

            do
            {
                s32 actor = source->selectable_targets[0];

                if (actor != 0)
                {
                    destination->chosen_targets = actor;
                    count++;
                    destination = (BattleTargetSelector*)((u8*)destination + 4);
                }

                index++;
                source = (BattleTargetSelector*)((u8*)source + 4);
            } while (index < 0xB);
        }
        else
        {
            count++;
            Battle20F850Object3* selected_entry = (Battle20F850Object3*)(self->selected_index * 4);
            selected_entry = (Battle20F850Object3*)((s32)selected_entry + (s32)self);
            selected_entry++;
            self->chosen_targets = selected_entry->unk00;
        }

        self->chosen_count = count;
        g_battle->unk2c_bits.is_target_selector_shown = 0;
        reset_target_brightness(self);
    }
}

struct Battle20F990Object14
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
};

struct Battle20F990Object6
{
    s8 unk00;
    u8 unk01[0xB7];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x21];
    u8 unke0;
    u8 unke1;
    u8 unke2[0x4A];
    Battle20F990Object13* unk12c;
    Battle20F990Object5* unk130[12];
    Battle20F990Object8* unk160;
    Battle20F990Object8* unk164;
    void* unk168;
    u8 unk16c[0x3C];
    s32 unk1a8;
    s32 unk1ac;
    s32 unk1b0;
    u8 unk1b4[0x8];
    float unk1bc;
    float unk1c0;
    float unk1c4;
    float unk1c8;
    float unk1cc;
    float unk1d0;
    float unk1d4;
    u16 unk1d8;
    u16 unk1da;
    u16 unk1dc;
    u8 unk1de;
    u8 unk1df;
    u8 unk1e0[0x1];
    u8 unk1e1;
    u8 unk1e2;
    u8 unk1e3;
    u8 unk1e4;
    u8 unk1e5[0x1];
    u8 unk1e6;
    u8 unk1e7;
    u8 unk1e8[0xC];
    float unk1f4;
    u8 unk1f8[0xC];
    float unk204;
    u8 unk208[0x8];
    Battle20F990Object14 unk210[2];
    u8 unk230[0xB0];
    s32 menu_state;
    s32 menu_line;
    s32 menu_sets_status;
};

struct Battle20F990Object13
{
    u8 unk00[0x78];
    Battle20F990Object10* unk78[1];
};

struct Battle20F990Object10
{
    u8 unk00[0x5D4];
    s32 unk5d4;
    u8 unk5d8[0x5AC];
    LibCharacterRecord* unkb84;
};

struct Battle20F990Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x3E];
    u8 side;
    u8 unk563[0x13D];
    float unk6a0;
    u8 unk6a4[0x4E0];
    LibCharacterRecord* unkb84;
};

struct Battle20F990Object8
{
    u8 unk00[0x41];
    s8 unk41;
};

/** Lines of the debug menu that sets or resets a status of the selected actor. */
enum BattleStatusMenuLine
{
    STATUS_MENU_NONE,
    STATUS_MENU_PARALYZE,
    STATUS_MENU_STONE,
    STATUS_MENU_POISON,
    STATUS_MENU_CONFUSE,
    STATUS_MENU_FREEZE,
    STATUS_MENU_SILENCE,
    STATUS_MENU_STUN,
    STATUS_MENU_DEATH
};

/**
 * @brief Find the place of a point on the screen.
 * @param screen Place on the screen.
 * @param position Point in the battle.
 */
static inline void project_position(FieldVec4B* screen, const void* position)
{
    vu0_load_matrix(g_battle->app->screen_matrix);
    vu0_start_microprogram_vf5(position);
    vu0_wait_microprogram();
    vu0_read_vf6(screen);
}

/**
 * @brief Read the pad to move, confirm or cancel the selection or to change its mode, then animate and draw the
 * selector.
 */
void BattleTargetSelector::update()
{
    Battle20F990Object6* self = (Battle20F990Object6*)this;
    FieldVec4A followed;
    FieldVec4A movement;
    FieldVec4B screen;
    FieldVec4A movement_copy;
    FieldVec4A movement_copy2;
    FieldVec4A difference;
    float ticks = g_battle->frame_ticks;
    s32 steps = ticks;
    s32 pressed = pressed_buttons(g_battle->pads);
    bool paused = false;

    if (g_battle->status->pause_flags & 0x29)
    {
        paused = true;
    }
    else
    {
        switch (self->unke0)
        {
        case 0:
            break;
        case 1:
            if (self->unk1ac <= 0)
            {
                self->unk1e7 = 1;
                self->unk1de = 0;
                func_00112FE0(D_1B6624, 2, 0, 0, 0x7F, 0x40, 0);
            }
            else
            {
                LibCharacterRecord* record = self->unk130[self->unk1b0]->unkb84;

                if (record->stat_limit_type == 1 && (read_character_flags(record) & 1))
                {
                    self->unk1e1 = 1;
                }
                else
                {
                    self->unk1e1 = 0;
                }

                if (self->menu_state == 0)
                {
                    if (self->unk1e3 == 0 && self->unk1a8 >= 2 && (pressed & 0xC00))
                    {
                        if (pressed & 0x400)
                        {
                            self->unk1e4 = 1;
                        }
                        else if (pressed & 0x800)
                        {
                            self->unk1e4 = 0;
                        }

                        reset_target_brightness((BattleTargetSelector*)((void*)self));
                        step_target_mode((BattleTargetSelector*)((void*)self));

                        if (g_battle->status->phase == 4)
                        {
                            func_00112FE0(D_1B6624, 0, 0, 0, 0x7F, 0x40, 0);
                        }

                        if (self->unk168 != 0)
                        {
                            set_range_display_radius((Battle39EFE0Object3*)self->unk168, 0.0f);
                        }

                        BattleData_18_80* radar = g_battle->app->radar;

                        if (radar != 0)
                        {
                            radar->highlighted_actor = 0;
                            radar->highlighted_sides = 0;
                        }

                        g_battle->shown_target = 0;
                        g_battle->target_flags = 0;
                        self->unk1c0 = 56.0f;
                        self->unk1d0 = 1.0f;
                        list_selectable_targets((Battle210530Object2*)((void*)self));
                        break;
                    }

                    if (self->unk1e6 == 0 && self->unk1e2 == 0)
                    {
                        if ((repeated_buttons(g_battle->pads) & 0xF0) || self->unk1e1 != 0)
                        {
                            move_target_selection((Battle20EFD0Object2*)self);
                        }
                    }
                }

                Battle20F990Object10* member = self->unk12c->unk78[g_battle->status->controlled_member];

                if (battle_actor_is_down((BattleActor*)((void*)member)) || is_out_of_battle((const BattleObjectB84*)((void*)member)) ||
                    (member->unk5d4 & 0x1F) || (read_character_flags(member->unkb84) & 0x36))
                {
                    pressed = self->unk1dc;
                }

                if (self->unk1df == 0)
                {
                    if (pressed & self->unk1d8)
                    {
                        self->unk1de = 1;
                        func_00112FE0(D_1B6624, 1, 0, 0, 0x7F, 0x40, 0);
                        mark_command_used(g_battle->status->trophies);
                    }
                    else if (pressed & self->unk1da)
                    {
                        self->unk1de = 2;
                        func_00112FE0(D_1B6624, 1, 0, 0, 0x7F, 0x40, 0);
                        mark_command_used(g_battle->status->trophies);
                    }
                    else if (pressed & self->unk1dc)
                    {
                        self->unk1de = 0;
                        func_00112FE0(D_1B6624, 2, 0, 0, 0x7F, 0x40, 0);
                    }
                }
                else if (self->unk1df == 1 || self->unk1df == 2)
                {
                    if (pressed & self->unk1d8)
                    {
                        Battle20F990Object5* target = self->unk130[self->unk1b0];

                        if (target->side == 0 || !(read_character_flags(target->unkb84) & 1))
                        {
                            func_00112FE0(D_1B6624, 1, 0, 0, 0x7F, 0x40, 0);
                            self->unk1de = 1;
                        }
                        else
                        {
                            func_00112FE0(D_1B6624, 3, 0, 0, 0x7F, 0x40, 0);
                        }
                    }
                    else if (pressed & self->unk1da)
                    {
                        self->unk1de = 0;
                        func_00112FE0(D_1B6624, 2, 0, 0, 0x7F, 0x40, 0);
                    }
                }
                else
                {
                    if (!(self->unk1dc & held_buttons(g_battle->pads)))
                    {
                        self->unk1de = 0;
                    }
                }

                switch (self->unke1)
                {
                case 0:
                    for (s32 i = 0; i < steps; i++)
                    {
                        self->unk204 -= 0.35f;

                        if (self->unk204 < 0.8f)
                        {
                            self->unk204 = 0.8f;
                        }

                        self->unk1f4 += self->unk204;
                    }

                    if (!(self->unk1f4 < 0.0f))
                    {
                        self->unk1f4 = 0.0f;
                        self->unk204 = -0.4f;
                        self->unke1++;
                    }

                    break;
                case 1:
                    self->unk1f4 += self->unk204 * ticks;

                    if (self->unk1f4 <= -12.0f)
                    {
                        self->unk1f4 = -12.0f;
                        self->unk204 = 3.0f;
                        self->unke1 = 0;
                    }

                    break;
                }

                self->unk1d0 += 0.13f * ticks;

                if (!(self->unk1d0 < 50000.0f))
                {
                    self->unk1d0 = 0.0f;
                }

                self->unk1d4 = 1.4f + 0.55f * func_004E70B0(self->unk1d0);
            }

            finish_target_selection((BattleTargetSelector*)((void*)self));
            break;
        }
    }

    if (self->unk1ac <= 0 || self->unk130[self->unk1b0] == 0)
    {
        self->unkbe = 0;
        return;
    }

    if (!paused)
    {
        float goal;

        if (self->unke0 == 1)
        {
            goal = 0.0f;
        }
        else
        {
            goal = 240.0f;
        }

        self->unk1bc = approach_over_time(self, 3.5f, self->unk1bc, goal);

        if (self->unke0 == 1 && self->unk1e3 == 0 && self->unk1a8 >= 2)
        {
            goal = 0.0f;
            g_battle->unk2c_bits.is_target_selector_shown = 1;
        }
        else
        {
            goal = -240.0f;
            g_battle->unk2c_bits.is_target_selector_shown = 0;
        }

        self->unk1c8 = approach_over_time(self, 3.5f, self->unk1c8, goal);
    }

    if (self->unk1c8 <= -240.0f)
    {
        self->unk164->unk41 = 0;
    }

    if (!(self->unk1bc < 240.0f) && self->unk1c8 <= -240.0f && self->unke0 == 0)
    {
        self->unk160->unk41 = 0;
        self->unkbe = 0;
        return;
    }

    if (self->unke0 != 0)
    {
        if (!paused && self->unk1e2 == 0 && self->unk1e6 == 0)
        {
            Battle20F990Object5* followed_actor = self->unk130[self->unk1b0];
            followed = followed_actor->unk60;
            float ratio = 1.0f / ticks;

            for (s32 j = 0; j < 2; j++)
            {
                if (j == 1)
                {
                    float height = followed_actor->unk6a0;
                    followed.y -= 10.0f + height;
                }

                difference = followed;
                difference.x -= self->unk210[j].unk00;
                difference.y -= self->unk210[j].unk04;
                difference.z -= self->unk210[j].unk08;
                movement = difference;
                movement_copy2 = movement;
                movement_copy = movement;
                movement.x /= 3.0f * ratio;
                movement.y /= 3.0f * ratio;
                movement.z /= 3.0f * ratio;
                self->unk210[j].unk00 += movement.x;
                self->unk210[j].unk04 += movement.y;
                self->unk210[j].unk08 += movement.z;
            }

            float radius = followed_actor->unk520;
            float size = radius * 1.8f;

            if (size < 75.0f)
            {
                size = 75.0f;
            }

            if (size < self->unk1cc)
            {
                size = self->unk1cc;
            }

            float change = size - self->unk1c4;
            change /= 3.0f * ratio;
            self->unk1c4 += change;
        }

        if (self->unk1e2 == 0)
        {
            void* range_marker = self->unk168;

            if (range_marker != 0)
            {
                move_range_display((Battle39F140Object3*)range_marker, (Battle39F140Object4*)((void*)self->unk210));
                set_range_display_radius((Battle39EFE0Object3*)range_marker, self->unk1c4);
            }
        }
    }

    if (self->unk1de == 0xFF && self->unke0 == 1 && self->unk1df == 3 && self->unk1e2 == 0)
    {
        switch (self->menu_state)
        {
        case 0:
        {
            s32 held = held_buttons(g_battle->pads);

            if (held & 0xC00)
            {
                if (held & 0x400)
                {
                    self->menu_sets_status = 0;
                }
                else
                {
                    self->menu_sets_status = 1;
                }

                func_00112FE0(D_1B6624, 1, 0, 0, 0x7F, 0x40, 0);
                self->menu_line = STATUS_MENU_NONE;
                self->menu_state++;
            }

            break;
        }
        case 1:
            if (held_buttons(g_battle->pads) & 0xC00)
            {
                s32 repeated = repeated_buttons(g_battle->pads);

                if (repeated & 0x20)
                {
                    func_00112FE0(D_1B6624, 0, 0, 0, 0x7F, 0x40, 0);
                    self->menu_line++;

                    if (self->menu_line > STATUS_MENU_DEATH)
                    {
                        self->menu_line = STATUS_MENU_NONE;
                    }
                }
                else if (repeated & 0x80)
                {
                    func_00112FE0(D_1B6624, 0, 0, 0, 0x7F, 0x40, 0);
                    self->menu_line--;

                    if (self->menu_line < STATUS_MENU_NONE)
                    {
                        self->menu_line = STATUS_MENU_DEATH;
                    }
                }
            }
            else
            {
                Battle20F990Object5* target = self->unk130[self->unk1b0];

                if (self->menu_sets_status == 0)
                {
                    switch (self->menu_line)
                    {
                    case STATUS_MENU_NONE:
                        break;
                    case STATUS_MENU_PARALYZE:
                        cure_paralysis((BattleActor*)target, 0);
                        break;
                    case STATUS_MENU_STONE:
                        cure_petrification((BattleActor*)target);
                        break;
                    case STATUS_MENU_POISON:
                        cure_poison((BattleActor*)target, 0);
                        break;
                    case STATUS_MENU_CONFUSE:
                        cure_confusion((BattleActor*)target, 0);
                        break;
                    case STATUS_MENU_FREEZE:
                        end_freeze((Battle293880Object3*)target, 0, 0);
                        break;
                    case STATUS_MENU_SILENCE:
                        cure_silence((BattleActor*)target);
                        break;
                    case STATUS_MENU_STUN:
                        end_stun((BattleActor*)target, 0);
                        break;
                    }
                }
                else
                {
                    switch (self->menu_line)
                    {
                    case STATUS_MENU_NONE:
                        break;
                    case STATUS_MENU_PARALYZE:
                        paralyze_actor((Battle294670Object2*)target, false);
                        break;
                    case STATUS_MENU_STONE:
                        petrify_actor((Battle293600Object2*)target, 0);
                        break;
                    case STATUS_MENU_POISON:
                        poison_actor((Battle292EA0Object2*)target, 0);
                        break;
                    case STATUS_MENU_CONFUSE:
                        confuse_actor((Battle294160Object2*)target);
                        break;
                    case STATUS_MENU_FREEZE:
                        freeze_actor((Battle293B60Object4*)target, 0);
                        break;
                    case STATUS_MENU_SILENCE:
                        silence_actor((BattleActor*)target, 0, 1.0f);
                        break;
                    case STATUS_MENU_STUN:
                        stun_actor((Battle294AA0Object3*)target, false, false);
                        break;
                    case STATUS_MENU_DEATH:
                        try_instant_defeat((BattleActor*)target, 1, 0.0f);
                        break;
                    }
                }

                if (self->menu_line == STATUS_MENU_NONE)
                {
                    func_00112FE0(D_1B6624, 2, 0, 0, 0x7F, 0x40, 0);
                }
                else
                {
                    func_00112FE0(D_1B6624, 4, 0, 0, 0x7F, 0x40, 0);
                }

                self->menu_state = 0;
            }

            project_position(&screen, &self->unk210[1]);
            const BattleState* state = g_battle;
            float scale_x = state->area_scale_x;
            float scale_y = state->area_scale_y;
            func_004D9980(g_screen_text, (u32)(48.0f * scale_x), (u32)(188.0f * scale_y / 2.0f));
            func_004D9980(g_screen_text, (u32)(256.0f + (screen.x - 2048.0f)), (u32)(208.0f + (screen.y - 2048.0f)));

            if (self->menu_sets_status == 0)
            {
                func_004D91E0(g_screen_text, 0x80408040, 0x13, 0x13);
                func_004D9590(g_screen_text, D_3E07F0);
            }
            else
            {
                func_004D91E0(g_screen_text, 0x80404080, 0x13, 0x13);
                func_004D9590(g_screen_text, D_3E07F8);
            }

            func_004D91E0(g_screen_text, 0x80408080, 0x13, 0x13);
            func_004D9590(g_screen_text, D_3D7C00[self->menu_line]);
            break;
        }
    }

    if (!(self->unkb8 <= 0.0f))
    {
        draw_target_selector((Battle20EB20Object6*)((void*)self));
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

struct Battle210530Object2
{
    u8 unk00[0x12C];
    Battle210530Object7* unk12c;
    Battle210530Object3* unk130[11];
    Battle210530Object3* unk15c;
    Battle210530Object4* unk160;
    u8 unk164[0x4];
    Battle210530Object5* unk168;
    u8 unk16c[0x30];
    s32 unk19c;
    u8 unk1a0[0xC];
    s32 unk1ac;
    s32 unk1b0;
    u8 unk1b4[0x4];
    float unk1b8;
    float unk1bc;
    float unk1c0;
    float unk1c4;
    u8 unk1c8[0x4];
    float unk1cc;
    u8 unk1d0[0x10];
    u8 unk1e0;
    u8 unk1e1[0x1];
    u8 unk1e2;
    u8 unk1e3[0x3];
    u8 unk1e6;
    s8 unk1e7;
    u8 unk1e8[0x28];
    FieldVec4A unk210[2];
    u8 unk230[0xB0];
    s32 unk2e0;
};

struct Battle210530Object7
{
    u8 unk00[0x78];
    Battle210530Object3* unk78[11];
};

struct Battle210530Object3
{
    /**
     * !=brief Return the position.
     * !=return Position.
     */
    const FieldVec4A& position() const
    {
        return unk60;
    }

    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x3E];
    u8 side;
    u8 unk563[0x13D];
    float unk6a0;
    u8 unk6a4[0x4E0];
    Battle210530Object10* unkb84;
};

struct Battle210530Object10
{
    s16 unk00;
};

struct Battle210530Object4
{
    u8 unk00[0x1C];
    float unk1c;
    float unk20;
    u8 unk24[0x1C];
    s8 unk40;
    s8 unk41;
    u8 unk42[0x42];
    float unk84;
};

struct Battle210530Object5
{
    u8 unk00[0x58];
    s32 unk58;
};

/**
 * !=brief Empty the list of selectable characters.
 * !=param characters Eleven entries.
 */
static inline void clear_characters(Battle210530Object3** characters)
{
    for (s32 i = 0; i < 11; i++, characters++)
    {
        *characters = 0;
    }
}

/**
 * !=brief Return the message that names the selection.
 * !=param self Target cursor.
 * !=param target Selected character.
 * !=return Message number.
 */
static inline s32 name_message(const Battle210530Object2* self, Battle210530Object3* const& target)
{
    if (self->unk1e6 != 0)
    {
        return 0x2F1;
    }

    if (self->unk1e2 != 0)
    {
        if (self->unk1e0 == 0xFF)
        {
            return 0x2F0;
        }

        if (self->unk1e0 == 0)
        {
            return 0x2EE;
        }

        return 0x2EF;
    }

    s32 message = target->unkb84->unk00;

    if (self->unk1e0 == 0)
    {
        message += 0x2BB;
    }

    return message;
}

/**
 * unk1ebrief List the actors that the current mode allows, select the first target and highlight it.
 * unk1eparam self Target selector.
 */
void list_selectable_targets(Battle210530Object2* self)
{
    Battle210530Object3* selected;
    s32 flags = self->unk19c;
    self->unk1e7 = 0;
    clear_characters(self->unk130);

    Battle210530Object7* party = self->unk12c;
    s32 count = 0;

    for (s32 i = 0; i < 11; i++)
    {
        bool found = false;
        Battle210530Object3* candidate = party->unk78[i];

        if (candidate != 0)
        {
            if ((flags & 1) && candidate->side == 0)
            {
                found = true;
            }
            else if ((flags & 2) && candidate->side == 1 && !(character_flags((LibCharacterRecord*)candidate->unkb84) & 1))
            {
                found = true;
            }

            if (found)
            {
                self->unk130[count++] = candidate;
            }
        }
    }

    self->unk1ac = count;

    if (flags & 8)
    {
        self->unk1e2 = 1;
    }
    else
    {
        self->unk1e2 = 0;
    }

    selected = 0;
    self->unk1b0 = 0;
    Battle210530Object3* shown = 0;

    if (self->unk1e2 == 0)
    {
        Battle210530Object3* member = self->unk12c->unk78[g_battle->status->controlled_member];

        if ((flags & 3) == 2)
        {
            find_nearest_actor((BattleCharacterManager*)self->unk12c, (Battle273110Object4*)member, (Battle273110Object5*)&selected, 2);
        }
        else
        {
            selected = member;
        }

        if (selected != 0)
        {
            for (s32 i = 0; i < self->unk1ac; i++)
            {
                if (self->unk130[i] == selected)
                {
                    self->unk1b0 = i;
                    break;
                }
            }
        }
        else
        {
            self->unk1b0 = 0;
            selected = self->unk130[self->unk1b0];
        }

        if (self->unk1e6 != 0)
        {
            self->unk15c = member;
            shown = member;
        }
        else
        {
            shown = selected;
        }

        for (s32 i = 0; i < 2; i++)
        {
            self->unk210[i] = shown->position();
        }

        self->unk210[1].y -= shown->unk6a0;
        self->unk1e0 = selected->side;
    }
    else if ((flags & 3) == 3)
    {
        self->unk1e0 = 0xFF;
    }
    else if (flags & 1)
    {
        self->unk1e0 = 0;
    }
    else
    {
        self->unk1e0 = 1;
    }

    s32 message = name_message(self, selected);
    Battle210530Object4* name_text = self->unk160;

    func_00497400(name_text, g_battle->status->character_names, message, 0);
    float text_scale = 1.0f;

    if (func_004C6A40(name_text) >= 8)
    {
        text_scale = 0.88f;
    }

    name_text->unk84 = 0.9166667f * text_scale;
    name_text->unk40 = 1;
    self->unk1b8 = *(float*)((u8*)func_00496FC0(name_text) + 8);
    name_text->unk41 = 1;

    if (self->unk1e2 == 0)
    {
        Battle210530Object5* range_marker = self->unk168;

        if (range_marker != 0)
        {
            float radius = 1.8f * shown->unk520;

            if (radius < self->unk1cc)
            {
                radius = self->unk1cc;
            }

            if (radius < 75.0f)
            {
                radius = 75.0f;
            }

            move_range_display((Battle39F140Object3*)range_marker, (Battle39F140Object4*)self->unk210);
            set_range_display_radius((Battle39EFE0Object3*)range_marker, radius);
            set_range_display_speed((Battle39EF80Object2*)range_marker, 0.3f);
            range_marker->unk58 = 0;
            self->unk1c4 = radius;
            set_range_display_color((Battle39EF50Object2*)range_marker, self->unk1e0 == 0 ? 0x80F0AC30 : 0x801C68F0);
        }

        Battle210530Object6* radar = (Battle210530Object6*)g_battle->app->radar;

        if (radar != 0)
        {
            radar->unk11c = shown;
            radar->unk120 = 0;
        }

        g_battle->shown_target = (BattleActor*)shown;
        g_battle->target_flags = flags;
    }
    else
    {
        Battle210530Object6* side_radar = (Battle210530Object6*)g_battle->app->radar;

        if (side_radar != 0)
        {
            u8 sides = 0;

            if (flags & 1)
            {
                sides |= 1;
            }

            if (flags & 2)
            {
                sides |= 2;
            }

            side_radar->unk120 = sides;
            side_radar->unk11c = 0;
        }

        g_battle->shown_target = 0;
        g_battle->target_flags = flags;
    }

    self->unk1bc = 240.0f;
    self->unk1c0 = -56.0f;
    Battle210530Object4* moved_text = self->unk160;
    moved_text->unk1c = 76.0f + self->unk1bc;
    moved_text->unk20 = 70.0f;
    moved_text->unk40 = 1;
    self->unk2e0 = 0;
}

/**
 * @brief Go to the next or previous allowed mode: one or all targets of the party, the enemies or both.
 * @param self Target selector.
 */
void step_target_mode(BattleTargetSelector* self)
{
    s32 mode = self->mode_index;
    s32 allowed = self->allowed_flags;
loop_1:

    if (self->steps_forward)
    {
        mode++;

        if (mode > 5)
        {
            mode = 0;
        }
    }
    else
    {
        mode--;

        if (mode < 0)
        {
            mode = 5;
        }
    }

    switch (mode)
    {
    case 0:
        if ((allowed & 5) == 5 && !self->skips_single_side)
        {
            self->mode_flags = 5;
        }
        else
        {
            goto loop_1;
        }

        break;
    case 1:
        if ((allowed & 9) == 9)
        {
            self->mode_flags = 9;
        }
        else
        {
            goto loop_1;
        }

        break;
    case 2:
        if ((allowed & 6) == 6 && !self->skips_single_side)
        {
            self->mode_flags = 6;
        }
        else
        {
            goto loop_1;
        }

        break;
    case 3:
        if ((allowed & 10) == 10)
        {
            self->mode_flags = 10;
        }
        else
        {
            goto loop_1;
        }

        break;
    case 4:
        if ((allowed & 7) == 7)
        {
            self->mode_flags = 7;
        }
        else
        {
            goto loop_1;
        }

        break;
    case 5:
        if ((allowed & 0xB) == 0xB)
        {
            self->mode_flags = 0xB;
        }
        else
        {
            goto loop_1;
        }

        break;
    default:
        goto loop_1;
    }

    self->mode_index = mode;
}

struct Battle210CF0Object2
{
    u8 unk00[0x164];
    Battle210CF0Object* unk164;
    u8 unk168[0x4];
    s32 unk16c[11];
    s32 unk198;
    s32 unk19c;
    s32 unk1a0;
    s32 unk1a4;
    s32 unk1a8;
    u8 unk1ac[0x1C];
    float unk1c8;
    float unk1cc;
    s32 unk1d0;
    u8 unk1d4[0xA];
    u8 unk1e0;
    s8 unk1e1;
    u8 unk1e2[0x3];
    s8 unk1e5;
    u8 unk1e6[0x1];
    s8 unk1e7;
    s8 unk1e8;
    u8 unk1e7_old[0x5];
};

struct Battle210CF0Object
{
    u8 unk00[0x1C];
    float unk18;
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
    s8 unk3d;
};

/**
 * @brief Prepare a new selection: store what may be chosen, pick the first mode and list its targets.
 * @param self Target selector.
 * @param kind Kind of the selection; it decides which buttons confirm and cancel.
 * @param allowed Flags of the allowed targets: 1 party, 2 enemies, 4 one target, 8 all targets, 16 only the member
 * itself.
 * @param initial Flags of the first mode, or zero to take the first allowed one.
 * @param is_fixed Nonzero when the player may not change the mode.
 * @param min_radius Smallest radius of the marker on the ground.
 */
void start_target_selection(Battle210CF0Object2* self, s8 kind, s32 allowed, s32 initial, s8 is_fixed, float min_radius)
{
    self->unk1e0 = 0xFF;
    self->unk1e1 = kind;
    s32 mode_count = 0;
    self->unk1a0 = allowed;
    self->unk1e5 = is_fixed;
    self->unk1cc = min_radius;
    self->unk1d0 = 0;
    self->unk1e7 = 0;

    if (allowed & 0x10)
    {
        self->unk1e8 = 1;
    }
    else
    {
        self->unk1e8 = 0;
    }

    if (initial != 0)
    {
        self->unk19c = initial;
        s32 mode_flags = self->unk19c;

        if ((mode_flags & 5) == 5)
        {
            if (mode_flags & 2)
            {
                self->unk1e7 = 1;
            }
            else
            {
                self->unk1a4 = 0;
                mode_count++;
            }
        }

        if ((mode_flags & 9) == 9)
        {
            mode_count++;
            self->unk1a4 = 1;
        }

        if ((mode_flags & 6) == 6)
        {
            if (mode_flags & 1)
            {
                self->unk1e7 = 1;
            }
            else
            {
                mode_count++;
                self->unk1a4 = 2;
            }
        }

        if ((mode_flags & 10) == 10)
        {
            mode_count++;
            self->unk1a4 = 3;
        }

        if ((mode_flags & 7) == 7)
        {
            mode_count++;
            self->unk1a4 = 4;
        }

        if ((mode_flags & 0xB) == 0xB)
        {
            mode_count++;
            self->unk1a4 = 5;
        }
    }
    else
    {
        if ((allowed & 0xB) == 0xB)
        {
            mode_count++;
            self->unk1a4 = 5;
            self->unk19c = 0xB;
        }

        if ((allowed & 7) == 7)
        {
            mode_count++;
            self->unk1a4 = 4;
            self->unk19c = 7;
        }

        if ((allowed & 10) == 10)
        {
            mode_count++;
            self->unk1a4 = 3;
            self->unk19c = 10;
        }

        if ((allowed & 6) == 6)
        {
            if (allowed & 1)
            {
                self->unk1e7 = 1;
            }
            else
            {
                self->unk1a4 = 2;
                mode_count++;
                self->unk19c = 6;
            }
        }

        if ((allowed & 9) == 9)
        {
            mode_count++;
            self->unk1a4 = 1;
            self->unk19c = 9;
        }

        if ((allowed & 5) == 5)
        {
            if (allowed & 2)
            {
                self->unk1e7 = 1;
            }
            else
            {
                self->unk1a4 = 0;
                self->unk19c = 5;
                mode_count++;
            }
        }
    }

    self->unk1a8 = mode_count;
    self->unk1c8 = -240.0f;
    Battle210CF0Object* hint_text = self->unk164;

    if (hint_text != 0)
    {
        hint_text->unk18 = -300.0f + self->unk1c8;
        hint_text->unk1c = 68.0f;
        hint_text->unk3c = 1;
        hint_text->unk3d = 1;
    }

    self->unk198 = 0;

    for (s32 i = 0; i < 0xB; i++)
    {
        self->unk16c[i] = 0;
    }

    g_battle->unk2c_bits.is_target_selector_shown = 0;
    list_selectable_targets((Battle210530Object2*)self);
}

/** @brief Delete both texts, then destroy the selector. */
BattleTargetSelector::~BattleTargetSelector()
{
    if (name_text != 0)
    {
        name_text->destroy();
        name_text = 0;
    }

    if (hint_text != 0)
    {
        hint_text->destroy();
        hint_text = 0;
    }
}

struct Battle211090Object8
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x2A];
    u8 unk90[40];
    float unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x4];
    u8 unke8[16];
    u8 unkf8[16];
    u8 unk108[16];
    s32 unk118;
    s32 unk11c;
    s32 unk120;
    s32 unk124;
    s8 unk128;
    s8 unk129;
    s8 unk12a;
    s8 unk12b;
    s32 unk12c;
    s32 unk130[12];
    Battle211090Object5* unk160;
    Battle211090Object6* unk164;
    Battle211090Object7* unk168;
    u8 unk16c[0x44];
    s32 unk1b0;
    u8 unk1b4[0x8];
    float unk1bc;
    u8 unk1c0[0x8];
    float unk1c8;
    u8 unk1cc[0xC];
    u16 unk1d8;
    u16 unk1da;
    u16 unk1dc;
    u8 unk1de;
    u8 unk1df[0x2];
    s8 unk1e1;
    s8 unk1e2;
    u8 unk1e3[0x4];
    s8 unk1e7;
    FieldVec4A unk1f0;
    FieldVec4A unk200;
    u8 unk210[0xD0];
    s32 unk2e0;
};

struct Battle211090Object
{
    LibPacketBuffer* unk00;
};

struct Battle211090Object5
{
    s32 unk00;
    u8 unk04[0x3C];
    s8 unk40;
    s8 unk41;
    u8 unk42[0x42];
    s32 unk84;
    s32 unk88;
    s32 unk8c;
    u8 unk90[0x8];
    s32 unk98;
    s32 unk9c;
    s32 unka0;
    u8 unka4[0x74];
};

struct Battle211090Object6
{
    s32 unk00;
    u8 unk04[0x3C];
    s8 unk40;
    s8 unk41;
    u8 unk42[0x42];
    s32 unk84;
    s32 unk88;
    s32 unk8c;
    u8 unk90[0x8];
    s32 unk98;
    s32 unk9c;
    s32 unka0;
    u8 unka4[0x74];
};

class Battle211090Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x3C];
    s32 unk58;
    u8 unk5c[0x4];
    s8 unk60;
    s8 unk61;
};

struct Battle211090Object9
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

/**
 * @brief Clear the eleven tracked characters.
 * @param entry First entry.
 */
static inline void clear_entries(s32* entry)
{
    for (s32 i = 0; i < 11; i++, entry++)
    {
        *entry = 0;
    }
}

/**
 * @brief Create the packets, the texts and the marker on the ground, and start without targets.
 */
// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
BattleTargetSelector::BattleTargetSelector() : BattleScreenCallbackPass(1)
{
    Battle211090Object8* self = (Battle211090Object8*)this;
    Battle211090Object9 position;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;

    clear_entries(self->unk130);

    self->unk118 = 0;
    self->unk128 = 0;
    self->unk11c = 4;
    self->unk129 = 0;
    self->unk120 = 9;
    self->unk12a = 0;
    self->unk124 = 0xD;
    self->unk12b = 0;
    Battle211090Object* slot = (Battle211090Object*)self->unk90;
    s32 index = 0;

    while (1)
    {
        LibPacketBuffer* packet = new (127, D_3E0770) LibPacketBuffer(0x23C);

        slot->unk00 = packet;

        if (slot->unk00 == 0)
        {
            break;
        }

        index++;
        slot++;

        if (index >= 2)
        {
            func_0013DAA0(0);
            break;
        }
    }

    self->unkb8 = 1.0f;
    clear_vector((LibVector4*)&self->unk1f0);
    self->unk1f0.y = -12.0f;
    self->unk1f0.w = 1.0f;
    clear_vector((LibVector4*)&self->unk200);
    self->unk200.y = 3.0f;
    self->unk200.w = 1.0f;
    self->unk1b0 = 0;
    self->unk1de = 0xFF;
    self->unk1e1 = 0;
    self->unk1e2 = 0;
    self->unk1bc = 240.0f;
    self->unk1c8 = -240.0f;
    init_shaded_quad_tag((GsGifTag*)self->unke8);
    init_flat_quad_tag((GsGifTag*)self->unkf8);
    init_sprite_tag((GsGifTag*)self->unk108);
    BattleData_4* settings = g_battle->settings;
    self->unk1d8 = settings->unk00;
    self->unk1da = settings->unk02;
    self->unk1dc = settings->unk06;
    Battle211090Object5* name_text;
    LibCharacterRecord** records = g_battle->app->enemy_records;
    self->unk160 = 0;
    name_text = (Battle211090Object5*)new (130, D_3E0870) LibTextWidget;

    if (name_text != 0)
    {
        for (s32 i = 0; i < 8; i++, records++)
        {
            if ((*records)->character_id != 0)
            {
                ((LibTextWidget*)name_text)->init_resource_rectangle(76.0f, 70.0f, 220.0f, 22.0f, g_battle->status->character_names, 1, 1);
                name_text->unk88 = 0x3F6AAAAB;
                name_text->unk84 = 0x3F6AAAAB;
                name_text->unk40 = 1;
                name_text->unka0 = 2;
                name_text->unk40 = 1;
                name_text->unk8c = 0xBF800000;
                name_text->unk40 = 1;
                name_text->unk41 = 0;
                break;
            }
        }

        func_00496760(g_battle->app->back_layer, name_text);
        self->unk160 = name_text;
    }

    self->unk164 = 0;
    Battle211090Object6* hint_text = (Battle211090Object6*)new (151, D_3E0870) LibTextWidget;

    if (hint_text != 0)
    {
        ((LibTextWidget*)hint_text)->init_resource_rectangle(-300.0f, 68.0f, 220.0f, 22.0f, g_battle->status->battle_messages, 6, 1);
        hint_text->unk88 = 0x3F6AAAAB;
        hint_text->unk84 = 0x3F6AAAAB;
        hint_text->unk40 = 1;
        hint_text->unka0 = 0;
        hint_text->unk40 = 1;
        hint_text->unk8c = 0xBF800000;
        hint_text->unk40 = 1;
        hint_text->unk98 = 0x807A6B;
        hint_text->unk40 = 1;
        hint_text->unk9c = 0x2C1206;
        hint_text->unk40 = 1;
        hint_text->unk41 = 0;
        func_00496760(g_battle->app->back_layer, hint_text);
        self->unk164 = hint_text;
    }

    Battle211090Object7* range_marker = (Battle211090Object7*)func_00100E70(0x70, 166, D_3E0870);

    if (range_marker != 0)
    {
        range_marker = (Battle211090Object7*)(s32)func_003994E0((Battle39F9F0Object*)range_marker);
    }

    if (range_marker != 0)
    {
        position.unk00 = 0;
        position.unk04 = 0;
        position.unk08 = 0;
        position.unk0c = 0;
        move_range_display((Battle39F140Object3*)range_marker, (Battle39F140Object4*)&position);
        set_range_display_radius((Battle39EFE0Object3*)range_marker, 0.0f);
        set_range_display_speed((Battle39EF80Object2*)range_marker, 0.5f);
        range_marker->unk58 = 0;
        set_range_display_color((Battle39EF50Object2*)range_marker, 0x80FFFFFF);
        range_marker->unk60 = 0x18;
        range_marker->unk61 = 10;
        s32 effect_slot = battle_add_effect_entry(g_battle->app->effects, range_marker, 1, 2);

        if (effect_slot >= 0)
        {
            range_marker->unk14 = 2;
            range_marker->unk18 = effect_slot;
            range_marker->func_slot1C();
        }
        else
        {
            range_marker->func_slot10();
        }
    }

    self->unk168 = range_marker;
    self->unk12c = (s32)g_battle->app->characters;
    self->unk1e7 = 0;
    self->unk2e0 = 0;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Copy the position. */
void LibPositionTransform::copy_translation(const LibVector4* value)
{
    copy_vector(&translation, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Copy the position. */
void LibPositionTransform::set_translation_vector(const LibVector4* value)
{
    copy_vector(&translation, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Store the position components and set the homogeneous component to one. */
void LibPositionTransform::set_translation(float x, float y, float z)
{
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
}
#pragma pop
