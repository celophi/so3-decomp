#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/packet_drawer.h"

/**
 * @brief Report the transform kind.
 * @return Fourteen.
 */
s32 FieldClass1599E0::get_default_list_kind()
{
    return 14;
}

/** @brief Leave the default update state unchanged. */
void FieldClass1599E0::render()
{
}

/** @brief Queue the receiver for release. */
void FieldClass1599E0::destroy()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Run the default transform update hook.
 * @param first First state value.
 * @param second Second state value.
 * @param third Third state value.
 */
void FieldClass1599E0::func_0044B100(bool first, bool second, bool third)
{
}

/**
 * @brief Run the default DMA completion hook.
 * @param value Notification value.
 */
void FieldClass1599E0::on_packet_complete(u32 value)
{
}

// TODO: This destructor inlines LibCallbackTransform's but not LibClass172000's, and other units keep
// LibCallbackTransform's out of line, so it's only inline here, with the depth held to one level.
inline LibCallbackTransform::~LibCallbackTransform()
{
}

#pragma push
#pragma inline_depth(1)

/** @brief Destroy the transform and notification bases. */
FieldClass1599E0::~FieldClass1599E0()
{
}
#pragma pop

/** @brief Construct the transform with its words cleared. */
FieldClass1599E0::FieldClass1599E0()
{
    unkb0 = unkb4 = unkb8 = 0;
    unkb4 = 0;
    unkb8 = 0;
}

/**
 * @brief Allocate the packet storage.
 * @param size Packet size in quadwords.
 * @return One when the packet was allocated, otherwise zero.
 */
s32 FieldPacketBuilder::allocate_packet(s32 size)
{
    if (size < 0)
    {
        return 0;
    }

    gs_packet = new (0) FieldGsPacket(size);

    if (!gs_packet)
    {
        return 0;
    }

    return 1;
}

/** @brief Release the packet. */
FieldPacketBuilder::~FieldPacketBuilder()
{
    if (gs_packet != 0)
    {
        delete gs_packet;
        gs_packet = 0;
    }
}

/** @brief Start with no packet, a 96.0 width and a 5.0 height. */
FieldPacketBuilder::FieldPacketBuilder()
{
    draw_depth = 0;
    screen_left = 0;
    screen_top = 0;
    screen_right = 0;
    screen_bottom = 0;
    unk18 = 0;
    unk16 = 0;
    unk14 = 0;
    parent_container = 0;
    gs_packet = 0;
    unk0c = 96.0f;
    unk10 = 5.0f;
}

/**
 * @brief Default packet draw hook.
 * @param first Draw flag.
 * @param depth Drawing depth.
 * @param value Additional drawing value.
 */
void FieldPacketBuilder::draw_packet(u32 first, u32 depth, float value)
{
}
