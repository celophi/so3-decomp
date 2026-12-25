#include "overlays/3454-00/interface/target_cursor.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

struct Battle25C070Object;
struct Battle25DFE0Object10;
struct Battle25DFE0Object11;
struct Battle25DFE0Object4;
struct Battle25DFE0Object5;

extern u8 D_1B60A8[8];
extern u32 D_1B60B0[2];

struct Battle25C070Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle25C070Position
{
    float unk00;
    float unk04;
};

struct Battle25C070Gauge
{
    u8 unk00[0x30];
    float unk30;
};

struct Battle25C070Actor
{
    u8 unk00[0x2C];
    float unk2c;
    u8 unk30[0xC];
    float unk3c;
    u8 unk40[0xC];
    float unk4c;
    u8 unk50[0xB34];
    Battle25C070Gauge* unkb84;
};

struct Battle25C070Colors
{
    u32 entries[2][4];
};

typedef Battle25C070Colors Battle25C070ColorTable __attribute__((aligned(16)));

extern const Battle25C070ColorTable D_3DC4B0;

struct Battle25C070Object
{
    u8 unk00[0x90];
    Battle25C070Buffer* unk90[6];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x28];
    Battle25C070Actor* unke8;
    u8 unkec[0x4];
    Battle25C070Position unkf0;
    u8 unkf8[0x8];
    Battle25C070Position unk100;
    u8 unk108[0x18];
    s64 unk120;
    s64 unk128;
    s64 unk130;
    s64 unk138;
    s64 unk140;
    s64 unk148;
    s32 unk150;
    s32 unk154;
    s32 unk158;
    s32 unk15c[4];
    u8 unk16c[4];
    u8 unk170[0x4];
    float unk174;
    u8 unk178[0x8];
    float unk180;
    float unk184;
    u8 unk188;
};

struct Battle25C070Texture
{
    u8 unk00[0x2];
    u8 unk02;
    u8 unk03[0x53];
    u16 unk56;
    u16 unk58;
    u8 unk5a[0x32];
    BattleData_68_8c* unk8c;
};

struct Battle25C070Vertex
{
    u32 unk00;
    u32 unk04;
    s64 unk08;
};

struct Battle25C070Strip
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    Battle25C070Vertex unk18[4];
    s64 unk58;
};

struct Battle25C070Shadow
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u32 unk1c;
    s64 unk20;
    s64 unk28;
    s64 unk30;
    s64 unk38;
};

struct Battle25C070Sprite
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    float unk1c;
    float unk20[2];
    s64 unk28;
    float unk30[2];
    s64 unk38;
};

