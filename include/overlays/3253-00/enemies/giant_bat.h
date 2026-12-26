#ifndef SO3_OVERLAYS_3253_00_ENEMIES_GIANT_BAT_H
#define SO3_OVERLAYS_3253_00_ENEMIES_GIANT_BAT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

struct Battle340FF0Object5;
struct Battle340FF0Object6;
class FieldVec4A;
struct Battle340FF0Object8;
struct Battle3414C0Object4;

/** Battle object with vtable D_161280 in main data. */
class BattleGiantBatActor : public BattleEnemyActor
{
public:
    BattleGiantBatActor();

    virtual ~BattleGiantBatActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 new_state, u8 previous_state);

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_special_attack_1();

    /**
     * @brief Start a motion. The idle motion is sometimes replaced with a variation.
     * @param motion Motion number.
     * @param blend_frames Frames to blend from the last motion.
     * @param is_looping Nonzero to repeat the motion.
     * @param keeps_time Nonzero to keep the time of the last motion.
     */
    void set_giant_bat_motion(s32 motion, float blend_frames, bool is_looping, s32 keeps_time);

    /**
     * @brief Turn an actor to an angle.
     * @param angle Angle to face.
     * @param ticks Time to turn, 0 to turn at once.
     */
    void turn_actor_to_angle(float angle, float ticks);

    /**
     * @brief Dive at the target.
     * @param settings Times and height of the dive.
     * @param faces_away Nonzero to dive with the back to the target.
     * TODO: My guess is that faces_away turns the bat around.
     */
    void update_giant_bat_dive(Battle3414C0Object4* settings, s32 faces_away);

    s32 variant;
    float wave_interval;
    u8 unk2f98[0x8];
    FieldVec4A dive_movement;
};

/** Battle object with vtable D_1611F0 in main data. */
class BattleSoundWave : public BattleGeneralFlightModel
{
public:
    BattleSoundWave()
    {
        pulse_time = 0.0f;
        pulse_timer = 0.0f;
    }

    virtual ~BattleSoundWave();

    virtual void update();

    float pulse_time;
    float pulse_timer;
    u8 unk2d8[0x8];
    FieldVec4A start_scale;
    FieldVec4A end_scale;
};

/**
 * @brief Send out a sound wave.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape.
 * @param position Start of the wave.
 * @param direction Direction of the wave.
 * @param duration Life time in ticks.
 */
void shoot_giant_bat_sound_wave(Battle340FF0Object5* self, Battle340FF0Object6* files, FieldVec4A* position, Battle340FF0Object8* direction,
                                float duration);

#endif
