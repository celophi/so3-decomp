#include "overlays/3454-00/effects/shock_wave_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/effect_global.h"

class BattleActor;
class LibImageModel;

struct Battle395230Object2;
struct Battle396210Object;
struct Battle3968D0Actors;
struct Battle3968D0Object;
class Battle397480Object;
struct Battle3980B0Object;
class Battle398170Object2;
struct Battle398260Object3;
struct Battle398260Object4;
struct Battle398340Object4;
struct Battle398340Object5;
struct Battle3984E0Object6;
struct Battle3984E0Object7;
struct Battle3984E0Object9;
struct Battle399010Object2;
struct Battle399320Object;
struct Battle3993A0Object4;
struct Battle39A370Object;
struct Battle39A370Object2;
class Battle39B180Object2;
struct Battle3ADD30Object;
struct Battle3D2410Object2;

extern u8 D_16DE20[];
extern u8 D_16DEE4[];
extern u8 D_16DF00[];
extern u8 D_16DFC4[];
extern u8 D_16E140[];
extern u8 D_16E160[];
extern u8 D_16E224[];

// TODO: the listed objects made in this file only match with an inline depth of 6; I haven't worked out what the original did.
#pragma inline_depth(6)

class Battle397480Object;

struct WordNonzeroOwnertext_003906F0
{
    u8 unk00[0x14];
    u32 unk14;
};

struct FieldArgumentStore12
{
    u32 unk00;
    u32 unk04;
    u8 unk08;
    u8 pad09[3];
    void* unk0c;
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

s32 func_00100AC0(u32 value0, s32 value1);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

#pragma pop

// TODO: These look like compiler this-adjusting thunks written out by hand. With C++ exceptions on they get a
// stack frame instead of the original tail jump, so they only match with exceptions off.
#pragma exceptions off

#pragma exceptions reset

struct Battle395230Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x9];
    s8 unk19;
    u8 unk1a[0x16];
    Battle395230Object2* unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s8 unk40;
    s8 unk41;
    s8 unk42;
};

struct Battle395230Object2
{
    u8 unk00[0x920];
    Battle395230Object* unk920;
};

struct Battle395230ObjectInit : Battle395230Object
{
    Battle395230ObjectInit()
    {
    func_004ABA60(this);
    }

    ~Battle395230ObjectInit();
};

struct Battle395230ObjectMade : Battle395230ObjectInit
{
    Battle395230ObjectMade(Battle395230Object2* self)
    {
    unk00 = (s32)D_16BC50;
    unk00 = (s32)D_16DFE0;
    unk19 = 1;
    unk0f = 0x80;
    unk30 = self;
    unk3c = 0;
    unk38 = 0;
    unk34 = 0;
    unk40 = 0;
    unk41 = 0;
    unk42 = 1;
    }
};

/**
 * @brief Create the entry that animates the vertices of a shock wave.
 * @param self Shock wave that owns the entry.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void create_shock_wave_entry(Battle395230Object2* self)
{
    Battle395230Object* entry = new (0) Battle395230ObjectMade(self);

    self->unk920 = entry;
}

struct Battle3952C0Object6
{
    u8 unk00[0x83C];
    u8 unk83c[232];
    s32 unk924;
    u8 unk928[0x4];
    float unk92c;
    u8 unk930[0x8];
    s32 unk938;
    u32 unk93c;
    u32 unk940;
    u8 unk944;
    u8 unk945;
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

/**
 * @brief Build the ring between the outer and the inner circle as one triangle strip. The texture row moves up and down at random from segment to segment, so
 * that the ring looks jagged.
 * @param self Ring model to build.
 * @return One, or zero when the draw buffer or the texture slot is not available.
 */
