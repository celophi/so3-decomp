#include "include_asm.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/lib/model.h"

/** @brief Scroll the coordinates, then pulse the colour over a 200-tick cycle and the glow if there is one. */
void FieldColorPulseEffect::update()
{
    scroll_y += 0.000625f * g_frame_ticks;

    if (scroll_y >= 1.0f)
    {
        scroll_y = 0.0f;
    }

    model->uv_offsets[3] = scroll_y;
    scroll_w += 0.00125f * g_frame_ticks;

    if (scroll_w >= 1.0f)
    {
        scroll_w = 0.0f;
    }

    model->uv_offsets[5] = scroll_w;
    timer += g_frame_ticks;

    if (timer >= 200.0f)
    {
        timer = 0.0f;
    }

    FieldVec4A colour(1.0f, 1.0f, 1.0f, 1.0f);

    if (timer < 35.0f)
    {
        colour.x += 0.4f * (timer / 35.0f);
        colour.y += 0.1f * (timer / 35.0f);
    }
    else
    {
        float fade = (165.0f - (timer - 35.0f)) / 165.0f;
        colour.x += 0.4f * fade;
        colour.y += 0.1f * fade;
    }

    LibModel* pulsed = model;
    reinterpret_cast<FieldVec4A&>(pulsed->color_modulation) = colour;
    pulsed->update_combined_color_factor();

    if (glow)
    {
        float strength;

        if (timer < 65.0f)
        {
            strength = 0.35f * (timer / 65.0f);
        }
        else
        {
            strength = 0.35f * ((135.0f - (timer - 65.0f)) / 135.0f);
        }

        glow->blend = strength;
    }
}

/** @brief Scroll both offsets a 64-unit cycle per second and apply them to the targets. */
void FieldScrollPairEffect::update()
{
    u += 1.0666667f * g_frame_ticks;

    if (u >= 64.0f)
    {
        u = 0.0f;
    }

    v -= 1.0666667f * g_frame_ticks;

    if (v <= -64.0f)
    {
        v = 0.0f;
    }

    targets[0]->x_offset = u;
    targets[1]->y_offset = v;
    targets[2]->x_offset = u;
    targets[3]->y_offset = v;
}

/** @brief Advance the offset, wrapping it at 128, and apply it to the target. */
void FieldScrollEffect::update()
{
    offset += speed * g_frame_ticks;

    if (offset >= 128.0f)
    {
        offset = 0.0f;
    }

    target->x_offset = offset;
}
