#ifndef SO3_OVERLAYS_3454_00_SKILLS_KIKOUSYOU_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_KIKOUSYOU_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class LibLight;
class Battle2E37F0Object;

/** Battle object with vtable D_1612F0 in main data. */
class BattleKikousyouEffect : public BattleEffect
{
public:
    BattleKikousyouEffect()
    {
        state = 0;
        burst = 0;
    }

    virtual ~BattleKikousyouEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /** @brief End the flight of the shot the first time it is asked to fade. */
    void fade_out_kikousyou();

    u8 hit_point[0x10];
    BattleSparkEmitter* burst;
    LibLight* light;
    float light_strength;
    u8 unk47c[0x4];
};

#endif
