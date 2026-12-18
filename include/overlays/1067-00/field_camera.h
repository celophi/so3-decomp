#ifndef SO3_OVERLAYS_1067_00_FIELD_CAMERA_H
#define SO3_OVERLAYS_1067_00_FIELD_CAMERA_H

#include "types.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"

class FieldCamera;
struct FieldVec4A;
class LibCamera;
class LibClass1745F0;
class LibTransform;

/**
 * @brief Copy a 17-byte operand record and select the resident receiver.
 * @param object Receiver selected by the resident state.
 * @param source Packed operand record to retain.
 * @param flags Flags retained with the record.
 * @return Always one.
 */
s32 func_00225790(void* object, const void* source, u32 flags);

class FieldVec4B;

/** Field context owner with an owned child and an initial position. */
class FieldCamera : public FieldListObject
{
public:
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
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
     * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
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
     * @param flag Value for bit 1 at offset 0x370.
     */
    void reset_to_default(s32 flag);

    u8 unk14[0xC];
    FieldVec4A unk20;
    FieldCameraMotion unk30;
    FieldFollowMotion unk250;
    LibClass1745F0* depth_of_field;
    float unk304;
    LibCamera* unk308;
    LibCamera* camera;
    LibTransform* transform;
    LibCamera* next_camera;
    char next_camera_name[0x11];
    u32 next_flags;
    float next_duration;
    float unk334;
    float unk338;
    float unk33c;
    float unk340;
    float unk344;
    float unk348;
    char unk34c[0x11];
    char camera_name[0x11];
    s8 mode;
    s8 saved_mode;
    u8 unk370_0 : 1;
    u8 unk370_1 : 1;
    u8 unk370_2 : 1;
    u8 unk370_3 : 1;
    u8 unk370_4 : 1;
    u8 unk370_5_7 : 3;
    u8 unk371[0xF];
};

#endif
