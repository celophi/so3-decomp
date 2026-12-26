#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"

struct Battle1FECC0Object3;
class Battle1FEE00Object2;
struct Battle1FF0E0Object2;

extern u8 D_15C350[];

struct Battle1FEC50Object
{
    u8 unk00[0x63];
    s8 unk63;
    u8 unk64[0x58];
    u8 unkbc[2];
    u8 unkbe;
    u8 unkbf;

    u8 get_unkbf() const
    {
    return unkbf;
    }

    u8 unkc0;
};

/** @brief Pick the packet to send: the one filled last, or the one before it when that one is not ready. */
void BattleScreenPass::build_packet(const void*, void*)
{
    Battle1FEC50Object* self = (Battle1FEC50Object*)this;
    self->unk63 = 0;

    if (self->unkbe != 0)
    {
        if (self->unkbc[self->get_unkbf()] == 0)
        {
            if (self->unkbc[self->unkbf ^ 1] == 0)
            {
                return;
            }
        }
        else
        {
            self->unkc0 = self->unkbf;
            self->unkbf ^= 1;
        }

        self->unk63 = 1;
    }
}

struct Battle1FECC0Object2
{
    Battle1FECC0Object3* unk00;
};

struct Battle1FECC0Object3
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0xD];
    s8 unk15;
    u8 unk16[0x2];
    s32 unk18;
};

/**
 * @brief Allocate both packets.
 * @param self Screen pass.
 * @param size Size of a packet, without its header.
 * @return One, or zero when a packet could not be allocated.
 */
// TODO: this one only matches with level 4 and loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
#pragma opt_loop_invariants off
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
u8 BattleScreenCallbackPass::create_screen_packets(s32 size)
{
    Battle1FECC0Object2* slot = (Battle1FECC0Object2*)packets;
    s32 index = 0;

    do
    {
        Battle1FECC0Object3* packet = (Battle1FECC0Object3*)operator new(0x1C, 0);

        if (!!packet)
        {
            packet->unk18 = (s32)D_15BC90;
            packet->unk04 = 0;
            packet->unk15 = 0;
            resident_packet_allocate((ResidentPacket*)packet, size + 0xC);
        }

        slot->unk00 = packet;

        if (slot->unk00 == 0)
        {
            return 0;
        }

        index++;
        slot++;
    } while (index < 2);

    FlushCache(0);
    return 1;
}
#pragma pop

/**
 * @brief Move a value towards a target by the part of the distance that the frame time covers.
 * @param self Unused.
 * @param duration Time for the whole distance.
 * @param value Current value.
 * @param target Value to reach.
 * @return The new value, equal to the target once it is within one.
 */
float approach_over_time(void* self, float duration, float value, float target)
{
    if (value == target)
    {
        return target;
    }

    float change = target - value;
    float frame_ticks = g_battle->frame_ticks;
    float part = 1.0f / duration * frame_ticks;

    if (part < 1.0f)
    {
        change *= part;
    }

    float result = value;
    result += change;

    float difference = target - result;
    difference = ee_abs(difference);

    if (difference <= 1.0f)
    {
        result = target;
    }

    return result;
}

struct Battle1FEE00Object3
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
    u8 unk90[1];
};

struct Battle1FEE00Object
{
    Battle1FEE00Object2* unk00;
};

struct Battle1FEE00Object2Base
{
    u8 unk00[0x18];
};

