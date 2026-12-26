#ifndef SO3_OVERLAYS_3454_00_ENEMIES_LARVA_CRAB_H
#define SO3_OVERLAYS_3454_00_ENEMIES_LARVA_CRAB_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleEffect;
class BattleLarvaCrabActor;
struct Battle320AB0Object4;
class FieldVec4A;
struct Battle320AB0Object7;
struct Battle320AB0Object8;

/** Battle object with vtable D_162060 in main data. */
class BattleLarvaCrabShot : public BattleGeneralFlight
{
public:
    BattleLarvaCrabShot()
    {
        unk510 = 0;
    }

    virtual ~BattleLarvaCrabShot();

    virtual void update();

    virtual void on_hit_object();

    /**
     * @brief Hit an object: show sparks, at most every 10 ticks.
     * @param origin Unused.
     * @param point Position of the contact.
     */
    void hit_object_with_larva_crab_shot(s32 origin, s32 point);

    float unk510;
    u8 unk514[0xC];
};

/** Battle object with vtable D_164090 in main data. */
class BattleLarvaCrabActor : public BattleEnemyActor
{
public:
    BattleLarvaCrabActor();

    virtual ~BattleLarvaCrabActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    void* shoot_larva_crab_shot(Battle320AB0Object4* files, FieldVec4A* position, FieldVec4A* rotation, Battle320AB0Object7* velocity, Battle320AB0Object8* handle, float duration);

    /**
     * @brief Run the special attack: hop back.
     * @param unused Unused.
     */
    void update_larva_crab_special_attack_1(s32 unused);

    s32 variant;
    s32 volley_count;
    s32 right_billboard_node;
    s32 left_billboard_node;
    void* ring_node;
    s32 ring_node2;
    BattleObjectRef<BattleEffect> skill_effect;
    float ring_phase;
    u8 unk2fbc[0x4];
};

#endif
