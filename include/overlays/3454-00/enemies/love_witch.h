#ifndef SO3_OVERLAYS_3454_00_ENEMIES_LOVE_WITCH_H
#define SO3_OVERLAYS_3454_00_ENEMIES_LOVE_WITCH_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class Battle346700Object5;
class LibTransform;

class BattleGeneralAttack;

/** Battle object with vtable D_167A70 in main data. */
class BattleLoveWitchAttack : public BattleGeneralFlight
{
public:
    BattleLoveWitchAttack()
    {
        facing_node = 0;
        star_node = 0;
        clear_vector((LibVector4*)&spin_rotation);
        spin_rotation.w = 1.0f;
        vertical_speed = 0.0f;
        vertical_acceleration = 0.0f;
    }

    virtual ~BattleLoveWitchAttack();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    LibTransform* facing_node;
    Battle346700Object5* star_node;
    u8 unk518[0x8];
    FieldVec4A spin_rotation;
    float vertical_speed;
    float vertical_acceleration;
    u8 unk538[0x8];
};

/** Battle object with vtable D_167B00 in main data. */
class BattleLoveWitchActor : public BattleEnemyActor
{
public:
    BattleLoveWitchActor();

    virtual ~BattleLoveWitchActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleGeneralAttack> stars[4];

    /**
     * @brief Forget the sequencer of the skill and let it end after a delay.
     * @param delay Time in ticks.
     */
    inline void release_skill_sequencer(s32 delay)
    {
        if (skill_sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(skill_sequencer, delay);
            skill_sequencer = 0;
        }
    }

    BattleSequencer* skill_sequencer;
    u8 unk2fe8[0x8];
};

#endif
