#include "overlays/3253-00/effects/light_map_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/effects/effect_global.h"

struct Battle265660Object2;
struct Battle3A3620Object;
struct Battle3A36F0Object2;
struct Battle3A36F0Object;
struct Battle3A3890Object8;

class Battle3A3620Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x68];
    u16 unk6a;
    u8 unk6c[0x7C6];
    u8 unk834;
    u8 unk835[0x11F];
    Battle3A3620Object* unk954;
};

struct Battle3A3620Object
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

/** @brief Update a light spot on the ground. It stays below its light and is drawn again every frame. */
void BattleLightMapModel::update()
{
    Battle3A3620Object2* self = (Battle3A3620Object2*)this;

    if (!(self->unk6a & 1))
    {
        u8 pause_mask = self->unk834;
        BattleStatus* status = g_battle->status;

        if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
        {
            return;
        }

        func_003949F0((Battle39B180Object2*)self);
        Battle3A3620Object* light = self->unk954;

        if (light != 0)
        {
            FieldVec4A position = light->unk20;
            battle_sample_ground_height((BattleStage*)(Battle265660Object2*)g_battle->app->stage_holder->stage, &position, (Battle265660Object3*)&position.y);
            self->func_slot20(&position);
        }

        draw_light_map((Battle3A3890Object8*)self);
    }
}

struct Battle3A36F0Object2
{
    u8 unk00[0x20];
    u8 unk20[4];
    float unk24;
    u8 unk28[0x934];
    float unk95c;
    u8 unk960[0x8];
    s32 unk968;
    float unk96c;
    u8 unk970[0x8];
    float unk978;
};

struct Battle3A36F0Object
{
    FieldVec4A unk00;
};

/**
 * @brief Place the points of the light spot in a square and lay them on the ground.
 * @param self Light spot to work on.
 * @param points Points to fill.
 */
void place_light_map_points(Battle3A36F0Object2* self, Battle3A36F0Object* points)
{
    float start = -self->unk95c;
    s32 points_per_side = self->unk968 + 1;
    float cell_size = self->unk96c;
    Battle3A36F0Object* point = points;
    FieldVec4A position;
    clear_vector((LibVector4*)&position);
    s32 row = 0;
    position.w = 1.0f;
    position.y = -(self->unk978 + self->unk24);
    position.z = start;

    while (row < points_per_side)
    {
        position.x = start;
        s32 column = 0;

        while (column < points_per_side)
        {
            point->unk00 = position;
            position.x += cell_size;
            point++;
            column++;
        }

        row++;
        position.z += cell_size;
    }

    set_points_on_ground(self->unk20, (LibVector4*)points, points_per_side * points_per_side, 1);
}

struct Battle3A3890Object
{
    u8 unk00[0x24];
    float unk24;
    u8 unk28[0x1F8];
    float unk220;
    float unk224;
    float unk228;
    float unk22c;
};

struct Battle3A3890Object8Bits797
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle3A3890Object8
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    u8 unk30[0x6F8];
    s8 unk728[107];
    u8 unk793;
    u8 unk794[0x1];
    s8 unk795;
    u8 unk796[0x1];
    union
    {
        u8 unk797;
        Battle3A3890Object8Bits797 unk797_bits;
    };
    u8 unk798[0xA4];
    u8 unk83c[256];
    u32 unk93c;
    u32 unk940;
    u8 unk944[2];
    u8 unk946;
    u8 unk947;
    u8 unk948;
    u8 unk949[0x7];
    FieldVec4A* unk950;
    Battle3A3890Object* unk954;
    float unk958;
    float unk95c;
    u32 unk960;
    s32 unk964;
    s32 unk968;
    float unk96c;
    float unk970;
    s32 unk974;
    u8 unk978[0x4];
    float unk97c;
};

/**
 * @brief Scale a colour channel, limited to a byte.
 * @param channel Channel.
 * @param scale Factor.
 * @return Scaled channel.
 */
