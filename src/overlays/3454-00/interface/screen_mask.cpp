#include "overlays/3454-00/interface/screen_mask.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_packets.h"

/**
 * @brief Build the packet that covers the viewport with the current color, in columns 32 pixels wide.
 * @param self Screen fade.
 * @param buffer_index Which of the two packets to build.
 */
void build_screen_fade_packet(BattleScreenFade* self, s32 buffer_index)
{
    self->is_buffer_ready[buffer_index] = 0;
    LibPacketBuffer* packet = self->packets[buffer_index];
    resident_packet_rewind(packet);
    packet->is_blended = 1;
    resident_packet_set_alpha_2(packet, g_blend_mode_alphas[self->settings.blend_mode]);
    s32 left = self->left;
    s32 top = self->top;
    s32 bottom = self->bottom;
    s32 width = self->right - left;
    s32 column_count = width / 32;

    for (s32 i = 0; i < column_count; i++)
    {
        s32 column = left + i * 32;
        resident_packet_add_rectangle(packet, column, top, column + 32, bottom, self->depth,
                                      (self->color & 0xFFFFFF) | (u32)((float)(self->color >> 24) * self->opacity) << 24);
    }

    self->is_buffer_ready[buffer_index] = 1;
}

/**
 * @brief Return the battle state bits that pause a kind of effect.
 * @param kind Kind of effect.
 * @return Bits to test.
 */
static inline s32 get_pause_mask(u8 kind)
{
    if (kind == 2)
    {
        return 8;
    }

    if (kind == 0)
    {
        return 0;
    }

    return 0xB;
}

/**
 * @brief Blend two colors by the elapsed part of a duration.
 * @param color Receives the blend; must be 0 before the call.
 * @param first Color at the start.
 * @param second Color at the end.
 * @param time Elapsed time.
 * @param duration Duration.
 */
static inline void blend_colors(u32& color, const u32& first, const u32& second, float time, float duration)
{
    for (s32 i = 0; i < 4; i++)
    {
        s32 from = (first >> (i * 8)) & 0xFF;
        s32 to = (second >> (i * 8)) & 0xFF;
        color |= (s32)(from + time * (to - from) / duration) << (i * 8);
    }
}

/** @brief Wait, fade in, hold, fade out and wait again, then keep the last color until the fade is closed. */
void BattleScreenFade::update()
{
    u32 blended = 0;
    u8 kind = pause_kind;
    float ticks = g_battle->frame_ticks;

    if (kind == 4 && g_battle->status->phase >= 7)
    {
        is_closing = 1;
    }

    s32 mask = get_pause_mask(kind);

    if (!(mask & g_battle->status->pause_flags))
    {
        switch (step)
        {
        case 0:
            time += ticks;

            if (settings.start_delay <= time)
            {
                time = 0.0f;
                is_packet_ready = 1;

                if (settings.skips_fade_in != 0)
                {
                    if (!(settings.hold_time <= 0.0f))
                    {
                        step += 2;
                    }
                    else
                    {
                        step += 3;
                    }
                }
                else
                {
                    step++;
                }
            }

            break;
        case 1:
            blend_colors(blended, settings.start_color, settings.end_color, time, settings.fade_in_time);
            color = blended;
            time += ticks;

            if (settings.fade_in_time <= time)
            {
                time = 0.0f;
                color = settings.end_color;
                step++;
            }

            break;
        case 2:
            time += ticks;

            if (ends_hold || (settings.hold_time <= time && !(settings.hold_time < 0.0f)))
            {
                time = 0.0f;

                if (!(settings.fade_out_time <= 0.0f))
                {
                    step++;
                }
                else if (!(settings.end_delay <= 0.0f))
                {
                    step += 2;
                }
                else
                {
                    step += 3;
                }
            }

            break;
        case 3:
            time += ticks;

            if (settings.fade_out_time <= time)
            {
                color = settings.start_color;
                time = 0.0f;

                if (!(settings.end_delay <= 0.0f))
                {
                    step++;
                }
                else
                {
                    step += 2;
                }
            }
            else
            {
                blend_colors(blended, settings.end_color, settings.start_color, time, settings.fade_out_time);
                color = blended;
            }

            break;
        case 4:
            time += ticks;

            if (settings.end_delay <= time)
            {
                time = 0.0f;
                step++;
            }

            break;
        default:
        {
            s32 is_done = 1;
            is_finished = is_done;

            if (closes_when_finished)
            {
                is_closing = is_done;
            }

            break;
        }
        }
    }

    if (is_closing)
    {
        is_packet_ready = 0;
        lib_object_detach_owner(this);
        destroy();
        return;
    }

    if (is_packet_ready != 0)
    {
        build_screen_fade_packet(this, fill_index);
    }
}

/**
 * @brief Create the packets of the fade and start it over the whole viewport.
 * @param new_settings Colors and durations.
 * @param new_depth Depth to draw at.
 * @param new_pause_kind Which pauses stop the fade.
 * @return One, or zero if there was no memory for the packets.
 */
s32 BattleScreenFade::start(const BattleScreenFadeSettings* new_settings, s32 new_depth, u16 new_pause_kind)
{
    if (!(create_screen_packets(0xA8) & 0xFF))
    {
        return 0;
    }

    step = 0;
    unk121 = 0;
    unk122 = 0;
    unk123 = 0;
    memcpy(&settings, new_settings, sizeof(settings));
    s32 state = new_pause_kind & 0xFF;
    s32 width = g_battle->viewport_left;
    width = g_battle->viewport_right - width;
    s32 height = g_battle->viewport_top;
    height = g_battle->viewport_bottom - height;
    left = 0;
    top = 0;
    right = width;
    bottom = height;
    depth = new_depth;
    color = settings.start_color;
    time = 0;
    opacity = 1.0f;
    is_packet_ready = 0;
    is_closing = 0;
    ends_hold = 0;
    is_finished = 0;
    closes_when_finished = 0;
    pause_kind = new_pause_kind;

    if (state == 3 || state == 4)
    {
        draw_bucket_index = 9;
    }

    return 1;
}

/** @brief Start without a color, drawn in bucket 10. */
BattleScreenFade::BattleScreenFade()
{
    bottom = 0;
    right = 0;
    top = 0;
    left = 0;
    draw_bucket_index = 10;
    type_id = 0x4001;
}
