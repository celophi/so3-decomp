#ifndef SO3_OVERLAYS_3253_00_ENEMIES_SUCCUBUS_H
#define SO3_OVERLAYS_3253_00_ENEMIES_SUCCUBUS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleActor;
class BattleGeneralAttack;
class BattleSuccubusActor;
struct Battle36B3F0Object3;
struct Battle36B5B0Object3;
struct Battle36B5B0Object4;
struct Battle36B5B0Object5;
struct Battle36B5B0Object6;
struct Battle36B840Object2;
struct Battle36BA60Object5;
struct Battle36BA60Object6;
struct Battle36BA60Object7;

/** Battle object with vtable D_15CF60 in main data. */
class BattleSuccubusEffect : public BattleEffect
{
public:
    virtual ~BattleSuccubusEffect();

    virtual void fade_out();
};

/** Battle object with vtable D_165540 in main data. */
class BattleSuccubusShot : public BattleGeneralFlightModel
{
public:
    BattleSuccubusShot()
    {
        spinning_node = 0;
        scrolling_part = 0;
        scroll_time = 0;
    }

    virtual ~BattleSuccubusShot();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    s32 spinning_node;
    Battle36B3F0Object3* scrolling_part;
    float scroll_time;
    u8 unk2dc[0x4];
};

/** Battle object with vtable D_1655D0 in main data. */
class BattleSuccubusActor : public BattleEnemyActor
{
public:
    BattleSuccubusActor();

    virtual ~BattleSuccubusActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleEffect> effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleActor* charmed_actors[3];
    BattleObjectRef<BattleEffect> charm_effects[3];
    s32 charmed_count;
    u8 wants_idle_skill;
    u8 unk2ff5[0x3];
    float idle_skill_delay;
    u8 unk2ffc[0x4];
};

void* create_succubus_effect(BattleSuccubusActor* self, Battle36B5B0Object3* records, Battle36B5B0Object4* position, Battle36B5B0Object5* rotation, s32 parent, Battle36B5B0Object6* handle, float duration);

/**
 * @brief Confuse every male character within a radius once, and show an effect on those it worked on.
 * @param self Enemy that acts.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 */
void charm_actors_near_succubus(Battle36B840Object2* self, void* position, float radius);

/**
 * @brief Shoot one shot, turned by an angle from where the succubus faces.
 * @param self Enemy that acts.
 * @param record Record of the shot.
 * @param position Place to start from.
 * @param angle Angle to turn by.
 * @param range Distance it flies.
 */
void shoot_succubus_shot(Battle36BA60Object5* self, Battle36BA60Object6* record, Battle36BA60Object7* position, float angle, float range);

#endif
