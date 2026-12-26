#ifndef SO3_OVERLAYS_3454_00_ENEMIES_BIG_FOOT_H
#define SO3_OVERLAYS_3454_00_ENEMIES_BIG_FOOT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle358D20Object;
class BattleBreathObject;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_169F20 in main data. */
class BattleBigFootActor : public BattleEnemyActor
{
public:
    BattleBigFootActor();

    virtual ~BattleBigFootActor();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_special_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_skill_5();

    /**
     * @brief Play a motion. Below 30 percent HP the standing motion is replaced by a tired one.
     * @param motion Motion number.
     * @param blend_frames Frames to blend from the old motion.
     * @param is_looping Nonzero to repeat the motion.
     * @param keeps_time Nonzero to go on at the same point of the motion.
     */
    void set_big_foot_motion(s32 motion, float blend_frames, bool is_looping, s32 keeps_time);

    BattleObjectRef<BattleEffect> effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleBreathObject* breath;
    s32 sounds[2];
    u8 can_chain_skill;
    u8 unk2fbd[0x3];
};

/** Battle object with vtable D_169EB0 in main data. */
class BattleBigFootAttack : public BattleGeneralAttack
{
public:
    BattleBigFootAttack()
    {
        scroll_time = 0;
    }

    virtual ~BattleBigFootAttack();

    virtual void update();

    virtual void on_model_created();

    Battle358D20Object* scrolling_part;
    s32 spinning_node;
    float scroll_time;
    u8 unk60c[0x4];
};

#endif
