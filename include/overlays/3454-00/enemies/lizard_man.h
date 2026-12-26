#ifndef SO3_OVERLAYS_3454_00_ENEMIES_LIZARD_MAN_H
#define SO3_OVERLAYS_3454_00_ENEMIES_LIZARD_MAN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;

/** Battle object with vtable D_169820 in main data. */
class BattleLizardManActor : public BattleEnemyActor
{
public:
    BattleLizardManActor();

    virtual ~BattleLizardManActor();

    virtual void update();

    virtual void on_model_created();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_special_attack_1();

    /**
     * @brief Play a motion. The standing motion is replaced by an idle gesture in 30 percent of the cases, never twice in a row.
     * @param motion Motion number.
     * @param is_looping Nonzero to repeat the motion.
     * @param keeps_time Nonzero to go on at the same point of the motion.
     * @param blend_frames Frames to blend from the old motion.
     */
    void set_lizard_man_motion(s32 motion, bool is_looping, s32 keeps_time, float blend_frames);

    s32 variant;
    BattleBreathObject* breath;
    u8 is_gesturing;
    u8 unk2f99[0x7];
};

#endif
