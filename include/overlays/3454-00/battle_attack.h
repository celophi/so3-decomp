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
#ifdef SO3_BATTLE_3253
    u8 unk487[0x3D];
#else
    u8 unk487[0x49];
#endif
    float unk4d0;
#ifdef SO3_BATTLE_3253
    u8 unk4d4[0x20];
#else
    u8 unk4d4[0x24];
#endif
    float unk4f8;
#ifdef SO3_BATTLE_3253
    u8 unk4fc[0x68];
#else
    u8 unk4fc[0x74];
#endif
    float unk570;
#ifdef SO3_BATTLE_3253
    u8 unk574[0x70];
#else
    u8 unk574[0x7C];
#endif
    s32 window_count;
    u8 hit_target_flags;
    u8 window_index;
    u8 has_hit;
#ifndef SO3_BATTLE_3253
    u8 unk5f7[0x1];
#endif
    u8 ends_with_animation;
    u8 releases_at_end;
#ifdef SO3_BATTLE_3253
    u8 unk5fa[0xF];
#else
    u8 unk5fa[0x6];
#endif
};

#endif
