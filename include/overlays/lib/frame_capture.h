#ifndef SO3_OVERLAYS_LIB_FRAME_CAPTURE_H
#define SO3_OVERLAYS_LIB_FRAME_CAPTURE_H

#include "types.h"
#include "main/main.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "include_asm.h"
#include "angle.h"
#include "vu0.h"
#include "clamp.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/resident_data.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/label_widgets.h"

#ifdef __cplusplus
#define LIB_TEXTURE_TAG_LATF 0x4674404C
#endif

/** Partial receiver whose byte at offset 0x60 is set by func_0044D070. */
typedef struct LibObjectByte60
{
    u8 unk00[0x60];
    u8 unk60;
} LibObjectByte60;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set the receiver's byte at offset 0x60 to 8.
 * @param object Receiver to update.
 */
void func_0044D070(LibObjectByte60* object);

/**
 * @brief Return the address of D_00508230.
 * @return The data symbol's address.
 */
const void* func_0044D080(void);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Clear the intrusive owner and invoke the base transform release.
 * @param object Transform owner to detach.
 */
extern "C" void func_0044D090(LibTransformOwner* object);

/**
 * @brief Queue the receiver's DMA callback interface.
 * @param object Transform receiver.
 * @return Queue insertion result.
 */
extern "C" s32 func_0044C110(LibCallbackTransform* object);
#endif

/** TEX0_1 value LibClass1748D0 draws with. */
extern "C" u64 D_001B6560;

extern "C" float D_001B6554;
extern "C" float D_001B6558;
#ifdef __cplusplus

/** Transform owner with vtable D_001747C0 in main data that expires the cached texture 1 when it's drawn. */
class LibClass1747C0 : public LibTransformOwner
{
public:
    /** @brief Set the type ID and draw flags after the base constructors. */
    LibClass1747C0()
    {
        unk65 = 0;
        set_type_id(0x901);
        set_draw_flags(0x400);
    }

    virtual ~LibClass1747C0();

    /** @brief Do nothing. */
    virtual void render();

    /** @brief Draw in bucket 8. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Return the shared bounding sphere every object of this class uses.
     * @return Bounding sphere.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Expire every cached copy of texture 1.
     * @param matrix Unused.
     * @param context Unused.
     */
    virtual void build_packet(const void* matrix, void* context);
};

/** Transform owner that sends its own packet on VIF1, with vtable D_174840 in main data. */
class LibClass174840 : public LibTransformOwner, public DmaSubmission
{
public:
    /**
     * @brief Set up the transform and allocate the packet.
     * @param unk94 Stored at unk94.
     */
    LibClass174840(void* unk94);

    /** @brief Delete the packet and destroy the transform owner. */
    virtual ~LibClass174840();

    /**
     * @brief Build the packet for this frame.
     * @param matrix Matrix supplied by the caller.
     * @param context Opaque caller context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Detach from the owner and release the transform. */
    virtual void destroy();

    /** @brief Queue the packet on VIF1. */
    virtual void render();

    /** @brief Draw in bucket 8. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Return the bounding sphere D_00508230.
     * @return Bounding sphere.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Send the packet's pending data on VIF1 in normal mode.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Finish the packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    void* unk94;
    LibPacketBuffer* packet;
    u8 unk9c;
    u8 unk9d;
    u8 unk9e[2];
    u32 qwc;
    u8 unka4[4];
    u32 unka8;
    s16 unkac;
    s16 unkae;
    float unkb0;
    s32 unkb4;
    u8 unkb8[0x18];
    void* unkd0;
    s32 unkd4;
    u8 unkd8[2];
    s16 unkda;
    float unkdc;
    s32 unke0;
    u32 unke4;
    u8 unke8[0x18];
};
#endif

#endif
