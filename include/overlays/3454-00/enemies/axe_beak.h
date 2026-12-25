#ifndef SO3_OVERLAYS_3454_00_ENEMIES_AXE_BEAK_H
#define SO3_OVERLAYS_3454_00_ENEMIES_AXE_BEAK_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle35F5E0Object4;

/** Battle object with vtable D_16AA10 in main data. */
class BattleAxeBeakActor : public BattleEnemyActor
{
public:
    BattleAxeBeakActor();

    virtual ~BattleAxeBeakActor();

    virtual void on_model_created();

    virtual void update_skill_1();

    s32 variant;
    u8 unk2f94[0xC];
    FieldVec4A impact_position;
    u8 hit_actors[0xC];
    s32 hit_count;
};

/**
 * @brief Hit every character within 3.5 meters of the last impact once.
 * @param self Axe beak that attacks.
 */
void hit_actors_near_axe_beak_impact(Battle35F5E0Object4* self);

/**
 * @brief Let the axe beak hit the ground: remember the place and make two sounds, a camera shake, rings and dust.
 * @param self Enemy that acts.
 */
void start_axe_beak_impact(BattleAxeBeakActor* self);

#endif
