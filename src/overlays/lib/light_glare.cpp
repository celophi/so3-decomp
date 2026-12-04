#include "include_asm.h"
#include "overlays/lib/movie_player.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/image_model.h"
#include "main/resident_data.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "vu0.h"
#include "clamp.h"
#include "angle.h"
#include "main/utility.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/link_system_vu0.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"

/** Partial receiver with two pointer fields at offsets 0x14 and 0x18. */
typedef struct LibReceiverPointerPair14
{
    u8 unk00[0x14];
    void* unk14;
    void* unk18;
} LibReceiverPointerPair14;

/** @brief Detach and destroy the image capture, if there is one. */
inline void LibClass1728A0::release_capture()
{
    if (capture)
    {
        lib_object_detach_owner(capture);
        capture->destroy();
        capture = 0;
    }
}

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Always 16.
 */
s32 LibClass1728A0::get_default_list_kind()
{
    return 16;
}

/**
 * @brief Read back the 16 by 16 depth block centred on (x, y) and record the share of its values below the threshold.
 *        The first update only starts the read.
 */
void LibClass1728A0::update()
{
    LibRenderer* renderer = static_cast<LibRenderer*>(static_cast<LibListObject*>(unk14)->owner);
    LibCameraContext* display = renderer->display;
    LibDisplayArea* area = &display->display_area;
    s32 left = x - 8;
    s32 top = y - 8;
    s32 width = display->display_area.width;

    if (left < 0)
    {
        left = 0;
    }

    if (top < 0)
    {
        top = 0;
    }

    lib_image_capture_store(capture, depth, (*reinterpret_cast<const u32*>(&display->buffers[0].environment.context1.depth_buffer) & 0x1FF) << 5,
                            width / 64, area->depth_format, left, top, 16, 16);

    if (unk1c)
    {
        unk1c = 0;
        return;
    }

    s32 count = 0;

    switch (area->depth_format)
    {
    case GS_PSMZ32:
    {
        u32* value = (u32*)depth;

        for (s32 i = 0; i < 0x100; i++)
        {
            if (*value < threshold)
            {
                count++;
            }

            value++;
        }

        break;
    }
    case GS_PSMZ24:
    {
        u8* value = depth;

        for (s32 i = 0; i < 0x100; i++)
        {
            u32 depth_value = value[0] | (value[1] << 8) | (value[2] << 16);

            value += 3;

            if (depth_value < threshold)
            {
                count++;
            }
        }

        break;
    }
    case GS_PSMZ16:
    case GS_PSMZ16S:
    {
        u16* value = (u16*)depth;

        for (s32 i = 0; i < 0x100; i++)
        {
            if (*value < threshold)
            {
                count++;
            }

            value++;
        }

        break;
    }
    }

    coverage = count * (1.0f / 256.0f);
}

/** @brief Release the image capture, then delete the object. */
void LibClass1728A0::destroy()
{
    release_capture();
    delete this;
}

void func_004214C0(void* object, void* first, void* second)
{
    LibReceiverPointerPair14* state = (LibReceiverPointerPair14*)object;
    state->unk14 = first;
    state->unk18 = second;
}

/** @brief Release the image capture and destroy the object. */
LibClass1728A0::~LibClass1728A0()
{
    release_capture();
}

/** @brief Create the image capture and add it to the renderer. */
LibClass1728A0::LibClass1728A0() : unk14(0), unk18(0)
{
    capture = new (0) LibImageCapture;
    ((LibUpdateList*)g_renderer)->append_node(capture, -1);
    unk1c = 1;
    coverage = 0;
}

/**
 * @brief Pack a screen position as a GS XY value in 12.4 fixed point.
 * @param x Horizontal position in pixels.
 * @param y Vertical position in pixels.
 * @return XY part of an XYZ2 value.
 */
static inline u64 lib_screen_xy(float x, float y)
{
    return (s64)(s32)(16.0f * x) | ((s64)(s32)(16.0f * y) << 16);
}

/**
 * @brief Scale a packed RGB color by another, channel by channel as fractions of 255.
 * @param color Color to scale.
 * @param scale Scaling color.
 * @return Scaled color, alpha zero.
 */
static inline u32 lib_modulate_rgb(u32 color, u32 scale)
{
    u32 red = (color & 0xFF) * (scale & 0xFF) / 255;
    u32 green = ((color >> 8) & 0xFF) * ((scale >> 8) & 0xFF) / 255;
    u32 blue = ((color >> 16) & 0xFF) * ((scale >> 16) & 0xFF) / 255;

    if (red > 0xFF)
    {
        red = 0xFF;
    }

    if (green > 0xFF)
    {
        green = 0xFF;
    }

    if (blue > 0xFF)
    {
        blue = 0xFF;
    }

    return (blue << 16) | (red | (green << 8));
}

