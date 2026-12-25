#ifndef SO3_OVERLAYS_3454_00_SKILLS_URAOUKA_SAKKOU_H
#define SO3_OVERLAYS_3454_00_SKILLS_URAOUKA_SAKKOU_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

struct Battle2D0C20Object;
class Battle2D0EB0Object7;
class BattleGeneralAttack;
class BattleNelActor;

/** Battle object with vtable D_1609A0 in main data. */
class BattleUraoukaSakkouEffect : public BattleGeneralAttack
{
public:
    virtual ~BattleUraoukaSakkouEffect();

    virtual void update();

    u8 unk600[0x10];
};

/**
 * @brief Turn the attack like its owner and put it on the ground at one of the listed distances.
 * @param self Attack to place.
 * @param index Distance to use.
 */
void place_uraouka_sakkou(BattleGeneralAttack* self, s32 index);

/**
 * @brief Start the strikes of Uraouka Sakkou: start its sounds and go to the part of the motion after the run.
 * @param self Attack effect.
 */
void start_uraouka_sakkou_strikes(Battle2D0C20Object* self);

/**
 * @brief Stop Uraouka Sakkou: end its sounds and fade the attack out.
 * @param self Nel.
 */
void stop_uraouka_sakkou(BattleNelActor* self);

/**
 * @brief Update Uraouka Sakkou.
 *
 * Nel runs at the target and gets faster. When an opponent is near she starts a row of strikes and turns to it before each of them, else the skill ends.
 *
 * @param self Nel.
 */
void update_uraouka_sakkou_skill(Battle2D0EB0Object7* self);

#endif
