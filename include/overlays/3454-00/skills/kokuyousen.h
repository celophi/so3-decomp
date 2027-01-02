#ifndef SO3_OVERLAYS_3454_00_SKILLS_KOKUYOUSEN_H
#define SO3_OVERLAYS_3454_00_SKILLS_KOKUYOUSEN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class BattleNelActor;
/** Battle object with vtable D_160AA0 in main data. */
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

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    void* ground_node;
    float start_speed;
    u8 unk518[0x8];
};

#endif
