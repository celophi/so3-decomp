#ifndef SO3_OVERLAYS_3454_00_BATTLE_PASSES_H
#define SO3_OVERLAYS_3454_00_BATTLE_PASSES_H

#include "main/dma_queue.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/lib/clip_region.h"

/** Renderer pass that sends its own packet; vtables D_15F490, D_15F504 (DMA submission) and D_15F514 (links). */
class BattleClass15F490 : public LibTransformOwner, public DmaSubmission, public BattleClass16F670
{
public:
    /** @brief Delete the packet and destroy the pass. */
    virtual ~BattleClass15F490();

    /** @brief Advance the pass. */
    virtual void update();

    virtual void render();

    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Send the packet on the channel's DMA registers.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Finish the packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    virtual s32 links_slot10(void* object);

    void* unkb0;
    LibPacketBuffer* packet;
    s32 unkb8;
    s32 unkbc;
    s32 unkc0;
    u8 unkc4[0x4];
    u64 unkc8;
    u64 unkd0;
    s32 unkd8;
    float unkdc;
    float unke0;
    u8 unke4[0xC];
    FieldVec4A unkf0;
    s32 unk100;
    s8 unk104;
    u8 unk105[0x3];
    s32 unk108;
    u8 unk10c[0x4];
};

/** Renderer pass with two buffers and a looping sound; vtables D_15F1D0, D_15F244 (DMA submission) and D_15F254 (links). */
class BattleClass15F1D0 : public LibTransformOwner, public DmaSubmission, public BattleClass16F670
{
public:
    /** @brief Free the buffers, stop the sound and destroy the pass. */
    virtual ~BattleClass15F1D0();

    /** @brief Advance the pass. */
    virtual void update();

    virtual void render();

    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    virtual s32 links_slot10(void* object, void* data);

    /**
     * @brief Send the packet on the channel's DMA registers.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Finish the packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    u8 unkb0[0x64];
    u8* unk114;
    u8 unk118[0x4];
    u8* unk11c;
    u8 unk120[0x440];
    s32 sound_handle;
    float unk564;
    s8 unk568;
    s8 unk569;
    s8 unk56a;
    s8 unk56b;
    s8 unk56c;
    u8 unk56d[0x3];
};

/** Effect that is launched by the spread emitter; vtables D_15EFE0, D_15F004 (owner) and D_15F040. */
class BattleClass15EFE0 : public BattleClass15F2F0
{
public:
    virtual void update();

    virtual ~BattleClass15EFE0();

    virtual s32 func_slot0C();

    virtual void func_slot10();

    virtual void func_slot18();

    virtual s32 func_slot1C(void* object, u32 value);
};

#endif
