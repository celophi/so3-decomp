#include "overlays/3253-00/interface/factor_tooltip.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"

// TODO: Only matches at optimization level 4, which the original file was probably compiled with.
#pragma push
#pragma optimization_level 4
/** @brief Build the packet once: a background inset by two pixels, then a two-pixel border on each side. */
void EquipTooltipFrame::draw()
{
    if (!packet_ready)
    {
        LibContainer* owner = container;
        LibCallbackTransform& transform = *owner;
        float alpha = (draw_alpha * lib_container_alpha(owner)) / 128.0f;
        float left = transform.translation.x + rect.x;
        float top = transform.translation.y + rect.y;
        s32 depth = transform.depth;
        FieldRuntime* runtime = g_field_runtime;
        float scale_x = runtime->screen_scale_x;
        float offset_x = runtime->screen_offset_x;
        float scale_y = runtime->screen_scale_y;
        float offset_y = runtime->screen_offset_y;
        float right = left + rect.width;
        float bottom = top + rect.height;
        u64 color = (u32)alpha << 24;
        u64* cursor = reinterpret_cast<u64*>(unk40.dma_address);
        packet = packet_tag = cursor;
        cursor[0] = 0x70000008;
        *reinterpret_cast<s64*>(&cursor[2]) = static_cast<s64>(GIF_TAG_NREG(14) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1);
        cursor[3] = 0x00F5555555515510;
        cursor[4] = 0x246;
        cursor[5] = color | 0xA0D0D0;
        s32 inner_top = (s32)(offset_y + (2.0f + top) * scale_y);
        s32 outer_top = (s32)(offset_y + top * scale_y);
        s32 inner_left = (s32)(offset_x + (2.0f + left) * scale_x);
        s32 outer_left = (s32)(offset_x + left * scale_x);
        s32 inner_bottom = (s32)(offset_y + scale_y * (bottom - 2.0f));
        s32 outer_bottom = (s32)(offset_y + scale_y * bottom);
        s32 inner_right = (s32)(offset_x + scale_x * (right - 2.0f));
        s32 outer_right = (s32)(offset_x + scale_x * right);
        cursor[6] = lib_frame_xyz(inner_left, inner_top, depth);
        cursor[7] = lib_frame_xyz(inner_right, inner_bottom, depth);
        cursor[8] = color | 0x80808;
        cursor[9] = lib_frame_xyz(outer_left, outer_top, depth);
        cursor[10] = lib_frame_xyz(outer_right, inner_top, depth);
        cursor[11] = lib_frame_xyz(outer_left, inner_top, depth);
        cursor[12] = lib_frame_xyz(inner_left, inner_bottom, depth);
        cursor[13] = lib_frame_xyz(inner_right, inner_top, depth);
        cursor[14] = lib_frame_xyz(outer_right, inner_bottom, depth);
        cursor[15] = lib_frame_xyz(outer_left, inner_bottom, depth);
        cursor[16] = lib_frame_xyz(outer_right, outer_bottom, depth);
        cursor[17] = 0;
        packet_ready = 1;
    }
}
#pragma pop

/**
 * @brief Show the tooltip with up to eight texts, once the cursor has rested long enough.
 * @param self Tooltip.
 * @param texts Text numbers, zero after the last one.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param delay Ticks to wait.
 */
void show_factor_tooltip(BattleFactorTooltip* self, Battle226F00Object8* texts, float x, float y, float delay)
{
    if (texts->unk0 > 0 && self->visible == 0)
    {
        self->position_z += g_field_runtime->rate;

        if (!(self->position_z < delay))
        {
            self->position_x = x;
            self->position_y = y;
            self->factor_ids[0] = texts->unk0;
            self->factor_ids[1] = texts->unk2;
            self->factor_ids[2] = texts->unk4;
            self->factor_ids[3] = texts->unk6;
            self->factor_ids[4] = texts->unk8;
            self->factor_ids[5] = texts->unka;
            self->factor_ids[6] = texts->unkc;
            self->factor_ids[7] = texts->unke;
            self->state = 1;
            self->visible = 1;
        }
    }
}

// TODO: Only matches at optimization level 4, which the original file was probably compiled with.
#pragma push
#pragma optimization_level 4
/**
 * @brief Lay the tooltip out on the step after it was shown: size the factor texts to its depth, fit the frame around
 * them and keep it on screen; then fade it in.
 */
