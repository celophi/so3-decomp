#ifndef SO3_OVERLAYS_3253_00_ENEMIES_DEMON_IMP_H
#define SO3_OVERLAYS_3253_00_ENEMIES_DEMON_IMP_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle354320Object5;

/** Battle object with vtable D_163660 in main data. */
class BattleDemonImpActor : public BattleEnemyActor
{
public:
    BattleDemonImpActor();

    virtual ~BattleDemonImpActor();

    virtual void update();

    virtual void on_model_created();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void update_skill_1();

    virtual void update_skill_2();

    /**
     * @brief Find a character that is casting an attack spell.
     * @param position Receives the place of the caster, or null.
     * @return One if there is one, otherwise zero.
     */
    s32 find_casting_character(Battle354320Object5* position);

    /**
     * @brief Play a motion. While the enemy runs away the walking motions are replaced by the escape motion.
     * @param motion Motion number.
     * @param blend_frames Frames to blend from the old motion.
     * @param is_looping Nonzero to repeat the motion.
     * @param keeps_time Nonzero to go on at the same point of the motion.
     */
    void set_demon_imp_motion(s32 motion, float blend_frames, bool is_looping, s32 keeps_time);

    s32 variant;
    s32 drained_actors[3];
    s32 drained_count;
    u8 unk2fa4[0xC];
    float unk2fb0;
    float unk2fb4;
    float unk2fb8;
    s32 unk2fbc;
};

#endif
