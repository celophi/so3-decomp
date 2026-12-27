#ifndef SO3_OVERLAYS_3253_00_SKILLS_URAOUKA_SAKKOU_H
#define SO3_OVERLAYS_3253_00_SKILLS_URAOUKA_SAKKOU_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"

class BattleGeneralAttack;
class BattleNelActor;

/** Battle object with vtable D_15BFB0 in main data. */
class BattleUraoukaSakkouEffect : public BattleGeneralAttack
{
public:
    virtual ~BattleUraoukaSakkouEffect();

    virtual void update();

    /** @brief Start the strikes of Uraouka Sakkou: start its sounds and go to the part of the motion after the run. */
    void start_strikes()
    {
        start_effect_sequencer(strike_sequence, 0);
        motion_player.set_repeat(0);
        motion_player.set_frame(61.0f);
        hit_interval = 15.0f;
        third_step = 2;
    }

    u8 unk600[0x4];
    void* strike_sequence;
    u8 unk608[0x8];
};

#endif
