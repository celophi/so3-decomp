#ifndef SO3_OVERLAYS_3253_00_SKILLS_AIMING_DEVICE_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_AIMING_DEVICE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle2B7820Object12;
class LibTransform;

/** Battle object with vtable D_15C1A0 in main data. */
class BattleAimingDeviceEffect : public BattleEffect
{
public:
    virtual ~BattleAimingDeviceEffect();

    virtual void update();

    virtual void on_model_created();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    Battle2B7820Object12* beam_model;
    LibTransform* beam_start_node;
    LibTransform* beam_end_node;
    float max_length;
};

#endif
