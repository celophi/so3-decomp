#ifndef SO3_OVERLAYS_3454_00_SKILLS_SOUFFLE_DANCE_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_SOUFFLE_DANCE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/** Battle object with vtable D_15FCE0 in main data. */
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

    /** @brief Fade out the burst and leave its loop. */
    void fade_out_burst_emission();

    /** @brief Fade out the cannon and stop firing. */
    void fade_out_cannon_shield();

    /** @brief Fade out the effect. The second color of its first filter turns transparent at once. */
    void fade_out_succubus_effect();

    /**
     * @brief Load the dance, list the actors it works on and create an effect for each of them.
     *
     * The dance with number 3 works on the opponents, the others on the own side. A higher level works more often.
     *
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_souffle_dance(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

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
