#ifndef SO3_OVERLAYS_3253_00_SKILLS_KIKOUSYOU_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_KIKOUSYOU_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_player_actor.h"

/** Light of the shot's model. */
struct KikousyouLight
{
    u8 unk00[0x22C];
    float strength;
};

/** Battle object with vtable D_15C8E0 in main data. */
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

    FieldVec4A hit_point;
    BattleSparkEmitter* burst;
    KikousyouLight* light;
    float light_strength;
    u8 unk47c[0x4];
};

#endif
