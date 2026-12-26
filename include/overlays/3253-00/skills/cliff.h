#ifndef SO3_OVERLAYS_3253_00_SKILLS_CLIFF_H
#define SO3_OVERLAYS_3253_00_SKILLS_CLIFF_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2DEEA0Object;
class BattleEffect;
class FieldVec4A;

/** Battle object with vtable D_15C670 in main data. */
class BattleCliffActor : public BattlePlayerActor
{
public:
    virtual ~BattleCliffActor();

    virtual void update();

    virtual void func_slot30(void* value0);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_ability();

    BattleEffectHandle<BattleEffect> skill_effect;
    u8 unk2ecc[0x24];
    FieldVec4A last_position;
    float rush_turn_angle;
    float rush_time;
    u8 unk2f08[0x8];
};

void* construct_cliff_actor(Battle2DEEA0Object* self);

/**
 * @brief Let the player continue attack 6 with another attack, once its motion is over.
 * @param self Actor to work on.
 * @return Whether another attack was started.
 */
u8 update_cliff_attack_chain(BattleCliffActor* self);

#endif
