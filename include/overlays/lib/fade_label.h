#ifndef SO3_OVERLAYS_LIB_FADE_LABEL_H
#define SO3_OVERLAYS_LIB_FADE_LABEL_H

#include "types.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/quad_widget.h"
#include "overlays/lib/text_widget.h"

#ifdef __cplusplus

/** Container with a quad frame and a text line that fade in, wait and fade out; vtable D_1746D0 in main data. */
class LibClass1746D0 : public LibContainer
{
public:
    /** @brief Start with an empty frame and text. */
    LibClass1746D0()
    {
        type_id = 0x6FF4;
    }

    /** @brief Destroy the text, the frame and the container. */
    virtual ~LibClass1746D0();

    /** @brief Run the show, wait and fade-out steps. */
    virtual void func_00412C40();

    /**
     * @brief Set up the frame and the text and attach them.
     * @param flags Bit 0 puts the frame at the right edge, bit 1 at the bottom.
     * @param color Index into the frame color table.
     * @param slot Text resource slot.
     * @param key Text resource key.
     * @return One on success, otherwise zero.
     */
    s32 init(u32 flags, s32 color, u32 slot, s32 key);

    LibClass174790 frame;
    LibTextWidget text;
    float timer;
    s32 state;
};
#endif

#endif