/**
 * @brief Write the light's rays as triangle fans from the centre: each ray is a run of segments whose points sit at
 *        the ray's two lengths, shading from the centre color to the edge color. Nothing is written when the rays
 *        would leave the 4096-pixel drawing area.
 * @param cursor Where to write.
 * @param x Centre x, in screen pixels.
 * @param y Centre y, in screen pixels.
 * @param color Packed RGB color the light's colors are modulated by.
 * @param scale Size scale.
 * @param angle Rotation in radians.
 * @param alpha Opacity and size scale.
 * @param scale_x Horizontal stretch.
 * @param scale_y Vertical stretch.
 * @return The cursor after the data.
 */
void* LibClass1728E0::func_00421650(void* cursor, float x, float y, u32 color, float scale, float angle, float alpha, float scale_x, float scale_y)
{
    LibVector4 previous;
    LibVector4 tip;
    LibVector4 next;
    u64* out = static_cast<u64*>(cursor);
    scale *= 0.5f + 0.5f * alpha;
    float extent = max_length * scale;

    if (x - extent < 0.0f)
    {
        return out;
    }

    if (!(x + extent <= 4095.0f))
    {
        return out;
    }

    if (y - extent < 0.0f)
    {
        return out;
    }

    if (!(y + extent <= 4095.0f))
    {
        return out;
    }

    u32 opacity = (u32)(128.0f * (alpha * this->alpha));

    if (opacity > 0x80)
    {
        opacity = 0x80;
    }

    GsGifTag* tag = reinterpret_cast<GsGifTag*>(out);
    tag->tag = GIF_TAG_NREG(1) | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    s32 count = unk1c;
    out[2] = 0x4C;
    out[3] = GS_REGISTER_PRIM;
    tag = reinterpret_cast<GsGifTag*>(out + 4);
    tag->tag = GIF_TAG_NREG(7) | GIF_TAG_FLG_REGLIST | (unk20 * count);
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_RGBAQ;
    tag->fields.register1 = GIF_REGISTER_XYZ3;
    tag->fields.register2 = GIF_REGISTER_RGBAQ;
    tag->fields.register3 = GIF_REGISTER_XYZ3;
    tag->fields.register4 = GIF_REGISTER_XYZ2;
    tag->fields.register5 = GIF_REGISTER_RGBAQ;
    tag->fields.register6 = GIF_REGISTER_XYZ2;
    out += 6;
    u32 centre = lib_modulate_rgb(centre_color, color) | (opacity << 24);
    u32 edge = lib_modulate_rgb(edge_color, color);
    u32 faded = edge | (opacity << 24);

    for (s32 i = 0; i < count; i++)
    {
        float direction = angle + rays[i].angle;
        float length = scale * rays[i].second[0];

        lib_compute_sine_cosine_pair(direction, &previous);
        previous.z *= scale_x;
        previous.w *= scale_y;
        direction += 0.5f * unk3c;

        for (s32 k = 0; k < unk20; k++)
        {
            out[0] = centre;
            out[1] = lib_screen_xy(x, y);
            float px = x + previous.z * length;
            float py = y + previous.w * length;
            lib_compute_sine_cosine_pair(direction, &tip);
            tip.z *= scale_x;
            tip.w *= scale_y;
            direction += 0.5f * unk3c;
            out[2] = faded;
            out[3] = lib_screen_xy(px, py);
            lib_compute_sine_cosine_pair(direction, &next);
            next.z *= scale_x;
            next.w *= scale_y;
            direction += 0.5f * unk3c;
            length = scale * rays[i].second[k];
            // TODO: Copies added to in place keep both sums ahead of the conversions; find the original form.
            float nx = x;
            nx += next.z * length;
            float ny = y;
            ny += next.w * length;
            out[4] = lib_screen_xy(nx, ny);
            u64 tip_xy = lib_screen_xy(x + tip.z * (scale * rays[i].first[k]), y + tip.w * (scale * rays[i].first[k]));

            out[5] = edge;
            out[6] = tip_xy;
            copy_vector(&previous, &next);
            out += 7;
        }
    }

    if ((count * unk20) & 1)
    {
        out++;
    }

    return out;
}

/**
 * @brief Lay out the builder's rays: random angles kept apart (the spacing halves after ten failed tries) and two
 *        random lengths per segment, tracking the longest.
 * @param builder Builder whose rays to allocate and fill.
 */
extern "C" void func_00421D80(LibClass1728E0* builder)
{
    builder->rays = new (0) LibLightRay[builder->unk1c];

    s32 count = builder->unk1c;
    float spacing = HALF_PI;

    builder->max_length = 0.0f;

    for (s32 i = 0; i < count; i++)
    {
        float angle;
        s32 tries;

        for (;;)
        {
            for (tries = 0; tries < 10; tries++)
            {
                angle = PI * (2.0f * resident_random_fraction());

                s32 j;

                for (j = 0; j < i; j++)
                {
                    float delta = builder->rays[j].angle - angle;

                    if (delta > PI)
                    {
                        delta -= TWO_PI;
                    }

                    if (ee_abs(delta) < spacing)
                    {
                        break;
                    }
                }

                if (j == i)
                {
                    break;
                }
            }

            if (tries < 10)
            {
                break;
            }

            spacing *= 0.5f;
        }

        builder->rays[i].angle = angle - 0.5f * (builder->unk3c * builder->unk20);

        float first = builder->unk24 + (builder->unk28 - builder->unk24) * resident_random_fraction();
        float second = builder->unk2c + (builder->unk30 - builder->unk2c) * resident_random_fraction();
        s32 segments = builder->unk20;

        for (s32 k = 0; k < segments; k++)
        {
            builder->rays[i].first[k] = first + builder->unk34 * resident_random_fraction();
            builder->rays[i].second[k] = second + builder->unk38 * resident_random_fraction();

            if (builder->rays[i].first[k] > builder->max_length)
            {
                builder->max_length = builder->rays[i].first[k];
            }

            if (builder->rays[i].second[k] > builder->max_length)
            {
                builder->max_length = builder->rays[i].second[k];
            }
        }
    }
}

