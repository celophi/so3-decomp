#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"

struct Battle3AE210Object
{
    u8 unk00[0x950];
    float unk950;
    float unk954;
    u32 unk958;
    float unk95c;
    float unk960;
    u32 unk964;
    float unk968;
};

/**
 * @brief Set the size and the colors of a ring.
 * @param self Ring to change.
 * @param outer_color Color of the outer edge.
 * @param inner_color Color of the inner edge.
 * @param outer_radius Radius of the outer edge.
 * @param inner_radius Radius of the inner edge.
 * @param height Height between the edges.
 */
void set_ring_shape(Battle3AE210Object* self, u32 outer_color, u32 inner_color, float outer_radius, float inner_radius, float height)
{
    self->unk950 = outer_radius;
    s32 outer_alpha = (outer_color >> 0x18) & 0xFF;
    self->unk958 = outer_color;
    self->unk954 = (float)(u32)outer_alpha;
    self->unk95c = inner_radius;
    s32 inner_alpha = (inner_color >> 0x18) & 0xFF;
    self->unk964 = inner_color;
    self->unk960 = (float)(u32)inner_alpha;
    self->unk968 = height;
}

struct Battle3AE2A0Object6
{
    u8 unk00[0x83C];
    u8 unk83c[232];
    s32 unk924;
    u8 unk928[0x4];
    float unk92c;
    u8 unk930[0x8];
    s32 unk938;
    s32 unk93c;
    s32 unk940;
    u8 unk944[2];
    u8 unk946;
    u8 unk947;
    u8 unk948;
    u8 unk949[0x7];
    float unk950;
    u8 unk954[0x4];
    s32 unk958;
    float unk95c;
    u8 unk960[0x4];
    s32 unk964;
    float unk968;
    u8 unk96c;
    u8 unk96d;
};
struct Battle3AE2A0Object
{
    u8 unk00[0x44];
    Battle3AE2A0Object2* unk44;
    u8 unk48[0x4];
    Battle3AE2A0Object3* unk4c;
    u8 unk50[0x4];
    Battle3AE2A0Object4* unk54;
    u8 unk58[0x4];
    Battle3AE2A0Object5* unk5c;
    u8 unk60[0x20];
    s16 unk80;
};
struct Battle3AE2A0Object8
{
    u16 unk00;
    s8 unk02;
    s8 unk03;
    u8 unk04;
    s8 unk05;
    u8 unk06;
    s8 unk07;
    float unk08;
    float unk0c;
    float unk10;
    s32 unk14;
    s8 unk18;
};
struct Battle3AE2A0Object7
{
    u8 unk00;
    s8 unk01;
    s8 unk02;
    s8 unk03;
    u8 unk04[0x3];
};
struct Battle3AE2A0Object2
{
    FieldVec4A unk00;
    u8 unk10[1];
};
struct Battle3AE2A0Object3
{
    FieldVec4A unk00;
    u8 unk10[1];
};
struct Battle3AE2A0Object4
{
    s32 unk00;
    u8 unk04[1];
};
struct Battle3AE2A0Object5
{
    s32 unk00;
    u8 unk04[1];
};

/**
 * @brief Build a ring from separate quads, one for each segment.
 * @param self Ring model to build.
 * @return One, or zero when the draw buffer or the texture slot is not available.
 */
