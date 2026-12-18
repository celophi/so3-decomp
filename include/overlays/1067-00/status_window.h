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

/**
 * @brief Orbit the preview camera around the window's model and aim it at an offset point.
 * @param object Model window containing the camera and its look-at transform.
 * @param distance Distance from the model centre along the view direction.
 * @param pitch Vertical view angle, inverted before use.
 * @param yaw Horizontal view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point, inverted before use.
 */
void func_002FD2E0(FieldStatus14* object, float distance, float pitch, float yaw, float side, float height);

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

/** Status window with an owned transform/display object. */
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
    u8 unk16;
    u8 unk17;
    u8 unk18[4];
    u32 unk1c;
    u32 unk20;
    u8* unk24;
    u8* unk28;
    u8* unk2c[4];
    LibScene* unk3c;
    LibScene* unk40;
    LibAnimation* unk44[4];
    LibTransformOwner* unk54;
    u8 unk58;
    s8 unk59;
    s8 unk5a;
    u8 unk5b;
    u8 unk5c;
    u8 display_attached;
    u8 unk5e[2];
    float rotation;
    float values[5];
    float unk78;
    u8 unk7c[4];
    LibVector4 unk80;
    LibVector4 unk90;
    LibListObject* display;
    LibListObject* previous_display;
    u8 unka8[8];
    LibTransform member;
    u8 unk2c0;
    u8 unk2c1[3];
    float unk2c4;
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
