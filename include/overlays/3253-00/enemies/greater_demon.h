#ifndef SO3_OVERLAYS_3253_00_ENEMIES_GREATER_DEMON_H
#define SO3_OVERLAYS_3253_00_ENEMIES_GREATER_DEMON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;
class BattleEffect;
class BattleGeneralAttack;
class BattleGreaterDemonActor;
class BattleModelEffect;
struct Battle369BD0Object;
struct Battle369D00Object3;
struct Battle369D00Object4;
struct Battle369D00Object5;
struct Battle369D00Object6;

/** Battle object with vtable D_165400 in main data. */
class BattleGreaterDemonActor : public BattleEnemyActor
{
public:
    BattleGreaterDemonActor();

    virtual ~BattleGreaterDemonActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_skill_5();

    virtual void update_skill_6();

    virtual void update_skill_7();

    virtual void update_special_attack_1();

    BattleBreathObject* breath;
    BattleBreathObject* second_breath;
    BattleModelEffect* impact_effect;
    BattleObjectRef<BattleEffect> effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fbc[0x4];
};

/**
 * @brief Make every standing character within a radius react, without damage.
 * @param unused Unused.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 */
void push_actors_near_greater_demon(void* unused, Battle369BD0Object* position, float radius);

/**
 * @brief Shoot one shot of the special attack.
 * @param self Enemy that acts.
 * @param records Records of the shot.
 * @param position Place to start from.
 * @param direction Direction to fly in.
 * @param handle Receives the effect slot and the shot, or null.
 * @param range Distance it flies.
 */
void shoot_greater_demon_wave(BattleGreaterDemonActor* self, Battle369D00Object3* records, Battle369D00Object4* position,
                              Battle369D00Object5* direction, Battle369D00Object6* handle, float range);

#endif
