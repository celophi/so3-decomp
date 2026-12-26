#ifndef SO3_OVERLAYS_3253_00_SKILLS_RADIATION_DEVICE_H
#define SO3_OVERLAYS_3253_00_SKILLS_RADIATION_DEVICE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleActor;
class BattleMariaActor;

/** Battle object with vtable D_15C140 in main data. */
class BattleRadiationDeviceBit : public BattleEffect
{
public:
    BattleRadiationDeviceBit()
    {
        state = 0;
        goal_timer = 0.0f;
        is_in_formation = 0;
        has_shot = 0;
    }

    virtual ~BattleRadiationDeviceBit();

    virtual void update();

    /**
     * @brief Fire a laser from one of the floating bits, with a flash and a sound.
     * @param target Actor to shoot at.
     */
    void shoot_radiation_bit_laser(BattleActor* target);

    FieldVec4A goal;
    BattleIndexedData* ability_data;
    s32 bit_index;
    float goal_timer;
    float formation_time;
    float formation_timer;
    float duration;
    u8 unk488[0x4];
    u8 is_in_formation;
    u8 has_shot;
    u8 is_shot_done;
    u8 unk48f[0x1];
};

#endif
