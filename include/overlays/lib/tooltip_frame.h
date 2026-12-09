#ifndef SO3_OVERLAYS_LIB_TOOLTIP_FRAME_H
#define SO3_OVERLAYS_LIB_TOOLTIP_FRAME_H

#include "types.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"

#ifdef __cplusplus
/** Contextual tooltip widget with its owned DMA storage and resident table, with vtable D_1797B0 in main data. */
class EquipTooltipFrame : public LibWidget
{
    public:
        /** @brief Initialize the tooltip display and drawing storage. */
        EquipTooltipFrame()
        {
            unk38 = 0x12;
        }

        virtual ~EquipTooltipFrame();

        /** @brief Draw the tooltip rectangle and its stored resource. */
        virtual void draw();

        LibStorageBlock0C unk40;
        u8 unk4c[4];
};

/** Resident tooltip container with one tooltip and eight owned text widgets. */
class EquipFactorTooltip : public LibContainer
{
    public:
        /** @brief Initialize the tooltip container and its embedded displays. */
        EquipFactorTooltip()
        {
            type_id = 0x6FF8;
        }

        virtual ~EquipFactorTooltip();

        /** @brief Update the tooltip text animation. */
        virtual void func_00412C40();

        EquipTooltipFrame frame;
        LibTextWidget factor_texts[8];
        float position_x;
        float position_y;
        float position_z;
        s32 factor_ids[8];
        u8 unka0c;
};

/**
 * @brief Read a container's alpha, which scales its widgets' alpha.
 * @param container Container.
 * @return Alpha, 128 for opaque.
 */
static inline float lib_container_alpha(const LibContainer* container)
{
    return container->unkE0;
}

/**
 * @brief Pack an XYZ2 value.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth.
 * @return XYZ2 register value.
 */
static inline u64 lib_frame_xyz(s32 x, s32 y, s32 z)
{
    return (u64)z << 32 | ((u64)x | (u64)y << 16);
}
#endif

#endif
