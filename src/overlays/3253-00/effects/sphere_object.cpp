#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle39ADB0Object;
struct Battle39B340Object;
struct BattleIndexedData;
struct BattleIndexedDataBlock;

/**
 * @brief Tell which parts of the vertex data the next pass changes.
 * @return Bit 0 for the positions, bit 2 for the colors.
 */
s32 BattleSphereModelEntry::func_slot14()
{
    const u8* bytes = (const u8*)this;
    u32 flags = 0;

    if (bytes[0x38] != 0)
    {
        flags |= 1;
    }

    if (bytes[0x39] != 0)
    {
        flags |= 4;
    }

    return flags;
}

struct Battle39A370Object
{
    u8 unk00[0x10];
    float unk10;
    float unk14;
    u8 unk18[0x8];
    float unk20;
    float unk24;
    u8 unk28[0x8];
};

struct Battle39A370Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

/**
 * @brief Scale the vertices of a batch to the radius of the sphere and give them its color. Both changes are then marked as done.
 * @param output Vertices and colors to change.
 * @param index Not used.
 */
void BattleSphereModelEntry::func_slot10(LibEntryOutput* output, s32 index)
{
    BattleSphereModelEntry* self = this;
    LibEntryOutput* batch = output;
    Battle39A370Object* position = (Battle39A370Object*)batch->vectors;
    Battle39A370Object2* color = (Battle39A370Object2*)batch->colors;

    if (position == 0)
    {
        if (color != 0)
        {
            goto block_3;
        }
    }
    else
    {
    block_3:
        s32 count = batch->count;
        float radius = self->radius;
        s32 vertex_color = self->color;

        for (s32 i = 0; i < count; i += 3)
        {
            if (position != 0)
            {
                position->unk10 *= radius;
                position->unk14 *= radius;
                position->unk20 *= radius;
                position->unk24 *= radius;
                position++;
            }

            if (color != 0)
            {
                color->unk00 = vertex_color;
                color->unk04 = vertex_color;
                color->unk08 = vertex_color;
                color++;
            }
        }

        self->has_new_radius = 0;
        self->has_new_color = 0;
    }
}

class Battle39A420Object2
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

    virtual void func_slot44(FieldVec4A* first);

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

    virtual float func_slot8C();

    u8 unk04[0x3C];
    FieldVec4A unk40;
    u8 unk50[0x510];
    FieldVec4A unk560;
    u8 unk570[0x2B0];
    u8 unk820[20];
    u8 unk834;
    u8 unk835[0x11B];
    float unk950;
    float unk954;
    u8 unk958[0xB];
    u8 unk963;
};

class Battle39A420Object
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Update a sphere. While it bursts it grows and fades, and it is removed once it is transparent. */
void BattleSphereModel::update()
{
    FieldVec4A scale_vector;
    FieldVec4A color;
    Battle39A420Object2* self = (Battle39A420Object2*)this;

    if (self->unk963 != 0)
    {
        if (has_missing_bits(g_battle->status->pause_flags, self->unk834))
        {
            return;
        }

        scale_vector = self->unk40;
        color = self->unk560;
        float new_scale = scale_vector.x + self->unk954 * g_frame_ticks;
        scale_vector.x = new_scale;
        scale_vector.y = new_scale;
        scale_vector.z = new_scale;
        self->func_slot44(&scale_vector);
        float alpha = color.w - self->unk950 * g_frame_ticks;
        alpha = ee_max(alpha, 0.0f);
        color.w = alpha;
        self->unk560 = color;
        vu0_multiply_xyzw(&combined_color_factor, &base_color_factor, &color_modulation);

        if (alpha <= 0.0f)
        {
            ((Battle39A420Object*)self->unk820)->func_slot0C();
            return;
        }
    }

    func_003949F0((Battle39B180Object2*)self);
}

extern u8 D_16E340[];

s32 func_00100E10(u32 size, s32 line, const char* file);

struct Battle39A550Object11
{
    u8 unk00[0x83C];
    u8 unk83c[232];
    s32 unk924;
    u8 unk928[0x10];
    s32 unk938;
    s32 unk93c;
    s32 unk940;
    u8 unk944;
    u8 unk945;
    u8 unk946;
    u8 unk947;
    u8 unk948;
    u8 unk949[0xF];
    float unk958;
    s32 unk95c;
    u8 unk960;
    u8 unk961;
    u8 unk962;
};

/**
 * @brief Build the triangle strips of a sphere, one for each ring from pole to pole.
 * @param self Sphere to build.
 * @return One, or zero when memory or the draw buffer ran out.
 */
