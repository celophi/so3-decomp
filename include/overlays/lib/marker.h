#ifndef SO3_OVERLAYS_LIB_MARKER_H
#define SO3_OVERLAYS_LIB_MARKER_H

#include "types.h"
#include "overlays/lib/ui_object.h"

#ifdef __cplusplus
class ItemCreationClass172870;
#else
typedef struct ItemCreationClass172870 ItemCreationClass172870;
#endif

#ifdef __cplusplus
typedef ItemCreationClass172870 LibClass172870;
#endif
#ifndef __cplusplus
typedef struct ItemCreationClass172870 ItemCreationClass172870;
#endif

#ifdef __cplusplus
extern "C" {
#endif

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

/**
 * @brief Set the marker color to a packed RGB color brightened by 1.8, and mark the marker for redraw.
 * @param object Marker widget.
 * @param color Packed RGB color; each channel is clamped to 255 after brightening.
 */
void func_00420D20(ItemCreationClass172870* object, u32 color);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Partial widget with resident vtable at 0x172870. */
class ItemCreationClass172870 : public LibWidget
{
public:
    /** @brief Initialize the widget storage and select kind 6. */
    inline ItemCreationClass172870();

    virtual ~ItemCreationClass172870();

    /** @brief Draw the marker widget. */
    virtual void draw();

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    u32 unk50;
    u32 unk54;
};
#endif

#endif
