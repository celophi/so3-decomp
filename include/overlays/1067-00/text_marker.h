#ifndef SO3_OVERLAYS_1067_00_TEXT_MARKER_H
#define SO3_OVERLAYS_1067_00_TEXT_MARKER_H

#include "types.h"
#include "overlays/lib/marker.h"

struct LibTextWidget;

/** Underline that follows a text widget, with vtable D_153170 in main data. */
class FieldTextUnderline : public LibMarker
{
public:
    /** @brief Start with no target and tracking off. */
    FieldTextUnderline();

    virtual ~FieldTextUnderline();

    /**
     * @brief Attach the marker to a target text and place it there.
     * @param target Text to follow, or null to place the marker at the origin with no size.
     * @param color Packed marker color.
     */
    void init_text_underline(LibTextWidget* target, u32 color);

    /**
     * @brief Set the marker's target text and move the marker over it.
     * @param target Text to follow, or null.
     */
    void set_underline_target(LibTextWidget* target);

    /** @brief Refresh the marker bounds when target tracking is enabled. */
    virtual void update_widget();

    void* target;
    u8 tracking;
};

#endif
