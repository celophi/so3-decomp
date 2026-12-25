#ifndef SO3_OVERLAYS_3454_00_ENEMIES_SCULPTURE_LORD_H
#define SO3_OVERLAYS_3454_00_ENEMIES_SCULPTURE_LORD_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleGeneralAttack;
class BattleSculptureLordActor;

/** Battle object with vtable D_161CB0 in main data. */
class BattleSculptureLordActor : public BattleEnemyActor
{
public:
    BattleSculptureLordActor();

    virtual ~BattleSculptureLordActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> effect;
    FieldVec4A dash_goal;
    s32 skill_sounds[3];
    u8 unk2fcc[0x4];
};

/**
 * @brief Run the heavy attack for the middle distance: one attack whose shape follows a node of its model, with sounds
 *        at frame 70.
 * @param self Enemy that acts.
 */
void update_sculpture_lord_middle_heavy_attack(BattleSculptureLordActor* self);

/**
 * @brief Run the heavy attack for the close distance: one attack with four hit windows and a sound for each blow.
 * @param self Enemy that acts.
 */
void update_sculpture_lord_close_heavy_attack(BattleSculptureLordActor* self);

#endif