/** @brief Delete the buffer and destroy the builder. */
LibClass1728E0::~LibClass1728E0()
{
    delete rays;
}

/** @brief Construct the builder without a buffer. */
LibClass1728E0::LibClass1728E0() : rays(0)
{
}

/**
 * @brief Write a ring: a fan filling the inner circle in the modulated color, then a strip out to the outer edge that
 *        fades to transparent. Nothing is written when the ring would leave the 4096-pixel drawing area.
 * @param cursor Where to write.
 * @param x Centre x, in screen pixels.
 * @param y Centre y, in screen pixels.
 * @param color Packed RGB color the ring's own color is modulated by.
 * @param scale Size scale.
 * @param angle Rotation in radians.
 * @param alpha Opacity scale.
 * @param scale_x Horizontal stretch.
 * @param scale_y Vertical stretch.
 * @return The cursor after the data.
 */
void* LibClass172900::func_00421650(void* cursor, float x, float y, u32 color, float scale, float angle, float alpha, float scale_x, float scale_y)
{
    float cosines[48];
    float sines[48];
    float px;
    float py;
    u64* out = static_cast<u64*>(cursor);
    float outer = scale * (width + inner_radius);

    if (x - outer < 0.0f)
    {
        return out;
    }

    if (!(x + outer <= 4095.0f))
    {
        return out;
    }

    if (y - outer < 0.0f)
    {
        return out;
    }

    if (!(y + outer <= 4095.0f))
    {
        return out;
    }

    float inner = inner_radius * scale;
    u32 opacity = (u32)(128.0f * (alpha * this->alpha));

    if (opacity > 0x80)
    {
        opacity = 0x80;
    }

    s32 count = segments + 1;

    if (count <= 0)
    {
        return out;
    }

    GsGifTag* tag = reinterpret_cast<GsGifTag*>(out);
    tag->tag = GIF_TAG_NREG(1) | 2;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    out[2] = 0x4D;
    out[3] = GS_REGISTER_PRIM;
    u32 red = (this->color & 0xFF) * (color & 0xFF) / 255;
    u32 green = ((this->color >> 8) & 0xFF) * ((color >> 8) & 0xFF) / 255;
    u32 blue = ((this->color >> 16) & 0xFF) * ((color >> 16) & 0xFF) / 255;

    if (red > 0xFF)
    {
        red = 0xFF;
    }

    if (green > 0xFF)
    {
        green = 0xFF;
    }

    if (blue > 0xFF)
    {
        blue = 0xFF;
    }

    out[4] = (opacity << 24) | ((blue << 16) | (red | (green << 8)));
    out[5] = GS_REGISTER_RGBAQ;
    tag = reinterpret_cast<GsGifTag*>(out + 6);
    tag->tag = GIF_TAG_NREG(1) | GIF_TAG_FLG_REGLIST | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_XYZ2;
    out[8] = lib_screen_xy(x, y);

    if (count <= 0)
    {
        count = 1;
    }

    tag = reinterpret_cast<GsGifTag*>(out + 10);
    tag->tag = GIF_TAG_NREG(1) | GIF_TAG_FLG_REGLIST | count;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_XYZ2;
    out += 12;

    for (s32 i = 0; i < count; i++)
    {
        LibVector4 pair;

        lib_compute_sine_cosine_pair((1.5707964f + angle) + 6.2831855f * (float)i / (float)(count - 1), &pair);
        cosines[i] = pair.z * scale_x;
        sines[i] = pair.w * scale_y;
        px = x + inner * cosines[i];
        py = y + inner * sines[i];
        *out++ = lib_screen_xy(px, py);
    }

    if (count & 1)
    {
        out++;
    }

    tag = reinterpret_cast<GsGifTag*>(out);
    tag->tag = GIF_TAG_NREG(1) | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    out[2] = 0x4C;
    out[3] = GS_REGISTER_PRIM;
    tag = reinterpret_cast<GsGifTag*>(out + 4);
    tag->tag = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | (count * 2);
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_RGBAQ;
    tag->fields.register1 = GIF_REGISTER_XYZ2;
    out += 6;
    red = (this->color & 0xFF) * (color & 0xFF) / 255;
    green = ((this->color >> 8) & 0xFF) * ((color >> 8) & 0xFF) / 255;
    blue = ((this->color >> 16) & 0xFF) * ((color >> 16) & 0xFF) / 255;

    if (red > 0xFF)
    {
        red = 0xFF;
    }

    if (green > 0xFF)
    {
        green = 0xFF;
    }

    if (blue > 0xFF)
    {
        blue = 0xFF;
    }

    u32 edge = (blue << 16) | (red | (green << 8));
    u32 centre = edge | (opacity << 24);

    for (s32 i = 0; i < count; i++)
    {
        px = x + inner * cosines[i];
        py = y + inner * sines[i];
        out[0] = centre;
        out[1] = lib_screen_xy(px, py);
        out[2] = edge;
        out[3] = lib_screen_xy(x + outer * cosines[i], y + outer * sines[i]);
        out += 4;
    }

    return out;
}

