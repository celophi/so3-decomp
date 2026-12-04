#ifndef SO3_OVERLAYS_LIB_BLUR_H
#define SO3_OVERLAYS_LIB_BLUR_H

#include "types.h"
#include "overlays/lib/camera_context.h"

#ifdef __cplusplus
class LibClass1727E0;
#else
typedef struct LibClass1727E0 LibClass1727E0;
#endif

#ifdef __cplusplus

/**
 * @brief Allocate VRAM for a power-of-two image and record its size, slot and address.
 * @param object Object to set up.
 * @param width_log2 Image width, as a power of two.
 * @param height_log2 Image height, as a power of two.
 */
extern "C" void func_004209C0(LibClass1727E0* object, s32 width_log2, s32 height_log2);

/** Partial Lib transform owner with vtables D_1727E0 (primary) and D_172854 (DMA submission) in main data. */
class LibClass1727E0 : public LibTransformOwner, public DmaSubmission
{
public:
    /** @brief Set the object up and allocate its packet. */
    LibClass1727E0();

    /** @brief Delete the packet and destroy the object. */
    virtual ~LibClass1727E0();

    /** @brief Clear the owner and queue the object for release. */
    virtual void destroy();

    /** @brief Queue the object's DMA submission on VIF1. */
    virtual void render();

    /** @brief Draw in bucket 7. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Return the bounding sphere Lib culls against.
     * @return Sphere in a local of this function: zero centre and a radius of 1e30, so the object is never culled.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Build the object's packet.
     * @param matrix Matrix supplied by the caller.
     * @param context Opaque caller context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Send the packet on VIF1 in normal mode.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Finish the packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    s16 vram_slot;
    u8 unk96;
    u8 unk97;
    u8 unk98;
    u8 unk99;
    u8 unk9a;
    u8 width_log2;
    u8 height_log2;
    u8 unk9d;
    u8 unk9e;
    u8 unk9f;
    float unka0[4];
    u32 unkb0;
    u32 unkb4;
    u32 unkb8[8];
    float unkd8;
    float unkdc[8];
    float unkfc[8];
    float unk11c;
    u32 packet_quadwords;
    u32 vram_address;
    LibCameraContext* display;
    LibPacketBuffer* packet;
};
#endif

#endif
