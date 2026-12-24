#ifndef SO3_OVERLAYS_LIB_SELECTION_CURSOR_H
#define SO3_OVERLAYS_LIB_SELECTION_CURSOR_H

#include "types.h"
#include "main/decode.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/moving_widget.h"

/** Selection cursor: a callback transform with a movement state that slides it between positions; vtable D_175070. */
class LibSelectionCursor : public LibCallbackTransform, public LibMovementState
{
public:
    /** @brief Initialize the cursor transform. */
    LibSelectionCursor()
    {
#ifndef SO3_FIELD_1070
        type_id = 0x6FF0;
#endif
    }

    virtual ~LibSelectionCursor();

    /** @brief Mark the DMA pending and queue the cursor's packet. */
    virtual void render();

    /**
     * @brief Virtual slot 0x84.
     * @param first First value.
     * @param second Second value.
     * @param third Third value.
     */
    virtual void update_and_draw(bool first, bool second, bool third);

    /**
     * @brief Finish the cursor's drawing packet.
     * @param value Notification word.
     */
    virtual void on_packet_complete(u32 value);

    /**
     * @brief Reset the translation, set the drawing codes and depth, and place the cursor.
     * @param code Drawing code.
     * @param first First drawing value.
     * @param second Second drawing value.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param z Depth.
     */
    void init(s32 code, u32 first, u32 second, float x, float y, float z);
};

#endif