static inline float scale_channel(u8 channel, float scale)
{
    return ee_min_tied(channel * scale, 255.0f);
}

/**
 * @brief Turn a colour channel into a scaled byte value.
 * @param source Channel from 0 to 1.
 * @param scale Factor.
 * @return Scaled channel.
 */
static inline float fade_channel(const float* source, float scale)
{
    float limit;
    float channel;
    channel = *source;
    float value = scale * (255.0f * channel);
    limit = 255.0f;

    return ee_min_tied(value, limit);
}

/**
 * @brief Pack a colour.
 * @param red Red.
 * @param green Green.
 * @param blue Blue.
 * @param alpha Alpha.
 * @return Packed colour.
 */
static inline u32 pack_color(u8 red, u8 green, u8 blue, u8 alpha)
{
    return red | (green << 8 | (alpha << 24 | blue << 16));
}

/**
 * @brief Draw the light spot into its draw buffer. It gets larger and darker the higher its light is.
 * @param self Light spot to draw.
 */
void draw_light_map(Battle3A3890Object8* self)
{
    FieldVec4A position = self->unk20;
    Battle3A3890Object* light = self->unk954;
    LibDrawBuffer* buffer = (LibDrawBuffer*)self->unk83c;
    float height;
    float radius;

    if (light != 0)
    {
        radius = position.y - light->unk24;
        radius = ee_max_tied(radius, 0.0f);
        radius *= self->unk970;
        radius = ee_min_tied(radius, 120.0f);
        height = radius;
    }
    else
    {
        height = 50.0f;
        radius = self->unk95c;
        radius *= self->unk970;
    }

    self->unk95c = radius;
    s32 segments = self->unk964;
    float size = radius + radius;
    self->unk968 = segments;
    self->unk96c = size / segments;
    FieldVec4A* points = self->unk950;
    place_light_map_points((Battle3A36F0Object2*)self, (Battle3A36F0Object*)points);
    lib_draw_buffer_begin(buffer, self->unk947, 1);
    LibDrawSettings settings;
    init_quad_settings(&settings);
    settings.prim |= 0x50;
    settings.blend_mode = self->unk974;
    settings.unk06 = self->unk948;
    settings.unk05 = 1;

    for (s32 i = 0; i < 2; i++)
    {
        (&settings.unk19)[i] = self->unk944[i];
    }

    settings.unk04 = self->unk946;
    lib_draw_buffer_apply_settings(buffer, &settings);
    u32 uv_start = self->unk93c;
    u32 uv_end = self->unk940;
    u16 step_u = ((u16)uv_end - (u16)uv_start) / segments;
    u16 step_v = ((uv_end >> 16) - (uv_start >> 16)) / segments;
    u32 color;
    float brightness;
    float scale;

    if (height >= 1.0f)
    {
        brightness = light != 0 ? light->unk22c : self->unk958;
        scale = ee_abs(brightness * self->unk97c / (0.02f * height));
    }
    else
    {
        scale = 0.0f;
        brightness = scale;
    }

    u8 red;
    u8 green;
    u8 blue;

    if (brightness > 0.0f)
    {
        if (light != 0)
        {
            float r = fade_channel(&light->unk220, scale);
            float g = fade_channel(&light->unk224, scale);
            float b = fade_channel(&light->unk228, scale);

            red = r;
            green = g;
            blue = b;
        }
        else
        {
            color = self->unk960;

            float r = scale_channel(color, scale);
            float g = scale_channel(color >> 8, scale);
            float b = scale_channel(color >> 16, scale);

            red = r;
            green = g;
            blue = b;
        }
    }
    else
    {
        red = green = blue = 0;
    }

    float alpha;

    if (light != 0)
    {
        alpha = 128.0f * scale;
    }
    else
    {
        color = self->unk960;
        alpha = (u8)(color >> 24) * scale;
    }

    color = pack_color(red, green, blue, (u8)ee_min_tied(alpha, 255.0f));
    FieldVec4A normal;
    clear_vector((LibVector4*)&normal);
    s32 vertex_count = segments * 2 + 2;
    normal.y = -1.0f;

    for (s32 row = 0; row < segments; row++)
    {
        u16 u = uv_start;
        s32 point_index;
        s32 vertex_index;
        u16 rows[2];
        rows[0] = (uv_start >> 16) + step_v * row;
        rows[1] = rows[0] + step_v;
        vertex_index = 0;
        point_index = row * (segments + 1);

        while (vertex_count - vertex_index >= 3)
        {
            s32 count = vertex_count - vertex_index;

            if (count > 0x27)
            {
                count = 0x27;
            }

            lib_draw_buffer_begin_primitive(buffer, count);

            for (s32 i = 0; i < count; i++)
            {
                add_vertex(buffer, points[point_index], normal, u + (rows[vertex_index & 1] << 16), color);
                vertex_index++;

                if (vertex_index & 1)
                {
                    point_index += segments + 1;
                }
                else
                {
                    point_index -= segments;
                    u += step_u;
                }
            }

            vertex_index -= 2;
            point_index--;
            u -= step_u;
        }
    }

    lib_draw_buffer_end(buffer, 1, 50.0f + size, 0);

    if (self->unk793 <= 3)
    {
        self->unk793++;
    }

    self->unk795 = 1;

    for (s32 i = 0; i < 32; i++)
    {
        self->unk728[i] = 0;
    }

    self->unk797_bits.bit1 = 1;
}

