#ifndef SO3_OVERLAYS_1067_00_STATUS_CAMERA_H
#define SO3_OVERLAYS_1067_00_STATUS_CAMERA_H

#include "types.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/selection_widgets.h"

class FieldDiscChangeScreen;
struct FieldScreenMarker;
struct FieldVec4A;

/** Completion receiver of FieldDiscChangeScreen's field change and resource requests, vtable D_15BC40 in main data. */
class FieldMarkerStopReceiver : public FieldCallback
{
public:
    /** @brief Start with no stop request. */
    FieldMarkerStopReceiver()
    {
        requested = 0;
    }

    /**
     * @brief Flag the stop request.
     * @param argument Unused.
     */
    virtual void on_notify(void* argument);

    u8 requested;
    u8 unk05[3];
};

/** Timed message marker drawn by the disc change screen, keyed by a kind byte. */
struct FieldScreenMarker
{
    /**
     * @brief Advance a marker's timer: count an expiring marker down, swing a pulsing one between 15 and 30, or fade a
     * plain one in up to 30.
     */
    void advance_timer();

    /** @brief Start as a free slot. */
    FieldScreenMarker()
    {
        kind = -1;
        timer = 0.0f;
        pulsing = 0;
        fading = 0;
        expiring = 0;
    }

    s8 kind;
    u8 unk01[3];
    s32 x;
    s32 y;
    float timer;
    u8 pulsing : 1;
    u8 fading : 1;
    u8 expiring : 1;
    u8 unk10_3 : 5;
    u8 unk11[3];
};

/**
 * Disc change screen: frees the field, decodes one of three prompt screens, asks for the other disc and checks it, then
 * starts the queued map change. Draws through its own packet buffer on VIF1.
 */
class FieldDiscChangeScreen : public LibTransformOwner, public DmaSubmission
{
public:
    FieldDiscChangeScreen();

    /** @brief Free the buffers and the packet buffer, and clear the context's exit-pending flag. */
    virtual ~FieldDiscChangeScreen();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void destroy();

    virtual void update();

    /** @brief Queue the object's DMA submission. */
    virtual void render();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Finish the object's packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Start the object's DMA chain on channel 1 (VIF1).
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Show a marker of the given kind unless one is already up, in the first free slot.
     * @param kind Marker kind; picks the height.
     * @param pulsing Whether the marker pulses.
     */
    void show_marker(s8 kind, bool pulsing);

    /**
     * @brief Add the texture state packet to the object's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2 and TEXA.
     */
    void add_texture_state();

    FieldMarkerStopReceiver receiver;
    FieldScreenMarker markers[4];
    u8 unkec[0x44];
    u8 chain[0x840];
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u8* screen_blocks[6];
    u32 screen_file;
    LibPacketBuffer* packet;
    void* packet_start;
    DmaSourceTag* chain_cursor;
    u32* vif_flush;
    u8 unk9ac[4];
    u32* vif_direct;
    u32 texture;
    float stage_timer;
    float fade_timer;
    s32 map_index;
    s32 screen_resource;
    s8 stage;
    s8 decoded_count;
    s8 disc_index;
    u8 unk9cb[5];
    FieldVec4A start_position;
    float heading;
    float scene_value;
    u32 map_mode;
    char camera_name[0x11];
    u8 after_movie : 1;
    u8 screen_shown : 1;
    u8 unk9fd_2 : 1;
    u8 unk9fd_3_7 : 5;
    u8 unk9fe[2];
};

#endif
