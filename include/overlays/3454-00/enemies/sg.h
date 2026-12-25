#ifndef SO3_OVERLAYS_3454_00_ENEMIES_SG_H
#define SO3_OVERLAYS_3454_00_ENEMIES_SG_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;
class BattleSgActor;
struct Battle350EB0Object9;

/** Battle object with vtable D_169040 in main data. */
class BattleSgActor : public BattleEnemyActor
{
public:
    BattleSgActor();

    virtual ~BattleSgActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_special_attack_1();

    s32 variant;
    s32 muzzle_node;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fa8[0x8];
};

/**
 * @brief Shoot one bullet from the muzzle, with a flash and a smoke or tail effect.
 * @param self Enemy that acts.
 * @param kind 0 for the shot of attack 0, 1 for the shot of attack 6.
 */
void shoot_sg_bullet(Battle350EB0Object9* self, s32 kind);

/**
 * @brief Run attack 6: turn to the target and shoot once in each pass of the motion loop, up to nine times.
 * @param self Enemy that acts.
 */
void update_sg_burst_attack(BattleSgActor* self);

#endif