s32 build_ring_quads(Battle3AE2A0Object6* self)
{
    s32 count;
    u8 shown_segments;
    u32 uv_start;
    u32 uv_end;
    LibDrawBuffer* buffer;
    float outer;
    void* texture;
    u32 outer_color;
    u32 inner_color;
    u32 segments;
    s32 i;
    float step;
    float angle;
    float inner;
    buffer = (LibDrawBuffer*)self->unk83c;
    shown_segments = self->unk96d;
    texture = (void*)self->unk924;
    segments = self->unk96c;

    if (shown_segments == 0xFF)
    {
        shown_segments = segments;
    }

    count = (u8)segments;
    s32 size = 0x1000;

    if (count > 8)
    {
        size += (count - 8) << 8;
    }

    if (texture != 0)
    {
        size += size >> 1;
    }

    if (func_00455EB0(buffer, 1, size, 2, 8) == 0)
    {
        return 0;
    }

    if (texture != 0 && lib_draw_buffer_add_texture(buffer, (const LibImageResource*)texture) < 0)
    {
        return 0;
    }

    lib_draw_buffer_begin(buffer, self->unk947, 1);
    LibDrawSettings settings;
    init_quad_settings(&settings);
    settings.prim |= 0x40;
    settings.blend_mode = self->unk938;
    settings.unk06 = self->unk948;
    settings.unk05 = 1;
    u8* texture_setting = &settings.unk04;

    for (s32 k = 0; k < 2; k++)
    {
        (&settings.unk19)[k] = self->unk944[k];
    }

    if (texture != 0)
    {
        settings.prim |= 0x10;
        *texture_setting = self->unk946;
    }

    lib_draw_buffer_apply_settings(buffer, &settings);
    outer = self->unk950;
    inner = self->unk95c;
    FieldVec4A inner_point;
    FieldVec4A outer_point;
    clear_vector((LibVector4*)&inner_point);
    clear_vector((LibVector4*)&outer_point);
    inner_point.x = inner;
    inner_point.w = 1.0f;
    outer_point.x = outer;
    outer_point.w = 1.0f;
    outer_point.z = self->unk968;
    FieldVec4A next_inner_point = inner_point;
    FieldVec4A next_outer_point = outer_point;
    FieldVec4A first_inner_point = inner_point;
    FieldVec4A first_outer_point = outer_point;
    outer_color = self->unk958;
    inner_color = self->unk964;
    uv_start = self->unk93c;
    uv_end = self->unk940;
    step = 6.2831855f / segments;
    angle = step;
    i = 0;

    if (i < shown_segments)
    {
        s32 last_segment = (s32)(u8)segments - 1;
        u32 outer_corner = (uv_end & 0xFFFF) | (uv_start & 0xFFFF0000);
        u32 inner_corner = (uv_start & 0xFFFF) | (uv_end & 0xFFFF0000);

        do
        {
            if (i != last_segment)
            {
                FieldVec4A sine_and_cosine;
                func_004CC2D0(angle, &sine_and_cosine);
                next_inner_point.x = inner * sine_and_cosine.z;
                next_inner_point.y = inner * sine_and_cosine.w;
                next_outer_point.x = outer * sine_and_cosine.z;
                next_outer_point.y = outer * sine_and_cosine.w;
            }
            else
            {
                next_inner_point = first_inner_point;
                next_outer_point = first_outer_point;
            }

            lib_draw_buffer_begin_primitive(buffer, 4);

            if (texture != 0)
            {
                FieldVec4A normal;
                clear_vector((LibVector4*)&normal);
                normal.w = 1.0f;
                normal.z = 1.0f;
                add_vertex(buffer, inner_point, normal, uv_end, inner_color);
                add_vertex(buffer, outer_point, normal, outer_corner, outer_color);
                add_vertex(buffer, next_inner_point, normal, inner_corner, inner_color);
                add_vertex(buffer, next_outer_point, normal, uv_start, outer_color);
            }
            else
            {
                add_vertex(buffer, inner_point, *(const FieldVec4A*)0x50CAD0, 0, inner_color);
                add_vertex(buffer, outer_point, *(const FieldVec4A*)0x50CAD0, 0, outer_color);
                add_vertex(buffer, next_inner_point, *(const FieldVec4A*)0x50CAD0, 0, inner_color);
                add_vertex(buffer, next_outer_point, *(const FieldVec4A*)0x50CAD0, 0, outer_color);
            }

            angle += step;
            inner_point = next_inner_point;
            outer_point = next_outer_point;
            i++;
        } while (i < shown_segments);
    }

    lib_draw_buffer_end(buffer, 1, self->unk92c, 0);
    return 1;
}

