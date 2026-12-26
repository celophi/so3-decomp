#ifndef SO3_OVERLAYS_3253_00_ENEMIES_PYRO_HYDRA_H
#define SO3_OVERLAYS_3253_00_ENEMIES_PYRO_HYDRA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleObject;
struct Battle32A420Object5;
struct Battle32A420Object6;
struct Battle32A420Object7;
struct Battle32A420Object8;

/** BattleFollowUpFlightModel with a different last value, with vtable D_15F080 in main data. */
class BattleLobbedFlightModel : public BattleFollowUpFlightModel
{
public:
    BattleLobbedFlightModel()
    {
        fall_speed = -16.0f;
    }

    virtual ~BattleLobbedFlightModel();

    virtual void update();

    float fall_speed;
    u8 unk2f4[0xC];
};

/** Battle object with vtable D_15F130 in main data. */
class BattlePyroHydraActor : public BattleEnemyActor
{
public:
    BattlePyroHydraActor();

    virtual ~BattlePyroHydraActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    s32 variant;
    BattleObject* breaths[3];
    float head_update_time;
    u8 unk2fa4[0xC];
};

void shoot_pyro_hydra_fireball(Battle32A420Object5* self, Battle32A420Object6* files, Battle32A420Object7* position, Battle32A420Object8* rotation, float duration);

#endif
