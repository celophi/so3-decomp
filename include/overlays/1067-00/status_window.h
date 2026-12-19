#ifndef SO3_OVERLAYS_1067_00_STATUS_WINDOW_H
#define SO3_OVERLAYS_1067_00_STATUS_WINDOW_H

#include "types.h"
#include "overlays/1067-00/selection_widgets.h"

class FieldStatusModelWindow;
struct LibAnimation;
class LibListObject;
class LibScene;
class LibTransform;

typedef FieldStatusModelWindow FieldStatus14;

/** FieldStatusModelWindow::status: the steps from requesting the model resources to releasing the model. */
enum FieldModelWindowStatus
{
    MODEL_WINDOW_IDLE = 0,
    MODEL_WINDOW_LOADING = 1,
    MODEL_WINDOW_DECODING = 2,
    MODEL_WINDOW_BUILDING = 3,
    MODEL_WINDOW_READY = 4,
    MODEL_WINDOW_RELEASING = 5,
    MODEL_WINDOW_RELEASED = 6,
    MODEL_WINDOW_FAILED = 7,
    MODEL_WINDOW_CANCELLING = 8
};

/**
 * @brief Orbit the preview camera around the window's model and aim it at an offset point.
 * @param object Model window containing the camera and its look-at transform.
 * @param distance Distance from the model centre along the view direction.
 * @param pitch Vertical view angle, inverted before use.
 * @param yaw Horizontal view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point, inverted before use.
 */
void orbit_model_camera(FieldStatus14* object, float distance, float pitch, float yaw, float side, float height);

/**
 * @brief Build the window's model scenes and animations from the loaded resources.
 * @param object Model window whose resources finished loading.
 * @return One on success, or zero when an object couldn't be created.
 */
s32 build_model_scenes(FieldStatus14* object);

/**
 * @brief Decode the next block of the window's loaded model resources.
 * @param object Model window whose resources are being decoded.
 */
void decode_next_block(FieldStatus14* object);

/**
 * Model preview window: loads a model and up to four animations from one or two resources, builds their scenes and
 * shows them through its own camera orbiting the model.
 */
class FieldStatusModelWindow : public FieldListObject
{
public:
    /** @brief Initialize the window and its owned display object. */
    FieldStatusModelWindow();

    virtual ~FieldStatusModelWindow();

    /** @brief Release the window resources. */
    virtual void release();

    /** @brief Update the window state. */
    virtual void update();

    /**
     * @brief Advance the window's model animation; at the end of a loop switch to a random animation set.
     */
    void advance_animation();

    /**
     * @brief Switch the window's model to one of its two animation sets.
     * @param index Animation set, zero or one.
     * @param blend Blend duration from the previous set, or zero to restart without blending.
     * @return Starting frame after the switch, or zero when nothing changed.
     */
    float switch_animation_set(s32 index, float blend);

    /**
     * @brief Release the window's animations, resource buffers, model objects and allocations.
     */
    void release_model();

    s16 status;
    u8 decode_stage;
    u8 decode_block;
    u8 unk18[4];
    u32 first_buffer_address;
    u32 second_buffer_address;
    u8* scene_data;
    u8* linked_scene_data;
    u8* animation_data[4];
    LibScene* scene;
    LibScene* linked_scene;
    LibAnimation* animations[4];
    LibTransformOwner* root_transform;
    u8 second_animations;
    s8 scene_count;
    s8 animation_count;
    u8 animating;
    u8 orbiting;
    u8 display_attached;
    u8 unk5e[2];
    float rotation;
    float orbit[5];
    float animation_length;
    u8 unk7c[4];
    LibVector4 model_position;
    LibVector4 model_orientation;
    LibListObject* display;
    LibListObject* previous_display;
    u8 unka8[8];
    LibTransform look_at_target;
    u8 animation_set;
    u8 unk2c1[3];
    float animation_frame;
    u8 unk2c8[8];
};

/** Model request keys at offsets 18 and 1A and raw buffer addresses at 1C and 20. */
struct FieldModelRequests
{
    u8 pad00[0x18];
    s16 first_key;
    s16 second_key;
    u32 first_buffer_address;
    u32 second_buffer_address;
};

#endif