s32 build_jagged_ring_strip(Battle3952C0Object6* self)
{
    u32 outer_color;
    u32 inner_color;
    void* texture;
    s32 i;
    s32 vertex_count;
    s32 vertex_index;
    u8 segments;
    s8 row_index;
    u8 shown_segments;
    bool row_rises;
    s32 slot;
    LibDrawBuffer* buffer;
    shown_segments = self->unk96d;
    buffer = (LibDrawBuffer*)self->unk83c;
    texture = (void*)self->unk924;
    segments = self->unk96c;

    if (shown_segments == 0xFF)
    {
        shown_segments = segments;
    }

    s32 size = 0x1000;

    if (segments > 0x10)
    {
        size += (segments - 0x10) << 8;
    }

    if (texture != 0)
    {
        size += size >> 1;
    }

    if (func_00455EB0(buffer, 1, size, 2, 8) == 0)
    {
        return 0;
    }

    if (texture != 0)
    {
        slot = (u8)lib_draw_buffer_add_texture(buffer, (const LibImageResource*)texture);

        if (slot < 0)
        {
            return 0;
        }
    }

    lib_draw_buffer_begin(buffer, self->unk947, 1);
    LibDrawSettings settings;
    init_quad_settings(&settings);
    settings.prim |= 0x40;
    settings.blend_mode = self->unk938;
    settings.unk06 = self->unk948;
    settings.unk05 = 1;
    u8* bytes = &settings.unk19;
    bytes[0] = self->unk944;
    bytes[1] = self->unk945;

    if (texture != 0)
    {
        settings.prim |= 0x10;
        settings.texture_index = slot;
        settings.unk04 = self->unk946;
    }

    lib_draw_buffer_apply_settings(buffer, &settings);
    float step = 6.2831855f / segments;
    u16 texture_rows[4];
    vertex_count = shown_segments * 2 + 2;
    vertex_index = 0;
    outer_color = self->unk958;
    row_index = 0;
    float angle = 0.0f;
    float outer_radius = self->unk950;
    float inner_radius = self->unk95c;
    float height = self->unk968;
    inner_color = self->unk964;
    texture_rows[0] = self->unk93c >> 16;
    u32 last_texcoord = self->unk940;
    texture_rows[3] = last_texcoord >> 16;
    s32 outer_texcoord = last_texcoord & 0xFFFF;
    texture_rows[1] = texture_rows[0] + (texture_rows[3] - texture_rows[0]) / 3;
    row_rises = true;
    texture_rows[2] = texture_rows[1] + (texture_rows[1] - texture_rows[0]);
    s32 inner_texcoord = (u16)self->unk93c;

    FieldVec4A normal;
    clear_vector((LibVector4*)&normal);
    normal.w = 1.0f;
    normal.z = 1.0f;

    while (vertex_count - vertex_index >= 3)
    {
        s32 count = vertex_count - vertex_index;

        if (count > 0x27)
        {
            count = 0x27;
        }

        lib_draw_buffer_begin_primitive(buffer, count);

        for (i = 0; i < count; i++)
        {
            if (!(vertex_index & 1))
            {
                FieldVec4A position;
                clear_vector((LibVector4*)&position);
                position.w = 1.0f;

                if (vertex_index != vertex_count - 2)
                {
                    FieldVec4A direction;
                    func_004CC2D0(angle, &direction);
                    position.x = outer_radius * direction.z;
                    position.y = outer_radius * direction.w;
                }
                else
                {
                    position.x = outer_radius;
                }

                position.z = height;

                if (texture != 0)
                {
                    add_vertex(buffer, position, normal, (u16)outer_texcoord + (texture_rows[row_index] << 16), outer_color);
                }
                else
                {
                    add_vertex(buffer, position, *(const FieldVec4A*)0x50CAD0, 0, outer_color);
                }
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
                    position.x = inner_radius * direction.z;
                    position.y = inner_radius * direction.w;
                }
                else
                {
                    position.x = inner_radius;
                }

                if (texture != 0)
                {
                    add_vertex(buffer, position, normal, (u16)inner_texcoord + (texture_rows[row_index] << 16), inner_color);
                }
                else
                {
                    add_vertex(buffer, position, *(const FieldVec4A*)0x50CAD0, 0, inner_color);
                }
            }

            vertex_index++;

            if (!(vertex_index & 1))
            {
                angle += step;
                s32 random_value = ((s32)battle_random() & 0xC0) >> 6;
                s32 turns_back;

                if (random_value < 3)
                {
                    if (row_rises)
                    {
                        turns_back = 0;
                    }
                    else
                    {
                        turns_back = 1;
                    }
                }
                else if (row_rises)
                {
                    turns_back = 1;
                }
                else
                {
                    turns_back = 0;
                }

                if (turns_back == 0)
                {
                    if (row_index < 3)
                    {
                        row_rises = true;
                        row_index++;
                    }
                    else
                    {
                        row_rises = false;
                        row_index--;
                    }
                }
                else if (row_index > 0)
                {
                    row_rises = false;
                    row_index--;
                }
                else
                {
                    row_rises = true;
                    row_index++;
                }
            }
        }

        vertex_index -= 2;
        angle -= step;
    }

    lib_draw_buffer_end(buffer, 1, self->unk92c, 0);
    return 1;
}

struct Battle395A40Layer
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    u8 unk30[0x8];
    float unk38;
    u8 unk3c[0x4];
};

struct Battle395A40Batch
{
    s32 unk00;
    FieldVec4A* unk04;
    u8 unk08[0x4];
    s32* unk0c;
    u32* unk10;
};

class Battle395A40Effect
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

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual s32 func_slot114(s32 value0);

    u8 unk04[0x1C];
    u8 unk20[2352];
    float unk950;
    u8 unk954[0x8];
    float unk95c;
    u8 unk960[0xD];
    u8 unk96d;
    u8 unk96e;
    u8 unk96f[0x1];
    Battle395A40Layer unk970;
    Battle395A40Layer unk9b0;
    u8 unk9f0[0xC7];
    u8 unkab7;
};

struct Battle395A40Painter
{
    u8 unk00[0x30];
    Battle395A40Effect* unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    u8 unk40;
    u8 unk41;
    u8 unk42;
};

/**
 * @brief Get a layer's alpha, kept between 0 and 255.
 * @param layer The layer.
 * @return Its alpha.
 */
static inline float layer_alpha(const Battle395A40Layer& layer)
{
    float alpha = layer.unk38;
    alpha = ee_max(alpha, 0.0f);
    alpha = ee_min(alpha, 255.0f);
    return alpha;
}

/**
 * @brief Pack a color into one word.
 * @param red Red.
 * @param green Green.
 * @param blue Blue.
 * @param alpha Alpha.
 * @return The packed color.
 */
static inline u32 pack_color(s32 red, s32 green, s32 blue, s32 alpha)
{
    return (red & 0xFF) | ((green & 0xFF) << 8 | (alpha << 24 | (blue & 0xFF) << 16));
}