class Battle1FEE00Object2 : public Battle1FEE00Object2Base
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Delete both packets, then destroy the pass.
 * @param self Pass, or null.
 * @param should_delete Free the storage when positive.
 * @return The pass.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_screen_pass(Battle1FEE00Object3* self, s16 should_delete)
{
    s32 kept_layers;

    if (self != 0)
    {
        Battle1FEE00Object* slot = (Battle1FEE00Object*)self->unk90;
        s32 index = 0;
        self->unk00 = (s32)D_15C350;

        do
        {
            Battle1FEE00Object2* packet = slot->unk00;

            if (packet != 0)
            {
                packet->func_slot08(1);
            }

            index++;
            slot->unk00 = 0;
            slot++;
        } while (index < 2);

        if (self != 0)
        {
            self->unk00 = (s32)D_178A90;
            s32 owned_layers = self->unk8c;
            s32 previous_layers = g_active_layer_mask;
            kept_layers = ~owned_layers;
            self->unk8c = owned_layers & kept_layers;
            g_active_layer_mask &= kept_layers;

            if (previous_layers != g_active_layer_mask)
            {
                g_layer_mask_changed = 1;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_15BCE0;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BCB0;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE60;
                        lib_object_detach_owner(self);

                        if (self != 0)
                        {
                            self->unk00 = (s32)D_15BE50;

                            if (self != 0)
                            {
                                self->unk00 = (s32)D_15BE40;
                            }
                        }
                    }
                }
            }
        }

        if (should_delete > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Start without packets, and take the drawing area and scale of the battle. */
BattleScreenPass::BattleScreenPass()
{
    draw_flags = 0x400;
    packets[0] = 0;
    packets[1] = 0;
    BattleState* data = g_battle;
    viewport_left = data->viewport_left;
    viewport_top = data->viewport_top;
    viewport_right = data->viewport_right;
    viewport_bottom = data->viewport_bottom;
    data = g_battle;
    area_scale_x = data->area_scale_x;
    area_scale_y = data->area_scale_y;
    data = g_battle;
    viewport_width = data->viewport_width;
    viewport_height = data->viewport_height;
    opacity = 0.0f;
    is_buffer_ready[0] = 0;
    is_buffer_ready[1] = 0;
    is_packet_ready = 0;
    fill_index = 0;
    packet_index = 0;
}

/**
 * @brief Start the transfer of the current packet on VIF1.
 * @param channel DMA channel; unused.
 */
void BattleScreenDmaPass::submit_dma(u32 channel)
{
    dma_pending = 1;
    *(s32*)0x10009020 = packet_sizes[packet_index];
    *(s32*)0x10009010 = packet_addresses[packet_index];
    *(s32*)0x1000E010 = 2;
    *(s32*)0x10009000 = 0x101;
}

/**
 * @brief Finish the transfer.
 * @param channel DMA channel; unused.
 */
void BattleScreenDmaPass::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the pass on the VIF1 DMA queue. */
void BattleScreenDmaPass::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

struct Battle1FF0E0Object
{
    u8 unk00[0xBF];
    u8 unkbf;
    u8 unkc0[0x14];
    s32 unkd4[2];
    s32 unkdc[2];
    Battle1FF0E0Object2* unke4;
};

struct Battle1FF0E0Object2
{
    s32 unk00;
};

/**
 * @brief Close a packet: write its size into the DIRECT code and remember its size and address for the transfer.
 * @param packet Packet to close.
 */
void BattleScreenDmaPass::end_packet(ResidentPacket* packet)
{
    Battle1FF0E0Object* self = (Battle1FF0E0Object*)this;
    s32 size = resident_packet_end_unmask_path3(packet);
    self->unke4->unk00 = (size - 2) | 0x51000000;
    self->unkd4[self->unkbf] = size;
    self->unkdc[self->unkbf] = resident_packet_get_address((void*)packet);
}

struct Battle1FF150Object
{
    s64 unk00;
    u8 unk08[1];
};

struct Battle1FF150Object2
{
    s32 unk00;
    u8 unk04[4];
    u8 unk08[1];
};

struct Battle1FF150Object3
{
    u8 unk00[0xE4];
    s32 unke4;
};

/**
 * @brief Start a packet with a FLUSHA and a DIRECT code, and remember where the DIRECT code is.
 * @param packet Packet to start.
 */
void BattleScreenDmaPass::begin_packet(ResidentPacket* packet)
{
    Battle1FF150Object3* self = (Battle1FF150Object3*)this;
    Battle1FF150Object* cursor = (Battle1FF150Object*)resident_packet_reserve(packet, 0);
    Battle1FF150Object2* vif_code = (Battle1FF150Object2*)cursor->unk08;
    cursor->unk00 = 0;
    self->unke4 = (s32)vif_code->unk04;
    vif_code->unk00 = 0x6008000;
    *(s64*)&vif_code->unk00 = 0;
    resident_packet_align_cursor(packet, (u8*)(s32)cursor + 0x10);
}

/**
 * @brief Finish the transfer of a pass.
 * @param self Callback part of the pass.
 */
void complete_screen_packet(void* self)
{
    lib_finish_packet((LibTransformOwner*)self);
}

struct Battle1FF1E0Object
{
    u8 unk00[0x64];
    s8 unk64;
    u8 unk65[0x2B];
    s32 unk90[12];
    u8 unkc0;
    u8 unkc1[0xF];
};

/** @brief Submit the current packet, with the pass's own callbacks. */
void BattleScreenCallbackPass::render()
{
    Battle1FF1E0Object* self = (Battle1FF1E0Object*)this;
    Battle1FF1E0Object* callbacks = self;
    self->unk64 = 1;

    if (self != 0)
    {
        callbacks++;
    }

    resident_packet_submit((ResidentPacket*)self->unk90[self->unkc0], callbacks);
}

/** @brief Create a pass whose packet is built in build pass one. */
BattleScreenCallbackPass::BattleScreenCallbackPass()
{
    build_pass = 1;
}
