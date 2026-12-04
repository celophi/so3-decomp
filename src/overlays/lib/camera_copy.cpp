#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/env_map_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/uv_scroll_vu0.h"
#include "overlays/lib/color_tint_vu0.h"
#include "include_asm.h"
#include "overlays/lib/camera_copy.h"
#include "overlays/lib/string_label.h"
#include "angle.h"
#include "vu0.h"
#include "clamp.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/image_header.h"
#include "main/resident_data.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/dma_queue.h"
#include "overlays/lib/model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/screen_strip_vu0.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/character_names.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/grid_bounds_vu0.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/item_allocation.h"

#pragma inline_depth(7)

// TODO: The resource widget's destructor inlines its base's, which other modules keep out of line, so the base
// destructor is only inline in this unit.
inline ItemCreationClass175110::~ItemCreationClass175110()
{
}

/**
 * @brief Report the list kind.
 * @return Nine.
 */
s32 LibClass174D70::get_default_list_kind()
{
    return 9;
}

/** @brief Copy the first display manager's camera transform (flag 0x1), fog (0x2) and view (0x4) to the others. */
void LibClass174D70::update()
{
    LibCamera* source = static_cast<LibCamera*>(managers[0]->current_display);

    if (source)
    {
        for (s32 i = 0; i < count; i++)
        {
            LibCamera* camera = static_cast<LibCamera*>(managers[i + 1]->current_display);

            if (camera)
            {
                if (flags & 0x1)
                {
                    camera->set_translation_vector(&source->translation);
                    camera->set_orientation(&source->orientation);
                    camera->set_scale_vector(&source->scale);
                }

                if (flags & 0x2)
                {
                    float offset;
                    float reciprocal_scale;

                    camera->fog_color = source->fog_color;
                    source->get_fog_coefficients(&offset, &reciprocal_scale);
                    camera->set_fog_coefficients(offset, reciprocal_scale);
                    camera->set_near_fog_fraction(source->near_fog_fraction);
                    camera->set_far_fog_fraction(source->far_fog_fraction);
                    camera->fog_enabled = source->fog_enabled;
                }

                if (flags & 0x4)
                {
                    camera->horizontal_fov = source->horizontal_fov;
                    camera->pixel_aspect = source->pixel_aspect;
                    camera->width_scale = source->width_scale;
                }
            }
        }
    }
}

/** @brief Free the buffer and detach. */
LibClass174D70::~LibClass174D70()
{
    delete[] unk3c;
}

/** @brief Start with no objects and flag 0x1 set. */
LibClass174D70::LibClass174D70()
{
    count = 0;
    flags = 1;
    unk3c = 0;
}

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
