#ifndef SO3_OVERLAYS_LIB_INDICATORS_H
#define SO3_OVERLAYS_LIB_INDICATORS_H

#include "types.h"
#include "main/decode.h"
#include "include_asm.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/resident_data.h"
#include "ee.h"
#include "vu0.h"
#include "clamp.h"
#include "angle.h"
#include "main/utility.h"
#include "overlays/lib/panel.h"

#ifdef __cplusplus
class ItemCreationClass172600;
class LibListIndicator;
#else
typedef struct ItemCreationClass172600 ItemCreationClass172600;
typedef struct LibListIndicator LibListIndicator;
#endif

#ifdef __cplusplus

typedef ItemCreationClass172600 LibClass172600;
typedef LibListIndicator LibClass1725D0;
#endif
#ifndef __cplusplus
typedef struct ItemCreationClass172600 ItemCreationClass172600;
typedef struct LibListIndicator LibListIndicator;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Place a list indicator and set its scroll extent and position.
 * @param object List indicator.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param height Bar height.
 * @param extent Size of one scroll step, as a share of the bar.
 * @param position Scroll position.
 * @return One on success, or zero if its storage could not be initialized.
 */
s32 lib_list_indicator_init(LibListIndicator* object, float x, float y, float height, float extent, float position);

/**
 * @brief Initialize the scalar indicator rectangle and storage.
 * @param object Scalar indicator widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return One on success, or zero when storage initialization fails.
 */
s32 func_0041AD10(ItemCreationClass172600* object, float x, float y, float width, float height);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
/** Partial 0x58-byte list indicator with vtable D_1725D0: a bar showing how far a list is scrolled. */
class LibListIndicator : public LibWidget
{
public:
    /** @brief Initialize the widget storage and select kind 3. */
    inline LibListIndicator();

    virtual ~LibListIndicator();

    /** @brief Draw the list indicator. */
    virtual void draw();

    /**
     * @brief Select widget kind 3, then place the indicator and set its scroll extent and position.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param height Bar height.
     * @param extent Size of one scroll step, as a share of the bar.
     * @param position Scroll position.
     */
    inline LibListIndicator(float x, float y, float height, float extent, float position);

    /**
     * @brief Set the scroll position and mark the indicator for redraw.
     * @param value Position, from 0 to 100.
     */
    void set_position(float value)
    {
        position = value;
        needs_redraw = 1;
    }

    /**
     * @brief Set the indicator's extent and mark it for redraw.
     * @param value New extent, in percent of the track.
     */
    void set_extent(float value)
    {
        extent = value;
        needs_redraw = 1;
    }

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    float extent;
    float position;
};

/** Partial widget with resident vtable at 0x172600. */
class ItemCreationClass172600 : public LibWidget
{
public:
    /** @brief Initialize the widget storage and select kind 5. */
    inline ItemCreationClass172600();

    virtual ~ItemCreationClass172600();

    /** @brief Advance the scalar indicator and mark it for refresh. */
    virtual void func_00413D20();

    /** @brief Draw the scalar indicator. */
    virtual void draw();

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    float unk50;
};

/**
 * @brief Read a container's alpha, which scales its widgets' alpha.
 * @param container Container.
 * @return Alpha, 128 for opaque.
 */
static inline float lib_widget_container_alpha(const LibContainer* container)
{
    return container->unkE0;
}
#endif

/**
 * @brief Pack a screen position for a GS XYZ register.
 * @param x Horizontal position, in 1/16 pixels.
 * @param y Vertical position, in 1/16 pixels.
 * @param z Depth.
 * @return Register value.
 */
static inline u64 lib_pack_xyz(s32 x, s32 y, s32 z)
{
    return (u64)z << 32 | ((u64)x | (u64)y << 16);
}

#endif