u8 build_sphere_strips(Battle39A550Object11* self)
{
    FieldVec4A* upper_ring;
    FieldVec4A* lower_ring;
    u32 color;
    s32 ring;
    s32 vertex_index;
    s32 column;
    s32 count;
    LibDrawBuffer* buffer;
    void* texture;
    s32 vertex_count;
    FieldVec4A* equator;
    FieldVec4A* ring_points;
    u8 ring_count;
    buffer = (LibDrawBuffer*)self->unk83c;
    u8 side_count = self->unk960;
    texture = (void*)self->unk924;
    ring_count = self->unk962;
    s32 bytes_per_cell = texture != 0 ? 300 : 250;
    s32 cell_count = side_count * ring_count;

    if (func_0046A590(buffer, 1, cell_count * bytes_per_cell, 2, 8) == 0)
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

    if (self->unk938 != 0)
    {
        settings.prim |= 0x40;
    }

    settings.blend_mode = self->unk938;
    settings.unk06 = self->unk948;
    settings.unk05 = 1;
    u8* setting_bytes = &settings.unk19;
    setting_bytes[0] = self->unk944;
    setting_bytes[1] = self->unk945;

    if (texture != 0)
    {
        settings.prim |= 0x10;
        settings.unk04 = self->unk946;
    }

    lib_draw_buffer_apply_settings(buffer, &settings);
    s32 circle_count = side_count & 0xFF;
    equator = (FieldVec4A*)func_00147180(func_00100E10(circle_count * 0x10 + 0x10, 147, D_3E9D90), D_1FCD80, 0, 0x10, circle_count);

    if (equator == 0)
    {
        return 0;
    }

    float radius = self->unk958;
    float bottom = -radius;
    float step = 6.2831855f / side_count;
    float angle = 0.0f;

    for (s32 i = 0; i < side_count; i++)
    {
        FieldVec4A direction;
        func_004E6CF0(angle, &direction);
        FieldVec4A position;
        clear_vector((LibVector4*)&position);
        position.w = 1.0f;
        position.x = radius * direction.z;
        position.z = radius * direction.w;
        equator[i] = position;
        angle += step;
    }

    s32 strip_count = (side_count * 2) & 0xFF;
    ring_points = (FieldVec4A*)func_00147180(func_00100E10(strip_count * 0x10 + 0x10, 173, D_3E9D90), D_1FCD80, 0, 0x10, strip_count);

    if (ring_points == 0)
    {
        return 0;
    }

    lower_ring = ring_points + circle_count;
    upper_ring = ring_points;
    float divisions = self->unk961;
    float ring_step = 3.1415927f / divisions;
    FieldVec4A normal;
    clear_vector((LibVector4*)&normal);
    normal.z = 1.0f;
    u32 first = self->unk93c;
    u32 last = self->unk940;
    float ring_angle = ring_step;
    u32 texcoords[4] = {(last & 0xFFFF) | (first & 0xFFFF0000), first, last, (first & 0xFFFF) | (last & 0xFFFF0000)};
    vertex_count = (strip_count & 0xFF) + 2;
    color = self->unk95c;

    for (ring = 0; ring < ring_count; ring++)
    {
        vertex_index = 0;
        column = 0;
        FieldVec4A direction;
        func_004E6CF0(ring_angle, &direction);
        float width = direction.w;
        ring_angle += ring_step;
        float height = bottom * direction.z;

        while (vertex_count - vertex_index >= 3)
        {
            count = vertex_count - vertex_index;

            if (count > 0x27)
            {
                count = 0x27;
            }

            lib_draw_buffer_begin_primitive(buffer, count);

            if (texture != 0)
            {
                for (s32 i = 0; i < count; i++)
                {
                    u8 corner = vertex_index & 3;

                    if (corner & 1)
                    {
                        FieldVec4A position = equator[column];
                        position.x *= width;
                        position.y = height;
                        position.z *= width;
                        lower_ring[column] = position;
                        column++;
                        add_vertex(buffer, position, normal, texcoords[corner], color);

                        if (column >= side_count)
                        {
                            column = 0;
                        }
                    }
                    else
                    {
                        FieldVec4A position;

                        if (ring != 0)
                        {
                            position = upper_ring[column];
                        }
                        else
                        {
                            clear_vector((LibVector4*)&position);
                            position.w = 1.0f;
                            position.y = bottom;
                        }

                        add_vertex(buffer, position, normal, texcoords[corner], color);
                    }

                    vertex_index++;
                }
            }
            else
            {
                for (s32 i = 0; i < count; i++)
                {
                    if (vertex_index & 1)
                    {
                        FieldVec4A position = equator[column];
                        position.x *= width;
                        position.y = height;
                        position.z *= width;
                        lower_ring[column] = position;
                        column++;
                        add_vertex(buffer, position, *(const FieldVec4A*)0x51DE50, 0, color);

                        if (column >= side_count)
                        {
                            column = 0;
                        }
                    }
                    else
                    {
                        FieldVec4A position;

                        if (ring != 0)
                        {
                            position = upper_ring[column];
                        }
                        else
                        {
                            clear_vector((LibVector4*)&position);
                            position.w = 1.0f;
                            position.y = bottom;
                        }

                        add_vertex(buffer, position, *(const FieldVec4A*)0x51DE50, 0, color);
                    }

                    vertex_index++;
                }
            }

            vertex_index -= 2;
            column--;

            if (column < 0)
            {
                column = side_count - 1;
            }
        }

        FieldVec4A* swapped = upper_ring;
        upper_ring = lower_ring;
        lower_ring = swapped;
    }

    if (equator != 0)
    {
        func_00100CB0((void*)((s32)equator - 0x10));
    }

    if (ring_points != 0)
    {
        func_00100CB0((void*)((s32)ring_points - 0x10));
    }

    lib_draw_buffer_end(buffer, 1, 100.0f + radius, 0);
    return 1;
}

