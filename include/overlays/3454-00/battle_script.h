#ifndef SO3_OVERLAYS_3454_00_BATTLE_SCRIPT_H
#define SO3_OVERLAYS_3454_00_BATTLE_SCRIPT_H

#include "types.h"
#include "overlays/3454-00/battle_objects.h"

/** Effect started by a script, with the place where it was registered. */
struct BattleScriptEffect
{
    BattleEffect* object;
    s16 slot;
    s16 pool;
};

/** Script whose commands are the member functions listed in D_3E6720; func_00380530 runs the one at unkd5. */
class BattleScript
{
public:
    BattleIndexedData* unk00;
    BattleActor* unk04;
    BattleActor* unk08;
    u8 unk0c[0x8];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17[0x1];
    float unk18;
    float unk1c;
    float unk20;
    u8 unk24[0x24];
    BattleClass15EF20* unk48;
    s32 unk4c;
    s32 unk50;
    BattleActor* unk54;
    BattleModelObject* unk58[29];
    s32 unkcc;
    u8 unkd0[0x4];
    u8 unkd4;
    u8 unkd5;
    union
    {
        u8 unkd6;
        BattleFlagBits unkd6_bits;
    };
    u8 unkd7[0x1];
    BattleIndexedData unkd8;
    BattleScriptEffect unke0[12];
};

#endif
