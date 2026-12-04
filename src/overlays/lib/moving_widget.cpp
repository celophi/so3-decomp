#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/string_label.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/character_names.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/grid_bounds_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/item_allocation.h"
#include "sdk/main/libm_guess_0013F3E0.h"

extern "C" s32 lib_allocate_drawing_storage(LibStorageBlock0C* storage, s32 word_count);

/** @brief Destroy the panel. */
inline LibClass1722E0::~LibClass1722E0()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

/** @brief Destroy the widget. */
inline LibClass175170::~LibClass175170()
{
}

/** @brief Release the widget storage and destroy its bases. */
inline ItemCreationClass175030::~ItemCreationClass175030()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172600::~ItemCreationClass172600()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172870::~ItemCreationClass172870()
{
}

/**
 * @brief Set the movement target and reset its completion flags.
 * @param x Target horizontal coordinate.
 * @param y Target vertical coordinate.
 * @param duration Duration in seconds, converted to sixty frames per second.
 */
void LibMovementState::set_move_target(float x, float y, float duration)
{
    target.x = x;
    target.y = y;
    move_frames = 60.0f * duration;
    speed_ready = 0;
    arrived = 0;
}

/**
 * @brief Pack an XYZ2 value.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth.
 * @return XYZ2 register value.
 */
static inline u64 lib_sprite_xyz(s32 x, s32 y, s32 z)
{
    return (u64)z << 32 | ((u64)x | (u64)y << 16);
}

/**
 * @brief Rebuild the drawing packet: the 32x32 sprite at the position relative to an origin, after a half-alpha copy
 *        of it 4 pixels down and to the right.
 * @param origin Origin the position is relative to, or null for the screen's.
 * @param depth Z value of the vertices.
 * @param alpha Draw alpha, scaled by the state's own alpha over 128.
 */
void LibMovementState::func_00466E70(const LibVector4* origin, u32 depth, float alpha)
{
    u64* packet = reinterpret_cast<u64*>(unk00.dma_address);
    packet[0] = 0x70000008;
    packet[2] = GIF_TAG_NREG(14) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    packet[3] = 0x005353153531F077;
    packet[4] = 0x8007FF0001300000;
    packet[5] = 0x0107FF0622C10400;
    packet[6] = 0x356;
    packet[7] = 0;
    float x;
    float y;
    FieldRuntime* runtime = g_field_runtime;
    float scale_x = runtime->screen_scale_x;
    float scale_y = runtime->screen_scale_y;
    float offset_x = runtime->screen_offset_x;
    float offset_y = runtime->screen_offset_y;

    if (origin == 0)
    {
        y = 0.0f;
        x = y;
    }
    else
    {
        x = origin->x;
        y = origin->y;
    }

    x += position.x - 32.0f;
    y += position.y;
    float level = (alpha * this->alpha) / 128.0f;
    s32 left = (s32)(offset_x + x * scale_x);
    s32 right = (s32)(offset_x + (32.0f + x) * scale_x);
    s32 top = (s32)(offset_y + y * scale_y);
    s32 bottom = (s32)(offset_y + (32.0f + y) * scale_y);
    packet[8] = (u64)(s32)(0.5f * level) << 24;
    packet[9] = 0x0A080008;
    packet[10] = lib_sprite_xyz(left + 0x40, top + 0x40, depth);
    packet[11] = 0x0BF801F8;
    packet[12] = lib_sprite_xyz(right + 0x40, bottom + 0x40, depth);
    packet[13] = (u64)(s32)level << 24 | 0x808080;
    packet[14] = 0x0A080008;
    packet[15] = lib_sprite_xyz(left, top, depth);
    packet[16] = 0x0BF801F8;
    packet[17] = lib_sprite_xyz(right, bottom, depth);
}

/**
 * @brief Measure an offset's length from the absolute values of its components.
 * @param x Horizontal offset.
 * @param y Vertical offset.
 * @return Length.
 */
static inline float movement_length(float x, float y)
{
    float abs_x = ee_abs(x);
    float abs_y = __s_abs(y);
    float squared = abs_x * abs_x + abs_y * abs_y;
    return __sqrt(squared, squared);
}

/**
 * @brief Move towards the target by the speed scaled by the frame rate, arriving once within a quarter pixel.
 * @return Whether the position changed.
 */
bool LibMovementState::step()
{
    bool changed = false;

    if (!arrived)
    {
        for (s32 moved = 0;; moved++)
        {
            float dx = target.x - position.x;
            float dy = target.y - position.y;
            float distance = __s_abs(movement_length(dx, dy));

            if (!(distance < 0.25f))
            {
                if (moved)
                {
                    break;
                }

                if (!speed_ready)
                {
                    speed = distance / move_frames;
                    speed_ready++;
                }

                float step = speed * field_rate(g_field_runtime);

                if (!(step <= distance))
                {
                    step = distance;
                }

                float angle = func_00142148(dy, dx);

                position.x += step * lib_cosine_degree9(angle);
                position.y += step * lib_sine_degree9(angle);
            }
            else
            {
                arrived = 1;
                on_arrived();
                break;
            }
        }
    }

    if (position.x != previous_position.x || position.y != previous_position.y)
    {
        changed = true;
    }

    previous_position = position;
    return changed;
}

/**
 * @brief Allocate the drawing storage and show the state at a position at full alpha.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return One on success, or zero when the storage couldn't be allocated.
 */
s32 LibMovementState::init_position(float x, float y)
{
    if (!lib_allocate_drawing_storage(&unk00, 0x12))
    {
        return 0;
    }

    position.x = x;
    position.y = y;
    alpha = 128.0f;
    speed_ready = 0;
    arrived = 1;
    return 1;
}

/** @brief Build the packet once, at the container's position, and point the widget's packet at it. */
void ItemCreationClass175030::draw()
{
    if (!unk3b)
    {
        LibContainer* owner = container;
        LibCallbackTransform& transform = *owner;

        func_00466E70(&transform.translation, transform.unka4 + unk34, owner->unkE0);
        packet = packet_tag = reinterpret_cast<u64*>(unk00.dma_address);
        unk3b = 1;
    }
}

/** @brief Move one step and redraw when the position changed. */
void ItemCreationClass175030::func_00413D20()
{
    if (step())
    {
        needs_redraw = 1;
    }
}

typedef struct LibFieldWidgetState
{
    u8 pad00[0x34];
    u32 unk34;
    u8 pad38;
    u8 unk39;
    u8 pad3a[6];
    LibMovementState movement;
} LibFieldWidgetState;

/**
 * @brief Initialize the moving widget storage and position, then set its drawing flags.
 * @param object Moving widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return One on success, or zero when storage initialization fails.
 */
extern "C" s32 lib_moving_widget_init_position(LibClass175030* object, float x, float y)
{
    LibFieldWidgetState* state = (LibFieldWidgetState*)object;

    if (!state->movement.init_position(x, y))
    {
        return 0;
    }

    state->unk34 = 8;
    state->unk39 = 1;
    return 1;
}

// TODO: The cursor's destructor inlines LibCallbackTransform's (which text_0044ABE0 keeps out of line) but not
// LibClass172000's, so the base destructor is only inline in this unit and the inline depth is one here.
inline LibCallbackTransform::~LibCallbackTransform()
{
}
