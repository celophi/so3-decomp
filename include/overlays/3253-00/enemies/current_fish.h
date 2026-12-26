#ifndef SO3_OVERLAYS_3253_00_ENEMIES_CURRENT_FISH_H
#define SO3_OVERLAYS_3253_00_ENEMIES_CURRENT_FISH_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle338E20Object6;
struct Battle338E20Object7;
struct Battle338E20Object8;

/** Battle object with vtable D_160430 in main data. */
class BattleCurrentFishActor : public BattleEnemyActor
{
public:
    BattleCurrentFishActor();

    virtual ~BattleCurrentFishActor();

    virtual void on_model_created();

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 variant;
    u8 unk2f94[0xC];
    FieldVec4A wave_position;
    FieldVec4A wave_rotation;
};

/**
 * @brief Send out a ring of water.
 * @param self Enemy.
 * @param wave_kind Row of the wave table. Bit 8 marks a ring that cannot hit.
 * @param position Start of the wave.
 * @param rotation Rotation of the wave.
 */
void shoot_current_fish_wave(Battle338E20Object6* self, s32 wave_kind, Battle338E20Object7* position, Battle338E20Object8* rotation);

/**
 * @brief Shoot water, turned by an angle.
 * @param self Enemy.
 * @param velocity Velocity before the turn.
 * @param yaw Angle to the side in radians.
 * @param hit_value Value handed to the flight.
 * TODO: My guess is that hit_value is the reach or the speed of the shot.
 */
void shoot_current_fish_flight(BattleCurrentFishActor* self, void* velocity, float yaw, float hit_value);

#endif
