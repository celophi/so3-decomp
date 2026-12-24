#ifndef SO3_OVERLAYS_LIB_CAMERA_CONTEXT_H
#define SO3_OVERLAYS_LIB_CAMERA_CONTEXT_H

#include "types.h"
#include "main/main.h"
#include "main/decode.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "overlays/lib/transitions.h"

class LibDisplay;
struct LibPacketQueue;

#define LIB_SCREEN_CLEAR_STRIP_COUNT 30

#define LIB_DISPLAY_BUFFER_COUNT 3
#define LIB_DISPLAY_PACKET_COUNT 18
#define LIB_DISPLAY_PACKET_SET_COUNT 2

/** Number of packet lists a display keeps: one per field in each set. */
// TODO: the older Field build's (1070-00) display is 0x18 bytes shorter between 0x3C80 and 0x3E6C; one packet list
// per set is a guess that fits.
#ifdef SO3_FIELD_1070
#define LIB_DISPLAY_PACKET_LIST_COUNT LIB_DISPLAY_PACKET_SET_COUNT
#else
#define LIB_DISPLAY_PACKET_LIST_COUNT (LIB_DISPLAY_PACKET_SET_COUNT * 2)
#endif

#define LIB_DISPLAY_SCREEN_COUNT 4

/** Number of A+D register writes that fill an object after its GIF tag. */
#define LIB_AD_WRITE_COUNT(type) ((sizeof(type) - sizeof(GsGifTag)) / sizeof(unsigned __int128))
#define LIB_VRAM_NEW_SLOT -1

#define LIB_PACKET_ENTRY_LIVE 0x8000

#define LIB_PACKET_LOAD_IMAGE 1
#define LIB_PACKET_SEND 2
#define LIB_PACKET_SEND_CHAIN 3
#define LIB_PACKET_SEND_TAGGED 4
#define LIB_PACKET_STREAM 5
#define LIB_PACKET_CAPTURE 6

/** VRAM allocator: hands out texture space after the display's buffers. */
typedef struct LibVramAllocator
{
    u32 base_address;
    u32* unk04;
    u32* allocations;
    s16 unk04_count;
    s16 allocation_count;
    s16 unk04_capacity;
    s16 allocation_capacity;
    u32 unk14;

    /**
     * @brief Allocate the two tables, with the end address at 0x100000 words.
     * @param first_capacity Entries in unk04.
     * @param allocation_capacity Entries in allocations.
     */
    LibVramAllocator(s16 first_capacity, s16 allocation_capacity);

    /** @brief Free the allocation tables. */
    virtual ~LibVramAllocator();

    /**
     * @brief Build the CLUT half of a TEX0 value for a VRAM slot.
     * @param slot VRAM slot.
     * @param entry CLUT entry offset (CSA).
     * @param mode CLUT load mode.
     * @return CBP, CSA and CLD bits of TEX0.
     */
    u64 func_004DC800(s16 slot, s16 entry, s32 mode);

    /**
     * @brief Allocate an area from the CLUT side of the VRAM allocator.
     * @param size Size in bytes.
     * @param slot Slot to reuse, or LIB_VRAM_NEW_SLOT.
     * @return Slot of the area, or -1 when VRAM is full.
     */
    s16 func_004DC8B0(u32 size, s16 slot);

    /**
     * @brief Allocate VRAM for a CLUT after the allocator's base address and record its TEX0 CBP and CPSM in a slot.
     *
     * A slot holds the upper word of TEX0: CBP (the address in 64-word blocks) at bit 37 and CPSM at bit 51.
     * @param format CLUT pixel format (CPSM); a nonzero format takes two words per entry.
     * @param size Entry count.
     * @param slot Slot to record the allocation in, or LIB_VRAM_NEW_SLOT for the next free one.
     * @return The slot, or -1 when there's no slot or room left.
     */
    s16 func_004DC970(s16 format, s16 size, s32 slot);

    /**
     * @brief Allocate an aligned area from the texture side of the VRAM allocator.
     * @param size Size in bytes.
     * @param alignment Alignment in bytes.
     * @param slot Slot to reuse, or LIB_VRAM_NEW_SLOT.
     * @return Slot of the area, or -1 when VRAM is full.
     */
    s16 func_004DCA70(u32 size, u32 alignment, s16 slot);

    /**
     * @brief Reserve VRAM for a width x height image and record it in the image table.
     *
     * An image slot holds the lower word of TEX0: TBP0 (the address in 64-word blocks), TBW and PSM.
     * @param format Pixel format (PSM).
     * @param width Image width in pixels.
     * @param height Image height in pixels.
     * @param slot Slot to record the allocation in, or LIB_VRAM_NEW_SLOT for the next free one.
     * @return The slot, or -1 when there's no slot or room left.
     */
    s16 func_004DCB30(s16 format, s16 width, s16 height, s32 slot);
} LibVramAllocator;

