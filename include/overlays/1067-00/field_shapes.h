#ifndef SO3_OVERLAYS_1067_00_FIELD_SHAPES_H
#define SO3_OVERLAYS_1067_00_FIELD_SHAPES_H

#include "types.h"

#ifdef __cplusplus
#include "main/resident_data.h"
#include "overlays/lib/link_system.h"

/** Start delay and owner id that the field's collision shapes keep after their Lib shape. */
struct FieldShapeDelay
{
    /** @brief Start with a five-tick delay and no owner. */
    FieldShapeDelay() : delay(5.0f), owner_id(-1)
    {
    }

    /**
     * @brief Count the delay down by the frame time.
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
class FieldClass150A40 : public LibClass172FC0, public FieldShapeDelay
{
public:
    /** @brief Start with the field capsule type. */
    FieldClass150A40()
    {
        type_id = 0x4040;
    }

    virtual ~FieldClass150A40();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};

/** Field box shape that starts updating after a delay, with vtable D_150AD0 in main data. */
class FieldClass150AD0 : public LibClass172D80, public FieldShapeDelay
{
public:
    /** @brief Start with the field box type. */
    FieldClass150AD0()
    {
        type_id = 0x4042;
    }

    virtual ~FieldClass150AD0();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};

/** Field shape that starts updating after a delay, with vtable D_150B60 in main data. */
class FieldClass150B60 : public LibClass172EA0, public FieldShapeDelay
{
public:
    /** @brief Start with the field shape type 0x4041. */
    FieldClass150B60()
    {
        type_id = 0x4041;
    }

    virtual ~FieldClass150B60();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};
#endif

#endif