#include "types.h"
#include "ee.h"
#include "overlays/lib/vector.h"
#define fabsf ee_abs
#include "types.h"
#include "ee.h"
#include "overlays/lib/vector.h"
#define fabsf ee_abs
struct Battle3AE940Object7
{
    u8 unk00[0x83C];
    u8 unk83c[232];
    void* unk924;
    u8 unk928[0x4];
    float unk92c;
    u8 unk930[0x8];
    s32 unk938;
    u32 unk93c;
    u32 unk940;
    u8 unk944[2];
    u8 unk946;
    u8 unk947;
    u8 unk948;
    u8 unk949[0x7];
    float unk950;
    u8 unk954[0x4];
    u32 unk958;
    float unk95c;
    u8 unk960[0x4];
    u32 unk964;
    float unk968;
    u8 unk96c;
    u8 unk96d;
};

/**
 * @brief Build a ring as triangle strips between its outer and its inner circle.
 * @param self Ring model to build.
 * @return One, or zero when the draw buffer or the texture slot is not available.
 */
s32 build_ring_strip(Battle3AE940Object7* self)
{
    float step;
    float angle;
    float outer;
    float inner;
    float height;
    u32 outer_color;
    u32 inner_color;
    s32 vertex_count;
    s32 vertex_index;
    s32 count;
    u32 segments;
    s32 i;
    u8 shown_segments;
    s32 j;
    u8 corner;
    LibDrawBuffer* buffer;
    void* texture;
    s32 size;
    buffer = (LibDrawBuffer*)self->unk83c;
    texture = self->unk924;
    shown_segments = self->unk96d;
    segments = self->unk96c;

    if (shown_segments == 0xFF)
    {
        shown_segments = segments;
    }

    size = 0x1000;

    if ((u8)segments > 0x10)
    {
        size += ((u8)segments - 0x10) << 8;
    }

    if (texture != 0)
    {
        size += size >> 1;
    }

    if (func_00455EB0(buffer, 1, size, 2, 8) == 0)
    {
        return 0;
    }

    if (texture != 0 && lib_draw_buffer_add_texture(buffer, (LibImageResource*)texture) < 0)
    {
        return 0;
    }

    lib_draw_buffer_begin(buffer, self->unk947, 1);
    LibDrawSettings settings;
    init_quad_settings(&settings);
    settings.prim |= 0x40;
    settings.blend_mode = self->unk938;
    settings.unk06 = self->unk948;
    settings.unk05 = 1;
    u8* texture_setting = &settings.unk04;

    for (s32 k = 0; k < 2; k++)
    {
        (&settings.unk19)[k] = self->unk944[k];
    }

    if (texture != 0)
    {
        settings.prim |= 0x10;
        *texture_setting = self->unk946;
    }

    lib_draw_buffer_apply_settings(buffer, &settings);
    step = 6.2831855f / segments;
    vertex_count = shown_segments * 2 + 2;
    vertex_index = 0;
    outer_color = self->unk958;
    inner_color = self->unk964;
    outer = self->unk950;
    inner = self->unk95c;
    height = self->unk968;
    angle = 0.0f;
    u32 uv_start = self->unk93c;
    u32 uv_end = self->unk940;
    u32 texcoords[4] = {(uv_end & 0xFFFF) | (uv_start & 0xFFFF0000), uv_start, uv_end, (uv_start & 0xFFFF) | (uv_end & 0xFFFF0000)};

    while (vertex_index < vertex_count)
    {
        count = vertex_count - vertex_index;

        if (count > 0x27)
        {
            count = 0x27;
        }

        lib_draw_buffer_begin_primitive(buffer, count);

        if (texture != 0)
        {
            FieldVec4A normal;
            clear_vector((LibVector4*)&normal);
            normal.z = 1.0f;

            for (i = 0; i < count; i++, vertex_index++)
            {
                corner = vertex_index & 3;

                if (!(corner & 1))
                {
                    FieldVec4A position;
                    clear_vector((LibVector4*)&position);
                    position.w = 1.0f;

                    if (vertex_index != vertex_count - 2)
                    {
                        FieldVec4A direction;
                        func_004CC2D0(angle, &direction);
                        position.x = outer * direction.z;
                        position.y = outer * direction.w;
                    }
                    else
                    {
                        position.x = outer;
                    }

                    position.z = height;
                    add_vertex(buffer, position, normal, texcoords[corner], outer_color);
                }
                else
                {
                    FieldVec4A position;
                    clear_vector((LibVector4*)&position);
                    position.w = 1.0f;

                    if (vertex_index != vertex_count - 1)
                    {
                        FieldVec4A direction;
                        func_004CC2D0(angle, &direction);
                        position.x = inner * direction.z;
                        position.y = inner * direction.w;
                    }
                    else
                    {
                        position.x = inner;
                    }

                    angle += step;
                    add_vertex(buffer, position, normal, texcoords[corner], inner_color);
                }
            }
        }
        else
        {
            for (j = 0; j < count; j++, vertex_index++)
            {
                corner = vertex_index & 3;

                if (!(corner & 1))
                {
                    FieldVec4A position;
                    clear_vector((LibVector4*)&position);
                    position.w = 1.0f;

                    if (vertex_index != vertex_count - 2)
                    {
                        FieldVec4A direction;
                        func_004CC2D0(angle, &direction);
                        position.x = outer * direction.z;
                        position.y = outer * direction.w;
                    }
                    else
                    {
                        position.x = outer;
                    }

                    position.z = height;
                    add_vertex(buffer, position, *(const FieldVec4A*)0x50CAD0, 0, outer_color);
                }
                else
                {
                    FieldVec4A position;
                    clear_vector((LibVector4*)&position);
                    position.w = 1.0f;

                    if (vertex_index != vertex_count - 1)
                    {
                        FieldVec4A direction;
                        func_004CC2D0(angle, &direction);
                        position.x = inner * direction.z;
                        position.y = inner * direction.w;
                    }
                    else
                    {
                        position.x = inner;
                    }

                    angle += step;
                    add_vertex(buffer, position, *(const FieldVec4A*)0x50CAD0, 0, inner_color);
                }
            }
        }

        if (vertex_index < vertex_count)
        {
            angle -= step;
            vertex_index -= 2;
        }
    }

    lib_draw_buffer_end(buffer, 1, self->unk92c, 0);
    return 1;
}