/**
 * @brief Get one of the two layers of an effect.
 * @param effect The effect.
 * @param index Number of the layer.
 * @return The layer.
 */
static inline const Battle395A40Layer* get_layer(const Battle395A40Effect* effect, s32 index)
{
    return index == 0 ? &effect->unk9b0 : &effect->unk970;
}

/**
 * @brief Swap a vector's y and z.
 * @param point Vector to change.
 */
static inline void swap_yz(FieldVec4A* point)
{
    float y = point->y;
    point->y = point->z;
    point->z = y;
}

/**
 * @brief Move the vertices of a batch to the current size of the two circles and give them the current alpha. A ring that is not closed fades out along its
 * segments, and a ring on the ground takes its height from the ground grid.
 * @param self Entry of the shock wave. It keeps the vertex position between batches.
 * @param output Vertices, colors and texture coordinates to change.
 */
void update_shock_wave_vertices(Battle395A40Painter* self, Battle395A40Batch* output)
{
    u8 layer_alphas[2];
    float scales[2];
    Battle395A40Layer* layers[2];
    float layer_opacities[2];
    FieldVec4A* vertex = output->unk04;
    s32 vertex_count = output->unk00;
    u32* vertex_color = output->unk10;
    s32* texcoord = output->unk0c;
    Battle395A40Effect* wave = self->unk30;
    u8 has_no_tint = self->unk34 == 0 && self->unk38 == 0 && self->unk3c == 0;
    u8 shown_segments = wave->unk96d;
    scales[0] = 1.0f / wave->unk95c;
    scales[1] = 1.0f / wave->unk950;
    layers[1] = &wave->unk970;
    layers[0] = &wave->unk9b0;
    u8 side = self->unk42;
    u8 follows_ground = wave->unkab7;
    u8 uses_strip = wave->unk96e;

    if (shown_segments == 0xFF)
    {
        if (vertex_color != 0)
        {
            layer_alphas[0] = layer_alpha(*get_layer(wave, 0));
            layer_alphas[1] = layer_alpha(*get_layer(wave, 1));
        }

        for (s32 i = 0; i < vertex_count; i++)
        {
            if (vertex != 0)
            {
                vu0_scale_xy_and_move(vertex, scales[side], &layers[side]->unk20);

                if (follows_ground)
                {
                    swap_yz(vertex);
                }

                vertex++;
            }

            if (vertex_color != 0)
            {
                if (has_no_tint)
                {
                    *vertex_color = layer_alphas[side] << 24 | (*vertex_color & 0xFFFFFF);
                }
                else
                {
                    s32 red = clamp((*vertex_color & 0xFF) + self->unk34, 0, 255);
                    s32 green = clamp(((*vertex_color >> 8) & 0xFF) + self->unk38, 0, 255);
                    s32 blue = clamp(((*vertex_color >> 16) & 0xFF) + self->unk3c, 0, 255);
                    *vertex_color = pack_color(red, green, blue, layer_alphas[side]);
                }

                vertex_color++;
            }

            if (texcoord != 0)
            {
                *texcoord = wave->func_slot114(self->unk41);
                texcoord++;
            }

            side ^= 1;

            if (uses_strip == 0)
            {
                self->unk41++;
                wrap_index(self->unk41, 4);
            }
        }

        if (follows_ground)
        {
            vertex = output->unk04;

            if (vertex != 0)
            {
                set_points_on_ground(wave->unk20, (LibVector4*)vertex, vertex_count, 2);

                for (s32 i = 0; i < vertex_count; i++, vertex++)
                {
                    swap_yz(vertex);
                }
            }
        }
    }
    else
    {
        u8 segment = self->unk40;
        float step;

        if (vertex_color != 0)
        {
            layer_opacities[0] = layer_alpha(*get_layer(wave, 0));
            layer_opacities[1] = layer_alpha(*get_layer(wave, 1));
            step = 1.0f / (float)shown_segments;
        }

        for (s32 i = 0; i < vertex_count; i++)
        {
            if (vertex != 0)
            {
                float scale = scales[side];
                vu0_scale_xy_and_move(vertex, scale, &layers[side]->unk20);
                vertex++;
            }

            if (vertex_color != 0)
            {
                u8 level = (u32)((1.0f - step * (float)segment) * layer_opacities[side]);

                if (has_no_tint)
                {
                    *vertex_color = level << 24 | (*vertex_color & 0xFFFFFF);
                }
                else
                {
                    s32 red = clamp((*vertex_color & 0xFF) + self->unk34, 0, 255);
                    s32 green = clamp(((*vertex_color >> 8) & 0xFF) + self->unk38, 0, 255);
                    s32 blue = clamp(((*vertex_color >> 16) & 0xFF) + self->unk3c, 0, 255);
                    *vertex_color = pack_color(red, green, blue, level);
                }

                vertex_color++;
            }

            if (texcoord != 0)
            {
                *texcoord = wave->func_slot114(self->unk41);
                texcoord++;
            }

            side ^= 1;

            if (uses_strip)
            {
                if (side)
                {
                    segment++;

                    if (segment > shown_segments)
                    {
                        segment = 0;
                    }
                }
            }
            else
            {
                self->unk41++;

                if (self->unk41 == 2)
                {
                    segment++;
                }
                else if (self->unk41 >= 4)
                {
                    self->unk41 = 0;

                    if (segment >= shown_segments)
                    {
                        segment = 0;
                    }
                }
            }
        }

        self->unk40 = segment;
    }

    self->unk42 = side;
}

