#ifndef SO3_OVERLAYS_3454_00_ENEMIES_POLYHEDRON_H
#define SO3_OVERLAYS_3454_00_ENEMIES_POLYHEDRON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;
class BattlePolyhedronActor;
struct Battle34BA30Object6;

/** Battle object with vtable D_168290 in main data. */
class BattlePolyhedronActor : public BattleEnemyActor
{
public:
    BattlePolyhedronActor();

    virtual ~BattlePolyhedronActor();

    virtual void on_model_created();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    /**
     * @brief Turn the polyhedron to its target between two moments of the motion, then finish the skill like a normal action.
     * TODO: My guess is that this is a charge at the target.
     */
    void func_0034BCD0();

    /**
     * @brief Play a motion. The second kind of polyhedron replaces most motions by the standing one.
     * @param motion Motion number.
     * @param is_looping Nonzero to repeat the motion.
     * @param keeps_time Nonzero to go on at the same point of the motion.
     * @param blend_frames Frames to blend from the old motion.
     */
    void set_polyhedron_motion(s32 motion, bool is_looping, s32 keeps_time, float blend_frames);

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fa4[0xC];
};

/**
 * @brief Let the polyhedron blow itself up: make the explosion, then take the polyhedron out of the battle without a reward.
 * @param self Enemy that acts.
 */
void explode_polyhedron(Battle34BA30Object6* self);

#endif
