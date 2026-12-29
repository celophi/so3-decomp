#ifndef SO3_OVERLAYS_1067_00_CAMERA_MOTION_H
#define SO3_OVERLAYS_1067_00_CAMERA_MOTION_H

#include "types.h"
#include "overlays/1067-00/transform_motion.h"

#define LISTENER_OFFSET 300.0f
#define PLACED_LISTENER_OFFSET 75.0f
#define LISTENER_RANGE 1000.0f

class FieldCameraMotion;
struct FieldVec4A;
struct FieldVec4B;
class LibCamera;
class LibLookAtTransform;

/**
 * @brief Start the camera motion's screen offset, or with a zero x stop it and clear the offsets and velocities.
 * @param motion Camera motion to update.
 * @param x Horizontal offset; zero stops the offset.
 * @param y Vertical offset.
 */
void start_screen_offset(FieldCameraMotion* motion, float x, float y);

class FieldActor;

/**
 * Flags of a FieldTransformMotion: which of its values are easing toward a target, and whether the focus follows its
 * object.
 */
enum FieldCameraMotionFlags
{
    CAMERA_TURN_EASING = 0x1,
    CAMERA_ROLL_EASING = 0x2,
    CAMERA_HEIGHT_EASING = 0x4,
    CAMERA_DISTANCE_EASING = 0x8,
    CAMERA_FOLLOWING_TARGET = 0x10,
    CAMERA_ZOOM_EASING = 0x20,
    CAMERA_FOV_EASING = 0x40,
    CAMERA_AIM_TURN = 0x80,
    CAMERA_RANGE_EASING = 0x100,
    CAMERA_FOG_EASING = 0x200
};

/**
 * Motion of the field camera, vtable D_1514D0 in main data: an offset from the focus turned by a yaw, with eased
 * roll, zoom, field of view, near fog and range, a lean after turns and a random sway.
 */
class FieldCameraMotion : public FieldTransformMotion
{
public:
    /** @brief Start with no roll, unit zoom, the default offset behind and above the focus, and no turn or sway. */
    FieldCameraMotion();

    /**
     * @brief Copy the motion state.
     * @param other Motion to copy.
     * @return This motion.
     */
    FieldCameraMotion& operator=(const FieldCameraMotion& other)
    {
        FieldTransformMotion::operator=(other);
        zoom_curve = other.zoom_curve;
        roll = other.roll;
        roll_goal = other.roll_goal;
        saved_roll = other.saved_roll;
        roll_time = other.roll_time;
        unkA4 = other.unkA4;
        roll_rate = other.roll_rate;
        roll_end = other.roll_end;
        zoom = other.zoom;
        zoom_goal = other.zoom_goal;
        saved_zoom = other.saved_zoom;
        zoom_time = other.zoom_time;
        zoom_rate = other.zoom_rate;
        zoom_end = other.zoom_end;
        fov = other.fov;
        fov_goal = other.fov_goal;
        saved_fov = other.saved_fov;
        fov_time = other.fov_time;
        fov_rate = other.fov_rate;
        fov_end = other.fov_end;
        near_fog = other.near_fog;
        near_fog_end = other.near_fog_end;
        near_fog_time = other.near_fog_time;
        near_fog_rate = other.near_fog_rate;
        offset = other.offset;
        reinterpret_cast<FieldVec4B&>(follow_offset) = reinterpret_cast<const FieldVec4B&>(other.follow_offset);
#ifndef SO3_FIELD_1070
        saved_offset = other.saved_offset;
#endif
        distance_time = other.distance_time;
        distance_rate = other.distance_rate;
        distance_end = other.distance_end;
        unk12C = other.unk12C;
        heading = other.heading;
        reinterpret_cast<FieldVec4B&>(rotation) = reinterpret_cast<const FieldVec4B&>(other.rotation);
        reinterpret_cast<FieldVec4B&>(saved_rotation) = reinterpret_cast<const FieldVec4B&>(other.saved_rotation);
        reinterpret_cast<FieldVec4C&>(turn_start) = reinterpret_cast<const FieldVec4C&>(other.turn_start);
        reinterpret_cast<FieldVec4C&>(orientation) = reinterpret_cast<const FieldVec4C&>(other.orientation);
        turn_progress = other.turn_progress;
        turn_duration = other.turn_duration;
        range = other.range;
        range_target = other.range_target;
        range_time = other.range_time;
        range_rate = other.range_rate;
        reinterpret_cast<FieldVec4B&>(sway_target) = reinterpret_cast<const FieldVec4B&>(other.sway_target);
        reinterpret_cast<FieldVec4B&>(sway_velocity) = reinterpret_cast<const FieldVec4B&>(other.sway_velocity);
        sway_amplitude = other.sway_amplitude;
        sway_speed = other.sway_speed;
        sway_timer = other.sway_timer;
        yaw_matrix = other.yaw_matrix;
#ifdef SO3_FIELD_1070
        reinterpret_cast<u8*>(this)[0x200] = reinterpret_cast<const u8*>(&other)[0x200];
#else
        reinterpret_cast<u8*>(this)[0x210] = reinterpret_cast<const u8*>(&other)[0x210];
#endif
        return *this;
    }

