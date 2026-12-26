#ifndef SO3_OVERLAYS_3454_00_EFFECTS_THUNDER_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_THUNDER_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

/** Emitter that draws lightning bolts, with vtable D_16E140 in main data. */
class BattleThunderEmitter : public BattleImageModelOwner
{
public:
    BattleThunderEmitter();

    virtual ~BattleThunderEmitter();

    virtual s32 create_model(const void* settings);

    virtual void set_default_settings(void* settings);
};

#endif
