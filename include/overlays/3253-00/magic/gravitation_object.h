#ifndef SO3_OVERLAYS_3253_00_MAGIC_GRAVITATION_OBJECT_H
#define SO3_OVERLAYS_3253_00_MAGIC_GRAVITATION_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

/** Battle object with vtable D_166280 in main data. */
class BattleGravitationEffect : public BattleGeneralAttack
{
public:
    BattleGravitationEffect()
    {
        unk608 = 0;
        unk60c = 0;
        unk610 = 1.0f;
        unk614 = 0;
    }

    virtual ~BattleGravitationEffect();

    virtual void update();

    virtual void on_model_created();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    void* first_mesh;
    s32 second_mesh;
    s32 unk608;
    s32 unk60c;
    float unk610;
    s32 unk614;
    s32 hold_chance_mask;
    float hold_time;
};

#endif