    /** @brief Delete the zoom curve, then destroy the base motion. */
    virtual ~FieldCameraMotion();

    /**
     * @brief Attach a new camera, then refresh the turn, offset, field of view, range and sound listener.
     * @param source Camera to move.
     * @param flags FieldAttachFlags; the camera uses ATTACH_PLACE_CAMERA and ATTACH_EASE_TURN.
     */
    virtual void attach_transform(LibPositionTransform* source, u32 flags);

    /** @brief Update the camera motion. */
    virtual void update_motion();

    /** @brief Reset the base motion, then the scale, the turn state and the motion flags. */
    virtual void reset_motion();

    /**
     * @brief Report whether the motion is busy.
     * @return True while on its track or while the yaw, roll, height or distance is easing.
     */
    virtual bool is_busy() const;

    /**
     * @brief Ease the camera offset's height to a target over a duration.
     * @param target Height to reach, or FLT_MAX for the followed height.
     * @param duration Time the change takes.
     */
    virtual void set_height_target(float target, float duration);

    /**
     * @brief Ease the camera offset's ground distance to a target over a duration.
     * @param target Distance to reach, or FLT_MAX for the followed camera's distance.
     * @param duration Time the change takes.
     */
    void set_distance_target(float target, float duration);

    /**
     * @brief Restore the saved scale, view offsets, field of view and offset, clear the motion flags, turn back to the
     * saved yaw and place the camera at the field camera's position plus its rotated offset.
     */
    void restore_saved_view();

    /** @brief Save the scale, view offsets, field of view, offset and yaw for restore_saved_view. */
    void save_view();

    /**
     * @brief Create the motion's zoom curve unless it already has one.
     * @return One when the motion has the curve, zero when it could not be allocated.
     */
    s32 create_zoom_curve();

    /** @brief Delete the motion's zoom curve and clear its ready flag. */
    void delete_zoom_curve();

    /**
     * @brief Ease the camera's range to a target, or set it at once.
     * @param target Range to reach, or zero for the camera's distance to the field camera's centre.
     * @param duration Time the change takes; zero sets the range at once.
     */
    void set_range_target(float target, float duration);

    /**
     * @brief Ease the camera's zoom to a target over a duration, or set it at once.
     * @param target Zoom to reach.
     * @param duration Time the change takes; zero sets the zoom at once.
     */
    void set_zoom_target(float target, float duration);

    /**
     * @brief Turn the camera's roll towards a target by the shorter way: at once with no duration, otherwise over it.
     * @param target Angle to reach.
     * @param duration Time the turn takes; zero applies it at once.
     */
    void set_roll_target(float target, float duration);