struct Battle396210Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x9];
    s8 unk19;
    u8 unk1a[0x16];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s8 unk40;
    s8 unk41;
    s8 unk42;
};

/**
 * @brief Construct a shock wave entry without tint.
 * @param self Entry to construct.
 * @param owner Shock wave that owns the entry.
 * @return The entry.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00396210(Battle396210Object* self, void* owner)
{
    func_004ABA60(self);
    self->unk00 = (s32)D_16BC50;
    self->unk00 = (s32)D_16DFE0;
    self->unk19 = 1;
    self->unk0f = 0x80;
    self->unk30 = (s32)owner;
    self->unk3c = 0;
    self->unk38 = 0;
    self->unk34 = 0;
    self->unk40 = 0;
    self->unk41 = 0;
    self->unk42 = 1;
    return self;
}

struct Battle396290Object
{
    u8 unk00[0x82C];
    float unk82c;

    float get_unk82c() const
    {
    return unk82c;
    }

    float unk830;
    u8 unk834[0x11C];
    float unk950;
};

/**
 * @brief Set the end time of a spinning ring from its duration in seconds.
 * @param model Ring model to work on.
 * @return Radius of a sphere around the ring.
 */
float set_ring_end_time(void* model)
{
    Battle396290Object* self = (Battle396290Object*)model;
    self->unk830 = 60.0f * self->get_unk82c();
    return self->unk950 + self->unk950;
}

struct Battle3962C0Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle3962C0Object3
{
    u8 unk00[0x828];
    s32 unk828;
    float unk82c;
    float unk830;
    u8 unk834[0x11C];
    float unk950;
    float unk954;
    u8 unk958[0x4];
    float unk95c;
    float unk960;
    u8 unk964[0x4];
    float unk968;
    u8 unk96c[0x4];
    Battle3962C0Object unk970;
    Battle3962C0Object unk9b0;
};

/**
 * @brief Set the extent of a round shape.
 * @param out Receives the extent.
 * @param radius Radius.
 * @param height Height.
 */
static inline void set_extent(FieldVec4A* out, float radius, float height)
{
    out->x = radius;
    out->y = radius;
    out->z = height;
}

/**
 * @brief Get the squared reach of a box: its longer side with its height.
 * @param vector Extent of the box.
 * @return The squared length.
 */
static inline float get_square(const FieldVec4A& vector)
{
    float side = ee_max(ee_abs(vector.x), ee_abs(vector.y));
    side *= side;
    side += vector.z * vector.z;
    return side;
}

/**
 * @brief Work out when the shock wave ends and how large it is by then. It ends after a time, at a size, or once both circles are transparent.
 * @param self Shock wave to work on.
 * @return Radius of a sphere around the shock wave at its end.
 */
float calculate_shock_wave_end(Battle3962C0Object3* self)
{
    FieldVec4A outer_extent;
    FieldVec4A inner_extent;
    const Battle3962C0Object* outer = &self->unk970;
    set_extent(&outer_extent, self->unk950, self->unk968);
    set_extent(&inner_extent, self->unk95c, 0.0f);
    const Battle3962C0Object* inner = &self->unk9b0;

    s32 end_mode = self->unk828;
    float limit = self->unk82c;

    switch (end_mode)
    {
    case 1:
        vu0_load_timed_rigid_steps(limit, limit * limit, &outer_extent, &outer->unk00, &outer->unk10, &inner_extent, &inner->unk00, &inner->unk10);
        vu0_battle_step40();
        self->unk830 = 60.0f * limit;
        vu0_store_vf1_and_vf4(&outer_extent, &inner_extent);
        break;
    case 2:
    {
        float ticks = 0.0f;
        vu0_load_rigid_step_motions(&outer->unk00, &outer->unk10, &inner->unk00, &inner->unk10);

        while (1)
        {
            float time = 0.016666668f * ticks;
            vu0_set_vf7_vf8(time, time * time);
            vu0_battle_step41();
            vu0_store_vf1_and_vf4(&outer_extent, &inner_extent);

            if (!(outer_extent.x < limit) || !(outer_extent.y < limit) || !(outer_extent.z < limit) || !(inner_extent.x < limit) || !(inner_extent.y < limit) ||
                !(inner_extent.z < limit))
            {
                break;
            }

            ticks += 1.0f;
        }

        self->unk830 = ticks;
        break;
    }
    case 0:
    {
        float ticks = 0.0f;
        vu0_load_rigid_steps(&outer_extent, &outer->unk00, &outer->unk10, &inner_extent, &inner->unk00, &inner->unk10);
        float outer_alpha = (float)(u32)self->unk954;
        float inner_alpha = (float)(u32)self->unk960;
        float outer_alpha_now;
        float inner_alpha_now;

        do
        {
            float time = 0.016666668f * ticks;
            float time_squared = time * time;
            vu0_set_vf7_vf8(time, time_squared);
            outer_alpha_now = outer_alpha + outer->unk30 * time + outer->unk34 * time_squared;
            inner_alpha_now = inner_alpha + inner->unk30 * time + inner->unk34 * time_squared;
            vu0_battle_step40();
            ticks += 1.0f;
        } while (!(outer_alpha_now <= limit && inner_alpha_now <= limit));

        self->unk830 = ticks;
        vu0_store_vf1_and_vf4(&outer_extent, &inner_extent);
        break;
    }
    }

    float radius = ee_sqrt(ee_max(get_square(outer_extent), get_square(inner_extent)));
    radius += 50.0f;
    return radius;
}

