#ifndef SO3_OVERLAYS_LIB_MOVING_WIDGET_H
#define SO3_OVERLAYS_LIB_MOVING_WIDGET_H

#include "types.h"
#include "overlays/lib/ui_object.h"

#ifdef __cplusplus
class ItemCreationClass175030;
#else
typedef struct ItemCreationClass175030 ItemCreationClass175030;
#endif

#ifndef __cplusplus
typedef struct ItemCreationClass175030 LibClass175030;
#endif
#ifdef __cplusplus

typedef ItemCreationClass175030 LibClass175030;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize the moving widget's storage and position.
 * @param object Moving widget with its storage base at offset 0x40.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return One on successful setup, otherwise zero.
 */
s32 lib_moving_widget_init_position(LibClass175030* object, float x, float y);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
/** Two-dimensional screen position. */
struct LibPoint2
{
    float x;
    float y;
};

/** 0x3C-byte state that moves a widget towards a target position over a set time, with its vptr after the state. */
class LibMovementState
{
public:
    LibStorageBlock0C unk00;
    u8 unk0c[4];
    LibPoint2 position;
    LibPoint2 previous_position;
    LibPoint2 target;
    float move_frames;
    float speed;
    float alpha;
    u8 speed_ready;
    u8 arrived;
    u8 unk36[2];

    /** @brief Initialize the storage and clear its three scalar pairs. */
    LibMovementState()
    {
        position.y = 0.0f;
        position.x = 0.0f;
        previous_position.y = 0.0f;
        previous_position.x = 0.0f;
        target.y = 0.0f;
        target.x = 0.0f;
    }

    virtual ~LibMovementState()
    {
    }

    /** @brief Called once the position reaches the target; the base version does nothing. */
    virtual void on_arrived();

    /**
     * @brief Check whether the state is still moving towards its target.
     * @return True until the position reaches the target.
     */
    bool is_moving() const
    {
        return !arrived;
    }

    /**
     * @brief Allocate the drawing storage and show the state at a position at full alpha.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @return One on success, or zero when the storage couldn't be allocated.
     */
    s32 init_position(float x, float y);

    /**
     * @brief Set the movement target and reset its completion flags.
     * @param x Target horizontal coordinate.
     * @param y Target vertical coordinate.
     * @param duration Duration in seconds, converted to sixty frames per second.
     */
    void set_move_target(float x, float y, float duration);

    /**
     * @brief Move one frame's distance towards the target, and then call on_arrived once it reaches the target.
     * @return One if the position changed since the last step, otherwise zero.
     */
    bool step();

    /**
     * @brief Rebuild the drawing packet: the 32x32 sprite at the position relative to an origin, after a half-alpha
     *        copy of it 4 pixels down and to the right.
     * @param origin Origin the position is relative to, or null for the screen's.
     * @param depth Z value of the vertices.
     * @param alpha Draw alpha, scaled by the state's own alpha over 128.
     */
    void func_00466E70(const LibVector4* origin, u32 depth, float alpha);
};

/** Partial kind-9 widget with a storage base at offset 0x40. */
class ItemCreationClass175030 : public LibWidget, public LibMovementState
{
public:
    /** @brief Initialize the widget and select kind 9. */
    inline ItemCreationClass175030();

    /** @brief Update the movement state and its refresh flag. */
    virtual void func_00413D20();

    /** @brief Draw the moving widget. */
    virtual void draw();

    virtual ~ItemCreationClass175030();

    /**
     * @brief Put the widget at a position without moving there, and mark it for redraw.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    void snap_to(float x, float y)
    {
        position.x = x;
        position.y = y;
        arrived = 1;
        needs_redraw = 1;
    }
};
#endif

#endif
