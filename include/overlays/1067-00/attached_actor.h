#ifndef SO3_OVERLAYS_1067_00_ATTACHED_ACTOR_H
#define SO3_OVERLAYS_1067_00_ATTACHED_ACTOR_H

#include "types.h"
#include "overlays/1067-00/model_actor.h"

class FieldLightActor;
struct FieldVec4A;
struct FieldVec4B;
class LibTransform;

/** Parts of a light actor restore_initial_light puts back. */
enum FieldLightParts
{
    LIGHT_PART_POSITION = 0x1,
    LIGHT_PART_ROTATION = 0x2,
    LIGHT_PART_INTENSITY = 0x4,
    LIGHT_PART_COLOR = 0x8
};

/**
 * Actor that drives a light: a light created by the script or a named light of the map's scene. It can make the
 * light look at another object and fade the light's intensity (the w of its colour) over time.
 */
class FieldLightActor : public FieldProxyActor
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Set the actor type and start with no light, no followed object and no intensity fade. */
    FieldLightActor()
    {
        type_flags |= FIELD_TYPE_LIGHT_ACTOR;
        intensity_time = 0.0f;
        followed_object = 0;
        saved_look_at_target = 0;
        follow_transform = 0;
        light = 0;
        follow_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        initial_pose_saved = 0;
        light_detached = 0;
    }

    virtual ~FieldLightActor();

    /** @brief Release through the base, give the light back its look-at target, then destroy the follow transform and the light. */
    virtual void release();

    /** @brief Run the base update, keep the follow transform on the followed object and step the intensity fade. */
    virtual void update();

    /**
     * @brief Run the base handler, detach the light, release the follow transform and flag the light for reattaching.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Reattach the light when flagged, run the base handler, then follow the followed object again.
     * @return Zero when the base handler fails, otherwise one.
     */
    virtual s32 reload();

    /**
     * @brief Copy the actor's colour to the light.
     * @param mode Unused.
     */
    virtual void apply_blend_mode(s32 mode);

    /** @brief Copy the intensity to the light's colour, then run the base handler. */
    virtual void apply_motion();

    /**
     * @brief Bind a light through the base, save its first position, rotation and colour, then take its colour.
     * @param target Light to drive.
     */
    virtual void bind_transform(LibTransform* target);

    /**
     * @brief Set the light's intensity at once, or fade it there over a duration.
     * @param target Intensity to reach.
     * @param duration Fade duration in ticks; zero sets it at once.
     */
    void set_intensity(float target, float duration);

    /**
     * @brief Restore the light actor's first position, rotation, intensity or colour.
     * @param mask FieldLightParts to restore.
     */
    void restore_initial_light(u8 mask);

    float intensity;
    float intensity_step;
    float intensity_time;
    float intensity_target;
    u8 initial_pose_saved : 1;
    u8 light_detached : 1;
    u8 unk350_2_7 : 6;
    u8 unk351[0xF];
    FieldVec4A initial_position;
    FieldVec4A initial_rotation;
    float initial_red;
    float initial_green;
    float initial_blue;
    u8 unk38c[4];
    float initial_intensity;
    u8 unk394[0xC];
    LibTransform* light;
    FieldObject* followed_object;
    u8 unk3a8[8];
    FieldVec4A follow_offset;
    LibTransform* saved_look_at_target;
    LibTransform* follow_transform;
};

#endif
