#ifndef SO3_OVERLAYS_3454_00_EFFECTS_GENERAL_LASER_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_GENERAL_LASER_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

class BattleWaveRings;
class FieldVec4A;
struct Battle3C7DA0Object;
class BattleGeneralLaser;

struct Battle3C5F40Object6;

/** Pair of wave rings, with vtable D_1700C0 in main data. */
class BattleWaveRings : public BattlePooledEffect
{
public:
    BattleWaveRings();

    virtual ~BattleWaveRings();

    /** Start a ring of a wave with a sound at every interval, and release the emitter after the last ring. */
    virtual void update();

    /** Create the ring model from the settings and make room for the sounds. */
    virtual s32 create();

    u8 unk28[0x8];
    FieldVec4A unk30;
    FieldVec4A unk40;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    float unk60;
    u8 unk64[0xC];
    FieldVec4A unk70;
    FieldVec4A unk80;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    s32 unka0;
    u8 unka4[0xC];
    FieldVec4A unkb0;
    FieldVec4A unkc0;
    float unkd0;
    float unkd4;
    float unkd8;
    float unkdc;
    s32 unke0;
    u8 unke4[0xC];
    Battle3C5F40Object6* unkf0;
    float unkf4;
    float unkf8;
    s32 unkfc;
    s8 unk100;
    s8 unk101;
    u8 unk102[0xE];
};

void* func_003C7DA0(Battle3C7DA0Object* self);

#endif
