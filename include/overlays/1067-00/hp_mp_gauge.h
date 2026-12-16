#ifndef SO3_OVERLAYS_1067_00_HP_MP_GAUGE_H
#define SO3_OVERLAYS_1067_00_HP_MP_GAUGE_H

#include "types.h"
#include "overlays/1067-00/text_002AE9E0.h"

/** Pair of words that starts at zero. */
struct FieldWordPair159B50
{
    /** @brief Start at zero. */
    FieldWordPair159B50()
    {
        x = y = 0;
    }

    s32 x;
    s32 y;
};

/** Pair of floats that starts at zero. */
struct FieldFloatPair159B50
{
    /** @brief Start at zero. */
    FieldFloatPair159B50()
    {
        x = y = 0.0f;
    }

    float x;
    float y;
};

/** Partial FieldClass159A70 with vtable D_159B50 in main data. */
class FieldClass159B50 : public FieldClass159A70
{
public:
    /** @brief Start with both pairs, the stored values and the scissor flag cleared. */
    FieldClass159B50()
    {
        unk30.x = unk30.y = 0;
        origin.x = origin.y = 0.0f;
        row_spacing = 0.0f;
        character_id = 0;
        characters = 0;
        scissor_enabled = 0;
    }

    virtual ~FieldClass159B50();

    /**
     * @brief Rebuild the packet: the contents, clipped to the scissor rectangle when one is set.
     * @param first Draw flag; unused.
     * @param depth Draw depth; unused.
     * @param value Draw value; unused.
     */
    virtual void func_002BC4F0(u32 first, u32 depth, float value);

    /**
     * @brief Clip the drawing to a rectangle.
     * @param x Left edge.
     * @param y Top edge.
     * @param width Rectangle width.
     * @param height Rectangle height.
     */
    void set_scissor(s32 x, s32 y, s32 width, s32 height);

    void func_002BD370();

    /**
     * @brief Store two float values.
     * @param first First float.
     * @param second Second float.
     */
    void func_002BDF60(float first, float second);

    /**
     * @brief Store a value and the display's centred bounds.
     * @param value Stored halfword; zero leaves the state unchanged.
     * @param x Unused.
     * @param y Unused.
     * @return True when the value was accepted.
     */
    bool func_002BDF70(u16 value, float x, float y);

    FieldWordPair159B50 unk30;
    FieldFloatPair159B50 origin;
    float row_spacing;
    u16 character_id;
    s32 characters;
    u8 scissor_enabled;
    s32 scissor_x;
    s32 scissor_y;
    s32 scissor_width;
    s32 scissor_height;
};

/** Callback transform that draws through a FieldClass159B50 packet drawer at 0xC0. */
class FieldClass159AB0 : public FieldClass1599E0, public FieldClass159B50
{
public:
    FieldClass159AB0();

    virtual ~FieldClass159AB0();

    /** @brief Mark the transform closed, then queue it for release. */
    virtual void destroy();

    virtual void render();

    virtual void func_0044B100(bool first, bool second, bool third);

    /**
     * @brief Finish the transform's packet.
     * @param value Notification value; unused.
     */
    virtual void on_packet_complete(u32 value);

    /**
     * @brief Initialize the transform at the origin with its codes and depth.
     * @param code Transform code.
     * @param first First transform value.
     * @param second Second transform value.
     * @param x Unused first coordinate.
     * @param y Unused second coordinate.
     * @param z Third coordinate.
     * @return One.
     */
    virtual s32 func_002BD190(s32 code, u32 first, u32 second, float x, float y, float z);

    u8 unk120[4];
    u8 closed;
};

#endif
