#ifndef SO3_OVERLAYS_3454_00_ENEMIES_THIEVING_SCUMBAG_H
#define SO3_OVERLAYS_3454_00_ENEMIES_THIEVING_SCUMBAG_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle35DB90Object2;

/** Battle object with vtable D_16A4D0 in main data. */
class BattleThievingScumbagActor : public BattleEnemyActor
{
public:
    BattleThievingScumbagActor();

    virtual ~BattleThievingScumbagActor();

    virtual void update();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void update_skill_3();

    /**
     * @brief Play a motion. Running away and one character id have motions of their own.
     * @param motion Motion number.
     * @param is_looping Nonzero to repeat the motion.
     * @param keeps_time Nonzero to go on at the same point of the motion.
     * @param blend_frames Frames to blend from the old motion.
     */
    void set_thieving_scumbag_motion(s32 motion, bool is_looping, s32 keeps_time, float blend_frames);

    float pose_time;
    u8 unk2f94[0xC];
};

/**
 * @brief Return whether a character is casting an attack spell.
 * @param self Enemy that asks.
 * @return One if there is one, otherwise zero.
 */
s32 is_character_casting(Battle35DB90Object2* self);

#endif