/**
 * @brief Scale an RGB color by a color whose channels were split out beforehand, clamping each channel to 0xFF.
 * @param color Packed RGB color.
 * @param scale_red Red channel of the scale color.
 * @param scale_green Green channel of the scale color.
 * @param scale_blue Blue channel of the scale color.
 * @return The scaled color, with no alpha.
 */
static inline u32 lib_modulate_split(u32 color, u32 scale_red, u32 scale_green, u32 scale_blue)
{
    u32 red = (color & 0xFF) * scale_red / 255;
    u32 green = ((color >> 8) & 0xFF) * scale_green / 255;
    u32 blue = ((color >> 16) & 0xFF) * scale_blue / 255;

    if (red > 0xFF)
    {
        red = 0xFF;
    }

    if (green > 0xFF)
    {
        green = 0xFF;
    }

    if (blue > 0xFF)
    {
        blue = 0xFF;
    }

    return (blue << 16) | (red | (green << 8));
}

// TODO: The game's sine loop and strip loops share one counter register, which I've only got with lifetime
// splitting off.
#pragma push
#pragma opt_lifetimes off

/**
 * @brief Write a four-band ring: each band is a strip from one radius to the next, shading from one of the ring's
 *        colors to the next; the centre and the outer edge are transparent. The segment count follows the ring's
 *        size. Nothing is written when the ring would leave the 4096-pixel drawing area.
 * @param cursor Where to write.
 * @param x Centre x, in screen pixels.
 * @param y Centre y, in screen pixels.
 * @param color Packed RGB color the ring's colors are modulated by.
 * @param scale Size scale.
 * @param angle Rotation in radians.
 * @param alpha Opacity scale.
 * @param scale_x Horizontal stretch.
 * @param scale_y Vertical stretch.
 * @return The cursor after the data.
 */
void* LibClass172920::func_00421650(void* cursor, float x, float y, u32 color, float scale, float angle, float alpha, float scale_x, float scale_y)
{
    float cosines[48];
    float sines[48];
    s32 i;
    float outer = scale * (inner_radius + (widths[0] + (widths[1] + (widths[3] + widths[2]))));

    if (x - outer < 0.0f)
    {
        return cursor;
    }

    if (!(x + outer <= 4095.0f))
    {
        return cursor;
    }

    if (y - outer < 0.0f)
    {
        return cursor;
    }

    if (!(y + outer <= 4095.0f))
    {
        return cursor;
    }

    u32 opacity = (u32)(128.0f * (alpha * this->alpha));

    if (opacity > 0x80)
    {
        opacity = 0x80;
    }

    s32 count = (s32)(0.2f * outer) + 9;

    if (count > 0x30)
    {
        count = 0x30;
    }

    if (count <= 0)
    {
        return cursor;
    }

    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor);
    tag->tag = GIF_TAG_NREG(1) | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    static_cast<u64*>(cursor)[2] = 0x4C;
    static_cast<u64*>(cursor)[3] = GS_REGISTER_PRIM;
    cursor = static_cast<u64*>(cursor) + 4;

    for (i = 0; i < count; i++)
    {
        LibVector4 pair;

        lib_compute_sine_cosine_pair(angle + 6.2831855f * (float)i / (float)(count - 1), &pair);
        cosines[i] = pair.z * scale_x;
        sines[i] = pair.w * scale_y;
    }

    float radius = inner_radius;

    // TODO: The game's register choices cost the band and strip loops as if they weren't loops at all. The only way
    // I've found is this dead jump into the strip loop: the loop optimizer can't see either loop past it, and the
    // one-pass loop hides that it's dead until after that, so neither leaves any code.
    s32 pass;

    for (pass = 0; pass < 1; pass++)
    {
    }

    if (pass == 0)
    {
        goto strip_point;
    }

    // TODO: With the loops hidden from the optimizer nothing turns colors[band] and widths[band] into a pointer, and
    // the game walks both from one, so I step a whole-object pointer one entry per band.
    const LibClass172920* band_data = this;
    s32 band = 0;
    u32 scale_red = color & 0xFF;
    u32 scale_green = (color >> 8) & 0xFF;
    u32 scale_blue = (color >> 16) & 0xFF;
    u32 alpha_bits = opacity << 24;

    do
    {
        tag = reinterpret_cast<GsGifTag*>(cursor);
        tag->tag = GIF_TAG_NREG(1) | 1;
        tag->registers = 0;
        tag->fields.register0 = GIF_REGISTER_AD;
        static_cast<u64*>(cursor)[2] = 0x4C;
        static_cast<u64*>(cursor)[3] = GS_REGISTER_PRIM;

        if (count <= 0)
        {
            count = 1;
        }

        tag = reinterpret_cast<GsGifTag*>(static_cast<u64*>(cursor) + 4);
        tag->tag = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | (count * 2);
        tag->registers = 0;
        tag->fields.register0 = GIF_REGISTER_RGBAQ;
        tag->fields.register1 = GIF_REGISTER_XYZ2;
        cursor = static_cast<u64*>(cursor) + 6;
        u32 inner_color;
        u32 outer_color;

        if (band == 0)
        {
            inner_color = lib_modulate_split(band_data->colors[0], scale_red, scale_green, scale_blue);
        }
        else
        {
            inner_color = alpha_bits | lib_modulate_split(band_data->colors[0], scale_red, scale_green, scale_blue);
        }

        if (band == 3)
        {
            outer_color = lib_modulate_split(band_data->colors[1], scale_red, scale_green, scale_blue);
        }
        else
        {
            outer_color = alpha_bits | lib_modulate_split(band_data->colors[1], scale_red, scale_green, scale_blue);
        }

        for (i = 0; i < count; i++)
        {
        strip_point:
            float px = x;
            px += scale * (radius * cosines[i]);
            float py = y;
            py += scale * (radius * sines[i]);
            static_cast<u64*>(cursor)[0] = inner_color;
            static_cast<u64*>(cursor)[1] = lib_screen_xy(px, py);
            float qx = x;
            qx += scale * (cosines[i] * (radius + band_data->widths[0]));
            float qy = y;
            qy += scale * (sines[i] * (radius + band_data->widths[0]));
            static_cast<u64*>(cursor)[2] = outer_color;
            static_cast<u64*>(cursor)[3] = lib_screen_xy(qx, qy);
            cursor = static_cast<u64*>(cursor) + 4;
        }

        radius += band_data->widths[0];
        band_data = reinterpret_cast<const LibClass172920*>(reinterpret_cast<const u32*>(band_data) + 1);
        band++;
    } while (band < 4);

    return cursor;
}
#pragma pop

