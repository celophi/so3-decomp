#include "overlays/3253-00/effects/range_display_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/lib/render_buffer.h"

class Battle39F140Object2;
class Battle39F140Object5;
struct Battle265660Object3;
struct Battle39E060Object4;
struct Battle39E3B0Object10;
struct Battle39EAE0Object2;
struct Battle39EAE0Object;
struct Battle39EF50Object;
struct Battle39EF80Object;
struct Battle39EFE0Object2;
struct Battle39EFE0Object;

struct Battle39DF10Object
{
    u8 unk00[0x6C];
    u16 unk6a;
    u8 unk6c[0x7C6];
    u8 unk834;
    u8 unk835[0x12B];
    float unk960;
    float unk964;
    u8 unk968[0x4];
    float unk96c;
    u8 unk970[0x1];
    u8 unk971;
    u8 unk972[0x1];
    s8 unk973;
    u8 unk974;
};

/** @brief Update the range circle: redraw it, move its pulse outward and hide it when its radius is zero. */
void BattleRangeCircleModel::update()
{
    Battle39DF10Object* self = (Battle39DF10Object*)this;

    if (!(self->unk6a & 1))
    {
        u8 pause_mask = self->unk834;

        if (!has_missing_bits(g_battle->status->pause_flags, pause_mask))
        {
            BattleBufferedModel::update();
            draw_range_circle((Battle39E3B0Object10*)self);

            if (self->unk974 != 0)
            {
                self->unk96c += g_frame_ticks * self->unk964;
                float pulse_position = self->unk96c;
                s32 ring_count = self->unk971;
                s32 ring = (u32)pulse_position;

                if ((ring & 0xFF) < (ring_count & 0xFF))
                {
                    self->unk973 = 0;
                }
                else
                {
                    float ring_total = (float)(u32)ring_count;
                    self->unk96c -= ring_total;
                    self->unk973 = 1;
                }
            }

            if (self->unk960 == 0.0f)
            {
                self->unk6a |= 1;
            }
        }
    }
}

struct Battle39E060Object4
{
    u8 unk00[0x20];
    u8 unk20[2352];
    FieldVec4A* unk950;
    float* unk954;
    float* unk958;
    float unk95c;
    float unk960;
    u8 unk964[0xC];
    u8 unk970;
    u8 unk971;
    s8 unk972;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Place the points of the range circle around its center and lay them on the ground.
 * @param self Range circle to work on.
 */
void place_range_circle_points(Battle39E060Object4* self)
{
    FieldVec4A position;
    u8 rings = self->unk971;
    u8 sides = self->unk970;
    float ring_width = self->unk960 * (1.0f / rings);
    FieldVec4A* point = self->unk950;
    float radius = ring_width;
    float height = -self->unk95c;

    for (u8 i = 0; i < rings; i++)
    {
        float* side = self->unk954;
        float* front = self->unk958;
        position.w = 1.0f;

        for (u8 j = 0; j < sides; j++)
        {
            position.x = radius * *front;
            front++;
            position.y = height;
            position.z = radius * *side;
            side++;
            *point = position;
            point++;
        }

        radius += ring_width;
    }

    if (ring_width != 0.0f)
    {
        set_points_on_ground(self->unk20, (LibVector4*)self->unk950, rings * sides, 1);
    }
    else
    {
        FieldVec4A* hidden_point = self->unk950;

        for (u8 i = 0; i < rings; i++)
        {
            hidden_point->y = -200.0f;
            hidden_point++;
        }
    }

    self->unk972 = 0;
}
#pragma pop

struct Battle39E3B0Object10Bits797
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle39E3B0Object10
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
        Battle39E3B0Object10Bits797 unk797_bits;
    };
    u8 unk798[0xA4];
    u8 unk83c[252];
    s32 unk938;
    u8 unk93c[0x8];
    u8 unk944[3];
    u8 unk947;
    u8 unk948;
    u8 unk949[0x7];
    FieldVec4A* unk950;
    u8 unk954[0x8];
    float unk95c;
    float unk960;
    u8 unk964[0x4];
    s32 unk968;
    float unk96c;
    u8 unk970;
    u8 unk971;
    u8 unk972;
    u8 unk973[0x1];
    u8 unk974;
};

