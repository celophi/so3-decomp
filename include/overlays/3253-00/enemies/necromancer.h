#ifndef SO3_OVERLAYS_3253_00_ENEMIES_NECROMANCER_H
#define SO3_OVERLAYS_3253_00_ENEMIES_NECROMANCER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleNecromancerActor;
/** Battle object with vtable D_162760 in main data. */
class BattleNecromancerActor : public BattleEnemyActor
{
public:
    BattleNecromancerActor();

    virtual ~BattleNecromancerActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    s32 variant;
    BattleObjectRef<BattleEffect> effect;
    u8 unk2fa4[0xC];
};

/**
 * @brief Shoot a magic shot at the target from the necromancer's hand.
 * @param self Enemy that acts.
 * @param records Records of the shot.
 * @param speed Speed of the shot.
 * @param range Distance it flies.
 * @param tail_time Time it keeps its tail, or 0.
 * @return Shot, or 0.
 */
s32 shoot_necromancer_magic(BattleNecromancerActor* self, void* records, void* speed, float range, float tail_time);

#endif