enum
{
    /** Release the queued LibImageUpload record once its operation finishes. */
    LIB_PACKET_FREE_RECORD = 1,

    /** Release the record's pixels once its operation finishes. */
    LIB_PACKET_FREE_PIXELS = 2
};

/**
 * @brief Evaluate the degree-nine VU0 cosine approximation.
 * @param angle Angle in radians.
 * @return Approximated cosine.
 */
float lib_cosine_degree9(float angle);

/**
 * @brief Evaluate the degree-nine VU0 sine approximation.
 * @param angle Angle in radians.
 * @return Approximated sine.
 */
float lib_sine_degree9(float angle);

/**
 * @brief Release heap storage, choosing between two resident heap release routines by a resident flag.
 *
 * Several Field classes route their operator delete here; the Lib list class's own
 * deleting destructor uses the global operator delete instead.
 * @param object Storage to release; null is ignored.
 */
void lib_free(void* object);

/**
 * @brief Count the VRAM words left between the allocator's next free address and its end.
 * @param vram VRAM allocator.
 * @return Free words.
 */
u32 lib_vram_free_words(LibVramAllocator* vram);

/**
 * @brief Empty the allocator and make it start allocating at a VRAM page.
 * @param vram Allocator.
 * @param page First VRAM page to hand out.
 */
void lib_vram_reset(LibVramAllocator* vram, u32 page);

/**
 * @brief Forget the rectangles LibDisplay::queue_rect_copy queued and switch to the other packet set.
 * @param display Display to update.
 */
void lib_display_reset_rect_copies(struct LibDisplay* display);

/** The queue the DMA channel 2 interrupt handler serves; set by the newest queue's constructor. */
extern LibPacketQueue* g_interrupt_packet_queue;

/**
 * @brief DMA channel 2 interrupt handler: finish the current packet operation and start the next.
 * @param channel DMA channel.
 * @return One.
 */
s32 lib_packet_queue_interrupt(s32 channel);

/**
 * @brief Sync the GS path once the packet queue has drained; with a zero flag, wait for that.
 * @param queue Packet queue.
 * @param flag Nonzero checks once and syncs with that value; zero waits until the queue is empty and syncs with zero.
 * @return The sync result, or 0x8000 when operations were still queued.
 */
s32 lib_packet_queue_sync(LibPacketQueue* queue, s32 flag);

/** Ring of 256 0x80-byte packet slots that are written through the uncached accelerated segment. */
class LibPacketRing
{
public:
    /** @brief Flush the data cache and start writing at slot one. */
    LibPacketRing();

    u8 slots[256][0x80];
    s32 next_slot;
    u8 unk8004[0x7C];
};

struct LibRingPacket;

/**
 * @brief Copy a packet into the ring's next slot (wrapping from 254 back to one), clear its words at 0x60 and 0x68 and
 * store a value at 0x20, all through the uncached accelerated view.
 * @param ring Packet ring.
 * @param packet Packet to copy.
 * @param value Doubleword stored at 0x20.
 * @return The slot.
 */
LibRingPacket* lib_ring_push_packet(LibPacketRing* ring, const LibRingPacket* packet, u64 value);

/** Ring the field's texture and palette uploads are copied into. */
extern LibPacketRing* g_texture_upload_ring;

/**
 * Area a display draws to (a base size scaled, then rounded up to GS page-friendly sizes) and the formats its draw
 * buffers use.
 */
