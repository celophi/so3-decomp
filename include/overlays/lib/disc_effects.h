#ifndef SO3_OVERLAYS_LIB_DISC_EFFECTS_H
#define SO3_OVERLAYS_LIB_DISC_EFFECTS_H

#include "types.h"
#include "main/main.h"
#include "overlays/lib/transform.h"

struct LibVector4;

/**
 * Transform that draws one VIF1 packet of its own, with vtables D_1748D0 and D_174954 in main data; LibExpandingRings
 * and the other emitter-like classes derive from it.
 */
class LibPacketTransform : public LibTransform, public DmaSubmission
{
public:
    /** @brief Start with no packet buffer, type ID 0xA00 and the class's draw bucket. */
    LibPacketTransform();

    /** @brief Draw in bucket 8. */
    virtual void set_default_draw_bucket();

    /** @brief Delete the packet buffer. */
    virtual ~LibPacketTransform();

    /** @brief Update the transform and mark the renderer's first pass ready. */
    virtual void update();

    /** @brief Close the packet with a DIRECTHL tag for its size and queue it on VIF1. */
    virtual void render();

    virtual const LibVector4* get_bounding_sphere();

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

    /**
     * @brief Write a Gouraud-shaded strip or fan of perspective-textured vertices into the object's packet: each vertex's
     *        colour, its ST from the projected screen point, and its XYZF2, with the drawing kick suppressed for the
     *        vertex and the two after it when a vertex falls outside the drawing area or the depth range.
     * @param count Number of vertices.
     * @param positions Vertex positions.
     * @param attributes Per-vertex attribute vectors for the 0x958 microprogram.
     * @param colors Packed RGBA colour of each vertex.
     * @param blend Nonzero to alpha blend.
     * @param fan Nonzero for a fan, zero for a strip.
     */
    void func_0044D1D0(s32 count, LibVector4* positions, LibVector4* attributes, u32* colors, u8 blend, s32 fan);

    /**
     * @brief Add a textured, perspective-projected triangle strip or fan to the object's packet: each point is
     *        transformed by the matrix in vf1-vf4, its ST coordinates come from the screen position scaled by unk24c /
     *        unk250, and a vertex whose last three points left the screen or depth range is drawn without a kick.
     * @param count Number of vertices.
     * @param positions Vertex positions.
     * @param attributes Vertex vectors for microprogram 0x958.
     * @param color Vertex color.
     * @param blend Nonzero to alpha blend.
     * @param fan Nonzero for a fan, zero for a strip.
     */
    void func_0044D600(s32 count, LibVector4* positions, LibVector4* attributes, u32 color, u8 blend, s32 fan);

    u8 unk214[0xC];
    LibVector4 bounding_sphere;
    LibPacketBuffer* packet;
    u32* packet_tag;
    s32 unk238;
    s32 unk23c;
    u32 qwc;
    u8 unk244;
    u8 unk245;
    float unk248;
    float unk24c;
    float unk250;
};

/** LibPacketTransform with its own packet builder, with vtables D_174970 and D_1749F4 in main data. */
class LibClass174970 : public LibPacketTransform
{
public:
    /** @brief Start with type ID 0xA02 and no buffers. */
    LibClass174970();

    virtual ~LibClass174970();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Set the grid size and replace the packet buffer with one big enough for it.
     * @param columns Number of columns.
     * @param rows Number of rows.
     */
    void set_grid_size(s32 columns, s32 rows);

    float row_amplitude;
    float row_frequency;
    float row_phase;
    u8 unk26c[4];
    float column_amplitude;
    float column_frequency;
    float column_phase;
    u8 unk27c[4];
    s32 columns;
    s32 rows;
    float left;
    float top;
    float width;
    float height;
    u32 unk298;
    u32 alpha;
};

/** LibPacketTransform that LibClass174AC0 and LibClass174B70 build on, with vtables D_174A10 and D_174A94 in main data. */
class LibClass174A10 : public LibPacketTransform
{
public:
    LibClass174A10()
    {
    }

    virtual ~LibClass174A10()
    {
    }
};

/** LibClass174A10 with a sample grid and two angle setters, with vtables D_174AC0 and D_174B44 in main data. */
class LibClass174AC0 : public LibClass174A10
{
public:
    /** @brief Start with type ID 0xA02 and no buffers. */
    LibClass174AC0();

    /** @brief Free the sample buffer. */
    virtual ~LibClass174AC0();

    virtual void build_packet(const void* matrix, void* context);

    virtual void func_0044FDA0(s32 columns, s32 rows);

    /**
     * @brief Store three values: the first as degrees, the third as turns.
     * @param values Three values.
     */
    virtual void func_00451AD0(const float* values);

    /**
     * @brief Store three values, the first and third as degrees.
     * @param values Three values.
     */
    virtual void func_00451B20(const float* values);

    s32 columns;
    s32 rows;
    float unk268;
    float unk26c;
    float unk270;
    float unk274;
    float unk278;
    float unk27c;
    void* samples;
    float unk284;
    float unk288;
    u32 first_color;
    u32 second_color;
    u32 alpha;
    u8 unk298[8];
};

/** LibClass174A10 with a sample grid and two setters, with vtables D_174B70 and D_174BF4 in main data. */
class LibClass174B70 : public LibClass174A10
{
public:
    /** @brief Start with type ID 0xA01 and no buffers. */
    LibClass174B70();

    /** @brief Free the sample buffer. */
    virtual ~LibClass174B70();

    virtual void build_packet(const void* matrix, void* context);

    virtual void func_00451850(s32 columns, s32 rows);

    /**
     * @brief Store three values, the third as turns.
     * @param values Three values.
     */
    virtual void func_00451A60(const float* values);

    /**
     * @brief Store three values, the first as degrees.
     * @param values Three values.
     */
    virtual void func_00451AA0(const float* values);

    s32 columns;
    s32 rows;
    float unk268;
    float unk26c;
    float unk270;
    float unk274;
    float unk278;
    float unk27c;
    void* samples;
    float unk284;
    float unk288;
    u32 first_color;
    u32 second_color;
    u32 alpha;
    u8 unk298[8];
};

#endif