/**
 * @brief Replace the alpha of a packed color.
 * @param color Packed color.
 * @param alpha New alpha.
 * @return The new color.
 */
static inline s32 with_alpha(s32 color, u8 alpha)
{
    return ((u32)alpha << 24) | (color & 0xFFFFFF);
}

/**
 * @brief Draw the rings of the range circle into its draw buffer. A brighter band moves over the rings while the circle pulses.
 * @param self Range circle to draw.
 */
void draw_range_circle(Battle39E3B0Object10* self)
{
    LibDrawBuffer* buffer = (LibDrawBuffer*)self->unk83c;
    lib_draw_buffer_begin(buffer, self->unk947, 1);
    LibDrawSettings settings;
    init_quad_settings(&settings);
    settings.prim |= 0x40;
    settings.blend_mode = self->unk938;
    settings.unk06 = self->unk948;
    settings.unk05 = 1;

    for (s32 i = 0; i < 2; i++)
    {
        (&settings.unk19)[i] = self->unk944[i];
    }

    lib_draw_buffer_apply_settings(buffer, &settings);
    float height;
    FieldVec4A centre;
    clear_vector((LibVector4*)&centre);
    centre.w = 1.0f;
    BattleState* battle = g_battle;
    FieldVec4A position = self->unk20;
    battle->app->stage_holder->stage->sample_ground_height(&position, (Battle265660Object3*)&height);
    centre.y = height - self->unk95c;
    u8 side_count = self->unk970;
    u8 ring_count = self->unk971;
    s32 color = self->unk968;
    float alpha_step = 128.0f * (1.0f / ring_count);
    u8 is_pulsing = self->unk974;
    bool rising;
    float alpha;
    s32 inner_color;
    s32 outer_color;

    if (is_pulsing)
    {
        float phase = self->unk96c;

        if ((u8)phase < ring_count >> 1)
        {
            rising = true;
            alpha = 96.0f - alpha_step * phase;
            alpha = ee_max(alpha, 32.0f);
        }
        else
        {
            rising = false;
            alpha = 32.0f + alpha_step * (phase - (ring_count >> 1));
            alpha = ee_min(alpha, 96.0f);
        }

        inner_color = with_alpha(color, alpha);
    }
    else
    {
        inner_color = color;
    }

    if (self->unk972 != 0)
    {
        place_range_circle_points((Battle39E060Object4*)self);
    }

    for (s32 ring = 0; ring < ring_count; ring++)
    {
        s32 vertex_index = 0;
        s32 vertex_count = side_count * 2 + 2;
        s32 side = 0;

        if (is_pulsing)
        {
            if (rising)
            {
                alpha += alpha_step;
                alpha = ee_min(alpha, 96.0f);

                if (!(alpha < 96.0f))
                {
                    rising = false;
                }
            }
            else
            {
                alpha -= alpha_step;
                alpha = ee_max(alpha, 32.0f);

                if (alpha <= 32.0f)
                {
                    rising = true;
                }
            }

            outer_color = with_alpha(color, alpha);
        }
        else
        {
            outer_color = color;
        }

        s32 first_point = ring * side_count;
        FieldVec4A* outer = self->unk950 + first_point;
        FieldVec4A* inner = 0;

        if (ring > 0)
        {
            inner = self->unk950 + (first_point - side_count);
        }

        while (vertex_count - vertex_index > 2)
        {
            s32 count = vertex_count - vertex_index;

            if (count > 0x27)
            {
                count = 0x27;
            }

            s32 last_outer = vertex_count - 2;
            s32 last_inner = vertex_count - 1;
            lib_draw_buffer_begin_primitive(buffer, count);

            for (s32 i = 0; i < count; i++)
            {
                if (!(vertex_index & 1))
                {
                    if (vertex_index >= last_outer)
                    {
                        side = 0;
                    }

                    add_vertex(buffer, outer[side], *(const FieldVec4A*)0x51DE50, 0, outer_color);
                }
                else
                {
                    if (vertex_index >= last_inner)
                    {
                        side = 0;
                    }

                    if (inner != 0)
                    {
                        add_vertex(buffer, inner[side], *(const FieldVec4A*)0x51DE50, 0, inner_color);
                    }
                    else
                    {
                        add_vertex(buffer, centre, *(const FieldVec4A*)0x51DE50, 0, inner_color);
                    }

                    side++;
                }

                vertex_index++;
            }

            vertex_index -= 2;
            side--;
        }

        if (is_pulsing)
        {
            inner_color = outer_color;
        }
    }

    lib_draw_buffer_end(buffer, 1, 100.0f + self->unk960, 0);

    if (self->unk793 <= 3)
    {
        self->unk793++;
    }

    self->unk795 = 1;

    for (s32 i = 0; i < 0x20; i++)
    {
        self->unk728[i] = 0;
    }

    self->unk797_bits.bit1 = 1;
}

