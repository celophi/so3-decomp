#ifndef SO3_OVERLAYS_3253_00_SKILLS_KOKUYOUSEN_H
#define SO3_OVERLAYS_3253_00_SKILLS_KOKUYOUSEN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class BattleNelActor;

/** Battle object with vtable D_15C0B0 in main data. */
class BattleKokuyousenEffect : public BattleGeneralFlight
{
public:
    BattleKokuyousenEffect()
    {
        ground_node = 0;
    }

    virtual ~BattleKokuyousenEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void on_hit_actor();

    void* ground_node;
    float start_speed;
    u8 unk518[0x8];
};

/**
 * @brief Update Kokuyousen: throw the blade at frame 41 and hold the motion until it is over.
 * @param self Nel.
 */
void update_kokuyousen_skill(BattleNelActor* self);

#endif
