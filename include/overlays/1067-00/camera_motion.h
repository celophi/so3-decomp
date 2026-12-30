#ifndef SO3_OVERLAYS_1067_00_CAMERA_MOTION_H
#define SO3_OVERLAYS_1067_00_CAMERA_MOTION_H

#include "types.h"
#include "overlays/1067-00/transform_motion.h"

#define LISTENER_OFFSET 300.0f
#define PLACED_LISTENER_OFFSET 75.0f
#define LISTENER_RANGE 1000.0f

#define CAMERA_USE_ATTACHED_OFFSET 3.402823466e+38f
#define CAMERA_DEFAULT_HEIGHT -320.0f
#define CAMERA_DEFAULT_DISTANCE 160.0f
#define CAMERA_TURN_TIME 10.0f

#define CAMERA_NEAREST_DISTANCE 200.0f
#define CAMERA_WALL_STEP 10.0f
#define CAMERA_WALL_RAISE 100.0f

#define CAMERA_LEAN_LIMIT 0.07f
#define CAMERA_LEAN_SCALE 10.0f
#define CAMERA_LEAN_TIME 30.0f

#define WIDESCREEN_WIDTH_SCALE 0.8148148f

class FieldCameraMotion;
struct FieldVec4A;
struct FieldVec4B;
class LibCamera;
class LibLookAtTransform;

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
    CAMERA_SWITCH_TURN = 0x80,
    CAMERA_FOCUS_DISTANCE_EASING = 0x100,
    CAMERA_FOG_EASING = 0x200
};

/** Values of FieldCameraMotion::lean_mode: which way the camera rolls while it turns. */
enum FieldCameraLeanModes
{
    CAMERA_LEAN_NONE = 0,
    CAMERA_LEAN_OUT_OF_TURN = 1,
    CAMERA_LEAN_INTO_TURN = 2
};

/**
 * Motion of the field camera: an offset from the focus turned by a yaw, with eased roll, zoom, field of view, near fog
 * and focus distance, a lean while turning and a random sway.
 */
class FieldCameraMotion : public FieldTransformMotion
{
public:
    /** @brief Start with no roll, unit zoom, the default offset behind and above the focus, and no turn or sway. */
    FieldCameraMotion();