struct LibDisplayArea
{
    float scale_x;
    float scale_y;
    s16 base_width;
    s16 base_height;
    s16 width;
    s16 height;
    s16 pixel_format;
    s16 depth_test;
    s16 depth_format;
    u8 scaled;
    u8 filtered;
};

/** GS drawing environment for one draw buffer: a GIF tag and both contexts' registers in A+D form. */
struct LibDrawEnvironment
{
    GsGifTag gif_tag;
    GsDrawContext context1;
    GsDrawContext context2;
};

/** GS packet that clears a draw buffer in 32-pixel-wide strips. */
struct LibScreenClear
{
    GsRegisterValue test;
    GsRegisterValue prim;
    GsRegisterValue color;
    GsRegisterValue vertices[LIB_SCREEN_CLEAR_STRIP_COUNT * 2];
    GsRegisterValue restore_test;
};

/** One of the display's draw buffers: its environment and the packet that clears it. */
struct LibDisplayBuffer
{
    LibDrawEnvironment environment;
    LibScreenClear clear;
};

/** DISPFB and DISPLAY values for one read circuit. */
struct LibDisplayRegisters
{
    u64 framebuffer;
    u64 display;
};

/** One screen the display can show: its output registers, draw buffers and settings. */
struct LibDisplayScreen
{
    GsDisplayEnvironment display_environment;
    u8 unk28[8];
    LibDisplayBuffer buffers[2];
    u8 enabled;
    u8 unkA51;
    u8 field;
    u8 from_own_buffer;
    u8 circuit1;
    u8 circuit2;
    u8 reserve_vram;
    u8 unkA57;
    s16 pixel_format;
    s16 width;
    s16 height;
    s16 view_x;
    s16 view_y;
    s16 view_width;
    s16 view_height;
    u8 unkA66[0xA];
};

/**
 * @brief Start an A+D register list that ends the transfer.
 * @param tag Tag to fill.
 * @param count Number of register writes after the tag.
 */
static inline void lib_start_register_list(GsGifTag* tag, u32 count)
{
    gs_clear_gif_tag(tag);
    tag->tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | count;
    tag->fields.register0 = GIF_REGISTER_AD;
}

/** A LIB_PACKET_LOAD_IMAGE operation's packet: the GS image transfer and the pixels it sends. */
struct LibImageUpload
{
    GsLoadImage packet;
    const void* pixels;
};

/** One queued packet operation, as enqueue stores it. */
struct LibPacketQueueEntry
{
    u16 operation;
    u16 flags;
    const void* packet;
    u32 value;
    LibDmaCallbacks* completion;
};

/** Partial Lib packet queue; its vtable D_00178F90 comes after its data. */
struct LibPacketQueue
{
    s32 handler_id;
    LibPacketQueueEntry* entries;
    s16 capacity;

    // TODO: Volatile because the wait loop in lib_packet_queue_sync reloads both every pass; the DMA side moves them.
    volatile s16 head;
    volatile s16 tail;
    u8 busy;
    u8 dmac_enabled;
    u8 enabled;
    u8 sending;

    /**
     * @brief Allocate the entries and install the DMA channel 2 interrupt handler.
     * @param capacity Number of entries.
     */
    LibPacketQueue(s16 capacity);

    /** @brief Destroy the queue. */
    virtual ~LibPacketQueue();

    /**
     * @brief Test whether anything other than a stream handover is still queued behind the operation in flight.
     * @return One when such an operation is queued, otherwise zero.
     */
    s32 has_pending_packets();

    /**
     * @brief Finish the packet operation at the queue's head: release an image upload's buffers when asked and tell
     * the operation's completion object.
     */
    void finish_head();

    /**
     * @brief Test whether a live entry holds an operation for a packet.
     * @param operation Operation number.
     * @param packet Packet or object the operation is for.
     * @return One when such an entry is queued.
     */
    s32 is_queued(u16 operation, const void* packet);

    /**
     * @brief Start the next queued packet operation when the queue has work and is enabled.
     * @param value Passed on by the DMA completion path; set_enabled passes zero.
     */
    void start_next(s32 value);

    /**
     * @brief Let queued packets start, or hold them back.
     * @param enable Nonzero lets packets start.
     */
    void set_enabled(s32 enable);

