#ifndef SO3_OVERLAYS_3253_00_SKILLS_SOUFFLE_DANCE_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_SOUFFLE_DANCE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/** Battle object with vtable D_15B320 in main data. */
class BattleSouffleDanceEffect : public BattleEffect
{
public:
    BattleSouffleDanceEffect()
    {
        is_ending = 0;
    }

    virtual ~BattleSouffleDanceEffect();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A center;
    void* unk470;
    void* unk474;
    float unk478;
    u8 unk47c;
    u8 unk47d[0x73];
    s32 member_count;
    s32 dance_kind;
    float interval;
    u8 unk4fc[0x4];
    s32 unk500;
    u8 is_ending;
    u8 unk505[0xB];
};

#endif
