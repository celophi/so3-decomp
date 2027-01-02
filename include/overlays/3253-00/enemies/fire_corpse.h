#ifndef SO3_OVERLAYS_3253_00_ENEMIES_FIRE_CORPSE_H
#define SO3_OVERLAYS_3253_00_ENEMIES_FIRE_CORPSE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleFireCorpseActor;
/** Battle object with vtable D_162450 in main data. */
class BattleFireCorpseMissile : public BattleGeneralFlightModel
{
public:
    virtual ~BattleFireCorpseMissile();

    virtual void update();

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    u8 unk2d0[0x10];
    FieldVec4A swerve_angles;
    float swerve_step;
    float unk2f4;
    float unk2f8;
    u8 unk2fc[0x4];
};

struct Battle34C9E0Object2;

/** Battle object with vtable D_1624E0 in main data. */
class BattleFireCorpseActor : public BattleEnemyActor
{
public:
    BattleFireCorpseActor();

    virtual ~BattleFireCorpseActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_taken(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void start_skill(s32 value0, s32 value1);

    s32 variant;
    float dissolve_time;
    s32 unk2f98;
    s32 unk2f9c;
    Battle34C9E0Object2* dissolve_parts[2];
    u8 unk2fa8[0x8];
};

/**
 * @brief Launch a missile from the mouth of the corpse. It starts up or down and bends to one side.
 * @param self Enemy that acts.
 * @param curve 0 to fly straight, 1 and 2 to bend to a side.
 */
void launch_fire_corpse_missile(BattleFireCorpseActor* self, s32 curve);

#endif