    /**
     * @brief Queue a packet operation, and start the queue if it's idle.
     * @param operation Operation number.
     * @param flags Operation flags.
     * @param packet Packet to send, or the object the operation is for.
     * @param value Operation value, such as a quadword count.
     * @param completion Object told when the operation finishes, or null.
     * @return One when queued, zero when the queue is full.
     */
    u8 enqueue(u32 operation, u32 flags, const void* packet, u32 value, void* completion);
};

struct LibAlphaFillHead;

/** Partial 0x3F10-byte Lib display, with vtable D_178FB0 in main data; its data comes before the vptr. */
class LibDisplay
{
public:
    /** @brief Initialize the display. */
    LibDisplay();

    /**
     * @brief Build a clear packet that fills a rectangle with one colour.
     * @param clear Packet to fill.
     * @param depth_method Depth test method the packet restores afterwards.
     * @param x Left edge, in primitive coordinates.
     * @param y Top edge, in primitive coordinates.
     * @param width Width in pixels.
     * @param height Height in pixels.
     * @param red Red component.
     * @param green Green component.
     * @param blue Blue component.
     * @param alpha Alpha component.
     * @param depth Depth the cleared pixels get.
     */
    void build_clear(LibScreenClear* clear, s16 depth_method, s16 x, s16 y, s16 width, s16 height, u8 red, u8 green,
                     u8 blue, u8 alpha, u32 depth);

    /**
     * @brief Build a clear packet like build_clear, for the second drawing context (TEST_2, PRIM context bit).
     * @param clear Packet to fill.
     * @param depth_method Depth test restored after the clear; 0 leaves depth testing off.
     * @param x Left edge in GS coordinates.
     * @param y Top edge in GS coordinates.
     * @param width Width in pixels.
     * @param height Height in pixels.
     * @param red Red component.
     * @param green Green component.
     * @param blue Blue component.
     * @param alpha Alpha component.
     * @param depth Depth the cleared pixels get.
     */
    void func_004DB600(LibScreenClear* clear, s16 depth_method, s16 x, s16 y, s16 width, s16 height, u8 red, u8 green,
                       u8 blue, u8 alpha, u32 depth);

    /**
     * @brief Set the colour every draw buffer is cleared to.
     * @param red Red component.
     * @param green Green component.
     * @param blue Blue component.
     * @param alpha Alpha component.
     */
    void set_clear_color(u8 red, u8 green, u8 blue, u8 alpha);

    /**
     * @brief Set up the display's GIF tags and default state, size the draw area and allocate its buffers.
     * @param frame_buffer_count Frame buffers the display cycles through.
     */
    void initialize(s32 frame_buffer_count);

    /**
     * @brief Set the draw area's scale and resize it. A scaled display draws its second buffer's environment on
     *        its own.
     * @param filtered Nonzero to copy the scaled area back with bilinear filtering.
     * @param scale_x Horizontal scale.
     * @param scale_y Vertical scale.
     * @param pixel_format Pixel format of the scaled area.
     */
    void set_scale(u8 filtered, float scale_x, float scale_y, s16 pixel_format);

private:
    /**
     * @brief Body of set_scale, which initialize also inlines.
     * @param filtered Nonzero to copy the scaled area back with bilinear filtering.
     * @param scale_x Horizontal scale.
     * @param scale_y Vertical scale.
     * @param pixel_format Pixel format of the scaled area.
     */
    void apply_scale(u8 filtered, float scale_x, float scale_y, s16 pixel_format);

    /** @brief Size the draw area from its base size and scale, rounded up to 64 by 32 pixels. */
    void resize_display_area()
    {
        s32 fields;

        fields = 1;

        if (resident_get_system()->progressive)
        {
            fields = 2;
        }

        display_area.width = ((s32)(display_area.base_width * display_area.scale_x) + 63) & ~63;
        display_area.height = ((s32)(display_area.base_height * display_area.scale_y / fields) + 31) & ~31;
    }

public:
    /**
     * @brief Set up the display environments for a frame size. The three frame buffers follow the depth buffer;
     *        each gets circuit-1 registers and a copy that blends both circuits.
     * @param pixel_format Frame buffer pixel format.
     * @param width Frame width in pixels.
     * @param height Frame height in pixels.
     */
    void configure_display(s16 pixel_format, s16 width, s16 height);