/**
 * @brief Write a banded ring: a fan filling the inner circle, a solid band out to the middle radius, then a band out
 *        to the outer edge that fades to the last color. The segment count follows the ring's size. Nothing is written
 *        when the ring would leave the 4096-pixel drawing area.
 * @param cursor Where to write.
 * @param x Centre x, in screen pixels.
 * @param y Centre y, in screen pixels.
 * @param color Packed RGB color the ring's centre, rim and outer colors are modulated by.
 * @param scale Size scale.
 * @param angle Rotation in radians.
 * @param alpha Opacity scale.
 * @param scale_x Horizontal stretch.
 * @param scale_y Vertical stretch.
 * @return The cursor after the data.
 */
void* LibClass172940::func_00421650(void* cursor, float x, float y, u32 color, float scale, float angle, float alpha, float scale_x, float scale_y)
{
    float cosines[48];
    float sines[48];
    float px;
    float py;
    u64* out = static_cast<u64*>(cursor);
    float outer = scale * (inner_radius + (widths[1] + widths[0]));

    if (x - outer < 0.0f)
    {
        return out;
    }

    if (!(x + outer <= 4095.0f))
    {
        return out;
    }

    if (y - outer < 0.0f)
    {
        return out;
    }

    if (!(y + outer <= 4095.0f))
    {
        return out;
    }

    float middle = scale * (widths[0] + inner_radius);
    float inner = inner_radius * scale;
    u32 opacity = (u32)(128.0f * (alpha * this->alpha));

    if (opacity > 0x80)
    {
        opacity = 0x80;
    }

    s32 count = (s32)(0.2f * middle) + 9;

    if (count > 0x30)
    {
        count = 0x30;
    }

    if (count <= 0)
    {
        return out;
    }

    GsGifTag* tag = reinterpret_cast<GsGifTag*>(out);
    tag->tag = GIF_TAG_NREG(1) | 2;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    out[2] = 0x4D;
    out[3] = GS_REGISTER_PRIM;
    u32 red = (colors[0] & 0xFF) * (color & 0xFF) / 255;
    u32 green = ((colors[0] >> 8) & 0xFF) * ((color >> 8) & 0xFF) / 255;
    u32 blue = ((colors[0] >> 16) & 0xFF) * ((color >> 16) & 0xFF) / 255;

    if (red > 0xFF)
    {
        red = 0xFF;
    }

    if (green > 0xFF)
    {
        green = 0xFF;
    }

    if (blue > 0xFF)
    {
        blue = 0xFF;
    }

    u32 alpha_bits = opacity << 24;
    out[4] = alpha_bits | ((blue << 16) | (red | (green << 8)));
    out[5] = GS_REGISTER_RGBAQ;
    tag = reinterpret_cast<GsGifTag*>(out + 6);
    tag->tag = GIF_TAG_NREG(1) | GIF_TAG_FLG_REGLIST | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_XYZ2;
    out[8] = lib_screen_xy(x, y);
    tag = reinterpret_cast<GsGifTag*>(out + 10);
    tag->tag = GIF_TAG_NREG(1) | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    red = (colors[1] & 0xFF) * (color & 0xFF) / 255;
    green = ((colors[1] >> 8) & 0xFF) * ((color >> 8) & 0xFF) / 255;
    blue = ((colors[1] >> 16) & 0xFF) * ((color >> 16) & 0xFF) / 255;

    if (red > 0xFF)
    {
        red = 0xFF;
    }

    if (green > 0xFF)
    {
        green = 0xFF;
    }

    if (blue > 0xFF)
    {
        blue = 0xFF;
    }

    out[12] = alpha_bits | ((blue << 16) | (red | (green << 8)));
    out[13] = GS_REGISTER_RGBAQ;

    if (count <= 0)
    {
        count = 1;
    }

    tag = reinterpret_cast<GsGifTag*>(out + 14);
    tag->tag = GIF_TAG_NREG(1) | GIF_TAG_FLG_REGLIST | count;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_XYZ2;
    out += 16;

    for (s32 i = 0; i < count; i++)
    {
        LibVector4 pair;

        lib_compute_sine_cosine_pair(angle + 6.2831855f * (float)i / (float)(count - 1), &pair);
        cosines[i] = pair.z * scale_x;
        sines[i] = pair.w * scale_y;
        px = x + inner * cosines[i];
        py = y + inner * sines[i];
        *out++ = lib_screen_xy(px, py);
    }

    if (count & 1)
    {
        out++;
    }

    tag = reinterpret_cast<GsGifTag*>(out);
    tag->tag = GIF_TAG_NREG(1) | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    out[2] = 0x4C;
    out[3] = GS_REGISTER_PRIM;
    tag = reinterpret_cast<GsGifTag*>(out + 4);
    tag->tag = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | (count * 2);
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_RGBAQ;
    tag->fields.register1 = GIF_REGISTER_XYZ2;
    out += 6;

    for (s32 i = 0; i < count; i++)
    {
        px = x + inner * cosines[i];
        py = y + inner * sines[i];
        out[0] = colors[1] | alpha_bits;
        out[1] = lib_screen_xy(px, py);
        out[2] = colors[2] | alpha_bits;
        out[3] = lib_screen_xy(x + middle * cosines[i], y + middle * sines[i]);
        out += 4;
    }

    tag = reinterpret_cast<GsGifTag*>(out);
    tag->tag = GIF_TAG_NREG(1) | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    out[2] = 0x4C;
    out[3] = GS_REGISTER_PRIM;
    tag = reinterpret_cast<GsGifTag*>(out + 4);
    tag->tag = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | (count * 2);
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_RGBAQ;
    tag->fields.register1 = GIF_REGISTER_XYZ2;
    out += 6;
    red = (colors[2] & 0xFF) * (color & 0xFF) / 255;
    green = ((colors[2] >> 8) & 0xFF) * ((color >> 8) & 0xFF) / 255;
    blue = ((colors[2] >> 16) & 0xFF) * ((color >> 16) & 0xFF) / 255;

    if (red > 0xFF)
    {
        red = 0xFF;
    }

    if (green > 0xFF)
    {
        green = 0xFF;
    }

    if (blue > 0xFF)
    {
        blue = 0xFF;
    }

    u32 centre = alpha_bits | ((blue << 16) | (red | (green << 8)));
    u32 rim_red = (colors[3] & 0xFF) * (color & 0xFF) / 255;
    u32 rim_green = ((colors[3] >> 8) & 0xFF) * ((color >> 8) & 0xFF) / 255;
    u32 rim_blue = ((colors[3] >> 16) & 0xFF) * ((color >> 16) & 0xFF) / 255;

    if (rim_red > 0xFF)
    {
        rim_red = 0xFF;
    }

    if (rim_green > 0xFF)
    {
        rim_green = 0xFF;
    }

    if (rim_blue > 0xFF)
    {
        rim_blue = 0xFF;
    }

    u32 edge = (rim_blue << 16) | (rim_red | (rim_green << 8));

    for (s32 i = 0; i < count; i++)
    {
        px = x + middle * cosines[i];
        py = y + middle * sines[i];
        out[0] = centre;
        out[1] = lib_screen_xy(px, py);
        out[2] = edge;
        out[3] = lib_screen_xy(x + outer * cosines[i], y + outer * sines[i]);
        out += 4;
    }

    return out;
}