    /**
     * @brief Ease the camera's near fog from its current value to a target.
     * @param target Near fog fraction to reach.
     * @param duration Time the change takes; zero or less jumps there on the next update.
     */
    void set_fog_target(float target, float duration);

    /**
     * @brief Attach a new camera, then ease the height, distance, field of view and turn from the old values to its own.
     * @param source Camera to move.
     * @param duration Time the changes take.
     */
    void ease_to_camera(LibCamera* source, float duration);

    /**
     * @brief Measure the camera's look-at target: store the height and ground distance from the camera, and return the
     * heading of the target around the camera.
     * @param camera Camera transform.
     * @return Heading in radians, or zero when the camera has no target.
     */
    float measure_look_at_target(LibLookAtTransform* camera);

    /**
     * @brief Set the camera motion's yaw, wrapped to [0, 2pi): over a duration, or at once by rebuilding the matrix and
     * placing the camera at the focus plus its rotated offset.
     * @param angle New yaw.
     * @param duration Time the turn takes; zero or less applies it at once.
     */
    void set_yaw(float angle, float duration);

    /**
     * @brief Turn the camera motion's yaw by an angle, wrapped to [0, 2pi): over a duration, or at once by rebuilding
     * the matrix and placing the camera at the focus plus its rotated offset.
     * @param angle Angle to add to the yaw.
     * @param duration Frames the turn takes; zero or less applies it at once.
     */
    void turn_yaw(float angle, float duration);

    /**
     * @brief Move the camera behind a followed object: read its position, add the camera offset rotated by its
     *        orientation, then turn toward the camera source and rebuild the yaw quaternion and matrix.
     * @param target Followed object.
     * @param position Receives the camera position.
     */
    void move_behind_target(FieldActor* target, FieldVec4B* position);

    /**
     * @brief Rebuild the yaw quaternion and matrix from the stored yaw, then place the object at the camera origin plus its rotated offset.
     */
    void update_placement();

    /**
     * @brief Store a rotation, turn its yaw by the turn rate wrapped to one revolution, and rebuild the yaw quaternion.
     * @param rotation Rotation to store; its y component is the yaw.
     */
    void set_rotation(FieldVec4A rotation);

    class FieldEasedValue* zoom_curve;
    float roll;
    float roll_goal;
    float saved_roll;
    float roll_time;
    float unkA4;
    float roll_rate;
    float roll_end;
    float zoom;
    float zoom_goal;
    float saved_zoom;
    float zoom_time;
    float zoom_rate;
    float zoom_end;
    float fov;
    float fov_goal;
    float saved_fov;
    float fov_time;
    float fov_rate;
    float fov_end;
    float near_fog;
    float near_fog_end;
    float near_fog_time;
    float near_fog_rate;
    FieldVec4B offset;
    FieldVec4A follow_offset;
    // The older Field build (1070-00) saves no offset.
#ifndef SO3_FIELD_1070
    FieldVec4B saved_offset;
#endif
    float distance_time;
    float distance_rate;
    float distance_end;
    float unk12C;
    float heading;
    u8 unk134[0xC];
    FieldVec4A rotation;
    FieldVec4A saved_rotation;
    FieldVec4A turn_start;
    FieldVec4A orientation;
    float turn_progress;
    float turn_duration;
    float range;
    float range_target;
    float range_time;
    float range_rate;
    u8 unk198[8];
    FieldVec4A sway_target;
    FieldVec4A sway_velocity;
    float sway_amplitude;
    float sway_speed;
    float sway_timer;
    u8 unk1CC[4];
    LibMatrix44Value yaw_matrix;
    u8 lean_mode : 2;
    u8 script_flag : 1;
    u8 swaying : 1;
    u8 zoom_curve_ready : 1;
    u8 unk210_5_7 : 3;
};

#endif
