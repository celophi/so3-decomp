#ifndef SO3_OVERLAYS_3454_00_ENEMIES_MUDMAN_H
#define SO3_OVERLAYS_3454_00_ENEMIES_MUDMAN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

struct Battle3150A0Object2;
struct Battle3150A0Object4;
class BattleBreathObject;
class BattleGeneralAttack;
class FieldVec4A;

/** Battle object with vtable D_163570 in main data. */
class BattleMudmanActor : public BattleEnemyActor
{
public:
    BattleMudmanActor();

    virtual ~BattleMudmanActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_special_attack_1();

    /**
     * @brief Create the attack a shot leaves at the place it hit, with the values of the action that shot it.
     * @param position Place of the hit.
     * @param action Action whose values the attack uses.
     * @param target Actor the attack is meant for.
     */
    void create_biochimera_shot_explosion(void* position, s32 action, s32 target);

    /**
     * @brief Hit every opponent within 500 of a point that this attack has not hit yet, and knock it back.
     * @param center Center of the area.
     */
    void hit_actors_near_mudman(FieldVec4A* center);

    s32 variant;
    float scroll_times[2];
    float color_time;
    float glow_time;
    Battle3150A0Object4* glow_material;
    void* color_track;
    void* glow_track;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleBreathObject* breath;
    Battle3150A0Object2* body_node;
    // TODO: The length is what fits before the next member; no loop bound proves it.
    s32 hit_actors[11];
    s32 hit_actor_count;
    u8 unk2ff8[0x8];
};

#endif