    /**
     * @brief Set up the draw buffers for a frame size and lay out VRAM: the depth buffer at vram_base_page, then
     *        the frame buffers. A scaled display also places the draw area and each enabled screen's buffers after
     *        them.
     * @param pixel_format Frame buffer pixel format.
     * @param width Frame width in pixels.
     * @param height Frame height in pixels (one field when interlaced).
     * @param depth_test Depth test method; 0 for no depth buffer.
     * @param depth_format Depth buffer pixel format.
     */
    void configure_buffers(s16 pixel_format, s16 width, s16 height, s16 depth_test, s16 depth_format);

    /**
     * @brief Show the field that's starting: point the read circuits at the screens drawn for it and, when the
     *        display is scaled and no screen is on circuit 2, send the packets that draw the scaled area.
     * @param field Interlaced field (0 or 1) from GS CSR.
     */
    void vblank(s32 field);

    /**
     * @brief Finish a render iteration: send its draw packets to the queue and pick the buffers to show.
     * @param frame Render iteration.
     * @param queue Packet queue the frame's packets go to.
     */
    void flip(s32 frame, LibPacketQueue* queue);

    /**
     * @brief Send one field's packet list from send_list_set. Entries flagged in unk3E08 are drawn with
     *        environments[0]; the draw environment is put back when the flagged run ends.
     * @param field Interlaced field whose list is sent.
     * @param per_screen Put back the environments of the field's circuit-2 screens instead of buffers[1]'s.
     */
    void send_packet_list(s32 field, bool per_screen);

    /** @brief Send the ready packet, once, if there is one and a packet queue to send it to. */
    void send_ready_packet();

    /**
     * @brief Configure one of the display's screens. Progressive output has no second read circuit, so a
     *        circuit-2 screen is left alone there.
     * @param index Screen index.
     * @param enabled Nonzero to show the screen.
     * @param from_own_buffer Nonzero to copy the screen from its own second buffer instead of the display's first buffer.
     * @param circuit1 Show the screen on read circuit 1.
     * @param circuit2 Show the screen on read circuit 2.
     * @param reserve_vram Nonzero to reserve VRAM pages for the screen's first buffer when the display is sized.
     * @param field Interlaced field the screen is shown in.
     * @param pixel_format Pixel format of the screen's buffers.
     * @param width Screen width in pixels.
     * @param height Screen height in pixels.
     */
    void configure_screen(s32 index, u8 enabled, u8 from_own_buffer, u8 circuit1, u8 circuit2, u8 reserve_vram, u8 field,
                          s16 pixel_format, s16 width, s16 height);

    /**
     * @brief Set the rectangle of a screen that is drawn to.
     * @param index Screen index.
     * @param x Left edge.
     * @param y Top edge.
     * @param width Width in pixels.
     * @param height Height in pixels.
     */
    void set_screen_view(s32 index, s32 x, s32 y, s32 width, s32 height);

    /**
     * @brief Turn the display output on or off. Circuit 1 only comes on when the display allows it (0x3E64).
     * @param enabled Show read circuit 2.
     * @param circuit1 Also show read circuit 1.
     */
    void set_output(bool enabled, bool circuit1);

    /** @brief Rebuild the scaled display's packets, if it's scaled and has a draw area. */
    void refresh_scaled_packets();

    /** @brief Build the packets that draw the scaled draw area onto each screen. */
    void build_scaled_packets();

    /**
     * @brief Get the scale from screen pixels to the draw area. Interlaced output draws one field, so it counts y
     *        in field lines.
     * @param x Receives the horizontal scale.
     * @param y Receives the vertical scale.
     */
    void get_area_scale(float* x, float* y);

    /**
     * @brief Set the depth one level of the first effect is drawn at.
     * @param index Effect level.
     * @param depth Screen depth.
     */
    void set_effect_first_depth(s32 index, s32 depth)
    {
        effect_first_depths[index] = depth;
    }

    /**
     * @brief Set the depth one level of the second effect is drawn at.
     * @param index Effect level.
     * @param depth Screen depth.
     */
    void set_effect_second_depth(s32 index, s32 depth)
    {
        effect_second_depths[index] = depth;
    }

