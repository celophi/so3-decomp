#ifndef SO3_OVERLAYS_3454_00_SKILLS_STREAM_ATTACK_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_STREAM_ATTACK_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class BattleRogerActor;

/** Battle object with vtable D_160650 in main data. */
class BattleStreamAttackEffect : public BattleEffect
{
public:
    virtual ~BattleStreamAttackEffect();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    s32 laser_model_data;
    s32 shell_model_data;
    s32 shell_shape_data;
    s32 shell_shape_size;
    s32 burst_data;
    BattleActor* hit_actors[11];
    s32 hit_actor_count;
    u8 has_shell_target;
    u8 unk4a5[0xB];
};

class FieldVec4A;

/** Battle object with vtable D_1605C0 in main data. */
class BattleStreamAttackShell : public BattleGeneralFlightModel
{
public:
    virtual ~BattleStreamAttackShell();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    void hit_actor_with_stream_shell(s32 origin, FieldVec4A* contact_point, s32 actor);

    s32 burst_data;
    u8 pad2d4[0xC];
};

#endif
