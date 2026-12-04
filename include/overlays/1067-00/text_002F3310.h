#ifndef SO3_OVERLAYS_1067_00_TEXT_002F3310_H
#define SO3_OVERLAYS_1067_00_TEXT_002F3310_H

#include "types.h"
#include "overlays/1067-00/text_002F1B20.h"

#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/clip_region.h"
#include "main/dma_queue.h"

typedef struct LibPanel LibPanel;

#ifdef __cplusplus
/** Partial Field object with vtable D_15BA10 in main data and an owned child at offset 0x14. */
class FieldClass15BA10 : public FieldListObject
{
public:
    virtual ~FieldClass15BA10();

    /** @brief Detach and delete the child, then delete this object. */
    virtual void func_001DD7B0();

    virtual void update();

    FieldListObject* unk14;
};

/** Partial Field object with vtable D_15BA50 in main data and an owned child at offset 0x18. */
class FieldClass15BA50 : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass15BA50();

    /** @brief Detach this object, delete the child when present, then delete this object. */
    virtual void func_001DD7B0();

    u8 unk14[4];
    FieldListObject* unk18;
};

/** A lib panel's transform: draws the panel's packet on VIF1 and destroys itself once the panel lets go. */
class FieldClass15BA90 : public LibTransformOwner, public DmaSubmission
{
public:
    FieldClass15BA90();

    /** @brief Free the packet buffer. */
    virtual ~FieldClass15BA90();

    /** @brief Destroy the transform once the panel has let go of it. */
    virtual void update();

    /** @brief Queue the object's DMA submission. */
    virtual void render();

    /** @brief Draw in bucket 2. */
    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Finish the object's packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Send the packet to channel 1 (VIF1) in normal mode.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    FieldClass1525F0* packet;
    u32 quadwords;
    LibPanel* panel;
    u8 pending;
    u8 unka1[0xF];
};

/**
 * @brief Attach the panel and allocate the transform's packet.
 * @param object Transform to set up.
 * @param panel Owning panel.
 * @return 1 when the packet was allocated, else 0.
 */
extern "C" s32 func_002F99F0(FieldClass15BA90* object, LibPanel* panel);
#endif

#endif
