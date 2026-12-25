#ifndef SO3_OVERLAYS_3454_00_BATTLE_ATTACK_H
#define SO3_OVERLAYS_3454_00_BATTLE_ATTACK_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/** Battle object with vtable D_170160 in main data. */
class BattleGeneralAttack : public BattleEffect
{
public:
    BattleGeneralAttack();

    virtual ~BattleGeneralAttack()
    {
    }

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void on_hit_actor();

    u8 unk460[0x1C];
    float unk47c;
    float unk480;
    u8 unk484[0x1];
    u8 unk485;
    u8 unk486;
    u8 unk487[0x49];
    float unk4d0;
    u8 unk4d4[0x24];
    float unk4f8;
    u8 unk4fc[0x74];
    float unk570;
    u8 unk574[0x7C];
    s32 window_count;
    u8 hit_target_flags;
    u8 window_index;
    u8 has_hit;
    u8 unk5f7[0x1];
    u8 ends_with_animation;
    u8 releases_at_end;
    u8 unk5fa[0x6];
};

#endif
