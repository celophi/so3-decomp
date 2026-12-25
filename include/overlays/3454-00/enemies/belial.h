#ifndef SO3_OVERLAYS_3454_00_ENEMIES_BELIAL_H
#define SO3_OVERLAYS_3454_00_ENEMIES_BELIAL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;
struct Battle32CC80Object4;
struct Battle32CC80Object;
struct Battle32D070Object8;

/** Battle object with vtable D_1652B0 in main data. */
class BattleBelialActor : public BattleEnemyActor
{
public:
    BattleBelialActor();

    virtual ~BattleBelialActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    BattleObjectRef<BattleGeneralAttack> attack;
    s32 trail_effect_slot;
    s32 trail_effect_serial;
    s32 trail_effect_pool;
    s32 trail_effect;
    void* lights;
    s32 unk2fb4;
    s32 unk2fb8;
    u8 unk2fbc[0x4];
    FieldVec4A unk2fc0;
    float charge_distance;
    u8 unk2fd4[0xC];
    FieldVec4A unk2fe0;
    FieldVec4A aim_position;
    s32 sound_handles[2];
    u8 unk3008[0x8];
};

/**
 * @brief Create a ring wave and a light that fades.
 * @param self Enemy.
 * @param position Place of both.
 * TODO: My guess is that this is the flash of a shot.
 */
void func_0032CC80(Battle32CC80Object* self, Battle32CC80Object4* position);

/**
 * @brief Shoot a homing shot.
 * @param self Enemy.
 * @param muzzle_index Row of the muzzle table.
 * @param duration Life time in ticks.
 * @param turns_faster Nonzero for a shot that turns faster.
 */
void shoot_belial_flight(Battle32D070Object8* self, s32 muzzle_index, s32 duration, s32 turns_faster);

#endif
