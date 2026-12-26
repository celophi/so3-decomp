#ifndef SO3_OVERLAYS_3253_00_EFFECTS_LASER_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_LASER_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

/** Emitter that draws laser beams, with vtable D_1688D0 in main data. */
class BattleLaserEmitter : public BattleImageModelOwner
{
public:
    BattleLaserEmitter();

    virtual ~BattleLaserEmitter();

    virtual s32 create_model(const void* settings);

    virtual void set_default_settings(void* settings);
};

#endif
