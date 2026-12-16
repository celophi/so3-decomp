#ifndef SO3_OVERLAYS_1067_00_PACKET_DRAWER_H
#define SO3_OVERLAYS_1067_00_PACKET_DRAWER_H

#include "types.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/field_packet.h"

#ifdef __cplusplus
class LibContainer;
#else
typedef struct LibContainer LibContainer;
#endif

#ifdef __cplusplus
/** Transform and DMA notification receiver with MAIN tables D_1599E0 and D_159A54. */
class FieldClass1599E0 : public LibCallbackTransform
{
public:
    /** @brief Initialize the transform receiver and clear its three added words. */
    FieldClass1599E0();

    virtual ~FieldClass1599E0();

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
    virtual void func_0044B100(bool first, bool second, bool third);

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
class FieldClass159A70
{
public:
    u32 unk00;
    LibContainer* unk04;
    FieldClass1525F0* unk08;
    float unk0c;
    float unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;

    /** @brief Start with no packet, a 96.0 width and a 5.0 height. */
    FieldClass159A70();

    /**
     * @brief Allocate the packet storage.
     * @param size Packet size in quadwords.
     * @return One when the packet was allocated, otherwise zero.
     */
    s32 func_002BC370(s32 size);

    /** @brief Release the packet. */
    virtual ~FieldClass159A70();

    /**
     * @brief Default packet draw hook.
     * @param first Draw flag.
     * @param depth Drawing depth.
     * @param value Additional drawing value.
     */
    virtual void func_002BC4F0(u32 first, u32 depth, float value);
};
#endif

#endif
