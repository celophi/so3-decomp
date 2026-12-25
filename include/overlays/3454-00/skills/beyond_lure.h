#ifndef SO3_OVERLAYS_3454_00_SKILLS_BEYOND_LURE_H
#define SO3_OVERLAYS_3454_00_SKILLS_BEYOND_LURE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2BABD0Object7;
class Battle2BADB0Object7;
struct Battle2BCB50Object;
class BattleActor;
class BattlePeppitaActor;

/** Battle object with vtable D_15FEF0 in main data. */
class BattleBeyondLureEffect : public BattleGeneralAttack
{
public:
    BattleBeyondLureEffect()
    {
        tip = 0;
        hit_actor = 0;
        is_ending = 0;
    }

    virtual ~BattleBeyondLureEffect();

    virtual void update();

    virtual void on_hit_actor();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void on_hit_object();

    virtual void on_hit_ground();

    Battle2BCB50Object* tip;
    BattleActor* hit_actor;
    u8 is_ending;
    u8 unk609[0x7];
};

/**
 * @brief Put the cord back to its normal length and end the ability, without touching its effect.
 * @param self Peppita.
 *
 * TODO: My guess is that the value lowered by 800 is the size used to test whether the shape is visible.
 */
void reset_beyond_lure(Battle2BABD0Object7* self);

/**
 * @brief Stop the ability: put the cord back to its normal length and end the hit effect.
 * @param self Peppita.
 *
 * TODO: My guess is that the value lowered by 800 is the size used to test whether the shape is visible.
 */
void stop_beyond_lure(Battle2BADB0Object7* self);

/**
 * @brief Give up on the caught actor and start to pull the cord back.
 * @param self Peppita.
 */
void retract_beyond_lure(BattlePeppitaActor* self);

/**
 * @brief Check whether the caught actor is still at the end of the cord and can be hit.
 * @param self Peppita.
 * @return Nonzero if it is still caught.
 */
s32 is_lure_target_caught(BattlePeppitaActor* self);

/**
 * @brief Update the ability that throws a cord at the target.
 *
 * The cord stretches for 8 ticks. An actor it catches is either pulled to Peppita, or she pulls herself to it and hits it. Without a catch the cord comes back.
 *
 * @param self Peppita.
 */
void update_beyond_lure_skill(BattlePeppitaActor* self);

#endif
