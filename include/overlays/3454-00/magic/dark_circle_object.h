#ifndef SO3_OVERLAYS_3454_00_MAGIC_DARK_CIRCLE_OBJECT_H
#define SO3_OVERLAYS_3454_00_MAGIC_DARK_CIRCLE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/magic/cure_condition.h"

class Battle3915D0Object4;
class BattleDarkCircleEffect;
struct BattleIndexedData;

/** Battle object with vtable D_16C790 in main data. */
class BattleDarkCircleEffect : public BattleGeneralAttack
{
public:
    BattleDarkCircleEffect()
    {
        for (s32 i = 0; i < 0xB; i++)
        {
            souls[i].soul = 0;
        }

        soul_count = 0;
    }

    virtual ~BattleDarkCircleEffect();

    virtual void update();

    BattleIndexedData* spell_data;
    BattleDarkCircleSoul souls[11];
    s32 soul_count;
    u8 unk68c[0x4];
};

void create_dark_circle_soul(BattleDarkCircleEffect* self, Battle3915D0Object4* actor);

#endif