class Battle3966A0Object4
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

    virtual float func_slot8C();

    u8 unk04[0x55C];
    FieldVec4A unk560;
    u8 unk570[0x2BC];
    float unk82c;
    u8 unk830[0x100];
    float unk930;
    u8 unk934[0x1C];
    float unk950;
    float unk954;
    u8 unk958[0x4];
    float unk95c;
    float unk960;
    u8 unk964[0xC];
    u8 unk970[32];
    float unk990;
    float unk994;
    u8 unk998[0x18];
    u8 unk9b0[32];
    float unk9d0;
    float unk9d4;
    u8 unk9d8[0xDD];
    u8 unkab5;
    u8 unkab6[0xA];
    float unkac0;
    float unkac4;
    u8 unkac8;
};

struct Battle3966A0Object
{
    float unk00;
};

struct Battle3966A0Object2
{
    u8 unk00[0x38];
    float unk38;
};

struct Battle3966A0Object3
{
    u8 unk00[0x38];
    float unk38;
};

/**
 * @brief Advance a magic start ring. It fades in from black, and past its end time it grows and becomes transparent before it is marked as finished.
 * @param self Ring to advance.
 */
void advance_magic_start_ring(Battle3966A0Object4* self)
{
    float scale;
    float scale2;
    float scale3;
    float scale4;
    advance_shock_wave((Battle3968D0Object*)self);

    if (self->unkac8 != 0)
    {
        float limit = 1.0f;
        float rate = self->unkac0;
        float brightness = self->unk930 * rate;
        brightness = ee_min(brightness, limit);
        scale4 = brightness;
        scale3 = brightness;
        scale2 = brightness;
        scale = brightness;
        self->unk560 = scale4;
        self->func_slot8C();

        if (!(brightness < 1.0f))
        {
            self->unkac8 = 0;
        }
    }
    else if (self->unkab5 != 0)
    {
        Battle3966A0Object* clock = (Battle3966A0Object*)&self->unk930;
        float elapsed_time = clock->unk00;
        float outer_radius = self->unk950;
        float end_limit = self->unk82c;
        float rate = self->unkac4;
        float time_past_end = self->unk930 - 60.0f * end_limit;
        float end_share = time_past_end * rate;
        float outer_growth = end_share * outer_radius;
        self->unk990 += outer_growth;
        self->unk994 += outer_growth;
        float outer_alpha = self->unk954;
        Battle3966A0Object2* outer = (Battle3966A0Object2*)self->unk970;
        outer->unk38 -= end_share * (float)(u32)outer_alpha;
        float inner_radius = self->unk95c;
        float inner_growth = end_share * (0.5f * inner_radius);
        self->unk9d0 += inner_growth;
        self->unk9d4 += inner_growth;
        float inner_alpha = self->unk960;
        Battle3966A0Object3* inner = (Battle3966A0Object3*)self->unk9b0;
        inner->unk38 -= end_share * (float)(u32)inner_alpha;

        if (end_share < 1.0f)
        {
            self->unkab5 = 0;
        }
    }
}

struct Battle3968D0Actor
{
    u8 unk00[0x10];
    Battle3968D0Actors* unk10;
    u8 unk14[0x280];
    u8 unk294[0x4];
};

struct Battle3968D0Actors
{
    u8 unk00[0x78];
    Battle3968D0Actor* unk78[11];
};

struct Battle3968D0Curve
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x4];
};

struct Battle3968D0Hit
{
    Battle3968D0Actor* unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
    s32 unk10;
    s32 unk14;
    float unk18;
    float unk1c;
};

struct Battle3968D0Offset
{
    u8 unk00[0x34];
    s32 unk34;
    s32 unk38;
    s32 unk3c;
};

struct Battle3968D0Object
{
    u8 unk00[0x828];
    s32 unk828;
    float unk82c;
    float unk830;
    u8 unk834[0xEC];
    Battle3968D0Offset* unk920;
    u8 unk924[0xC];
    float unk930;
    u8 unk934[0x20];
    float unk954;
    u8 unk958[0x8];
    float unk960;
    u8 unk964[0xC];
    Battle3968D0Curve unk970;
    Battle3968D0Curve unk9b0;
    u8 unk9f0[0x20];
    u8 unka10[0x40];
    u8 unka50[0x40];
    Battle3968D0Hit unka90;
    s32 unkab0;
    u8 unkab4;
    u8 unkab5;
    u8 unkab6[0x2];
    u8 unkab8;
};

struct Battle3968D0Bounds
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
};

/**
 * @brief Copy a vector by way of a second copy.
 * @param out Receives the vector.
 * @param source Vector to copy.
 */
static inline void set_vector(FieldVec4A* out, const FieldVec4A* source)
{
    FieldVec4A copy;
    copy_quadword_to_both((unsigned __int128*)&copy, (unsigned __int128*)out, (const unsigned __int128*)source);
}

/**
 * @brief Set the first three components of a vector.
 * @param out Vector to set.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
static inline void set_xyz(FieldVec4A* out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

/**
 * @brief Advance both circles of a shock wave, flicker its tint, and hit every standing actor of the other side that touches it. The hit test runs at a fixed
 * interval while the battle is going on.
 * @param self Shock wave to advance.
 */
