#ifndef SO3_OVERLAYS_LIB_CAMERA_PACKET_H
#define SO3_OVERLAYS_LIB_CAMERA_PACKET_H

#include "types.h"
#include "gs.h"
#include "main/dma_queue.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "overlays/lib/model_base.h"

/**
 * Second-pass transform owner that builds one packet per camera from its listed nodes: it loads the camera's screen
 * matrix into VU0, sets ZBUF_2 to the camera's depth buffer and lets each node add its GS register data.
 */
class LibPacketList : public LibSecondPassTransform, public LibUpdateList, public LibDmaCallbacks
{
public:
    /** @brief Start with type ID 0x200 and no packet buffer. */
    LibPacketList();

#ifdef SO3_BATTLE_3253
    /**
     * @brief Start with a packet buffer.
     * @param size Size of the buffer.
     */
    LibPacketList(s32 size);
#endif

    /** @brief Delete the packet buffer. */
    virtual ~LibPacketList();

    /** @brief Update the listed nodes. */
    virtual void update();

    /** @brief Mark the packet in flight and submit the packet buffer, notifying this object when it's sent. */
    virtual void render();

    /**
     * @brief Return the shared bounding sphere every object of this class uses.
     * @return Bounding sphere.
     */
    virtual const LibVector4* get_bounding_sphere();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Clear the packet-in-flight flag and finish the packet.
     * @param value Notification value.
     */
    virtual void on_packet_complete(u32 value);

    /** @brief Forget the packet buffer without deleting it. */
    void forget_packet_buffer();

    /**
     * @brief Allocate the packet buffer.
     * @param size Size in quadwords.
     * @return One on success, zero when the allocation failed.
     */
    s32 allocate_packet_buffer(s32 size);

    const class LibCamera* camera;
    void* context;
    LibPacketBuffer* packet;
};

#endif
