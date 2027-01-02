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

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /**
     * @brief Hit an actor without ending the flight.
     * @param origin Point the hit comes from.
     * @param contact_point Point of contact.
     * @param actor Actor that was hit.
     */
    void hit_actor_with_kokuyousen(s32 origin, void* contact_point, void* actor);

    void* ground_node;
    float start_speed;
    u8 unk518[0x8];
};

#endif
