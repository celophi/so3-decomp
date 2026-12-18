#ifndef SO3_OVERLAYS_LIB_MARKER_H
#define SO3_OVERLAYS_LIB_MARKER_H

#include "types.h"
#include "overlays/lib/ui_object.h"

class ItemCreationClass172870;

typedef ItemCreationClass172870 LibClass172870;

/**
 * @brief Allocate marker drawing storage and initialize its rectangle and colors.
 * @param object Marker widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return One on success, or zero if storage cannot be allocated.
 */
s32 lib_marker_init_rectangle(ItemCreationClass172870* object, float x, float y, float width, float height);

/** Partial widget with resident vtable at 0x172870. */
class ItemCreationClass172870 : public LibWidget
{
public:
    /** @brief Initialize the widget storage and select kind 6. */
    inline ItemCreationClass172870();

    virtual ~ItemCreationClass172870();

    /** @brief Draw the marker widget. */
    virtual void draw();

    /**
     * @brief Set the marker color to a packed RGB color brightened by 1.8, and mark the marker for redraw.
     * @param color Packed RGB color; each channel is clamped to 255 after brightening.
     */
    void set_bright_color(u32 color);

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    u32 unk50;
    u32 unk54;
};

#endif
