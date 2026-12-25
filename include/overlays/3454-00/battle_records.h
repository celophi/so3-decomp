#ifndef SO3_OVERLAYS_3454_00_BATTLE_RECORDS_H
#define SO3_OVERLAYS_3454_00_BATTLE_RECORDS_H

#include "types.h"

struct BattleIndexedDataBlock;

struct CachedDescriptorF2520
{
    BattleIndexedDataBlock* descriptor;
    u32 unk04;
};

struct RecordF5C
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    void* unk0C;
};

#endif
