#ifndef SO3_OVERLAYS_1067_00_FIELD_SHAPES_H
#define SO3_OVERLAYS_1067_00_FIELD_SHAPES_H

#include "types.h"
#include "main/resident_data.h"
#include "overlays/lib/link_system.h"

/** Shape type ids the field's delayed collision shapes report. */
enum FieldShapeType
{
    FIELD_SHAPE_CAPSULE = 0x4040,
    FIELD_SHAPE_PLANE = 0x4041,
    FIELD_SHAPE_BOX = 0x4042
};

/** Start delay and owner id that the field's collision shapes keep after their Lib shape. */
struct FieldShapeDelay
{
    /** @brief Start with a five-tick delay and no owner. */
    FieldShapeDelay() : delay(5.0f), owner_id(-1)
    {
    }

    /**
     * @brief Count the delay down by the frame ticks.
     * @return Whether the delay has run out; a negative delay never does.
     */
    bool elapsed()
    {
        if (delay < 0.0f)
        {
            return false;
        }

        if (delay > 0.0f)
        {
            delay -= g_frame_ticks;

            if (delay > 0.0f)
            {
                return false;
            }

            delay = 0.0f;
        }

        return true;
    }

    float delay;
    s32 owner_id;
};

/** Field capsule shape that starts updating after a delay, with vtable D_150A40 in main data. */
class FieldDelayedCapsule : public LibCapsuleShape, public FieldShapeDelay
{
public:
    /** @brief Start with the field capsule type. */
    FieldDelayedCapsule()
    {
        type_id = FIELD_SHAPE_CAPSULE;
    }

    virtual ~FieldDelayedCapsule();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};

/** Field rectangle collider that starts updating after a delay, with vtable D_150AD0 in main data. */
class FieldDelayedRect : public LibRectCollider, public FieldShapeDelay
{
public:
    /** @brief Start with the field box type. */
    FieldDelayedRect()
    {
        type_id = FIELD_SHAPE_BOX;
    }

    virtual ~FieldDelayedRect();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};

/**
 * Unbounded field plane that starts updating after a delay, with vtable D_150B60 in main data; the scripts make one
 * in place of a box whose x extent is negative.
 */
class FieldDelayedPlane : public LibPlaneCollider, public FieldShapeDelay
{
public:
    /** @brief Start with the field plane type. */
    FieldDelayedPlane()
    {
        type_id = FIELD_SHAPE_PLANE;
    }

    virtual ~FieldDelayedPlane();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};

#endif
