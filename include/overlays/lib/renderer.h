#ifndef SO3_OVERLAYS_LIB_RENDERER_H
#define SO3_OVERLAYS_LIB_RENDERER_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/occluder.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/frame_capture.h"

class LibRenderer;

#define LIB_RENDERER_BUFFER_SIZE 0x2000
#define LIB_DRAW_LAYER_COUNT 32

/** Second copy of the draw display that LibRenderer::set_display keeps; Lib's image code reads it. */
#ifdef SO3_FIELD_1070
extern LibDisplay* g_shadow_caster_display;
#else
extern LibDisplay* D_001B6520;
#endif

/**
 * @brief First of the renderer's light steps.
 * @param renderer Renderer.
 */
/** Reciprocal of g_frame_ticks, refreshed each frame. */
extern float g_inverse_frame_ticks;

extern LibBusyObject* g_vif0_channel;
extern u64 D_001B65C8;

/**
 * @brief Pass a batch of table entry handles to the manager.
 * @param manager Manager object that receives the entries.
 * @param count Number of entries.
 * @param entries Entry handles.
 */
void lib_renderer_cull_objects(void* manager, s32 count, void** entries);

/**
 * Partial renderer pass that draws to the display at 0x94; the fields from 0xA0 on are the settings the blur and glow
 * passes share.
 */
struct LibRendererPass : public LibTransformOwner
{
    u8 unk90[4];
    LibDisplay* display;
    u8 unk98[4];
    u8 unk9c;
    u8 unk9d;
    u8 unk9e[2];
    float strength;
    float level_gain;
    u32 color;
    u8 mode;
    u8 low_precision;
    u8 alpha_masked;
    u8 enabled;
};

/** Partial renderer pass that lib_initialize can switch on, drawing to the display at 0x128. */
struct LibRendererExtra : public LibTransformOwner
{
    u8 unk90[6];
    u8 enabled;
    u8 unk97[0x91];
    LibDisplay* display;
};

/** Transform owner that is also a DMA submission (vtables D_00178C00 and D_00178C74 in main data); only its destructor is known. */
class LibClass178C00 : public LibTransformOwner, public DmaSubmission
{
public:
    /** @brief Set the object's type ID after the base constructors. */
    LibClass178C00();

    virtual ~LibClass178C00();

    /** @brief Forget the owning list, then destroy through the base. */
    virtual void destroy();

    /** @brief Queue this object's DMA submission on the VIF1 queue. */
    virtual void render();

    /**
     * @brief Build this object's VIF1 packet.
     * @param matrix View matrix.
     * @param context Packet building context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Start the object's DMA chain on channel 1 (VIF1).
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Finish the object's packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    u8 unk94[0x4C];
    u8 chain[0x20];
    u8 unk100[0x80];
};

/** Transform owner that is also a DMA submission (vtables D_00178B70 and D_00178BE4 in main data); only its destructor is known. */
class LibClass178B70 : public LibTransformOwner, public DmaSubmission
{
public:
    /** @brief Set the object's type ID after the base constructors. */
    LibClass178B70();

    virtual ~LibClass178B70();

    /** @brief Forget the owning list, then destroy through the base. */
    virtual void destroy();

    /** @brief Queue this object's DMA submission on the VIF1 queue. */
    virtual void render();

    /**
     * @brief Build this object's VIF1 packet.
     * @param matrix View matrix.
     * @param context Packet building context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Start the object's DMA chain on channel 1 (VIF1).
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Finish the object's packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    u8 unk94[0x4C];
    u8 chain[0x10];
    u8 unkf0[0x70];
};

/**
 * One of the renderer's 32 extra layers: a square render target of `size` pixels, with an MLPS image header and its
 * info block built in place so the layer can be looked up like any other image.
 */
struct LibRenderLayer
{
    s32 size;
    LibDisplayManager* display_manager;
    u32 unk08;
    s16 unk0c;
    s16 unk0e;
    u32 tag;
    s32 index;
    u8 unk18[0x18];
    LibImageHeader* image;
    u8 unk34[4];
    LibImageHeader header;
    u8 unk54[4];
    LibImageInfo info;
};

/** GS packet that draws eight sprite vertices with the depth test and scissor set around them. */
struct LibSpritePacket
{
    LibSpritePacket();

    u32 dma_tag[2];
    u32 vif_flush;
    u32 vif_direct;
    u64 gif_tag;

