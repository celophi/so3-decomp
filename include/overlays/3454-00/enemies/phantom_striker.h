#ifndef SO3_OVERLAYS_3454_00_ENEMIES_PHANTOM_STRIKER_H
#define SO3_OVERLAYS_3454_00_ENEMIES_PHANTOM_STRIKER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle364780Object3;
class BattleGeneralAttack;

/** Battle object with vtable D_16B0A0 in main data. */
class BattlePhantomStrikerActor : public BattleEnemyActor
{
public:
    BattlePhantomStrikerActor();

    virtual ~BattlePhantomStrikerActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    float texture_scroll[4];
    float color_time;
    s32 vanish_step;
    float opacity;
    float hidden_time;
    Battle364780Object3* shadow_part;
    void* color_track;
    u8 unk2fcc[0x4];
};

/**
 * @brief Hit every character within a radius of the enemy once.
 * @param enemy Enemy that acts.
 * @param hit_kind Kind of the hit.
 * @param action Action that the hit counts for.
 * @param margin Distance to add to the enemy's radius.
 */
void hit_actors_around_phantom_striker(void* enemy, s32 hit_kind, s32 action, float margin);

#endif
