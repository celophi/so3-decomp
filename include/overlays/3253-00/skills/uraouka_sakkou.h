#ifndef SO3_OVERLAYS_3253_00_SKILLS_URAOUKA_SAKKOU_H
#define SO3_OVERLAYS_3253_00_SKILLS_URAOUKA_SAKKOU_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"

class BattleGeneralAttack;
class BattleNelActor;
struct Battle2D0C20Object;

/** Battle object with vtable D_15BFB0 in main data. */
class BattleUraoukaSakkouEffect : public BattleGeneralAttack
{
public:
    virtual ~BattleUraoukaSakkouEffect();

    virtual void update();

    u8 unk600[0x4];
    void* strike_sequence;
    u8 unk608[0x8];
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
static inline void start_uraouka_sakkou_strikes(Battle2D0C20Object* self)
{
    BattleUraoukaSakkouEffect* effect = (BattleUraoukaSakkouEffect*)self;
    start_effect_sequencer(effect, effect->strike_sequence, 0);
    set_motion_repeat(&effect->part_set, 0);
    battle_set_part_frame(&effect->part_set, 61.0f);
    effect->hit_interval = 15.0f;
    effect->third_step = 2;
}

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
void update_uraouka_sakkou_skill(BattleNelActor* self);

#endif
