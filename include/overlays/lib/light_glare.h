#ifndef SO3_OVERLAYS_LIB_LIGHT_GLARE_H
#define SO3_OVERLAYS_LIB_LIGHT_GLARE_H

#include "types.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/image_capture.h"

#ifdef __cplusplus

/** Partial Lib object with vtable D_1728A0 in main data that owns an image capture. */
class LibClass1728A0 : public LibListObject
{
public:
    /** @brief Create the image capture and add it to the renderer. */
    LibClass1728A0();

    /** @brief Release the image capture and destroy the object. */
    virtual ~LibClass1728A0();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Always 16.
     */
    virtual s32 get_default_list_kind();

    /** @brief Release the image capture, then delete the object. */
    virtual void destroy();

    /**
     * @brief Read back the 16 by 16 depth block centred on (x, y) and record the share of its values below the
     *        threshold. The first update only starts the read.
     */
    virtual void update();

    /** @brief Detach and destroy the image capture, if there is one. */
    inline void release_capture();

    /**
     * @brief Set the screen point to sample and the depth to compare against.
     * @param px Screen x.
     * @param py Screen y.
     * @param depth Depth threshold.
     */
    void set_query(s32 px, s32 py, u32 depth)
    {
        x = px;
        y = py;
        threshold = depth;
    }

    void* unk14;
    void* unk18;
    u8 unk1c;
    u8 unk1d[3];
    u8 depth[0x400];
    s32 x;
    s32 y;
    u32 threshold;
    float coverage;
    LibImageCapture* capture;
    u8 unk434[0xC];
};

/** One ray of a LibClass1728E0 burst: its angle and two lengths for each segment. */
struct LibLightRay
{
    float angle;
    float first[8];
    float second[8];
};

/** Partial packet builder with vtable D_1728E0 in main data and an owned buffer. */
class LibClass1728E0 : public LibClass1728C0
{
public:
    /** @brief Construct the builder without a buffer. */
    LibClass1728E0();

    /** @brief Delete the buffer and destroy the builder. */
    virtual ~LibClass1728E0();

    /**
     * @brief Write the object's GIF data at a cursor.
     * @param cursor Where to write.
     * @param x Centre x, in screen pixels.
     * @param y Centre y, in screen pixels.
     * @param color Packed RGB color the object's own color is modulated by.
     * @param scale Size scale.
     * @param angle Rotation in radians.
     * @param alpha Opacity scale.
     * @param scale_x Horizontal stretch.
     * @param scale_y Vertical stretch.
     * @return The cursor after the data.
     */
    virtual void* func_00421650(void* cursor, float x, float y, u32 color, float scale, float angle, float alpha,
                                float scale_x, float scale_y);

    /**
     * @brief Return the size of the object's packet.
     * @return Size, in quadwords.
     */
    virtual s32 func_00424860();

    /**
     * @brief Set the colors the rays shade between.
     * @param centre Color at the centre.
     * @param edge Color at the ends.
     */
    void set_colors(u32 centre, u32 edge)
    {
        centre_color = centre;
        edge_color = edge;
    }

    /**
     * @brief Set the range and jitter of each ray's first length.
     * @param minimum Shortest length.
     * @param maximum Longest length.
     * @param jitter Random extra per segment.
     */
    void set_first_length(float minimum, float maximum, float jitter)
    {
        unk24 = minimum;
        unk28 = maximum;
        unk34 = jitter;
    }

    /**
     * @brief Set the range and jitter of each ray's second length.
     * @param minimum Shortest length.
     * @param maximum Longest length.
     * @param jitter Random extra per segment.
     */
    void set_second_length(float minimum, float maximum, float jitter)
    {
        unk2c = minimum;
        unk30 = maximum;
        unk38 = jitter;
    }

    float alpha;
    u32 edge_color;
    u32 centre_color;
    s32 unk1c;
    s32 unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float max_length;
    LibLightRay* rays;
};

/** Partial packet builder with vtable D_172900 in main data. */
class LibClass172900 : public LibClass1728C0
{
public:
    /** @brief Start with five segments. */
    LibClass172900()
    {
        segments = 5;
    }

    virtual ~LibClass172900();

    /**
     * @brief Write the object's GIF data at a cursor.
     * @param cursor Where to write.
     * @param x Centre x, in screen pixels.
     * @param y Centre y, in screen pixels.
     * @param color Packed RGB color the object's own color is modulated by.
     * @param scale Size scale.
     * @param angle Rotation in radians.
     * @param alpha Opacity scale.
     * @param scale_x Horizontal stretch.
     * @param scale_y Vertical stretch.
     * @return The cursor after the data.
     */
    virtual void* func_00421650(void* cursor, float x, float y, u32 color, float scale, float angle, float alpha,
                                float scale_x, float scale_y);

    /**
     * @brief Return the size of the object's packet.
     * @return Size, in quadwords.
     */
    virtual s32 func_00424860();

    float alpha;
    u32 color;
    float inner_radius;
    float width;
    s32 segments;
};

