#ifndef SO3_OVERLAYS_1067_00_HP_MP_GAUGE_H
#define SO3_OVERLAYS_1067_00_HP_MP_GAUGE_H

#include "types.h"
#include "overlays/1067-00/packet_drawer.h"

struct LibCharacterRecord;

/** Pair of words that starts at zero. */
struct FieldScissorWordPair
{
    /** @brief Start at zero. */
    FieldScissorWordPair()
    {
        x = y = 0;
    }

    s32 x;
    s32 y;
};

/** Pair of floats that starts at zero. */
struct FieldScissorFloatPair
{
    /** @brief Start at zero. */
    FieldScissorFloatPair()
    {
        x = y = 0.0f;
    }

    float x;
    float y;
};

/** Partial FieldPacketBuilder with vtable D_159B50 in main data. */
class FieldStatusGaugeBuilder : public FieldPacketBuilder
{
public:
    /** @brief Start with both pairs, the stored values and the scissor flag cleared. */
    FieldStatusGaugeBuilder()
    {
        unk30.x = unk30.y = 0;
        origin.x = origin.y = 0.0f;
        row_spacing = 0.0f;
        character_id = 0;
        party_records = 0;
        scissor_enabled = 0;
    }

    virtual ~FieldStatusGaugeBuilder();

    /**
     * @brief Rebuild the packet: the contents, clipped to the scissor rectangle when one is set.
     * @param first Draw flag; unused.
     * @param depth Draw depth; unused.
     * @param value Draw value; unused.
     */
    virtual void draw_packet(u32 first, u32 depth, float value);

    /**
     * @brief Clip the drawing to a rectangle.
     * @param x Left edge.
     * @param y Top edge.
     * @param width Rectangle width.
     * @param height Rectangle height.
     */
    void set_scissor(s32 x, s32 y, s32 width, s32 height);

    /** @brief Draw the character's HP and MP gauges and, left of the MP gauge, the experience gauge into the packet. */
    void draw_gauges();

    /**
     * @brief Place the gauges.
     * @param x Left edge of the HP and MP gauges.
     * @param y Top of the HP gauge.
     */
    void set_gauge_origin(float x, float y);

    /**
     * @brief Pick the party member whose gauges are drawn and take the screen bounds from the display.
     * @param id Character id; zero is rejected.
     * @param x Unused.
     * @param y Unused.
     * @return True when the character was accepted.
     */
    bool set_gauge_character(u16 id, float x, float y);

    FieldScissorWordPair unk30;
    FieldScissorFloatPair origin;
    float row_spacing;
    u16 character_id;
    LibCharacterRecord* party_records;
    u8 scissor_enabled;
    s32 scissor_x;
    s32 scissor_y;
    s32 scissor_width;
    s32 scissor_height;
};

/** Callback transform that draws through a FieldStatusGaugeBuilder packet drawer at 0xC0. */
class FieldStatusGauges : public FieldPacketDrawerTransform, public FieldStatusGaugeBuilder
{
public:
    FieldStatusGauges();

    virtual ~FieldStatusGauges();

    /** @brief Mark the transform closed, then queue it for release. */
    virtual void destroy();

    virtual void render();

    virtual void update_and_draw(bool first, bool second, bool third);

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
    virtual s32 init_at_origin(s32 code, u32 first, u32 second, float x, float y, float z);

    u8 unk120[4];
    u8 closed;
};

#endif