struct Battle39EAE0Object5Bits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle39EAE0Object5
{
    u8 unk00[0x590];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
        u8 unk59d;
        Battle39EAE0Object5Bits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[276];
    s32 unk950;
    Battle39EAE0Object* unk954;
    Battle39EAE0Object2* unk958;
    u8 unk95c[0x10];
    float unk96c;
    u8 unk970;
    u8 unk971;
};

struct Battle39EAE0Object
{
    s32 unk00;
    u8 unk04[1];
};

struct Battle39EAE0Object2
{
    float unk00;
    u8 unk04[1];
};

struct Battle39EAE0Object3
{
    float unk00;
};

struct Battle39EAE0Object4
{
    float unk00;
};

// TODO: this one only matches with copy propagation off; I haven't worked out what the original did.
#pragma push
#pragma opt_propagation off
/**
 * @brief Set the draw flags and the default draw mode, and give the model its buffer.
 * @return Whether the model could be set up.
 */
bool BattleRangeCircleModel::owner_slot08()
{
    Battle39EAE0Object5* self = (Battle39EAE0Object5*)this;
    FieldVec4A vector;
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    if (((LibModelBase*)self)->LibModelBase::set_resource((LibResourceBuffer*)self->unk83c) == 0)
    {
        return 0;
    }

    s32 value970 = self->unk970;
    s32 value971 = self->unk971;
    s32 state = value970 * value971;

    if (((LibDrawBuffer*)self->unk83c)->allocate_storage(2, state * 150, 2, 8) == 0)
    {
        return 0;
    }

    self->unk950 = func_00147180((s32)operator new[](state * 0x10 + 0x10, 119, g_range_display_object_cpp_name), D_1FCD80, 0, 0x10, state);

    if (self->unk950 == 0)
    {
        return 0;
    }

    s32 state2 = (value970 & 0xFF) * 4;
    Battle39EAE0Object* target5 = (Battle39EAE0Object*)operator new[](state2, 126, g_range_display_object_cpp_name);

    if (target5 != 0)
    {
        self->unk954 = target5;
    }
    else
    {
        return 0;
    }

    Battle39EAE0Object2* target6 = (Battle39EAE0Object2*)operator new[](state2, 135, g_range_display_object_cpp_name);

    if (target6 != 0)
    {
        self->unk958 = target6;
    }
    else
    {
        return 0;
    }

    Battle39EAE0Object* target4 = self->unk954;
    Battle39EAE0Object2* target3 = self->unk958;
    float turn = 6.2831855f;
    float scale = turn / (float)(u32)value970;
    target4->unk00 = 0;
    s32 state3 = 1;
    target3->unk00 = 1.0f;
    float scale2 = scale;

    if (value970 > 1)
    {
        Battle39EAE0Object3* target2 = (Battle39EAE0Object3*)target4->unk04;
        Battle39EAE0Object4* target = (Battle39EAE0Object4*)target3->unk04;

        do
        {
            lib_compute_sine_cosine_pair_degree9(scale2, (LibVector4*)&vector);
            state3++;
            scale2 += scale;
            target2->unk00 = vector.w;
            target2++;
            target->unk00 = vector.z;
            target++;
        } while (state3 < value970);
    }

    self->unk96c = (float)(u32)value971;
    draw_range_circle((Battle39E3B0Object10*)self);
    return 1;
}
#pragma pop

/** @brief Destroy the range circle and free its points and tables. */
BattleRangeCircleModel::~BattleRangeCircleModel()
{
    delete[] points;
    points = 0;
    delete[] sines;
    sines = 0;
    delete[] cosines;
    cosines = 0;
    FlushCache(0);
}

