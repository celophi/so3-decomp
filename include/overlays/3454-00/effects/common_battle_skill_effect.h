#ifndef SO3_OVERLAYS_3454_00_EFFECTS_COMMON_BATTLE_SKILL_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_COMMON_BATTLE_SKILL_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle3BEDD0Object2;

class BattleActor;
class BattleEnemyActor;
class BattleCommonSkillEffect;
class BattleDroppedItemEffect;
/** Battle object with vtable D_16FDC0 in main data. */
class BattleCommonSkillEffect : public BattleModelEffect
{
public:
    BattleCommonSkillEffect()
    {
        ring = 0;
    }

    virtual ~BattleCommonSkillEffect()
    {
    }

    virtual void update();

    void burst_common_skill_sparks();

    /**
     * @brief Start the object that falls from high above the actor, with a small random drift.
     * @param actor Actor whose skill it is.
     * @return One if the effect was started.
     */
    s32 start_common_skill_effect(BattleActor* actor);

    Battle3BEDD0Object2* ring;
    u8 unk224[0xC];
};

/** Battle object with vtable D_16FE20 in main data. */
class BattleDroppedItemEffect : public BattleEffect
{
public:
    virtual ~BattleDroppedItemEffect()
    {
    }

    virtual void update();

    float toss_speed;
    u8 unk464[0xC];
};

/**
 * @brief Start the item that an enemy drops, thrown in a random direction.
 * @param self Dropped item effect.
 * @param enemy Enemy that drops the item.
 * @return One if the effect was started.
 */
s32 start_dropped_item_effect(BattleDroppedItemEffect* self, BattleEnemyActor* enemy);

#endif