void advance_shock_wave(Battle3968D0Object* self)
{
    float elapsed_time = self->unk930 + D_1B6688;
    Battle3968D0Curve* outer = &self->unk970;
    float seconds = 0.016666668f * elapsed_time;
    float seconds_squared = seconds * seconds;
    vu0_load_motion_vf1_vf2(&outer->unk00, &outer->unk10, seconds, seconds_squared);
    vu0_mulax_xyz_acc_vf1_vf3x_maddx_xyz_vf1_vf2_vf4x();
    u32 outer_alpha = self->unk954;
    float outer_alpha_change = outer->unk30 * seconds + outer->unk34 * seconds_squared;
    outer->unk38 = outer_alpha_change + outer_alpha;
    vu0_store_vf1(&outer->unk20);
    Battle3968D0Curve* inner = &self->unk9b0;
    vu0_load_grid_frame_vectors(&inner->unk00, &inner->unk10);
    vu0_mulax_xyz_acc_vf1_vf3x_maddx_xyz_vf1_vf2_vf4x();
    u32 inner_alpha = self->unk960;
    float inner_alpha_change = inner->unk30 * seconds + inner->unk34 * seconds_squared;
    inner->unk38 = inner_alpha_change + inner_alpha;
    vu0_store_vf1(&inner->unk20);

    if (!(self->unk830 < 0.0f))
    {
        if (!(elapsed_time < self->unk830))
        {
            self->unkab5 = 1;
        }
    }
    else
    {
        float end_limit = self->unk82c;

        switch (self->unk828)
        {
        case 1:
            if (!(elapsed_time < 60.0f * end_limit))
            {
                self->unkab5 = 1;
            }

            break;
        case 2:
            if (!(outer->unk20.x < end_limit) || !(outer->unk20.y < end_limit) || !(outer->unk20.z < end_limit) || !(inner->unk20.x < end_limit) ||
                !(inner->unk20.y < end_limit) || !(inner->unk20.z < end_limit))
            {
                self->unkab5 = 1;
            }

            break;
        case 0:
            if (outer->unk38 <= end_limit && inner->unk38 <= end_limit)
            {
                self->unkab5 = 1;
            }

            break;
        default:
            self->unkab5 = 1;
            break;
        }
    }

    if (self->unkab4 != 0)
    {
        s32 tint_range = self->unkab0;
        Battle3968D0Offset* entry = self->unk920;
        s32 half_range = tint_range >> 1;
        s32 red = half_range - (s32)(tint_range * battle_random_fraction());
        s32 green = half_range - (s32)(tint_range * battle_random_fraction());
        s32 blue = half_range - (s32)(tint_range * battle_random_fraction());
        entry->unk34 = red;
        entry->unk38 = green;
        entry->unk3c = blue;
    }

    if (self->unkab8 != 0 && g_battle->status->phase < 5)
    {
        Battle3968D0Hit* hit_data = &self->unka90;
        self->unka90.unk1c += D_1B6688;

        if (!(self->unka90.unk1c < self->unka90.unk0c))
        {
            self->unka90.unk1c -= hit_data->unk0c;
            Battle3968D0Bounds bounds;
            FieldVec4A corner;
            corner.x = 1.0f;
            corner.y = 0.0f;
            corner.z = 1.0f;
            corner.w = 1.0f;
            vu0_load_vf1(&corner);
            corner.x = -1.0f;
            vu0_load_vf3(&corner);
            corner.x = 0.0f;
            corner.y = 1.0f;
            vu0_load_vf2(&corner);
            corner.y = -1.0f;
            vu0_load_vf4(&corner);
            FieldVec4A points[8];
            FieldVec4A* point = points;
            FieldVec4A extent;
            extent = outer->unk20;
            set_xyz(point, extent.x, 0.0f, extent.z);
            point++;
            set_xyz(point, 0.0f, extent.y, extent.z);
            point++;
            set_xyz(point, -extent.x, 0.0f, extent.z);
            point++;
            set_xyz(point, 0.0f, -extent.y, extent.z);
            point++;
            extent = inner->unk20;
            set_xyz(point, extent.x, 0.0f, extent.z);
            point++;
            set_xyz(point, 0.0f, extent.y, extent.z);
            point++;
            set_xyz(point, -extent.x, 0.0f, extent.z);
            point++;
            set_xyz(point, 0.0f, -extent.y, extent.z);
            FieldVec4A min;
            clear_vector((LibVector4*)&min);
            min.w = 1.0f;
            FieldVec4A max;
            clear_vector((LibVector4*)&max);
            max.w = 1.0f;
            point = points;

            for (s32 i = 0; i < 8; i++)
            {
                float min_x = min.x;
                min.x = ee_min(min_x, point->x);
                float min_y = min.y;
                min.y = ee_min(min_y, point->y);
                float min_z = min.z;
                min.z = ee_min(min_z, point->z);
                float max_x = max.x;
                max.x = ee_max(max_x, point->x);
                float max_y = max.y;
                max.y = ee_max(max_y, point->y);
                float max_z = max.z;
                max.z = ee_max(max_z, point->z);
                point++;
            }

            min.z -= 10.0f;
            max.z += 10.0f;
            set_vector(&bounds.unk00, &min);
            set_vector(&bounds.unk10, &max);
            get_box_center_and_radius(&bounds, &bounds.unk20);
            get_box_half_extent(&bounds, &bounds.unk30);
            g_shape_test_mask = true;
            g_second_shape_test_mask = true;
            Battle3968D0Actors* actors = hit_data->unk00->unk10;
            u8 other_side = battle_get_side((BattleActor*)hit_data->unk00, hit_data->unk00) == 0 ? 1 : 0;

            for (s32 i = 0; i < 11; i++)
            {
                Battle3968D0Actor* actor = actors->unk78[i];

                if (actor != 0 && other_side == battle_get_side((BattleActor*)actor, hit_data->unk00) && !battle_actor_is_down((BattleActor*)actor) &&
                    !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    if (func_0045DA90(actor->unk294, &bounds, self->unka10, self->unka50, self->unka90.unk18) & 0xFF)
                    {
                        FieldVec4A hits[2];
                        s32 hit_count = func_0045DCC0(hits);
                        const FieldVec4A* center = &bounds.unk20;
                        FieldVec4A position = *center;
                        s32 nearest_hit = find_nearest_point(&position, hits, hit_count, (s32)0);

                        if (hit_data->unk04 >= 0)
                        {
                            battle_apply_attack_hit(hit_data->unk00, actor, &hits[nearest_hit], hit_data->unk04, hit_data->unk08, &position, 0x100, 0, 0);
                        }
                        else
                        {
                            apply_item_hit((Battle295C00Object2*)hit_data->unk00, (BattleActor*)actor, hit_data->unk08, hit_data->unk10, hit_data->unk14,
                                           &position, &hits[nearest_hit]);
                        }
                    }
                }
            }
        }
    }

    self->unk930 = elapsed_time;
}

