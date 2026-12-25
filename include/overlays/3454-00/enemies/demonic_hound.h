#ifndef SO3_OVERLAYS_3454_00_ENEMIES_DEMONIC_HOUND_H
#define SO3_OVERLAYS_3454_00_ENEMIES_DEMONIC_HOUND_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_169580 in main data. */
class BattleDemonicHoundActor : public BattleEnemyActor
{
public:
    BattleDemonicHoundActor();

    virtual ~BattleDemonicHoundActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    BattleBreathObject* breath;
    BattleObjectRef<BattleEffect> effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    s32 variant;
    u8 unk2fb8[0x8];
};

/**
 * @brief Hit every character within a radius of the hound once.
 * @param hound Enemy that acts.
 * @param hit_kind Kind of the hit.
 * @param action Action that the hit counts for.
 * @param margin Distance to add to the hound's radius.
 */
void hit_actors_around_demonic_hound(void* hound, s32 hit_kind, s32 action, float margin);

#endif