void BattleFactorTooltip::update_state()
{
    switch (state)
    {
    case 1:
    {
        s32 slot = windows->text_slot;
        float width = 0.0f;
        float height = width;
        LibTextWidget* text = factor_texts;

        for (s32 i = 0; i < 8; i++, text++)
        {
            if (factor_ids[i])
            {
                lib_text_set_resource(text, slot, factor_ids[i], 0);
                text->enabled = 1;
                LibTextExtent* extent = lib_text_measure_bounds(text);

                if (!(extent->width <= width))
                {
                    width = extent->width;
                }

                height += extent->height + 1.8333334f;
            }
            else
            {
                text->enabled = 0;
            }
        }

        width += 12.0f;
        height += 10.166667f;
        frame.rect.width = width;
        frame.rect.height = height;
        frame.needs_redraw = 1;
        float x = position_x;
        float top = position_y;
        float right = x + width + 16.0f;

        if (!(right <= g_field_runtime->unk524))
        {
            x -= right - g_field_runtime->unk524;
        }

        float bottom = top + height + 16.0f;

        if (!(bottom <= g_field_runtime->unk528))
        {
            top -= bottom - g_field_runtime->unk528;
        }

        if (top < position_y)
        {
            float above = position_y - 37.0f;

            if (!(above - 16.0f < height))
            {
                top = above - height;
            }
        }

        set_position(x, top);
        alpha = 0.0f;
        state++;
        break;
    }

    case 2:
        alpha += 32.0f * field_rate(g_field_runtime);

        if (!(alpha < 128.0f))
        {
            alpha = 128.0f;
            state = 0;
        }

        geometry_dirty = 1;
        break;
    }
}
#pragma pop

struct Battle229210Object2
{
    u8 unk00[0x8E];
    s16 unk8c;
    u8 unk8e[0x3B];
    s8 unkcb;
    u8 unkcc[0x24];
    s32 unkf0;
    u8 unkf4[0x3D];
    s8 unk12d;
    u8 unk12e[0x6];
    u8 unk134[16];
    u8 unk144[0x8C8];
    s32 unk9ec;
    u8 unk9f0[0x10];
    s8 unka00;
};

struct Battle229210Object
{
    u8 unk00[0x1C];
    float unk18;
    float unk1c;
    u8 unk20[0x60];
    s32 unk80;
    s32 unk84;
    u8 unk88[0x4];
    s32 unk8c;
    u8 unk90[0x4];
    s32 unk94;
    u8 unk98[0x61];
    s8 unkf9;
    u8 unkfa[0x1A];
};

/**
 * @brief Set the tooltip up with its frame and eight empty texts.
 * @param self Tooltip.
 * @param windows Menu windows that own the tooltip.
 * @return One on success, else zero.
 */
s32 init_factor_tooltip(Battle229210Object2* self, void* windows)
{
    bool is_frame_ready;
    self->unkf0 = (s32)windows;
    lib_container_init((LibContainer*)self, 5, 0, 0, 0.0f, 0.0f, 0.0f);
    self->unk8c = 0x7FF2;

    if (lib_allocate_drawing_storage((LibStorageBlock0C*)self->unk134, 0x12) == 0)
    {
        is_frame_ready = 0;
    }
    else
    {
        self->unk12d = 1;
        is_frame_ready = 1;
    }

    if (!is_frame_ready)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkf4);
    Battle229210Object* text = (Battle229210Object*)self->unk144;
    float y = 6.0f;
    s32 index = 0;

    do
    {
        if (lib_text_init_resource_rectangle((LibTextWidget*)text, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f) == 0)
        {
            return 0;
        }

        text->unk18 = 6.0f;
        text->unk1c = y;
        text->unk8c = 0x3FEAAAAB;
        text->unk94 = 0;
        text->unk84 = 0x3F6AAAAB;
        text->unk80 = 0x3F6AAAAB;
        text->unkf9 = 0;
        lib_container_attach_widget((LibContainer*)self, (LibWidget*)text);
        text++;
        y += 23.833334f;
        index++;
    } while (index < 8);

    self->unk9ec = 0;
    self->unka00 = 0;
    self->unkcb = 0;
    return 1;
}