    // TODO: I think the compiler wrote this copy originally. Its own copy gives the right code at inline level 2, but that
    // breaks the destructor in field_save.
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
        attached_offset = other.attached_offset;
#ifndef SO3_FIELD_1070
        saved_offset = other.saved_offset;
#endif
        distance_time = other.distance_time;
        distance_rate = other.distance_rate;
        distance_end = other.distance_end;
        unk12C = other.unk12C;
        attached_heading = other.attached_heading;
        rotation = other.rotation;
        saved_rotation = other.saved_rotation;
        turn_start = other.turn_start;
        orientation = other.orientation;
        turn_progress = other.turn_progress;
        turn_duration = other.turn_duration;
        focus_distance = other.focus_distance;
        focus_distance_end = other.focus_distance_end;
        focus_distance_time = other.focus_distance_time;
        focus_distance_rate = other.focus_distance_rate;
        sway_target = other.sway_target;
        sway_velocity = other.sway_velocity;
        sway_amplitude = other.sway_amplitude;
        sway_speed = other.sway_speed;
        sway_timer = other.sway_timer;
        yaw_matrix = other.yaw_matrix;
        // The flag bits after the matrix, all in one byte.
        *reinterpret_cast<u8*>(&yaw_matrix + 1) = *reinterpret_cast<const u8*>(&other.yaw_matrix + 1);
        return *this;
    }

    /** @brief Delete the zoom curve, then destroy the base motion. */
    virtual ~FieldCameraMotion();

    /**
     * @brief Attach a new camera and take over its heading, offset, field of view and focus distance.
     * @param source Camera to attach.
     * @param flags FieldAttachFlags; the camera uses ATTACH_PLACE_CAMERA and ATTACH_EASE_TURN.
     */
    virtual void attach_transform(LibPositionTransform* source, u32 flags);

    /** @brief Step the camera's easing, placement, lean and sway, then pass the result to the attached camera. */
    virtual void update_motion();

    /** @brief Reset the base motion, zoom, fog, sway and motion flags. */
    virtual void reset_motion();

    /**
     * @brief Report whether the motion is busy.
     * @return True while on its track or while the yaw, roll, height or distance is easing.
     */
    virtual bool is_busy() const;

    /**
     * @brief Ease the height of the camera over its focus to a target.
     * @param target Height to reach (up is negative), or CAMERA_USE_ATTACHED_OFFSET for the attached camera's own.
     * @param duration Frames the change takes.
     */
    virtual void set_height_target(float target, float duration);

    /**
     * @brief Ease the ground distance from the camera to its focus to a target.
     * @param target Distance to reach, or CAMERA_USE_ATTACHED_OFFSET for the attached camera's own.
     * @param duration Frames the change takes.
     */
    void set_distance_target(float target, float duration);

    /** @brief Return the zoom, roll, field of view, offset and yaw to the saved view at once. */
    void restore_saved_view();

    /** @brief Save the zoom, roll, field of view, offset and yaw for restore_saved_view. */
    void save_view();

    /**
     * @brief Create the motion's zoom curve unless it already has one.
     * @return One when the motion has the curve, zero when it could not be allocated.
     */
    s32 create_zoom_curve();

    /** @brief Delete the motion's zoom curve and clear its ready flag. */
    void delete_zoom_curve();

    /**
     * @brief Start or stop the random sway of the point the camera looks at.
     * @param amplitude Farthest sway to each side; zero stops the sway.
     * @param speed Units the sway covers in a frame.
     */
    void set_sway(float amplitude, float speed);

    /**
     * @brief Ease the distance the camera focuses at to a target, or set it at once.
     * @param target Distance to reach, or zero for the distance to the point the camera looks at.
     * @param duration Frames the change takes; zero sets the distance at once.
     */
    void set_focus_distance(float target, float duration);

    /**
     * @brief Ease the camera's zoom to a target, or set it at once.
     * @param target Zoom to reach.
     * @param duration Frames the change takes; zero sets the zoom at once.
     */
    void set_zoom_target(float target, float duration);

    /**
     * @brief Turn the camera's roll to a target by the shorter way.
     * @param target Angle to reach.
     * @param duration Frames the turn takes; zero applies it at once.
     */
    void set_roll_target(float target, float duration);

    /**
     * @brief Ease the camera's near fog from its current value to a target.
     * @param target Near fog fraction to reach.
     * @param duration Frames the change takes; zero or less jumps there on the next update.
     */
    void set_fog_target(float target, float duration);

    /**
     * @brief Attach a new camera and ease the view from the old one to its own.
     * @param source Camera to attach.
     * @param duration Frames the change takes.
     */
    void ease_to_camera(LibCamera* source, float duration);

    /**
     * @brief Take the camera's height and ground distance from its look-at target, and work out its heading.
     * @param camera Camera to measure.
     * @return Heading the camera looks along in radians, or zero when it has no target.
     */
    float measure_look_at_target(LibLookAtTransform* camera);

    /**
     * @brief Turn the camera around its focus to a yaw.
     * @param angle New yaw.
     * @param duration Frames the turn takes; zero or less applies it at once.
     */
    void set_yaw(float angle, float duration);

    /**
     * @brief Turn the camera around its focus by an angle.
     * @param angle Angle to add to the yaw.
     * @param duration Frames the turn takes; zero or less applies it at once.
     */
    void turn_yaw(float angle, float duration);

    /**
     * @brief Work out the camera's place behind a followed object and take the yaw from its look-at target.
     * @param target Followed object.
     * @param position Receives the camera's place; unchanged while the object is inactive.
     */
    void move_behind_target(FieldActor* target, FieldVec4B* position);

    /** @brief End any turn and put the focus and the camera in their places at once. */
    void update_placement();

    /**
     * @brief Set the rotation relative to the attached camera's heading.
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
    FieldVec4B attached_offset;
    // The older Field build (1070-00) saves no offset.
#ifndef SO3_FIELD_1070
    FieldVec4B saved_offset;
#endif
    float distance_time;
    float distance_rate;
    float distance_end;
    float unk12C;
    float attached_heading;
    FieldVec4B rotation;
    FieldVec4B saved_rotation;
    FieldVec4C turn_start;
    FieldVec4C orientation;
    float turn_progress;
    float turn_duration;
    float focus_distance;
    float focus_distance_end;
    float focus_distance_time;
    float focus_distance_rate;
    FieldVec4B sway_target;
    FieldVec4B sway_velocity;
    float sway_amplitude;
    float sway_speed;
    float sway_timer;
    LibMatrix44Value yaw_matrix;
    u8 lean_mode : 2;
    u8 script_flag : 1;
    u8 swaying : 1;
    u8 zoom_curve_ready : 1;
};

#endif
