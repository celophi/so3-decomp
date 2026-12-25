#include "overlays/3454-00/interface/actor_marker.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"

struct Battle25F570Object4;
struct Battle25F570Object5;

struct Battle25E910Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle25E910Position
{
    float unk00;
    float unk04;
};

struct Battle25E910Object
{
    u8 unk00[0x90];
    Battle25E910Buffer* unk90[6];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x30];
    s64 unkf0;
    s64 unkf8;
    s64 unk100;
    s64 unk108;
    s64 unk110;
    s64 unk118;
    s32 unk120[4];
    u8 unk130[0x10];
    Battle25E910Position unk140;
};

struct Battle25E910Vertex
{
    u32 unk00;
    u32 unk04;
    s64 unk08;
};

struct Battle25E910Strip
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    Battle25E910Vertex unk18[4];
    s64 unk58;
};

struct Battle25E910Shadow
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

struct Battle25E910Sprite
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

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Put an alpha value into a color.
 * @param color Color with a zero alpha byte.
 * @param alpha Alpha, 0 to 255.
 * @return Color with the alpha.
 */
static inline u32 with_alpha_25E910(u32 color, float alpha)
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
static inline s64 pack_position_25E910(float x, float y)
{
    return (s64)(s32)(16.0f * x) | (s64)(s32)(16.0f * y) << 16 | (s64)0xFFF43D << 32;
}

/**
 * @brief Pack a screen position for a drawing packet.
 * @param x X position in pixels.
 * @param y Y position in pixels.
 * @return Packed position with a fixed depth.
 */
static inline s64 pack_position_25E910(float x, s32 y)
{
    return (s64)(s32)(16.0f * x) | (s64)(y << 4) << 16 | (s64)0xFFF43D << 32;
}

/**
 * @brief Pack a screen position for a drawing packet.
 * @param x X position in pixels.
 * @param y Y position in pixels.
 * @return Packed position with a fixed depth.
 */
static inline s64 pack_position_25E910(s32 x, s32 y)
{
    return (s64)(x << 4) | (s64)(y << 4) << 16 | (s64)0xFFF43D << 32;
}

/**
 * @brief Draw the marker above the head of an actor.
 * @param self Actor marker.
 */
void draw_actor_marker(Battle25E910Object* self)
{
    s32 x[4];
    s32 y[4];
    u32 colors[4];
    float alpha;
    float scale_x;
    float scale_y;
    float width;
    self->unkbc[self->unkbf] = 0;
    Battle25E910Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    func_0011F140(buffer, *(s64*)0x4ED330);
    u16 page = g_battle->status->image_address;
    u16 block = g_battle->status->palette_address;
    func_0011F020(buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    func_0011F020(buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    Battle25E910Sprite* sprite = (Battle25E910Sprite*)func_0011F860(buffer, 3);
    sprite->unk00 = self->unk110;
    sprite->unk08 = self->unk118;
    alpha = self->unkb8;
    scale_x = self->unka8;
    scale_y = self->unkac;
    sprite->unk10 = 0x256;
    set_color((u32*)((s64*)sprite + 3), (u32)(128.0f * alpha) << 24 | 0x808080);
    Battle25E910Position* position = &self->unk140;
    BattleImageRegion* image = get_image(0);
    s32 left = position->unk00 + (float)(-image->width / 2 + 2) * scale_x;
    s32 top = position->unk04 - 20.5f * scale_y;
    float* uv = (float*)((s64*)sprite + 4);
    set_uv(uv, image->uv_start);
    sprite->unk28 = pack_position_25E910(left, top);
    float* uv2 = (float*)((s64*)sprite + 6);
    set_uv(uv2, image->uv_end);
    sprite->unk38 = pack_position_25E910((float)left + (float)(u32)image->width * scale_x, (float)top + (float)(u32)image->height / 2.0f * scale_y);
    sprite++;
    func_0011F830(buffer, sprite);
    width = 33.0f;
    s32 ticks = g_battle->frame_ticks;

    if (g_battle->status->pause_flags & 0x29)
    {
        ticks = 0;
    }

    for (s32 i = 0; i < 4; i++)
    {
        x[i] = position->unk00 - width / 2.0f * scale_x;
        y[i] = position->unk04 + scale_y * (0.5f * (float)(i * 5 - 20));
        s32* timer = &self->unk120[i];
        u32* color = &colors[3 - i];
        *color = 0x80000000;
        *color |= self->unk120[i] * -104 / 18 + 0xF8;
        *color |= (self->unk120[i] * -160 / 18 + 0xD0) << 8;
        *color |= (self->unk120[i] * -168 / 18 + 0xE8) << 16;

        if (self->unk130[i] == 0)
        {
            *timer += ticks;

            if (*timer >= 18)
            {
                *timer = 18 - *timer % 18;
                self->unk130[i]++;
            }
        }
        else
        {
            *timer -= ticks;

            if (*timer <= 0)
            {
                *timer = func_00137250(*timer);
                self->unk130[i]--;
            }
        }

        width -= 11.0f;
    }

    width = 33.0f;
    Battle25E910Shadow* shadow = (Battle25E910Shadow*)func_0011F860(buffer, 6);

    for (s32 i = 0; i < 2; i++)
    {
        shadow->unk00 = self->unk100;
        shadow->unk08 = self->unk108;
        s32 spread = scale_x * (float)(i * 4 + 4);
        s32 drop = scale_y * (float)((i * 2 + 2) / 2);
        shadow->unk10 = 0x24C;
        shadow->unk18 = with_alpha_25E910(0x100C20, 64.0f * alpha);
        shadow->unk20 = pack_position_25E910(x[0] - spread, y[0] - drop);
        shadow->unk28 = pack_position_25E910((float)spread + ((float)x[0] + 33.0f * scale_x), y[0] - drop);
        shadow->unk30 = pack_position_25E910(x[3], y[3] + drop + 1);
        shadow->unk38 = pack_position_25E910(x[3], y[3] + drop + 1);
        shadow++;
    }

    func_0011F830(buffer, shadow);
    Battle25E910Strip* strip = (Battle25E910Strip*)func_0011F860(buffer, 15);

    for (s32 i = 0; i < 3; i++)
    {
        float next_width = width - 11.0f;
        strip->unk00 = self->unkf0;
        strip->unk08 = self->unkf8;
        strip->unk10 = 0x24C;
        strip->unk18[0].unk00 = scale_alpha(colors[i], alpha);
        strip->unk18[0].unk08 = pack_position_25E910(x[i], y[i]);
        strip->unk18[1].unk00 = scale_alpha(colors[i], alpha);
        strip->unk18[1].unk08 = pack_position_25E910((float)x[i] + width * scale_x, y[i]);
        strip->unk18[2].unk00 = scale_alpha(colors[i + 1], alpha);
        strip->unk18[2].unk08 = pack_position_25E910(x[i + 1], y[i + 1]);
        strip->unk18[3].unk00 = scale_alpha(colors[i + 1], alpha);
        strip->unk18[3].unk08 = pack_position_25E910((float)x[i + 1] + next_width * scale_x, y[i + 1]);
        strip->unk58 = 0;
        strip++;
        width = next_width;
    }

    func_0011F830(buffer, strip);
    self->unkbc[self->unkbf] = 1;
}
#pragma pop

struct Battle25F570Object
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x3C];
    float unk58;
    u8 unk5c[0xC];
    Battle25F570Object4* unk68;
};