struct Battle3AF040ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle3AF040Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual u8 func_slot10C();

    virtual u8 func_slot110();

    u8 unk04[0x58C];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
    u8 unk59d;
    Battle3AF040ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[306];
    u8 unk96e;
};

s32 BattleRingModel::owner_slot08()
{
    Battle3AF040Object* value = (Battle3AF040Object*)this;
    u8 result;
    value->unk59d_bits.bit1 = 1;
    value->unk59d_bits.bit0 = 1;

    if (value->unk590 == 0)
    {
        value->unk590 = 4;
    }

    if (!(((LibModelBase*)value)->set_resource((LibResourceBuffer*)value->unk83c) & 0xFF))
    {
        return 0;
    }

    if (value->unk96e != 0)
    {
        result = value->func_slot10C();
    }
    else
    {
        result = value->func_slot110();
    }

    if (!(result & 0xFF))
    {
        return 0;
    }

    return 1;
}

struct Battle3AF200Object
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0xE8];
    s32 unk924;
    u8 unk928[0x28];
    s32 unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
    s32 unk960;
    s32 unk964;
    s32 unk968;
    s8 unk96c;
    u8 unk96d;
    s8 unk96e;
};

/** @brief Construct a closed ring with 16 segments and no size. */
BattleRingModel::BattleRingModel()
{
    outer_radius = 0;
    outer_color = 0;
    outer_alpha = 0;
    inner_radius = 0;
    inner_color = 0;
    inner_alpha = 0;
    height = 0;
    texture = 0;
    segment_count = 0x10;
    shown_segment_count = 0xFF;
    uses_strip = 1;
}