    /**
     * @brief Wait for the next field and set the draw buffers' half-pixel offsets for it.
     * @param frame Render iteration, which picks the draw buffer.
     * @return Field the frame is drawn for (always 0 for progressive output).
     */
    u32 wait_for_field(s32 frame);

    /**
     * @brief Read the low word of a display buffer's ZBUF_1 value.
     * @param index Display buffer.
     * @return Depth buffer base pointer and format.
     */
    u32 get_depth_buffer(s32 index) const
    {
        return *reinterpret_cast<const u32*>(&buffers[index].environment.context1.depth_buffer);
    }

    GsDisplayEnvironment display_environments[LIB_DISPLAY_BUFFER_COUNT];
    LibDisplayRegisters circuit1_registers[LIB_DISPLAY_BUFFER_COUNT];
    GsDisplayEnvironment blend_environments[LIB_DISPLAY_BUFFER_COUNT];
    LibDisplayRegisters blend_registers[LIB_DISPLAY_BUFFER_COUNT];
    LibDisplayBuffer buffers[LIB_DISPLAY_BUFFER_COUNT];
    LibDrawEnvironment environments[2];
    LibDisplayScreen screens[LIB_DISPLAY_SCREEN_COUNT];
    LibDisplayArea display_area;
    u32 vram_free_page;
    u32 vram_base_page;
    u32 depth_buffer_pages;
    LibPacketQueue* packet_queue;
    u8* effect_buffers[2];
    u32 unk3C90[2];
    u8* ready_packets[2];
    u32 ready_sizes[2];
    u8* unk3CA8[2];
    u8 unk3CB0;
    u8 ready_index;
    u8 unk3CB2[2];
    u8* packets[LIB_DISPLAY_PACKET_SET_COUNT][LIB_DISPLAY_PACKET_COUNT];
    u32 packet_sizes[LIB_DISPLAY_PACKET_SET_COUNT][LIB_DISPLAY_PACKET_COUNT];
    s32 packet_set;
    u8* list_buffers[LIB_DISPLAY_PACKET_LIST_COUNT];
    u8** list_packets[LIB_DISPLAY_PACKET_LIST_COUNT];
    u32* list_sizes[LIB_DISPLAY_PACKET_LIST_COUNT];
    u8* unk3E08[LIB_DISPLAY_PACKET_SET_COUNT];
    s32 unk3E10;
    s32 unk3E14;
    s32 unk3E18;
    u8 unk3E1C[4];
    u8* unk3E20;
    u8* unk3E24;
    s32 send_list_set;
    s32 send_list_count;
    u8 unk3E30;
    u8 unk3E31[3];
    u8* unk3E34;
    u64* unk3E38;
    u32 unk3E3C;
    s32 unk3E40;
    u32 unk3E44;
    u8 unk3E48;
    u8 unk3E49[3];
    u32 unk3E4C;
    u32 unk3E50;
    u32 shown_buffers[2];
    s32 frame_buffer_count;
    u32 blend_field_alpha;
    u8 unk3E64;
    u8 unk3E65;
    u8 unk3E66;
    u8 unk3E67;
    u8 unk3E68;
    u8 unk3E69;
    u8 unk3E6A;
    u8 unk3E6B;
    u8 blend_enabled;
    u8 current_buffer;
    u8 unk3E6E[2];
    float blend_alpha;
    u32 clear_color;
    s16 unk3E78;
    s16 unk3E7A;
    u8 effect_enabled;
    u8 effect_first_flag;
    u8 effect_second_flag;
    s8 effect_level;
    float effect_first_scale;
    float effect_second_scale;
    u32 effect_mask;
    u32 effect_first_depths[16];
    u32 effect_second_depths[16];

    /** @brief Destroy the display. */
    virtual ~LibDisplay();

#ifdef SO3_FIELD_1070
    u8 unk3ef8[8];
#endif

    /**
     * @brief Queue the packets that draw a rectangle into both draw buffers, using the next free pair of packets.
     * @param x Rectangle left edge.
     * @param y Rectangle top edge.
     * @param width Rectangle width.
     * @param height Rectangle height.
     * @return Nonzero when the packets were queued; zero when all six pairs are in use or the rectangle is empty.
     */
    s32 queue_rect_copy(s32 x, s32 y, s32 width, s32 height);

