#ifndef SO3_OVERLAYS_3253_00_SKILLS_FROZEN_DAGGER_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_FROZEN_DAGGER_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class LibLight;
struct Battle2B8D30Object;

/** Battle object with vtable D_15B3B0 in main data. */
class BattleFrozenDagger : public BattleEffect
{
public:
    BattleFrozenDagger()
    {
        state = 0;
        light = 0;
        float_angle = battle_random_below(6.2831855f);
        speed = 20.0f;
        steer_time = 0;
        is_steering = 1;
        has_burst = 0;
        is_canceled = 0;
        has_quiet_burst = 0;
    }

    virtual ~BattleFrozenDagger();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /** @brief Cancel the dagger. One that is already flying fades away, one that still waits bursts. */
    void fade_out_frozen_dagger();

    /**
     * @brief Load the dagger and place it at its first floating height.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_frozen_dagger(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    FieldVec4A launch_position;
    FieldVec4A target_position;
    void* mist_particles;
    void* trail_particles;
    LibLight* light;
    float launch_time;
    float speed;
    float base_height;
    float float_angle;
    u8 steer_time;
    u8 is_steering;
    u8 has_burst;
    u8 is_canceled;
    u8 has_quiet_burst;
    u8 unk4a1[0xF];
};

/**
 * @brief Create an empty group of daggers.
 * @param self Group to set up.
 * @return The group.
 */
void* func_002BFCD0(Battle2B8D30Object* self);

#endif
