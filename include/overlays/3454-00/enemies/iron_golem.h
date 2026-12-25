#ifndef SO3_OVERLAYS_3454_00_ENEMIES_IRON_GOLEM_H
#define SO3_OVERLAYS_3454_00_ENEMIES_IRON_GOLEM_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;
class BattleIronGolemActor;

/** Battle object with vtable D_1692E0 in main data. */
class BattleIronGolemActor : public BattleEnemyActor
{
public:
    BattleIronGolemActor();

    virtual ~BattleIronGolemActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fa4[0xC];
    FieldVec4A impact_position;
};

/**
 * @brief Hit every member of the target's side within 5 meters of the last impact and throw them back.
 * @param golem Enemy that acts.
 */
void hit_actors_near_iron_golem_impact(void* golem);

/**
 * @brief Let a limb hit the ground: remember the place and make dust, a sound, two rings and a camera shake.
 * @param self Enemy that acts.
 * @param node_name Name of the node that hits the ground.
 * @param dust_size Size of the dust.
 * @param unused Unused.
 */
void start_iron_golem_impact(BattleIronGolemActor* self, void* node_name, float dust_size, float unused);

/**
 * @brief Run a smash of the golem: when the fist or foot comes down, hit the ground and everyone near it. Skill 2 hits with both sides and an attack of its own.
 * @param self Enemy that acts.
 */
void update_iron_golem_smash(BattleIronGolemActor* self);

#endif
