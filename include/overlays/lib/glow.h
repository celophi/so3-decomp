#ifndef SO3_OVERLAYS_LIB_GLOW_H
#define SO3_OVERLAYS_LIB_GLOW_H

#include "types.h"
#include "include_asm.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/resident_data.h"
#include "ee.h"
#include "vu0.h"
#include "clamp.h"
#include "angle.h"
#include "main/utility.h"
#include "overlays/lib/camera_context.h"

#ifdef __cplusplus

/** Partial Lib transform owner with vtables D_172630 (primary) and D_1726A4 (DMA submission) in main data. */
class LibClass172630 : public LibTransformOwner, public DmaSubmission
{
public:
    /** @brief Set the object up and allocate its packet. */
    LibClass172630();

    /** @brief Delete the packet and destroy the object. */
    virtual ~LibClass172630();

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

    LibCameraContext* display;
    LibPacketBuffer* packet;
    u32 packet_quadwords;
    float unka0;
    float unka4;
    u32 color;
    u8 unkac;
    u8 unkad;
    u8 unkae;
    u8 unkaf;
    u8 unkb0[0x10];
};

/** Partial Lib transform owner with vtables D_1726C0 (primary) and D_172734 (DMA submission) in main data. */
class LibClass1726C0 : public LibTransformOwner, public DmaSubmission
{
public:
    /** @brief Set the object up and allocate its packet. */
    LibClass1726C0();

    /** @brief Delete the packet and destroy the object. */
    virtual ~LibClass1726C0();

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

    LibCameraContext* display;
    LibPacketBuffer* packet;
    u32 packet_quadwords;
    float unka0;
    float unka4;
    u32 color;
    u8 unkac;
    u8 unkad;
    u8 unkae;
    u8 unkaf;
    u8 unkb0[0x10];
};

/** Partial Lib transform owner with vtables D_172750 (primary) and D_1727C4 (DMA submission) in main data. */
class LibClass172750 : public LibTransformOwner, public DmaSubmission
{
public:
    /** @brief Set the object up and allocate its packet. */
    LibClass172750();

    /** @brief Delete the packet and destroy the object. */
    virtual ~LibClass172750();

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

    LibCameraContext* display;
    LibPacketBuffer* packet;
    u32 packet_quadwords;
    u32 packet_address;
    u8 unka4[4];
    u64 tex0;
};
#endif

/**
 * @brief Pack a GS XYZ2 value.
 * @param x Horizontal position in 12.4 fixed point.
 * @param y Vertical position in 12.4 fixed point.
 * @param z Depth.
 * @return XYZ2 register value.
 */
static inline u64 gs_xyz2(s32 x, s32 y, u32 z)
{
    return ((u64)y << 16) | (u64)x | ((u64)z << 32);
}

#endif
