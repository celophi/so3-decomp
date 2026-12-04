#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/selection_cursor.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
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

// TODO: The cursor's destructor inlines LibCallbackTransform's (which text_0044ABE0 keeps out of line) but not
// LibClass172000's, so the base destructor is only inline in this unit and the inline depth is one here.
inline LibCallbackTransform::~LibCallbackTransform()
{
}

#pragma push
#pragma inline_depth(1)

LibSelectionCursor::~LibSelectionCursor()
{
}
#pragma pop

/**
 * @brief Finish the cursor's drawing packet.
 * @param value Notification word.
 */
void LibSelectionCursor::on_packet_complete(u32 value)
{
    lib_finish_packet(this);
}

/** @brief Mark the DMA pending and queue the cursor's packet. */
void LibSelectionCursor::render()
{
    dma_pending = 1;
    func_00461830(&this->LibMovementState::unk00, static_cast<LibDmaCallbacks*>(this));
}

/**
 * @brief Move the cursor one step and redraw it when asked.
 * @param first Nothing happens unless set.
 * @param second Step the movement; a changed position marks the geometry dirty.
 * @param third Rebuild the packet if the geometry is dirty, then mark the cursor for drawing.
 */
void LibSelectionCursor::func_0044B100(bool first, bool second, bool third)
{
    if (!first)
    {
        return;
    }

    if (second && step())
    {
        geometry_dirty = 1;
    }

    if (third)
    {
        if (geometry_dirty)
        {
            func_00466E70(0, unka4, 128.0f);
        }

        unk63 = 1;
    }
}

/**
 * @brief Reset the translation, set the drawing codes and depth, and place the cursor.
 * @param code Drawing code.
 * @param first First drawing value.
 * @param second Second drawing value.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth.
 */
void LibSelectionCursor::init(s32 code, u32 first, u32 second, float x, float y, float z)
{
    translation.x = 0.0f;
    translation.y = 0.0f;
    translation.z = 0.0f;
    translation.w = 1.0f;
    set_codes_and_z(code, first, z, second, 0);
    init_position(x, y);
}