    union
    {
        u64 gif_registers;

        struct
        {
            u64 register0 : 4;
            u64 unused : 60;
        } gif_register_fields;
    };

    GsRegisterValue test;
    GsRegisterValue fba;
    GsRegisterValue prim;
    GsRegisterValue rgbaq;
    GsRegisterValue xyz[8];
    GsRegisterValue restore_test;
    GsRegisterValue scissor;
};

/** Packet that sets FRAME_1, ZBUF_1, XYOFFSET_1 and SCISSOR_1 through A+D. */
struct LibDrawEnvPacket
{
    /** @brief Set up the packet's fixed words: its tags and the register each write goes to. */
    LibDrawEnvPacket()
    {
        vif_flush = 0x11000000;
        vif_nop[0] = 0;
        vif_nop[1] = 0;
        vif_direct = 0x51000005;
        gif_tag = 4 | GIF_TAG_EOP | GIF_TAG_NREG(1);
        gif_registers = 0;
        gif_register_fields.register0 = GIF_REGISTER_AD;
        frame.address = GS_REGISTER_FRAME_1;
        zbuf.address = GS_REGISTER_ZBUF_1;
        xyoffset.address = GS_REGISTER_XYOFFSET_1;
        scissor.address = GS_REGISTER_SCISSOR_1;
    }

    u32 vif_flush;
    u32 vif_nop[2];
    u32 vif_direct;
    u64 gif_tag;

    union
    {
        u64 gif_registers;

        struct
        {
            u64 register0 : 4;
            u64 unused : 60;
        } gif_register_fields;
    };

    GsRegisterValue frame;
    GsRegisterValue zbuf;
    GsRegisterValue xyoffset;
    GsRegisterValue scissor;
};

class LibDisplay;
class LibDisplayManager;

/** Partial Lib renderer (g_renderer); it alternates between two packet buffers each frame. */
class LibRenderer : public LibUpdateList
{
public:
    /**
     * @brief Build the renderer's members, passes and per-layer cameras, then draw on a display.
     * @param target Display to draw on.
     */
    LibRenderer(LibDisplay* target);

    /** @brief Destroy the renderer. */
    virtual ~LibRenderer();

    /**
     * @brief Draw everything on a display: the renderer, its manager's effect, its passes, g_display and D_001B6520.
     * @param target Display to draw on.
     */
    void set_display(LibDisplay* target)
    {
        display = target;
        g_display = target;

        if (manager != 0)
        {
            manager->effect_display = target;
        }

        frame_capture->display = target;
        unk4460->display = target;
        blur_pass->display = target;
        glow_pass->display = target;
        extra->display = target;
#ifdef SO3_FIELD_1070
        g_shadow_caster_display = target;
#else
        D_001B6520 = target;
#endif
    }

    /** @brief Start a frame: swap packet buffers and, with a list and a camera, build the frame's packets. */
    void begin_frame();

    void func_004D4700();

    /**
     * @brief Kick the packet queue if a main packet is waiting, then render every object in the current list that is a
     *        bucket packet with work; with none, flag the display once the main packet is done.
     */
    void func_004D4560();

    /**
     * @brief Build this frame's draw list. With layered objects, the first object to name a layer in its mask gets that
     *        layer's start marker, the layer's own list and its end marker in front of it.
     */
    void func_004D2C70();

    /**
     * @brief Test or wait for the renderer's packets in flight.
     * @param poll Nonzero to only test; zero to wait until none is in flight.
     * @return Whether a packet is in flight (when polling).
     */
    bool func_004D44D0(s32 poll);

    /** @brief Do nothing. */
    virtual void func_slot38();

    /** @brief Update the listed nodes, then make the next hit test start from the first node. */
    virtual void func_slot3C();

    /** @brief Run the light steps and hand the spot lights to the light list. */
    void update_lights();

    /**
     * @brief Set up one of the renderer's extra layers as a square render target, with its MLPS image header and info
     *        block built in place.
     * @param layer Layer number, from 1.
     * @param size Width and height in pixels, a power of two.
     * @param manager Display manager the layer draws with.
     */
    void func_004D08D0(s32 layer, s32 size, LibDisplayManager* manager);

    /**
     * @brief Build the packets of one of the renderer's extra layers.
     * @param layer Layer number, from 1.
     */
    s32 func_004D0B10(u32 layer);

