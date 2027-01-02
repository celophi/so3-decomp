#ifndef SO3_OVERLAYS_3454_00_SKILLS_MAX_EXTENSION_H
#define SO3_OVERLAYS_3454_00_SKILLS_MAX_EXTENSION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"

class BattleCliffActor;
class BattleCliffActor;

/** Battle object with vtable D_161260 in main data. */
class BattleMaxExtensionEffect : public BattleGeneralFlight
{
public:
    BattleMaxExtensionEffect()
    {
        dust_timer = 0;
    }

    virtual ~BattleMaxExtensionEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_object(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    s32 fire_node;
    float dust_timer;
    u8 unk518[0x8];
};

#endif