/**
 * @brief Get half the size of a box.
 * @param self Box with its two corners.
 * @param out Receives the half extent.
 */
void get_box_half_extent(Battle3968D0Bounds* self, FieldVec4A* out)
{
    out->x = 0.5f * (self->unk10.x - self->unk00.x);
    out->y = 0.5f * (self->unk10.y - self->unk00.y);
    out->z = 0.5f * (self->unk10.z - self->unk00.z);
    out->w = 1.0f;
}

/**
 * @brief Get the center of a box and the radius of the sphere around it.
 * @param self Box with its two corners.
 * @param out Receives the center, with the radius as its last component.
 */
void get_box_center_and_radius(Battle3968D0Bounds* self, FieldVec4A* out)
{
    FieldVec4A half;
    half.x = 0.5f;
    out->x = 0.5f * (self->unk00.x + self->unk10.x);
    out->y = 0.5f * (self->unk00.y + self->unk10.y);
    out->z = 0.5f * (self->unk00.z + self->unk10.z);
    vu0_bounds_sphere(out, self, &self->unk10.x, &half);
}

/**
 * @brief Store one vector in two places.
 * @param first First place that receives the vector.
 * @param second Second place that receives the vector.
 * @param source Vector to copy.
 */
void copy_quadword_to_both(unsigned __int128* first, unsigned __int128* second, const unsigned __int128* source)
{
    unsigned __int128 value = *source;
    *second = value;
    *first = value;
}

class Battle3972A0Object3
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

    virtual void func_slot2C(void* value0);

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

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot114();

    virtual void func_slot118();

    virtual void func_slot11C();

    u8 unk04[0x2C];
    u8 unk30[58];
    u16 unk6a;
    u8 unk6c[0x7B4];
    u8 unk820[20];
    u8 unk834;
    u8 unk835[0xDB];
    u8 unk910[16];
    s32 unk920;
    u8 unk924[0xC];
    float unk930;
    float unk934;
    u8 unk938[0x11];
    u8 unk949;
    u8 unk94a[0xA6];
    u8 unk9f0[16];
    u8 unka00[16];
    u8 unka10[64];
    u8 unka50[88];
    float unkaa8;
    u8 unkaac[0x9];
    u8 unkab5;
    u8 unkab6;
    u8 unkab7[0x1];
    u8 unkab8;
};

class Battle3972A0Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Update a shock wave: fade it at the end of the battle, advance and spin it, and remove it once it is finished.
 */
void BattleShockWaveModel::update()
{
    Battle3972A0Object3* self = (Battle3972A0Object3*)this;
    FieldVec4A start_angles;
    FieldVec4A angles;

    if (!(self->unk6a & 1))
    {
        if (!has_missing_bits(g_battle->status->pause_flags, self->unk834) && (func_0039B180((Battle39B180Object2*)self), self->unk920 != 0))
        {
            if (self->unkab5 == 0)
            {
                self->func_slot11C();

                if (self->unkab6 != 0)
                {
                    if (self->unk949 != 0)
                    {
                        const LibVector4* rotation = (const LibVector4*)self->unk30;
                        ((LibVector4*)&start_angles)->func_004CDA40(rotation);
                        vu0_load_vf1(&start_angles);
                    }
                    else
                    {
                        vu0_load_vf1(self->unk910);
                    }

                    float time_offset = self->unk934;
                    float elapsed_time = self->unk930;
                    float seconds = 0.016666668f * (D_1B6688 + (elapsed_time + time_offset));
                    vu0_load_scaled_pair(self->unk9f0, self->unka00, seconds, seconds * seconds);
                    vu0_mulaw_xyz_acc_vf1_one_maddax_xyz_acc_vf2_vf4x_maddx_xyz_vf1_vf3_vf5x();
                    vu0_store_grid_frame_vector(&angles);

                    if (angles.z < 0.0f)
                    {
                        angles.z += 6.2831855f;
                    }
                    else if (!(angles.z <= 6.2831855f))
                    {
                        angles.z -= 6.2831855f;
                    }

                    self->func_slot2C(&angles);

                    if (self->unkab8 != 0)
                    {
                        self->unkaa8 = func_0045DAC0(self, self->unka10, self->unka50);
                    }
                }
            }
            else
            {
                self->unk6a = 1;
                ((Battle3972A0Object2*)self->unk820)->func_slot0C();
            }
        }
    }
}

