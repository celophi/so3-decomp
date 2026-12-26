#ifndef SO3_OVERLAYS_3454_00_SKILLS_FROZEN_DAGGER_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_FROZEN_DAGGER_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_emitters.h"

class LibLight;
class BattleFrozenDaggers;
class Battle2B8150Object2;
class Battle2B8480Object;
class BattlePeppitaActor;
class Battle2B8B90Object3;
struct BattleIndexedData;

/** Group of frozen daggers, with vtable D_15FD40 in main data. */
class BattleFrozenDaggers : public BattlePooledEffect
{
public:
    BattleFrozenDaggers();

    virtual ~BattleFrozenDaggers();

    /** Update the group of four daggers. */
    virtual void update();

    /** Create the particle effects and the four daggers around a point in front of the attacker. They start one after the other. */
    virtual s32 create();

    BattlePeppitaActor* unk28;
    s32 unk2c;
    BattleIndexedData* unk30;
    s32 unk34;
    u8 unk38[0x4];
    s32 unk3c;
    u8 unk40[0x4];
    s32 unk44;
    u8 unk48[0x4];
    s32 unk4c;
    u8 unk50[0x4];
    Battle2B8150Object2* unk54;
    s16 unk58;
    s16 unk5a;
    Battle2B8480Object* unk5c;
    s16 unk60;
    s16 unk62;
    Battle2B8480Object* unk64;
    s16 unk68;
    s16 unk6a;
    Battle2B8B90Object3* unk6c[4];
    s32 unk7c[1];
    u8 unk80[0xC];
    float unk8c;
    float unk90;
    s8 unk94;
    s8 unk95;
    u8 unk96[0x2];
};

/** Battle object with vtable D_15FD70 in main data. */
class BattleFrozenDagger : public BattleEffect
{
public:
    BattleFrozenDagger()
    {
        state = 0;
        light = 0;
        float_angle = 6.2831855f * battle_random_fraction();
        speed = 20.0f;
        steer_time = 0;
        is_steering = 1;
        has_burst = 0;
        is_canceled = 0;
        has_quiet_burst = 0;
    }

    virtual ~BattleFrozenDagger();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /** @brief Cancel the dagger. One that is already flying fades away, one that still waits bursts. */
    void fade_out_frozen_dagger();

    /**
     * @brief Load the dagger and place it at its first floating height.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_frozen_dagger(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    FieldVec4A launch_position;
    FieldVec4A target_position;
    void* mist_particles;
    void* trail_particles;
    LibLight* light;
    float launch_time;
    float speed;
    float base_height;
    float float_angle;
    u8 steer_time;
    u8 is_steering;
    u8 has_burst;
    u8 is_canceled;
    u8 has_quiet_burst;
    u8 unk4a1[0xF];
};

#endif