/**
 * @brief Send the data on VIF1 in normal mode.
 * @param channel DMA channel; unused.
 */
void LibClass172960::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = packet_quadwords;
    *D1_MADR = packet_address;
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the packet.
 * @param channel DMA channel; unused.
 */
void LibClass172960::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the object's DMA submission on VIF1. */
void LibClass172960::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/**
 * @brief Rebuild the glare packet: take the colour from a parent light, project the object's position, fade the glare
 *        by how far it faces the camera and how far it is off screen, flash the whole display when facing it, then let
 *        every builder draw its sprite along the line from the object through the screen centre.
 * @param matrix Camera.
 * @param context Packet building context; unused.
 */
void LibClass172960::build_packet(const void* matrix, void* context)
{
    LibCamera* camera = (LibCamera*)matrix;
    resident_packet_rewind(packet);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    *cursor++ = 0;
    u32* direct = reinterpret_cast<u32*>(cursor) + 1;
    *reinterpret_cast<u32*>(cursor) = 0x06008000;
    *cursor++ = 0;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));

    if (unk23d)
    {
        LibLight* light = static_cast<LibLight*>(parent_transform);

        if (light && light->type_id == 3)
        {
            unk22c = light->color.w;
            float green = light->color.y;
            float red = light->color.x;
            float blue = light->color.z;
            unk230 = (u32)(255.0f * red) | (u32)(255.0f * green) << 8 | (u32)(255.0f * blue) << 16;
        }
    }

    float size = 0.001953125f * camera->projection_distance;
    float angle = -camera->roll;
    float scale_x = (camera->screen_max.x - camera->screen_min.x) / 640.0f;
    float scale_y = (camera->screen_max.y - camera->screen_min.y) / 448.0f;

    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    LibMatrix44Value screen;
    screen = func_004CF7C0(camera->projection_matrix, camera->view_matrix);
    ee_transpose_matrix(&screen, &screen);
    FieldVec4B camera_position;
    camera_position.x = matrix_row(&camera->transform, 0)->w;
    camera_position.y = matrix_row(&camera->transform, 1)->w;
    camera_position.z = matrix_row(&camera->transform, 2)->w;
    camera_position.w = 1.0f;
    FieldVec4B position;
    position.x = matrix_row(&transform, 0)->w;
    position.y = matrix_row(&transform, 1)->w;
    position.z = matrix_row(&transform, 2)->w;
    position.w = 1.0f;
    FieldVec4B axis;
    LibMatrix44Value inverse;
    const LibMatrix44Value* camera_matrix = &camera->transform;
    inverse = func_004CF0B0(*camera_matrix);
    FieldVec4B view(0.0f, 0.0f, camera->unk244, 1.0f);
    view = func_004CF830(view, inverse);
    FieldVec4B to_object;
    axis = camera_position + view - position;
    to_object = position - camera_position;
    lib_normalize_vector3(&to_object.x);
    lib_normalize_vector3(&view.x);
    float dot = to_object.x * view.x + to_object.y * view.y + to_object.z * view.z;
    vu0_load_matrix(&screen);
    float glare = dot * (unk22c * dot);

    if (dot < 0.0f)
    {
        return;
    }

    glare *= glare;
    FieldVec4A screen_position;
    vu0_start_microprogram_vf5(&position);
    vu0_wait_microprogram();
    vu0_read_vf6(&screen_position);

    if (screen_position.x < camera->screen_min.x)
    {
        glare -= 0.004f * (camera->screen_min.x - screen_position.x);
    }

    if (screen_position.y < camera->screen_min.y)
    {
        glare -= 0.004f * (camera->screen_min.y - screen_position.y);
    }

    if (screen_position.x > camera->screen_max.x)
    {
        glare -= 0.004f * (screen_position.x - camera->screen_max.x);
    }

    if (screen_position.y > camera->screen_max.y)
    {
        glare -= 0.004f * (screen_position.y - camera->screen_max.y);
    }

    if (unk240)
    {
        glare *= unk240->coverage;
        unk240->set_query((s32)(screen_position.x - camera->screen_min.x), (s32)(screen_position.y - camera->screen_min.y), (u32)screen_position.z);
    }

    if (glare <= 0.0f)
    {
        return;
    }

    *cursor++ = GIF_TAG_NREG(1) | 3;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0x48;
    *cursor++ = GS_REGISTER_ALPHA_1;
    u64 zbuf = 0x32000000 | ((u64)1 << 32);
    *cursor++ = zbuf;
    *cursor++ = GS_REGISTER_ZBUF_1;
    *cursor++ = 0x30000;
    *cursor++ = GS_REGISTER_TEST_1;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    LibCameraContext* display = static_cast<LibRenderer*>(owner)->display;

    if (unk23e)
    {
        float flash = dot * dot;
        flash *= flash;
        flash *= flash;
        flash *= flash;
        flash -= 0.5f;

        if (unk240)
        {
            flash *= unk240->coverage;
        }

        if (flash > 0.0f)
        {
            flash = ee_min(flash, 1.0f);
            cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
            *cursor++ = GIF_TAG_NREG(1) | 2;
            *cursor = 0;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
            cursor++;
            *cursor++ = GS_PRIM_SPRITE | GS_PRIM_ABE;
            *cursor++ = GS_REGISTER_PRIM;
            *cursor++ = (u32)(unk230 | (s32)(128.0f * flash) << 24);
            *cursor++ = GS_REGISTER_RGBAQ;
            LibDisplayArea* area = &display->display_area;
            s32 strips = area->width / 64;
            s32 left = (0x800 - area->width / 2) * 16;
            s32 top = (0x800 - area->height / 2) * 16;
            *cursor++ = (s64)strips | GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST;
            *cursor = 0;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_XYZ2;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register1 = GIF_REGISTER_XYZ2;
            cursor++;

            for (s32 i = 0; i < strips; i++)
            {
                *cursor++ = (s64)top << 16 | (s64)(left + i * 0x400);
                *cursor++ = (s64)(top + area->height * 16) << 16 | (s64)(left + (i + 1) * 0x400);
            }

            resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
        }
    }

    LibListSentinel* node = sentinel.next;

    for (;;)
    {
        if (at_list_end(&sentinel, node))
        {
            break;
        }

        LibClass1728C0* builder = static_cast<LibClass1728C0*>(node);
        FieldVec4B point;
        point = position + axis * builder->axis_offset;
        vu0_start_microprogram_vf5(&point);
        vu0_wait_microprogram();
        vu0_read_vf6(&point);
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(builder->func_00421650(resident_packet_reserve(packet, 0), point.x, point.y, unk230, size,
                                                                                          angle, glare, scale_x, scale_y)));
        node = node->next;
    }

    cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 3;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0x44;
    *cursor++ = GS_REGISTER_ALPHA_1;
    *cursor++ = func_004DBCA0(display, 4);
    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = func_004DBCA0(display, 1);
    *cursor++ = GS_REGISTER_ZBUF_1;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    packet_quadwords = resident_packet_end_unmask_path3(packet);
    *direct = VIF_DIRECTHL(packet_quadwords - 2);
    packet_address = resident_packet_get_address(packet);
    unk63 = 1;
}

