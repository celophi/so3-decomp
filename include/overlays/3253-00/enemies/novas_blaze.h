#ifndef SO3_OVERLAYS_3253_00_ENEMIES_NOVAS_BLAZE_H
#define SO3_OVERLAYS_3253_00_ENEMIES_NOVAS_BLAZE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

struct Battle33EAB0Object4;
struct Battle33F000Object2;
class Battle33F3F0Object2;
class BattleBreathObject;
class BattleGeneralAttack;

/** Battle object with vtable D_15CFC0 in main data. */
class BattleNovasBlazeShot : public BattleGeneralFlight
{
public:
    BattleNovasBlazeShot()
    {
        unk514 = 0;
        shooter = 0;
    }

    virtual ~BattleNovasBlazeShot();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    /**
     * @brief Hit an actor. Only the first hit counts, but the shot flies on.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_novas_blaze_shot(s32 origin, void* point, void* hit_actor);

    void* shooter;
    s32 unk514;
    u8 unk518[0x8];
};

/** Battle object with vtable D_160E30 in main data. */
class BattleNovasBlazeActor : public BattleEnemyActor
{
public:
    BattleNovasBlazeActor();

    virtual ~BattleNovasBlazeActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 create_novas_blaze_shot(Battle33EAB0Object4* handle);

    s32 variant;
    BattleBreathObject* breath;
    Battle33F3F0Object2* breath2;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<Battle33F000Object2> shot;
    u8 unk2fbc[0x4];
};

#endif
