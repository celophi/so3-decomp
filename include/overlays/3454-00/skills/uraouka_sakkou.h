#ifndef SO3_OVERLAYS_3454_00_SKILLS_URAOUKA_SAKKOU_H
#define SO3_OVERLAYS_3454_00_SKILLS_URAOUKA_SAKKOU_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

struct Battle2D0C20Object;
class BattleNelActor;
class BattleGeneralAttack;
class BattleNelActor;

/** Battle object with vtable D_1609A0 in main data. */
class BattleUraoukaSakkouEffect : public BattleGeneralAttack
{
public:
    virtual ~BattleUraoukaSakkouEffect();

    virtual void update();

    /** @brief Start the strikes of Uraouka Sakkou: start its sounds and go to the part of the motion after the run. */
    void start_strikes();

    u8 unk600[0x4];
    void* strike_sequence;
    u8 unk608[0x8];
};

#endif
