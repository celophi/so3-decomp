#ifndef SO3_OVERLAYS_3253_00_ENEMIES_CROCELL_H
#define SO3_OVERLAYS_3253_00_ENEMIES_CROCELL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;

/** Battle object with vtable D_15E040 in main data. */
class BattleCrocellActor : public BattleEnemyActor
{
public:
    BattleCrocellActor();

    virtual ~BattleCrocellActor();

    virtual void on_model_created();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    /**
     * @brief Start a motion in the version for the current stance.
     *
     * Walking switches the stance with each step.
     *
     * @param motion Motion number.
     * @param blend_frames Frames to blend from the last motion.
     * @param is_looping Nonzero to repeat the motion.
     * @param keeps_time Nonzero to keep the time of the last motion.
     */
    void set_crocell_motion(s32 motion, float blend_frames, bool is_looping, s32 keeps_time);

    /**
     * @brief Breathe with one of the crocell's breaths during a skill.
     * @param breath_index Row of the breath tables: files, voice and sequencer.
     */
    void update_crocell_breath(s32 breath_index);

    s32 variant;
    s32 stance;
    s32 last_motion;
    s32 unk2f9c;
    BattleBreathObject* breath;
    s32 left_step_node;
    s32 right_step_node;
    u8 unk2fac[0x4];
};

#endif
