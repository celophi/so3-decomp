#ifndef SO3_OVERLAYS_3454_00_BATTLE_WAVE_RINGS_H
#define SO3_OVERLAYS_3454_00_BATTLE_WAVE_RINGS_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

class BattleActor;
class BattleMultiWaveModel;

/** One of the two circles of the waves that BattleWaveRings starts. */
struct BattleWaveCircleSettings
{
    FieldVec4A velocity;
    FieldVec4A acceleration;
    float alpha_speed;
    float alpha_acceleration;
    float radius;
    float height;
    s32 color;
};

/** Starts a few equal shock waves one after the other, each with a sound, with vtable D_1700C0 in main data. */
class BattleWaveRings : public BattlePooledEffect
{
public:
    BattleWaveRings();

    virtual ~BattleWaveRings();

    /** @brief Start a wave with a sound at every interval, and release the effect after the last one. */
    virtual void update();

    /** @brief Create the wave model from the settings and make room for the sounds. */
    virtual s32 create();

    FieldVec4A position;
    FieldVec4A facing;
    BattleActor* attacker;
    BattleActor* target;
    s32 attack_kind;
    s32 attack_index;
    float hit_interval;
    BattleWaveCircleSettings circles[2];
    BattleMultiWaveModel* model;
    float interval;
    float timer;
    s32 started_count;
    s8 segment_count;
    u8 wave_count;
};

#endif
