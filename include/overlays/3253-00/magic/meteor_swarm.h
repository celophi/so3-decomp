#ifndef SO3_OVERLAYS_3253_00_MAGIC_METEOR_SWARM_H
#define SO3_OVERLAYS_3253_00_MAGIC_METEOR_SWARM_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"

struct BattleIndexedData;

/** Battle object with vtable D_166100 in main data. */
class BattleMeteorSwarmMeteor : public BattleGeneralFlightModel
{
public:
    virtual ~BattleMeteorSwarmMeteor();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    BattleIndexedData* file_index;
    u8 unk2d4[0xC];
};

#endif
