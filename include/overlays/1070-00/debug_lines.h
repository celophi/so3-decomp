#ifndef SO3_OVERLAYS_1070_00_DEBUG_LINES_H
#define SO3_OVERLAYS_1070_00_DEBUG_LINES_H

#include "types.h"
#include "main/packet.h"
#include "main/resident_data.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/target_shapes.h"

/** Base of the older Field build's line drawing: a colour and what to do when a packet is full; vtable D_16F7D0. */
class FieldDebugLineColor
{
public:
    u32 color;

    /** @brief Called when a packet has no room for a line. */
    virtual void on_packet_full() = 0;
};

/** Draws lines in one colour, with vtable D_174780 in main data. */
class FieldDebugLines : public FieldDebugLineColor
{
public:
    /** @brief Called when a packet has no room for a line; does nothing. */
    virtual void on_packet_full();

    /**
     * @brief Append a line between two points, unless either one is off the screen.
     * @param packet Packet to append to.
     * @param from First point.
     * @param to Second point.
     */
    void draw_line(ResidentPacket* packet, const FieldVec4B* from, const FieldVec4B* to);
};

struct FieldShapeDescriptor;
struct FieldShapeRecord;
struct FieldShapeResource;
class LibTransform;

/**
 * Lines around the shapes of a collision resource, drawn while the older Field build's debug options ask for them. It is
 * built from Lib functions, with vtable D_178420 in main data.
 */
class LibShapeLines : public FieldGsRegisterTransform
{
public:
#ifdef SO3_BATTLE_3253
    /** @brief Start without shapes. */
    LibShapeLines();
#endif

    /**
     * @brief Create the lines for every shape of a resource.
     * @param resource Shape resource.
     */
    LibShapeLines(FieldShapeResource* resource)
    {
        func_003F9CD0(resource);
    }

    virtual ~LibShapeLines();

    /**
     * @brief Create the lines for every shape of a resource.
     * @param resource Shape resource.
     */
    void func_003F9CD0(FieldShapeResource* resource);

    /**
     * @brief Add a sphere that moves with a transform.
     * @param sphere Centre, with the radius as w.
     * @param transform Transform the sphere moves with.
     */
    void func_003F95E0(const FieldVec4B* sphere, LibTransform* transform);

#ifdef SO3_BATTLE_3253
    /**
     * @brief Add a box that moves with a transform.
     * @param box Smallest and largest corner.
     * @param transform Transform the box moves with.
     */
    void func_003F96A0(const FieldVec4B* box, LibTransform* transform);
#endif

    /**
     * @brief Remove the lines of one shape.
     * @param shape Shape descriptor.
     * @param record The shape's record.
     */
    void func_003F8F10(FieldShapeDescriptor* shape, FieldShapeRecord* record);

    /**
     * @brief Add the lines of one shape.
     * @param shape Shape descriptor.
     * @param record The shape's record.
     */
    void func_003F9820(FieldShapeDescriptor* shape, FieldShapeRecord* record);

    /**
     * @brief Update the lines around a point; what the distance does isn't known.
     * @param centre Point the camera looks at.
     * @param distance Distance passed by every caller as 30.
     */
    void func_003F8F80(const FieldVec4A* centre, float distance);

    u8 unk30[0x24];
    LibUpdateList shapes;
    bool unkcc_0 : 1;
    bool visible : 1;
    bool unkcc_2 : 1;
#ifdef SO3_BATTLE_3253
    bool unkcc_3 : 1;
    bool unkcc_4 : 1;
    u8 unkcc_5_7 : 3;
#else
    u8 unkcc_3_7 : 5;
#endif
};

/**
 * @brief Report whether the debug options are locked.
 * @param state Debug state.
 * @return Nonzero while they are locked.
 */
static inline s32 field_options_lock(const FieldDebugState* state)
{
    return state->options_locked;
}

/**
 * @brief Get the debug option bits the shape lines look at.
 * @return The options, or zero without a debug state or while they are locked.
 */
// TODO: This does the same as field_debug_options, but only this shape matches where the lines are shown.
static inline u32 shape_line_options()
{
    const FieldDebugState* state = g_field_context_ref->context->debug_state;

    if (state)
    {
        return field_options_lock(state) ? 0 : state->options;
    }

    return 0;
}

enum
{
    FIELD_GROUND_GRID_SIZE = 5
};

/** Grid of lines over the ground that the older Field build's debug options show, with vtable D_16F760 in main data. */
class FieldGroundGrid : public FieldDebugLines, public FieldGsRegisterTransform
{
public:
    /** @brief Allocate the points and start with half transparent black lines 120 units apart. */
    FieldGroundGrid();

    /** @brief Free the points. */
    virtual ~FieldGroundGrid();

    /** @brief Lay the points out around the player, just above the ground. */
    virtual void update();

    /**
     * @brief Draw the grid's lines while the debug option for it is on.
     * @param packet Packet to append to.
     */
    virtual void add_gs_registers(ResidentPacket* packet);

    /** @brief Detach the grid and add it to the resident release queue. */
    virtual void release();

    FieldVec4B* points;
    float spacing;
};

/** Point on the ground plane. */
struct FieldGroundPoint
{
    /** @brief Start at the origin. */
    FieldGroundPoint()
    {
        z = 0.0f;
        x = 0.0f;
    }

    float x;
    float z;
};

/** Edges of a box-shaped event area that the debug options show, with vtable D_16E1B0 in main data. */
class FieldRectOutline : public FieldGsRegisterTransform
{
public:
    /**
     * @brief Start the outline of a box.
     * @param shape_value Box to outline.
     */
    FieldRectOutline(FieldRectShapeBase* shape_value)
    {
        shape = shape_value;
    }

    virtual ~FieldRectOutline()
    {
    }

    /** @brief Detach the outline and add it to the resident release queue. */
    virtual void release();

    /**
     * @brief Draw the box's edges while the debug option for it is on.
     * @param packet Packet to append to.
     */
    virtual void add_gs_registers(ResidentPacket* packet);

    /**
     * @brief Append a line between two points, unless either one is off the screen.
     * @param packet Packet to append to.
     * @param from First point.
     * @param to Second point.
     */
    void draw_line(ResidentPacket* packet, const FieldVec4B* from, const FieldVec4B* to);

    /** @brief Work out the corners from the box's size and rotation, and pick the colour. */
    void update_corners();

    FieldRectShapeBase* shape;
    u32 color;
    FieldGroundPoint corners[5];
};

/** Edges of a cylindrical event area that the debug options show, with vtable D_16E2D0 in main data. */
class FieldCylinderOutline : public FieldGsRegisterTransform
{
public:
    virtual ~FieldCylinderOutline()
    {
    }

    /** @brief Detach the outline and add it to the resident release queue. */
    virtual void release();

    /**
     * @brief Draw the cylinder's edges while the debug option for it is on.
     * @param packet Packet to append to.
     */
    virtual void add_gs_registers(ResidentPacket* packet);

    /**
     * @brief Append the top and bottom rings and dashed lines between them.
     * @param packet Packet to append to.
     * @param centre Centre of the bottom ring.
     * @param radius Radius of the rings.
     * @param height Height of the cylinder.
     */
    void draw_cylinder(ResidentPacket* packet, const FieldVec4B* centre, float radius, float height);

    /** @brief Pick the colour: green for a shape that needs a button press, otherwise orange. */
    void update_color()
    {
        color = (shape->shape_kind & EVENT_SHAPE_CONDITIONAL) ? 0xFF008000 : 0xFF0040E0;
    }

    FieldCylinderShapeBase* shape;
    u32 color;
};

#endif