/** @brief Destroy the list receiver and its embedded sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

/** @brief Allocate a packet big enough for every builder in the list, plus 20 quadwords. */
void LibClass172960::allocate_packet()
{
    s32 size = 20;
    LibListSentinel* node = sentinel.next;

    for (;;)
    {
        if (&sentinel == node)
        {
            break;
        }

        size += static_cast<LibClass1728C0*>(node)->func_00424860();
        node = node->next;
    }

    packet = new (0) LibPacketBuffer(size);
}

/** @brief Release the object at unk240 if unk23d is set, then queue the transform for release. */
void LibClass172960::destroy()
{
    if (unk23d && unk240)
    {
        lib_object_detach_owner(unk240);
        unk240->destroy();
        unk240 = 0;
    }

    LibTransformOwner::destroy();
}

/** @brief Delete the packet, then release the object at unk240 and delete the builders if unk23d is set. */
LibClass172960::~LibClass172960()
{
    delete packet;

    if (unk23d)
    {
        if (unk240)
        {
            lib_object_detach_owner(unk240);
            unk240->destroy();
        }

        LibListSentinel* node = sentinel.next;

        for (;;)
        {
            if (&sentinel == node)
            {
                break;
            }

            LibListSentinel* next = node->next;
            delete node;
            node = next;
        }
    }
}