struct Battle39ADB0Object2Bits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle39ADB0Object2
{
    u8 unk00[0x590];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
        u8 unk59d;
        Battle39ADB0Object2Bits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[228];
    Battle39ADB0Object* unk920;
};

struct Battle39ADB0Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x9];
    s8 unk19;
    u8 unk1a[0x1E];
    s8 unk38;
    s8 unk39;
};

struct Battle39ADB0ObjectInit : Battle39ADB0Object
{
    Battle39ADB0ObjectInit()
    {
        func_0047B8A0(this);
    }

    ~Battle39ADB0ObjectInit();
};

struct Battle39ADB0ObjectMade : Battle39ADB0ObjectInit
{
    Battle39ADB0ObjectMade()
    {
        unk00 = (s32)D_16BC50;
        unk00 = (s32)D_16E340;
        unk19 = 1;
        unk0f = 0x87;
        unk38 = 0;
        unk39 = 0;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
/**
 * @brief Set the draw flags and the default draw mode, and give the model its buffer.
 * @return Whether the model could be set up.
 */
s32 BattleSphereModel::owner_slot08()
{
    Battle39ADB0Object2* self = (Battle39ADB0Object2*)this;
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

    if (!(build_sphere_strips((Battle39A550Object11*)self) & 0xFF))
    {
        return 0;
    }

    Battle39ADB0Object* target2 = new (83, D_3E9D90) Battle39ADB0ObjectMade;

    self->unk920 = target2;
    Battle39ADB0Object* target = self->unk920;

    if (target == 0)
    {
        return 0;
    }

    ((LibModelEntry*)target)->attach((class LibModel*)self, g_update_list);
    return 1;
}

/** @brief Destroy the model. */
BattleSphereModel::~BattleSphereModel()
{
}

/** @brief Construct a sphere with 16 sides and no radius. */
BattleSphereModel::BattleSphereModel()
{
    type_id = 0x5009;
    radius = 0;
    color = 0;
    side_count = 0x10;
    unk961 = 6;
    is_bursting = 0;
}

struct Battle39B040Object2
{
    u8 unk00[0x924];
    s32 unk924;
    u8 unk928[0x14];
    s32 unk93c;
    s32 unk940;
    u8 unk944[0x2];
    u8 unk946;
};

struct Battle39B040Object4
{
    u8 unk00[0x4];
    s32 unk04;
};

struct Battle39B040Object
{
    s32 unk00;
    s32 unk04;
    u8 unk08[0x4];
    u8 unk0c;
};

struct Battle39B040Object3
{
    u8 unk00[0x8];
};

/**
 * @brief Use a part of the texture that the ring and sphere effects share.
 * @param self Effect that draws the texture.
 * @param region Part of the texture.
 * @param texture_setting Setting drawn with the texture, or minus one for the one stored with the part.
 */
void set_shared_texture(Battle39B040Object2* self, s16 region, s32 texture_setting)
{
    Battle39B040Object3 file;
    Battle39B040Object4 regions;
    self->unk924 = *(s32*)&((BattleData_18_e4_0*)*(s32*)&(g_battle->app->clut_changer)->unk00)->unk220;
    set_indexed_data((CachedDescriptorF2520*)&file, (BattleIndexedDataBlock*)g_battle->status->common_file);
    ((LibChunkData*)&regions)->func_00456D60((LibResourceChunkHeader*)battle_get_indexed_entry((BattleIndexedData*)&file, 3));
    Battle39B040Object* entry = (Battle39B040Object*)(regions.unk04 + region * 0x10);
    self->unk93c = entry->unk00;
    self->unk940 = entry->unk04;

    if ((s16)texture_setting >= 0)
    {
        self->unk946 = texture_setting;
        return;
    }

    self->unk946 = entry->unk0c;
}

struct Battle39B100Object
{
    u8 unk00[0x924];
    s32 unk924;
    u8 unk928[0x14];
    s32 unk93c;
    s32 unk940;
    u8 unk944[0x2];
    s8 unk946;
};

/**
 * @brief Set the texture of a ring or sphere effect.
 * @param self Effect that draws the texture.
 * @param texture Texture to draw.
 * @param first_texcoord Texture coordinate of the first corner.
 * @param last_texcoord Texture coordinate of the last corner.
 * @param texture_setting Setting drawn with the texture.
 */
void set_effect_texture(Battle39B100Object* self, s32 texture, s32 first_texcoord, s32 last_texcoord, s8 texture_setting)
{
    self->unk924 = texture;
    self->unk93c = first_texcoord;
    self->unk940 = last_texcoord;
    self->unk946 = texture_setting;
}

struct Battle39B120ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle39B120Object
{
    u8 unk00[0x590];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
        u8 unk59d;
        Battle39B120ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[1];
};

/**
 * @brief Set the draw flags and the default draw mode, and give the model its buffer.
 * @return Whether the model could be set up.
 */
s32 BattleBufferedModel::owner_slot08()
{
    Battle39B120Object* self = (Battle39B120Object*)this;
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    return ((LibModelBase*)self)->set_resource((LibResourceBuffer*)self->unk83c);
}

class Battle39B180Object2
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

    u8 unk04[0x55C];
    u8 unk560[16];
    FieldVec4A unk570;
    u8 unk580[0x2B4];
    u8 unk834;
    u8 unk835[0xF3];
    float unk928;
    u8 unk92c[0x1D];
    u8 unk949;
    u8 unk94a;
};

struct Battle39B180Object
{
    FieldVec4A unk00;
};

/** @brief Update the model and fade it out once the battle is over, unless it is told not to fade. */
void BattleBufferedModel::update()
{
    Battle39B180Object2* self = (Battle39B180Object2*)this;

    if (self->unk949 != 0)
    {
        ((LibModel*)self)->LibModel::update();
    }

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk834) && g_battle->status->phase >= 6 && self->unk94a != 0)
    {
        self->unk928 += g_frame_ticks;
        float alpha = ee_max(1.0f - 0.035714287f * self->unk928, 0.0f);
        Battle39B180Object* color = (Battle39B180Object*)self->unk560;
        FieldVec4A faded_color = color->unk00;
        faded_color.w = alpha;
        self->unk570 = faded_color;
        vu0_multiply_xyzw(&combined_color_factor, &base_color_factor, &color_modulation);
    }
}

struct Battle39B340Object
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1DC];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    float unk830;
    s8 unk834;
    s8 unk835;
    u8 unk836[0x2];
    s32 unk838;
    u8 unk83c[212];
    FieldVec4A unk910;
    s32 unk920;
    s32 unk924;
    s32 unk928;
    float unk92c;
    s32 unk930;
    s32 unk934;
    s32 unk938;
    u8 unk93c[0x8];
    s8 unk944;
    s8 unk945;
    u8 unk946[0x1];
    s8 unk947;
    s8 unk948;
    s8 unk949;
    s8 unk94a;
};

/** @brief Construct a model without entry and texture that faces up and fades at the end of the battle. */
BattleBufferedModel::BattleBufferedModel()
{
    clear_vector((LibVector4*)&facing);
    facing.w = 1.0f;
    facing.y = -1.0f;
    entry = 0;
    texture = 0;
    fade_time = 0;
    bounds_radius = 500.0f;
    elapsed_time = 0;
    time_offset = 0;
    unk938 = 2;
    unk944 = 0;
    unk945 = 0;
    unk947 = 0;
    unk948 = 0;
    unk949 = 0;
    fades_after_battle = 1;
}
