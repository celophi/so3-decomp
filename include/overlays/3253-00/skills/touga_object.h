#ifndef SO3_OVERLAYS_3253_00_SKILLS_TOUGA_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_TOUGA_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"

class LibTransform;
class BattleRootParticleObject;

/** Battle object with vtable D_15C020 in main data. */
class BattleTougaKunai : public BattleGeneralFlightModel
{
public:
    BattleTougaKunai()
    {
        particles = 0;
        sound_emitter = 0;
        has_burst = 0;
    }

    virtual ~BattleTougaKunai();

    virtual void update();

    BattleRootParticleObject* particles;
    LibTransform* sound_emitter;
    s32 sound;
    u8 has_burst;
    u8 unk2dd[0x3];
};

#endif
