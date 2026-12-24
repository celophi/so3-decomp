#ifndef SO3_OVERLAYS_LIB_FADE_LABEL_H
#define SO3_OVERLAYS_LIB_FADE_LABEL_H

#include "types.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/quad_widget.h"
#include "overlays/lib/text_widget.h"

/** Container with a quad frame and a text line that fade in, wait and fade out; vtable D_1746D0 in main data. */
class LibFadeLabel : public LibContainer
{
public:
    /** @brief Start with an empty frame and text. */
    LibFadeLabel()
    {
#ifndef SO3_FIELD_1070
        type_id = 0x6FF4;
#endif
    }

    virtual ~LibFadeLabel();

    /** @brief Run the show, wait and fade-out steps. */
    virtual void update_state();

    /**
     * @brief Set up the frame and the text and attach them.
     * @param flags Bit 0 puts the frame at the right edge, bit 1 at the bottom.
     * @param color Index into the frame color table.
     * @param slot Text resource slot.
     * @param key Text resource key.
     * @return One on success, otherwise zero.
     */
    s32 init(u32 flags, s32 color, u32 slot, s32 key);

    LibGrowQuadWidget frame;
    LibTextWidget text;
    float timer;
    s32 state;
};

#endif
