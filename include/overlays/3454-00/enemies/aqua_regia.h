#ifndef SO3_OVERLAYS_3454_00_ENEMIES_AQUA_REGIA_H
#define SO3_OVERLAYS_3454_00_ENEMIES_AQUA_REGIA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_attack.h"

class BattleActor;

class BattleGeneralAttack;

/** Battle object with vtable D_16A0E0 in main data. */
class BattleAquaRegiaActor : public BattleEnemyActor
{
public:
    BattleAquaRegiaActor();

    virtual ~BattleAquaRegiaActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 drained_actors[3];
    s32 drained_count;
    BattleObjectRef<BattleGeneralAttack> attack;
};

/** Battle object with vtable D_16A070 in main data. */
class BattleAquaRegiaAttack : public BattleGeneralAttack
{
public:
    BattleAquaRegiaAttack()
    {
        phase = 0;
        held_actor = 0;
        released_actor = 0;
        spinning_node = 0;
        holds_actor = 0;
    }

    virtual ~BattleAquaRegiaAttack();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /**
     * @brief Hit an actor. While nobody is held, a hit actor that can act is held by the attack.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_aqua_regia_attack(void* origin, void* point, void* hit_actor);

    /**
     * @brief Move the attack to its next state: 1 holds the actor, 2 lets it go.
     * @param state State to enter.
     */
    void set_aqua_regia_attack_state(s32 state);

    /**
     * @brief Load the attack and look up its spinning node.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the attack.
     * @return Whether loading worked.
     */
    s32 load_aqua_regia_attack(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    u8 holds_actor;
    u8 phase;
    u8 unk602[0x2];
    BattleActor* held_actor;
    void* released_actor;
    void* spinning_node;
    float spin_angle;
    float spin_speed;
    u8 unk618[0x8];
};

void* create_aqua_regia_attack(void* enemy, void* records, void* position, void* rotation, void* handle);

#endif
