#ifndef SO3_OVERLAYS_1067_00_LIGHT_ACTOR_H
#define SO3_OVERLAYS_1067_00_LIGHT_ACTOR_H

#include "types.h"
#include "overlays/1067-00/model_actor.h"
#include "overlays/lib/light.h"

class FieldObject;
class LibTransform;

/** Parts of a light restore_initial_light puts back. */
enum FieldLightParts
{
    LIGHT_PART_POSITION = 0x1,
    LIGHT_PART_ROTATION = 0x2,
    LIGHT_PART_INTENSITY = 0x4,
    LIGHT_PART_COLOR = 0x8
};

/** Placement, colour and intensity a light had when its actor first took it over. */
struct FieldLightState
{
    FieldVec4A position;
    FieldVec4A rotation;
    FieldVec4A color;
    float intensity;
};

/** Actor that drives a light, either one of the map's or one a script created: it moves, colours, fades and aims it. */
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

    /** @brief Start with no light, nothing to aim at and no fade. */
    FieldLightActor()
    {
        type_flags |= FIELD_TYPE_LIGHT_ACTOR;
        intensity_time = 0.0f;
        aim_object = 0;
        saved_look_at_target = 0;
        aim_target = 0;
        owned_light = 0;
        aim_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        initial_saved = 0;
        light_detached = 0;
    }

    virtual ~FieldLightActor();

    /** @brief Stop aiming, then destroy the light if the actor owns it. */
    virtual void release();

    /** @brief Update the actor, keep the light aimed at its object and step the intensity fade. */
    virtual void update();

    /**
     * @brief Let go of the light and stop aiming it until the reload.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Take the light over again after an unload, and aim it again if it was aimed.
     * @return False when the actor isn't ready to reload yet.
     */
    virtual bool reload();

    /**
     * @brief Give the light the actor's colour.
     * @param mode Unused; a light has no blend mode.
     */
    virtual void apply_blend_mode(s32 mode);

    /** @brief Give the light the actor's intensity, then move it. */
    virtual void apply_motion();

    /**
     * @brief Take over a light, remembering its first state the first time.
     * @param target Light to drive.
     */
    virtual void bind_transform(LibTransform* target);

    /**
     * @brief Set the intensity at once, or fade to it.
     * @param target Intensity to reach.
     * @param duration Fade duration in ticks; zero sets it at once.
     */
    void set_intensity(float target, float duration);

    /**
     * @brief Put parts of the light back to their first values.
     * @param parts FieldLightParts to restore.
     */
    void restore_initial_light(u8 parts);

#ifdef SO3_FIELD_1070
    /**
     * @brief Aim the light at an object, or stop aiming it.
     * @param object Object to aim at, or null to stop.
     * @param offset Offset from the object.
     */
    void aim_at(FieldObject* object, const FieldVec4A& offset);
#else
    /**
     * @brief Aim the light at an object, or stop aiming it.
     * @param object Object to aim at, or null to stop.
     * @param offset Offset from the object.
     * @return False when there is no light to aim yet.
     */
    bool aim_at(FieldObject* object, const FieldVec4A& offset);
#endif

    /**
     * @brief Get the bound node as the light it is.
     * @return The light, or null while none is bound.
     */
    LibLight* bound_light() const
    {
        return static_cast<LibLight*>(bound_node);
    }

    /**
     * @brief Take over a light and destroy it together with the actor.
     * @param light Light to own.
     */
    void own_light(LibLight* light)
    {
        owned_light = light;
        bind_transform(light);
    }

    /** @brief Give the light back its own look-at target and destroy the actor's. */
    inline void stop_aiming();

#ifdef SO3_FIELD_1070
    /** @brief Give the light a look-at target of the actor's own, saving the one it had. */
    inline void start_aiming();
#else
    /**
     * @brief Give the light a look-at target of the actor's own, saving the one it had.
     * @return False when there is no light yet.
     */
    inline bool start_aiming();
#endif

    /** @brief Remember the light's placement, colour and intensity. */
    inline void save_initial_state();

    float intensity;
    float intensity_step;
    float intensity_time;
    float intensity_target;
    u8 initial_saved : 1;
    u8 light_detached : 1;
    FieldLightState initial;
    LibLight* owned_light;
    FieldObject* aim_object;
    FieldVec4A aim_offset;
    LibTransform* saved_look_at_target;
    LibTransform* aim_target;
};

#endif
