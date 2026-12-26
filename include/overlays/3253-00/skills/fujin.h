#ifndef SO3_OVERLAYS_3253_00_SKILLS_FUJIN_H
#define SO3_OVERLAYS_3253_00_SKILLS_FUJIN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleNelActor;
class LibColorModel;
class LibTransform;

/** Battle object with vtable D_15BF40 in main data. */
class BattleFujinEffect : public BattleEffect
{
public:
    BattleFujinEffect()
    {
        state = 0;
        texture_offset = 0;
        growth_time = 0;
        has_started = 0;
        releases_itself = 0;
    }

    virtual ~BattleFujinEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    virtual void on_hit_actor();

    LibColorModel* wind_model;
    LibColorModel* second_wind_model;
    LibTransform* spin_nodes[3];
    float texture_offset;
    float growth_time;
    float duration;
    u8 has_started;
    u8 releases_itself;
    u8 unk482[0xE];
};

/**
 * @brief Remove the whirlwind once it has finished and end the ability. When the battle is over it is faded out.
 * @param self Nel.
 */
void update_active_fujin(BattleNelActor* self);

/**
 * @brief Update Fujin: create the whirlwind around Nel. Its time grows with the level of the ability.
 * @param self Nel.
 */
void update_fujin_skill(BattleNelActor* self);

#endif
