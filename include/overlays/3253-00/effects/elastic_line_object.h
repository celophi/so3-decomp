#ifndef SO3_OVERLAYS_3253_00_EFFECTS_ELASTIC_LINE_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_ELASTIC_LINE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

/** Emitter that draws elastic lines, with vtable D_168D50 in main data. */
class BattleElasticLineEmitter : public BattleImageModelOwner
{
public:
    virtual ~BattleElasticLineEmitter();

    virtual s32 create_model(const void* settings);

    virtual void set_default_settings(void* settings);
};

#endif
