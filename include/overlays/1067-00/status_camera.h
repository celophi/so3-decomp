#ifndef SO3_OVERLAYS_1067_00_STATUS_CAMERA_H
#define SO3_OVERLAYS_1067_00_STATUS_CAMERA_H

#include "types.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/selection_widgets.h"

#ifdef __cplusplus
class FieldClass15BBB0;
struct FieldClass15BBB0Marker;
struct FieldVec4A;
#else
typedef struct FieldClass15BBB0 FieldClass15BBB0;
typedef struct FieldClass15BBB0Marker FieldClass15BBB0Marker;
typedef struct FieldVec4A FieldVec4A;
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Advance a marker's timer: count an expiring marker down, swing a pulsing one between 15 and 30, or fade a
 * plain one in up to 30.
 * @param marker Marker to advance.
 */
void func_002FE8C0(FieldClass15BBB0Marker* marker);

/**
 * @brief Add the texture state packet to the object's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2 and TEXA.
 * @param object Field camera overlay whose packet to extend.
 */
void func_002FEC10(FieldClass15BBB0* object);

}
#endif

#ifdef __cplusplus

/** Stop receiver inside FieldClass15BBB0, with vtable D_15BC40 in main data. */
class FieldClass15BC40 : public FieldClass1DD400
{
public:
    /** @brief Start with no stop request. */
    FieldClass15BC40()
    {
        requested = 0;
    }

    /**
     * @brief Flag the stop request.
     * @param argument Unused.
     */
    virtual void func_001DDB30(void* argument);

    u8 requested;
    u8 unk05[3];
};

/** Timed screen marker drawn by the field camera overlay, keyed by a kind byte. */
struct FieldClass15BBB0Marker
{
    /** @brief Start as a free slot. */
    FieldClass15BBB0Marker()
    {
        kind = -1;
        timer = 0.0f;
        pulsing = 0;
        fading = 0;
        expiring = 0;
    }

    s8 kind;
    u8 unk01[3];
    s32 x;
    s32 y;
    float timer;
    u8 pulsing : 1;
    u8 fading : 1;
    u8 expiring : 1;
    u8 unk10_3 : 5;
    u8 unk11[3];
};

/** Camera transform that draws through its own packet buffer on VIF1. */
class FieldClass15BBB0 : public LibTransformOwner, public DmaSubmission
{
public:
    FieldClass15BBB0();

    /** @brief Free the buffers and the packet buffer, and clear the context's camera flag. */
    virtual ~FieldClass15BBB0();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void destroy();

    virtual void update();

    /** @brief Queue the object's DMA submission. */
    virtual void render();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Finish the object's packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Start the object's DMA chain on channel 1 (VIF1).
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    FieldClass15BC40 receiver;
    FieldClass15BBB0Marker markers[4];
    u8 unkec[0x44];
    u8 chain[0x840];
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u8* unk980[6];
    u32 unk998;
    FieldClass1525F0* packet;
    void* packet_start;
    DmaSourceTag* chain_cursor;
    u32* vif_flush;
    u8 unk9ac[4];
    u32* vif_direct;
    u32 texture;
    float unk9b8;
    float unk9bc;
    s32 unk9c0;
    s32 unk9c4;
    s8 unk9c8;
    s8 unk9c9;
    s8 unk9ca;
    u8 unk9cb[5];
    FieldVec4A unk9d0;
    float unk9e0;
    float unk9e4;
    u32 unk9e8;
    char name[0x11];
    u8 unk9fd_0 : 1;
    u8 unk9fd_1 : 1;
    u8 unk9fd_2 : 1;
    u8 unk9fd_3_7 : 5;
    u8 unk9fe[2];
};
#endif

#endif