/** Partial packet builder with vtable D_172920 in main data. */
class LibClass172920 : public LibClass1728C0
{
public:
    LibClass172920()
    {
    }

    virtual ~LibClass172920();

    /**
     * @brief Write the object's GIF data at a cursor.
     * @param cursor Where to write.
     * @param x Centre x, in screen pixels.
     * @param y Centre y, in screen pixels.
     * @param color Packed RGB color the object's own color is modulated by.
     * @param scale Size scale.
     * @param angle Rotation in radians.
     * @param alpha Opacity scale.
     * @param scale_x Horizontal stretch.
     * @param scale_y Vertical stretch.
     * @return The cursor after the data.
     */
    virtual void* func_00421650(void* cursor, float x, float y, u32 color, float scale, float angle, float alpha,
                                float scale_x, float scale_y);

    /**
     * @brief Return the size of the object's packet.
     * @return Size, in quadwords.
     */
    virtual s32 func_00424860();

    /**
     * @brief Set the five colors, centre outwards.
     * @param first Centre color.
     * @param second Color at the inner radius.
     * @param third Color at the first band's edge.
     * @param fourth Color at the second band's edge.
     * @param fifth Color at the third band's edge.
     */
    void set_colors(u32 first, u32 second, u32 third, u32 fourth, u32 fifth)
    {
        colors[0] = first;
        colors[1] = second;
        colors[2] = third;
        colors[3] = fourth;
        colors[4] = fifth;
    }

    /**
     * @brief Set the four band widths.
     * @param first First band.
     * @param second Second band.
     * @param third Third band.
     * @param fourth Fourth band.
     */
    void set_widths(float first, float second, float third, float fourth)
    {
        widths[0] = first;
        widths[1] = second;
        widths[2] = third;
        widths[3] = fourth;
    }

    float alpha;
    u32 colors[5];
    float inner_radius;
    float widths[4];
};

/** Partial packet builder with vtable D_172940 in main data. */
class LibClass172940 : public LibClass1728C0
{
public:
    LibClass172940()
    {
    }

    virtual ~LibClass172940();

    /**
     * @brief Write the object's GIF data at a cursor.
     * @param cursor Where to write.
     * @param x Centre x, in screen pixels.
     * @param y Centre y, in screen pixels.
     * @param color Packed RGB color the object's own color is modulated by.
     * @param scale Size scale.
     * @param angle Rotation in radians.
     * @param alpha Opacity scale.
     * @param scale_x Horizontal stretch.
     * @param scale_y Vertical stretch.
     * @return The cursor after the data.
     */
    virtual void* func_00421650(void* cursor, float x, float y, u32 color, float scale, float angle, float alpha,
                                float scale_x, float scale_y);

    /**
     * @brief Return the size of the object's packet.
     * @return Size, in quadwords.
     */
    virtual s32 func_00424860();

    /**
     * @brief Set the four colors, centre outwards.
     * @param first Centre color.
     * @param second Inner edge color.
     * @param third Middle color.
     * @param fourth Outer color.
     */
    void set_colors(u32 first, u32 second, u32 third, u32 fourth)
    {
        colors[0] = first;
        colors[1] = second;
        colors[2] = third;
        colors[3] = fourth;
    }

    /**
     * @brief Set the two band widths.
     * @param inner Width of the solid band.
     * @param outer Width of the fading band.
     */
    void set_widths(float inner, float outer)
    {
        widths[0] = inner;
        widths[1] = outer;
    }

    float alpha;
    u32 colors[4];
    float inner_radius;
    float widths[2];
};

/**
 * Partial Lib transform with vtables D_172960 (primary), D_1729E4 (DMA submission) and D_1729F4 (list receiver) in
 * main data. Its list holds the packet builders whose packets go into its own packet.
 */
class LibClass172960 : public LibTransform, public DmaSubmission, public LibListReceiver
{
public:
    /** @brief Initialize the transform with an empty builder list and no packet. */
    LibClass172960();

    /** @brief Delete the packet, then release the object at unk240 and delete the builders if unk23d is set. */
    virtual ~LibClass172960();

    /** @brief Release the object at unk240 if unk23d is set, then queue the transform for release. */
    virtual void destroy();

    /** @brief Queue the object's DMA submission on VIF1. */
    virtual void render();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Return the bounding sphere Lib culls against.
     * @return Sphere in a local of this function: zero centre and a radius of 1e30, so the object is never culled.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Build the object's packet.
     * @param matrix Matrix supplied by the caller.
     * @param context Opaque caller context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Send the packet on VIF1 in normal mode.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Finish the packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /** @brief Allocate a packet big enough for every builder in the list, plus 20 quadwords. */
    void allocate_packet();

    LibPacketBuffer* packet;
    float unk22c;
    u32 unk230;
    u32 packet_quadwords;
    u32 packet_address;
    u8 unk23c;
    u8 unk23d;
    u8 unk23e;
    u8 unk23f;
    LibClass1728A0* unk240;
};
#endif

#endif
