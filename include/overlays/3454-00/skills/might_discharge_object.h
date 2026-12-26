#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIGHT_DISCHARGE_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIGHT_DISCHARGE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleMightDischargeEffect;
class BattleObject;
union BattleQuaternionView;
struct BattleVector4View;

/** Battle object with vtable D_161010 in main data. */
class BattleMightDischargeEffect : public BattleEffect
{
public:
    BattleMightDischargeEffect()
    {
        state = 0;
        glows[0] = 0;
        glows[1] = 0;
        light = 0;
        wave_filter = 0;
        unk474 = 0;
    }

    virtual ~BattleMightDischargeEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    void* charge_node;
    s32 glows[2];
    BattleObject* light;
    void* wave_filter;
    s32 unk474;
    u8 unk478[0x8];
};

/**
 * @brief Create one part of the shock wave.
 * @param self Effect to work on.
 * @param part Zero for the ring in front of the actor, one for the two waves on the ground.
 */
void create_might_discharge_wave(BattleMightDischargeEffect* self, u8 part);

/**
 * @brief Set a quaternion to no rotation.
 * @param quaternion Quaternion to write.
 */
void set_identity_quaternion(BattleQuaternionView* quaternion);

/**
 * @brief Set all four components of a vector to one value.
 * @param vector Vector to write.
 * @param component Value for every component.
 * @return The same vector.
 */
BattleVector4View* fill_vector(BattleVector4View* vector, float component);

#endif
