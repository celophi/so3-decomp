#ifndef SO3_OVERLAYS_1067_00_FIELD_PACKET_H
#define SO3_OVERLAYS_1067_00_FIELD_PACKET_H

#include "types.h"
#include "main/packet.h"

#ifdef __cplusplus
/** GS packet buffer with vtable D_1525F0 in main data; its data comes before the vptr. */
class FieldClass1525F0 : public ResidentPacket
{
public:
    /**
     * @brief Allocate the packet's storage.
     * @param quadwords Storage size in quadwords.
     */
    FieldClass1525F0(s32 quadwords)
    {
        unk04 = 0;
        unk15 = 0;
        resident_packet_allocate(this, quadwords);
    }

    /** @brief Release the packet storage unless it is borrowed. */
    virtual ~FieldClass1525F0();
};
#endif

/** Partial 0x28-byte screen text printer (vtable D_153C50) whose packet precedes its native virtual pointer. */
typedef struct FieldPacketDrawer
{
#ifdef __cplusplus
    /** @brief Start without a font, with a 0x2000-quadword text packet. */
    FieldPacketDrawer();

    /**
     * @brief Start without a font, with a text packet of the given size.
     * @param quadwords Packet size in quadwords.
     */
    FieldPacketDrawer(s32 quadwords);

    /**
     * @brief Load and decode the font unless one is attached, upload it to its VRAM slot and restart the text at
     *        the top-left corner.
     */
    void load_font();
#endif

    u8 unk00[0xC];
    u32 depth;
    u8 unk10[8];
    u8 unk18;
    u8 shared_font;
    u8 unk1a[2];
    u8* font_image;
    struct FieldClass1525F0* packet;

#ifdef __cplusplus
    /** @brief Free the font image unless it is shared, then the packet. */
    virtual ~FieldPacketDrawer();
#endif
} FieldPacketDrawer;

typedef struct LibPacketQueue LibPacketQueue;

#ifdef __cplusplus
extern "C" {
#endif

extern FieldPacketDrawer* g_screen_text;

extern LibPacketQueue* g_packet_queue;

/**
 * @brief Append a packet address and optional completion context to the queue.
 * @param queue Packet queue.
 * @param operation Queue operation value.
 * @param flags Entry flags.
 * @param address Packet hardware address.
 * @param value Additional entry value.
 * @param completion Optional completion context.
 * @return One when queued, or zero when the queue is full.
 */
s32 func_4DC4F0(LibPacketQueue* queue, u32 operation, u32 flags, u32 address, u32 value, void* completion);

#ifdef __cplusplus
}
#endif

#endif
