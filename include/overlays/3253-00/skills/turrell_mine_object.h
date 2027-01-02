#ifndef SO3_OVERLAYS_3253_00_SKILLS_TURRELL_MINE_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_TURRELL_MINE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/** Battle object with vtable D_15B840 in main data. */
class BattleTurrellMine : public BattleEffect
{
public:
    BattleTurrellMine()
    {
        fall_speed = 3.0f;
        is_on_ground = 0;
    }

    virtual ~BattleTurrellMine();

    virtual void update();

    virtual void fade_out();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    BattleIndexedData* ability_record;
    u8 unk464[0x4];
    float fall_speed;
    u8 is_on_ground;
    u8 unk46d[0x3];
};

#endif
