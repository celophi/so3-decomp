#ifndef SO3_OVERLAYS_1067_00_PACKET_DRAWER_H
#define SO3_OVERLAYS_1067_00_PACKET_DRAWER_H

#include "types.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/field_packet.h"

class LibContainer;

/** Transform and DMA notification receiver with MAIN tables D_1599E0 and D_159A54. */
class FieldPacketDrawerTransform : public LibCallbackTransform
{
public:
    /** @brief Initialize the transform receiver and clear its three added words. */
    FieldPacketDrawerTransform();

    virtual ~FieldPacketDrawerTransform();

    /**
     * @brief Report the transform kind.
     * @return Fourteen.
     */
    virtual s32 get_default_list_kind();

    /** @brief Queue the receiver for release. */
    virtual void destroy();

    /** @brief Leave the default update state unchanged. */
    virtual void render();

    /**
     * @brief Run the default transform update hook.
     * @param first First state value.
     * @param second Second state value.
     * @param third Third state value.
     */
    virtual void update_and_draw(bool first, bool second, bool third);

    /**
     * @brief Run the default DMA completion hook.
     * @param value Notification value.
     */
    virtual void on_packet_complete(u32 value);

    u32 unkb0;
    u32 unkb4;
    u32 unkb8;
};

/** Partial packet drawer with vtable D_159A70 in main data; its data comes before the vptr. */
class FieldPacketBuilder
{
public:
    u32 draw_depth;
    LibContainer* parent_container;
    LibPacketBuffer* gs_packet;
    // The older Field build (1070-00) doesn't have the bar size.
#ifndef SO3_FIELD_1070
    float bar_width;
    float bar_height;
#endif
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s32 screen_left;
    s32 screen_top;
    s32 screen_right;
    s32 screen_bottom;

    /** @brief Start with no packet and, except in the older Field build, a 96.0 width and a 5.0 height. */
    FieldPacketBuilder();

    /**
     * @brief Allocate the packet storage.
     * @param size Packet size in quadwords.
     * @return One when the packet was allocated, otherwise zero.
     */
    s32 allocate_packet(s32 size);

    /** @brief Release the packet. */
    virtual ~FieldPacketBuilder();

    /**
     * @brief Default packet draw hook.
     * @param first Draw flag.
     * @param depth Drawing depth.
     * @param value Additional drawing value.
     */
    virtual void draw_packet(u32 first, u32 depth, float value);
};

#endif
