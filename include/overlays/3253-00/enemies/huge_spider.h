#ifndef SO3_OVERLAYS_3253_00_ENEMIES_HUGE_SPIDER_H
#define SO3_OVERLAYS_3253_00_ENEMIES_HUGE_SPIDER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleHugeSpiderActor;
class FieldVec4A;

/** Battle object with vtable D_161D10 in main data. */
class BattleHugeSpiderStickyWave : public BattleGeneralAttack
{
public:
    virtual ~BattleHugeSpiderStickyWave();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);
};

/** Battle object with vtable D_161D80 in main data. */
class BattleHugeSpiderNet : public BattleGeneralFlight
{
public:
    BattleHugeSpiderNet()
    {
        unk510 = -20.0f;
        has_landed = 0;
    }

    virtual ~BattleHugeSpiderNet();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    float unk510;
    u8 has_landed;
    u8 unk515[0xB];
};

/** Battle object with vtable D_161E10 in main data. */
class BattleHugeSpiderActor : public BattleEnemyActor
{
public:
    BattleHugeSpiderActor();

    virtual ~BattleHugeSpiderActor();

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_special_attack_1();

    /**
     * @brief Drop a sticky wave next to the spider and let it hit during the attack window.
     * @param offset Offset from the spider.
     */
    void create_huge_spider_sticky_wave(FieldVec4A* offset);

    /**
     * @brief Drop sticky waves in random places 1.5 to 2.5 meters around the spider.
     * @param count Number of waves.
     * @param only_behind Zero for all directions, anything else for one half circle.
     */
    void scatter_huge_spider_sticky_waves(s32 count, s32 only_behind);

    /**
     * @brief Shoot a net at the target from the spider's body.
     * @param plays_sound Nonzero to play the sound of the shot.
     */
    void shoot_huge_spider_net(s32 plays_sound);

};

#endif
