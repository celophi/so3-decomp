#ifndef SO3_OVERLAYS_3253_00_ENEMIES_SHRIEKER_H
#define SO3_OVERLAYS_3253_00_ENEMIES_SHRIEKER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

struct Battle327A20Object6;
struct Battle327A20Object7;
struct Battle327A20Object8;
struct Battle327E30Object8;
class BattleEffect;

/** Battle object with vtable D_15ECC0 in main data. */
class BattleShriekerActor : public BattleEnemyActor
{
public:
    BattleShriekerActor();

    virtual ~BattleShriekerActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    float wave_hit_time;
    BattleObjectRef<BattleEffect> wave_effect;
    u8 unk2fa8[0x8];
};

/**
 * @brief Send out a sound wave.
 * @param self Enemy.
 * @param wave_kind Row of the wave table: sizes, pulse time and speed.
 * @param position Start of the wave.
 * @param rotation Rotation of the wave.
 * @return The wave, or zero if it could not be made.
 */
s32 shoot_shrieker_sound_wave(Battle327A20Object6* self, s32 wave_kind, Battle327A20Object7* position, Battle327A20Object8* rotation);

/**
 * @brief Send out a shock wave that hits for half a second.
 * @param self Enemy.
 * @param unused Unused.
 */
void create_shrieker_shock_wave(Battle327E30Object8* self, s32 unused);

#endif