struct Battle25C070GaugePacket
{
    Battle25C070Shadow shadow;
    Battle25C070Shadow back;
    Battle25C070Strip strip;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Put an alpha value into a color.
 * @param color Color with a zero alpha byte.
 * @param alpha Alpha, 0 to 255.
 * @return Color with the alpha.
 */
static inline u32 with_alpha_25C070(u32 color, float alpha)
{
    u32 scaled = (u32)alpha;
    return scaled << 24 | color;
}

/**
 * @brief Pack a screen position for a drawing packet.
 * @param x X position in pixels.
 * @param y Y position in pixels.
 * @return Packed position with a fixed depth.
 */
static inline s64 pack_position_25C070(float x, float y)
{
    return (s64)(s32)(16.0f * x) | (s64)(s32)(16.0f * y) << 16 | (s64)0xFFF34D << 32;
}

/**
 * @brief Pack a screen position for a drawing packet.
 * @param x X position in pixels.
 * @param y Y position in pixels.
 * @return Packed position with a fixed depth.
 */
static inline s64 pack_position_25C070(float x, s32 y)
{
    return (s64)(s32)(16.0f * x) | (s64)(y << 4) << 16 | (s64)0xFFF34D << 32;
}

/**
 * @brief Pack a screen position for a drawing packet.
 * @param x X position in pixels.
 * @param y Y position in pixels.
 * @return Packed position with a fixed depth.
 */
static inline s64 pack_position_25C070(s32 x, s32 y)
{
    return (s64)(x << 4) | (s64)(y << 4) << 16 | (s64)0xFFF34D << 32;
}

/**
 * @brief Pack a screen position, y first.
 * @param x X position in pixels.
 * @param y Y position in pixels.
 * @return Packed position with a fixed depth.
 */
static inline s64 pack_position_y(float x, float y)
{
    return (s64)(s32)(16.0f * y) << 16 | (s64)(s32)(16.0f * x) | (s64)0xFFF34D << 32;
}

/**
 * @brief Pack a screen position, y first.
 * @param x X position in pixels.
 * @param y Y position in pixels.
 * @return Packed position with a fixed depth.
 */
static inline s64 pack_position_y(s32 x, s32 y)
{
    return (s64)(y << 4) << 16 | (s64)(x << 4) | (s64)0xFFF34D << 32;
}

/**
 * @brief Add an offset to a position.
 * @param x Position in pixels.
 * @param offset Offset in pixels.
 * @return Moved position.
 */
static inline float offset_position(s32 x, float offset)
{
    return (float)x + offset;
}

/**
 * @brief Scale red, green and blue of a color.
 * @param color Color; its alpha is kept.
 * @param brightness Factor.
 * @return Scaled color.
 */
static inline u32 scale_brightness(u32 color, float brightness)
{
    u32 green = (u32)((float)((color & 0xFF00) >> 8) * brightness);
    u32 blue = (u32)((float)(color & 0xFF) * brightness);
    u32 red = (u32)((float)((color & 0xFF0000) >> 16) * brightness);
    return (color & 0xFF000000) | (red << 16 | (blue | green << 8));
}

/**
 * @brief Draw the arrow next to the player's target and the fury gauge of the target.
 * @param self Target cursor.
 */
void draw_target_cursor(Battle25C070Object* self)
{
    Battle25C070ColorTable table;
    s32 x[4];
    s32 y[4];
    u32 colors[4];
    s32 offset;
    float alpha;
    float gauge_x;
    float gauge_y;
    float edge;
    float base;
    float width;
    float icon_alpha;
    float scale_x;
    float scale_y;
    Battle25C070Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    func_0011F140(buffer, (s64)(*(s64*)0x4ED330));
    u16 page = ((Battle25C070Texture*)g_battle->status)->unk56;
    u16 block = ((Battle25C070Texture*)g_battle->status)->unk58;
    func_0011F020(buffer, (u64)((((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL));
    func_0011F020(buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    Battle25C070Position* position = &self->unk100;
    alpha = self->unkb8 * self->unk184;
    scale_x = self->unka8;
    scale_y = self->unkac;
    float ticks = g_battle->frame_ticks;

    if (((Battle25C070Texture*)g_battle->status)->unk02 & 0x29)
    {
        ticks = 0.0f;
    }

    s32 step = ticks;
    self->unk174 += 0.25f * ticks;

    if (!(self->unk174 < 10000.0f))
    {
        self->unk174 = 0.0f;
    }

    if (!battle_actor_is_down((BattleActor*)self->unke8) && self->unk188 == 0 && !(alpha <= 0.0f) && !(self->unke8->unk4c <= 0.0f) &&
        !(self->unke8->unk2c <= 0.0f) && !(self->unke8->unk3c <= 0.0f))
    {
        Battle25C070GaugePacket* packet = (Battle25C070GaugePacket*)func_0011F860(buffer, (s32)0xB);

        if (self->unk150)
        {
            offset = -72.0f * scale_x;
        }
        else
        {
            offset = 8.0f * scale_x;
        }

        gauge_x = position->unk00 + (float)offset * scale_x;
        gauge_y = position->unk04 + 2.5f * scale_y;
        float shadow_x = gauge_x + 1.5f * scale_x;
        float shadow_y = gauge_y + 1.5f * scale_y;
        packet->shadow.unk00 = self->unk130;
        packet->shadow.unk08 = self->unk138;
        packet->shadow.unk10 = 0x24C;
        packet->shadow.unk18 = (u32)(112.0f * alpha) << 24 | 0x101010;
        packet->shadow.unk20 = pack_position_25C070(shadow_x, shadow_y);
        packet->shadow.unk28 = pack_position_y(shadow_x + 58.0f * scale_x, shadow_y);
        packet->shadow.unk30 = pack_position_25C070(shadow_x - 10.0f * scale_x, shadow_y + 4.0f * scale_y);
        packet->shadow.unk38 = pack_position_25C070(shadow_x + 48.0f * scale_x, shadow_y + 4.0f * scale_y);
        packet->back.unk00 = self->unk130;
        packet->back.unk08 = self->unk138;
        packet->back.unk10 = 0x24C;
        packet->back.unk18 = (u32)(128.0f * alpha) << 24 | 0x204000;
        packet->back.unk20 = pack_position_25C070(gauge_x, gauge_y);
        packet->back.unk28 = pack_position_y(gauge_x + 58.0f * scale_x, gauge_y);
        packet->back.unk30 = pack_position_25C070(gauge_x - 10.0f * scale_x, gauge_y + 4.0f * scale_y);
        packet->back.unk38 = pack_position_25C070(gauge_x + 48.0f * scale_x, gauge_y + 4.0f * scale_y);
        packet->strip.unk00 = self->unk120;
        packet->strip.unk08 = self->unk128;
        table = D_3DC4B0;
        s32 row = 0;
        float amount = 0.0625f * self->unke8->unkb84->unk30;
        float brightness;
        width = 44.0f * amount / 100.0f;

        brightness = 1.0f;

        if (!(amount < 100.0f))
        {
            self->unk154 += step;

            if (self->unk154 >= 4)
            {
                row = 1;

                if (self->unk154 >= 7)
                {
                    self->unk154 = 0;
                }
            }
        }
        else if (amount <= 30.0f)
        {
            brightness = 0.7f + 0.3f * func_004CC690(self->unk174);
        }

        packet->strip.unk10 = 0x24C;
        packet->strip.unk18[0].unk00 = scale_brightness(scale_alpha(table.entries[row][0], alpha), brightness);
        packet->strip.unk18[0].unk08 = pack_position_25C070(gauge_x + 2.0f * scale_x, gauge_y + 0.65f * scale_y);
        packet->strip.unk18[1].unk00 = scale_brightness(scale_alpha(table.entries[row][1], alpha), brightness);
        packet->strip.unk18[1].unk08 = pack_position_25C070(gauge_x + (9.0f + width) * scale_x, gauge_y + 0.65f * scale_y);
        packet->strip.unk18[2].unk00 = scale_brightness(scale_alpha(table.entries[row][2], alpha), brightness);
        packet->strip.unk18[2].unk08 = pack_position_25C070(gauge_x + -5.0f * scale_x, gauge_y + 3.35f * scale_y);
        packet->strip.unk18[3].unk00 = scale_brightness(scale_alpha(table.entries[row][3], alpha), brightness);
        packet->strip.unk18[3].unk08 = pack_position_25C070(gauge_x + (2.0f + width) * scale_x, gauge_y + 3.35f * scale_y);
        packet->strip.unk58 = 0;
        packet++;
        func_0011F830(buffer, packet);
    }

    icon_alpha = self->unkb8 * self->unk180;

    if (!(icon_alpha <= 0.0f))
    {
        position = &self->unkf0;

        if (self->unk150)
        {
            offset = -30;
        }
        else
        {
            offset = 30;
        }

        for (s32 i = 0; i < 4; i++)
        {
            x[i] = position->unk00 + scale_x * (float)(i * offset);
            y[i] = position->unk04 - scale_y * (0.5f * (float)(i * 7));
            s32* timer = &self->unk15c[i];
            u32* color = &colors[i];
            *color = 0x80000000;

            for (s32 k = 0; k < 3; k++)
            {
                s32 start;
                s32 end;

                if (self->unk158 == 1)
                {
                    start = (0xE0E038 >> k * 8) & 0xFF;
                    end = (0xB01000 >> k * 8) & 0xFF;
                }
                else
                {
                    start = (0x20E0F0 >> k * 8) & 0xFF;
                    end = (0x10D8 >> k * 8) & 0xFF;
                }

                *color |= (start + *timer * (end - start) / 18) << k * 8;
            }

            if (self->unk16c[i] == 0)
            {
                *timer += step;

                if (*timer >= 18)
                {
                    *timer = 18 - *timer % 18;
                    self->unk16c[i]++;
                }
            }
            else
            {
                *timer -= step;

                if (*timer <= 0)
                {
                    *timer = func_00137250(*timer);
                    self->unk16c[i]--;
                }
            }
        }

        base = self->unk150 ? -10.0f : 10.0f;
        Battle25C070Shadow* shadow = (Battle25C070Shadow*)func_0011F860(buffer, (s32)6);

        for (s32 i = 0; i < 2; i++)
        {
            shadow->unk00 = self->unk130;
            shadow->unk08 = self->unk138;
            s32 spread;
            s32 drop = (float)((i + 2) / 2) * scale_y;

            if (self->unk150)
            {
                spread = (float)-(i + 1) * scale_x;
            }
            else
            {
                spread = (float)(i + 1) * scale_x;
            }

            shadow->unk10 = 0x24C;
            shadow->unk18 = with_alpha_25C070(0, 64.0f * icon_alpha);
            edge = base * scale_x;
            shadow->unk20 = pack_position_25C070(x[0] - spread / 2, y[0] - drop);
            shadow->unk28 = pack_position_25C070((float)x[3] + edge + (float)(spread * 2), y[3] - drop);
            shadow->unk30 = pack_position_25C070(x[0] - spread / 2, y[0] + 1 + drop);
            shadow->unk38 = pack_position_25C070(x[3] + spread * 2, y[0] + 1 + drop);
            shadow++;
        }

        func_0011F830(buffer, ((void*)shadow));
        Battle25C070Strip* strip = (Battle25C070Strip*)func_0011F860(buffer, (s32)15);

        for (s32 i = 0; i < 3; i++)
        {
            strip->unk00 = self->unk120;
            strip->unk08 = self->unk128;
            strip->unk10 = 0x24C;
            strip->unk18[0].unk00 = scale_alpha(colors[i], icon_alpha);
            strip->unk18[0].unk08 = pack_position_25C070(offset_position(x[i], edge), y[i]);
            strip->unk18[1].unk00 = scale_alpha(colors[i + 1], icon_alpha);
            strip->unk18[1].unk08 = pack_position_25C070(offset_position(x[i + 1], edge), y[i + 1]);
            strip->unk18[2].unk00 = scale_alpha(colors[i], icon_alpha);
            strip->unk18[2].unk08 = pack_position_y(x[i], y[0]);
            strip->unk18[3].unk00 = scale_alpha(colors[i + 1], icon_alpha);
            strip->unk18[3].unk08 = pack_position_y(x[i + 1], y[0]);
            strip->unk58 = 0;
            strip++;
        }

        func_0011F830(buffer, ((void*)strip));
        Battle25C070Sprite* sprite = (Battle25C070Sprite*)func_0011F860(buffer, (s32)3);
        sprite->unk00 = self->unk140;
        sprite->unk08 = self->unk148;
        sprite->unk10 = 0x256;
        set_color((u32*)((s64*)sprite + 3), (u32)(128.0f * icon_alpha) << 24 | 0x808080);
        BattleImageRegion* image = get_image(1);
        s32 left = position->unk00 + scale_x * (float)(-image->width / 2 + (self->unk150 ? -0x3E : 0x3E));
        s32 top = position->unk04 - 9.0f * scale_y;
        float* uv = (float*)((s64*)sprite + 4);
        set_uv(uv, image->uv_start);
        sprite->unk28 = pack_position_25C070(left, top);
        float* uv2 = (float*)((s64*)sprite + 6);
        set_uv(uv2, image->uv_end);
        sprite->unk38 = pack_position_25C070((float)left + (float)(u32)image->width * scale_x, (float)top + (float)(u32)image->height / 2.0f * scale_y);
        Battle25C070Sprite* next = sprite;
        next++;
        func_0011F830(buffer, ((void*)next));

        if (self->unk158 >= 0)
        {
            sprite[1].unk00 = self->unk140;
            sprite[1].unk08 = self->unk148;
            sprite[1].unk10 = 0x256;
            set_color((u32*)((s64*)&sprite[1] + 3), scale_alpha(D_1B60B0[self->unk158], icon_alpha));
            BattleImageRegion* icon_image = get_image(D_1B60A8[self->unk158]);
            top -= 0.5f * (float)(u32)icon_image->height * scale_y;
            float* icon_uv = (float*)((s64*)&sprite[1] + 4);
            set_uv(icon_uv, icon_image->uv_start);
            sprite[1].unk28 = pack_position_25C070(left, top);
            float* icon_uv2 = (float*)((s64*)&sprite[1] + 6);
            set_uv(icon_uv2, icon_image->uv_end);
            sprite[1].unk38 =
                pack_position_25C070((float)left + (float)(u32)icon_image->width * scale_x, (float)top + (float)(u32)icon_image->height / 2.0f * scale_y);
            func_0011F830(buffer, ((void*)(sprite + 2)));
        }
    }
}
#pragma pop

struct WrapperPointer200
{
    u8 pad00[0x200];
    void* field200;
};

struct N59Receiver78_0025DFE0
{
    u8 pad00[0x10];
    void* vtable;
    u8 pad14[0x64];
    u32 unk78;
};

struct ConstantByteSetterOwnertext_0025DFE0
{
    u8 unk00[0x60];
    u8 unk60;
};

struct WordNonzeroOwnertext_0025DFE0
{
    u8 unk00[0x704];
    u32 unk704;
};

struct ByteGetterOwnertext_0025DFE0
{
    u8 unk00[0x794];
    u8 unk794;
};

struct ByteFlagState210text_0025DFE0
{
    u8 unk00[0x210];
    u8 unk210;
    u8 unk211[0x38C];
    u8 unk59d_0_2 : 3;
    u8 unk59d_3 : 1;
    u8 unk59d_4_7 : 4;
};

struct Battle25DFE0Object
{
    u8 unk00[0x4];
    Battle25DFE0Object5* unk04;
    u8 unk08[0x10];
    s32 unk18;
    u8 unk1c[0x3C];
    float unk58;
    u8 unk5c[0xC];
    Battle25DFE0Object10* unk68;
};

struct Battle25DFE0Object10
{
    u8 unk00[0x2];
    u8 unk02;
};

struct Battle25DFE0Object9
{
    u8 unk00[0xBC];
    s8 unkbc[2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x20];
    u8 unke0[2];
    u8 unke2[0x2];
    Battle25DFE0Object11* unke4;
    Battle25DFE0Object4* unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    FieldVec4A unk100;
    float unk110;
    s32 unk114;
    s32 unk118;
    float unk11c;
    u8 unk120[0x30];
    s32 unk150;
    u8 unk154[0x1C];
    float unk170;
    u8 unk174[0x4];
    float unk178[2];
    float unk180[2];
    u8 unk188;
};

struct Battle25DFE0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

struct Battle25DFE0Object5
{
    u8 unk00[0x26];
    u8 unk26[2];
    u8 unk28;
    u8 unk29[0x7B];
    u16 unka4;
    u16 unka6;
};

struct Battle25DFE0Object11
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4EE];
    u8 unk55e;
};

u16 func_00457470(u16 value0, const void* object1, s32 value2);

/**
 * @brief Read a setting that is guarded by a checksum.
 * @param settings Settings to read.
 * @return Setting, or 0 if the checksum is wrong.
 */
static inline u8 get_setting(Battle25DFE0Object5* settings)
{
    if (settings->unka4 != func_00457470(settings->unka6, settings->unk26, (u8*)&settings->unka4 - settings->unk26))
    {
        return 0;
    }

    return settings->unk28;
}

/**
 * @brief Project a point to the screen.
 * @param screen Receives the screen position; w is set to 1.
 * @param point Point to project.
 */
static inline void project_point(FieldVec4A& screen, const FieldVec4A& point)
{
    vu0_load_matrix((void*)(((Battle25DFE0Object*)g_battle)->unk18 + 0x120));
    vu0_start_microprogram_vf5(&point);
    vu0_wait_microprogram();
    vu0_read_vf6(&screen);
    screen.w = 1.0f;
}

/** @brief Place the cursor next to the target, on the side of the player, let the colors and the gauge pulse, then draw it. */
void BattleTargetCursor::update()
{
    Battle25DFE0Object9* self = (Battle25DFE0Object9*)this;
    FieldVec4A target_screen;
    FieldVec4A owner_screen;
    FieldVec4A screen;
    FieldVec4A position;
    float ticks = ((Battle25DFE0Object*)g_battle)->unk58;
    u8 frames = (u32)ticks;

    for (s32 i = 0; i < 2; i++)
    {
        if (self->unke0[i] != 0 && (((Battle25DFE0Object*)g_battle)->unk68->unk02 & 0x29))
        {
            continue;
        }

        if (i == 1 && self->unk188 != 0)
        {
            continue;
        }

        switch (self->unke0[i])
        {
        case 0:
            if (self->unke8 != 0 && self->unke4 != 0 && !battle_actor_is_down((BattleActor*)self->unke8) && !battle_actor_is_down((BattleActor*)self->unke4) &&
                i != 0)
            {
                u8 kind = self->unke4->unk55e;

                if (get_setting(((Battle25DFE0Object*)g_battle)->unk04) == 0 || get_setting(((Battle25DFE0Object*)g_battle)->unk04) == 1)
                {
                    self->unke0[i]++;
                }
                else if (kind == 0 || kind == 4)
                {
                    self->unke0[i]++;
                }
            }

            break;
        case 1:
            self->unk178[i] = 0.0f;
            self->unk180[i] = 0.0f;
            self->unk110 = -64.0f;
            self->unk114 = 0;
            self->unk118 = 0;
            self->unk11c = 1.0f;
            self->unk170 = 14.0f;
            self->unke0[i]++;
        case 2:
            for (s32 j = 0; j < frames; j++)
            {
                self->unk170 -= 1.58f;

                if (self->unk170 < 0.8f)
                {
                    self->unk170 = 0.8f;
                }

                self->unk110 += self->unk170;
            }

            self->unk180[i] += 0.085f * ticks;

            if (!(self->unk180[i] <= 1.0f))
            {
                self->unk180[i] = 1.0f;
            }

            if (!(self->unk110 < 0.0f))
            {
                self->unk170 = 0.0f;
                self->unk110 = 0.0f;
                self->unk180[i] = 1.0f;
                self->unke0[i]++;
            }

            break;
        case 3:
            if (i == 0)
            {
                self->unk178[0] += ticks;

                if (!(self->unk178[0] <= 60.0f))
                {
                    self->unk178[0] = 0.0f;
                    self->unke0[0]++;
                }
            }
            else if (get_setting(((Battle25DFE0Object*)g_battle)->unk04) == 2 && self->unke4->unk55e != 0 && self->unke4->unk55e != 4)
            {
                self->unke0[1]++;
            }

            break;
        case 4:
            self->unk180[i] -= 0.085f * ticks;

            for (s32 j = 0; j < frames; j++)
            {
                self->unk170 += 0.6f;
                self->unk110 += self->unk170;
            }

            if (self->unk180[i] <= 0.0f)
            {
                self->unk180[i] = 0.0f;
                self->unke0[i] = 0;
            }

            break;
        }
    }

    if (self->unk180[0] <= 0.0f && self->unk180[1] <= 0.0f)
    {
        self->unkbe = 0;
        return;
    }

    if (self->unke0[0] > 0 || self->unke0[1] > 0)
    {
        const FieldVec4A* owner = &self->unke4->unk60;
        const FieldVec4A* target_position = &self->unke8->unk60;
        project_point(owner_screen, *owner);
        project_point(target_screen, *target_position);

        if (!(owner_screen.x <= target_screen.x))
        {
            self->unk150 = 0;
        }
        else
        {
            self->unk150 = 1;
        }
    }

    position = self->unke8->unk60;
    position.y -= 20.0f;

    if (self->unk150 != 0)
    {
        float width = self->unke8->unk520;
        position.x -= 1.25f * width;
    }
    else
    {
        float width = self->unke8->unk520;
        position.x += 1.25f * width;
    }

    project_point(screen, position);
    screen.y -= 10.0f;
    float x = screen.x - 2048.0f;
    float y = screen.y - 2048.0f;

    if (!(x <= 320.0f) || x < -320.0f || !(y <= 232.0f) || y < -232.0f || screen.z < 0.0f)
    {
        self->unkbe = 0;
        return;
    }

    self->unk100 = screen;

    if (self->unk150 != 0)
    {
        screen.x += self->unk110;
    }
    else
    {
        screen.x -= self->unk110;
    }

    self->unkf0 = screen;
    self->unkbc[self->unkbf] = 0;
    draw_target_cursor((Battle25C070Object*)self);
    self->unkbc[self->unkbf] = 1;
    self->unkbe = 1;
}

struct Battle25E7A0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x4A];
    float unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    s32 unke4;
    s32 unke8;
    u8 unkec[0x34];
    u8 unk120[16];
    u8 unk130[16];
    u8 unk140[20];
    s32 unk154;
    s32 unk158;
    s32 unk15c;
    s32 unk160;
    s32 unk164;
    s32 unk168;
    s8 unk16c;
    s8 unk16d;
    s8 unk16e;
    s8 unk16f;
    u8 unk170[0x4];
    s32 unk174;
    s32 unk178;
    s32 unk17c;
    s32 unk180;
    s32 unk184;
    s8 unk188;
};

/** @brief Construct the cursor without a target and read from the settings whether the gauge is shown. */
BattleTargetCursor::BattleTargetCursor()
{
    u8 difficulty;
    type_id = 0x4005;
    cursor_step = 0;
    gauge_step = 0;
    unke2 = 0;
    unke3 = 0;
    color_time1 = 0;
    is_color_falling1 = 0;
    color_time2 = 4;
    is_color_falling2 = 0;
    color_time3 = 9;
    is_color_falling3 = 0;
    color_time4 = 0xD;
    is_color_falling4 = 0;
    create_screen_packets(this, 0x68);
    init_shaded_quad_tag(&unk120);
    init_flat_quad_tag(&unk130);
    init_sprite_tag(&unk140);
    unke4 = 0;
    this->target = 0;
    player_index = -1;
    gauge_blink_time = 0;
    pulse = 0;
    cursor_opacity = 0;
    unk178 = 0;
    gauge_opacity = 0;
    unk17c = 0;
    BattleData_4* settings = g_battle->settings;
    u16 checksum = settings->unka4;

    if (checksum != (lib_compute_checksum(settings->unka6, &settings->unk26, (s32)&settings->unka4 - (s32)&settings->unk26) & 0xFFFF))
    {
        difficulty = 0;
    }
    else
    {
        difficulty = settings->unk28;
    }

    if ((difficulty & 0xFF) > 2 || g_battle->unk2c_bits.is_versus != 0)
    {
        hides_gauge = 1;
    }
    else
    {
        hides_gauge = 0;
    }

    opacity = 1.0f;
}
