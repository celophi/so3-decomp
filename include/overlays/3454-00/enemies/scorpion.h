#ifndef SO3_OVERLAYS_3454_00_ENEMIES_SCORPION_H
#define SO3_OVERLAYS_3454_00_ENEMIES_SCORPION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle352EF0Object5;
struct Battle353110Object3;
class BattleEffect;

/** Battle object with vtable D_169430 in main data. */
class BattleScorpionActor : public BattleEnemyActor
{
public:
    BattleScorpionActor();

    virtual ~BattleScorpionActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 hit_actors;
    u8 unk2f94[0x8];
    s32 hit_count;
    BattleEffect* effect;
    s32 effect_time;
    s32 effect_sound;
    u8 unk2fac[0x4];
};

/**
 * @brief Hit every character within 3 meters of the tail node once.
 * @param self Enemy that acts.
 */
void hit_actors_near_scorpion_tail(Battle352EF0Object5* self);

void start_scorpion_tail_effect(Battle353110Object3* self);

#endif
