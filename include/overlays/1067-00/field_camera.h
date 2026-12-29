#ifndef SO3_OVERLAYS_1067_00_FIELD_CAMERA_H
#define SO3_OVERLAYS_1067_00_FIELD_CAMERA_H

#include "types.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"

class FieldCamera;
struct FieldVec4A;
class LibCamera;
class LibVramCaptureList;
class LibTransform;

/**
 * @brief Queue a switch to a camera of the current scene.
 * @param object Field camera.
 * @param handle Camera to switch to.
 * @param flags FieldAttachFlags; only ATTACH_EASE_ALL uses the duration.
 * @param duration Frames the change takes.
 * @return One when queued, zero when the camera is already active.
 */
s32 queue_camera_switch(void* object, void* handle, u32 flags, float duration);

/**
 * @brief Queue a switch to the current scene's camera with a name.
 * @param camera Field camera.
 * @param name Camera name, up to 16 characters.
 * @param flags FieldAttachFlags.
 * @return Always one.
 */
s32 queue_named_camera_switch(FieldCamera* camera, const char* name, u32 flags);

class FieldVec4B;

/** How FieldCameraMotion places the camera each frame. */
enum FieldCameraMode
{
    CAMERA_MODE_ORBIT = 0,
    CAMERA_MODE_FREE = 1,
    CAMERA_MODE_BEHIND_TARGET = 3
};

/**
 * The field's camera controller (the field context's camera): its own LibCamera and look-at transform, the camera
 * motion and the focus motion it looks at, the scene camera it currently shows and a queued switch to another one.
 */
class FieldCamera : public FieldListObject
{
public:
    static void* operator new(u32 size);

    static void operator delete(void* object);

    FieldCamera();

    /** @brief Destroy the camera and transform, stop the motion, then destroy the members and the list node. */
    virtual ~FieldCamera();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach and delete the child, then detach this object and queue it for release. */
    virtual void release();

    /** @brief Update this registered object. */
    virtual void update();

    /**
     * @brief Fit the camera's screen bounds to the display.
     */
    void fit_screen_bounds();

    /**
     * @brief Set a camera's pixel aspect from the display size.
     * @param camera Camera to update, or null for the controller's own.
     */
    void set_pixel_aspect(LibCamera* camera);

    /**
     * @brief Create the camera's depth-of-field effect if needed, then set its focus acceleration and capture count.
     * @param count Captures to create.
     * @param acceleration Focus acceleration.
     */
    void setup_depth_of_field(u32 count, float acceleration);

    /**
     * @brief Transform a direction by the camera's matrix and reverse it, with negative zeros cleared and w = 1.
     * @param direction Direction to transform.
     * @return The reversed, transformed direction.
     */
    FieldVec4B transform_direction(FieldVec4B direction);

    /**
     * @brief Switch to the camera queued by name: aim along the named camera's view on the first switch, make the new
     * camera current with the queued motion, fit it to the display and copy it to the field's own camera and transform.
     */
    void switch_to_queued_camera();

    /**
     * @brief Reinstall the own camera on the next update and reattach both motions to it.
     */
    void reattach_motion_states();

    /**
     * @brief Report whether another camera is about to take over.
     * @return True while a next camera is set.
     */
    bool is_switching() const
    {
        if (next_camera)
        {
            return true;
        }

        return false;
    }

    /**
     * @brief Reset the camera owner to the default camera: restart both motions, rebind them to the camera, queue a
     *        mode-two callback and drop the depth of field.
     * @param flag Nonzero when the view direction is already set, so the next switch keeps it.
     */
    void reset_to_default(s32 flag);

    u8 unk14[0xC];
    FieldVec4A view_direction;
    FieldCameraMotion motion;
    FieldFollowMotion focus;
    LibVramCaptureList* depth_of_field;
    float focus_distance;
    LibCamera* active_camera;
    LibCamera* camera;
    LibTransform* transform;
    LibCamera* next_camera;
    char next_camera_name[0x11];
    u32 next_flags;
    float next_duration;
    float aperture;
    float aperture_goal;
    float aperture_step;
    float aperture_ticks;
    float near_depth;
    float far_depth;
    char depth_camera_name[0x11];
    char camera_name[0x11];
    s8 mode;
    s8 saved_mode;
    u8 track_focus_distance : 1;
    u8 view_direction_set : 1;
    u8 view_dirty : 1;
#ifdef SO3_FIELD_1070
    u8 unk360_3_7 : 5;
#else
    u8 screen_bounds_locked : 1;
    u8 install_pending : 1;
    u8 unk370_5_7 : 3;
#endif
    u8 unk371[0xF];
};

#endif
