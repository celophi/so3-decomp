#ifndef SO3_OVERLAYS_3454_00_MAGIC_FAIRY_LIGHT_H
#define SO3_OVERLAYS_3454_00_MAGIC_FAIRY_LIGHT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle38E0A0Object2;
class Battle38E0A0Object4;
class BattleMagicScript;
struct Battle38EF70Object3;

/** Battle object with vtable D_16C6C0 in main data. */
class BattleFairyLightEffect : public BattleEffect
{
public:
    BattleFairyLightEffect();

    virtual ~BattleFairyLightEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A middle_point;
    FieldVec4A goal;
    FieldVec4A next_position;
    void* unk490;
    void* curve;
    void* glow;
    Battle38E0A0Object4* light;
    Battle38EF70Object3* unk4a0;
    Battle38E0A0Object2* hit_effect;
    s32 hit_effect_data;
    float circle_angle;
    u8 is_fading_in;
    u8 unk4b1[0xF];
};

/**
 * @brief Start one light for every target, about 800 units away in a random direction above it.
 * @param self Spell script.
 */
void create_fairy_lights(BattleMagicScript* self);

#endif
