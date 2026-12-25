#ifndef SO3_OVERLAYS_3454_00_ENEMIES_HARPY_H
#define SO3_OVERLAYS_3454_00_ENEMIES_HARPY_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;
class BattleEffect;
class BattleGeneralAttack;
class BattleHarpyActor;
class BattleModelEffect;
struct Battle366230Object4;

/** Battle object with vtable D_16B340 in main data. */
class BattleHarpyActor : public BattleEnemyActor
{
public:
    BattleHarpyActor();

    virtual ~BattleHarpyActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_skill_5();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleEffect> effect;
    BattleObjectRef<BattleModelEffect> particle_effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleBreathObject* breath;
    Battle366230Object4* particle_emitter;
    void* dive_height_track;
    FieldVec4A dive_velocity;
    float hit_delays[11];
    u8 unk300c[0x4];
};

/**
 * @brief Move the harpy for a dive: rise, fly at the target, then slow down along a curve. It never goes below the ground.
 * @param self Enemy that acts.
 */
void update_harpy_dive(BattleHarpyActor* self);

#endif
