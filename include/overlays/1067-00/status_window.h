#ifndef SO3_OVERLAYS_1067_00_STATUS_WINDOW_H
#define SO3_OVERLAYS_1067_00_STATUS_WINDOW_H

#include "types.h"
#include "overlays/1067-00/selection_widgets.h"

class FieldStatusModelWindow;
struct LibAnimation;
class LibListObject;
class LibScene;
class LibTransform;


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
 * Model preview window: loads a model and up to four animations from one or two resources, builds their scenes and
 * shows them through its own camera orbiting the model.
 */
class FieldStatusModelWindow : public FieldListObject
{
public:
    /** @brief Initialize the window and its owned display object. */
    FieldStatusModelWindow();

    virtual ~FieldStatusModelWindow();

    /**
     * @brief Decode the next block of the window's loaded model resources.
     */
    void decode_next_block();

    /**
     * @brief Build the window's model scenes and animations from the loaded resources.
     * @return One on success, or zero when an object couldn't be created.
     */
    s32 build_scenes();

    /**
     * @brief Allocate an aligned buffer and request a model resource for an idle window.
     * @param key Resident resource key.
     * @return One when the request is accepted, or zero when busy, allocation fails or submission fails.
     */
    s32 request_resource(s32 key);

    /**
     * @brief Allocate aligned buffers and request two model resources for an idle window.
     * @param first_key Resident resource key of the first resource.
     * @param second_key Resident resource key of the second resource.
     * @return One when both requests are accepted, or zero when busy, an allocation fails or a submission fails.
     */
    s32 request_resources(s32 first_key, s32 second_key);

    /**
     * @brief Cancel pending model requests or restore and release an attached preview camera.
     */
    void cancel_request();

    /**
     * @brief Return whether the model window is idle.
     * @return Nonzero when no model is loading, shown or being released.
     */
    s32 is_idle() const;

    /**
     * @brief Orbit the preview camera around the window's model and aim it at an offset point.
     * @param distance Distance from the model centre along the view direction.
     * @param pitch Vertical view angle, inverted before use.
     * @param yaw Horizontal view angle.
     * @param side Sideways offset of the look-at point.
     * @param height Vertical offset of the look-at point, inverted before use.
     */
    void orbit_camera(float distance, float pitch, float yaw, float side, float height);

    /**
     * @brief Replace the model preview camera with a copy of the source camera.
     * @param source Camera supplying the view and projection state.
     */
    void replace_camera(void* source);

    /**
     * @brief Attach the window's preview camera to the resident display manager.
     */
    void attach_display();

    /**
     * @brief Start orbiting the preview camera around the window's model.
     * @param speed Orbit speed in radians per second.
     * @param distance Camera distance from the model.
     * @param pitch Vertical view angle.
     * @param side Sideways offset of the look-at point.
     * @param height Vertical offset of the look-at point.
     */
    void start_orbit(float speed, float distance, float pitch, float side, float height);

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
