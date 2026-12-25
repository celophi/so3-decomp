#ifndef SO3_OVERLAYS_3454_00_ENEMIES_BRASS_DRAGON_H
#define SO3_OVERLAYS_3454_00_ENEMIES_BRASS_DRAGON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle35BF10Object2;
class BattleBrassDragonActor;
class BattleBreathObject;
struct Battle35B4B0Object4;
struct Battle35B4B0Object5;
struct Battle35B6D0Object3;
struct Battle35B6D0Object4;
struct Battle35B6D0Object5;
struct Battle35B6D0Object6;
struct Battle35C220Object3;

/** Battle object with vtable D_16A230 in main data. */
class BattleBrassDragonActor : public BattleEnemyActor
{
public:
    BattleBrassDragonActor();

    virtual ~BattleBrassDragonActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    virtual void start_skill(s32 value0, s32 value1);

    s32 variant;
    s32 aura_slot;
    s32 aura_serial;
    s32 aura_pool;
    Battle35C220Object3* aura;
    BattleBreathObject* breath;
    Battle35BF10Object2* second_breath;
    u8 unk2fac[0x2C];
    u8 wants_idle_skill;
    u8 unk2fd9[0x3];
    float idle_skill_delay;
};

/**
 * @brief Hit every character within a radius of a point, each one again only after the hit interval.
 * @param self Enemy that acts.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 */
void hit_actors_near_brass_dragon(Battle35B4B0Object4* self, Battle35B4B0Object5* position, float radius);

/**
 * @brief Create an effect for the dragon and place it.
 * @param self Enemy that acts.
 * @param records Records of the effect.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the effect slot and the effect, or null.
 * @param duration Time it lasts, or 0 to keep it until it is released.
 * @return Effect, or null if it could not be created.
 */
void* create_brass_dragon_effect(BattleBrassDragonActor* self, Battle35B6D0Object3* records, Battle35B6D0Object4* position, Battle35B6D0Object5* rotation, s32 parent, Battle35B6D0Object6* handle, float duration);

#endif
