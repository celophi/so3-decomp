#ifndef SO3_OVERLAYS_3253_00_BATTLE_PASSES_H
#define SO3_OVERLAYS_3253_00_BATTLE_PASSES_H

#include "main/dma_queue.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/lib/clip_region.h"
#include "overlays/3253-00/characters/item_ball.h"

/** Renderer pass that sends its own packet; vtables D_15AAE4, D_15AB58 (DMA submission) and D_15AB68 (links). */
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
    s32 opacity;
    float center_x;
    float center_y;
    u8 unke4[0xC];
    FieldVec4A offset;
    s32 color;
    s8 is_textured;
    u8 unk105[0x3];
    s32 step;
    u8 unk10c[0x4];
};

/** Renderer pass with two buffers and a looping sound; vtables D_15A810, D_15A888 (DMA submission) and D_15A898 (links). */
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

    u8 unkb0[0x64];
    u8* draw_buffer;
    u8 unk118[0x4];
    u8* upload_buffer;
    u8 unk120[0x440];
    s32 sound_handle;
    float strength;
    s8 has_new_strength;
    s8 opacity;
    s8 is_visible;
    s8 is_sound_on;
    s8 is_closing;
    u8 unk56d[0x3];
};

/** Effect that is launched by the spread emitter; vtables D_15A670, D_15A694 (owner) and D_15A6D0. */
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
