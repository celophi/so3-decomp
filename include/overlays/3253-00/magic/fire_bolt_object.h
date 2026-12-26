#ifndef SO3_OVERLAYS_3253_00_MAGIC_FIRE_BOLT_OBJECT_H
#define SO3_OVERLAYS_3253_00_MAGIC_FIRE_BOLT_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle38C870Object3;
class BattleLightMapModel;
/** Battle object with vtable D_166440 in main data. */
class BattleFireBoltEffect : public BattleModelEffect
{
public:
    BattleFireBoltEffect()
    {
        glow = 0;
        light = 0;
        unk238 = 0;
        explosion = 0;
        state = 0;
        unk248 = 0;
    }

    virtual ~BattleFireBoltEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    /** @brief Move the time of a flying bolt far enough that it stops following its target. */
    void fade_out_fire_bolt();

    /**
     * @brief Start a sequence that belongs to the effect.
     * @param data Sequence data.
     * @param stays_in_place Zero to play from the effect, nonzero to play from the place where the effect is now.
     */
    void start_model_effect_sequencer(void* data, s32 stays_in_place);

    FieldVec4A hit_position;
    void* glow;
    Battle38C870Object3* light;
    BattleLightMapModel* unk238;
    void* explosion;
    s32 explosion_data;
    s32 explosion_sequence;
    s32 unk248;
    u8 unk24c[0x4];
};

#endif
