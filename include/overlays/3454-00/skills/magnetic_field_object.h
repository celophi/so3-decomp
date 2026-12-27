#ifndef SO3_OVERLAYS_3454_00_SKILLS_MAGNETIC_FIELD_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_MAGNETIC_FIELD_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle2D5D20Object2;
class Battle2D5D20Object3;

/** Battle object with vtable D_160C60 in main data. */
class BattleMagneticFieldEffect : public BattleEffect
{
public:
    BattleMagneticFieldEffect()
    {
        state = 0;
        sphere = 0;
        waves = 0;
        has_started = 0;
    }

    virtual ~BattleMagneticFieldEffect();

    virtual void update();

    BattleLightMapModel* sphere;
    BattleMultiWaveModel* waves;
    float wave_timer;
    u8 has_started;
    u8 unk46d[0x3];
};

#endif
