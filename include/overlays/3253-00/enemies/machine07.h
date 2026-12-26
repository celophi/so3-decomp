#ifndef SO3_OVERLAYS_3253_00_ENEMIES_MACHINE07_H
#define SO3_OVERLAYS_3253_00_ENEMIES_MACHINE07_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle349F70Object3;
struct Battle349F70Object4;
struct Battle34A3D0Object10;
struct Battle34AAB0Object4;
class BattleEffect;
class BattleGeneralAttack;

/** Missiles that one launcher still has to launch. */
struct BattleMachine07Salvo
{
    u8 missiles_left;
    u8 joint;
    u8 row;
    float delay;
    float interval;
};

/** Battle object with vtable D_162090 in main data. */
class BattleMachine07Actor : public BattleEnemyActor
{
public:
    BattleMachine07Actor();

    virtual ~BattleMachine07Actor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    s32 variant;
    BattleObjectRef<BattleEffect> effects[3];
    BattleObjectRef<BattleGeneralAttack> attack;
    s32 missile_smoke_slot;
    s32 missile_smoke_serial;
    s32 missile_smoke_pool;
    s32 missile_smoke;
    void* unk2fe4;
    void* unk2fe8;
    s32 unk2fec;
    float animation_progress;
    float texture_frame;
    s32 sounds[3];
    BattleMachine07Salvo salvos[4];
    float hit_timers[11];
};

/**
 * @brief Make the second attack of a shot at the place it hit. This happens only once.
 * @param self Follow-up part of the shot.
 * @param position Place of the hit.
 */
void create_follow_up_attack(Battle349F70Object3* self, Battle349F70Object4* position);

/**
 * @brief Hit every character within a radius of a point, each one again only after the hit interval.
 * @param machine Enemy that acts.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 * TODO: My guess is that the point is the claw of the machine.
 */
void func_0033C720(void* machine, void* position, float radius);

/**
 * @brief Start the three effects of attack 0 at their joints, each with its sound.
 * @param self Enemy that acts.
 */
void func_0033D090(BattleMachine07Actor* self);

/**
 * @brief Launch one homing missile from a launcher of the machine.
 * @param self Enemy that acts.
 * @param offset Place inside the launcher's node.
 * @param joint Joint of the launcher, 0x15 or 0x16.
 */
void launch_machine07_missile(Battle34A3D0Object10* self, void* offset, s32 joint);

/**
 * @brief Count down the four missile salvos and launch the missiles that are due. Each launcher plays its sound once a frame at most.
 * @param self Enemy that acts.
 */
void update_machine07_missile_salvos(Battle34AAB0Object4* self);

#endif
