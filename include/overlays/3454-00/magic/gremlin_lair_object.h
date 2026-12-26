#ifndef SO3_OVERLAYS_3454_00_MAGIC_GREMLIN_LAIR_OBJECT_H
#define SO3_OVERLAYS_3454_00_MAGIC_GREMLIN_LAIR_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleGremlinLairGate;

struct BattleIndexedData;

/** Battle object with vtable D_16C600 in main data. */
class BattleGremlinLairGate : public BattleEffect
{
public:
    virtual ~BattleGremlinLairGate();

    virtual void update();

    /** @brief Let one creature out of the gate in a random direction. The last ones have a small chance to be a rabbit, all others are hamsters. */
    void release_gremlin();

    BattleIndexedData* file_index;
    u8* living_count;
    u8 unk468[0x4];
    s32 creature_count;
    float release_interval;
    u8 unk474[0xC];
};

#endif