    /**
     * @brief Run the renderer's per-frame packet passes.
     */
    void func_004D0F80();

    /**
     * @brief Sort a range of draw objects by depth, deepest first: an explicit-stack quicksort down to runs of ten,
     *        then one insertion pass.
     * @param items Objects to sort.
     * @param first First index.
     * @param last One past the last index.
     */
    void func_004D1360(LibTransformOwner** items, s32 first, s32 last);

    /**
     * @brief Sort a renderer's objects into a draw list.
     * @param list Receives the objects.
     * @param layer Layer to collect; zero for the main list.
     * @return Number of objects written.
     */
    s32 func_004D1550(LibTransformOwner** list, s32 layer);

    /**
     * @brief Third of the renderer's light steps.
     */
    void func_004D3290();

    /**
     * @brief Second of the renderer's light steps.
     */
    void func_004D3480();

    /**
     * @brief First light step: test every model in the renderer against its display's camera, fade the ones flagged to
     *        fade with distance, and list the visible ones with their depths.
     */
    void func_004D3780();

    /**
     * @brief Make the renderer, its passes and the global display pointers draw on a display.
     * @param display Display to draw on.
     */
    void func_003F3EA0(LibDisplay* display);

    u8* cursor;
    u8* unk7c;
    u8 buffers[2][LIB_RENDERER_BUFFER_SIZE];
    LibDisplayManager* manager;
    LibLightList* light_list;
    LibDisplay* display;
    u32 unk408c;
    s32 unk4090;
    s32 current_count;
    s32 list_counts[2];
    u32 unk40a0;
    s32 packet_ticks;
    LibTransformOwner* main_packet;
    LibTransformOwner* bucket_packet;
    u32 unk40b0;
    u32 unk40b4;
    float fade_distance;
    u8 unk40bc[4];
    s32 packet_start_time;
    s32 unk40c4;
    u8 main_packet_busy;
    u8 bucket_packet_busy;
    u8 unk40ca;
    u8 unk40cb;
    u8 unk40cc;
    u8 unk40cd;
    u8 unk40ce;
    u8 unk40cf;
    u8 box_cull_enabled;
    u8 buffer_index;
    u8 unk40d2;
    u8 unk40d3;
    LibTextureCache* unk40d4;
    LibOccluderList occluders;
    LibMatrix44Value unk4360;
    u8* sphere_buffer;
    LibTransformOwner** buckets[11];
    u8 unk43d0[4];
    u8* unk43d4;
    u8* unk43d8[LIB_DRAW_LAYER_COUNT];
    LibFrameCapturePass* frame_capture;
    LibRendererPass* unk445c;
    LibRendererPass* unk4460;
    LibRendererPass* blur_pass;
    LibRendererPass* glow_pass;
    LibRendererExtra* extra;
    LibUpdateListObject unk4470[32];
    LibClass178C00 unk5770[32];
    LibClass178B70 unk8770[32];
    LibRenderLayer layers[LIB_DRAW_LAYER_COUNT];
    class LibCamera* cameras[LIB_DRAW_LAYER_COUNT];
    u8 unkc0f0[0x40];
    LibSpritePacket sprite_packets[32];
    LibDrawEnvPacket draw_envs[2][32];
    u8 unkf930[0x40];
    s32 visible_count;
};

inline void LibRenderer::update_lights()
{
    func_004D3780();
    func_004D3480();
    func_004D3290();
    light_list->assign_spot_lights(this);
}

/** List object with vtable D_178C90 in main data that runs the renderer's frame passes. */
class LibFramePassList : public LibListObject
{
public:
    /**
     * @brief Run the given renderer's passes, on the scratchpad stack.
     * @param renderer Renderer.
     */
    LibFramePassList(LibRenderer* renderer) : renderer(renderer)
    {
        object_kind |= 4;
    }

    virtual ~LibFramePassList();

    /**
     * @brief Return the list kind.
     * @return Ten.
     */
    virtual s32 get_default_list_kind();

    /** @brief Run the renderer's per-frame passes, then its light steps. */
    virtual void update();

    LibRenderer* renderer;
};

/**
 * @brief Run the renderer's light steps and hand the spot lights to the light list.
 * @param renderer Renderer.
 */
void lib_renderer_update_lights(LibRenderer* renderer);

#endif
