#ifndef SO3_OVERLAYS_3454_00_BATTLE_PASSES_H
#define SO3_OVERLAYS_3454_00_BATTLE_PASSES_H

#include "main/dma_queue.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/lib/clip_region.h"
#include "overlays/3454-00/characters/item_ball.h"

/** Renderer pass that sends its own packet; vtables D_15F490, D_15F504 (DMA submission) and D_15F514 (links). */
class BattleFrameFilter : public LibTransformOwner, public DmaSubmission, public BattleModelSettings
{
public:
    /** @brief Delete the packet and destroy the pass. */
    virtual ~BattleFrameFilter();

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

    virtual s32 set_up(void* object);

    void* display;
    LibPacketBuffer* packet;
    s32 packet_size;
    s32 height;
    s32 width;
    u8 unkc4[0x4];
    u64 texture_register;
    u64 clamp_register;
    float opacity;
    float center_x;
    float center_y;
    u8 unke4[0xC];
    FieldVec4A offset;
    s32 color;
    s8 is_textured;
    u8 unk105[0x3];
    s32 step;
    float unk10c;
};

/** Renderer pass with two buffers and a looping sound; vtables D_15F1D0, D_15F244 (DMA submission) and D_15F254 (links). */
class BattleNoiseFilter : public LibTransformOwner, public DmaSubmission, public BattleModelSettings
{
public:
    /** @brief Free the buffers, stop the sound and destroy the pass. */
    virtual ~BattleNoiseFilter();

    /** @brief Advance the pass. */
    virtual void update();

    virtual void render();

    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    virtual s32 set_up(void* object, void* data);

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

    u64 unkb0;
    u8 unkb8[0x8];
    u64 unkc0;
    u8 unkc8[0x8];
    u64 unkd0;
    u8 unkd8[0x38];
    s32 unk110;
    u8* draw_buffer;
    u8 unk118[0x4];
    u8* upload_buffer;
    u8 unk120[0x2B8];
    void* unk3d8;
    s32 unk3dc;
    s32 unk3e0;
    u8 unk3e4[0x4];
    u64 unk3e8;
    u64 unk3f0;
    u8 unk3f8[0x88];
    u8 unk480[2];
    u8 unk482[0x6];
    u64 unk488[2];
    void* unk498;
    s32 unk49c;
    s32 unk4a0;
    float unk4a4;
    u64 unk4a8;
    u64 unk4b0;
    float unk4b8;
    float unk4bc;
    float unk4c0;
    float unk4c4;
    s32 unk4c8;
    s32 unk4cc;
    float unk4d0;
    u8 unk4d4[0x8C];
    s32 sound_handle;
    float strength;
    s8 has_new_strength;
    s8 opacity;
    s8 is_visible;
    s8 is_sound_on;
    s8 is_closing;
    u8 unk56d[0x3];
};

/** Effect that is launched by the spread emitter; vtables D_15EFE0, D_15F004 (owner) and D_15F040. */
class BattleFallingRock : public BattleAttackBall
{
public:
    virtual void update();

    virtual ~BattleFallingRock();

    virtual s32 func_slot0C();

    virtual void func_slot10();

    virtual void on_hit_ball();

    virtual s32 on_model_created(void* object, u32 value);

    /**
     * @brief Play the sound of an item ball that hits a falling rock.
     * @param where Position of the rock.
     * @param ball_kind Kind of the other ball: 1 for a rock, 2 for an item ball.
     */
    void on_rock_hit_ball(s32 where, s32 ball_kind);
};

#endif