struct Battle25F570Object3
{
    u8 unk00[0xB8];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x21];
    u8 unke0;
    u8 unke1;
    u8 unke2[0x6];
    Battle25F570Object5* unke8;
    u8 unkec[0x48];
    float unk134;
    float unk138;
    u8 unk13c[0x4];
    FieldVec4A unk140;
};

struct Battle25F570Object4
{
    u8 unk00[0x2];
    u8 unk02;
};

struct Battle25F570Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }
};

/** @brief Let the marker drop in above the actor, stay for 70 ticks, then rise and fade. */
void BattleActorMarker::update()
{
    Battle25F570Object3* self = (Battle25F570Object3*)this;
    float speed = ((Battle25F570Object*)g_battle)->unk58;
    s32 ticks = speed;

    if (self->unke0 == 0 || !(((Battle25F570Object*)g_battle)->unk68->unk02 & 0x29))
    {
        switch (self->unke0)
        {
        case 0:
            self->unkbe = 0;
            return;
        case 1:
            self->unk134 = -32.0f;
            self->unk138 = 10.0f;
            self->unkb8 = 0.0f;
            self->unke0++;
        case 2:
            for (s32 i = 0; i < ticks; i++)
            {
                float drop_speed = self->unk138 - 1.58f;
                self->unk138 = drop_speed;

                if (drop_speed < 0.8f)
                {
                    self->unk138 = 0.8f;
                }

                self->unk134 += self->unk138;
            }

            float opacity = self->unkb8 + 0.1f * speed;
            self->unkb8 = opacity;

            if (!(opacity <= 1.0f))
            {
                self->unkb8 = 1.0f;
            }

            if (!(self->unk134 < 0.0f))
            {
                self->unk134 = 0.0f;
                self->unkb8 = 1.0f;
                self->unke0++;
            }

            break;
        case 3:
            if (!(((Battle25F570Object*)g_battle)->unk68->unk02 & 1))
            {
                self->unke1 += ticks & 0xFF;

                if (self->unke1 > 70)
                {
                    self->unke1 = 0;
                    self->unke0++;
                }
            }

            break;
        case 4:
            self->unkb8 -= 0.1f * speed;
            self->unk134 += 1.4f * speed;

            if (self->unkb8 <= 0.0f)
            {
                self->unkb8 = 0.0f;
                self->unke0 = 0;
            }

            break;
        }
    }

    FieldVec4A* screen;
    Battle25F570Object* battle = ((Battle25F570Object*)g_battle);
    FieldVec4A position = self->unke8->unk60;
    position.y -= 5.0f + self->unke8->get_unk698();
    screen = &self->unk140;
    vu0_load_matrix((void*)(battle->unk18 + 0x120));
    vu0_start_microprogram_vf5(&position);
    vu0_wait_store_vf6(screen);
    screen->y += self->unk134;
    float x = screen->x - 2048.0f;
    float y = screen->y - 2048.0f;

    if (!(x <= 256.0f) || x < -256.0f || !(y <= 240.0f) || y < -208.0f || screen->z < 0.0f)
    {
        self->unkbe = 0;
    }
    else if (!(self->unkb8 <= 0.0f))
    {
        draw_actor_marker((Battle25E910Object*)self);
        self->unkbe = 1;
    }
    else
    {
        self->unkbe = 0;
    }
}

struct Battle25F8D0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x62];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0xC];
    u8 unkf0[16];
    u8 unk100[16];
    u8 unk110[16];
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12c;
    s8 unk130;
    s8 unk131;
    s8 unk132;
    s8 unk133;
};

/** @brief Construct the marker without an actor. */
BattleActorMarker::BattleActorMarker()
{
    type_id = 0x4004;
    step = 0;
    timer = 0;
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
    create_screen_packets(this, 50);
    init_flat_quad_tag(&strip_tag);
    init_shaded_quad_tag(&sprite_tag);
    init_sprite_tag(&image_tag);
}