struct Battle39EEB0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x5D2];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0x114];
    s32 unk950;
    s32 unk954;
    s32 unk958;
    float unk95c;
    s32 unk960;
    s32 unk964;
    s32 unk968;
    float unk96c;
    s8 unk970;
    s8 unk971;
    s8 unk972;
    u8 unk973[0x1];
    s8 unk974;
};

/** @brief Construct a pulsing range circle with 30 sides, 15 rings and no radius. */
BattleRangeCircleModel::BattleRangeCircleModel()
{
    type_id = 0x5008;
    points = 0;
    sines = 0;
    cosines = 0;
    height = 5.0f;
    radius = 0;
    pulse_speed = 0.4f;
    color = 0;
    side_count = 30;
    ring_count = 0xF;
    needs_placing = 1;
    is_pulsing = 1;
    pulse_position = 15.0f;
}

struct Battle39EF50Object2
{
    u8 unk00[0x40];
    Battle39EF50Object* unk40;
    u8 unk44[0x10];
    s32 unk54;
};

struct Battle39EF50Object
{
    u8 unk00[0x968];
    s32 unk968;
};

/**
 * @brief Change the color of the range display.
 * @param self Range display to change.
 * @param color Packed color.
 */
void set_range_display_color(Battle39EF50Object2* self, s32 color)
{
    if (self->unk54 != color)
    {
        self->unk54 = color;
        Battle39EF50Object* circle = self->unk40;

        if (circle != 0)
        {
            circle->unk968 = color;
        }
    }
}

struct Battle39EF80Object2
{
    u8 unk00[0x40];
    Battle39EF80Object* unk40;
    u8 unk44[0xC];
    float unk50;
    u8 unk54[0x8];
    float unk5c;
};

struct Battle39EF80Object
{
    u8 unk00[0x964];
    float unk964;
};

/**
 * @brief Change how fast the range display pulses.
 * @param self Range display to change.
 * @param speed New speed. Zero becomes a very slow pulse.
 */
void set_range_display_speed(Battle39EF80Object2* self, float speed)
{
    float new_speed = speed;

    if (self->unk50 != new_speed)
    {
        self->unk50 = new_speed;
        self->unk5c = 12.0f / new_speed;
        Battle39EF80Object* circle = self->unk40;

        if (circle != 0)
        {
            circle->unk964 = new_speed;
        }
    }
}

struct Battle39EFE0Object3
{
    u8 unk00[0x40];
    Battle39EFE0Object* unk40;
    Battle39EFE0Object2* unk44;
    u8 unk48[0x4];
    float unk4c;
    u8 unk50[0x12];
    u8 unk62;
};

struct Battle39EFE0ObjectBits6a
{
    u16 bit0 : 1;
    u16 bit1 : 15;
};

struct Battle39EFE0Object
{
    u8 unk00[0x6C];
    union
    {
        u16 unk6a;
        Battle39EFE0ObjectBits6a unk6a_bits;
    };
    u8 unk6c[0x8EE];
    float unk95c;
    float unk960;
    u8 unk964[0x8];
    float unk96c;
    u8 unk970[0x1];
    u8 unk971;
    s8 unk972;
};

struct Battle39EFE0Object2Bits6a
{
    u16 bit0 : 1;
    u16 bit1 : 15;
};

struct Battle39EFE0Object2
{
    u8 unk00[0x14];
    s8 unk14;
    u8 unk15[0x57];
    union
    {
        u16 unk6a;
        Battle39EFE0Object2Bits6a unk6a_bits;
    };
    u8 unk6c[0x9CE];
    Battle39EFE0Object2* unka40;
    u8 unka44[0xC];
    s32 unka50;
    u8 unka54[0x4];
    s8 unka58;
};

/**
 * @brief Set the byte at 0xA58 of an effect.
 * @param object The effect.
 */
static inline void finish(Battle39EFE0Object2* object)
{
    object->unka58 = 1;
}

/**
 * @brief Clear the lowest draw flag of an object.
 * @param object The object.
 */
static inline void show(Battle39EFE0Object* object)
{
    object->unk6a = object->unk6a & ~1;
}

/**
 * @brief Clear the lowest draw flag of an object.
 * @param object The object.
 */
static inline void show(Battle39EFE0Object2* object)
{
    object->unk6a = object->unk6a & ~1;
}

