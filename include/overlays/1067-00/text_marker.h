#ifndef SO3_OVERLAYS_1067_00_TEXT_MARKER_H
#define SO3_OVERLAYS_1067_00_TEXT_MARKER_H

#include "overlays/lib/animation.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/multiline_text.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/save_data.h"

#ifdef __cplusplus
/** Field text marker with primary vtable at 0x153170. */
class FieldClass153170 : public ItemCreationClass172870
{
public:
    /** @brief Initialize the Field target marker. */
    FieldClass153170();

    /** @brief Destroy the Field target marker. */
    virtual ~FieldClass153170();

    /**
     * @brief Configure the marker for a text display.
     * @param target Text display used for the marker bounds.
     * @param color Packed marker color.
     */
    void func_0023B850(LibTextWidget* target, u32 color);

    /**
     * @brief Update the marker bounds.
     * @param target Text display to follow.
     */
    void func_0023B7E0(LibTextWidget* target);

    /** @brief Refresh the marker bounds when target tracking is enabled. */
    virtual void func_00413D20();

    void* unk58;
    u8 unk5c;
};

#endif

#endif