struct Battle3A4100ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle3A4100Object
{
    u8 unk00[0x590];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
        u8 unk59d;
        Battle3A4100ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[232];
    LibImageResource* unk924;
    u8 unk928[0x28];
    s32 unk950;
    u8 unk954[0x10];
    s32 unk964;
};

/**
 * @brief Set the draw flags and the default draw mode, and give the model its buffer.
 * @return Whether the model could be set up.
 */
s32 BattleLightMapModel::owner_slot08()
{
    Battle3A4100Object* self = (Battle3A4100Object*)this;
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    if (!(((LibModelBase*)self)->set_resource((LibResourceBuffer*)self->unk83c) & 0xFF))
    {
        return 0;
    }

    s32 value964 = self->unk964;
    void* state3 = self->unk83c;
    s32 state2 = value964 + 1;
    s32 state = state2 * state2;
    self->unk950 = func_00147180((s32) operator new[](state * 0x10 + 0x10, 98, D_3E9FE0), D_1FCD80, 0, 0x10, state);

    if (self->unk950 == 0)
    {
        return 0;
    }

    if (!(func_0046A590(state3, 2, (!self->unk924 ? 250 : 300) * (value964 * value964), 2, 8) & 0xFF))
    {
        return 0;
    }

    if (lib_draw_buffer_add_texture((LibDrawBuffer*)state3, self->unk924) < 0)
    {
        return 0;
    }

    draw_light_map((Battle3A3890Object8*)self);
    return 1;
}

/** @brief Destroy the light spot and free its points. */
BattleLightMapModel::~BattleLightMapModel()
{
    delete[] points;
    points = 0;
    FlushCache(0);
}

struct Battle3A4380Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x5D2];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0xE4];
    s32 unk920;
    s32 unk924;
    u8 unk928[0x28];
    s32 unk950;
    s32 unk954;
    float unk958;
    s32 unk95c;
    s32 unk960;
    s32 unk964;
    u8 unk968[0x8];
    float unk970;
    s32 unk974;
    float unk978;
    float unk97c;
};

/** @brief Construct a light spot of 6 by 6 cells without a light. */
BattleLightMapModel::BattleLightMapModel()
{
    type_id = 0x5005;
    brightness = 1.0f;
    half_size = 0;
    color = 0;
    spot_blend_mode = 1;
    height = 5.0f;
    size_rate = 1.0f;
    brightness_rate = 1.0f;
    segment_count = 6;
    points = 0;
    texture = 0;
    light = 0;
    entry = 0;
}
