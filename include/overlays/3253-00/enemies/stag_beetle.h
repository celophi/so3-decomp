#ifndef SO3_OVERLAYS_3253_00_ENEMIES_STAG_BEETLE_H
#define SO3_OVERLAYS_3253_00_ENEMIES_STAG_BEETLE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;

/** Battle object with vtable D_161F50 in main data. */
class BattleStagBeetleActor : public BattleEnemyActor
{
public:
    BattleStagBeetleActor();

    virtual ~BattleStagBeetleActor();

    virtual void update();

    virtual void on_model_created();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void begin_attack();

    virtual void begin_skill(s32 value0);

    virtual void begin_special_attack();

    virtual void start_random_attack();

    virtual void start_skill(s32 value0, s32 value1);

    virtual void start_special_in_reach();

    /**
     * @brief Play a motion. In the air the defeated motion is replaced by the falling one.
     * @param motion Motion number.
     * @param blend_frames Frames to blend from the old motion.
     * @param is_looping Nonzero to repeat the motion.
     * @param keeps_time Nonzero to go on at the same point of the motion.
     */
    void set_stag_beetle_motion(s32 motion, float blend_frames, bool is_looping, s32 keeps_time);

    /**
     * @brief Start the special attack when a character is in reach, but only on the ground.
     * @return Whether it was started.
     */
    s32 start_stag_beetle_special_in_reach();

    s32 variant;
    float move_progress;
    float move_duration;
    u8 unk2f9c[0x4];
    FieldVec4A start_position;
    FieldVec4A move_start;
    FieldVec4A move_end;
    BattleObjectRef<BattleEffect> grab_effect;
    void* held_actor;
    u8 must_face_target;
    u8 wants_flight_change;
    u8 unk2fe6[0x2];
    float flight_change_delay;
    float vertical_speed;
};

#endif