/**
 * @brief Change the radius of the range display. A radius of zero hides it.
 * @param self Range display to change.
 * @param radius New radius.
 */
void set_range_display_radius(Battle39EFE0Object3* self, float radius)
{
    Battle39EFE0Object2* shown_waves;

    if (self->unk4c != radius)
    {
        self->unk4c = radius;

        if (!(radius <= 0.0f))
        {
            if (self->unk62 == 0)
            {
                Battle39EFE0Object* shown_circle = self->unk40;

                if (shown_circle != 0)
                {
                    show(shown_circle);
                }

                shown_waves = self->unk44;

                if (shown_waves != 0)
                {
                    show(shown_waves);
                }
            }

            Battle39EFE0Object* circle = self->unk40;

            if (circle != 0)
            {
                circle->unk960 = radius;
                circle->unk972 = 1;
                self->unk40->unk95c = ee_min(0.15f * radius, 25.0f);
            }

            self->unk62 = 1;
            return;
        }

        Battle39EFE0Object* hidden_circle = self->unk40;

        if (hidden_circle != 0)
        {
            hidden_circle->unk960 = 0.0f;
            hidden_circle->unk972 = 1;
            Battle39EFE0Object* reset_circle = self->unk40;
            reset_circle->unk96c = reset_circle->unk971 - 1;
        }

        Battle39EFE0Object2* waves = self->unk44;

        if (waves != 0)
        {
            Battle39EFE0Object2* wave = waves->unka40;
            s32 wave_count = waves->unka50;

            for (s32 i = 0; i < wave_count; i++)
            {
                wave->unk14 = 0;
                wave = (Battle39EFE0Object2*)((u8*)wave + 0x20);
            }

            finish(self->unk44);
        }

        self->unk62 = 0;
    }
}

struct Battle39F140Object3
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    Battle39F140Object2* unk40;
    Battle39F140Object5* unk44;
    u8 unk48[0x1B];
    s8 unk63;
    u8 unk64;
};

class Battle39F140Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(s32 value0, s32 value1);

    u8 unk04[0x10];
    s8 unk14;
    u8 unk15[0x957];
    float unk96c;
    u8 unk970[0x1];
    u8 unk971;
    s8 unk972;
};

class Battle39F140Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    u8 unk04[0xA38];
    Battle39F140Object2* unka40;
    u8 unka44[0xC];
    s32 unka50;
};

/**
 * @brief Move the range display. After a jump the waves start again, and the pulse waits while the display moved fast.
 * @param self Range display to move.
 * @param position New position.
 */
void move_range_display(Battle39F140Object3* self, FieldVec4A* position)
{
    FieldVec4A ground_position;
    FieldVec4A old_position;
    FieldVec4A distance_result;
    ground_position = (*position);
    ground_position.y = 0.0f;
    old_position = self->unk30;
    old_position.y = 0.0f;
    vu0_distance_xyz(&old_position, &distance_result, &ground_position);
    float distance = distance_result.x;
    self->unk30 = (*position);

    if (!(distance < 12.0f))
    {
        if (self->unk40 != 0)
        {
            self->unk40->func_slot20((s32)&ground_position, (s32)&ground_position);
            Battle39F140Object2* circle_model = self->unk40;
            circle_model->unk972 = 1;
        }

        if (self->unk44 != 0)
        {
            self->unk44->func_slot20((s32)&ground_position);
            Battle39F140Object5* waves = self->unk44;
            Battle39F140Object2* wave = waves->unka40;
            s32 wave_count = waves->unka50;

            for (s32 i = 0; i < wave_count; i++)
            {
                wave->unk14 = 0;
                wave = (Battle39F140Object2*)((u8*)wave + 0x20);
            }

            self->unk63 = 0;
        }

        self->unk64 = 1;
        return;
    }

    if (self->unk40 != 0)
    {
        self->unk40->func_slot20((s32)&ground_position, (s32)&ground_position);
        Battle39F140Object2* circle_model = self->unk40;
        circle_model->unk972 = 1;

        if (self->unk64 != 0)
        {
            Battle39F140Object2* circle = self->unk40;
            circle->unk96c = circle->unk971 - 1;
        }
    }

    if (self->unk44 != 0)
    {
        self->unk44->func_slot20((s32)&ground_position);
    }

    self->unk64 = 0;
}