/** @brief Initialize the transform with an empty builder list and no packet. */
LibClass172960::LibClass172960() : packet(0)
{
    unk65 = 0;
    unk230 = 0xFFFFFF;
    unk23c = 0;
    unk23d = 0;
    unk23e = 1;
    unk240 = 0;
    set_type_id(0x1000);
}

/**
 * @brief Return the size of the builder's packet.
 * @return Size, in quadwords.
 */
s32 LibClass1728E0::func_00424860()
{
    return unk20 * unk1c * 7 / 2 + 4;
}

/** @brief Destroy the builder. */
LibClass172900::~LibClass172900()
{
}

/**
 * @brief Return the size of the builder's packet.
 * @return Size, in quadwords.
 */
s32 LibClass172900::func_00424860()
{
    return segments / 2 + segments * 2 + 9;
}

/** @brief Destroy the builder. */
LibClass172920::~LibClass172920()
{
}

/**
 * @brief Return the size of the builder's packet.
 * @return Always 398 quadwords.
 */
s32 LibClass172920::func_00424860()
{
    return 398;
}

/** @brief Destroy the builder. */
LibClass172940::~LibClass172940()
{
}

/**
 * @brief Return the size of the builder's packet.
 * @return Always 230 quadwords.
 */
s32 LibClass172940::func_00424860()
{
    return 230;
}

/** @brief Draw in bucket 9. */
void LibClass172960::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/**
 * @brief Return the bounding sphere Lib culls against.
 * @return Sphere in a local of this function: zero centre and a radius of 1e30, so the object is never culled.
 */
const LibVector4* LibClass172960::get_bounding_sphere()
{
    s32 stack[4];
    stack[0] = 0;
    stack[3] = 0x7149F2CA;
    stack[1] = 0;
    s32* result = stack;
    stack[2] = 0;
    return reinterpret_cast<const LibVector4*>(result);
}
