#ifndef SO3_OVERLAYS_3253_00_SKILLS_SHISENTOU_H
#define SO3_OVERLAYS_3253_00_SKILLS_SHISENTOU_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class LibTransform;
class BattleNelActor;

/** Battle object with vtable D_15BD70 in main data. */
class BattleShisentouEffect : public BattleEffect
{
public:
    BattleShisentouEffect()
    {
        state = 0;
        is_ending = 0;
        hit_interval = 8.0f;
    }

    virtual ~BattleShisentouEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    LibTransform* hit_node;
    u8 is_ending;
    u8 unk465[0xB];
};

/**
 * @brief Stop Shisentou: release its sounds and end the shock wave.
 * @param self Nel.
 */
void stop_shisentou(BattleNelActor* self);

/**
 * @brief Update Shisentou: create the shock wave at Nel's place and wait for the end of the motion.
 * @param self Nel.
 */
void update_shisentou_skill(BattleNelActor* self);

#endif