    /**
     * @brief Return the frame buffer page of the draw buffer the display is on.
     * @return FRAME base pointer of the second drawing context of draw buffer 0 or 1.
     */
    s32 func_004DBC70();

    /**
     * @brief Read one register of the first drawing context of the draw buffer the display is on, as its raw word.
     * @param index 0 FRAME, 1 ZBUF, 2 XYOFFSET, 3 SCISSOR, 4 TEST.
     * @return The register, or zero for another index.
     */
    u64 func_004DBCA0(s32 index);

    /**
     * @brief Store a new unk3E40 and rewrite the word the context's unk3E38 points at from its top half and unk3E44.
     * @param value New unk3E40.
     */
    void func_004DCDA0(s32 value);

    /**
     * @brief Set up the display's effect with the scales its level picked.
     * @param enabled Turn the effect on.
     * @param first_flag Effect flag.
     * @param second_flag Effect flag.
     * @param level Effect level.
     * @param mask Effect mask.
     * @param first_scale First scale.
     * @param second_scale Second scale.
     */
    void func_004DCDE0(bool enabled, bool first_flag, bool second_flag, s32 level, u32 mask, float first_scale, float second_scale);

    /**
     * @brief Apply the display's effect once it's been set up.
     */
    void func_004DE500();

    /**
     * @brief Build a packet that draws a rectangle of one of the display's buffers back into it as 32-pixel textured
     * sprite strips, scaled from the buffer size to the draw size, optionally offset and alpha blended.
     * @param packet Packet to fill.
     * @param field Interlaced field the packet draws.
     * @param frame_base Frame buffer page.
     * @param pixel_format Frame buffer pixel format.
     * @param width Width drawn.
     * @param height Height drawn.
     * @param base_width Width of the buffer drawn from.
     * @param base_height Height of the buffer drawn from.
     * @param depth_mask Depth the sprites are drawn at.
     * @param blend Nonzero to blend with the texture's alpha.
     * @param alpha Blend alpha, 0x80 for one.
     * @param offset_x Horizontal offset in 1/16 pixels.
     * @param offset_y Vertical offset in 1/16 pixels, halved.
     * @param alpha_reference Alpha test reference, or zero for no alpha test.
     * @param end_packet Nonzero to end the packet with an EOP tag.
     * @param x Rectangle left edge.
     * @param y Rectangle top edge.
     * @param rect_width Rectangle width, or -1 for the draw width.
     * @param rect_height Rectangle height, or -1 for the draw height.
     * @return Packet size in quadwords.
     */
    u32 func_004DEA70(u8* packet, u8 field, u32 frame_base, s16 pixel_format, s16 width, s16 height, s16 base_width, s16 base_height, u32 depth_mask, u8 blend,
                      s32 alpha, s32 offset_x, s32 offset_y, s32 alpha_reference, u8 end_packet, s32 x, s32 y, s32 rect_width, s32 rect_height);

    /**
     * @brief Build a packet that writes an alpha value into the frame buffer wherever the depth test against a depth
     * passes, with sprites 64 pixels wide over a centred area. Only the alpha channel and no depth are written.
     * @param head Packet to build.
     * @param width Area width in pixels.
     * @param height Area height in pixels.
     * @param alpha Alpha value to write.
     * @param depth Depth the sprites are drawn at.
     * @return Packet size in quadwords.
     */
    u32 func_004DF270(LibAlphaFillHead* head, s32 width, s32 height, s32 alpha, u32 depth);
};

/** Screen-space rectangle of the display area, centred on the GS 0x800 origin. */
struct LibScreenBounds
{
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

/**
 * @brief Get the display area's rectangle around the GS origin.
 * @param bounds Rectangle to fill.
 * @param display Display whose area to use.
 */
static inline void lib_screen_bounds(LibScreenBounds* bounds, LibDisplay* display)
{
    bounds->left = 0x800 - display->display_area.width / 2;
    bounds->top = 0x800 - display->display_area.height / 2;
    bounds->right = display->display_area.width / 2 + 0x800;
    bounds->bottom = display->display_area.height / 2 + 0x800;
}

#endif
