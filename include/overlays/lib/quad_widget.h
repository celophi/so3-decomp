#ifndef SO3_OVERLAYS_LIB_QUAD_WIDGET_H
#define SO3_OVERLAYS_LIB_QUAD_WIDGET_H

#include "types.h"
#include "overlays/lib/ui_object.h"

#ifdef __cplusplus

/** Corner of a LibClass174790 quad, relative to the widget's position. */
struct LibQuadCorner
{
    /** @brief Start at the widget's position. */
    LibQuadCorner()
    {
        x = y = 0.0f;
    }

    float x;
    float y;
};

/** Quad widget that grows in and then settles, with vtable D_174790 in main data. */
class LibClass174790 : public LibWidget
{
public:
    /** @brief Start as an empty quad widget. */
    LibClass174790()
    {
        unk38 = 0x11;
    }

    /** @brief Release the drawing storage and the widget base. */
    virtual ~LibClass174790();

    /** @brief Advance the grow-in animation and request a redraw. */
    virtual void func_00413D20();

    /** @brief Write the quad into the drawing packet. */
    virtual void draw();

    /**
     * @brief Set the quad's position, color and shape, and allocate its drawing storage.
     * @param color Packed vertex color.
     * @param mirrored Nonzero to mirror the quad horizontally.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width Extra width added to the quad.
     * @return One on success, or zero if the storage couldn't be allocated.
     */
    s32 init(u32 color, u32 mirrored, float x, float y, float width);

    LibStorageBlock0C storage;
    u8 unk4c[4];
    LibQuadCorner corners[4];
    u32 color;
    float scale_x;
    float scale_y;
    float speed;
    s32 state;
};
#endif

#endif
