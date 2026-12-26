#ifndef SO3_OVERLAYS_3454_00_ENEMIES_BOGLE_H
#define SO3_OVERLAYS_3454_00_ENEMIES_BOGLE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;

/** Battle object with vtable D_167530 in main data. */
class BattleBogleActor : public BattleEnemyActor
{
public:
    BattleBogleActor();

    virtual ~BattleBogleActor();

    virtual void update();

    virtual void on_model_created();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    /**
     * @brief Start a motion. The idle motion is sometimes replaced with a variation.
     * @param motion Motion number.
     * @param blend_frames Frames to blend from the last motion.
     * @param is_looping Nonzero to repeat the motion.
     * @param keeps_time Nonzero to keep the time of the last motion.
     */
    void set_bogle_motion(s32 motion, bool blend_frames, s32 is_looping, float keeps_time);

    u8 can_fight;
    u8 unk2f91[0x3];
    s32 kind;
    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 is_idle_variation;
    u8 unk2fad[0x3];
};

#endif
