#ifndef SO3_OVERLAYS_1067_00_SAVE_POINT_H
#define SO3_OVERLAYS_1067_00_SAVE_POINT_H

#include "types.h"
#include "overlays/1067-00/AnimationCharacter.h"

#define SAVE_POINT_ALPHA_AWAY 0.5f

/**
 * Save point: two metal parts and a floating middle that open up while the player is close. While they are, the main
 * menu offers saving.
 */
class FieldSavePoint : public FieldAnimatedActor
{
public:
    /** @brief Start closed and half transparent, with no models found. */
    FieldSavePoint()
    {
        type_flags |= FIELD_TYPE_PROXIMITY_ACTOR;
        pitching_model = 0;
        metal01_model = 0;
        metal00_model = 0;
        bob_phase = 0;
        animation_frame = 0;
        metal_alpha = SAVE_POINT_ALPHA_AWAY;
        metal_spread = 0;
        pitching_offset = 0;
        approach_sound_played = 0;
    }

    static void* operator new(u32 size);

    static void operator delete(void* object);

    virtual ~FieldSavePoint();

    /**
     * @brief Unload the actor and forget the models found in its scene.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /** @brief Open up while the player is close, close again otherwise, and tell the field whether they can save. */
    virtual void update();

    /** @brief Put a save point that just loaded on the ground, or start its motion once that is loaded. */
    void settle();

    /** @brief Look the two metal models up in the scene. */
    void find_metal_models();

    /**
     * @brief Make the metal parts solid and spread them while the player is close, and undo it otherwise.
     * @param near Whether the player is close.
     */
    void step_metal(bool near);

    /**
     * @brief Raise the middle part while the player is close, lower it otherwise, and advance its bobbing.
     * @param near Whether the player is close.
     */
    void step_pitching(bool near);

    /**
     * @brief Play the sound once when the player comes close, and again only after the middle part is back down.
     * @param near Whether the player is close.
     */
    void play_approach_sound(bool near);

    LibColorModel* pitching_model;
    LibColorModel* metal00_model;
    LibColorModel* metal01_model;
    float bob_phase;
    float animation_frame;
    float metal_alpha;
    float pitching_offset;
    float metal_spread;
    u8 approach_sound_played : 1;
};

#endif