struct Battle397480ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle397480Object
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

    virtual void func_slot2C(void* value0);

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

    virtual void func_slot114();

    virtual void func_slot118();

    virtual void func_slot11C();

    virtual float func_slot120();

    u8 unk04[0x66];
    u16 unk6a;
    u8 unk6c[0x524];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
    u8 unk59d;
    Battle397480ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[212];
    FieldVec4A unk910;
    s32 unk920;
    u8 unk924[0x8];
    float unk92c;
    u8 unk930[0x19];
    u8 unk949;
    u8 unk94a[0x24];
    u8 unk96e;
    u8 unk96f[0x81];
    float unk9f0;
    float unk9f4;
    float unk9f8;
    u8 unk9fc[0x4];
    float unka00;
    float unka04;
    float unka08;
    u8 unka0c[0x4];
    u8 unka10[64];
    u8 unka50[88];
    float unkaa8;
    u8 unkaac[0xA];
    u8 unkab6;
    u8 unkab7[0x1];
    u8 unkab8;
};

/**
 * @brief Finish a shock wave after its settings are filled in: create the entry, find the end time, build the ring and turn it to its axis.
 * @param self Shock wave to set up.
 * @return One, or zero when a part could not be made.
 */
s32 set_up_shock_wave(Battle397480Object* self)
{
    FieldVec4A angles;
    FieldVec4A facing;
    bool is_built;
    u8 built;
    self->func_slot118();
    void* entry = (void*)self->unk920;

    if (entry == 0)
    {
        return 0;
    }

    self->unk92c = self->func_slot120();
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    if (func_004D6380(self, self->unk83c) == 0)
    {
        is_built = 0;
    }
    else
    {
        if (self->unk96e != 0)
        {
            built = self->func_slot10C();
        }
        else
        {
            built = self->func_slot110();
        }

        if (!(built & 0xFF))
        {
            is_built = 0;
        }
        else
        {
            is_built = 1;
        }
    }

    if (!(is_built & 0xFF))
    {
        return 0;
    }

    func_004A8DE0(entry, self, g_update_list);

    if (self->unk9f0 != 0.0f || self->unk9f4 != 0.0f || self->unk9f8 != 0.0f || self->unka00 != 0.0f || self->unka04 != 0.0f || self->unka08 != 0.0f)
    {
        self->unkab6 = 1;
    }

    if (self->unk949 == 0)
    {
        clear_vector((LibVector4*)&angles);
        facing = self->unk910;
        func_004CEE30(&angles, &facing, 0.0f);

        if (self->unkab6 == 0)
        {
            self->func_slot2C(&angles);

            if (self->unkab8 != 0)
            {
                self->unkaa8 = func_0045DAC0(self, self->unka10, self->unka50);
            }
        }
        else
        {
            self->unk910 = angles;
        }
    }
    else
    {
        self->unk6a |= 0x380;
    }

    return 1;
}

BattleShockWaveModel::~BattleShockWaveModel()
{
}

struct Battle3977D0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x5D2];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0x134];
    FieldVec4A unk970;
    FieldVec4A unk980;
    FieldVec4A unk990;
    s32 unk9a0;
    s32 unk9a4;
    u8 unk9a8[0x8];
    FieldVec4A unk9b0;
    FieldVec4A unk9c0;
    FieldVec4A unk9d0;
    s32 unk9e0;
    s32 unk9e4;
    u8 unk9e8[0x8];
    FieldVec4A unk9f0;
    FieldVec4A unka00;
    u8 unka10[0x9C];
    s32 unkaac;
    u8 unkab0[0x4];
    s8 unkab4;
    s8 unkab5;
    s8 unkab6;
    s8 unkab7;
    s8 unkab8;
};

/** @brief Construct a shock wave that stands still and hits nothing. */
BattleShockWaveModel::BattleShockWaveModel()
{
    type_id = 0x5000;
    clear_vector((LibVector4*)&spin_velocity);
    clear_vector((LibVector4*)&spin_acceleration);
    unkaac = 0;
    is_spinning = 0;
    flickers = 0;
    is_finished = 0;
    follows_ground = 0;
    hits_actors = 0;
    clear_vector((LibVector4*)&outer_velocity);
    clear_vector((LibVector4*)&outer_acceleration);
    clear_vector((LibVector4*)&outer_size);
    outer_alpha_speed = 0;
    outer_alpha_acceleration = 0;
    clear_vector((LibVector4*)&inner_velocity);
    clear_vector((LibVector4*)&inner_acceleration);
    clear_vector((LibVector4*)&inner_size);
    inner_alpha_speed = 0;
    inner_alpha_acceleration = 0;
}
